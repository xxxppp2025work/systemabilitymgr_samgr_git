"""
用于操作日志落盘
"""
import os
from idlelib.iomenu import encoding
from sre_parse import FLAGS
from sys import flags
from typing import List

from Tools.scripts.objgraph import ignore
from devicetest.core.test_case import ACTUAL
from hypium.action.host import host


def pulling_disk_dropping_logs(path, sn):
    """
    @func: 拉取日志落盘
    @param path: 日志落盘的路径
    @param sn: 设备SN
    """
    host.shell(f"hdc -t {sn}  file recv data/log/hilog/ {path}")


def parse_disk_dropping_logs(path, parse_path):
    """
    @func: 解析日志落盘
    :param path: 日志路径
    :param parse_path: 解析日志路径
    """
    host.shell(f"hilog parse -i {path} -d {path}")


def count_keys_disk_dropping_logs(path, keys) -> int:
    """
    @func 统计日志落盘关机字出现次数
    @param path: 日志落盘路径
    @param keys: 查询的字段
    @return: 查询字段出现的次数
    """
    listCount = [0]
    dirs = os.listdir(path)
    for file in dirs:
        if file.endswith(".txt"):
            with open(f"{path}/{file}", "r", encoding="utf-8", errors="ignore") as read_file:
                count = read_file.read().count(keys)
                listCount.append(count)
    return sum(listCount)


def check_disk_dropping_logs(path,keys) -> bool:
    """
    @func 判断是否存在某字段
    @param path: 日志
    @param keys: 查询字段
    @return: 是否存在字段
    """

    flag=False
    dirs=os.listdir(path)
    for file in dirs:
        if file.endswith(".txt"):
            with open(f"{path}/{file}","r",encoding="utf-8",errors="ignore") as read_file:
                for line in read_file.readlines():
                    result=line.find(keys)
                    if result!=-1:
                        flag=True
                        break
            if flag:
                break
    return flag