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

#ifndef OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_TIMED_COLLECT_H
#define OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_TIMED_COLLECT_H
#include "icollect_plugin.h"

#include <list>
#include <map>
#include <mutex>
#include <set>
#include <time.h>

#include "preferences.h"

namespace OHOS {
class PreferencesUtil;
class DeviceTimedCollect : public ICollectPlugin {
public:
    explicit DeviceTimedCollect(const sptr<IReport>& report);
    ~DeviceTimedCollect() = default;

    int32_t OnStart() override;
    int32_t OnStop() override;
    void Init(const std::list<SaProfile>& saProfiles) override;
    int32_t AddCollectEvent(const OnDemandEvent& event) override;
    int32_t RemoveUnusedEvent(const OnDemandEvent& event) override;
private:
    void SaveTimedEvent(const OnDemandEvent& onDemandEvent);
    void PostLoopTaskLocked(int32_t interval, bool persistence);
    void PostPersistenceTimerLocked(int32_t interval);
    void PostTimerLocked(int32_t interval);
    void PersistenceTimerProcessing();
    void TimeSetPost();
    void PersitenceTimeSetPost();
    void orderTimePost();
    void persitenceOrderTimedSetPost();
    void RemoveTimedSet(int32_t interval);
    void RemovePersitenceTimedSet(int32_t interval);
    int32_t ParseTime(const std::string& timeString);
    void PostOrderTimeTaskLocked(const std::string& timeString, bool persistence);
    std::set<int32_t> timedSet_;
    std::set<int32_t> persitenceTimedSet_;
    std::set<std::string> orderTimedSet_;
    std::set<std::string> persitenceOrderTimedSet_;
    std::mutex orderTimeSetLock_;
    std::mutex timedSetLock_;
    std::mutex persitenceTimedSetLock_;
    std::mutex persitenceOrderTimedSetLock_;
    std::map<int32_t, std::function<void()>> loopTasks_;
    std::map<int32_t, std::function<void()>> orderTimeTasks_;
    std::map<int32_t, std::function<void()>> persitenceTasks_;
    std::map<int32_t, std::function<void()>> persitenceOrderTimedTasks_;
    std::shared_ptr<PreferencesUtil> preferencesUtil_;
};

class PreferencesUtil {
public:
    static std::shared_ptr<PreferencesUtil> GetInstance();
    PreferencesUtil() = default;
    ~PreferencesUtil() = default;

    bool SaveLong(const std::string &key, int64_t value);
    bool SaveFloat(const std::string &key, float value);

    int64_t ObtainLong(const std::string &key, int64_t defValue);
    float ObtainFloat(const std::string &key, float defValue);
    std::map<std::string, NativePreferences::PreferencesValue> ObtainAll();

    bool IsExist(const std::string &key);
    bool Remove(const std::string &key);
    bool RemoveAll();

private:
    std::shared_ptr<NativePreferences::Preferences> GetPreference();
    std::string GetPath();
    bool RefreshSync();

    template <typename T>
    bool Save(const std::string &key, const T &defValue);

    bool SaveInner(std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const int64_t &value);
    bool SaveInner(std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const float &value);

    template <typename T>
    T Obtain(const std::string &key, const T &defValue);
    
    int64_t ObtainInner(
        std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const int64_t &defValue);
    float ObtainInner(
        std::shared_ptr<NativePreferences::Preferences> ptr, const std::string &key, const float &defValue);
};


class TimeUtils {
public:
    static int64_t GetTimestamp()
    {
        time_t currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        return static_cast<int64_t>(currentTime);
    }
};
} // namespace OHOS
#endif // OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_TIMED_COLLECT_H
