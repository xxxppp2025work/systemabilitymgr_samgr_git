use crate::{samgr_rust, MsgParcel, RemoteObj, InterFaceToken, String16};
DUMP_FLAG_PRIORITY_DEFAULT = 1 << SHEEFT_DEFAULT;
struct SAExtraProp {
    isDistributed: bool = false,
    dumpFlags: u32 = DUMP_FLAG_PRIORITY_DEFAULT,
    capability: String16 = String16::new(""),
    permission: String16 = String16::new("")
}

fn get_service() -> Option<RemoteObj>
{
    unsafe {
        let samgr = samgr_rust::GetContextManager();
        RemoteObj::from_raw(samgr)
    }
}

pub fn add_service(service: &RemoteObj, said: i32,  extraProp: SAExtraProp)
{
    let samgr = get_service().expect("samgr is not null");
    let mut data = MsgParcel::new().expect("MsgParcel is not null");
    match data.write(&InterFaceToken::new("ohos.samgr.accessToken")) {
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
    match data.write(extraProp.isDistributed) {
        Ok(()) => { println!("write bool success") }
        Err(val) => { println!("write bool fail: {}", val) }
    }
    match data.write(extraProp.dumpFlags) {
        Ok(()) => { println!("write 0 success") }
        Err(val) => { println!("write 0 fail: {}", val) }
    }
    match data.write(extraProp.capability) {
        Ok(()) => { println!("write string16 111 success") }
        Err(val) => { println!("write string16 111 fail: {}", val) }
    }
    match data.write(extraProp.permission) {
        Ok(()) => { println!("write string16 222 success") }
        Err(val) => { println!("write string16 222 fail: {}", val) }
    }
    let reply = samgr.send_request(3, &data, false).expect("failed to register service");
    let replyValue: i32 = reply.read().expect("register service reply should 0");
    println!("register service result: {}", replyValue);
}

pub fn get_service(said: i32) -> RemoteObj
{
    let samgr = get_samgr().expect("samgr is not null");
    let mut data = MsgParcel::new().expect("MsgParcel is not null");
    match data.write(&InterFaceToken::new("ohos.samgr.accessToken")) {
        Ok(()) => { println!("write token success") }
        Err(val) => { println!("write token fail: {}", val) }
    }
    match data.write(&said) {
        Ok(()) => { println!("write said success") }
        Err(val) => { println!("write said fail: {}", val) }
    }
    let reply = samgr.send_request(2, &data, false).expect("Failed to get service");
    let remote: RemoteObj = reply.read().expect("Failed to read remote object");
    println!("register service result");
    return remote;
}