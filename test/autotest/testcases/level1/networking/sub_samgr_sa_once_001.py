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
import time

from devicetest.core.test_case import TestCase
from devicetest.utils.file.file_util import get_resource_path
from hypium import *
from hypium.action.host import host

from aw import NetWorking


class Sub_Samgr_SA_Load_002(TestCase):

    def __init__(self, configs):
        sele.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, configs)
        self.driver1 = UiDriver(self.device1)
        self.driver1 = UiDriver(self.device2)
        self.sn1 = self.device1.device_sn
        self.sn1 = self.device2.device_sn

    def setup(self):
        self.log.info("lifecycle_state_019 start")
        need_source = {"cfg": True, "fwk": False, "listen_test": True, "audio_ability": False, "ondemand": True,
                       "proxy": True, "para": True}
        self.source_path = get_source_path(need_source=need_source, casename="level1/lifecycle/networking/sub_samgr_sa_once_001")
        push_source(source_path=self.source_path, driver=self.driver, sn=self.sn)

    def process(self):
        # 执行步骤
        #1、执行push.bat脚本， 推入once - online测试资源
        #2、组网后hidumper-ls查看
        #3、wifi断开后hidumper -ls再次查看
        #4、组网后hidumper-ls再次查看
        #5、wifi断开后hidumper -ls再次查看

        # 预期结果
        #1、DistributedDeviceProfile存在
        #2、20s后DistributedDeviceProfile不存在
        #3、DistributedDeviceProfile存在
        #4、DistributedDeviceProfile存在

        #3
        # 设备A断开wifi蓝牙
        driver.wifi.disable()
        driver.Bluetooth.disable()
        time.sleep(25)
        # 判断组网成功
        NetWorking.determine_newwork(driver)
        result = driver1.System.execute_command("hidumper -ls ")
        assert "1494" in result
        
        #4
        driver.wifi.disable()
        driver.Bluetooth.disable()
        time.sleep(50)
        # 判断组网成功
        NetWorking.determine_newwork(driver)
        result = driver1.System.execute_command("hidumper -ls ")
        assert "1494" in result
        
        #5
        # 设备A断开蓝牙wifi
        driver.wifi.disable()
        driver.Bluetooth.disable()
        time.sleep(25)
        result = driver1.System.execute_command("hidumper -ls ")
        assert "1494" in result

    def teardown(self):
        self.driver1.System.execute_command("kill -9 `pidof listen_test`")
        host.shell("hdc -t {} target mount".format(self.sn1))
        self.driver1.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver1.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver1Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver1.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver1.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver1.Storage.remove_file("/system/bin/ondemand")
        
        self.driver2.System.execute_command("kill -9 `pidof listen_test`")
        host.shell("hdc -t {} target mount".format(self.sn2))
        self.driver2.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver2.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver2.Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver2.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver2.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver2.Storage.remove_file("/system/bin/ondemand")
        self.log.info("done")