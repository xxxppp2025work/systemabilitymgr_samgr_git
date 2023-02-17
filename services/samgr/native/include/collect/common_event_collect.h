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
#ifndef SYSTEM_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H
#define SYSTEM_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H

#include <memory>
#include <mutex>

#include "common_event_subscriber.h"
#include "icollect_plugin.h"
#include "iremote_object.h"
#include "event_handler.h"

namespace OHOS {
class CommonEventStatusCollect : public ICollectPlugin, public std::enable_shared_from_this<CommonEventStatusCollect> {
public:
    explicit CommonEventStatusCollect(const sptr<IReport>& report);
    ~CommonEventStatusCollect() = default;

    int32_t OnStart() override;
    int32_t OnStop() override;
    void init(const std::list<SaProfile>& saProfiles);
    bool AddCommonListener();
private:
    bool IsCesReady();
    bool IsCommonEvent(const OnDemandEvent& event);
    std::shared_ptr<EventFwk::CommonEventSubscriber> CreateCommonEventSubscriber();
    sptr<IRemoteObject::DeathRecipient> commonEventDeath_;
    std::vector<std::string> commonNames_;
    std::shared_ptr<AppExecFwk::EventHandler> workHandler_;
    std::shared_ptr<EventFwk::CommonEventSubscriber> commonEventSubscriber = nullptr;
};

class CommonHandler : public AppExecFwk::EventHandler {
    public:
        CommonHandler(const std::shared_ptr<AppExecFwk::EventRunner>& runner,
            const sptr<CommonEventStatusCollect>& collect)
            :AppExecFwk::EventHandler(runner), commonCollect_(collect) {}
        ~CommonHandler() = default;
        void ProcessEvent(const OHOS::AppExecFwk::InnerEvent::Pointer& event) override;

    private:
        sptr<CommonEventStatusCollect> commonCollect_;
};

class CommonEventStatusSubscriber : public EventFwk::CommonEventSubscriber {
public:
    CommonEventStatusSubscriber(const EventFwk::CommonEventSubscribeInfo &subscribeInfo,
        const std::shared_ptr<CommonEventStatusCollect> &collect);
    ~CommonEventStatusSubscriber() override = default;
    /**
     * @brief The OnReceiveEvent callback.
     *
     * @param data The data.
     */
    void JudgeAction(const std::string action);
    void OnReceiveEvent(const EventFwk::CommonEventData &data) override;
private:
    std::set<std::string> commonState_;
    std::shared_ptr<CommonEventStatusCollect> collect_;
    std::mutex commonStateLock_;
};

class CommonEventDeathRecipient : public IRemoteObject::DeathRecipient {
public:
    void OnRemoteDied(const wptr<IRemoteObject>& remote) override;
    explicit CommonEventDeathRecipient(const std::shared_ptr<AppExecFwk::EventHandler>& handler) : handler_(handler) {}
    ~CommonEventDeathRecipient() override = default;
private:
    std::shared_ptr<AppExecFwk::EventHandler> handler_;
};
} // namespace OHOS
#endif // SYSTEM_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H