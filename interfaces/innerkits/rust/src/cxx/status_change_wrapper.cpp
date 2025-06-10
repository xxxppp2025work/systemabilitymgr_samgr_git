// Copyright (C) 2024 Huawei Device Co., Ltd.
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

#include "status_change_wrapper.h"

#include <algorithm>
#include <memory>
#include <vector>

#include "cxx.h"
#include "iservice_registry.h"
#include "wrapper.rs.h"
namespace OHOS {
namespace SamgrRust {
SystemAbilityStatusChangeWrapper::SystemAbilityStatusChangeWrapper(rust::Box<SubscribeSystemAbilityCallback> inner)
    : inner_(std::move(inner))
{
}

void SystemAbilityStatusChangeWrapper::OnAddSystemAbility(int32_t systemAbilityId, const std::string &deviceId)
{
    inner_->on_add(systemAbilityId, rust::string(deviceId));
}

void SystemAbilityStatusChangeWrapper::OnRemoveSystemAbility(int32_t systemAbilityId, const std::string &deviceId)
{
    inner_->on_remove(systemAbilityId, rust::string(deviceId));
}

SystemProcessStatusChangeWrapper::SystemProcessStatusChangeWrapper(
    const sptr<IRemoteObject> &impl, rust::box<SubscribeSystemProcessCallback> inner)
    : IRemoteProxy<ISystemProcessStatusChange>(impl), inner_(std::move(inner))
{
}

void SystemProcessStatusChangeWrapper::OnSystemProcessStarted(OHOS::SystemProcessInfo &systemProcessInfo)
{
    auto info = OHOS::SamgrRust::SystemProcessInfo{
        .process_name = systemProcessInfo.processName,
        .pid = systemProcessInfo.pid,
        .uid = systemProcessInfo.uid,
    };
    inner_->on_start(info);
}
void SystemProcessStatusChangeWrapper::OnSystemProcessStopped(OHOS::SystemProcessInfo &systemProcessInfo)
{
    auto info = OHOS::SamgrRust::SystemProcessInfo{
        .process_name = systemProcessInfo.processName,
        .pid = systemProcessInfo.pid,
        .uid = systemProcessInfo.uid,
    };
    inner_->on_stop(info);
}

UnSubscribeSystemAbilityHandler::UnSubscribeSystemAbilityHandler(
    int32_t systemAbilityId, sptr<ISystemAbilityStatusChange> listener)
{
    this->said_ = systemAbilityId;
    this->listener_ = listener;
}

void UnSubscribeSystemAbilityHandler::UnSubscribe()
{
    SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager()->UnSubscribeSystemAbility(said_, listener_);
}

UnSubscribeSystemProcessHandler::UnSubscribeSystemProcessHandler(sptr<ISystemProcessStatusChange> listener)
{
    this->listener_ = listener;
}

void UnSubscribeSystemProcessHandler::UnSubscribe()
{
    SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager()->UnSubscribeSystemProcess(listener_);
}

} // namespace SamgrRust
} // namespace OHOS