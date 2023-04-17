/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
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
#ifndef SAMGR_C_LOAD_SYSTEM_ABILITY_INTERNAL_H
#define SAMGR_C_LOAD_SYSTEM_ABILITY_INTERNAL_H

#include "system_ability_load_callback_stub.h"
#include "c_load_system_ability.h"
struct CSystemAbilityLoadCallbackInner {
    CSystemAbilityLoadCallbackInner(const void *userData);
    ~CSystemAbilityLoadCallbackInner();
    const void *GetUserData()
    {
        return userData_;
    };
    void SetUserData(const void *userData)
    {
        userData_ = userData;
    };
    CSystemAbilityLoadCallback *CSystemAbilityLoadCallback_ = nullptr;
private:
    const void *userData_;
};

struct CSystemAbilityLoadCallback : public OHOS::SystemAbilityLoadCallbackStub {
public:
    CSystemAbilityLoadCallback(CLoadCallback *cLoadcallback, OnLoadSystemAbilitySuccessCb onLoadSuccess,
        OnLoadSystemAbilityFailCb onLoadFail);
    ~CSystemAbilityLoadCallback();
    void OnLoadSystemAbilitySuccess(int32_t systemAbilityId, const CRemoteObject &remoteObject) override;
    void OnLoadSystemAbilityFail(int32_t systemAbilityId) override;
    void SetCLoadCallback(CLoadCallback *cLoadcallback)
    {
        cLoadcallback_ = cLoadcallback;
    };
private:
    CLoadCallback *cLoadcallback_;
    OnLoadSystemAbilitySuccessCb onLoadsystemAbilitysuccessCb_;
    OnLoadSystemAbilityFailCb onLoadsystemAbilityfailCb_;
};
#endif /* SAMGR_C_LOAD_SYSTEM_ABILITY_INTERNAL_H */