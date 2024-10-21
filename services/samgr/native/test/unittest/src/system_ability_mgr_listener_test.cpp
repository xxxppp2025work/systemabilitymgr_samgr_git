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

#include "system_ability_mgr_listener_test.h"

#include "test_log.h"
#include "samgr_err_code.h"
#include "sa_status_change_mock.h"
#include "system_ability_manager.h"
#define private public
#include "system_ability_manager_listener.h"

namespace OHOS {
namespace {
constexpr int32_t SAID = 1499;
constexpr int32_t OVERFLOW_TIME = 257;
constexpr int32_t TEST_OVERFLOW_SAID = 99999;
}

void SystemAbilityManagerDumperTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityManagerDumperTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityManagerDumperTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityManagerDumperTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: SubscribeSystemAbility001
 * @tc.desc: test SubscribeSystemAbility, ERR_INVALID_VALUE.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, SubscribeSystemAbility001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    int32_t systemAbilityId = -1;
    const sptr<ISystemAbilityStatusChange> listener;
    int32_t ret = listenerManager->SubscribeSystemAbility(systemAbilityId, listener);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: UnSubscribeSystemAbility001
 * @tc.desc: test UnSubscribeSystemAbility, ERR_INVALID_VALUE.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, UnSubscribeSystemAbility001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    int32_t systemAbilityId = -1;
    const sptr<ISystemAbilityStatusChange> listener;
    int32_t ret = listenerManager->UnSubscribeSystemAbility(systemAbilityId, listener);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: ReportSubscribeOverflow001
 * @tc.desc: ReportSubscribeOverflow001
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrListenerTest, ReportSubscribeOverflow001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    listenerManager->workHandler_ = make_shared<FFRTHandler>("ListenerHandler");
    std::vector<sptr<SaStatusChangeMock>> tmpCallbak;
    sptr<SaStatusChangeMock> callback = nullptr;
    for (int i = 0; i < OVERFLOW_TIME; ++i) {
        callback = new SaStatusChangeMock();
        tmpCallbak.emplace_back(callback);
        listenerManager->SubscribeSystemAbility(TEST_OVERFLOW_SAID, callback);
    }
    for (const auto& callback : tmpCallbak) {
        listenerManager->UnSubscribeSystemAbility(TEST_OVERFLOW_SAID, callback);
    }
}

/**
 * @tc.name: UnSubscribeSystemAbilityDied001
 * @tc.desc: test UnSubscribeSystemAbility with OnRemoteDied
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrListenerTest, UnSubscribeSystemAbilityDied001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SaStatusChangeMock> callback(new SaStatusChangeMock());
    listenerManager->listenerMap_[SAID].push_back({callback, SAID});
    auto& count = listenerManager->subscribeCountMap_[SAID];
    ++count;
    listenerManager->UnSubscribeSystemAbility(callback->AsObject());
}

/**
 * @tc.name: NotifySystemAbilityChanged001
 * @tc.desc: test NotifySystemAbilityChanged.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, NotifySystemAbilityChanged001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    string deviceId = "test";
    int32_t code = 1;
    listenerManager->NotifySystemAbilityChanged(SAID, deviceId, code, nullptr);
    EXPECT_NE(listenerManager, nullptr);
}

/**
 * @tc.name: NotifySystemAbilityChanged002
 * @tc.desc: test NotifySystemAbilityChanged.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, NotifySystemAbilityChanged002, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    string deviceId = "test";
    int32_t code = 1;
    listenerManager->NotifySystemAbilityChanged(SAID, deviceId, code, nullptr);
    EXPECT_NE(listenerManager, nullptr);
}

/**
 * @tc.name: FindSystemAbilityNotify001
 * @tc.desc: test FindSystemAbilityNotify,ERR_OK.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, FindSystemAbilityNotify001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    int32_t pid = 1;
    listenerManager->listenerMap_[SAID].push_back({nullptr, pid});
    string deviceId = "test";
    int32_t code = 1;
    bool res = listenerManager->FindSystemAbilityNotify(SAID, deviceId, code);
    listenerManager->listenerMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: FindSystemAbilityNotify002
 * @tc.desc: test FindSystemAbilityNotify,ERR_OK.
 * @tc.type: FUNC
 * @tc.require: I6NKWX
 */
