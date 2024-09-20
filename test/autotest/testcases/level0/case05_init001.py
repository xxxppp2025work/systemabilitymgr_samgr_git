"""
*************************************************
# -*- coding: utf-8 -*-
@Time : 2024/9/18
@Author : p00887895
@File : case05_init001.py
@description:查看系统能否查到启动事件
*************************************************
"""

from devicetest.core.test_case import TestCase, CheckPoint
from hypium import *
from hypium.action.host import host


class case05_init001(TestCase):

    def __init__(self, configs):
        self.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, configs)
        self.tests = [
            "test_step"
        ]
        self.driver = UiDriver(self.device1)
        self.sn = self.device1.device_sn

    def setup(self):
        # 清理日志
        host.shell("hdc -t {} shell rm -r /data/log/hilog".format(self.sn))

    def test_step(self):
        driver = self.driver
        result = driver.System.execute_command("param get bootevent.samgr.ready")
        CheckPoint("查看系统能否查到启动事件")
        assert "true" in result

    def teardown(self):
        self.log.info("case05_init001 down")
