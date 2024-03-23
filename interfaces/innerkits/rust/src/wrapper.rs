pub(crate) use ffi::*;
use ipc::cxx_share::RemoteStubWrapper;
use ipc::remote::RemoteStub;
use std::pin::Pin;

#[cxx::bridge(namespace = "OHOS::SamgrRust")]
mod ffi {

    struct SystemProcessInfo {
        processName: String,
        pid: i32,
        uid: i32,
    }

    extern "Rust" {
        type AbilityStub;

        fn on_remote_request(
            self: &AbilityStub,
            code: u32,
            data: Pin<&mut MessageParcel>,
            reply: Pin<&mut MessageParcel>,
        ) -> i32;

        fn dump(self: &AbilityStub, fd: i32, args: Vec<String>) -> i32;

    }

    unsafe extern "C++" {
        include!("system_ability_manager_wrapper.h");
        include!("status_change_wrapper.h");
        type SystemAbilityManagerWrapper;
        #[namespace = "OHOS::IpcRust"]
        type IRemoteObjectWrapper = ipc::cxx_share::IRemoteObjectWrapper;
        #[namespace = "OHOS"]
        type MessageParcel = ipc::cxx_share::MessageParcel;

        pub type UnSubscribeSystemAbilityHandler;
        pub type UnSubscribeSystemProcessHandler;
        fn GetSystemAbilityManager() -> UniquePtr<SystemAbilityManagerWrapper>;

        fn LoadSystemAbility(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            timeout: i32,
        ) -> UniquePtr<IRemoteObjectWrapper>;

        fn GetSystemAbility(
            self: &SystemAbilityManagerWrapper,
            said: i32,
        ) -> UniquePtr<IRemoteObjectWrapper>;

        fn GetContextManager(self: &SystemAbilityManagerWrapper)
            -> UniquePtr<IRemoteObjectWrapper>;

        fn CheckSystemAbility(
            self: &SystemAbilityManagerWrapper,
            said: i32,
        ) -> UniquePtr<IRemoteObjectWrapper>;

        fn GetSystemAbilityWithDeviceId(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            deviceId: &CxxString,
        ) -> UniquePtr<IRemoteObjectWrapper>;

        fn RemoveSystemAbility(self: &SystemAbilityManagerWrapper, said: i32) -> i32;

        fn CheckSystemAbilityWithDeviceId(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            deviceId: &CxxString,
        ) -> UniquePtr<IRemoteObjectWrapper>;

        fn ListSystemAbilities(self: &SystemAbilityManagerWrapper) -> Vec<String>;
        fn ListSystemAbilitiesWithDumpFlag(
            self: &SystemAbilityManagerWrapper,
            dump_flag: u32,
        ) -> Vec<String>;

        fn SubscribeSystemAbility(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            on_add: fn(i32, &str),
            on_remove: fn(i32, &str),
        ) -> UniquePtr<UnSubscribeSystemAbilityHandler>;

        fn UnSubscribe(self: Pin<&mut UnSubscribeSystemAbilityHandler>);
        fn AddOnDemandSystemAbilityInfo(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            localAbilityManagerName: &str,
        ) -> i32;

        fn UnloadSystemAbility(self: &SystemAbilityManagerWrapper, said: i32) -> i32;
        fn CancelUnloadSystemAbility(self: &SystemAbilityManagerWrapper, said: i32) -> i32;
        fn UnloadAllIdleSystemAbility(self: &SystemAbilityManagerWrapper) -> i32;
        fn GetSystemProcessInfo(self: &SystemAbilityManagerWrapper, said: i32)
            -> SystemProcessInfo;

        fn GetRunningSystemProcess(self: &SystemAbilityManagerWrapper) -> Vec<SystemProcessInfo>;
        fn SendStrategy(
            self: &SystemAbilityManagerWrapper,
            s_type: i32,
            saids: Vec<i32>,
            level: i32,
            action: Pin<&mut CxxString>,
        ) -> i32;

        fn AddSystemAbility(
            self: &SystemAbilityManagerWrapper,
            said: i32,
            ability: Box<AbilityStub>,
            is_distributed: bool,
            dump_flags: u32,
            capability: &str,
            permission: &str,
        ) -> i32;

        fn SubscribeSystemProcess(
            self: &SystemAbilityManagerWrapper,
            on_start: fn(&SystemProcessInfo),
            on_stop: fn(&SystemProcessInfo),
        ) -> UniquePtr<UnSubscribeSystemProcessHandler>;

        fn UnSubscribe(self: Pin<&mut UnSubscribeSystemProcessHandler>);
    }
}

pub struct AbilityStub {
    remote: RemoteStubWrapper,
}

impl AbilityStub {
    pub fn new<A: RemoteStub + 'static>(remote: A) -> Self {
        Self {
            remote: RemoteStubWrapper::new(remote),
        }
    }

    fn on_remote_request(
        &self,
        code: u32,
        data: Pin<&mut MessageParcel>,
        reply: Pin<&mut MessageParcel>,
    ) -> i32 {
        self.remote.on_remote_request(code, data, reply)
    }

    fn dump(&self, fd: i32, args: Vec<String>) -> i32 {
        self.remote.dump(fd, args)
    }
}
