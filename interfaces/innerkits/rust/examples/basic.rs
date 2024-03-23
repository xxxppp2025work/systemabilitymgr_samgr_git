#![allow(missing_docs, unused)]

use hilog_rust::{debug, hilog, info};
use ipc::{
    parcel::{MsgOption, MsgParcel},
    remote::RemoteStub,
};
use std::ffi::{c_char, CString};

use samgr::manage::SystemAbilityManager;

const LOG_LABEL: hilog_rust::HiLogLabel = hilog_rust::HiLogLabel {
    log_type: hilog_rust::LogType::LogCore,
    domain: 0xD001810,
    tag: "SamgrRust",
};

struct Request;

impl RemoteStub for Request {
    fn on_remote_request(
        &self,
        code: u32,
        data: &mut ipc::parcel::MsgParcel,
        reply: &mut ipc::parcel::MsgParcel,
    ) -> i32 {
        debug!(LOG_LABEL, "ReqeustStub On Remote");
        1
    }
}

fn main() {
    use samgr::definition::DOWNLOAD_SERVICE_ID;
    use samgr::manage::SystemAbilityManager;

    let mut option = MsgOption::new();
    option.set_async();

    let sysm = SystemAbilityManager::new();
    let request_ability = sysm.check_system_ability(DOWNLOAD_SERVICE_ID).unwrap();
}
