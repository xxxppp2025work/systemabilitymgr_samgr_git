// Copyright (C) 2024 Huawei Device Co., Ltd.
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

use cxx::{let_cxx_string, UniquePtr};
use ipc::parcel::MsgParcel;
use ipc::remote::{RemoteObj, RemoteStub};

use crate::wrapper::*;
use crate::DumpFlagPriority;

pub struct SystemAbilityManager;

unsafe impl Sync for SystemAbilityManager {}
unsafe impl Send for SystemAbilityManager {}

impl SystemAbilityManager {
    /// List all active system abilities with default dump flag
    /// DUMP_FLAG_PRIORITY_ALL.
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let abilities = SystemAbilityManager::list_system_abilities();
    /// assert!(!abilities.is_empty()):
    /// ```
    pub fn list_system_abilities() -> Vec<String> {
        ListSystemAbilities()
    }

    ///  List all active system abilities with dump flag
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    /// use samgr::DumpFlagPriority;
    ///
    /// let abilities = SystemAbilityManager::list_system_abilities_with_dump_flag(DumpFlagPriority::Critical);
    /// assert!(!abilities.is_empty()):
    /// ```
    pub fn list_system_abilities_with_dump_flag(dump_flag: DumpFlagPriority) -> Vec<String> {
        ListSystemAbilitiesWithDumpFlag(dump_flag as u32)
    }

    /// Get a system ability by its ID. Returns None if the ability is not
    /// loaded. In fact, it calls [`check_system_ability`] multiple times,
    /// blocking for a few seconds if it doesn't exist.
    ///
    /// [`check_system_ability`]: #method.check_system_ability
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let ability = SystemAbilityManager::get_system_ability(DOWNLOAD_SERVICE_ID);
    /// ```
    pub fn get_system_ability(said: i32) -> Option<RemoteObj> {
        RemoteObj::from_sptr(GetSystemAbility(said))
    }

    /// Get a system ability by its ID and device ID. Returns None if the
    /// ability is not loaded
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let ability =
    ///     SystemAbilityManager::get_system_ability_with_device_id(DOWNLOAD_SERVICE_ID, "device_id");
    /// ```
    pub fn get_system_ability_with_device_id(said: i32, device_id: &str) -> Option<RemoteObj> {
        let_cxx_string!(id = device_id);
        RemoteObj::from_sptr(GetSystemAbilityWithDeviceId(said, &id))
    }

    /// Check if a system ability is loaded. Returns None if the ability is not
    /// loaded
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let ability = SystemAbilityManager::check_system_ability(DOWNLOAD_SERVICE_ID);
    /// ```
    pub fn check_system_ability(said: i32) -> Option<RemoteObj> {
        RemoteObj::from_sptr(CheckSystemAbility(said))
    }

    /// Check if a system ability is loaded with device ID. Returns None if the
    /// ability is not loaded
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let ability =
    ///     SystemAbilityManager::check_system_ability_with_device_id(DOWNLOAD_SERVICE_ID, "device_id");
    /// ```
    pub fn check_system_ability_with_device_id(said: i32, device_id: &str) -> Option<RemoteObj> {
        let_cxx_string!(id = device_id);
        RemoteObj::from_sptr(CheckSystemAbilityWithDeviceId(said, &id))
    }

    /// Checks if a system ability is already loaded. If not, attempts to load
    /// it. The operation times out after the specified number of
    /// milliseconds.
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let ability = SystemAbilityManager::load_system_ability(DOWNLOAD_SERVICE_ID, 1000);
    /// ```
    pub fn load_system_ability(said: i32, timeout: i32) -> Option<RemoteObj> {
        RemoteObj::from_sptr(LoadSystemAbility(said, timeout))
    }

