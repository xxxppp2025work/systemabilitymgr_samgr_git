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
#ifndef OHOS_DISTRIBUTED_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H
#define OHOS_DISTRIBUTED_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H

#include <memory>

#include "common_event_subscriber.h"
#include "icollect_plugin.h"
#include "event_handler.h"

namespace OHOS {
class ScreenEventStatusCollect : public ICollectPlugin {
public:
    explicit ScreenEventStatusCollect(const sptr<IReport>& report);
    ~ScreenEventStatusCollect() = default;

    int32_t OnStart() override;
    int32_t OnStop() override;
    bool AddScreenChangeListener();
private:
    std::shared_ptr<AppExecFwk::EventHandler> commonHandler_;
    std::shared_ptr<EventFwk::CommonEventSubscriber> commonEventSubscriber = nullptr;
    bool IsCesReady();
};

class CommonHandler : public AppExecFwk::EventHandler {
    public:
        CommonHandler(const std::shared_ptr<AppExecFwk::EventRunner>& runner,
            const sptr<ScreenEventStatusCollect>& collect) : AppExecFwk::EventHandler(runner), screenCollect_(collect) {}
        ~CommonHandler() = default;
        void ProcessEvent(const OHOS::AppExecFwk::InnerEvent::Pointer& event) override;

    private:
        sptr<ScreenEventStatusCollect> screenCollect_;
};

class ScreenEventStatusSubscriber : public EventFwk::CommonEventSubscriber {
public:
    ScreenEventStatusSubscriber(const EventFwk::CommonEventSubscribeInfo &subscribeInfo,
        ScreenEventStatusCollect &collect);
    ~ScreenEventStatusSubscriber() override = default;
    /**
     * @brief The OnReceiveEvent callback.
     *
     * @param data The data.
     */
    void OnReceiveEvent(const EventFwk::CommonEventData &data) override;
private:
    ScreenEventStatusCollect collect_;
};
} // namespace OHOS
#endif // OHOS_DISTRIBUTED_ABILITY_MANAGER_COMMON_EVENT_COLLECT_H