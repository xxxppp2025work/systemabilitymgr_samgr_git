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

#include "ondemand_helper.h"

#include <iostream>
#include <memory>

#include "datetime_ex.h"
#include "errors.h"
#include "if_system_ability_manager.h"
#include "ipc_types.h"
#include "iremote_object.h"
#include "iservice_registry.h"
#include "isystem_ability_load_callback.h"
#include "nativetoken_kit.h"
#include "softbus_bus_center.h"
#include "system_ability_definition.h"
#include "token_setproc.h"

using namespace OHOS;
using namespace std;

namespace OHOS {
OnDemandHelper::OnDemandHelper()
{
    loadCallback_ = new OnDemandLoadCallback();
    loadCallback2_ = new OnDemandLoadCallback();
    loadCallback3_ = new OnDemandLoadCallback();
    loadCallback4_ = new OnDemandLoadCallback();
}

OnDemandHelper& OnDemandHelper::GetInstance()
{
    static OnDemandHelper instance;
    return instance;
}

int32_t OnDemandHelper::OnDemandAbility(int32_t systemAbilityId)
{
    sptr<ISystemAbilityManager> sm = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (sm == nullptr) {
        cout << "GetSystemAbilityManager samgr object null!" << endl;
        return ERR_NULL_OBJECT;
    }
    int32_t result = sm->LoadSystemAbility(systemAbilityId, loadCallback_);
    if (result != ERR_OK) {
        cout << "systemAbilityId:" << systemAbilityId << " load failed, result code:" << result << endl;
        return result;
    }
    return ERR_OK;
}

void OnDemandHelper::GetDeviceList()
{
    NodeBasicInfo *info = NULL;
    int32_t infoNum = 0;
    int32_t ret = GetAllNodeDeviceInfo("ondemand", &info, &infoNum);
    if (ret != 0) {
        cout << "get remote deviceid GetAllNodeDeviceInfo failed" << endl;
        return;
    }
    for (int32_t i = 0; i < infoNum; i++) {
        cout << "networkid : " << std::string(info->networkId) << " deviceName : "
            << std::string(info->deviceName) << endl;
    }
}

int32_t OnDemandHelper::LoadRemoteAbility(int32_t systemAbilityId, const std::string& deviceId,
    const sptr<ISystemAbilityLoadCallback>& callback)
{
    cout << "LoadRemoteAbility start"<< endl;
    sptr<ISystemAbilityManager> sm = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (sm == nullptr) {
        cout << "GetSystemAbilityManager samgr object null!" << endl;
        return ERR_NULL_OBJECT;
    }
    int32_t result = -1;
    if (callback == nullptr) {
        result = sm->LoadSystemAbility(systemAbilityId, deviceId, loadCallback_);
    } else {
        result = sm->LoadSystemAbility(systemAbilityId, deviceId, callback);
    }

    if (result != ERR_OK) {
        cout << "systemAbilityId:" << systemAbilityId << " load failed, result code:" << result << endl;
    }
    return result;
}

void OnDemandHelper::LoadRemoteAbilityMuti(int32_t systemAbilityId, const std::string& deviceId)
{
    std::thread thread1([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread1" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    std::thread thread2([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread2" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    std::thread thread3([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread3" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    thread1.detach();
    thread2.detach();
    thread3.detach();
}

void OnDemandHelper::LoadRemoteAbilityMutiCb(int32_t systemAbilityId, const std::string& deviceId)
{
    std::thread thread1([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread1" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    std::thread thread2([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread2" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback2_);
    });
    std::thread thread3([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread3" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback3_);
    });
    thread1.detach();
    thread2.detach();
    thread3.detach();
}

void OnDemandHelper::LoadRemoteAbilityMutiSA(int32_t systemAbilityId, const std::string& deviceId)
{
    std::thread thread1([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread1" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    std::thread thread2([deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread2" << endl;
        LoadRemoteAbility(1401, deviceId, loadCallback_);
    });
    std::thread thread3([deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread3" << endl;
        LoadRemoteAbility(1499, deviceId, loadCallback_);
    });
    thread1.detach();
    thread2.detach();
    thread3.detach();
}

void OnDemandHelper::LoadRemoteAbilityMutiSACb(int32_t systemAbilityId, const std::string& deviceId)
{

    std::thread thread1([systemAbilityId, deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread1" << endl;
        LoadRemoteAbility(systemAbilityId, deviceId, loadCallback_);
    });
    std::thread thread2([deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread2" << endl;
        LoadRemoteAbility(1401, deviceId, loadCallback2_);
    });
    std::thread thread3([deviceId, this]() {
        cout << "LoadRemoteAbilityMuti thread3" << endl;
        LoadRemoteAbility(1499, deviceId, loadCallback3_);
    });
    thread1.detach();
    thread2.detach();
    thread3.detach();
}

sptr<IRemoteObject> OnDemandHelper::GetSystemAbility(int32_t systemAbilityId)
{
    sptr<ISystemAbilityManager> sm = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (sm == nullptr) {
        cout << "GetSystemAbilityManager samgr object null!" << endl;
        return nullptr;
    }
    sptr<IRemoteObject> remoteObject = sm->GetSystemAbility(systemAbilityId);
    if (remoteObject == nullptr) {
        cout << "GetSystemAbility systemAbilityId:" << systemAbilityId << " failed !" << endl;
        return nullptr;
    }
    return remoteObject;
}

void OnDemandHelper::OnLoadSystemAbility(int32_t systemAbilityId)
{
}

void OnDemandHelper::OnDemandLoadCallback::OnLoadSystemAbilitySuccess(int32_t systemAbilityId,
    const sptr<IRemoteObject>& remoteObject)
{
    cout << "OnLoadSystemAbilitySuccess systemAbilityId:" << systemAbilityId << " IRemoteObject result:" <<
        ((remoteObject != nullptr) ? "succeed" : "failed") << endl;
    OnDemandHelper::GetInstance().OnLoadSystemAbility(systemAbilityId);
}

void OnDemandHelper::OnDemandLoadCallback::OnLoadSystemAbilityFail(int32_t systemAbilityId)
{
    cout << "OnLoadSystemAbilityFail systemAbilityId:" << systemAbilityId << endl;
}

void OnDemandHelper::OnDemandLoadCallback::OnLoadSACompleteForRemote(const std::string& deviceId,
        int32_t systemAbilityId, const sptr<IRemoteObject>& remoteObject) 
{
    cout << "OnLoadSACompleteForRemote systemAbilityId:" << systemAbilityId << " IRemoteObject result:" <<
        ((remoteObject != nullptr) ? "succeed" : "failed") << endl;
}
}

int main(int argc, char* argv[])
{
    static const char *PERMS[] = {
        "ohos.permission.DISTRIBUTED_DATASYNC"
    };
    uint64_t tokenId;
    NativeTokenInfoParams infoInstance = {
        .dcapsNum = 0,
        .permsNum = 1,
        .aclsNum = 0,
        .dcaps = nullptr,
        .perms = PERMS,
        .acls = nullptr,
        .processName = "distributedsched",
        .aplStr = "system_core",
    };
    tokenId = GetAccessTokenId(&infoInstance);
    SetSelfTokenID(tokenId);

    OHOS::OnDemandHelper& ondemandHelper = OnDemandHelper::GetInstance();
    string cmd = "load";
    do {
        cout << "please input operation " << endl;
        cin >> cmd;
        int32_t systemAbilityId = 0;
        std::string deviceId;
        cout << "please input systemAbilityId for " << cmd << " operation" << endl;
        cin >> systemAbilityId;
        cout << "please input deviceId for " << cmd << " operation" << endl;
        cin >> deviceId;
        if (systemAbilityId < FIRST_SYS_ABILITY_ID || systemAbilityId > LAST_SYS_ABILITY_ID) {
            cout << "input systemAbilityId:" << systemAbilityId << " invalid!" << endl;
            break;
        }
        int64_t begin = GetTickCount();
        if (cmd == "get") {
            auto remoteObject = ondemandHelper.GetSystemAbility(systemAbilityId);
            cout << "GetSystemAbility result:" << ((remoteObject != nullptr) ? "succeed" : "failed") << " spend:"
                << (GetTickCount() - begin) << " ms" << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "load") {
            int32_t ret = ondemandHelper.OnDemandAbility(systemAbilityId);
            cout << "LoadSystemAbility result:" << ret << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "device") { // get remote networkid
            ondemandHelper.GetDeviceList();
        } else if (cmd == "loadrmt1") { // single thread with one device, one sa, one callback
            int32_t ret = ondemandHelper.LoadRemoteAbility(systemAbilityId, deviceId, nullptr);
            cout << "LoadRemoteAbility result:" << ret << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "loadrmt2") { // one device, one sa, one callback, three thread
            ondemandHelper.LoadRemoteAbilityMuti(systemAbilityId, deviceId);
            cout << "LoadRemoteAbilityMuti result:" << 1 << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "loadrmt3") { // one device, one sa, three callback, three thread
            ondemandHelper.LoadRemoteAbilityMutiCb(systemAbilityId, deviceId);
            cout << "LoadRemoteAbilityMutiCb result:" << 1 << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "loadrmt4") { // one device, three sa, one callback, three thread
            ondemandHelper.LoadRemoteAbilityMutiSA(systemAbilityId, deviceId);
            cout << "LoadRemoteAbilityMutiSA result:" << 1 << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "loadrmt5") { // one device, three sa, three callback, three thread
            ondemandHelper.LoadRemoteAbilityMutiSACb(systemAbilityId, deviceId);
            cout << "LoadRemoteAbilityMutiCb result:" << 1 << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
        } else if (cmd == "loadrmt6") { // two device
            int32_t otherSystemAbilityId = 0;
            cout << "please input another systemabilityId for " << cmd << " operation" << endl;
            cin >> otherSystemAbilityId;
            cout << "please input another deviceId for " << cmd << " operation" << endl;
            std::string otherDevice;
            cin >> otherDevice;
            int32_t ret = ondemandHelper.LoadRemoteAbility(systemAbilityId, deviceId, nullptr);
            cout << "LoadRemoteAbility result:" << ret << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << systemAbilityId << endl;
            ret = ondemandHelper.LoadRemoteAbility(otherSystemAbilityId, otherDevice, nullptr);
            cout << "LoadRemoteAbility result:" << ret << " spend:" << (GetTickCount() - begin) << " ms"
                << " systemAbilityId:" << otherSystemAbilityId << endl;
        } else if (cmd == "loadmuti") {
            for (int i = 0 ; i < 1000; ++i) {
                ondemandHelper.LoadRemoteAbility(systemAbilityId, deviceId, nullptr);
            }
        }

        cout << "-----Input q or Q to quit, [load] for LoadSystemAbility, [get] for GetSystemAbility-----" << endl;
        cmd.clear();
        cin.clear();
        cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
    } while (cmd[0] != 'q' && cmd[0] != 'Q');
    cout << "see you, bye!" << endl;
    return 0;
}
