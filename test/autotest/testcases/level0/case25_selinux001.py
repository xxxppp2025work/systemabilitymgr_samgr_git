"""
*************************************************
# -*- coding: utf-8 -*-
@Time : 2024/9/19
@Author : p00887895
@File : case25_selinux001.py
@description: 系统正常启动配置samgr selinux策略
*************************************************
"""
import os.path
from devicetest.core.test_case import TestCase, CheckPoint
from hypium import *
from hypium.action.host import host

import aw.Disk_drop_log


class case25_selinux001(TestCase):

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
        # 清理日志
        host.shell("hdc -t {} shell rm -r /data/log/hilog".format(self.sn))
        host.shell("hdc -t {} shell hilog -d /system/bin/samgr".format(self.sn))
        driver.System.reboot()

    def test_step(self):
        # 落盘日志生成路径
        log_revice_path = os.path.join(self.get_case_report_path(), "disk_drop")
        # 拉取日志落盘
        aw.Disk_drop_log.pulling_disk_dropping_logs(log_revice_path, self.sn)
        # 解压落盘日志
        aw.Disk_drop_log.parse_disk_dropping_logs(log_revice_path, log_revice_path)
        # 查询落盘日志
        result = aw.Disk_drop_log.check_disk_dropping_logs(log_revice_path, "scontext=u:r:samgr:s0")
        CheckPoint("日志不存在scontext=u:r:samgr:s0")
        assert result is False

    def teardown(self):
        self.log.info("case25_selinux001 done")
