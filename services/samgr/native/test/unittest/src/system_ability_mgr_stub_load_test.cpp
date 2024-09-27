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
 * @tc.name: AddSystemAbilityInner001
 * @tc.desc: test AddSystemAbilityInner, permission denied!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbilityInner001, TestSize.Level4)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->AddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_PERMISSION_DENIED);
}

/**
 * @tc.name: AddSystemAbilityInner002
 * @tc.desc: test AddSystemAbilityInner, read systemAbilityId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->AddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddSystemAbilityInner003
 * @tc.desc: test AddSystemAbilityInner, readParcelable failed!!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->AddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddSystemAbilityInner004
 * @tc.desc: test AddSystemAbilityInner, UnmarshalingSaExtraProp failed!!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbilityInner004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    data.WriteRemoteObject(testAbility);
    int32_t result = saMgr->AddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_FLATTEN_OBJECT);
}

/**
 * @tc.name: AddSystemAbilityInner005
 * @tc.desc: test AddSystemAbilityInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemAbilityInner005, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    EXPECT_TRUE(saMgr != nullptr);
    SystemAbilityManager::SAExtraProp extraProp;
    bool isExist = false;
    int32_t dumpFlags = 0;
    std::u16string capability = u"capability";
    std::u16string permission = u"permission";
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    data.WriteRemoteObject(testAbility);
    data.WriteBool(isExist);
    data.WriteInt32(dumpFlags);
    data.WriteString16(capability);
    data.WriteString16(permission);
    int32_t result = saMgr->AddSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_OK);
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
 * @tc.name: SubsSystemAbilityInner001
 * @tc.desc: test SubsSystemAbilityInner, permission denied!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubsSystemAbilityInner001, TestSize.Level4)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->SubsSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: SubsSystemAbilityInner002
 * @tc.desc: test SubsSystemAbilityInner, read systemAbilityId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubsSystemAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->SubsSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: SubsSystemAbilityInner003
 * @tc.desc: test SubsSystemAbilityInner, read listener failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubsSystemAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->SubsSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: SubsSystemAbilityInner004
 * @tc.desc: test SubsSystemAbilityInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubsSystemAbilityInner004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    SAInfo saInfo;
    saMgr->abilityMap_[SAID] = saInfo;
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    data.WriteRemoteObject(testAbility);
    int32_t result = saMgr->SubsSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_OK);
}

/**
 * @tc.name: SubscribeSystemAbility001
 * @tc.desc: test SubscribeSystemAbility, systemAbilityId or listener invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemAbility001, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SaStatusChangeMock> listener(new SaStatusChangeMock());
    int32_t res = saMgr->SubscribeSystemAbility(INVALID_SAID, listener);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: SubscribeSystemAbility002
 * @tc.desc: test SubscribeSystemAbility, systemAbilityId or listener invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemAbility002, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SaStatusChangeMock> listener(nullptr);
    int32_t res = saMgr->SubscribeSystemAbility(SAID, listener);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: SubscribeSystemAbility003
 * @tc.desc: test SubscribeSystemAbility, systemAbilityId or listener invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemAbility003, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SaStatusChangeMock> listener(nullptr);
    int32_t res = saMgr->SubscribeSystemAbility(INVALID_SAID, listener);
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: SubscribeSystemAbility004
 * @tc.desc: test SubscribeSystemAbility, already exist listener!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemAbility004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<SaStatusChangeMock> listener(new SaStatusChangeMock());
    saMgr->listenerMap_[SAID].push_back({listener, SAID});
    int32_t res = saMgr->SubscribeSystemAbility(SAID, listener);
    EXPECT_EQ(res, ERR_OK);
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
 * @tc.name: AddOndemandSystemAbilityInner001
 * @tc.desc: test AddOndemandSystemAbilityInner, permission denied!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOndemandSystemAbilityInner001, TestSize.Level4)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->AddOndemandSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_PERMISSION_DENIED);
}

/**
 * @tc.name: AddOndemandSystemAbilityInner002
 * @tc.desc: test AddOndemandSystemAbilityInner, read systemAbilityId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOndemandSystemAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->AddOndemandSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddOndemandSystemAbilityInner003
 * @tc.desc: test AddOndemandSystemAbilityInner, read localName failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOndemandSystemAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->AddOndemandSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddOndemandSystemAbilityInner004
 * @tc.desc: test AddOndemandSystemAbilityInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOndemandSystemAbilityInner004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    u16string localManagerName = u"test";
    data.WriteString16(localManagerName);
    int32_t result = saMgr->AddOndemandSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddOnDemandSystemAbilityInfo001
 * @tc.desc: test AddOnDemandSystemAbilityInfo, map size error!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOnDemandSystemAbilityInfo001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    int maxService = 1002;
    for (int tempSaid = 1; tempSaid < maxService; tempSaid++) {
        saMgr->onDemandAbilityMap_[tempSaid] = procName;
    }
    int32_t res = saMgr->AddOnDemandSystemAbilityInfo(SAID, procName);
    saMgr->onDemandAbilityMap_.clear();
    EXPECT_EQ(res, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddOnDemandSystemAbilityInfo002
 * @tc.desc: test AddOnDemandSystemAbilityInfo, onDemand systemAbilityId!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOnDemandSystemAbilityInfo002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    saMgr->systemProcessMap_[procName] = saMgr;
    int32_t res = saMgr->AddOnDemandSystemAbilityInfo(SAID, procName);
    saMgr->systemProcessMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: AddOnDemandSystemAbilityInfo003
 * @tc.desc: test AddOnDemandSystemAbilityInfo!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOnDemandSystemAbilityInfo003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    saMgr->systemProcessMap_[procName] = saMgr;
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTING;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    int32_t res = saMgr->AddOnDemandSystemAbilityInfo(SAID, procName);
    saMgr->systemProcessMap_.clear();
    saMgr->startingAbilityMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: AddOnDemandSystemAbilityInfo004
 * @tc.desc: test AddOnDemandSystemAbilityInfo!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddOnDemandSystemAbilityInfo004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    saMgr->systemProcessMap_[procName] = saMgr;
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTING;
    saMgr->workHandler_ = make_shared<FFRTHandler>("workHandler2");
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    int32_t res = saMgr->AddOnDemandSystemAbilityInfo(SAID, procName);
    saMgr->systemProcessMap_.clear();
    saMgr->startingAbilityMap_.clear();
    EXPECT_EQ(res, ERR_OK);
}

/**
 * @tc.name: StartOnDemandAbility001
 * @tc.desc: test StartOnDemandAbility!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbility001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    saMgr->StartOnDemandAbility(procName, SAID);
    EXPECT_NE(saMgr, nullptr);
}

/**
 * @tc.name: StartOnDemandAbility002
 * @tc.desc: test StartOnDemandAbility!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbility002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTING;
    saMgr->startingAbilityMap_[SAID] = abilityItem;
    saMgr->StartOnDemandAbility(procName, SAID);
    saMgr->startingAbilityMap_.clear();
    EXPECT_NE(saMgr, nullptr);
}

/**
 * @tc.name: StartOnDemandAbilityInner001
 * @tc.desc: test StartOnDemandAbilityInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbilityInner001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTING;
    saMgr->StartOnDemandAbilityInner(procName, SAID, abilityItem);
    EXPECT_EQ(abilityItem.state, SystemAbilityManager::AbilityState::STARTING);
}

/**
 * @tc.name: StartOnDemandAbilityInner002
 * @tc.desc: test StartOnDemandAbilityInner, get process fail!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"";
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::INIT;
    saMgr->StartOnDemandAbilityInner(procName, SAID, abilityItem);
    EXPECT_EQ(abilityItem.state, SystemAbilityManager::AbilityState::INIT);
}

/**
 * @tc.name: StartOnDemandAbilityInner003
 * @tc.desc: test StartOnDemandAbilityInner, get process fail!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"";
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTING;
    int32_t ret = saMgr->StartOnDemandAbilityInner(procName, SAID, abilityItem);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: StartOnDemandAbilityInner004
 * @tc.desc: test StartOnDemandAbilityInner, get process fail!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbilityInner004, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"";
    SystemAbilityManager::AbilityItem abilityItem;
    abilityItem.state = SystemAbilityManager::AbilityState::STARTED;
    int32_t ret = saMgr->StartOnDemandAbilityInner(procName, SAID, abilityItem);
    EXPECT_EQ(ret, ERR_INVALID_VALUE);
}

/**
 * @tc.name: StartOnDemandAbility003
 * @tc.desc: test StartOnDemandAbility!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, StartOnDemandAbility003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    u16string procName = u"test";
    saMgr->onDemandAbilityMap_[SAID] = procName;
    bool isExist = false;
    int32_t res = saMgr->StartOnDemandAbility(SAID, isExist);
    saMgr->onDemandAbilityMap_.clear();
    EXPECT_EQ(res, ERR_INVALID_VALUE);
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
 * @tc.name: LoadRemoteSystemAbilityInner001
 * @tc.desc: test LoadRemoteSystemAbilityInner, systemAbilityId invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadRemoteSystemAbilityInner001, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->LoadRemoteSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: LoadRemoteSystemAbilityInner002
 * @tc.desc: test LoadRemoteSystemAbilityInner,  LoadRemoteSystemAbilityInner read deviceId failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadRemoteSystemAbilityInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    int32_t result = saMgr->LoadRemoteSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: LoadRemoteSystemAbilityInner003
 * @tc.desc: test LoadRemoteSystemAbilityInner, read callback failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadRemoteSystemAbilityInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    string deviceId = "test";
    data.WriteString(deviceId);
    int32_t result = saMgr->LoadRemoteSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: LoadRemoteSystemAbilityInner004
 * @tc.desc: test LoadRemoteSystemAbilityInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadRemoteSystemAbilityInner004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    sptr<SystemAbilityLoadCallbackMock> callback = new SystemAbilityLoadCallbackMock();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(SAID);
    string deviceId = "test";
    data.WriteString(deviceId);
    data.WriteRemoteObject(callback);
    int32_t result = saMgr->LoadRemoteSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_OK);
}

/**
 * @tc.name: LoadRemoteSystemAbilityInner005
 * @tc.desc: test LoadRemoteSystemAbilityInner, systemAbilityId invalid!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, LoadRemoteSystemAbilityInner005, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    data.WriteInt32(INVALID_SAID);
    int32_t result = saMgr->LoadRemoteSystemAbilityInner(data, reply);
    EXPECT_EQ(result, ERR_INVALID_VALUE);
}

/**
 * @tc.name: AddSystemProcessInner001
 * @tc.desc: test AddSystemProcessInner, permission denied!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcessInner001, TestSize.Level4)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->AddSystemProcessInner(data, reply);
    EXPECT_EQ(result, ERR_PERMISSION_DENIED);
}

/**
 * @tc.name: AddSystemProcessInner002
 * @tc.desc: test AddSystemProcessInner, read process name failed!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcessInner002, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t result = saMgr->AddSystemProcessInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddSystemProcessInner003
 * @tc.desc: test AddSystemProcessInner readParcelable failed!!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcessInner003, TestSize.Level3)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    std::u16string procName = u"test";
    data.WriteString16(procName);
    int32_t result = saMgr->AddSystemProcessInner(data, reply);
    EXPECT_EQ(result, ERR_NULL_OBJECT);
}

/**
 * @tc.name: AddSystemProcessInner004
 * @tc.desc: test AddSystemProcessInner!
 * @tc.type: FUNC
 */
