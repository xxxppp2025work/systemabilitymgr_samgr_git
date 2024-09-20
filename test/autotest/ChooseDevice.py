import json
import os


def read_json_files_in_directory(path, type_device):
    """
    @func:修改配置文件
    @param path: 路径名
    @param type_device:修改的型号
    """
    if not os.path.exists(path):
        print(f"路径:'{path}'不存在")
        return
    for root, dirs, files in os.walk(path):
        for filename in files:
            if filename.endswith('.json'):
                filepath = os.path.join(root, filename)
                with open(filepath, 'r', encoding='utf-8') as f:
                    data = json.load(f)
                for item in data['environment']:
                    item['label'] = type_device
                data = json.dumps(data, indent=4, ensure_ascii=False)
                with open(filepath, 'w', encoding='utf-8') as f:
                    f.write(data)


path = "testcases"

all_types = ["phone", "car", "tv", "watch", "tablet", "2in1"]
all_types_name = ["手机", "机车", "电视", "手表", "平板", "合一设备电脑等"]
print("请输入需要测试的设备的序号:1 2 3 4 5 6")
print("1:手机")
print("2:机车")
print("3:电视")
print("4:手表")
print("5:平板")
print("6:合一设备（电脑等）")
print("请输入：")
type_number = int(input())
numbers = [1, 2, 3, 4, 5, 6]
if type_number not in numbers:
    print("输入错误,请重新执行")
else:
    type_device = all_types[type_number - 1]
    read_json_files_in_directory(path, type_device)
    print("选择测试" + all_types_name[type_number - 1] + "成功!")
