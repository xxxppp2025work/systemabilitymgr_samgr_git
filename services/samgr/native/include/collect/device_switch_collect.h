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

#ifndef OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_SWITCH_COLLECT_H
#define OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_SWITCH_COLLECT_H

#include "bluetooth_host.h"
#include "common_event_subscriber.h"
#include "event_handler.h"
#include "icollect_plugin.h"
#include "system_ability_status_change_stub.h"
#include <set>
#include <list>
#include <vector>
#include <mutex>

namespace OHOS {
class DeviceSwitchCollect : public ICollectPlugin {
public:
    explicit DeviceSwitchCollect(const sptr<IReport>& report);
    ~DeviceSwitchCollect() = default;
    int32_t OnStart() override;
    int32_t OnStop() override;
    bool AddCommonListener();
    void Init(const std::list<SaProfile>& saProfiles);
private:
    void CreateCommonEventSubscriber();
    std::shared_ptr<EventFwk::CommonEventSubscriber> SwitchEventSubscriber_ = nullptr;
    std::mutex switchEventLock_;
    std::vector<std::string> switchEventNames_;
    std::set<std::string> switches_;
};

class SwitchBluetoothHostObserver final : public Bluetooth::BluetoothHostObserver {
public:
    void Init(const sptr<DeviceSwitchCollect>& deviceSwitchCollect);
    void OnStateChanged(const int transport, const int status) override;
    void OnDiscoveryStateChanged(int status) override {};
    void OnDiscoveryResult(const Bluetooth::BluetoothRemoteDevice &device) override {};
    void OnPairRequested(const Bluetooth::BluetoothRemoteDevice &device) override {};
    void OnPairConfirmed(const Bluetooth::BluetoothRemoteDevice &device, int reqType, int number) override {};
    void OnScanModeChanged(int mode) override {};
    void OnDeviceNameChanged(const std::string &deviceName) override {};
    void OnDeviceAddrChanged(const std::string &address) override {};
private:
    sptr<DeviceSwitchCollect> deviceSwitchCollect_;
};

class SwitchEventSubscriber : public EventFwk::CommonEventSubscriber {
public:
    SwitchEventSubscriber(const EventFwk::CommonEventSubscribeInfo& subscribeInfo,
        const sptr<DeviceSwitchCollect>& collect);
    ~SwitchEventSubscriber() override = default;
    void OnReceiveEvent(const EventFwk::CommonEventData& data) override;
private:
    wptr<DeviceSwitchCollect> collect_;
};

class SwitchStateListener : public SystemAbilityStatusChangeStub {
public:
    void OnAddSystemAbility(int32_t systemAbilityId, const std::string& deviceId) override;
    void OnRemoveSystemAbility(int32_t systemAbilityId, const std::string& deviceId) override;
    void Init(const sptr<DeviceSwitchCollect>& deviceSwitchCollect);
private:
    sptr<DeviceSwitchCollect> deviceSwitchCollect_;
};

class ISwitchCollect {
public:
    virtual int32_t GetState() = 0;
    virtual void WatchState(const sptr<SwitchStateListener>& listener) = 0;
};

class BlueToothSwitchCollect : public ISwitchCollect {
public:
    BlueToothSwitchCollect();
    virtual ~BlueToothSwitchCollect() = default;
    int32_t GetState() override;
    void WatchState(const sptr<SwitchStateListener>& listener) override;
};

class WifiSwitchCollect : public ISwitchCollect {
public:
    WifiSwitchCollect();
    virtual ~WifiSwitchCollect() = default;
    int32_t GetState() override;
    void WatchState(const sptr<SwitchStateListener>& listener) override;
};
} // namespace OHOS
#endif // OHOS_SYSTEM_ABILITY_MANAGER_DEVICE_PARAM_COLLECT_H