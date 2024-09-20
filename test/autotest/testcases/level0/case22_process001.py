"""
*************************************************
# -*- coding: utf-8 -*-
@Time : 2024/9/19
@Author : p00887895
@File : case22_process001.py
@description: SA进程创建销毁相关信息
*************************************************
"""
from devicetest.core.test_case import TestCase, CheckPoint
from devicetest.utils.file_util import get_resource_path
from hypium import *
from hypium.action.host import host

sa_ondemand_path = get_resource_path(
    "resource/soResource/ondemand",
    isdir=None)


class case22_process001(TestCase):

    def __init__(self, configs):
        self.TAG = self.__class__.__name__
        TestCase.__init__(self, self.TAG, configs)
        self.tests = [
            "test_step"
        ]
        self.driver = UiDriver(self.device1)
        self.sn = self.device1.device_sn

    def setup(self):
        driver = self.driver
        host.shell("hdc -t {} shell kill -9 `pidof listen_test`".format(self.sn))
        host.shell("hdc -t {} target mount".format(self.sn))

        # 清理日志
        host.shell("hdc -t {} shell rm -r /data/log/hilog".format(self.sn))

        driver.Storage.push_file(local_path=sa_ondemand_path, device_path="/system/bin/")
        host.shell("hdc -t {} shell chmod 755 /system/bin/ondemand".format(self.sn))

        driver.System.reboot()

    def test_step(self):
        driver = self.driver
        CheckPoint("打印进程信息")
        result = driver.System.execute_command("ondemand proc getp")
        assert "GetRunningSystemProcess size" in result

    def teardown(self):
        # driver = self.driver
        # driver.Storage.remove_file("/system/bin/ondemand")
        self.log.info("case22_process001 down")