    /// Load a system ability with a callback function. The callback is called
    /// when the ability is loaded successfully or fails to load.
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::load_system_ability_with_callback(
    ///     DOWNLOAD_SERVICE_ID,
    ///     |said, obj| {
    ///         println!("ability {} loaded successfully", said);
    ///     },
    ///     |said| {
    ///         println!("ability {} failed to load", said);
    ///     },
    /// );
    /// ```
    pub fn load_system_ability_with_callback(
        said: i32,
        on_success: impl Fn(i32, Option<RemoteObj>) + 'static,
        on_fail: impl Fn(i32) + 'static,
    ) -> i32 {
        let callback = Box::new(LoadSystemAbilityCallback::new(
            Box::new(on_success),
            Box::new(on_fail),
        ));
        LoadSystemAbilityWithCallback(said, callback)
    }

    /// Unload a system ability by its ID
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::unload_system_ability(DOWNLOAD_SERVICE_ID);
    /// ```
    pub fn unload_system_ability(said: i32) -> i32 {
        UnloadSystemAbility(said)
    }

    /// Cancel the unload operation of a system ability by its ID
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::cancel_unload_system_ability(DOWNLOAD_SERVICE_ID);
    /// ```
    pub fn cancel_unload_system_ability(said: i32) -> i32 {
        CancelUnloadSystemAbility(said)
    }

    /// Remove a system ability by its ID
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::remove_system_ability(DOWNLOAD_SERVICE_IDD);
    /// ```
    pub fn remove_system_ability(said: i32) -> i32 {
        RemoveSystemAbility(said)
    }

    /// Unload all idle system abilities
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    ///
    /// SystemAbilityManager::unload_all_idle_system_ability();
    /// ```
    pub fn unload_all_idle_system_ability() -> i32 {
        UnloadAllIdleSystemAbility()
    }

    /// Subscribe a system ability for its add and remove events
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::subscribe_system_ability(
    ///     DOWNLOAD_SERVICE_ID,
    ///     |said, name| {
    ///         println!("ability {} added: {}", said, name);
    ///     },
    ///     |said, name| {
    ///         println!("ability {} removed: {}", said, name);
    ///     },
    /// );
    /// ```
    pub fn subscribe_system_ability(
        said: i32,
        on_add: impl Fn(i32, String) + 'static,
        on_remove: impl Fn(i32, String) + 'static,
    ) -> UnsubscribeHandler {
        let callback = Box::new(SubscribeSystemAbilityCallback::new(
            Box::new(on_add),
            Box::new(on_remove),
        ));
        UnsubscribeHandler::new(Unsubscribe::Ability(SubscribeSystemAbility(said, callback)))
    }

    /// Subscribe system process for its start and stop events
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// SystemAbilityManager::subscribe_system_process(
    ///     |info| {
    ///         println!("process {} started", info.process_name);
    ///     },
    ///     |info| {
    ///         println!("process {} stopped", info.process_name);
    ///     },
    /// );
    /// ```
    pub fn subscribe_system_process(
        on_start: impl Fn(&SystemProcessInfo) + 'static,
        on_stop: impl Fn(&SystemProcessInfo) + 'static,
    ) -> UnsubscribeHandler {
        let callback = Box::new(SubscribeSystemProcessCallback::new(
            Box::new(on_start),
            Box::new(on_stop),
        ));
        UnsubscribeHandler::new(Unsubscribe::Process(SubscribeSystemProcess(callback)))
    }

    /// Add an ability to samgr
    pub fn add_systemability<A: RemoteStub + 'static>(said: i32, ability: A) -> i32 {
        let is_distributed = false;
        let dump_flags = DumpFlagPriority::Default;
        let capability = "";
        let permission = "";
        let stub = AbilityStub::new(ability);
        AddSystemAbility(
            said,
            Box::new(stub),
            AddSystemAbilityConfig {
                is_distributed,
                dump_flags: dump_flags as u32,
                capability: capability.to_string(),
                permission: permission.to_string(),
            },
        )
    }

    /// Add an ability to samgr with extra config
    pub fn add_systemability_with_extra<A: RemoteStub + 'static>(
        said: i32,
        ability: A,
        is_distributed: bool,
        dump_flags: DumpFlagPriority,
        capability: &str,
        permission: &str,
    ) -> i32 {
        let stub = AbilityStub::new(ability);
        AddSystemAbility(
            said,
            Box::new(stub),
            AddSystemAbilityConfig {
                is_distributed,
                dump_flags: dump_flags as u32,
                capability: capability.to_string(),
                permission: permission.to_string(),
            },
        )
    }

    /// Add ondemand ability info.
    pub fn add_ondemand_system_ability_info(said: i32, local_ability_manager_name: &str) -> i32 {
        AddOnDemandSystemAbilityInfo(said, local_ability_manager_name)
    }

    /// Get process info by said.
    pub fn get_system_process_info(said: i32) -> SystemProcessInfo {
        GetSystemProcessInfo(said)
    }

    /// Get running system process info.
    pub fn get_running_system_process() -> Vec<SystemProcessInfo> {
        GetRunningSystemProcess()
    }

    /// Send strategy to SystemAbility.
    pub fn send_strategy(s_type: i32, saids: Vec<i32>, level: i32, action: &str) -> i32 {
        let_cxx_string!(action = action);
        SendStrategy(s_type, saids, level, action)
    }

    /// Get common event extra data id list.
    pub fn get_common_event_extra_data_id_list(
        said: i32,
        extraids: &mut Vec<i64>,
        event_name: &str,
    ) -> i32 {
        let_cxx_string!(event_name = event_name);
        GetCommonEventExtraDataIdlist(said, extraids, &event_name)
    }

    /// Get ondemand reason extra data.    
    pub fn get_on_demand_reason_extra_date(extra_data_id: i64, parcel: &mut MsgParcel) -> i32 {
        GetOnDemandReasonExtraData(extra_data_id, parcel.pin_mut().unwrap())
    }
}

