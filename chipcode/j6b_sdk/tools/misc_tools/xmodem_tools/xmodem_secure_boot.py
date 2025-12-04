import os
import sys
import serial
import time
import json
from rich.progress import Progress, TextColumn, BarColumn
from rich.progress import TimeElapsedColumn, TimeRemainingColumn
from xmodem import XMODEM


help_msg = '''
********************[j6 xmodem file load tools]***********************
Usage: python3 xmodem_file_load.py @config_file @mcu_port @acore_port
       @port: the uart port,like </dev/tty*>
       @config_file: the file config json, like <j6_file_config.json>
**********************************************************************
'''


def get_FileSize_1k(file_s):
    fsize = os.path.getsize(file_s)
    fsize = fsize / 1024
    size_a = int(fsize)
    if (fsize - size_a) >= 0:
        rel_size = size_a + 1
    else:
        rel_size = size_a
    return rel_size


def get_FileSize_128B(file_s):
    fsize = os.path.getsize(file_s)
    fsize = fsize / 128
    size_a = int(fsize)
    if (fsize - size_a) >= 0:
        rel_size = size_a + 1
    else:
        rel_size = size_a
    return rel_size


def s_callback(total_packets, success_count, error_count):
    progress.advance(loadx_progress, advance=1)


def send_serial_data(port, baudrate, data):
    try:
        ser = serial.Serial(port, baudrate)
        data_with_newline = data + " \n"
        ser.write(data_with_newline.encode())
        print(f"[load info] Data '{data}' with newline \
                has been sent to serial port {port}.")
    except serial.SerialException as e:
        print(f"[load info] Serial error: {e}")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()


def detect_serial_output(port, baudrate, string_groups=None,
                         target_string=None, timeout=10):
    detected_groups = []
    try:
        ser = serial.Serial(port, baudrate, timeout=timeout)
        start_time = time.time()
        accumulated_data = ""
        while True:
            if ser.in_waiting:
                data = ser.read(ser.in_waiting).decode('utf-8', 'ignore')
                accumulated_data += data
                if target_string and target_string in accumulated_data:
                    print(f"[load info] Detected target string \
                            '{target_string}' in serial output.")
                    return True
                if string_groups:
                    for i, group in enumerate(string_groups):
                        if all(target in accumulated_data for target in
                                group) and i not in detected_groups:
                            detected_groups.append(i)
                            print(f"[load info] Detected group {i} \
                                    in serial output.")
                            return detected_groups
            if time.time() - start_time > timeout:
                break
    except serial.SerialException as e:
        print(f"[load info] Serial error: {e}")
    finally:
        print("[serial info] Start:")
        print(accumulated_data)
        print("[serial info] End:")
        if 'ser' in locals() and ser.is_open:
            ser.close()
    return False


def hb_check_file(img_info, s_tag):
    s_file_p = img_info.get('file')
    s_file = f"{current_path}/{s_tag}/{s_file_p}"
    img_info['file'] = s_file
    if os.path.isfile(s_file):
        print('[load info] found file {}'.format(s_file))
    else:
        print('[load warning] {} not found, skipping!!!'.format(s_file))
        img_info = None


def hb_xmodem_send_file(s_tag, s_addr, s_file, port, baudrate):
    def getc(size, timeout=1):
        return ser.read(size) or None

    def putc(data, timeout=1):
        return ser.write(data)

    send_timeout = 25
    accumulated_data = ""
    # s_file_size=get_FileSize_128B(s_file)
    s_file_size = get_FileSize_1k(s_file)

    try:
        ser = serial.Serial(port, baudrate)
        modem = XMODEM(getc, putc, "xmodem1k")

        # wait for the taget into xmodem mode ###
        start_time = time.time()
        while True:
            if ser.in_waiting:
                load_flag = ser.read(ser.in_waiting).decode('utf-8', 'ignore')
                accumulated_data += load_flag
            if "CCC" in accumulated_data:
                accumulated_data = ""
                break
            if time.time() - start_time > send_timeout:
                print(f"[load info] xmodem load failed, \
                        serial data: {accumulated_data}")
                exit(0)

        global loadx_progress
        global progress
        with Progress(TextColumn("[progress.description]{task.description}"),
                      BarColumn(),
                      TextColumn("[progress.percentage]\
                                 {task.percentage:>3.0f}%"),
                      TimeRemainingColumn(),
                      TimeElapsedColumn()) as progress:
            loadx_progress = \
                    progress.add_task(description=f'Load {s_tag} image',
                                      total=s_file_size)
            with open(s_file, 'rb') as stream:
                success = modem.send(stream, timeout=60,
                                     quiet=False, callback=s_callback)
            time.sleep(0.5)
            progress.stop()

            # wait for the taget into console mode ###
            start_time = time.time()
            while True:
                if ser.in_waiting:
                    boot_flag = ser.read(ser.in_waiting).decode('utf-8',
                                                                'ignore')
                    accumulated_data += boot_flag
                if "Horizon" in accumulated_data or success:
                    accumulated_data = ""
                    break
                if time.time() - start_time > send_timeout:
                    print(f"[load info] xmodem load failed, \
                            serial data: {accumulated_data}")
                    exit(0)

            print('[load info] load {} succeed !'.format(s_tag))
            # print(f'[load info] boot flag {boot_flag} success {success}')
    except serial.SerialException as e:
        print(f"Serial error: {e}")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()


