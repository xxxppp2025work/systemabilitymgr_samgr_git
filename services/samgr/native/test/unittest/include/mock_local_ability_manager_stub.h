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

#ifndef SAMGR_NATIVE_TEST_UNITTEST_INCLUDE_MOCK_LOCAL_ABILITY_MANAGER_STUB_H
#define SAMGR_NATIVE_TEST_UNITTEST_INCLUDE_MOCK_LOCAL_ABILITY_MANAGER_STUB_H

#include "ipc_object_stub.h"
#include "refbase.h"
#include "if_local_ability_manager.h"

namespace OHOS {
class MockLocalAbilityManagerStub : public IRemoteStub<ILocalAbilityManager> {
public:
    MockLocalAbilityManagerStub() = default;
    ~MockLocalAbilityManagerStub() = default;
    int32_t OnRemoteRequest(uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option) override;
    bool StartAbility(int32_t systemAbilityId, const std::string& eventStr) override;
    bool StopAbility(int32_t systemAbilityId, const std::string& eventStr) override;
    bool ActiveAbility(int32_t systemAbilityId,
        const nlohmann::json& activeReason) override;
    bool IdleAbility(int32_t systemAbilityId,
        const nlohmann::json& idleReason, int32_t& delayTime) override;
    bool SendStrategyToSA(int32_t type, int32_t systemAbilityId, int32_t level, std::string& action) override;
};
}
#endif /* SAMGR_NATIVE_TEST_UNITTEST_INCLUDE_MOCK_LOCAL_ABILITY_MANAGER_STUB_H */