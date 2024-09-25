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

#include "nlohmann/json.hpp"
#include "ondemand_reason_extra_data.h"
#include "sam_log.h"

namespace OHOS {
static nlohmann::json StringToJsonObj(const std::string& eventStr)
{
    nlohmann::json jsonObj = nlohmann::json::object();
    if (eventStr.empty()) {
        return jsonObj;
    }
    nlohmann::json eventJson = nlohmann::json::parse(eventStr, nullptr, false);
    if (eventJson.is_discarded()) {
        HILOGE("parse eventStr to json failed");
        return jsonObj;
    }
    if (!eventJson.is_object()) {
        HILOGE("eventStr converted result is not a jsonObj");
        return jsonObj;
    }
    return eventJson;
}

OnDemandReasonExtraData::OnDemandReasonExtraData(int32_t code, const std::string& data,
    const std::map<std::string, std::string>& want)
{
    code_ = code;
    data_ = data;
    want_ = want;
}

std::string OnDemandReasonExtraData::GetData() const
{
    return data_;
}

int32_t OnDemandReasonExtraData::GetCode() const
{
    return code_;
}

const std::map<std::string, std::string>& OnDemandReasonExtraData::GetWant() const
{
    return want_;
}

bool OnDemandReasonExtraData::Marshalling(Parcel& parcel) const
{
    if (!parcel.WriteInt32(code_)) {
        return false;
    }
    if (!parcel.WriteString(data_)) {
        return false;
    }
    nlohmann::json payload;
    for (auto it = want_.begin(); it != want_.end(); ++it) {
        payload[it->first] = it->second;
    }
    if (!parcel.WriteString(payload.dump())) {
        return false;
    }
    return true;
}

OnDemandReasonExtraData *OnDemandReasonExtraData::Unmarshalling(Parcel& parcel)
{
    int32_t code = 0;
    if (!parcel.ReadInt32(code)) {
        return nullptr;
    }
    std::string data;
    if (!parcel.ReadString(data)) {
        return nullptr;
    }
    std::map<std::string, std::string> want;
    nlohmann::json payload = StringToJsonObj(parcel.ReadString());
    for (nlohmann::json::iterator it = payload.begin(); it != payload.end(); ++it) {
        if (it.value().is_string()) {
            want[it.key()] = it.value();
        }
    }
    OnDemandReasonExtraData* extraData = new OnDemandReasonExtraData(code, data, want);
    return extraData;
}
}