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

#include "system_ability_mgr_process_test.h"

#include "test_log.h"
#include "samgr_err_code.h"
#include "sa_status_change_mock.h"
#include "system_ability_manager.h"
#define private public
#include "system_ability_manager_process.h"

namespace OHOS {
namespace {
constexpr int32_t SAID = 1499;
constexpr int32_t OVERFLOW_TIME = 257;
constexpr int32_t TEST_OVERFLOW_SAID = 99999;
}

void SystemAbilityManagerProcessTest::SetUpTestCase()
{
    DTEST_LOG << "SetUpTestCase" << std::endl;
}

void SystemAbilityManagerProcessTest::TearDownTestCase()
{
    DTEST_LOG << "TearDownTestCase" << std::endl;
}

void SystemAbilityManagerProcessTest::SetUp()
{
    DTEST_LOG << "SetUp" << std::endl;
}

void SystemAbilityManagerProcessTest::TearDown()
{
    DTEST_LOG << "TearDown" << std::endl;
}

/**
 * @tc.name: GetSystemProcess001
 * @tc.desc: test GetSystemProcess.
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, GetSystemProcess001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    std::u16string procName;
    sptr<IRemoteObject> ret = GetSystemProcess(procName);
    EXPECT_EQ(ret, nullptr);
}

/**
 * @tc.name: AddSystemProcess001
 * @tc.desc: test AddSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, AddSystemProcess001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"";
    int32_t res = processManager->AddSystemProcess(procName, testAbility);
    processManager->startingProcessMap_.clear();
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemProcess002
 * @tc.desc: test AddSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, AddSystemProcess002, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(nullptr);
    u16string procName = u"proname";
    int32_t res = processManager->AddSystemProcess(procName, testAbility);
    processManager->startingProcessMap_.clear();
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemProcess003
 * @tc.desc: test AddSystemProcess success, after add,process found
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, AddSystemProcess003, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proTest";
    int32_t res = processManager->AddSystemProcess(procName, testAbility);
    EXPECT_EQ(res, ERR_OK);
    sptr<IRemoteObject> resObj = processManager->GetSystemProcess(procName);
    EXPECT_NE(resObj, nullptr);
}

/**
 * @tc.name: RemoveSystemProcess001
 * @tc.desc: test RemoveSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, RemoveSystemProcess001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(nullptr);
    int32_t res = processManager->RemoveSystemProcess(testAbility);
    processManager->startingProcessMap_.clear();
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RemoveSystemProcess002
 * @tc.desc: test RemoveSystemProcess, return ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, RemoveSystemProcess002, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proname";
    int32_t res = processManager->AddSystemProcess(procName, testAbility);
    EXPECT_EQ(res, ERR_OK);
    processManager->systemProcessDeath_ = nullptr;
    res = processManager->RemoveSystemProcess(testAbility);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: RemoveSystemProcess003
 * @tc.desc: test RemoveSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, RemoveSystemProcess003, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    processManager->systemProcessMap_.clear();
    int32_t res = processManager->RemoveSystemProcess(testAbility);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: StartingSystemProcess001
 * @tc.desc: test StartingSystemProcess, process already starting!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, StartingSystemProcess001, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    u16string procName = u"proTest";
    processManager->startingProcessMap_.clear();
    int countNum = 2;
    processManager->startingProcessMap_[procName] = countNum;
    OnDemandEvent defaultevent = {DEFAULT_EVENTID, DEFAULT_LOAD_NAME, ""};
    int32_t res = processManager->StartingSystemProcess(procName, SAID, defaultevent);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: StartingSystemProcess002
 * @tc.desc: test StartingSystemProcess, return ERR_OK!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityManagerProcessTest, StartingSystemProcess002, TestSize.Level1)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proTest";
    processManager->startingProcessMap_.clear();
    processManager->systemProcessMap_[procName] = testAbility;
    OnDemandEvent defaultevent = {DEFAULT_EVENTID, DEFAULT_LOAD_NAME, ""};
    int32_t res = processManager->StartingSystemProcess(procName, SAID, defaultevent);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: StartDynamicSystemProcess
 * @tc.desc: start invalid process, return fail.
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrTest, StartDynamicSystemProcess001, TestSize.Level3)
{
    std::shared_ptr<SystemAbilityManagerProcess> processManager =
        std::make_shared<SystemAbilityManagerProcess>();
    std::u16string invalidProcess = u"1234567890123456789012345678901234567890123456789"
        "01234567890123456789012345678901234567890123456";
    OnDemandEvent event;
    int result = processManager->StartDynamicSystemProcess(invalidProcess, 100, event);
    cout << "begin StartDynamicSystemProcess001 result is "<< result << endl;
    EXPECT_EQ(result, 102);
}
} // namespace OHOS