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

from devicetest.core.test_case import TestCase, setup, CheckPoint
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
        self.source_path = get_source_path(need_source=need_source, casename="level1/lifecycle/networking/sub_samgr_sa_load_002")
        push_source(source_path=self.source_path, driver=self.driver, sn=self.sn)

    def process(self):
        driver1 = self.driver1
        driver2 = self.driver2
        # 步骤
        # 1、准备两台手机，通过wifi组上网络(自己手机开热点)
        # 2、执行ondemand小包分别推测试文件到手机中
        # 3、执行hdc shell
        # 4、执行ondemand, 然后执行sa，load， 1494

        #预期结果
        # 5、本端设备cmd窗口显示succed, 远端设备通过hidumper -ls查找1494
        
        driver1.System.execute_command("ondemand sa load 1494")
        result1 = driver1.System.execute_command("hidumper -ls ")
        assert "1494" in result1
        # 远端设备也查询到
        result2 = driver1.System.execute_command("hidumper -ls ")
        assert "1494" in result2

    def teardown(self):
        self.driver.System.execute_command("kill -9 `pidof listen_test`")
        host.shell("hdc -t {} target mount".format(self.sn1))
        self.driver1.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver1.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver1Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver1.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver1.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver1.Storage.remove_file("/system/bin/ondemand")

        host.shell("hdc -t {} target mount".format(self.sn2))
        self.driver2.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver2.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver2.Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver2.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver2.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver2.Storage.remove_file("/system/bin/ondemand")
        self.log.info("done")