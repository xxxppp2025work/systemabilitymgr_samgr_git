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

#include "system_ability_controller.h"

#include "sam_log.h"
#include "sa_profiles.h"
#include "system_ability_manager.h"

using namespace std;

namespace OHOS {
void SystemAbilityController::ProcessOnDemandEvents(const vector<OnDemandEvent>& event)
{
    HILOGI("SystemAbilityController::ProcessEvent eventId:{public}%d name:{public}%s value:{public}%s",
        event.eventId, event.name.c_str(), event.value.c_str());
}

}  // namespace OHOS
