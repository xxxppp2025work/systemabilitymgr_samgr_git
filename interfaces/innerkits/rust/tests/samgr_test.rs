extern crate ipc_rust;
extern crate test_ipc_service;

extern crate rust_samgr;

use ipc_rust::{
    IRemoteBroker, join_work_thread, init_access_token, String16
};
use rust_samgr::{
    add_service, get_service
};
use rust_samgr::SAExtraProp;

use test_ipc_service::{ITest, TestStub, IPC_TEST_SERVICE_ID};

pub struct TestService;

impl ITest for TestService {
    fn echo_str(&self, value: &str) -> String {
        println!("TestService echo_str: {}", value);
        String::from(value)
    }

    fn request_concurent(&self, is_async: bool) -> bool {
        println!("TestService request_concurent: {}", is_async);
        true
    }
}

impl IRemoteBroker for TestService {}

fn main() {
    init_access_token();
    // create stub
    let service = TestStub::new_remote_stub(TestService).expect("create TestService success");
    let Sapro = SAExtraProp {
        isDistributed: false,
        dumpFlags: 2,
        capability: String16::new("capability"),
        permission: String16::new("permission"),
    };
    add_service(&service.as_object().unwrap(), IPC_TEST_SERVICE_ID, Sapro); 
    let remote = get_service(IPC_TEST_SERVICE_ID);
    println!("join to ipc work thread");
    join_work_thread();   
}

