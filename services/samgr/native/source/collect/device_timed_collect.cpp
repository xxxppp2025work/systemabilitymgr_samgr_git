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

#include "device_timed_collect.h"

#include <algorithm>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#include "preferences_errno.h"
#include "preferences_helper.h"
#include "preferences_value.h"
#include "sam_log.h"
#include "sa_profiles.h"
#include "system_ability_manager.h"

using namespace std;

namespace OHOS {
namespace {
const std::string LOOP_EVENT = "loopevent";
const std::string ORDERTIME_EVENT = "ordertimeevent";
constexpr int32_t MIN_INTERVAL = 30;
}

DeviceTimedCollect::DeviceTimedCollect(const sptr<IReport>& report)
    : ICollectPlugin(report)
{
}

void DeviceTimedCollect::Init(const std::list<SaProfile>& saProfiles)
{
    for (auto& saProfile : saProfiles) {
        for (auto& onDemandEvent : saProfile.startOnDemand.onDemandEvents) {
            SaveTimedEvent(onDemandEvent);
        }
        for (auto& onDemandEvent : saProfile.stopOnDemand.onDemandEvents) {
            SaveTimedEvent(onDemandEvent);
        }
    }
    HILOGD("DeviceTimedCollect timedSet count: %{public}zu", timedSet_.size());
}

void DeviceTimedCollect::ProcessPersistenceTimer()
{
    preferencesUtil_ = PreferencesUtil::GetInstance();
    std::map<std::string, NativePreferences::PreferencesValue> allData = preferencesUtil_->ObtainAll();
    int64_t currentTime = TimeUtils::GetTimestamp();
    for (const auto& [intervalStr, triggerTime] : allData) {
        HILOGI("DeviceTimedCollect key is %{public}s, %{public}lld", intervalStr.c_str(), int64_t(triggerTime));
        int64_t disTime = static_cast<int64_t>(triggerTime) - currentTime;
        std::string orginTime = intervalStr;
        if (intervalStr.find(':') != string::npos) {
            if (disTime <= 0) {
                OnDemandEvent event = { TIMED_EVENT, ORDERTIME_EVENT, orginTime, -1, true };
                HILOGI("disTime");
                ReportEvent(event);
                preferencesUtil_->Remove(orginTime);
            } else {
                orderTimeTasks_[disTime] = [this, orginTime, disTime] () {
                    OnDemandEvent event = { TIMED_EVENT, ORDERTIME_EVENT, orginTime, -1, true };
                    lock_guard<mutex> autoLock(orderTimeSetLock_);
                    if (persitenceOrderTimedSet_.find(orginTime) != persitenceOrderTimedSet_.end()) {
                        HILOGI("DeviceTimedCollect ReportEvent interval: %{public}lld", disTime);
                        ReportEvent(event);
                        preferencesUtil_->Remove(orginTime);
                    } else {
                        HILOGI("DeviceTimedCollect interval %{public}lld has been remove", disTime);
                    }
                };
                PostDelayTask(orderTimeTasks_[disTime], disTime);
            }
        } else {
        int64_t interval = atoi(intervalStr.c_str());
        if (static_cast<int64_t>(triggerTime) - interval > currentTime) {
            HILOGW("currentTime maybe to small, currentTime is %{public}lld", int64_t(currentTime));
            continue;
        }
        if (interval < MIN_INTERVAL) {
            HILOGW("interval maybe to small, interval is %{public}lld", int64_t(interval));
            continue;
        }
        persitenceTasks_[interval] = [this, interval] () {
            OnDemandEvent event = { TIMED_EVENT, LOOP_EVENT, to_string(interval), -1, true };
            ReportEvent(event);
            int64_t currentTime = TimeUtils::GetTimestamp();
            int64_t upgradeTime = currentTime + static_cast<int64_t>(interval);
            HILOGI("interval is %{public}lld, currentTime is %{public}lld, triggerTime is %{public}lld", interval, currentTime, int64_t(upgradeTime));
            preferencesUtil_->SaveLong(to_string(interval), upgradeTime);
            PostDelayTask(persitenceTasks_[interval], interval);
        };
        if (disTime <= 0) {
            OnDemandEvent event = { TIMED_EVENT, LOOP_EVENT, intervalStr, -1, true };
            ReportEvent(event);
            currentTime = TimeUtils::GetTimestamp();
            // In order to enable the timer to start on time next time and make up for the missing time
            disTime = interval - abs(disTime) % interval;
            int64_t upgradeTime = currentTime + static_cast<int64_t>(disTime);
            preferencesUtil_->SaveLong(to_string(interval), upgradeTime);
            PostDelayTask(persitenceTasks_[interval], disTime);
            HILOGI("overtime interval is %{public}s, currentTime is %{public}lld, triggerTime is %{public}lld", intervalStr.c_str(), currentTime, int64_t(triggerTime));
        } else {
            HILOGI("DeviceTimedCollect ReportEvent distime > 0 distime is %{public}lld", int64_t(disTime));
            PostDelayTask(persitenceTasks_[interval], disTime);
        }
    }
    }
}

void DeviceTimedCollect::SaveTimedEvent(const OnDemandEvent& onDemandEvent)
{
    if (onDemandEvent.eventId == TIMED_EVENT && onDemandEvent.name == LOOP_EVENT) {
        HILOGI("DeviceTimedCollect save timed task: %{public}s", onDemandEvent.value.c_str());
        int32_t interval = atoi(onDemandEvent.value.c_str());
        if (interval < MIN_INTERVAL) {
            HILOGE("DeviceTimedCollect invalid interval %{public}s", onDemandEvent.value.c_str());
            return;
        }
        if (onDemandEvent.persistence) {
            lock_guard<mutex> autoLock(persitenceTimedSetLock_);
            persitenceTimedSet_.insert(interval);
        } else {
            lock_guard<mutex> autoLock(timedSetLock_);
            timedSet_.insert(interval);
        }
    } else if (onDemandEvent.eventId == TIMED_EVENT
        && onDemandEvent.name == ORDERTIME_EVENT) {
                if (onDemandEvent.persistence) {
                    lock_guard<mutex> autoLock(persitenceOrderTimedSetLock_);
                    HILOGI("persitenceOrderTimedSetLock_");
                    persitenceOrderTimedSet_.insert(onDemandEvent.value);
                } else {
                    HILOGI("DeviceTimedCollect invalid interval %{public}s", onDemandEvent.value.c_str());
                    lock_guard<mutex> autoLock(orderTimeSetLock_);
                    HILOGI("orderTimeSetLock_");
                    orderTimedSet_.insert(onDemandEvent.value);
                }
                HILOGI("DeviceTimedCollect save ordertime task: %{public}s", onDemandEvent.value.c_str());
    }
}

void DeviceTimedCollect::PostLoopTaskLocked(int32_t interval, bool persistence)
{
    if (persistence) {
        PostPersistenceTimerLocked(interval);
    } else {
        PostTimerLocked(interval);
    }
}

void DeviceTimedCollect::PostPersistenceTimerLocked(int32_t interval)
{
    if (persitenceTasks_.count(interval) > 0)
        return;
    persitenceTasks_[interval] = [this, interval] () {
        OnDemandEvent event = { TIMED_EVENT, LOOP_EVENT, to_string(interval), -1, true };
        ReportEvent(event);
        int64_t currentTime = TimeUtils::GetTimestamp();
        int64_t upgradeTime = currentTime + interval;
        HILOGI("interval is %{public}d, currentTime is %{public}lld, triggerTime is %{public}lld", interval, currentTime, upgradeTime);
        preferencesUtil_->SaveLong(to_string(interval), upgradeTime);
        PostDelayTask(persitenceTasks_[interval], interval);
    };
    int64_t currentTime = TimeUtils::GetTimestamp();
    int64_t upgradeTime = currentTime + interval;
    preferencesUtil_->SaveLong(to_string(interval), upgradeTime);
    PostDelayTask(persitenceTasks_[interval], interval);
    HILOGI("DeviceTimedCollect save persistence time %{public}lld, interval time %{public}d", upgradeTime, interval);
}

void DeviceTimedCollect::PostTimerLocked(int32_t interval)
{
    if (loopTasks_.count(interval) > 0) {
        HILOGE("DeviceTimedCollect interval has been post");
        return;
    }
    loopTasks_[interval] = [this, interval] () {
        OnDemandEvent event = { TIMED_EVENT, LOOP_EVENT, to_string(interval) };
        lock_guard<mutex> autoLock(timedSetLock_);
        if (timedSet_.find(interval) != timedSet_.end()) {
            HILOGI("DeviceTimedCollect ReportEvent interval: %{public}d", interval);
            ReportEvent(event);
            PostDelayTask(loopTasks_[interval], interval);
        } else {
            HILOGD("DeviceTimedCollect interval %{public}d has been remove", interval);
        }
    };
    PostDelayTask(loopTasks_[interval], interval);
}

void DeviceTimedCollect::PostOrderTimeTaskLocked(const std::string& timeString, bool persistence)
{
    HILOGI("PostOrderTimeTaskLocked start");
    // target - now
    int32_t timegap = ParseTime(timeString);
    if (timegap <= 0) {
        HILOGW("timeString must larger than now");
        return;
    }
    if (persistence) {
        persitenceOrderTimedTasks_[timegap] = [this, timeString, timegap] () {
            OnDemandEvent event = { TIMED_EVENT, ORDERTIME_EVENT, timeString, -1, true };
            lock_guard<mutex> autoLock(persitenceOrderTimedSetLock_);
            if (persitenceOrderTimedSet_.find(timeString) != persitenceOrderTimedSet_.end()) {
                HILOGI("DeviceTimedCollect ReportEvent interval: %{public}d", timegap);
                ReportEvent(event);
                preferencesUtil_->Remove(timeString);
            } else {
                HILOGI("DeviceTimedCollect interval %{public}d has been remove", timegap);
            }
        };
        int64_t currentTime = TimeUtils::GetTimestamp();
        int64_t upgradeTime = currentTime + timegap;
        preferencesUtil_->SaveLong(timeString, upgradeTime);
        PostDelayTask(persitenceOrderTimedTasks_[timegap], timegap);
        HILOGI("DeviceTimedCollect save persistence time %{public}lld, interval time %{public}d", upgradeTime, timegap);
    } else {
        orderTimeTasks_[timegap] = [this, timeString, timegap] () {
            OnDemandEvent event = { TIMED_EVENT, ORDERTIME_EVENT, timeString };
            lock_guard<mutex> autoLock(orderTimeSetLock_);
            ReportEvent(event);
            HILOGI("posttask timegap ");
        };
        HILOGI("timegap = %{public}d", timegap);
        PostDelayTask(orderTimeTasks_[timegap], timegap);
    }
}

int32_t DeviceTimedCollect::ParseTime(const std::string& timeString)
{
    const char* inputTime_c = timeString.c_str();
    HILOGI("ordertime is %{public}s", inputTime_c);
    char* inputTimeCast = const_cast<char*>(inputTime_c);
    std::tm inputTime;
    strptime(inputTimeCast, "%Y-%m-%d-%H:%M:%S", &inputTime);
    HILOGI("time of null = %{public}lld", time(nullptr));
    std::time_t orderTime = mktime(&inputTime);
    HILOGI("orderTime = %{public}lld", orderTime);
    int32_t timegap = static_cast<int32_t> (orderTime - time(nullptr));
    HILOGI("timegap = %{public}d", timegap);
    HILOGI("year is %{public}d, month is %{public}d, day is %{public}d, hour is %{public}d, minute is %{public}d, second is %{public}d",
        inputTime.tm_year, inputTime.tm_mon, inputTime.tm_mday, inputTime.tm_hour, inputTime.tm_min, inputTime.tm_sec);
    return timegap;
}

int32_t DeviceTimedCollect::OnStart()
{
    HILOGI("DeviceTimedCollect OnStart called");
    ProcessPersistenceTimer();
    PostTimeSet();
    PostPersitenceTimeSet();
    orderTimePost();
    persitenceOrderTimedSetPost();
    return ERR_OK;
}

void DeviceTimedCollect::PostTimeSet()
{
    lock_guard<mutex> autoLock(timedSetLock_);
    for (auto it = timedSet_.begin(); it != timedSet_.end(); ++it) {
        HILOGI("DeviceTimedCollect send task: %{public}d", *it);
        PostLoopTaskLocked(*it, false);
    }
}

void DeviceTimedCollect::PostPersitenceTimeSet()
{
    lock_guard<mutex> autoLock(persitenceTimedSetLock_);
    for (auto it = persitenceTimedSet_.begin(); it != persitenceTimedSet_.end(); ++it) {
        HILOGI("DeviceTimedCollect send persitence task: %{public}d", *it);
        PostLoopTaskLocked(*it, true);
    }
}

void DeviceTimedCollect::orderTimePost()
{
    lock_guard<mutex> autoLock(orderTimeSetLock_);
    for(std::set<std::string>::iterator it = orderTimedSet_.begin(); it != orderTimedSet_.end(); ++it) {
        HILOGI("DeviceTimedCollect send ordertimetask: %{public}s", (*it).c_str());
        PostOrderTimeTaskLocked(*it, false);
    }
}

void DeviceTimedCollect::persitenceOrderTimedSetPost()
{
    lock_guard<mutex> autoLock(persitenceOrderTimedSetLock_);
    for (auto it = persitenceOrderTimedSet_.begin(); it != persitenceOrderTimedSet_.end(); ++it) {
        HILOGI("DeviceTimedCollect send persitence task: %{public}s", (*it).c_str());
        PostOrderTimeTaskLocked(*it, true);
    }
}

int32_t DeviceTimedCollect::OnStop()
{
    HILOGI("DeviceTimedCollect OnStop called");
    return ERR_OK;
}

int32_t DeviceTimedCollect::AddCollectEvent(const OnDemandEvent& event)
{
    if (event.name != LOOP_EVENT) {
        HILOGE("DeviceTimedCollect invalid event name: %{public}s", event.name.c_str());
        return ERR_INVALID_VALUE;
    }
    int32_t interval = atoi(event.value.c_str());
    if (interval < MIN_INTERVAL) {
        HILOGE("DeviceTimedCollect invalid interval: %{public}d", interval);
        return ERR_INVALID_VALUE;
    }
    if (event.persistence) {
        lock_guard<mutex> autoLock(persitenceTimedSetLock_);
        persitenceTimedSet_.insert(interval);
        PostLoopTaskLocked(interval, true);
        return ERR_OK;
    }
    std::lock_guard<std::mutex> autoLock(timedSetLock_);
    auto iter = timedSet_.find(interval);
    if (iter != timedSet_.end()) {
        return ERR_OK;
    }
    HILOGI("DeviceTimedCollect add collect events: %{public}d", interval);
    timedSet_.insert(interval);
    PostLoopTaskLocked(interval, false);
    return ERR_OK;
}

int32_t DeviceTimedCollect::RemoveUnusedEvent(const OnDemandEvent& event)
{
    if (event.name != LOOP_EVENT) {
        HILOGE("DeviceTimedCollect invalid event name: %{public}s", event.name.c_str());
        return ERR_INVALID_VALUE;
    }
    int32_t interval = atoi(event.value.c_str());
    if (event.persistence) {
        RemovePersitenceTimedSet(interval);
    } else {
        RemoveTimedSet(interval);
    }
    return ERR_OK;
}

void DeviceTimedCollect::RemoveTimedSet(int32_t interval)
{
    std::lock_guard<std::mutex> autoLock(timedSetLock_);
    auto iter = timedSet_.find(interval);
    if (iter != timedSet_.end()) {
        HILOGI("DeviceTimedCollect remove interval: %{public}d", interval);
        timedSet_.erase(iter);
        loopTasks_.erase(interval);
    }
}

void DeviceTimedCollect::RemovePersitenceTimedSet(int32_t interval)
{
    std::lock_guard<std::mutex> autoLock(persitenceTimedSetLock_);
    auto iter = persitenceTimedSet_.find(interval);
    if (iter != persitenceTimedSet_.end()) {
        HILOGI("DeviceTimedCollect remove interval: %{public}d", interval);
        persitenceTimedSet_.erase(iter);
        persitenceTasks_.erase(interval);
    }
}
}
