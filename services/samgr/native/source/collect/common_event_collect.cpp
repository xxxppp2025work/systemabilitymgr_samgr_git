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

#include "common_event_collect.h"
#include "common_event_manager.h"
#include "common_event_support.h"
#include "matching_skills.h"
#include "want.h"
#include "sam_log.h"
#include "sa_profiles.h"
#include "system_ability_definition.h"
#include "system_ability_manager.h"

using namespace OHOS::AppExecFwk;
namespace OHOS {
namespace {
const std::string SA_TAG_COMMONEVENT_EVENT = "commonevent";
constexpr uint32_t INIT_EVENT = 10;
constexpr int64_t DELAY_TIME = 1000;
}
ScreenEventStatusSubscriber::ScreenEventStatusSubscriber(const EventFwk::CommonEventSubscribeInfo &subscribeInfo,
    const std::shared_ptr<ScreenEventStatusCollect> &collect) : EventFwk::CommonEventSubscriber(subscribeInfo), collect_(collect) {}

void ScreenEventStatusSubscriber::OnReceiveEvent(const EventFwk::CommonEventData &data)
{
    const std::string action = data.GetWant().GetAction();
    HILOGD("OnReceiveEvent get action: %{public}s", action.c_str());
    OnDemandEvent event = { COMMON_EVENT, action, ""};
    collect_->ReportEvent(event);
}

bool ScreenEventStatusCollect::IsCommonEvent(const OnDemandEvent& ev)
{
    return ev.eventId == COMMON_EVENT;
}

bool ScreenEventStatusCollect::IsCesReady()
{
    auto cesProxy = SystemAbilityManager::GetInstance()->CheckSystemAbility(
        COMMON_EVENT_SERVICE_ID);
    if (cesProxy != nullptr) {
        IPCObjectProxy* proxy = reinterpret_cast<IPCObjectProxy*>(cesProxy.GetRefPtr());
        // make sure the proxy is not dead
        if (proxy != nullptr && !proxy->IsObjectDead()) {
            return true;
        }
    }
    return false;
}

std::shared_ptr<EventFwk::CommonEventSubscriber> ScreenEventStatusCollect::CreateScreenEventSubscriber()
{
    HILOGI("CreateScreenEventSubscriber called");
    EventFwk::MatchingSkills skill = EventFwk::MatchingSkills();
    for (auto& commonName : commonNames_) {
        skill.AddEvent(commonName);
    }
    EventFwk::CommonEventSubscribeInfo info(skill);
    std::shared_ptr<ScreenEventStatusCollect> screenEventstatusCollect(this);
    return std::make_shared<ScreenEventStatusSubscriber>(info, screenEventstatusCollect);
}

ScreenEventStatusCollect::ScreenEventStatusCollect(const sptr<IReport>& report, const sptr<DeviceStatusCollectManager> & deviceStatusCollectManager)
    : ICollectPlugin(report), deviceStatusCollectManager_(deviceStatusCollectManager)
{
}

int32_t ScreenEventStatusCollect::OnStart()
{
    HILOGI("ScreenEventStatusCollect OnStart called");
    std::shared_ptr<EventHandler> handler = EventHandler::Current();
    if (handler == nullptr) {
        return ERR_INVALID_VALUE;
    }
    commonHandler_ = std::make_shared<CommonHandler>(handler->GetEventRunner(), this);
    commonHandler_->SendEvent(INIT_EVENT);
    return ERR_OK;
}

int32_t ScreenEventStatusCollect::OnStop()
{
    if (commonHandler_ != nullptr) {
        commonHandler_->SetEventRunner(nullptr);
        commonHandler_ = nullptr;
    }
    return ERR_OK;
}

bool ScreenEventStatusCollect::AddScreenChangeListener()
{
    HILOGI("ScreenEventStatusCollect AddScreenChangeListener called");
    if (IsCesReady()) {
        HILOGI("Ces is Ready");
        for (auto& profile : deviceStatusCollectManager_->onDemandSaProfiles_) {
            for (auto iterStart = profile.startOnDemand.begin(); iterStart != profile.startOnDemand.end(); iterStart++) {
                if (IsCommonEvent(*iterStart)) {
                    commonNames_.push_back(iterStart->name);
                }
            }
        }
        this->commonEventSubscriber = CreateScreenEventSubscriber();
        return EventFwk::CommonEventManager::SubscribeCommonEvent(this->commonEventSubscriber);
    }
    return false;
}

void CommonHandler::ProcessEvent(const InnerEvent::Pointer& event)
{
    if (screenCollect_ == nullptr || event == nullptr) {
        HILOGE("ScreenEventStatusCollect ProcessEvent collect or event is null!");
        return;
    }
    auto eventId = event->GetInnerEventId();
    if (eventId != INIT_EVENT) {
        HILOGE("ScreenEventStatusCollect ProcessEvent error event code!");
        return;
    }
    if (!screenCollect_->AddScreenChangeListener()) {
        HILOGW("ScreenEventStatusCollect AddScreenChangeListener retry");
        SendEvent(INIT_EVENT, DELAY_TIME);
    }
    HILOGI("ScreenEventStatusCollect AddScreenChangeListener success");
}
} // namespace OHOS