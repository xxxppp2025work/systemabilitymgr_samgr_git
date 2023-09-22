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

#ifndef OHOS_SYSTEM_ABILITY_MANAGER_SYSTEM_PROCESS_MANAGER_H
#define OHOS_SYSTEM_ABILITY_MANAGER_SYSTEM_PROCESS_MANAGER_H

#include <map>
#include <memory>
#include <mutex>
#include <string>

#include "iremote_object.h"
#include "refbase.h"
#include "sa_profiles.h"
#include "schedule/system_ability_state_scheduler.h"

namespace OHOS {
class SystemProcessManager : public virtual RefBase {
public:
    virtual ~SystemProcessManager();
    static sptr<SystemProcessManager> GetInstance();
    int32_t Init(std::shared_ptr<SystemAbilityStateScheduler>& scheduler);
    int32_t AddSystemProcess(const std::u16string& procName,
        const sptr<IRemoteObject>& procObject);
    int32_t RemoveSystemProcess(const sptr<IRemoteObject>& procObject);
    sptr<IRemoteObject> GetSystemProcess(const std::u16string& procName);
    int32_t StartSystemProcess(const std::u16string& procName,
        int32_t systemAbilityId, const OnDemandEvent& event);
    int32_t RemoveStartingSystemProcess(const std::u16string& procName);

    int32_t GetSystemProcessInfo(int32_t systemAbilityId, SystemProcessInfo& systemProcessInfo);
    int32_t GetRunningSystemProcess(std::list<SystemProcessInfo>& systemProcessInfos);
    int32_t SubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener);
    int32_t UnSubscribeSystemProcess(const sptr<ISystemProcessStatusChange>& listener);
private:
    SystemProcessManager();
    bool IsSystemProcessStarting(const std::u16string& procName);
    bool AddStartingSystemProcess(const std::u16string& procName, int64_t beginTime);
    int32_t DoAddSystemProcess(const std::u16string& procName, const sptr<IRemoteObject>& procObject);
    int32_t DoRemoveSystemProcess(const sptr<IRemoteObject>& procObject, std::u16string& processName);
    int32_t StartDynamicSystemProcess(const std::u16string& name,
        int32_t systemAbilityId, const OnDemandEvent& event);

    static std::mutex instanceLock;
    static sptr<SystemProcessManager> instance;
    std::mutex systemProcessMapLock_;
    std::map<std::u16string, sptr<IRemoteObject>> systemProcessMap_;
    std::mutex startingProcessMapLock_;
    std::map<std::u16string, int64_t> startingProcessMap_;
    sptr<IRemoteObject::DeathRecipient> systemProcessDeath_;

    std::shared_ptr<SystemAbilityStateScheduler> abilityStateScheduler_;
};
} // namespace OHOS

#endif // !defined(OHOS_SYSTEM_ABILITY_MANAGER_SYSTEM_PROCESS_MANAGER_H)