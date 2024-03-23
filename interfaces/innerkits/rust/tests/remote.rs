#![allow(unused)]

use std::sync::Once;

use ipc::remote::RemoteStub;
use samgr::manage::SystemAbilityManager;

const TEST_SYSTEM_ABILITY_ID: i32 = 1019;

fn init() {
    #[cfg(gn_test)]
    super::init_access_token();

    static ONCE: Once = Once::new();
    ONCE.call_once(|| {
        let sysm = SystemAbilityManager::new();
        sysm.add_systemability(TEST_SYSTEM_ABILITY_ID, TestRemote);
    })
}

struct TestRemote;

impl RemoteStub for TestRemote {
    fn on_remote_request(
        &self,
        code: u32,
        data: &mut ipc::parcel::MsgParcel,
        reply: &mut ipc::parcel::MsgParcel,
    ) -> i32 {
        0
    }
}
