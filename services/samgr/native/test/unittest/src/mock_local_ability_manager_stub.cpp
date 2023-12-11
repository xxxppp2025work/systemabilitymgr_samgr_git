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

#include "mock_local_ability_manager_stub.h"

namespace OHOS {
int32_t MockLocalAbilityManagerStub::OnRemoteRequest(uint32_t code, MessageParcel& data,
    MessageParcel& reply, MessageOption& option)
{
    return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
}
    
bool MockLocalAbilityManagerStub::StartAbility(int32_t systemAbilityId, const std::string& eventStr)
{
    return false;
}

bool MockLocalAbilityManagerStub::StopAbility(int32_t systemAbilityId, const std::string& eventStr)
{
    return false;
}

bool MockLocalAbilityManagerStub::ActiveAbility(int32_t systemAbilityId,
    const nlohmann::json& activeReason)
{
    return false;
}

bool MockLocalAbilityManagerStub::IdleAbility(int32_t systemAbilityId,
    const nlohmann::json& idleReason, int32_t& delayTime)
{
    return false;
}

bool MockLocalAbilityManagerStub::SendStrategyToSA(int32_t type, int32_t systemAbilityId,
    int32_t level, std::string& action)
{
    return true;
}
}
