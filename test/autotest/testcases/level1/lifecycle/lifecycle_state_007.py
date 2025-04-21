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

from devicetest.core.test_case import TestCase, get_report_dir
from hypium import UiExplorer
from hypium.action.host import host
from hypium.action.os_hypium.checker import Assert
from hypium.action.os_hypium.device_logger import DeviceLogger
from devicetest.utils.file_util import get_resource_path


class LifeCycle_State_007(TestCase):

    def __init__(self, controllers):
        sele.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, controllers)
        self.tests = [
            "test_step"
        ]
        self.driver = UiExplore(self.driver1)
        self.sn = self.driver1.device_sn

    def setup(self):
        self.log.info("lifecycle_state_012 start")
        need_source = {"cfg": True, "fwk": False, "listen_test": True, "audio_ability": False, "ondemand": True,
                       "proxy": True, "para": True}
        self.source_path = get_source_path(need_source=need_source, casename="level1/lifecycle/lifecycle_state_007")
        push_source(source_path=self.source_path, driver=self.driver, sn=self.sn)

    def test_step(self):
        driver = self.driver
        # 用例步骤
        # 1、执行push_bat脚本, 推入测试资源
        # 2、执行"hdc shell"命令, 进入shell命令行
        # 3、执行"ondemand"命令, 执行测试程序
        # 4、输入"ondemand", 进入测试模式
        # 5、输入任意字符后回车, 开始执行test case
        # 6、再打开一个cmd用来查看hilog, 执行hilog | grep "SA Scheduler"
        # 预期结果
        # 控制台打印: OnLoadSystemAbilitySuccesss systemAbilityId:1494
        # Hilog打印: 
        #   [SA Scheduler][SA: 1494] save load event
        #   [SA Scheduler][process: listen_test] stopped
        #   [SA Scheduler][SA: 1497] loaded
        #清理日志
        driver.shell('hilog -r')
        # 开始保存日志
        device_logger = DeviceLogger(driver).set_filter_string("I C018")
        device_logger.start_log(get_report_dir() + '//lifecycle_state_007_txt')
        # 通过ondemand手动加载sa
        driver.System.execute_command("ondemand test")
        time.sleep(20)
        # 停止日志
        device_logger.stop_log()
        # 断言
        log_check_result = device_logger.check_log("Scheduler SA:1494 save load event", EXCEPTION=True)
        log_check_result = device_logger.check_log("Scheduler proc:listen_test stopped", EXCEPTION=True)
        log_check_result = device_logger.check_log("Scheduler SA:1494 loaded", EXCEPTION=True)

    def teardown(self):
        self.driver.System.execute_command("kill -9 `pidof listen_test`")
        self.driver.Storage.remove_file("/system/lib/lib/liblisten_test.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_sa_proxy_cache.z.so")
        self.driver.Storage.remove_file("/system/lib/lib/libtest_audio_ability.z.so")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.cfg")
        self.driver.Storage.remove_file("/system/etc/init/listen_test.json")
        self.driver.Storage.remove_file("/system/bin/ondemand")
        self.log.info("done")
