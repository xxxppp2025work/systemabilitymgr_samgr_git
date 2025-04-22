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

import time

from hypium import UiExplore
from hypium.action.host import host
from hypium.action.os_hypium.device_logger import DeviceLogger
from devicetest.core.test_case import TestCase, CheckPoint, get_report_dir
from devicetest.utils.file.file_util import get_resource_path


class LifeCycle_State_026(TestCase):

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
        self.source_path = get_source_path(need_source=need_source, casename="level1/lifecycle/lifecycle_state_026")
        push_source(source_path=self.source_path, driver=self.driver, sn=self.sn)

    def test_step(self):
        driver = self.driver
        # 用例同步
        # 执行"ondemand test 24"命令, 执行测试程序
        # 预期结果
        # 控制台打印:
        # GetSystemAbility result: success
        result = driver.System.execute_command("ondemand test 26")
        assert "GetSystemAbility systemAbilityId:1494 faild" in result
        # 1、打开日志目录
        # 2、关闭wifi (20s后卸载)
        # 3、等待5s, hidumper -ls查看1494存在
        # 4、打开wifi出发加载， 移除延时卸载
        # 5、等待15s后hidumper -ls查看1494是否存在
        # 6、停止日志落盘, 查看Scheduler SA:1494 rm delay unlaod event
        #
        # driver = selef.driver
        #device_logger = DeviceLogger(driver).set_filter_string("Scheduler")
        #device_logger.start_log(get_report_dir() + '//lifecycle_state_026.txt')
        # 打开WiFi
        #driver.wifi.enable()
        #time.sleep(10)
        # #关闭WiFi
        #driver.wifi.disable()
        #time.sleep(5)
        # #打开WiFi
        #driver.wifi.enable()
        #time.sleep(15)
        #device_logger.stop_log()
        #log_check_result = device_logger.check_log("Scheduler SA:1494 rm delay unlaod event", EXCEPTION=False)
        #assert log_check_result is True
        #result = driver.System.execute_command("hidumper -ls")
        #assert "1494" in result

    def teardown(self):
        self.driver.System.execute_command("kill -9 `pidof listen_test`")
        self.driver.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver.Storage.remove_file("/system/bin/ondemand")
        self.driver.Storage.remove_file("/system/etc/param/samgr.para")
        self.driver.Storage.remove_file("/system/etc/param/samgr.para.dac")
        self.driver.Storage.push_file(local_path=sa_para_origin, device_path="/systemlib/etc/param")
        self.driver.Storage.push_file(local_path=sa_para_dac_origin, device_path="/systemlib/etc/param")
        self.log.info("清理动作: 关闭设置")

