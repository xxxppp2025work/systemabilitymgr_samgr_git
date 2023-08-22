/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "system_ability_manager_dumper.h"

#include "accesstoken_kit.h"
#include "system_ability_manager.h"
#include "ipc_skeleton.h"
namespace OHOS {
namespace {
const std::string HIDUMPER_PROCESS_NAME = "hidumper_service";
const std::string ARGS_QUERY_SA_STATUS = "-sa";
const std::string ARGS_QUERY_PROCESS_STATUS = "-p";
const std::string ARGS_QUERY_SA_IN_CURRENT_STATUS = "-sm";
const std::string ARGS_HELP = "-h";
const std::string ARGS_QUERY_ALL_SA_STATUS = "-l";
constexpr size_t ONE_ARGS_SIZE = 1;
constexpr size_t TWO_ARGS_SIZE = 2;
}

bool SystemAbilityManagerDumper::Dump(const std::vector<std::string>& args, std::string& result)
{
    result.clear();
    if (!CanDump()) {
        result.append("Dump failed, not allowed");
        return false;
    }
    if (args.size() < ONE_ARGS_SIZE) {
        return DumpDefault(result);
    } else if (args.size() == ONE_ARGS_SIZE) {
        // -l
        if (args[0] == ARGS_QUERY_ALL_SA_STATUS) {
            result.append("-l");
            return true;
        }
        // -h
        if (args[0] == ARGS_HELP) {
            result.append("-h");
            return true;
        }
    } else if (args.size() == TWO_ARGS_SIZE) {
        // -sa
        if (args[0] == ARGS_QUERY_SA_STATUS) {
            result.append("-sa");
            return true;
        }
        // -p
        if (args[0] == ARGS_QUERY_PROCESS_STATUS) {
            result.append("-p");
            return true;
        }
        // -sm
        if (args[0] == ARGS_QUERY_SA_IN_CURRENT_STATUS) {
            result.append("-sm");
            return true;
        }
    }
    IllegalInput(result);
    return false;
}

bool SystemAbilityManagerDumper::CanDump()
{
    uint32_t accessToken = IPCSkeleton::GetCallingTokenID();
    Security::AccessToken::NativeTokenInfo nativeTokenInfo;
    int32_t result = Security::AccessToken::AccessTokenKit::GetNativeTokenInfo(accessToken, nativeTokenInfo);
    if (result == ERR_OK && nativeTokenInfo.processName == HIDUMPER_PROCESS_NAME) {
        return true;
    }
    return false;
}

bool SystemAbilityManagerDumper::DumpDefault(std::string& result)
{
    result.append("SystemAbilityManager Dump\n")
        .append("\n");
    return true;
}

void SystemAbilityManagerDumper::IllegalInput(std::string& result)
{
    result.append("The arguments are illegal and you can enter '-h' for help.\n");
}
} // namespace OHOS