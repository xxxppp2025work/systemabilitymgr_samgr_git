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

/// This macro can define a rust SA and give callback function OnLoadSystemAbilitySuccessCb OnLoadSystemAbilityFailCb
#[macro_export]
macro_rules! define_load_callback { 
    {
        sa: $load_callback:ident($OnLoadSystemAbilitySuccessCb:path, $OnLoadSystemAbilityFailCb:path),
    } => {
        /// $load_callback is passed in by the user
        pub struct $load_callback {
            r_load_callback: RLoadCallback<$load_callback>,
        }

        impl $load_callback {
            /// Create a $load_callback object
            #[allow(dead_code)]
            pub fn new_load_callback() -> Option<Self> {
                let r_load_callback = RLoadCallback::new();
                match r_load_callback {
                    Some(r_load_callback) => {
                        Some($load_callback { r_load_callback })
                    },
                    None => {
                        error!(LOG_LABEL,"RLoadCallback::new failed");
                        None
                    }
                }
            }
        }

        impl $crate::ILoadCallback for $load_callback {
            /// Callback to deal safwk OnLoadSystemAbilitySuccessCb for this load_callback
            fn OnLoadSystemAbilitySuccessCb(&self, said: i32, object: *mut CRemoteObject) {
                $OnLoadSystemAbilitySuccessCb(said, object);
            }

            /// Callback to deal safwk OnLoadSystemAbilityFailCb for this load_callback
            fn OnLoadSystemAbilityFailCb(&self, said: i32, object: *mut CRemoteObject) {
                $OnLoadSystemAbilityFailCb(said, object);
            }
        }
    };
}