enum Unsubscribe {
    Ability(UniquePtr<UnSubscribeSystemAbilityHandler>),
    Process(UniquePtr<UnSubscribeSystemProcessHandler>),
}

pub struct UnsubscribeHandler {
    inner: Unsubscribe,
}

impl UnsubscribeHandler {
    fn new(inner: Unsubscribe) -> Self {
        Self { inner }
    }

    pub fn unsubscribe(self) {
        match self.inner {
            Unsubscribe::Ability(mut p) => p.pin_mut().UnSubscribe(),
            Unsubscribe::Process(mut p) => p.pin_mut().UnSubscribe(),
        }
    }
}

#[cfg(test)]
mod test {
    use std::sync::atomic::{AtomicBool, Ordering};
    use std::sync::Arc;
    use std::thread::sleep;

    use super::*;
    use crate::definition::{APP_MGR_SERVICE_ID, DOWNLOAD_SERVICE_ID};
    use crate::test::init_access_token;

    #[test]
    fn system_ability_basic_ut() {
        init_access_token();
        let abilities = SystemAbilityManager::list_system_abilities();
        assert!(!abilities.is_empty());
        let abilities =
            SystemAbilityManager::list_system_abilities_with_dump_flag(DumpFlagPriority::High);
        assert!(!abilities.is_empty());
        let ability = SystemAbilityManager::load_system_ability(DOWNLOAD_SERVICE_ID, 7000);
        assert!(ability.is_some());

        loop {
            let ability = SystemAbilityManager::get_system_ability(DOWNLOAD_SERVICE_ID);
            if ability.is_some() {
                break;
            } else {
                SystemAbilityManager::load_system_ability(DOWNLOAD_SERVICE_ID, 7000);
            }
        }
        loop {
            let ability = SystemAbilityManager::check_system_ability(DOWNLOAD_SERVICE_ID);
            if ability.is_some() {
                break;
            } else {
                SystemAbilityManager::load_system_ability(DOWNLOAD_SERVICE_ID, 7000);
            }
        }
    }

    #[test]
    fn system_ability_callback_ut() {
        init_access_token();
        let flag_s_0 = Arc::new(AtomicBool::new(false));
        let flag_f_0 = Arc::new(AtomicBool::new(false));
        let flag_s_1 = flag_s_0.clone();
        let flag_f_1 = flag_f_0.clone();
        SystemAbilityManager::load_system_ability_with_callback(
            DOWNLOAD_SERVICE_ID,
            move |said, obj| {
                if obj.is_some() && said == DOWNLOAD_SERVICE_ID {
                    flag_s_1.store(true, Ordering::SeqCst);
                }
            },
            move |_said| {
                flag_f_1.store(true, Ordering::SeqCst);
            },
        );
        while !flag_s_0.load(Ordering::SeqCst) {
            std::thread::sleep(std::time::Duration::from_secs(1));
        }
        assert!(!flag_f_0.load(Ordering::SeqCst));
    }

    #[test]
    fn system_ability_unload_ut() {
        init_access_token();
        let ability = SystemAbilityManager::load_system_ability(DOWNLOAD_SERVICE_ID, 7000);
        assert!(ability.is_some());
        SystemAbilityManager::unload_system_ability(DOWNLOAD_SERVICE_ID);
        SystemAbilityManager::cancel_unload_system_ability(DOWNLOAD_SERVICE_ID);
        SystemAbilityManager::remove_system_ability(DOWNLOAD_SERVICE_ID);
        assert_eq!(SystemAbilityManager::unload_all_idle_system_ability(), 0);
    }

    #[test]
    fn subscribe_system_ability_ut() {
        init_access_token();
        SystemAbilityManager::subscribe_system_ability(
            DOWNLOAD_SERVICE_ID,
            move |said, name| {
                println!("ability added {} {}", said, name);
            },
            move |said, name| {
                println!("ability removed {} {}", said, name);
            },
        );
        let handler = SystemAbilityManager::subscribe_system_ability(
            APP_MGR_SERVICE_ID,
            |_, _| {},
            |_, _| {},
        );
        handler.unsubscribe();
        sleep(std::time::Duration::from_secs(100));
    }

    #[test]
    fn subscribe_system_process_ut() {
        init_access_token();
        SystemAbilityManager::subscribe_system_process(
            move |info| {
                println!("process started {}", info.process_name);
            },
            |info| {
                println!("process stopped {}", info.process_name);
            },
        );
        let handler = SystemAbilityManager::subscribe_system_process(|_| {}, |_| {});
        handler.unsubscribe();
    }

    #[test]
    fn system_ability_info_ut() {
        init_access_token();
        let info = SystemAbilityManager::get_system_process_info(3706);
        println!("process name is {:?}", info);
        let infos = SystemAbilityManager::get_running_system_process();
        println!("running process len {:?}", infos.len());
        println!("running process last item is {:?}", infos.last());
    }
}
