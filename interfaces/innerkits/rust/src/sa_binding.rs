/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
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

 use std::ffi::{c_void};

#[repr(C)]
pub struct CLoadCallback {
    _private: [u8; 0],
}

#[repr(C)]
pub struct CRemoteObject {
    _private: [u8; 0],
}

 // Callback function type for OnLoadSystemAbilitySuccessCb() from native, this
 // callback will be called when native SystemAbility start
 pub type OnLoadSystemAbilitySuccessCb = unsafe extern "C" fn (
    sa: *mut CLoadCallback,
    said: i32,
    object: *mut CRemoteObject,
);
 
// Callback function type for OnLoadSystemAbilityFailCb() from native,
// this callback will be called when native SystemAbility stop
pub type OnLoadSystemAbilityFailCb = unsafe extern "C" fn (
    sa: *mut CLoadCallback,
    said: i32,
    object: *mut CRemoteObject,
);

#[link(name = "c_samgr")]
extern "C" {
    pub fn CreateCLoadCallback(on_load_success: OnLoadSystemAbilitySuccessCb,
        on_load_failed: OnLoadSystemAbilityFailCb, user_data: *const c_void) -> *mut CLoadCallback;
    pub fn RemoteObjectGetUserData(load_callback: *mut CLoadCallback) -> *const c_void;
}