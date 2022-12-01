/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "iremote_object.h"
#include "c_remote_object_internal.h"
#include "c_remote_object.h"
#include "if_system_ability_manager.h"
#include "ipc_skeleton.h"

using namespace std;
namespace OHOS {
CRemoteObject *GetContextManager(void)
{
    sptr<IRemoteObject> saMgr = IPCSkeleton::GetContextObject();
    if (saMgr == nullptr) {
        return nullptr;
    }
    CRemoteObject *holder = new (std::nothrow) CRemoteProxyHolder();
    if (holder == nullptr) {
        printf("%s: create samgr proxy holder failed\n", __func__);
        return nullptr;
    }
    holder->IncStrongRef(nullptr);
    holder->remote_ = saMgr;
    return holder;
}
}