def hb_xmodem_send_acore_file(s_tag, s_addr, s_file, port, baudrate):
    def getc(size, timeout=1):
        return ser.read(size) or None

    def putc(data, timeout=1):
        return ser.write(data)

    send_timeout = 25
    accumulated_data = ""
    # s_file_size=get_FileSize_128B(s_file)
    s_file_size = get_FileSize_1k(s_file)

    try:
        ser = serial.Serial(port, baudrate)
        modem = XMODEM(getc, putc, "xmodem1k")

        # wait for the taget into xmodem mode ###
        start_time = time.time()
        while True:
            if ser.in_waiting:
                load_flag = ser.read(ser.in_waiting).decode('utf-8', 'ignore')
                accumulated_data += load_flag
            if "CCC" in accumulated_data:
                accumulated_data = ""
                break
            if time.time() - start_time > send_timeout:
                print(f"[load info] xmodem load failed, \
                        serial data: {accumulated_data}")
                exit(0)

        global loadx_progress
        global progress
        with Progress(TextColumn("[progress.description]{task.description}"),
                      BarColumn(),
                      TextColumn("[progress.percentage]\
                                 {task.percentage:>3.0f}%"),
                      TimeRemainingColumn(),
                      TimeElapsedColumn()) as progress:
            loadx_progress = \
                    progress.add_task(description=f'Load {s_tag} image',
                                      total=s_file_size)
            with open(s_file, 'rb') as stream:
                success = modem.send(stream, timeout=60,
                                     quiet=False, callback=s_callback)
            time.sleep(0.5)
            progress.stop()

            print('[load info] load {} succeed !'.format(s_tag))
    except serial.SerialException as e:
        print(f"Serial error: {e}")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()


def hb_xmodem_check_config(config_file):
    global platform, board_type, uart_rate, hw_id, img_data_dict
    with open(config_file) as file_config_data:
        load_data = json.load(file_config_data)
        img_data_dict = load_data['img_data']  # 存储所有镜像数据
        platform = load_data['platform']
        board_type = load_data['board_type']
        uart_rate = load_data['uart_rate']
        hw_id = load_data['hw_id']
        print(f'[load info] platform: {platform} ||| board_type: {board_type} \
                ||| uart_rate: {uart_rate} ||| hw_id: {hw_id}')
        firmware_path = (f'out/{platform}/{board_type}')

        # 检查所有镜像文件
        for item in img_data_dict.values():
            hb_check_file(item, firmware_path)


if __name__ == "__main__":
    current_path = os.getcwd()
    platform = ''
    board_type = ''
    uart_rate = ''
    hw_id = ''
    img_data_dict = {}  # 存储所有镜像配置

    if len(sys.argv) < 3:
        print('{}'.format(help_msg))
        sys.exit(1)

    uart_rate = 921600
    config_file = sys.argv[1]
    uart_port = sys.argv[2]
    acore_uart_port = sys.argv[3]

    print('[load info] port: {}'.format(uart_port))
    print('[load info] transfer file config: {}'.format(config_file))

    # 加载配置
    hb_xmodem_check_config(config_file)

    # 第一阶段传输：非acore镜像
    for key, item in img_data_dict.items():

        s_addr = item['addr']
        img_file = item['file']
        core = item['uart']
        if (core == "MCU"):
            hb_xmodem_send_file(key, s_addr, img_file, uart_port, uart_rate)
        else:
            hb_xmodem_send_acore_file(key, s_addr, img_file, acore_uart_port,
                                      uart_rate)

        # 在cmd_exit后添加延迟
        # if key == 'cmd_exit':
        #     time.sleep(10)

    # 等待启动完成
    ser = serial.Serial(acore_uart_port, uart_rate, timeout=0.1)
    start_time = time.time()
    send_timeout = 10
    accumulated_data = ""
    send_str = '\n'

    while True:
        time.sleep(0.1)
        ser.write(send_str.encode('utf-8'))
        if ser.in_waiting:
            load_flag = ser.read(ser.in_waiting).decode('utf-8', 'ignore')
            accumulated_data += load_flag

        if "Listening for fastboot" in accumulated_data:
            accumulated_data = ""
            print("fastboot mode")
            break

        if "Hobot" in accumulated_data or "MPC4" in accumulated_data:
            accumulated_data = ""
            print("console mode")
            break        

        if time.time() - start_time > send_timeout:
            print(f"[load info] xmodem load failed, \
                      serial data: {accumulated_data}")
            exit(0)

    print("All load done")
