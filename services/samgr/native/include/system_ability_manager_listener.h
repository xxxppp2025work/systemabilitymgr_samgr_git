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

#ifndef SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_LISTENER_H
#define SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_LISTENER_H

#include <map>
#include <mutex>
#include <shared_mutex>
#include <set>
#include <list>

#include "ffrt_handler.h"
#include "isystem_ability_status_change.h"
#include "schedule/system_ability_state_context.h"
#include "isystem_process_status_change.h"

namespace OHOS {
enum ListenerState {
    INIT = 0,
    NOTIFIED,
};

struct SAListener {
    sptr<ISystemAbilityStatusChange> listener;
    int32_t callingPid;
    ListenerState state = ListenerState::INIT;
    SAListener(sptr<ISystemAbilityStatusChange> lst, int32_t cpid, ListenerState sta = ListenerState::INIT)
        : listener(lst), callingPid(cpid), state(sta)
    {}
};

class SystemAbilityManagerListener {
public:
    SystemAbilityManagerListener();
    void CleanFfrt();
    void SetFfrt();
    void NotifySystemAbilityChanged(int32_t systemAbilityId, const std::string& deviceId, int32_t code,
        const sptr<ISystemAbilityStatusChange>& listener);
    void NotifySystemAbilityAddedBySync(int32_t systemAbilityId, const sptr<ISystemAbilityStatusChange>& listener);
    int32_t FindSystemAbilityNotify(int32_t systemAbilityId, int32_t code);
    int32_t FindSystemAbilityNotify(int32_t systemAbilityId, const std::string& deviceId, int32_t code);
    void RefreshListenerState(int32_t systemAbilityId);
    void UnSubscribeSystemAbilityLocked(std::list<SAListener>& listenerList, const sptr<IRemoteObject>& listener);
    int32_t UnSubscribeSystemAbility(int32_t systemAbilityId, const sptr<ISystemAbilityStatusChange>& listener);
    int32_t SubscribeSystemAbility(int32_t systemAbilityId, const sptr<ISystemAbilityStatusChange>& listener);
    void UnSubscribeSystemAbility(const sptr<IRemoteObject>& remoteObject);
    void CheckListenerNotify(int32_t systemAbilityId, const sptr<ISystemAbilityStatusChange>& listener);
    void NotifyProcessStarted(const std::shared_ptr<SystemProcessContext>& processContext);
    void NotifyProcessStopped(const std::shared_ptr<SystemProcessContext>& processContext);
    int32_t SubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener);
    int32_t UnSubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener);

private:
    bool CheckInputSysAbilityId(int32_t systemAbilityId);

    sptr<IRemoteObject::DeathRecipient> abilityStatusDeath_;
    std::mutex listenerMapLock_;
    std::map<int32_t, std::list<SAListener>> listenerMap_;
    std::map<int32_t, int32_t> subscribeCountMap_;
    std::shared_ptr<FFRTHandler> listenerHandler_;
    std::shared_mutex listenerSetLock_;
    std::list<sptr<ISystemProcessStatusChange>> processListeners_;
    sptr<IRemoteObject::DeathRecipient> processListenerDeath_;
};
} // namespace OHOS

#endif // !defined(SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_LISTENER_H)