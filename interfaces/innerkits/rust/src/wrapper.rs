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

use std::pin::Pin;

use cxx::UniquePtr;
pub(crate) use ffi::*;
use ipc::cxx_share::RemoteStubWrapper;
use ipc::remote::{RemoteObj, RemoteStub};

pub struct LoadSystemAbilityCallback {
    on_success: Box<dyn Fn(i32, Option<RemoteObj>)>,
    on_fail: Box<dyn Fn(i32)>,
}

pub struct SubscribeSystemAbilityCallback {
    on_add: Box<dyn Fn(i32, String)>,
    on_remove: Box<dyn Fn(i32, String)>,
}

pub struct SubscribeSystemProcessCallback {
    on_start: Box<dyn Fn(&SystemProcessInfo)>,
    on_stop: Box<dyn Fn(&SystemProcessInfo)>,
}

impl LoadSystemAbilityCallback {
    pub(crate) fn new(
        on_success: Box<dyn Fn(i32, Option<RemoteObj>)>,
        on_fail: Box<dyn Fn(i32)>,
    ) -> Self {
        Self {
            on_success,
            on_fail,
        }
    }

    fn on_success(&self, said: i32, remote: UniquePtr<SptrIRemoteObject>) {
        (self.on_success)(said, RemoteObj::from_sptr(remote))
    }

    fn on_fail(&self, said: i32) {
        (self.on_fail)(said)
    }
}

impl SubscribeSystemAbilityCallback {
    pub(crate) fn new(
        on_add: Box<dyn Fn(i32, String)>,
        on_remove: Box<dyn Fn(i32, String)>,
    ) -> Self {
        Self { on_add, on_remove }
    }

    fn on_add(&self, said: i32, name: String) {
        (self.on_add)(said, name)
    }

    fn on_remove(&self, said: i32, name: String) {
        (self.on_remove)(said, name)
    }
}

impl SubscribeSystemProcessCallback {
    pub(crate) fn new(
        on_start: Box<dyn Fn(&SystemProcessInfo)>,
        on_stop: Box<dyn Fn(&SystemProcessInfo)>,
    ) -> Self {
        Self { on_start, on_stop }
    }

    fn on_start(&self, info: &SystemProcessInfo) {
        (self.on_start)(info)
    }

    fn on_stop(&self, info: &SystemProcessInfo) {
        (self.on_stop)(info)
    }
}

#[cxx::bridge(namespace = "OHOS::SamgrRust")]
mod ffi {

    #[derive(Debug)]
    struct SystemProcessInfo {
        process_name: String,
        pid: i32,
        uid: i32,
    }

    struct AddSystemAbilityConfig {
        is_distributed: bool,
        dump_flags: u32,
        capability: String,
        permission: String,
    }

    extern "Rust" {
        type AbilityStub;
        type LoadSystemAbilityCallback;
        type SubscribeSystemAbilityCallback;
        type SubscribeSystemProcessCallback;

        fn on_success(
            self: &LoadSystemAbilityCallback,
            said: i32,
            remote: UniquePtr<SptrIRemoteObject>,
        );
        fn on_fail(self: &LoadSystemAbilityCallback, said: i32);

        fn on_add(self: &SubscribeSystemAbilityCallback, said: i32, name: String);
        fn on_remove(self: &SubscribeSystemAbilityCallback, said: i32, name: String);

        fn on_start(self: &SubscribeSystemProcessCallback, info: &SystemProcessInfo);
        fn on_stop(self: &SubscribeSystemProcessCallback, info: &SystemProcessInfo);

        fn on_remote_request(
            self: &mut AbilityStub,
            code: u32,
            data: Pin<&mut MessageParcel>,
            reply: Pin<&mut MessageParcel>,
        ) -> i32;

        fn dump(self: &mut AbilityStub, fd: i32, args: Vec<String>) -> i32;

    }

    unsafe extern "C++" {
        include!("system_ability_manager_wrapper.h");
        include!("status_change_wrapper.h");

        #[namespace = OHOS]
        type SptrIRemoteObject = ipc::cxx_share::SptrIRemoteObject;

        #[namespace = "OHOS"]
        type MessageParcel = ipc::cxx_share::MessageParcel;

        pub type UnSubscribeSystemAbilityHandler;
        pub type UnSubscribeSystemProcessHandler;
        fn LoadSystemAbility(said: i32, timeout: i32) -> UniquePtr<SptrIRemoteObject>;

        fn LoadSystemAbilityWithCallback(
            said: i32,
            callback: Box<LoadSystemAbilityCallback>,
        ) -> i32;

        fn GetSystemAbility(said: i32) -> UniquePtr<SptrIRemoteObject>;

        fn CheckSystemAbility(said: i32) -> UniquePtr<SptrIRemoteObject>;

        fn GetSystemAbilityWithDeviceId(
            said: i32,
            deviceId: &CxxString,
        ) -> UniquePtr<SptrIRemoteObject>;

        fn RemoveSystemAbility(said: i32) -> i32;

        fn CheckSystemAbilityWithDeviceId(
            said: i32,
            deviceId: &CxxString,
        ) -> UniquePtr<SptrIRemoteObject>;

        fn ListSystemAbilities() -> Vec<String>;
        fn ListSystemAbilitiesWithDumpFlag(dump_flag: u32) -> Vec<String>;

        fn SubscribeSystemAbility(
            said: i32,
            callback: Box<SubscribeSystemAbilityCallback>,
        ) -> UniquePtr<UnSubscribeSystemAbilityHandler>;

        fn UnSubscribe(self: Pin<&mut UnSubscribeSystemAbilityHandler>);
        fn AddOnDemandSystemAbilityInfo(said: i32, localAbilityManagerName: &str) -> i32;

        fn UnloadSystemAbility(said: i32) -> i32;
        fn CancelUnloadSystemAbility(said: i32) -> i32;
        fn UnloadAllIdleSystemAbility() -> i32;
        fn GetSystemProcessInfo(said: i32) -> SystemProcessInfo;

        fn GetRunningSystemProcess() -> Vec<SystemProcessInfo>;
        fn SendStrategy(
            s_type: i32,
            saids: Vec<i32>,
            level: i32,
            action: Pin<&mut CxxString>,
        ) -> i32;

        fn GetCommonEventExtraDataIdlist(
            said: i32,
            extraids: &mut Vec<i64>,
            event_name: &CxxString,
        ) -> i32;

        fn AddSystemAbility(
            said: i32,
            ability: Box<AbilityStub>,
            config: AddSystemAbilityConfig,
        ) -> i32;

        fn SubscribeSystemProcess(
            callback: Box<SubscribeSystemProcessCallback>,
        ) -> UniquePtr<UnSubscribeSystemProcessHandler>;

        fn UnSubscribe(self: Pin<&mut UnSubscribeSystemProcessHandler>);

        fn GetOnDemandReasonExtraData(extra_data_id: i64, parcel: Pin<&mut MessageParcel>) -> i32;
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
        &mut self,
        code: u32,
        data: Pin<&mut MessageParcel>,
        reply: Pin<&mut MessageParcel>,
    ) -> i32 {
        self.remote.on_remote_request(code, data, reply)
    }

    fn dump(&mut self, fd: i32, args: Vec<String>) -> i32 {
        self.remote.dump(fd, args)
    }
}
