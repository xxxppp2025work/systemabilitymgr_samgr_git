"""
*************************************************
@Time : 2024/9/19
@Author : p00887895
@File : case19_switch002.py
@description: 蓝牙开关插件正常使用
*************************************************
"""
import time
from devicetest.core.test_case import TestCase, CheckPoint
from devicetest.utils.file_util import get_resource_path
from hypium import *
from hypium.action.host import host

sa_listen_cfg_path = get_resource_path(
    "resource/level0/case19_switch002/listen_test.cfg",
    isdir=None)
sa_listen_json_path = get_resource_path(
    "resource/level0/case19_switch002/listen_test.json",
    isdir=None)
sa_lib_listen_test_path = get_resource_path(
    "resource/soResource/liblisten_test.z.so",
    isdir=None)
sa_ondemand_path = get_resource_path(
    "resource/soResource/ondemand",
    isdir=None)
sa_proxy_path = get_resource_path(
    "resource/soResource/libtest_sa_proxy_cache.z.so",
    isdir=None)


class case19_switch002(TestCase):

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
        # 保证WiFi初始是关闭状态
        driver.Screen.wake_up()
        driver.Bluetooth.disable()
        host.shell("hdc -t {} shell kill -9 `pidof listen_test`".format(self.sn))
        host.shell("hdc -t {} target mount".format(self.sn))

        # 清理日志
        host.shell("hdc -t {} shell rm -r /data/log/hilog".format(self.sn))

        driver.Storage.push_file(local_path=sa_lib_listen_test_path, device_path="/system/lib/")
        host.shell("hdc -t {} shell chmod 644 /system/lib/liblisten_test.z.so".format(self.sn))

        driver.Storage.push_file(local_path=sa_proxy_path, device_path="/system/lib/")
        host.shell("hdc -t {} shell chmod 644 /system/lib/libtest_sa_proxy.z.so".format(self.sn))

        driver.Storage.push_file(local_path=sa_listen_cfg_path, device_path="/system/etc/init")
        host.shell("hdc -t {} shell chmod 644 /system/etc/init/listen_test.cfg".format(self.sn))

        driver.Storage.push_file(local_path=sa_listen_json_path, device_path="/system/profile/")
        host.shell("hdc -t {} shell chmod 644 /system/profile/listen_test.json".format(self.sn))

        driver.Storage.push_file(local_path=sa_ondemand_path, device_path="/system/bin/")
        host.shell("hdc -t {} shell chmod 755 /system/bin/ondemand".format(self.sn))

        driver.System.reboot()

    def test_step(self):
        driver = self.driver
        result = driver.System.execute_command("hidumper -ls")
        assert "1494" not in result

        # 打开蓝牙
        driver.Bluetooth.enable()
        result = driver.System.execute_command("hidumper -ls")
        maxWaitTime = 10
        waitTime = 0
        while ("1494" not in result and waitTime <= maxWaitTime):
            waitTime += 1
            time.sleep(1)
            result = driver.System.execute_command("hidumper -ls")
        CheckPoint("打开蓝牙，1494成功加载")
        assert "1494" in result

        # 关闭wifi
        driver.Bluetooth.disable()
        # 默认延迟卸载20s
        time.sleep(20)
        result = driver.System.execute_command("hidumper -ls")
        # 不同机型的等待时间可能有差别
        maxWaitTime = 5
        waitTime = 0
        while ("1494" in result and waitTime <= maxWaitTime):
            waitTime += 1
            time.sleep(1)
            result = driver.System.execute_command("hidumper -ls")
        CheckPoint("关闭蓝牙，1494成功卸载")
        assert "1494" not in result

    def teardown(self):
        driver = self.driver
        driver.Screen.close()
        host.shell("hdc -t {} shell kill -9 `pidof listen_test`".format(self.sn))
        host.shell("hdc -t {} shell target mount".format(self.sn))
        driver.Storage.remove_file("/system/lib/liblisten_test.z.so")
        driver.Storage.remove_file("/system/lib/libtest_sa_proxy.z.so")
        driver.Storage.remove_file("/system/etc/init/listen_test.cfg")
        driver.Storage.remove_file("/system/etc/init/listen_test.json")
        driver.Storage.remove_file("/system/bin/ondemand")
        self.log.info("case19_switch002 down")