HWTEST_F(SystemAbilityMgrListenerTest, FindSystemAbilityNotify002, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    listenerManager->listenerMap_.clear();
    string deviceId = "test";
    int32_t code = 1;
    bool res = listenerManager->FindSystemAbilityNotify(SAID, deviceId, code);
    listenerManager->listenerMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: SubscribeSystemProcess001
 * @tc.desc: test SubscribeSystemProcess, listener is not exist in list
 * @tc.type: FUNC
 * @tc.require: I6FDNZ
 */
HWTEST_F(SystemAbilityMgrListenerTest, SubscribeSystemProcess001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    listenerManager->processListenerDeath_ =
        sptr<IRemoteObject::DeathRecipient>(new SystemProcessListenerDeathRecipient());
    listenerManager->processListeners_.clear();
    int32_t ret = listenerManager->SubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: SubscribeSystemProcess002
 * @tc.desc: test SubscribeSystemProcess, listener is exist in list
 * @tc.type: FUNC
 * @tc.require: I6FDNZ
 */
HWTEST_F(SystemAbilityMgrListenerTest, SubscribeSystemProcess002, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    listenerManager->processListenerDeath_ =
        sptr<IRemoteObject::DeathRecipient>(new SystemProcessListenerDeathRecipient());
    listenerManager->processListeners_.clear();
    listenerManager->processListeners_.push_back(listener);
    int32_t ret = listenerManager->SubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: SubscribeSystemProcess003
 * @tc.desc: test SubscribeSystemProcess, processListenerDeath is nullptr
 * @tc.type: FUNC
 * @tc.require: I6LQ18
 */
HWTEST_F(SystemAbilityMgrListenerTest, SubscribeSystemProcess003, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    listenerManager->processListenerDeath_ = nullptr;
    listenerManager->processListeners_.clear();
    listenerManager->processListeners_.push_back(listener);
    int32_t ret = listenerManager->SubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: UnSubscribeSystemProcess001
 * @tc.desc: test UnSubscribeSystemProcess, listener is exist in list
 * @tc.type: FUNC
 * @tc.require: I6FDNZ
 */
HWTEST_F(SystemAbilityMgrListenerTest, UnSubscribeSystemProcess001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> listenerManager =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    listenerManager->processListenerDeath_ =
        sptr<IRemoteObject::DeathRecipient>(new SystemProcessListenerDeathRecipient());
    listenerManager->processListeners_.clear();
    listenerManager->processListeners_.push_back(listener);
    int32_t ret = listenerManager->UnSubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: UnSubscribeSystemProcess002
 * @tc.desc: test UnSubscribeSystemProcess, listener is not exist in list
 * @tc.type: FUNC
 * @tc.require: I6FDNZ
 */
HWTEST_F(SystemAbilityMgrListenerTest, UnSubscribeSystemProcess002, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> systemAbilityListener =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    systemAbilityListener->processListenerDeath_ =
        sptr<IRemoteObject::DeathRecipient>(new SystemProcessListenerDeathRecipient());
    systemAbilityListener->processListeners_.clear();
    int32_t ret = systemAbilityListener->UnSubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: UnSubscribeSystemProcess003
 * @tc.desc: test UnSubscribeSystemProcess, processListenerDeath is nullptr
 * @tc.type: FUNC
 * @tc.require: I6LQ18
 */
HWTEST_F(SystemAbilityMgrListenerTest, UnSubscribeSystemProcess003, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerListener> systemAbilityListener =
        std::make_shared<SystemAbilityManagerListener>();
    sptr<SystemProcessStatusChange> listener = new SystemProcessStatusChange();
    systemAbilityListener->processListenerDeath_ = nullptr;
    systemAbilityListener->processListeners_.clear();
    systemAbilityListener->processListeners_.push_back(listener);
    int32_t ret = systemAbilityListener->UnSubscribeSystemProcess(listener);
    EXPECT_EQ(ret, ERR_OK);
}

} // namespace OHOS