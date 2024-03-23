use crate::wrapper::{
    AbilityStub, GetSystemAbilityManager, SystemAbilityManagerWrapper, SystemProcessInfo,
    UnSubscribeSystemAbilityHandler, UnSubscribeSystemProcessHandler,
};
use crate::DumpFlagPriority;
use cxx::{let_cxx_string, UniquePtr};
use ipc::remote::RemoteObj;
use ipc::remote::RemoteStub;

pub struct SystemAbilityManager {
    inner: UniquePtr<SystemAbilityManagerWrapper>,
}

unsafe impl Sync for SystemAbilityManager {}
unsafe impl Send for SystemAbilityManager {}

impl SystemAbilityManager {
    /// Creates a new SystemAbiliyManager
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// ```
    pub fn new() -> Self {
        Self {
            inner: GetSystemAbilityManager(),
        }
    }

    ///
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// let context = sysm.get_context_manager();
    /// ```
    pub fn get_context_manager(&self) -> Option<RemoteObj> {
        RemoteObj::try_new(self.inner.GetContextManager())
    }

    /// let abilities = sysm.list_system_ability();
    ///
    ///
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// ```
    pub fn list_system_ability(&self, dump_flag: Option<DumpFlagPriority>) -> Vec<String> {
        match dump_flag {
            Some(val) => self.inner.ListSystemAbilitiesWithDumpFlag(val as u32),
            None => self.inner.ListSystemAbilities(),
        }
    }
    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// let request_abilty = sysm.get_system_ability(3706,None);
    /// ```
    pub fn get_system_ability(&self, said: i32) -> Option<RemoteObj> {
        RemoteObj::try_new(self.inner.GetSystemAbility(said))
    }

    /// # Example
    /// ```rust
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// ```
    pub fn get_system_ability_with_device_id(
        &self,
        said: i32,
        device_id: &str,
    ) -> Option<RemoteObj> {
        let_cxx_string!(id = device_id);
        RemoteObj::try_new(self.inner.GetSystemAbilityWithDeviceId(said, &id))
    }

    ///
    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// let download_service = sysm.check_system_ability(DOWNLOAD_SERVICE_ID).unwrap();
    /// ```
    pub fn check_system_ability(&self, said: i32) -> Option<RemoteObj> {
        RemoteObj::try_new(self.inner.CheckSystemAbility(said))
    }

    pub fn check_system_ability_with_ability(
        &self,
        said: i32,
        device_id: &str,
    ) -> Option<RemoteObj> {
        let_cxx_string!(id = device_id);
        RemoteObj::try_new(self.inner.CheckSystemAbilityWithDeviceId(said, &id))
    }

    ///
    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// sysm.remove_system_ability(DOWNLOAD_SERVICE_IDD);
    /// ```
    pub fn remove_system_ability(&self, said: i32) -> i32 {
        self.inner.RemoveSystemAbility(said)
    }

    /// Adds a new system ability
    pub fn add_systemability<A: RemoteStub + 'static>(&self, said: i32, ability: A) -> i32 {
        let is_distributed = false;
        let dump_flags = DumpFlagPriority::Default;
        let capability = "";
        let permission = "";
        let stub = AbilityStub::new(ability);
        self.inner.AddSystemAbility(
            said,
            Box::new(stub),
            is_distributed,
            dump_flags as u32,
            capability,
            permission,
        )
    }

    pub fn add_systemability_with_extra<A: RemoteStub + 'static>(
        &self,
        said: i32,
        ability: A,
        is_distributed: bool,
        dump_flags: DumpFlagPriority,
        capability: &str,
        permission: &str,
    ) -> i32 {
        let stub = AbilityStub::new(ability);
        self.inner.AddSystemAbility(
            said,
            Box::new(stub),
            is_distributed,
            dump_flags as u32,
            capability,
            permission,
        )
    }

    pub fn load_system_ability(&self, said: i32, timeout: i32) -> Option<RemoteObj> {
        RemoteObj::try_new(self.inner.LoadSystemAbility(said, timeout))
    }

    pub fn subscribe_system_ability(
        &self,
        said: i32,
        on_add: fn(i32, &str),
        on_remove: fn(i32, &str),
    ) -> UnsubscribeHandler {
        UnsubscribeHandler::new(Unsubscribe::Ability(
            self.inner.SubscribeSystemAbility(said, on_add, on_remove),
        ))
    }

    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    /// use samgr::manage::SystemAbilityManager;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// sysm.remove_system_ability(DOWNLOAD_SERVICE_IDD);
    /// ```
    pub fn add_ondemand_system_ability_info(
        &self,
        said: i32,
        local_ability_manager_name: &str,
    ) -> i32 {
        self.inner
            .AddOnDemandSystemAbilityInfo(said, local_ability_manager_name)
    }

    pub fn unload_system_ability(&self, said: i32) -> i32 {
        self.inner.UnloadSystemAbility(said)
    }

    pub fn cancel_unload_system_ability(&self, said: i32) -> i32 {
        self.inner.CancelUnloadSystemAbility(said)
    }

    /// # Example
    /// ```rust
    /// use samgr::definition::DOWNLOAD_SERVICE_ID;
    ///
    /// let sysm = SystemAbilityManager::new();
    /// sysm.unload_all_idle_system_ability();
    /// ```
    pub fn unload_all_idle_system_ability(&self) -> i32 {
        self.inner.UnloadAllIdleSystemAbility()
    }

    pub fn get_system_process_info(&self, said: i32) -> SystemProcessInfo {
        self.inner.GetSystemProcessInfo(said)
    }

    pub fn get_running_system_process(&self) -> Vec<SystemProcessInfo> {
        self.inner.GetRunningSystemProcess()
    }

    /// 
    pub fn send_strategy(&self, s_type: i32, saids: Vec<i32>, level: i32, action: &str) -> i32 {
        let_cxx_string!(action = action);
        self.inner.SendStrategy(s_type, saids, level, action)
    }

    pub fn subscribe_system_process(
        &self,
        on_start: fn(&SystemProcessInfo),
        on_stop: fn(&SystemProcessInfo),
    ) -> UnsubscribeHandler {
        UnsubscribeHandler::new(Unsubscribe::Process(
            self.inner.SubscribeSystemProcess(on_start, on_stop),
        ))
    }
}

impl Default for SystemAbilityManager {
    fn default() -> Self {
        Self::new()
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

    #[test]
    fn samgr() {}
}
