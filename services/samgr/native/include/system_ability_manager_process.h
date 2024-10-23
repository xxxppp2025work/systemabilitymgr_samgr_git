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

#ifndef SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_PROCESS_H
#define SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_PROCESS_H

#include <mutex>
#include <map>
#include <string>
#include <cinttypes>

#include "isystem_ability_status_change.h"
#include "datetime_ex.h"
#include "sa_profiles.h"
#include "schedule/system_ability_state_context.h"
#include "isystem_process_status_change.h"

namespace OHOS {
class SystemAbilityManagerProcess {
public:
    SystemAbilityManagerProcess();
    sptr<IRemoteObject> GetSystemProcess(const std::u16string& procName);
    bool IsExitProcessByProcessName(const std::u16string& procName);
    int32_t AddSystemProcess(const std::u16string& procName, const sptr<IRemoteObject>& procObject);
    int32_t RemoveSystemProcess(const sptr<IRemoteObject>& procObject, std::u16string& processName);
    int32_t StartingSystemProcess(const std::u16string& procName, int32_t systemAbilityId, const OnDemandEvent& event);
    int32_t StartingSystemProcessLocked(const std::u16string& procName, int32_t systemAbilityId,
        const OnDemandEvent& event);
    int32_t StartDynamicSystemProcess(const std::u16string& name, int32_t systemAbilityId, const OnDemandEvent& event);
    size_t GetProcessSize();
    void RemoveStartingProcess(const std::u16string& name);
    void IpcDumpAllProcess(int32_t fd, int32_t cmd);
private:
    bool IsInitBootFinished();
    sptr<IRemoteObject::DeathRecipient> systemProcessDeath_;

    std::mutex systemProcessMapLock_;
    std::map<std::u16string, sptr<IRemoteObject>> systemProcessMap_;
    std::mutex startingProcessMapLock_;
    std::map<std::u16string, int64_t> startingProcessMap_;
};
} // namespace OHOS

#endif // !defined(SERVICES_SAMGR_NATIVE_INCLUDE_SYSTEM_ABILITY_MANAGER_PROCESS_H)
