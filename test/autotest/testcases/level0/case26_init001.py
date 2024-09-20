"""
*************************************************
# -*- coding: utf-8 -*-
@Time : 2024/9/19
@Author : p00887895
@File : case26_init001.py
@description: samgr进程奔溃恢复检测
*************************************************
"""
import time

from devicetest.core.test_case import TestCase, CheckPoint
from hypium import *
from hypium.action.host import host


class case26_init001(TestCase):

    def __init__(self, configs):
        self.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, configs)
        self.tests = [
            "test_step"
        ]
        self.driver = UiDriver(self.device1)
        self.sn = self.device1.device_sn

    def setup(self):
        pass

    def test_step(self):
        driver = self.driver
        # 第一次查看进程
        CheckPoint("第一次kill samgr，进入fastboot或重启")
        result = driver.System.get_pid("samgr")
        assert result is not None
        time.sleep(1)
        driver.System.execute_command("kill -9 {}".format(result))
        time.sleep(10)
        host.shell("fastboot reboot")
        time.sleep(30)

        # 第二次查看进程
        CheckPoint("第二次kill samgr，进入fastboot或重启")
        result = driver.System.get_pid("samgr")
        assert result is not None
        time.sleep(1)
        driver.System.execute_command("kill -9 {}".format(result))
        time.sleep(10)
        host.shell("fastboot reboot")
        time.sleep(30)

    def teardown(self):
        self.log.info("case26_init001 done")
