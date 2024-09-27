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

#include "system_ability_mgr_stub_test.h"
#include "samgr_err_code.h"
#include "ability_death_recipient.h"
#include "itest_transaction_service.h"
#include "if_system_ability_manager.h"
#include "ipc_skeleton.h"
#include "sa_profiles.h"
#include "sam_mock_permission.h"
#include "string_ex.h"
#include "system_ability_definition.h"
#include "test_log.h"

#define private public
#include "sa_status_change_mock.h"
#include "system_ability_manager.h"

using namespace std;
using namespace testing;
using namespace testing::ext;
using namespace OHOS;

namespace OHOS {
namespace {

const string DEFAULT_LOAD_NAME = "loadevent";
constexpr uint32_t SAID = 1499;
constexpr int64_t DEFAULT_EVENTID = 0;
constexpr int32_t INVALID_SAID = -1;
}

/**
 * @tc.name: AddSystemAbility001
 * @tc.desc: test AddSystemAbility, input params is invalid
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    SystemAbilityManager::SAExtraProp extraProp;
    int32_t res = saMgr->AddSystemAbility(INVALID_SAID, testAbility, extraProp);
    saMgr->workHandler_ = nullptr;
    saMgr->SendSystemAbilityRemovedMsg(SAID);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemAbility002
 * @tc.desc: test AddSystemAbility, input params is invalid, work handler not initialized
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(nullptr);
    SystemAbilityManager::SAExtraProp extraProp;
    int32_t res = saMgr->AddSystemAbility(SAID, testAbility, extraProp);
    u16string name;
    string srcDeviceId;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->SendCheckLoadedMsg(SAID, name, srcDeviceId, callback);
    saMgr->SendLoadedSystemAbilityMsg(SAID, testAbility, callback);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemAbility003
 * @tc.desc: test AddSystemAbility, input params is invalid
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility003, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(nullptr);
    SystemAbilityManager::SAExtraProp extraProp;
    int32_t res = saMgr->AddSystemAbility(INVALID_SAID, testAbility, extraProp);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler3");
    u16string name;
    string srcDeviceId;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->SendCheckLoadedMsg(SAID, name, srcDeviceId, callback);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
    saMgr->workHandler_->CleanFfrt();
    saMgr->workHandler_ = nullptr;
}

/**
 * @tc.name: AddSystemAbility004
 * @tc.desc: test AddSystemAbility, return ERR_OK,SendCheckLoadedMsg SA loaded
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    SystemAbilityManager::SAExtraProp extraProp;
    extraProp.isDistributed = false;
    saMgr->dBinderService_ = nullptr;
    int32_t res = saMgr->AddSystemAbility(SAID, testAbility, extraProp);
    saMgr->dBinderService_ = DBinderService::GetInstance();
    u16string name;
    string srcDeviceId;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    SAInfo saInfo;
    saMgr->abilityMap_[SAID] = saInfo;
    saMgr->SendCheckLoadedMsg(SAID, name, srcDeviceId, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: AddSystemAbility005
 * @tc.desc: test AddSystemAbility, return ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility005, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler");
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    SystemAbilityManager::SAExtraProp extraProp;
    saMgr->dBinderService_ = nullptr;
    int32_t res = saMgr->AddSystemAbility(SOFTBUS_SERVER_SA_ID, testAbility, extraProp);
    saMgr->dBinderService_ = DBinderService::GetInstance();
    u16string name = u"test";
    string srcDeviceId;
    int64_t id = 1;
    saMgr->startingProcessMap_[name] = id;
    saMgr->startingAbilityMap_.clear();
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->CleanCallbackForLoadFailed(SAID, name, srcDeviceId, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: AddSystemAbility006
 * @tc.desc: test AddSystemAbility, return ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbility006, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler");
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    SystemAbilityManager::SAExtraProp extraProp;
    saMgr->rpcCallbackImp_ = nullptr;
    int32_t res = saMgr->AddSystemAbility(SOFTBUS_SERVER_SA_ID, testAbility, extraProp);
    saMgr->rpcCallbackImp_ = make_shared<RpcCallbackImp>();
    u16string name = u"test";
    string srcDeviceId = "srcDeviceId";
    saMgr->startingProcessMap_.clear();
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.callbackMap[srcDeviceId].push_back(make_pair(callback, SAID));
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->CleanCallbackForLoadFailed(SAID, name, srcDeviceId, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: AddSystemProcess001
 * @tc.desc: test AddSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcess001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler");
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"";
    int32_t res = saMgr->AddSystemProcess(procName, testAbility);
    u16string name = u"test";
    string srcDeviceId = "srcDeviceId";
    saMgr->startingProcessMap_.clear();
    sptr<SystemAbilityLoadCallbackMock> callbackOne = new SystemAbilityLoadCallbackMock();
    sptr<SystemAbilityLoadCallbackMock> callbackTwo = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.callbackMap[srcDeviceId].push_back(make_pair(callbackOne, SAID));
    abilityItem.callbackMap[srcDeviceId].push_back(make_pair(callbackTwo, SAID));
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->CleanCallbackForLoadFailed(SAID, name, srcDeviceId, callbackOne);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemProcess002
 * @tc.desc: test AddSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcess002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler");
    sptr<IRemoteObject> testAbility(nullptr);
    u16string procName = u"proname";
    int32_t res = saMgr->AddSystemProcess(procName, testAbility);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->SendLoadedSystemAbilityMsg(SAID, testAbility, callback);
    u16string name = u"test";
    string srcDeviceId = "srcDeviceId";
    saMgr->startingProcessMap_.clear();
    sptr<SystemAbilityLoadCallbackMock> callbackOne = new SystemAbilityLoadCallbackMock();
    sptr<SystemAbilityLoadCallbackMock> callbackTwo = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.callbackMap[srcDeviceId].push_back(make_pair(callbackOne, SAID));
    abilityItem.callbackMap[srcDeviceId].push_back(make_pair(callbackTwo, SAID));
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->CleanCallbackForLoadFailed(SAID, name, srcDeviceId, callbackTwo);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RemoveSystemProcess001
 * @tc.desc: test RemoveSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, RemoveSystemProcess001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler");
    sptr<IRemoteObject> testAbility(nullptr);
    int32_t res = saMgr->RemoveSystemProcess(testAbility);
    saMgr->NotifySystemAbilityLoadFail(SAID, nullptr);
    u16string name = u"test";
    string srcDeviceId = "srcDeviceId";
    saMgr->startingProcessMap_.clear();
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->CleanCallbackForLoadFailed(SAID, name, srcDeviceId, callback);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: RemoveSystemProcess002
 * @tc.desc: test RemoveSystemProcess, return ERR_OK
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, RemoveSystemProcess002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proname";
    int32_t res = saMgr->AddSystemProcess(procName, testAbility);
    EXPECT_EQ(res, ERR_OK);
    saMgr->systemProcessDeath_ = nullptr;
    res = saMgr->RemoveSystemProcess(testAbility);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->NotifySystemAbilityLoadFail(SAID, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: RemoveSystemProcess003
 * @tc.desc: test RemoveSystemProcess, return ERR_INVALID_VALUE
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, RemoveSystemProcess003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    saMgr->systemProcessMap_.clear();
    int32_t res = saMgr->RemoveSystemProcess(testAbility);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: GetSystemProcess001
 * @tc.desc: test GetSystemProcess, process found
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, GetSystemProcess001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proTest";
    int32_t res = saMgr->AddSystemProcess(procName, testAbility);
    EXPECT_EQ(res, ERR_OK);
    sptr<IRemoteObject> resObj = saMgr->GetSystemProcess(procName);
    EXPECT_NE(resObj, nullptr);
}

/**
 * @tc.name: StartingSystemProcess001
 * @tc.desc: test StartingSystemProcess, process already starting!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartingSystemProcess001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"proTest";
    saMgr->startingProcessMap_.clear();
    int countNum = 2;
    saMgr->startingProcessMap_[procName] = countNum;
    OnDemandEvent defaultevent = {DEFAULT_EVENTID, DEFAULT_LOAD_NAME, ""};
    int32_t res = saMgr->StartingSystemProcess(procName, SAID, defaultevent);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: StartingSystemProcess002
 * @tc.desc: test StartingSystemProcess, return ERR_OK!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartingSystemProcess002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    u16string procName = u"proTest";
    saMgr->startingProcessMap_.clear();
    saMgr->systemProcessMap_[procName] = testAbility;
    OnDemandEvent defaultevent = {DEFAULT_EVENTID, DEFAULT_LOAD_NAME, ""};
    int32_t res = saMgr->StartingSystemProcess(procName, SAID, defaultevent);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc001
 * @tc.desc: test LoadSystemAbilityFromRpc, not supported!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    SaProfile saProfile;
    string srcDeviceId;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->saProfileMap_.clear();
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, SAID, callback);
    EXPECT_FALSE(res);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc002
 * @tc.desc: test LoadSystemAbilityFromRpc, not distributed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    saProfile.distributed = false;
    string srcDeviceId;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    saMgr->saProfileMap_[SAID] = saProfile;
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, SAID, callback);
    EXPECT_FALSE(res);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc003
 * @tc.desc: test LoadSystemAbilityFromRpc, return true!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    CommonSaProfile saProfile;
    saProfile.distributed = true;
    SAInfo saInfo;
    saInfo.remoteObj = testAbility;
    string srcDeviceId;
    saMgr->saProfileMap_[SAID] = saProfile;
    saMgr->abilityMap_[SAID] = saInfo;
    AddSystemAbilityContext(SAID, u"listen_test");
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, SAID, callback);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_TRUE(res);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc004
 * @tc.desc: test LoadSystemAbilityFromRpc, return true!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    CommonSaProfile saProfile;
    u16string procName = u"procname";
    int countNum = 2;
    saProfile.distributed = true;
    saProfile.process = procName;
    SAInfo saInfo;
    SystemAbilityManager::AbilityItem abilityItem;
    saInfo.remoteObj = nullptr;
    string srcDeviceId = "srcDeviceId";
    saMgr->saProfileMap_[SAID] = saProfile;
    saMgr->abilityMap_[SAID] = saInfo;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->startingProcessMap_[procName] = countNum;
    AddSystemAbilityContext(SAID, procName);
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, SAID, callback);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_TRUE(res);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc005
 * @tc.desc: test LoadSystemAbilityFromRpc, LoadSystemAbility said or callback invalid!!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc005, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = nullptr;
    string srcDeviceId = "srcDeviceId";
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, SAID, callback);
    EXPECT_FALSE(res);
}

/**
 * @tc.name: LoadSystemAbilityFromRpc006
 * @tc.desc: test LoadSystemAbilityFromRpc, LoadSystemAbility said or callback invalid!!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbilityFromRpc006, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    string srcDeviceId = "srcDeviceId";
    bool res = saMgr->LoadSystemAbilityFromRpc(srcDeviceId, INVALID_SAID, callback);
    EXPECT_FALSE(res);
}

/**
 * @tc.name: LoadSystemAbility001
 * @tc.desc: test LoadSystemAbility001, systemAbilityId or callback invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    pair<sptr<ISystemAbilityLoadCallback>, int32_t> itemPair;
    int countNum = 2;
    itemPair.first = callback;
    itemPair.second = SAID;
    saMgr->callbackCountMap_[itemPair.second] = countNum;
    saMgr->RemoveStartingAbilityCallbackLocked(itemPair);
    int32_t res = saMgr->LoadSystemAbility(INVALID_SAID, callback);
    EXPECT_EQ(res, INVALID_INPUT_PARA);
}

/**
 * @tc.name: LoadSystemAbility002
 * @tc.desc: test LoadSystemAbility002, systemAbilityId or callback invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->OnRemoteCallbackDied(nullptr);
    int32_t res = saMgr->LoadSystemAbility(SAID, nullptr);
    EXPECT_EQ(res, INVALID_INPUT_PARA);
}

/**
 * @tc.name: LoadSystemAbility003
 * @tc.desc: test LoadSystemAbility003, systemAbilityId or callback invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility003, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    list<sptr<ISystemAbilityLoadCallback>> callbacks;
    callbacks.push_back(callback);
    saMgr->remoteCallbackDeath_ = sptr<IRemoteObject::DeathRecipient>(new RemoteCallbackDeathRecipient());
    saMgr->RemoveRemoteCallbackLocked(callbacks, callback);
    int32_t res = saMgr->LoadSystemAbility(INVALID_SAID, nullptr);
    EXPECT_EQ(res, INVALID_INPUT_PARA);
}

/**
 * @tc.name: LoadSystemAbility004
 * @tc.desc: test LoadSystemAbility004, LoadSystemAbility already existed callback object systemAbilityId!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    SAInfo saInfo;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    saMgr->saProfileMap_[SAID] = saProfile;
    saMgr->abilityMap_[SAID] = saInfo;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    abilityItem.callbackMap["local"].push_back(make_pair(callback, SAID));
    AddSystemAbilityContext(SAID, u"listen_test");
    int32_t res = saMgr->LoadSystemAbility(SAID, callback);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: LoadSystemAbility005
 * @tc.desc: test LoadSystemAbility005, LoadSystemAbility systemAbilityId!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility005, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    SAInfo saInfo;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    saMgr->saProfileMap_[SAID] = saProfile;
    saMgr->abilityMap_[SAID] = saInfo;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->abilityCallbackDeath_ = nullptr;
    AddSystemAbilityContext(SAID, u"listen_test");
    int32_t res = saMgr->LoadSystemAbility(SAID, callback);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: LoadSystemAbility006
 * @tc.desc: test LoadSystemAbility006, LoadSystemAbility already existed callback!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility006, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    string deviceId = "deviceId";
    saMgr->remoteCallbacks_["1499_deviceId"].push_back(callback);
    int32_t res = saMgr->LoadSystemAbility(SAID, deviceId, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: LoadSystemAbility007
 * @tc.desc: test LoadSystemAbility007, LoadSystemAbility AddDeathRecipient succeed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility007, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    string deviceId = "deviceId";
    saMgr->remoteCallbacks_.clear();
    saMgr->remoteCallbackDeath_ = sptr<IRemoteObject::DeathRecipient>(new RemoteCallbackDeathRecipient());
    int32_t res = saMgr->LoadSystemAbility(SAID, deviceId, callback);
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: LoadSystemAbility008
 * @tc.desc: test LoadSystemAbility008, LoadSystemAbility already existed callback!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadSystemAbility008, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    SAInfo saInfo;
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    sptr<SystemAbilityLoadCallbackMock> callbackTwo = new SystemAbilityLoadCallbackMock();
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.callbackMap["local"].push_back(make_pair(callback, SAID));
    abilityItem.callbackMap["local"].push_back(make_pair(callbackTwo, SAID));
    saMgr->saProfileMap_[SAID] = saProfile;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    AddSystemAbilityContext(SAID, u"listen_test");
    int32_t res = saMgr->LoadSystemAbility(SAID, callbackTwo);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: DoMakeRemoteBinder001
 * @tc.desc: test DoMakeRemoteBinder, callback is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, DoMakeRemoteBinder001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = nullptr;
    string deviceId = "deviceId";
    auto callingPid = IPCSkeleton::GetCallingPid();
    auto callingUid = IPCSkeleton::GetCallingUid();
    saMgr->dBinderService_ = nullptr;
    saMgr->DoLoadRemoteSystemAbility(SAID, callingPid, callingUid, deviceId, callback);
    sptr<DBinderServiceStub> res = saMgr->DoMakeRemoteBinder(SAID, callingPid, callingUid, deviceId);
    EXPECT_EQ(res, nullptr);
}

/**
 * @tc.name: DoMakeRemoteBinder002
 * @tc.desc: test DoMakeRemoteBinder, callback is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, DoMakeRemoteBinder002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    string deviceId = "deviceId";
    auto callingPid = IPCSkeleton::GetCallingPid();
    auto callingUid = IPCSkeleton::GetCallingUid();
    saMgr->dBinderService_ = nullptr;
    saMgr->remoteCallbackDeath_ = sptr<IRemoteObject::DeathRecipient>(new RemoteCallbackDeathRecipient());
    saMgr->DoLoadRemoteSystemAbility(SAID, callingPid, callingUid, deviceId, callback);
    sptr<DBinderServiceStub> res = saMgr->DoMakeRemoteBinder(SAID, callingPid, callingUid, deviceId);
    EXPECT_EQ(res, nullptr);
}

/**
 * @tc.name: OnRemoteRequest002
 * @tc.desc: test SystemAbilityStatusChangeStub::OnRemoteRequest002
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoteRequest002, TestSize.Level3)
{
    sptr<SaStatusChangeMock> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int32_t code = 1;
    int32_t result = testAbility->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(result, ERR_PERMISSION_DENIED);
}

/**
 * @tc.name: OnRemoteRequest003
 * @tc.desc: test SystemAbilityStatusChangeStub::OnRemoteRequest003
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoteRequest003, TestSize.Level3)
{
    std::u16string StatuschangeToken = u"OHOS.ISystemAbilityStatusChange";
    uint32_t code = 3;
    sptr<SaStatusChangeMock> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInterfaceToken(StatuschangeToken);
    MessageParcel reply;
    MessageOption option;
    int32_t result = testAbility->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(result, IPC_STUB_UNKNOW_TRANS_ERR);
}

/**
 * @tc.name: OnRemoteRequest004
 * @tc.desc: test SystemAbilityLoadCallbackStub::OnRemoteRequest004
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoteRequest004, TestSize.Level3)
{
    int32_t code = 1;
    sptr<SystemAbilityLoadCallbackMock> testAbility(new SystemAbilityLoadCallbackMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int32_t result = testAbility->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(result, ERR_PERMISSION_DENIED);
}

/**
 * @tc.name: OnRemoteRequest005
 * @tc.desc: test SystemAbilityLoadCallbackStub::OnRemoteRequest005
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoteRequest005, TestSize.Level3)
{
    std::u16string loadToken = u"OHOS.ISystemAbilityLoadCallback";
    uint32_t code = 4;
    sptr<SystemAbilityLoadCallbackMock> testAbility(new SystemAbilityLoadCallbackMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInterfaceToken(loadToken);
    MessageParcel reply;
    MessageOption option;
    int32_t result = testAbility->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(result, IPC_STUB_UNKNOW_TRANS_ERR);
}

/**
 * @tc.name: OnAddSystemAbilityInner001
 * @tc.desc: test SystemAbilityStatusChangeStub::OnAddSystemAbilityInner
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnAddSystemAbilityInner001, TestSize.Level3)
{
    sptr<SaStatusChangeMock> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    int32_t result = testAbility->OnAddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: OnRemoveSystemAbilityInner001
 * @tc.desc: test SystemAbilityStatusChangeStub::OnRemoveSystemAbilityInner001
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoveSystemAbilityInner001, TestSize.Level3)
{
    sptr<SaStatusChangeMock> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    int32_t result = testAbility->OnRemoveSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: OnRemoveSystemAbilityInner002
 * @tc.desc: test SystemAbilityStatusChangeStub::OnRemoveSystemAbilityInner002
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnRemoveSystemAbilityInner002, TestSize.Level3)
{
    sptr<SaStatusChangeMock> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(SAID);
    std::string deviceId = "";
    data.WriteString(deviceId);
    MessageParcel reply;
    int32_t result = testAbility->OnRemoveSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NONE);
}

/**
 * @tc.name: OnLoadSystemAbilitySuccessInner001
 * @tc.desc: test SystemAbilityLoadCallbackStub::OnLoadSystemAbilitySuccessInner
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnLoadSystemAbilitySuccessInner001, TestSize.Level3)
{
    sptr<SystemAbilityLoadCallbackMock> testAbility(new SystemAbilityLoadCallbackMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    int32_t result = testAbility-> OnLoadSystemAbilitySuccessInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: OnLoadSystemAbilityFailInner001
 * @tc.desc: test SystemAbilityLoadCallbackStub::OnLoadSystemAbilityFailInner
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnLoadSystemAbilityFailInner001, TestSize.Level3)
{
    sptr<SystemAbilityLoadCallbackMock> testAbility(new SystemAbilityLoadCallbackMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    int32_t result = testAbility->OnLoadSystemAbilityFailInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: OnLoadSACompleteForRemoteInner001
 * @tc.desc: test SystemAbilityLoadCallbackStub::OnLoadSACompleteForRemoteInner001
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, OnLoadSACompleteForRemoteInner001, TestSize.Level3)
{
    sptr<SystemAbilityLoadCallbackMock> testAbility(new SystemAbilityLoadCallbackMock());
    EXPECT_TRUE(testAbility != nullptr);
    MessageParcel data;
    data.WriteInt32(INVALID_SAID);
    MessageParcel reply;
    int32_t result = testAbility->OnLoadSACompleteForRemoteInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: UnloadSystemAbilityInner001
 * @tc.desc: call UnloadSystemAbility with invalid said
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbilityInner001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->UnloadSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: UnloadSystemAbilityInner002
 * @tc.desc: call UnloadSystemAbility
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->UnloadSystemAbilityInner(data, reply);
    EXPECT_EQ(result, INVALID_CALL_PROC);
}

/**
 * @tc.name: UnloadSystemAbility001
 * @tc.desc: call UnloadSystemAbility with invalid said
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbility001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    int32_t result = saMgr->UnloadSystemAbility(INVALID_SAID);
    EXPECT_EQ(result, PROFILE_NOT_EXIST);
}

/**
 * @tc.name: UnloadSystemAbility002
 * @tc.desc: call UnloadSystemAbility with sa profile is not exist
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbility002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    int32_t result = saMgr->UnloadSystemAbility(SAID);
    EXPECT_EQ(result, INVALID_CALL_PROC);
}

/**
 * @tc.name: UnloadSystemAbility003
 * @tc.desc: call UnloadSystemAbility not from native process
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbility003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    saMgr->saProfileMap_[SAID] = saProfile;
    int32_t result = saMgr->UnloadSystemAbility(SAID);
    EXPECT_EQ(result, INVALID_CALL_PROC);
}

/**
 * @tc.name: UnloadSystemAbility004
 * @tc.desc: call UnloadSystemAbility from invalid process
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbility004, TestSize.Level3)
{
    SamMockPermission::MockProcess("invalidProcess");
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    saProfile.process = u"testProcess";
    saMgr->saProfileMap_[SAID] = saProfile;
    int32_t result = saMgr->UnloadSystemAbility(SAID);
    EXPECT_EQ(result, INVALID_CALL_PROC);
}

/**
 * @tc.name: UnloadSystemAbility005
 * @tc.desc: call UnloadSystemAbility
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbility005, TestSize.Level3)
{
    SamMockPermission::MockProcess("memmgrservice");
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    saMgr->abilityStateScheduler_->processContextMap_.clear();
    saMgr->abilityStateScheduler_->abilityContextMap_.clear();
    EXPECT_TRUE(saMgr != nullptr);
    CommonSaProfile saProfile;
    saProfile.process = u"memmgrservice";
    saMgr->saProfileMap_[SAID] = saProfile;
    int32_t result = saMgr->UnloadSystemAbility(SAID);
    EXPECT_EQ(result, GET_SA_CONTEXT_FAIL);
}

/**
 * @tc.name: Test GetRunningSystemProcessInner002
 * @tc.desc: GetRunningSystemProcessInner002
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, GetRunningSystemProcessInner002, TestSize.Level3)
{
    DTEST_LOG << "GetRunningSystemProcessInner002" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t ret = saMgr->GetRunningSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: Test SubscribeSystemProcessInner002
 * @tc.desc: SubscribeSystemProcessInner002
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemProcessInner002, TestSize.Level3)
{
    DTEST_LOG << "SubscribeSystemProcessInner002" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    data.WriteRemoteObject(nullptr);
    MessageParcel reply;
    int32_t ret = saMgr->SubscribeSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
}

/**
 * @tc.name: Test SubscribeSystemProcessInner003
 * @tc.desc: SubscribeSystemProcessInner003
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemProcessInner003, TestSize.Level3)
{
    DTEST_LOG << "SubscribeSystemProcessInner003" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    sptr<IRemoteObject> ptr = new SystemProcessStatusChange();
    data.WriteRemoteObject(ptr);
    MessageParcel reply;
    int32_t ret = saMgr->SubscribeSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: Test UnSubscribeSystemProcessInner002
 * @tc.desc: UnSubscribeSystemProcessInner002
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, UnSubscribeSystemProcessInner002, TestSize.Level3)
{
    DTEST_LOG << "UnSubscribeSystemProcessInner002" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    data.WriteRemoteObject(nullptr);
    MessageParcel reply;
    int32_t ret = saMgr->UnSubscribeSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
}

/**
 * @tc.name: Test UnSubscribeSystemProcessInner003
 * @tc.desc: UnSubscribeSystemProcessInner003
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, UnSubscribeSystemProcessInner003, TestSize.Level3)
{
    DTEST_LOG << "UnSubscribeSystemProcessInner003" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    sptr<IRemoteObject> ptr = new SystemProcessStatusChange();
    data.WriteRemoteObject(ptr);
    MessageParcel reply;
    int32_t ret = saMgr->UnSubscribeSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_OK);
}

/**
 * @tc.name: UnloadSystemAbilityInner003
 * @tc.desc: call UnloadSystemAbility
 * @tc.type: FUNC
 * @tc.require: I6AJ3S
 */
HWTEST_F(SystemAbilityMgrStubTest, UnloadSystemAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->UnloadSystemAbilityInner(data, reply);
    EXPECT_EQ(result, GET_SA_CONTEXT_FAIL);
}

/**
 * @tc.name: Test GetSystemProcessInfoInner002
 * @tc.desc: GetSystemProcessInfoInner002, permission denied!
 * @tc.type: FUNC
 * @tc.require: I7VQQG
 */
HWTEST_F(SystemAbilityMgrStubTest, GetSystemProcessInfoInner002, TestSize.Level3)
{
    DTEST_LOG << "GetSystemProcessInfoInner002" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t ret = saMgr->GetSystemProcessInfoInner(data, reply);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
}

/**
 * @tc.name: Test GetSystemProcessInfoInner003
 * @tc.desc: GetSystemProcessInfoInner003, permission denied!
 * @tc.type: FUNC
 * @tc.require: I7VQQG
 */
HWTEST_F(SystemAbilityMgrStubTest, GetSystemProcessInfoInner003, TestSize.Level3)
{
    DTEST_LOG << "GetSystemProcessInfoInner003" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t systemAbilityId = -1;
    int32_t ret = saMgr->GetSystemProcessInfoInner(data, reply);
    EXPECT_EQ(ret, ERR_NULL_OBJECT);
}

/**
 * @tc.name: Test CancelUnloadSystemAbilityInner001
 * @tc.desc: CancelUnloadSystemAbilityInner001, permission denied!
 * @tc.type: FUNC
 * @tc.require: I7VQQG
 */
HWTEST_F(SystemAbilityMgrStubTest, CancelUnloadSystemAbilityInner001, TestSize.Level3)
{
    DTEST_LOG << "CancelUnloadSystemAbilityInner001" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t ret = saMgr->CancelUnloadSystemAbilityInner(data, reply);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: Test CancelUnloadSystemAbilityInner002
 * @tc.desc: CancelUnloadSystemAbilityInner002, permission denied!
 * @tc.type: FUNC
 * @tc.require: I7VQQG
 */
HWTEST_F(SystemAbilityMgrStubTest, CancelUnloadSystemAbilityInner002, TestSize.Level3)
{
    DTEST_LOG << "CancelUnloadSystemAbilityInner002" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t ret = saMgr->CancelUnloadSystemAbilityInner(data, reply);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: GetSystemAbilityInner004
 * @tc.desc: test GetSystemAbilityInner, read systemAbilityId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, GetSystemAbilityInner004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->GetSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: SendStrategyInner001
 * @tc.desc: test SendStrategyInner, read systemAbilityId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SendStrategyInner001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->SendStrategyInner(data, reply);
    EXPECT_EQ(result, ERR_FLATTEN_OBJECT);
}
}
