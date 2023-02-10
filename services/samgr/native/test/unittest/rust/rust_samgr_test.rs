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


extern crate ipc_rust;
extern crate sa_test;
extern crate rust_samgr;
extern crate test_access_token;
extern crate rust_service_test;
use ipc_rust::{
    FromRemoteObj, IRemoteBroker, RemoteObjRef
};
use std::ffi::{c_char, CString};
use hilog_rust::{error, info, hilog, HiLogLabel, LogType};
const LOG_LABEL: HiLogLabel = HiLogLabel {
    log_type: LogType::LogCore,
    domain: 0xd003200,
    tag: "rustSA"
};
use rust_samgr::{get_samgr_proxy, SAExtraProp};
use rust_service_test::{ TEST_SERVICE_ID, TestService };
use test_access_token::{ init_access_token };
use sa_test::{
    ITest, TestStub
};

fn get_test_service() -> RemoteObjRef<dyn ITest>
{
    let samgr_proxy = get_samgr_proxy();
    let object = samgr_proxy.get_service(TEST_SERVICE_ID).expect("get itest service failed");
    let remote = <dyn ITest as FromRemoteObj>::from(object);
    let remote = match remote {
        Ok(x) => x,
        Err(error) => {
            error!(LOG_LABEL,"convert RemoteObj to TestProxy failed: {}", error);
            panic!();
        }
    };
    return remote;
}

#[test]
fn test_add_access_token() {
    init_access_token();
}

#[test]
fn add_service_test()
{
    init_access_token();
    let service = TestStub::new_remote_stub(TestService).expect("create TestService failed");
    let Sapro = SAExtraProp::default();
    let samgr_proxy = get_samgr_proxy();
    samgr_proxy.add_service(&service.as_object().unwrap(), TEST_SERVICE_ID, Sapro).expect("add_service failed"); 
}

#[test]
fn get_service_test()
{
    init_access_token();
    let service = TestStub::new_remote_stub(TestService).expect("create TestService failed");
    let Sapro = SAExtraProp::default();
    let samgr_proxy = get_samgr_proxy();
    samgr_proxy.add_service(&service.as_object().unwrap(), TEST_SERVICE_ID, Sapro).expect("add_service failed");
    let remote = get_test_service();
}

#[test]
fn test_echo_str() {
    init_access_token();
    let service = TestStub::new_remote_stub(TestService).expect("create TestService failed");
    let Sapro = SAExtraProp::default();
    let samgr_proxy = get_samgr_proxy();
    samgr_proxy.add_service(&service.as_object().unwrap(), TEST_SERVICE_ID, Sapro).expect("add_service failed");
    let remote = get_test_service();
    let value = remote.echo_str("hello").expect("should return string");
    assert_eq!(value, "hello");
}

#[test]
fn test_request_concurent() {
    init_access_token();
    let service = TestStub::new_remote_stub(TestService).expect("create TestService failed");
    let Sapro = SAExtraProp::default();
    let samgr_proxy = get_samgr_proxy();
    samgr_proxy.add_service(&service.as_object().unwrap(), TEST_SERVICE_ID, Sapro).expect("add_service failed");
    let remote = get_test_service();
    let value = remote.request_concurent(false).expect("should return true");
    assert_eq!(value, true);
}
