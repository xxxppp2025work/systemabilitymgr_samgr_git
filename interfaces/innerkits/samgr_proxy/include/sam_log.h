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

#ifndef SERVICES_SAMGR_NATIVE_INCLUDE_SAM_LOG_H_
#define SERVICES_SAMGR_NATIVE_INCLUDE_SAM_LOG_H_

#include "hilog_base/log_base.h"

namespace OHOS {

#ifdef HILOGF
#undef HILOGF
#endif

#ifdef HILOGE
#undef HILOGE
#endif

#ifdef HILOGW
#undef HILOGW
#endif

#ifdef HILOGI
#undef HILOGI
#endif

#ifdef HILOGD
#undef HILOGD
#endif

#define SAMGR_LOG(level, ...) HiLogBasePrint(LOG_CORE, level, 0xD001800, "SAMGR", ##__VA_ARGS__)

#define HILOGF(...) SAMGR_LOG(LOG_FATAL, ##__VA_ARGS__)
#define HILOGE(...) SAMGR_LOG(LOG_ERROR, ##__VA_ARGS__)
#define HILOGW(...) SAMGR_LOG(LOG_WARN,  ##__VA_ARGS__)
#define HILOGI(...) SAMGR_LOG(LOG_INFO,  ##__VA_ARGS__)
#define HILOGD(...) SAMGR_LOG(LOG_DEBUG, ##__VA_ARGS__)
} // namespace OHOS

#endif // #ifndef SERVICES_SAMGR_NATIVE_INCLUDE_SAM_LOG_H_
