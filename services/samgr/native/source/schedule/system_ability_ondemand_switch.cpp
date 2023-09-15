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

#include "schedule/system_ability_ondemand_switch.h"

#include "datetime_ex.h"
#include "parameter.h"
#include "parameters.h"
#include "sam_log.h"
#include "system_ability_manager.h"

namespace OHOS {
namespace {
constexpr const char* ONDEMAND_SWITCH_PARAM = "persist.samgr.perf.ondemand";
}

IMPLEMENT_SINGLE_INSTANCE(SystemAbilityOndemandSwitch);

void SystemAbilityOndemandSwitch::Init()
{
    auto callback = [](const char *key, const char *value, void *context) {
        SystemAbilityOndemandSwitch::GetInstance().OnSwitchStateChanged();
    };
    int ret = WatchParameter(ONDEMAND_SWITCH_PARAM, callback, nullptr);
    HILOGD("WatchParameter ret: %{public}d", ret);
}

void SystemAbilityOndemandSwitch::OnSwitchStateChanged()
{
    std::unique_lock<std::shared_mutex> writeLock(ondemandSwitchLock_);
    isOndemandSwitchEnable_ = system::GetBoolParameter(ONDEMAND_SWITCH_PARAM, true);
    if (!isOndemandSwitchEnable_) {
        LoadAllOndemandSA();
    }
}

void SystemAbilityOndemandSwitch::LoadAllOndemandSA()
{
    int64_t begin = GetTickCount();
    std::list<int32_t> saIds = SystemAbilityManager::GetInstance()->GetAllOndemandSa();
    HILOGI("not loaded ondemand SA size: %{public}zu", saIds.size());
    sptr<ISystemAbilityLoadCallback> callback(new SystemAbilityLoadCallbackStub());
    for (auto saId : saIds) {
        HILOGI("load ondemand SA: %{public}d", saId);
        SystemAbilityManager::GetInstance()->LoadSystemAbility(saId, callback);
    }
    HILOGI("[PerformanceTest] LoadAllOndemandSA spend %{public}lld ms", GetTickCount() - begin);
}

bool SystemAbilityOndemandSwitch::IsOndemandSwitchEnable()
{
    std::shared_lock<std::shared_mutex> readLock(ondemandSwitchLock_);
    return isOndemandSwitchEnable_;
}
} // namespace OHOS