#!/usr/bin/env python3
# -*- coding=utf-8 -*-

import re
import os
import argparse
import multiprocessing
import logging
import sys

def setup_logger(log_file=None):
    logger = logging.getLogger('dara_diag')
    logger.setLevel(logging.INFO)

    formatter = logging.Formatter('%(asctime)s - %(name)s - %(levelname)s - %(message)s')

    # 控制台处理器
    ch = logging.StreamHandler()
    ch.setLevel(logging.DEBUG)
    ch.setFormatter(formatter)
    logger.addHandler(ch)

    # 文件处理器（可选）
    if log_file:
        fh = logging.FileHandler(log_file)
        fh.setLevel(logging.DEBUG)
        fh.setFormatter(formatter)
        logger.addHandler(fh)

    return logger

logger = setup_logger()

# 定义正则表达式模式
offset_volatage_pattern = r"PMU4: -- DB(\d+) L(\d+) --.*offset = (\d+).*voltage = (\d+)"

def draw_diag(db_num, l_num, data, offset, voltage, ddrsys_output_path):

    import matplotlib
    matplotlib.use('Agg')  # 强制使用非图形化后端

    import matplotlib.pyplot as plt
    import numpy as np

    logger.debug(f"draw {db_num}_{l_num} : {data}")
    plt.switch_backend('Agg')

    # 转换数据为整数类型
    data = [[int(num) for num in row] for row in data]
    logger.debug(data)
    # 设置画布大小
    plt.figure(figsize=(16, 12))

    # 初始化布尔掩码
    mask = np.ones_like(data, dtype=bool)
    # print(mask)
    for i in range(len(data[0])):
        # print(i)
        if(data[0][i] == 0 and data[1][i] == 127):
            mask[0][i] = False
            mask[1][i] = False
    # 绘制眼图
    for i, row in enumerate(data):
        x = np.arange(len(row))
        filtered_row = np.where(mask[i], row, np.nan)
        # 根据布尔掩码过滤数据
        if(i==0):
            plt.plot(x,filtered_row, label=f'upper')
        else:
             plt.plot(x,filtered_row, label=f'lower')

    # print(len(data[0]))
    # 根据数据大小设置横纵坐标的标签
    offset = int(offset)  # 将字符串类型的offset转换为整数类型
    voltage = int(voltage)  # 将字符串类型的voltage转换为整数类型
    if len(data[0]) == 31:
        offset = offset / 2

    plt.plot(offset, voltage, 'ro')  # 在指定的offset和voltage位置画一个红色的点
    plt.text(offset+1 , voltage , f'delay: {offset}, Voltage: {voltage}')  # 在点的旁边添加文本标注

    #data size == 32 offset/2  64 offset
    plt.xticks(np.arange(len(data[0])), np.arange(len(data[0])) * 1)
    # 设置纵坐标刻度和标签
    # plt.yticks(np.arange(min(min(row) for row in data), max(max(row) for row in data)+1, 5))
    # 获取数据中的最小和最大值
    min_voltage = min(min(row) for row in data)
    max_voltage = max(max(row) for row in data)

    # 设置纵坐标刻度范围和间隔
    plt.yticks(np.arange(0, 127, 2))
    # 设置图例
    plt.legend()
    # 设置坐标轴标签
    plt.xlabel('Sample Point')
    plt.ylabel('Voltage')
    # 设置图标题
    plt.title(f'Eye Diagram DB{db_num} L{l_num}')
    # 显示网格
    plt.grid(True)
    # 显示图形
    # plt.show()
    path = f"{ddrsys_output_path}/db{db_num}_l{l_num}.jpg"
    logger.debug(f"save path: {path}")
    plt.savefig(path)

def ensure_directory_exists(directory):
    # 如果文件夹不存在，则创建文件夹
    if not os.path.exists(directory):
        os.makedirs(directory)
db_cnt = 4
line_cnt = 10

cs0_read_eye_data = [[[0]] * line_cnt for _ in range(db_cnt)]
cs0_write_eye_data = [[[0]] * line_cnt for _ in range(db_cnt)]

cs1_read_eye_data = [[[0]] * line_cnt for _ in range(db_cnt)]
cs1_write_eye_data = [[[0]] * line_cnt for _ in range(db_cnt)]

