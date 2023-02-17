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

#include "ability_death_recipient.h"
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
constexpr uint32_t INIT_EVENT = 10;
constexpr uint32_t COMMON_DIED_EVENT = 11;
constexpr int64_t DELAY_TIME = 1000;
}

CommonEventStatusCollect::CommonEventStatusCollect(const sptr<IReport>& report)
    : ICollectPlugin(report)
{
}

int32_t CommonEventStatusCollect::OnStart()
{
    HILOGI("CommonEventStatusCollect OnStart called");
    std::shared_ptr<EventHandler> handler = EventHandler::Current();
    if (handler == nullptr) {
        HILOGW("CommonEventStatusCollect current handler is nullptr");
        return ERR_INVALID_VALUE;
    }
    workHandler_ = std::make_shared<CommonHandler>(handler->GetEventRunner(), this);
    commonEventDeath_ = sptr<IRemoteObject::DeathRecipient>(new CommonEventDeathRecipient(workHandler_));
    workHandler_->SendEvent(INIT_EVENT);
    return ERR_OK;
}

int32_t CommonEventStatusCollect::OnStop()
{
    if (workHandler_ != nullptr) {
        workHandler_->SetEventRunner(nullptr);
        workHandler_ = nullptr;
    }
    return ERR_OK;
}

void CommonEventStatusCollect::init(const std::list<SaProfile>& onDemandSaProfiles)
{
    for (auto& profile : onDemandSaProfiles) {
        for (auto iterStart = profile.startOnDemand.begin(); iterStart != profile.startOnDemand.end(); iterStart++) {
            if (IsCommonEvent(*iterStart)) {
                commonNames_.push_back(iterStart->name);
            }
        }
        for (auto iterStop = profile.stopOnDemand.begin(); iterStop != profile.stopOnDemand.end(); iterStop++) {
            if (IsCommonEvent(*iterStop)) {
                commonNames_.push_back(iterStop->name);
            }
        }
    }
}

bool CommonEventStatusCollect::AddCommonListener()
{
    if (IsCesReady()) {
        HILOGI("CommonEventStatusCollect AddCommonListener ces is ready");
        std::shared_ptr<CommonEventStatusCollect> CommonEventstatusCollect
            = std::make_shared<CommonEventStatusCollect>(*this);
        commonEventSubscriber = CommonEventstatusCollect->CreateCommonEventSubscriber();
        return EventFwk::CommonEventManager::SubscribeCommonEvent(commonEventSubscriber);
    }
    return false;
}

std::shared_ptr<EventFwk::CommonEventSubscriber> CommonEventStatusCollect::CreateCommonEventSubscriber()
{
    EventFwk::MatchingSkills skill = EventFwk::MatchingSkills();
    for (auto& commonName : commonNames_) {
        skill.AddEvent(commonName);
    }
    EventFwk::CommonEventSubscribeInfo info(skill);
    return std::make_shared<CommonEventStatusSubscriber>(info, shared_from_this());
}

bool CommonEventStatusCollect::IsCesReady()
{
    auto cesProxy = SystemAbilityManager::GetInstance()->CheckSystemAbility(
        COMMON_EVENT_SERVICE_ID);
    if (cesProxy != nullptr) {
        IPCObjectProxy* proxy = reinterpret_cast<IPCObjectProxy*>(cesProxy.GetRefPtr());
        if (commonEventDeath_ != nullptr) {
            cesProxy->AddDeathRecipient(commonEventDeath_);
        }
        // make sure the proxy is not dead
        if (proxy != nullptr && !proxy->IsObjectDead()) {
            return true;
        }
    }
    return false;
}

bool CommonEventStatusCollect::IsCommonEvent(const OnDemandEvent& event)
{
    return event.eventId == COMMON_EVENT;
}

void CommonHandler::ProcessEvent(const InnerEvent::Pointer& event)
{
    if (commonCollect_ == nullptr || event == nullptr) {
        HILOGE("CommonEventStatusCollect ProcessEvent collect or event is null!");
        return;
    }
    auto eventId = event->GetInnerEventId();
    if (eventId != INIT_EVENT && eventId != COMMON_DIED_EVENT) {
        HILOGE("CommonEventStatusCollect ProcessEvent error event code!");
        return;
    }
    if (!commonCollect_->AddCommonListener()) {
        HILOGW("CommonEventStatusCollect AddCommonListener retry");
        SendEvent(INIT_EVENT, DELAY_TIME);
    }
    HILOGI("CommonEventStatusCollect AddCommonListener success");
}

CommonEventStatusSubscriber::CommonEventStatusSubscriber(const EventFwk::CommonEventSubscribeInfo& subscribeInfo,
    const std::shared_ptr<CommonEventStatusCollect>& collect)
    :EventFwk::CommonEventSubscriber(subscribeInfo), collect_(collect) {}

void CommonEventStatusSubscriber::OnReceiveEvent(const EventFwk::CommonEventData& data)
{
    const std::string action = data.GetWant().GetAction();
    HILOGI("OnReceiveEvent get action: %{public}s", action.c_str());
    JudgeAction(action);
    OnDemandEvent event = { COMMON_EVENT, action, ""};
    collect_->ReportEvent(event);
}

void CommonEventStatusSubscriber::JudgeAction(const std::string action)
{
    std::lock_guard<std::mutex> autoLock(commonStateLock_);
    if (action == EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_ON) {
        commonState_.insert(EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_ON);
        commonState_.erase(EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_OFF);
    } else if (action == EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_OFF) {
        commonState_.insert(EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_OFF);
        commonState_.erase(EventFwk::CommonEventSupport::COMMON_EVENT_SCREEN_ON);
    } else if (action == EventFwk::CommonEventSupport::COMMON_EVENT_CHARGING) {
        commonState_.insert(EventFwk::CommonEventSupport::COMMON_EVENT_CHARGING);
        commonState_.erase(EventFwk::CommonEventSupport::COMMON_EVENT_DISCHARGING);
    } else if (action == EventFwk::CommonEventSupport::COMMON_EVENT_DISCHARGING) {
        commonState_.insert(EventFwk::CommonEventSupport::COMMON_EVENT_DISCHARGING);
        commonState_.erase(EventFwk::CommonEventSupport::COMMON_EVENT_CHARGING);
    }
}

void CommonEventDeathRecipient::OnRemoteDied(const wptr<IRemoteObject>& remote)
{
    HILOGI("RemoteCallbackDeathRecipient called!");
    if (handler_ != nullptr) {
        handler_->SendEvent(COMMON_DIED_EVENT, DELAY_TIME);
    }
    HILOGD("RemoteCallbackDeathRecipient death notice success");
}
} // namespace OHOS