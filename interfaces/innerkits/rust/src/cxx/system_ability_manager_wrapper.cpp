// Copyright (C) 2023 Huawei Device Co., Ltd.
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "system_ability_manager_wrapper.h"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "cxx.h"
#include "ipc_skeleton.h"
#include "iservice_registry.h"
#include "isystem_ability_status_change.h"
#include "isystem_process_status_change.h"
#include "refbase.h"
#include "remote_object_wrapper.h"
#include "status_change_wrapper.h"
#include "wrapper.rs.h"

namespace OHOS {
namespace SamgrRust {
SystemAbilityManagerWrapper::SystemAbilityManagerWrapper(sptr<ISystemAbilityManager> iSystemAbilityManager)
{
    this->inner_ = iSystemAbilityManager;
}

rust::Vec<rust::String> SystemAbilityManagerWrapper::ListSystemAbilities() const
{
    auto list = inner_->ListSystemAbilities();
    auto res = rust::Vec<rust::String>();
    for (auto s : list) {
        char16_t *c = s.data();
        res.push_back(c);
    }
    return res;
}

rust::Vec<rust::String> SystemAbilityManagerWrapper::ListSystemAbilitiesWithDumpFlag(unsigned int dumpFlags) const
{
    auto list = inner_->ListSystemAbilities(dumpFlags);
    auto res = rust::Vec<rust::String>();
    for (auto s : list) {
        char16_t *c = s.data();
        res.push_back(c);
    }
    return res;
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::LoadSystemAbility(
    const int32_t systemAbilityId, const int32_t timeout) const
{
    auto ability = inner_->LoadSystemAbility(systemAbilityId, timeout);
    if (ability == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(ability));
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::GetContextManager() const
{
    sptr<IRemoteObject> saMgr = IPCSkeleton::GetContextObject();
    if (saMgr == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(saMgr));
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::GetSystemAbility(
    int32_t systemAbilityId) const
{
    auto ability = inner_->GetSystemAbility(systemAbilityId);
    if (ability == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(ability));
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::CheckSystemAbility(
    int32_t systemAbilityId) const
{
    auto ability = inner_->CheckSystemAbility(systemAbilityId);
    if (ability == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(ability));
}

int32_t SystemAbilityManagerWrapper::RemoveSystemAbility(int32_t systemAbilityId) const
{
    return inner_->RemoveSystemAbility(systemAbilityId);
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::GetSystemAbilityWithDeviceId(
    int32_t systemAbilityId, const std::string &deviceId) const
{
    auto ability = inner_->GetSystemAbility(systemAbilityId, deviceId);
    if (ability == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(ability));
}

std::unique_ptr<IpcRust::IRemoteObjectWrapper> SystemAbilityManagerWrapper::CheckSystemAbilityWithDeviceId(
    int32_t systemAbilityId, const std::string &deviceId) const
{
    auto ability = inner_->CheckSystemAbility(systemAbilityId, deviceId);
    if (ability == nullptr) {
        return nullptr;
    }
    return std::make_unique<IpcRust::IRemoteObjectWrapper>(IpcRust::IRemoteObjectWrapper(ability));
}

std::unique_ptr<UnSubscribeSystemAbilityHandler> SystemAbilityManagerWrapper::SubscribeSystemAbility(
    int32_t systemAbilityId, rust::Fn<void(int32_t systemAbilityId, const rust::str deviceId)> onAdd,
    rust::Fn<void(int32_t systemAbilityId, const rust::str deviceId)> onRemove) const
{
    sptr<ISystemAbilityStatusChange> listener = new SystemAbilityStatusChangeWrapper(onAdd, onRemove);
    inner_->SubscribeSystemAbility(systemAbilityId, listener);
    return std::make_unique<UnSubscribeSystemAbilityHandler>(systemAbilityId, listener);
}

int32_t SystemAbilityManagerWrapper::AddOnDemandSystemAbilityInfo(
    int32_t systemAbilityId, const rust::str localAbilityManagerName) const
{
    std::u16string s_u16 = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.from_bytes(
        std::string(localAbilityManagerName));
    return inner_->AddOnDemandSystemAbilityInfo(systemAbilityId, s_u16);
}

int32_t SystemAbilityManagerWrapper::UnloadSystemAbility(int32_t systemAbilityId) const
{
    return inner_->UnloadSystemAbility(systemAbilityId);
}

int32_t SystemAbilityManagerWrapper::CancelUnloadSystemAbility(int32_t systemAbilityId) const
{
    return inner_->CancelUnloadSystemAbility(systemAbilityId);
}

int32_t SystemAbilityManagerWrapper::UnloadAllIdleSystemAbility() const
{
    return inner_->UnloadAllIdleSystemAbility();
}

int32_t SystemAbilityManagerWrapper::AddSystemAbility(int32_t systemAbilityId, rust::Box<AbilityStub> ability,
    bool isDistributed, unsigned int dumpFlags, rust::str capability, rust::str permission) const
{
    auto capability_u16 =
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.from_bytes(std::string(capability));
    auto permission_u16 =
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.from_bytes(std::string(permission));

    ISystemAbilityManager::SAExtraProp extra(isDistributed, dumpFlags, capability_u16, permission_u16);
    auto stub = sptr<RemoteServiceStub>::MakeSptr(ability.into_raw());

    return inner_->AddSystemAbility(systemAbilityId, stub);
}

SystemProcessInfo SystemAbilityManagerWrapper::GetSystemProcessInfo(int32_t systemAbilityId) const
{
    OHOS::SystemProcessInfo info;
    inner_->GetSystemProcessInfo(systemAbilityId, info);
    return SystemProcessInfo{
        .processName = info.processName,
        .pid = info.pid,
        .uid = info.uid,
    };
}

rust::Vec<SystemProcessInfo> SystemAbilityManagerWrapper::GetRunningSystemProcess() const
{
    auto infos = std::list<OHOS::SystemProcessInfo>();
    auto res = rust::Vec<SystemProcessInfo>();
    inner_->GetRunningSystemProcess(infos);
    for (auto info : infos) {
        res.push_back(SystemProcessInfo{
            .processName = info.processName,
            .pid = info.pid,
            .uid = info.uid,
        });
    }
    return res;
}

std::unique_ptr<UnSubscribeSystemProcessHandler> SystemAbilityManagerWrapper::SubscribeSystemProcess(
    rust::Fn<void(const OHOS::SamgrRust::SystemProcessInfo &systemProcessInfo)> onStart_,
    rust::Fn<void(const OHOS::SamgrRust::SystemProcessInfo &systemProcessInfo)> onStop_) const
{
    sptr<ISystemProcessStatusChange> listener = new SystemProcessStatusChangeWrapper(nullptr, onStart_, onStop_);
    inner_->SubscribeSystemProcess(listener);
    return std::make_unique<UnSubscribeSystemProcessHandler>(listener);
}

int32_t SystemAbilityManagerWrapper::SendStrategy(
    int32_t type, rust::Vec<int32_t> systemAbilityIds, int32_t level, std::string &action) const
{
    auto v = std::vector<int32_t>();
    for (auto id : systemAbilityIds) {
        v.push_back(id);
    }
    return inner_->SendStrategy(type, v, level, action);
}

RemoteServiceStub::RemoteServiceStub(AbilityStub *ability)
{
    this->inner_ = ability;
}

RemoteServiceStub::~RemoteServiceStub()
{
    auto ability = rust::Box<AbilityStub>::from_raw(this->inner_);
}

int RemoteServiceStub ::OnRemoteRequest(
    uint32_t code, OHOS::MessageParcel &data, OHOS::MessageParcel &reply, OHOS::MessageOption &option)
{
    return inner_->on_remote_request(code, data, reply);
}

int RemoteServiceStub ::OnRemoteDump(
    uint32_t code, OHOS::MessageParcel &data, OHOS::MessageParcel &reply, OHOS::MessageOption &option)
{
    return 0;
}

std::unique_ptr<SystemAbilityManagerWrapper> GetSystemAbilityManager()
{
    auto sm = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    return std::make_unique<SystemAbilityManagerWrapper>(sm);
}

} // namespace SamgrRust
} // namespace OHOS