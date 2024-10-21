/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "system_ability_manager_process.h"
#include "if_local_ability_manager.h"
#include "system_ability_manager.h"
#include "ability_death_recipient.h"
#include "system_ability_manager_dumper.h"
#include "file_ex.h"
#include "errors.h"
#include "tools.h"
#include "service_control.h"
#include "hisysevent_adapter.h"
#include "parameter.h"
#include "parameters.h"
#include "samgr_xcollie.h"
#include "ipc_skeleton.h"

using namespace std;

namespace OHOS {
namespace {
constexpr const char* BOOT_INIT_TIME_PARAM = "ohos.boot.time.init";
constexpr const char* DEFAULT_BOOT_INIT_TIME = "0";
}

SystemAbilityManagerProcess::SystemAbilityManagerProcess()
{
    systemProcessDeath_ = sptr<IRemoteObject::DeathRecipient>(new SystemProcessDeathRecipient());
}

sptr<IRemoteObject> SystemAbilityManagerProcess::GetSystemProcess(const u16string& procName)
{
    if (procName.empty()) {
        HILOGE("GetSystemProcess empty name!");
        return nullptr;
    }

    lock_guard<mutex> autoLock(systemProcessMapLock_);
    auto iter = systemProcessMap_.find(procName);
    if (iter != systemProcessMap_.end()) {
        HILOGD("process:%{public}s found", Str16ToStr8(procName).c_str());
        return iter->second;
    }
    HILOGE("process:%{public}s not exist", Str16ToStr8(procName).c_str());
    return nullptr;
}

bool SystemAbilityManagerProcess::IsExitProcessByProcessName(const std::u16string& procName)
{
    lock_guard<mutex> autoLock(systemProcessMapLock_);
    if (systemProcessMap_.count(procName) == 0)
        return false;
    return true;
}

int32_t SystemAbilityManagerProcess::AddSystemProcess(const u16string& procName, const sptr<IRemoteObject>& procObject)
{
    if (procName.empty() || procObject == nullptr) {
        HILOGE("AddSystemProcess empty name or null object!");
        return ERR_INVALID_VALUE;
    }
    {
        lock_guard<mutex> autoLock(systemProcessMapLock_);
        size_t procNum = systemProcessMap_.size();
        if (procNum >= MAX_SERVICES) {
            HILOGE("AddSystemProcess map size reach MAX_SERVICES already");
            return ERR_INVALID_VALUE;
        }
        systemProcessMap_[procName] = procObject;
        HILOGI("AddProc:%{public}s. size:%{public}zu", Str16ToStr8(procName).c_str(), systemProcessMap_.size());
    }
    if (systemProcessDeath_ != nullptr) {
        bool ret = procObject->AddDeathRecipient(systemProcessDeath_);
        if (!ret) {
            HILOGW("AddProc:%{public}s,size:%{public}zu,AddDeath fail", Str16ToStr8(procName).c_str(),
                systemProcessMap_.size());
        }
    }
    {
        lock_guard<mutex> autoLock(startingProcessMapLock_);
        auto iterStarting = startingProcessMap_.find(procName);
        if (iterStarting != startingProcessMap_.end()) {
            int64_t end = GetTickCount();
            HILOGI("AddProc start proc:%{public}s spend %{public}" PRId64 "ms", Str16ToStr8(procName).c_str(),
                (end - iterStarting->second));
            startingProcessMap_.erase(iterStarting);
        }
    }
    return ERR_OK;
}

int32_t SystemAbilityManagerProcess::RemoveSystemProcess(const sptr<IRemoteObject>& procObject, u16string& processName)
{
    if (procObject == nullptr) {
        HILOGW("RemoveSystemProcess null object!");
        return ERR_INVALID_VALUE;
    }
    int32_t result = ERR_INVALID_VALUE;
    if (systemProcessDeath_ != nullptr) {
        procObject->RemoveDeathRecipient(systemProcessDeath_);
    }
    {
        lock_guard<mutex> autoLock(systemProcessMapLock_);
        for (const auto& [procName, object] : systemProcessMap_) {
            if (object != procObject) {
                continue;
            }
            std::string name = Str16ToStr8(procName);
            processName = procName;
            (void)systemProcessMap_.erase(procName);
            HILOGI("RemoveProc:%{public}s dead, size:%{public}zu", name.c_str(), systemProcessMap_.size());
            result = ERR_OK;
            break;
        }
    }
    if (result != ERR_OK) {
        HILOGW("RemoveSystemProcess called and not found process.");
    }
    return result;
}

int32_t SystemAbilityManagerProcess::StartingSystemProcess(const std::u16string& procName, int32_t systemAbilityId,
    const OnDemandEvent& event)
{
    bool isProcessStarted = false;
    {
        lock_guard<mutex> autoLock(systemProcessMapLock_);
        isProcessStarted = (systemProcessMap_.count(procName) != 0);
    }
    if (isProcessStarted) {
        bool isExist = false;
        SystemAbilityManager::GetInstance()->StartOnDemandAbility(systemAbilityId, isExist);
        if (!isExist) {
            HILOGE("no find onDemandSA:%{public}d.", systemAbilityId);
        }
        return ERR_OK;
    }
    // call init start process
    {
        lock_guard<mutex> autoLock(startingProcessMapLock_);
        if (startingProcessMap_.count(procName) != 0) {
            HILOGI("StartingProc:%{public}s already starting", Str16ToStr8(procName).c_str());
            return ERR_OK;
        } else {
            int64_t begin = GetTickCount();
            startingProcessMap_.emplace(procName, begin);
        }
    }
    int32_t result = SystemAbilityManagerProcess::StartDynamicSystemProcess(procName, systemAbilityId, event);
    if (result != ERR_OK) {
        lock_guard<mutex> autoLock(startingProcessMapLock_);
        auto iterStarting = startingProcessMap_.find(procName);
        if (iterStarting != startingProcessMap_.end()) {
            startingProcessMap_.erase(iterStarting);
        }
    }
    return result;
}

int32_t SystemAbilityManagerProcess::StartingSystemProcessLocked(const std::u16string& procName,
    int32_t systemAbilityId, const OnDemandEvent& event)
{
    bool isProcessStarted = false;
    {
        lock_guard<mutex> autoLock(systemProcessMapLock_);
        isProcessStarted = (systemProcessMap_.count(procName) != 0);
    }
    if (isProcessStarted) {
        bool isExist = false;
        SystemAbilityManager::GetInstance()->StartOnDemandAbilityLocked(systemAbilityId, isExist);
        if (!isExist) {
            HILOGE("no find onDemandSA:%{public}d", systemAbilityId);
        }
        return ERR_OK;
    }
    // call init start process
    {
        lock_guard<mutex> autoLock(startingProcessMapLock_);
        if (startingProcessMap_.count(procName) != 0) {
            HILOGI("StartingProc:%{public}s already starting", Str16ToStr8(procName).c_str());
            return ERR_OK;
        } else {
            int64_t begin = GetTickCount();
            startingProcessMap_.emplace(procName, begin);
        }
    }
    int32_t result = StartDynamicSystemProcess(procName, systemAbilityId, event);
    if (result != ERR_OK) {
        lock_guard<mutex> autoLock(startingProcessMapLock_);
        auto iterStarting = startingProcessMap_.find(procName);
        if (iterStarting != startingProcessMap_.end()) {
            startingProcessMap_.erase(iterStarting);
        }
    }
    return result;
}

bool SystemAbilityManagerProcess::IsInitBootFinished()
{
    std::string initTime = system::GetParameter(BOOT_INIT_TIME_PARAM, DEFAULT_BOOT_INIT_TIME);
    return initTime != DEFAULT_BOOT_INIT_TIME;
}

int32_t SystemAbilityManagerProcess::StartDynamicSystemProcess(const std::u16string& name, int32_t systemAbilityId,
    const OnDemandEvent& event)
{
    std::string eventStr = std::to_string(systemAbilityId) + "#" + std::to_string(event.eventId) + "#" + event.name +
        "#" + event.value + "#" + std::to_string(event.extraDataId) + "#";
    auto extraArgv = eventStr.c_str();
    int64_t begin = GetTickCount();
    int result = ERR_INVALID_VALUE;
    if (!IsInitBootFinished()) {
        result = ServiceControlWithExtra(Str16ToStr8(name).c_str(), ServiceAction::START, &extraArgv, 1);
    } else {
        SamgrXCollie samgrXCollie("samgr--startProccess_" + ToString(systemAbilityId));
        result = ServiceControlWithExtra(Str16ToStr8(name).c_str(), ServiceAction::START, &extraArgv, 1);
    }

    int64_t duration = GetTickCount() - begin;
    auto callingPid = IPCSkeleton::GetCallingPid();
    auto callingUid = IPCSkeleton::GetCallingUid();
    if (result != 0) {
        ReportProcessStartFail(Str16ToStr8(name), callingPid, callingUid, "err:" + ToString(result));
    }
    ReportProcessStartDuration(Str16ToStr8(name), callingPid, callingUid, duration);
    KHILOGI("Start dynamic proc:%{public}s,SA:%{public}d,ret:%{public}d,spend %{public}" PRId64 "ms",
        Str16ToStr8(name).c_str(), systemAbilityId, result, duration);
    return result;
}

size_t SystemAbilityManagerProcess::GetProcessSize()
{
    lock_guard<mutex> autoLock(systemProcessMapLock_);
    return systemProcessMap_.size();
}

void SystemAbilityManagerProcess::RemoveStartingProcess(const u16string& name)
{
    lock_guard<mutex> autoLock(startingProcessMapLock_);
    auto iterStarting = startingProcessMap_.find(name);
    if (iterStarting != startingProcessMap_.end()) {
        HILOGI("CleanCallback clean process:%{public}s", Str16ToStr8(name).c_str());
        startingProcessMap_.erase(iterStarting);
    }
}

void SystemAbilityManagerProcess::IpcDumpAllProcess(int32_t fd, int32_t cmd)
{
    lock_guard<mutex> autoLock(systemProcessMapLock_);
    for (auto iter = systemProcessMap_.begin(); iter != systemProcessMap_.end(); iter++) {
        sptr<ILocalAbilityManager> obj = iface_cast<ILocalAbilityManager>(iter->second);
        if (obj != nullptr) {
            obj->IpcStatCmdProc(fd, cmd);
        }
    }
}

}