HWTEST_F(SystemAbilityMgrStubTest, AddSystemProcessInner004, TestSize.Level1)
{
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    sptr<IRemoteObject> testAbility(new SaStatusChangeMock());
    MessageParcel data;
    MessageParcel reply;
    std::u16string procName = u"test";
    data.WriteString16(procName);
    data.WriteRemoteObject(testAbility);
    int32_t result = saMgr->AddSystemProcessInner(data, reply);
    EXPECT_EQ(result, ERR_OK);
}

/**
 * @tc.name: Test SubscribeSystemProcessInner001
 * @tc.desc: SubscribeSystemProcessInner001, permission denied!
 * @tc.type: FUNC
 * @tc.require: I6H10P
 */
HWTEST_F(SystemAbilityMgrStubTest, SubscribeSystemProcessInner001, TestSize.Level3)
{
    DTEST_LOG << "SubscribeSystemProcessInner001" << std::endl;
    sptr<SystemAbilityManager> saMgr = SystemAbilityManager::GetInstance();
    EXPECT_TRUE(saMgr != nullptr);
    MessageParcel data;
    MessageParcel reply;
    int32_t ret = saMgr->SubscribeSystemProcessInner(data, reply);
    EXPECT_EQ(ret, ERR_PERMISSION_DENIED);
}
}