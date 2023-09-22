/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "process/system_process_manager.h"

#include "ability_death_recipient.h"
#include "datetime_ex.h"
#include "ipc_skeleton.h"
#include "tools.h"
#include "sam_log.h"
#include "service_control.h"
#include "string_ex.h"

namespace OHOS {
std::mutex SystemProcessManager::instanceLock;
sptr<SystemProcessManager> SystemProcessManager::instance;

SystemProcessManager::SystemProcessManager()
{
    systemProcessDeath_ = sptr<IRemoteObject::DeathRecipient>(new SystemProcessDeathRecipient());
}

SystemProcessManager::~SystemProcessManager()
{
}

sptr<SystemProcessManager> SystemProcessManager::GetInstance()
{
    std::lock_guard<std::mutex> autoLock(instanceLock);
    if (instance == nullptr) {
        instance = new SystemProcessManager();
    }
    return instance;
}

int32_t SystemProcessManager::Init(std::shared_ptr<SystemAbilityStateScheduler>& scheduler)
{
    if (abilityStateScheduler_ == nullptr) {
        abilityStateScheduler_ = scheduler;
    }
    return ERR_OK;
}

bool SystemProcessManager::IsSystemProcessStarting(const std::u16string& procName)
{
    std::lock_guard<std::mutex> autoLock(startingProcessMapLock_);
    if (startingProcessMap_.count(procName) != 0) {
        HILOGI("[ProcessManager][process:%{public}s] StartingSystemProcess already starting!",
            Str16ToStr8(procName).c_str());
        return true;
    }
    return false;
}

bool SystemProcessManager::AddStartingSystemProcess(const std::u16string& procName, int64_t beginTime)
{
    std::lock_guard<std::mutex> autoLock(startingProcessMapLock_);
    if (startingProcessMap_.count(procName) != 0) {
        HILOGI("[ProcessManager][process:%{public}s] StartingSystemProcess already starting!",
            Str16ToStr8(procName).c_str());
        return false;
    }
    startingProcessMap_.emplace(procName, beginTime);
    return true;
}

int32_t SystemProcessManager::RemoveStartingSystemProcess(const std::u16string& procName)
{
    std::lock_guard<std::mutex> autoLock(startingProcessMapLock_);
    auto iterStarting = startingProcessMap_.find(procName);
    if (iterStarting != startingProcessMap_.end()) {
        int64_t end = GetTickCount();
        HILOGI("[PerformanceTest][process:%{public}s] Start process spend %{public}" PRId64 " ms",
            Str16ToStr8(procName).c_str(), (end - iterStarting->second));
        startingProcessMap_.erase(iterStarting);
    }
    return ERR_OK;
}

int32_t SystemProcessManager::DoAddSystemProcess(const std::u16string& procName,
    const sptr<IRemoteObject>& procObject)
{
    std::lock_guard<std::mutex> lock(systemProcessMapLock_);
    size_t procNum = systemProcessMap_.size();
    if (procNum >= MAX_SERVICES) {
        HILOGE("[ProcessManager][process:%{public}s] AddSystemProcess map size reach MAX_SERVICES",
            Str16ToStr8(procName).c_str());
        return ERR_INVALID_VALUE;
    }
    systemProcessMap_[procName] = procObject;
    HILOGI("[ProcessManager][process:%{public}s] AddSystemProcess succeed. map size : %{public}zu",
        Str16ToStr8(procName).c_str(), systemProcessMap_.size());
    return ERR_OK;
}

int32_t SystemProcessManager::AddSystemProcess(const std::u16string& procName,
    const sptr<IRemoteObject>& procObject)
{
    if (procName.empty()) {
        HILOGE("[ProcessManager] AddSystemProcess empty name!");
        return ERR_INVALID_VALUE;
    }
    if (procObject == nullptr) {
        HILOGE("[ProcessManager][process:%{public}s] AddSystemProcess is null object!",
            Str16ToStr8(procName).c_str());
        return ERR_INVALID_VALUE;
    }
    int32_t result = DoAddSystemProcess(procName, procObject);
    if (result != ERR_OK) {
        return result;
    }
    if (systemProcessDeath_ != nullptr) {
        bool ret = procObject->AddDeathRecipient(systemProcessDeath_);
        HILOGW("[ProcessManager][process:%{public}s] AddSystemProcess AddDeathRecipient %{public}s!",
            Str16ToStr8(procName).c_str(), ret ? "succeed" : "failed");
    }
    RemoveStartingSystemProcess(procName);
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("[ProcessManager] abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    ProcessInfo processInfo = {procName, IPCSkeleton::GetCallingPid(), IPCSkeleton::GetCallingUid()};
    abilityStateScheduler_->SendProcessStateEvent(processInfo, ProcessStateEvent::PROCESS_STARTED_EVENT);
    return ERR_OK;
}

int32_t SystemProcessManager::DoRemoveSystemProcess(const sptr<IRemoteObject>& procObject,
    std::u16string& processName)
{
    std::lock_guard<std::mutex> lock(systemProcessMapLock_);
    for (const auto& [procName, object] : systemProcessMap_) {
        if (object != procObject) {
            continue;
        }
        processName = procName;
        (void)systemProcessMap_.erase(procName);
        HILOGI("[ProcessManager][process:%{public}s] RemoveSystemProcess succeed, map size : %{public}zu",
            Str16ToStr8(procName).c_str(), systemProcessMap_.size());
        return ERR_OK;
    }
    return ERR_INVALID_VALUE;
}

int32_t SystemProcessManager::RemoveSystemProcess(const sptr<IRemoteObject>& procObject)
{
    if (procObject == nullptr) {
        HILOGW("[ProcessManager] RemoveSystemProcess is null object!");
        return ERR_INVALID_VALUE;
    }
    if (systemProcessDeath_ != nullptr) {
        procObject->RemoveDeathRecipient(systemProcessDeath_);
    }
    std::u16string processName;
    int32_t result = DoRemoveSystemProcess(procObject, processName);
    if (result != ERR_OK) {
        HILOGW("[ProcessManager] RemoveSystemProcess not found");
        return result;
    }
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("[ProcessManager] abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    ProcessInfo processInfo = {processName};
    abilityStateScheduler_->SendProcessStateEvent(processInfo, ProcessStateEvent::PROCESS_STOPPED_EVENT);
    return ERR_OK;
}

sptr<IRemoteObject> SystemProcessManager::GetSystemProcess(const std::u16string& procName)
{
    if (procName.empty()) {
        HILOGE("[ProcessManager] GetSystemProcess empty name!");
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(systemProcessMapLock_);
    auto iter = systemProcessMap_.find(procName);
    if (iter != systemProcessMap_.end()) {
        HILOGD("[ProcessManager][process:%{public}s] GetSystemProcess found",
            Str16ToStr8(procName).c_str());
        return iter->second;
    }
    HILOGE("[ProcessManager][process:%{public}s] GetSystemProcess not exist",
        Str16ToStr8(procName).c_str());
    return nullptr;
}

int32_t SystemProcessManager::StartDynamicSystemProcess(const std::u16string& name,
    int32_t systemAbilityId, const OnDemandEvent& event)
{
    std::string eventStr = std::to_string(systemAbilityId) + "#" + std::to_string(event.eventId) + "#"
        + event.name + "#" + event.value + "#" + std::to_string(event.extraDataId) + "#";
    auto extraArgv = eventStr.c_str();
    auto result = ServiceControlWithExtra(Str16ToStr8(name).c_str(), ServiceAction::START, &extraArgv, 1);
    HILOGI("[ProcessManager][process:%{public}s] StartDynamicSystemProcess call result:%{public}d!",
        Str16ToStr8(name).c_str(), result);
    return (result == 0) ? ERR_OK : ERR_INVALID_VALUE;
}

int32_t SystemProcessManager::StartSystemProcess(const std::u16string& procName,
    int32_t systemAbilityId, const OnDemandEvent& event)
{
    if (IsSystemProcessStarting(procName)) {
        return ERR_OK;
    }
    int64_t begin = GetTickCount();
    int32_t result = StartDynamicSystemProcess(procName, systemAbilityId, event);
    if (result == ERR_OK) {
        AddStartingSystemProcess(procName, begin);
    }
    return result;
}

int32_t SystemProcessManager::GetSystemProcessInfo(int32_t systemAbilityId, SystemProcessInfo& systemProcessInfo)
{
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    return abilityStateScheduler_->GetSystemProcessInfo(systemAbilityId, systemProcessInfo);
}

int32_t SystemProcessManager::GetRunningSystemProcess(std::list<SystemProcessInfo>& systemProcessInfos)
{
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    return abilityStateScheduler_->GetRunningSystemProcess(systemProcessInfos);
}

int32_t SystemProcessManager::SubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener)
{
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    return abilityStateScheduler_->SubscribeSystemProcess(listener);
}

int32_t SystemProcessManager::UnSubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener)
{
    if (abilityStateScheduler_ == nullptr) {
        HILOGE("abilityStateScheduler is nullptr");
        return ERR_INVALID_VALUE;
    }
    return abilityStateScheduler_->UnSubscribeSystemProcess(listener);
}
}