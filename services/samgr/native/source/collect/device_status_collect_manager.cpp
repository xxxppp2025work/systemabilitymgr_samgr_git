/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "device_status_collect_manager.h"

#include "datetime_ex.h"
#include "device_networking_collect.h"
#include "common_event_collect.h"
#include "sam_log.h"
#include "system_ability_manager.h"

namespace OHOS {
void DeviceStatusCollectManager::Init() 
{
    if (collectHandler_ != nullptr) {
        HILOGW("DeviceStatusCollectManager already Init");
        return;
    }
    HILOGI("DeviceStatusCollectManager Init begin");
    auto runner = AppExecFwk::EventRunner::Create("collect");
    collectHandler_ = std::make_shared<AppExecFwk::EventHandler>(runner);
    sptr<ICollectPlugin> networkingCollect = new DeviceNetworkingCollect(this);
    sptr<ICollectPlugin> eventStatuscollect = new ScreenEventStatusCollect(this);
    collectPluginMap_[DEVICE_ONLINE] = networkingCollect; // 存id->report
    collectPluginMap_[COMMON_EVENENT] = eventStatuscollect;
    StartCollect(); // 将collectPluginMap_存储的一个个执行onstar()
    HILOGI("DeviceStatusCollectManager Init end");
}

void DeviceStatusCollectManager::UnInit()
{
    for (auto& iter : collectPluginMap_) {
        iter.second->OnStop();
    }
    collectPluginMap_.clear();

    if (collectHandler_ != nullptr) {
        collectHandler_->SetEventRunner(nullptr);
        collectHandler_ = nullptr;
    }
}

void DeviceStatusCollectManager::StartCollect()
{
    HILOGI("DeviceStatusCollectManager OnStart begin");
    if (collectHandler_ == nullptr) {
        return;
    }
    auto callback = [this] () {
        for (auto& iter : collectPluginMap_) {
            iter.second->OnStart();
        }
    };
    collectHandler_->PostTask(callback);
}

void DeviceStatusCollectManager::ReportEvent(const OnDemandEvent& event)
{
    if (collectHandler_ == nullptr) {
        return;
    }

    auto callback = [event] () {
        SystemAbilityManager::GetInstance()->ProcessOnDemandEvent(event);
    };
    collectHandler_->PostTask(callback);
}
}  //namespace OHOS
