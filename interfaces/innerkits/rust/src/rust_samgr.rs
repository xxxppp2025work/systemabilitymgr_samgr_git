extern crate ipc_rust;
use ipc_rust::{
    process, MsgParcel, RemoteObj, IRemoteObj, InterfaceToken, String16
};
use process::get_samgr;
use std::default::Default;
pub struct SAExtraProp {
    pub isDistributed: bool,
    pub dumpFlags: u32,
    pub capability: String16,
    pub permission: String16,
}

impl Default for SAExtraProp {
    fn default() -> SAExtraProp {
        SAExtraProp {
            isDistributed: false,
            dumpFlags: 8,
            capability: String16::new(""),
            permission: String16::new(""),
        }
    }
}

pub fn add_service(service: &RemoteObj, said: i32,  extraProp: SAExtraProp)
{
    let samgr_said = get_samgr().expect("samgr is null");
    let mut data = MsgParcel::new().expect("MsgParcel is null");
    match data.write(&InterfaceToken::new("ohos.samgr.accessToken")) {
        Ok(()) => { println!("write token success") }
        Err(val) => { println!("write token fail: {}", val) }
    }
    match data.write(&said) {
        Ok(()) => { println!("write said success") }
        Err(val) => { println!("write said fail: {}", val) }
    }
    match data.write(service) {
        Ok(()) => { println!("write service success") }
        Err(val) => { println!("write service fail: {}", val) }
    }
    match data.write(&extraProp.isDistributed) {
        Ok(()) => { println!("write bool success") }
        Err(val) => { println!("write bool fail: {}", val) }
    }
    match data.write(&extraProp.dumpFlags) {
        Ok(()) => { println!("write dumpFlags success") }
        Err(val) => { println!("write dumpFlags fail: {}", val) }
    }
    match data.write(&extraProp.capability) {
        Ok(()) => { println!("write string16 capability success") }
        Err(val) => { println!("write string16 capability fail: {}", val) }
    }
    match data.write(&extraProp.permission) {
        Ok(()) => { println!("write string16 permission success") }
        Err(val) => { println!("write string16 permission fail: {}", val) }
    }
    let reply = samgr_said.send_request(3, &data, false).expect("failed to register service");
    let replyValue: i32 = reply.read().expect("register service reply should 0");
    println!("register service result: {}", replyValue);
}

pub fn get_service(said: i32) -> RemoteObj
{
    let samgr_said = get_samgr().expect("samgr is null");
    let mut data = MsgParcel::new().expect("MsgParcel is null");
    match data.write(&InterfaceToken::new("ohos.samgr.accessToken")) {
        Ok(()) => { println!("write token success") }
        Err(val) => { println!("write token fail: {}", val) }
    }
    match data.write(&said) {
        Ok(()) => { println!("write said success") }
        Err(val) => { println!("write said fail: {}", val) }
    }
    let reply = samgr_said.send_request(2, &data, false).expect("Failed to get service");
    let remote: RemoteObj = reply.read().expect("Failed to read remote object");
    println!("register service result");
    remote
}