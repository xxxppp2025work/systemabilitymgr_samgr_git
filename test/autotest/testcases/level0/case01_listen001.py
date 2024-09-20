"""
*************************************************
@Time : 2024/9/18
@Author : p00887895
@File : case01_listen001.py
@description: kill一个进程，查看进程注册和死亡监听
*************************************************
"""

from devicetest.core.test_case import TestCase, CheckPoint, get_report_dir
from hypium import *
import time
from hypium.action.os_hypium.device_logger import DeviceLogger
from hypium.action.host import host


class case01_listen001(TestCase):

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
        host.shell("hdc -t {} shell hilog -d /system/bin/samgr".format(self.sn))

    def test_step(self):
        driver = self.driver
        # 开启日志并保存
        device_logger = DeviceLogger(driver).set_filter_string("01800")
        device_logger.start_log(get_report_dir() + "//case01_listen001.txt")

        driver.System.execute_command("ps -e |grep distributedata")
        driver.System.execute_command("kill -9 `pidof distributeddata`")
        time.sleep(2)
        # 停止日志
        device_logger.stop_log()
        CheckPoint("日志存在AddProc:distributeddata和RemoveProc:distributeddata dead")
        device_logger.check_log("AddProc:distributeddata", EXCEPTION=True)
        device_logger.check_log("RemoveProc:distributeddata dead", EXCEPTION=True)

    def teardown(self):
        self.log.info("case01_listen001 down")
