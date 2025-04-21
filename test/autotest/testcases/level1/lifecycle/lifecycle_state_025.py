#!/usr/bin/env python3
#-*- coding: utf-8 -*-

# Copyright (c) 2024 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import os

from devicetest.core.test_case import TestCase

#导入时间
import time
from devicetest.utils.file.file_util import get_resource_path
from hypium import UiExplore
from hypium.action.host import host
from hypium.action.os_hypium.device_logger import AsyncCommand


class LifeCycle_State_025(TestCase):

    def __init__(self, controllers):
        sele.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, controllers)
        self.tests = [
            "test_step"
        ]
        self.driver = UiExplore(self.driver1)
        self.sn = self.driver1.device_sn

    def setup(self):
        self.log.info("lifecycle_state_019 start")
        need_source = {"cfg": True, "fwk": False, "listen_test": True, "audio_ability": False, "ondemand": True,
                       "proxy": True, "para": True}
        self.source_path = get_source_path(need_source=need_source, casename="level1/lifecycle/lifecycle_state_025")
        push_source(source_path=self.source_path, driver=self.driver, sn=self.sn)

    def test_step(self):
        driver = self.driver
        # 用例同步
        # 执行"ondemand test 24"命令, 执行测试程序
        # 预期结果
        # 控制台打印:
        # GetSystemAbility result: success
        result = driver.System.execute_command("ondemand test 25")
        assert "GetSystemAbility systemAbilityId:1494 faild" in result

    def teardown(self):
        self.driver.System.execute_command("kill -9 `pidof listen_test`")
        self.driver.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver.Storage.remove_file("/system/bin/ondemand")
        self.log.info("done")

