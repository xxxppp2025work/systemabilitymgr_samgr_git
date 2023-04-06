/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *e
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "device_switch_collect.h"

#include "common_event_manager.h"
#include "common_event_support.h"
#include "matching_skills.h"
#include "parameter.h"
#include "parameters.h"
#include "sa_profiles.h"
#include "sam_log.h"
#include "system_ability_definition.h"
#include "system_ability_manager.h"
#include "system_ability_status_change_stub.h"

using namespace std;
using namespace OHOS::AppExecFwk;

namespace OHOS{
namespace {
constexpr int32_t WIFI_ON = 3;
constexpr int32_t WIFI_OFF = 1;
const std::string COMMON_EVENT_WIFI_POWER_STATE = "usual.event.wifi.POWER_STATE";
static const std::string BLUETOOTH_NAME= "settings.wireless.bluetooth_status";
static const std::string WIFI_NAME = "settings.wireless.wifi_status";
}

void DeviceSwitchCollect::CreateCommonEventSubscriber()
{
    EventFwk::MatchingSkills skill = EventFwk::MatchingSkills();
    {
        std::lock_guard<std::mutex> autoLock(switchEventLock_);
        for (auto& switchEventName : switchEventNames_) {
            skill.AddEvent(switchEventName);
        }
    }
    EventFwk::CommonEventSubscribeInfo info(skill);
    SwitchEventSubscriber_ = std::make_shared<SwitchEventSubscriber>(info, this);
}

void DeviceSwitchCollect::Init(const std::list<SaProfile>& saProfiles)
{
    HILOGI("DeviceSwitchCollect Init begin");
    for (auto saProfile : saProfiles) {
        for (auto onDemandEvent : saProfile.startOnDemand) {
            if (onDemandEvent.eventId == SETTING_SWITCH) {
                if (onDemandEvent.name == "settings.wireless.wifi_status") {
                switches_.insert(onDemandEvent.name);
                }
                if (onDemandEvent.name == "settings.wireless.bluetooth_status") {
                switches_.insert(onDemandEvent.name);
                }
            }
        }
        for (auto onDemandEvent : saProfile.stopOnDemand) {
            if (onDemandEvent.eventId == SETTING_SWITCH) {
                if (onDemandEvent.name == "settings.wireless.wifi_status") {
                switches_.insert(onDemandEvent.name);
                }
                if (onDemandEvent.name == "settings.wireless.bluetooth_status") {
                switches_.insert(onDemandEvent.name);
                }
            }
        }
    }
    switchEventNames_.emplace_back(COMMON_EVENT_WIFI_POWER_STATE);
}

int32_t DeviceSwitchCollect::OnStart()
{
    HILOGI("DeviceSwitchCollect OnStart called");
    sptr<SwitchStateListener> switchWifiListener = new SwitchStateListener();
    switchWifiListener->Init(this);
    for (auto switchItem : switches_) {
        if (switchItem == "settings.wireless.wifi_status") {
            std::shared_ptr<WifiSwitchCollect> wifiSwitchCollect =
                std::make_shared<WifiSwitchCollect>();
            wifiSwitchCollect->WatchState(switchWifiListener);
        }
        if (switchItem == "settings.wireless.bluetooth_status") {
            std::shared_ptr<BlueToothSwitchCollect> blueToothSwitchCollect =
                std::make_shared<BlueToothSwitchCollect>();
            blueToothSwitchCollect->WatchState(switchWifiListener);
        }
    }
    return ERR_OK;
}

int32_t DeviceSwitchCollect::OnStop()
{
    HILOGI("DeviceSwitchCollect OnStop called");
    return ERR_OK;
}

void SwitchStateListener::Init(const sptr<DeviceSwitchCollect>& deviceSwitchCollect)
{
    deviceSwitchCollect_ = deviceSwitchCollect;
}

void SwitchBluetoothHostObserver::Init(const sptr<DeviceSwitchCollect>& deviceSwitchCollect)
{
    deviceSwitchCollect_ = deviceSwitchCollect;
}

void SwitchBluetoothHostObserver::OnStateChanged(const int transport, const int status)
{
    HILOGI("DeviceSwitchCollect OnStateChanged, %{public}d", status);
    if (transport == OHOS::Bluetooth::BTTransport::ADAPTER_BREDR) {
        return;
    }
    switch (status) {
        case OHOS::Bluetooth::BTStateID::STATE_TURN_ON: {
            HILOGD("Bluetooth turn on");
            OnDemandEvent event = {SETTING_SWITCH, "settings.wireless.bluetooth_status", "on"};
            if (deviceSwitchCollect_ == nullptr) {
            return;
            }
            deviceSwitchCollect_->ReportEvent(event);
            break;
        }
        case OHOS::Bluetooth::BTStateID::STATE_TURN_OFF: {
            HILOGD("Bluetooth turn off");
            OnDemandEvent event = {SETTING_SWITCH, "settings.wireless.bluetooth_status", "off"};
            if (deviceSwitchCollect_ == nullptr) {
            return;
            }
            deviceSwitchCollect_->ReportEvent(event);
            break;
        }
        default:
            HILOGD("invalid status");
            break;
    }
    return;
}

DeviceSwitchCollect::DeviceSwitchCollect(const sptr<IReport>& report)
    : ICollectPlugin(report)
{
}

void SwitchStateListener::OnAddSystemAbility(int32_t systemAbilityId, const std::string& deviceId)
{
    HILOGI("DeviceSwitchCollect OnAddSystemAbility systemAbilityId:%{public}d", systemAbilityId);
    if (systemAbilityId == COMMON_EVENT_SERVICE_ID) {
        if (deviceSwitchCollect_ == nullptr) {
            HILOGE("DeviceSwitchCollect is nullptr");
            return;
        }
        deviceSwitchCollect_->AddCommonListener();
        return;
    }
    if (systemAbilityId == BLUETOOTH_HOST_SYS_ABILITY_ID) {
        SwitchBluetoothHostObserver* switchBluetoothHostObserver = new SwitchBluetoothHostObserver();
        switchBluetoothHostObserver->Init(deviceSwitchCollect_);
        bool isBluetoothSwitchOn = Bluetooth::BluetoothHost::GetDefaultHost().GetBtState()
            ==Bluetooth::BTStateID::STATE_TURN_ON ? true : false;
        HILOGI("DeviceSwitchCollect Bluetooth is %{public}d", isBluetoothSwitchOn);
        OHOS::Bluetooth::BluetoothHost::GetDefaultHost().RegisterObserver(*switchBluetoothHostObserver);
        return;
    }
    HILOGI("DeviceSwitchCollect OnAddSystemAbility unhandled sysabilityId:%{public}d", systemAbilityId);
}

void SwitchStateListener::OnRemoveSystemAbility(int32_t systemAbilityId, const std::string& deviceId)
{
    HILOGI("OnRemoveSystemAbility: start!");
    return;
}

bool DeviceSwitchCollect::AddCommonListener()
{
    CreateCommonEventSubscriber();
    return EventFwk::CommonEventManager::SubscribeCommonEvent(SwitchEventSubscriber_);
}

SwitchEventSubscriber::SwitchEventSubscriber(const EventFwk::CommonEventSubscribeInfo& subscribeInfo,
    const sptr<DeviceSwitchCollect>& collect)
    :EventFwk::CommonEventSubscriber(subscribeInfo), collect_(collect) {}

void SwitchEventSubscriber::OnReceiveEvent(const EventFwk::CommonEventData& data)
{
    std::string action = data.GetWant().GetAction();
    int32_t code = data.GetCode();
    HILOGI("DeviceSwitchCollect OnReceiveEvent get action: %{public}s, %{public}d", action.c_str(), code);
    if (code == WIFI_ON) {
        OnDemandEvent event = {SETTING_SWITCH, "settings.wireless.wifi_status", "on"};
            if (collect_ == nullptr) {
            return;
            }
            collect_->ReportEvent(event);
    }
    if(code == WIFI_OFF) {
        OnDemandEvent event = {SETTING_SWITCH, "settings.wireless.wifi_status", "on"};
            if (collect_ == nullptr) {
            return;
            }
            collect_->ReportEvent(event);
    }
    return;
}

BlueToothSwitchCollect::BlueToothSwitchCollect()
{
}

int32_t BlueToothSwitchCollect::GetState()
{
    return Bluetooth::BluetoothHost::GetDefaultHost().GetBtState();
}

void BlueToothSwitchCollect::WatchState(const sptr<SwitchStateListener>& listener)
{
    SystemAbilityManager::GetInstance()->SubscribeSystemAbility(BLUETOOTH_HOST_SYS_ABILITY_ID,
        listener);
}

WifiSwitchCollect::WifiSwitchCollect()
{
}

int32_t WifiSwitchCollect::GetState()
{
    return 0;
}

void WifiSwitchCollect::WatchState(const sptr<SwitchStateListener>& listener)
{
    SystemAbilityManager::GetInstance()->SubscribeSystemAbility(COMMON_EVENT_SERVICE_ID,
        listener);
}
}