/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "local_ability_manager_proxy.h"
#include "ipc_types.h"
#include "parcel.h"
#include "hilog_base/log_base.h"

using namespace std;

#define HiLogBase(level, fmt, args...) \
    (void)HiLogBasePrint(LOG_CORE, level, 0xD001800, "SA", fmt, ##args)

namespace OHOS {
bool LocalAbilityManagerProxy::StartAbility(int32_t systemAbilityId)
{
    if (systemAbilityId <= 0) {
        HiLogBase(LOG_WARN, "StartAbility systemAbilityId invalid.");
        return false;
    }

    sptr<IRemoteObject> iro = Remote();
    if (iro == nullptr) {
        HiLogBase(LOG_ERROR, "StartAbility Remote return null");
        return false;
    }

    MessageParcel data;
    if (!data.WriteInterfaceToken(LOCAL_ABILITY_MANAGER_INTERFACE_TOKEN)) {
        HiLogBase(LOG_WARN, "StartAbility interface token check failed");
        return false;
    }
    bool ret = data.WriteInt32(systemAbilityId);
    if (!ret) {
        HiLogBase(LOG_WARN, "StartAbility write systemAbilityId failed!");
        return false;
    }

    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    int32_t status = iro->SendRequest(START_ABILITY_TRANSACTION, data, reply, option);
    if (status != NO_ERROR) {
        HiLogBase(LOG_ERROR, "StartAbility SendRequest failed, return value : %{public}d", status);
        return false;
    }
    return true;
}
}
