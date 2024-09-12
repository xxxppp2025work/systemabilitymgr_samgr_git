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

#ifndef SERVICES_SAMGR_NATIVE_INCLUDE_ONDEMAND_REASON_EXTRA_DATA_H
#define SERVICES_SAMGR_NATIVE_INCLUDE_ONDEMAND_REASON_EXTRA_DATA_H

#include <map>
#include <string>
#include "parcel.h"

namespace OHOS {
class OnDemandReasonExtraData : public Parcelable {
public:
    OnDemandReasonExtraData() = default;
    OnDemandReasonExtraData(int32_t code, const std::string& data, const std::map<std::string, std::string>& want);
    std::string GetData() const;
    int32_t GetCode() const;
    const std::map<std::string, std::string>& GetWant() const;
    bool Marshalling(Parcel& parcel) const override;
    static OnDemandReasonExtraData *Unmarshalling(Parcel& parcel);
private:
    int32_t code_ = -1;
    std::string data_;
    std::map<std::string, std::string> want_;
};
} // namespace OHOS

#endif // !defined(SERVICES_SAMGR_NATIVE_INCLUDE_ONDEMAND_REASON_EXTRA_DATA_H)