def remove_timestamp(line):
    # 定义正则表达式模式以匹配时间戳
    pattern = r'^\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{6}\]\s*'
    return re.sub(pattern, '', line)

class EyeData:
    def __init__(self, path, data, is_read, cs):
        self.path = path
        self.data = data
        self.is_read = is_read
        self.cs = cs

def handle_train_diag_data(input_path, output_path):
    with open(input_path, 'r', errors='ignore') as f:
        data_pre = f.readlines()
        data = [remove_timestamp(line) for line in data_pre]
        ddrsys = 0
        ddrsys_output_path = output_path
        ensure_directory_exists(output_path)
        is_read = 0
        cs_num = 0
        tasks = []
        eye_data_list = [
            EyeData("cs0/rx", cs0_read_eye_data, 1, 0),
            EyeData("cs1/rx", cs1_read_eye_data, 1, 1),
            EyeData("cs0/tx", cs0_write_eye_data, 0, 0),
            EyeData("cs1/tx", cs1_write_eye_data, 0, 1),
        ]

        for i, line in enumerate(data):
            if "Starting Device init" in line:
                ddrsys_output_path = os.path.join(output_path, f"ddrsys{ddrsys}")
                if ddrsys >= 3:
                    logger.warning("may find multi ddr tunning log, only parser fisrt")
                    break

            scan_pattern = re.compile(r'PMU4.*Scanning.*\(CS 0x([0-9]+)\)')
            match = scan_pattern.search(line)
            if match:
                cs_num = int(match.group(1))
                if "2D Read Scanning" in line:
                    is_read = 1

                if "2D Write Scanning" in line:
                    is_read = 0

            match = re.match(offset_volatage_pattern, line)
            if match:
                db_number, l_number, offset ,voltage = match.groups()
                logger.debug(f"Match found: DDRSYS{ddrsys} DB{db_number} L{l_number}")
                # 获取匹配行的后两行数据
                diag_data = []

                idx = i + 1
                eye_data_pattern = re.compile(r'PMU4:([\d\s]+)')
                for cnt in range(2):
                    match = eye_data_pattern.search(data[idx])
                    if match:
                        numbers = match.group(1)
                        # 去除多余的空格并分割成数字列表
                        number_list = [int(num) for num in numbers.split()]
                        diag_data.append(number_list)
                        idx = idx + 1
                        if not "PMU" in data[idx]:
                            diag_data[-1] = diag_data[-1] + data[idx].strip().split(':')[-1].split()
                            idx = idx + 1

                for eye_data in eye_data_list:
                    if eye_data.is_read == is_read and eye_data.cs == cs_num:
                        eye_data.data[int(db_number)][int(l_number)] = [diag_data, offset, voltage]

            if "Starting LP3" in line:
                is_read = 0
                cs_num = 0

                for eye_data in eye_data_list:
                    eye_data_output_path = os.path.join(ddrsys_output_path, eye_data.path)
                    eye_data = eye_data.data

                    for row_index, row in enumerate(eye_data):
                        for col_index, item in enumerate(row):
                            if len(item) <= 1:
                                continue
                            else:
                                ensure_directory_exists(eye_data_output_path)
                                task = (row_index, col_index, item[0], item[1], item[2], eye_data_output_path)
                                tasks.append(task)
                                eye_data[row_index][col_index] = [0]
                ddrsys = ddrsys + 1
        logger.info("Parser log done, start generate %u data eyes, using all process, please wait ..." % len(tasks))
        # 使用多进程并行处理
        with multiprocessing.Pool(processes=multiprocessing.cpu_count()) as pool:
            pool.starmap(draw_diag, tasks)
        logger.info('Generate data eye done. Outpath is "%s"' % output_path)

def main():
    # 创建ArgumentParser对象
    parser = argparse.ArgumentParser(description='Process input and output paths.')

    # 添加命令行参数选项
    parser.add_argument('-i', '--input', type=str, help='Input file path')
    parser.add_argument('-o', '--output', type=str, help='Output directory path')

    # 解析命令行参数
    args = parser.parse_args()

    # 获取输入和输出路径
    input_path = args.input
    output_path = args.output

    # 打印输入和输出路径
    logger.debug(f'Input path: {input_path}')

    handle_train_diag_data(input_path, output_path)

if __name__ == "__main__":
    main()
