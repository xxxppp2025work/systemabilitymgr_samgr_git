/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef INTERFACES_INNERKITS_SAMGR_INCLUDE_SYSTEM_ABILITY_MANAGER_WRAPPER_H
#define INTERFACES_INNERKITS_SAMGR_INCLUDE_SYSTEM_ABILITY_MANAGER_WRAPPER_H

#include <memory>

#include "cxx.h"
#include "if_system_ability_manager.h"
#include "isystem_process_status_change.h"
#include "remote_object_wrapper.h"
#include "status_change_wrapper.h"

namespace OHOS {
namespace SamgrRust {
struct SAExtraPropWrapper;
struct AbilityStub;
struct SystemProcessInfo;
class SystemAbilityManagerWrapper {
public:
    SystemAbilityManagerWrapper(sptr<ISystemAbilityManager> iSystemAbilityManager);

    std::unique_ptr<IpcRust::IRemoteObjectWrapper> GetSystemAbility(int32_t systemAbilityId) const;
    std::unique_ptr<IpcRust::IRemoteObjectWrapper> CheckSystemAbility(int32_t systemAbilityId) const;
    std::unique_ptr<IpcRust::IRemoteObjectWrapper> LoadSystemAbility(int32_t systemAbilityId, int32_t timeout) const;
    std::unique_ptr<IpcRust::IRemoteObjectWrapper> GetContextManager() const;

    int32_t RemoveSystemAbility(int32_t systemAbilityId) const;

    std::unique_ptr<IpcRust::IRemoteObjectWrapper> GetSystemAbilityWithDeviceId(
        int32_t systemAbilityId, const std::string &deviceId) const;
    std::unique_ptr<IpcRust::IRemoteObjectWrapper> CheckSystemAbilityWithDeviceId(
        int32_t systemAbilityId, const std::string &deviceId) const;
    rust::Vec<rust::String> ListSystemAbilities() const;
    rust::Vec<rust::String> ListSystemAbilitiesWithDumpFlag(unsigned int dumpFlags) const;
    std::unique_ptr<UnSubscribeSystemAbilityHandler> SubscribeSystemAbility(int32_t systemAbilityId,
        rust::Fn<void(int32_t systemAbilityId, const rust::str deviceId)> onAdd,
        rust::Fn<void(int32_t systemAbilityId, const rust::str deviceId)> onRemove) const;
    int32_t AddOnDemandSystemAbilityInfo(int32_t systemAbilityId, const rust::str localAbilityManagerName) const;
    int32_t UnloadSystemAbility(int32_t systemAbilityId) const;
    int32_t CancelUnloadSystemAbility(int32_t systemAbilityId) const;
    int32_t UnloadAllIdleSystemAbility() const;
    SystemProcessInfo GetSystemProcessInfo(int32_t systemAbilityId) const;
    rust::Vec<SystemProcessInfo> GetRunningSystemProcess() const;
    int32_t SendStrategy(int32_t type, rust::Vec<int32_t> systemAbilityIds, int32_t level, std::string &action) const;
    int32_t AddSystemAbility(int32_t systemAbilityId, rust::Box<AbilityStub> ability, bool isDistributed,
        unsigned int dumpFlags, rust::str capability, rust::str permission) const;
    std::unique_ptr<UnSubscribeSystemProcessHandler> SubscribeSystemProcess(
        rust::Fn<void(const OHOS::SamgrRust::SystemProcessInfo &systemProcessInfo)> onStart_,
        rust::Fn<void(const OHOS::SamgrRust::SystemProcessInfo &systemProcessInfo)> onStop_) const;

private:
    sptr<ISystemAbilityManager> inner_;
};

struct RemoteServiceStub : public OHOS::IPCObjectStub {
public:
    explicit RemoteServiceStub(AbilityStub *stub);
    ~RemoteServiceStub();

    int OnRemoteRequest(
        uint32_t code, OHOS::MessageParcel &data, OHOS::MessageParcel &reply, OHOS::MessageOption &option) override;

    int OnRemoteDump(
        uint32_t code, OHOS::MessageParcel &data, OHOS::MessageParcel &reply, OHOS::MessageOption &option) override;

private:
    AbilityStub *inner_;
};

std::unique_ptr<SystemAbilityManagerWrapper> GetSystemAbilityManager();

} // namespace SamgrRust
} // namespace OHOS
#endif