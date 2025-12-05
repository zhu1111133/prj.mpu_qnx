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
    global platform, board_type, uart_rate, hw_id
    global cmd_load_sbl, sbl_pkg, cmd_exit
    global spl_info, mcu_info
    global acore_dtb, acore_bl31, acore_tee, acore_uboot
    with open(config_file) as file_config_data:
        load_data = json.load(file_config_data)
        img_data = load_data['img_data']
        platform = load_data['platform']
        board_type = load_data['board_type']
        uart_rate = load_data['uart_rate']
        hw_id = load_data['hw_id']
        print(f'[load info] platform: {platform} ||| board_type: {board_type} \
                ||| uart_rate: {uart_rate} ||| hw_id: {hw_id}')

        firmware_path = (f'out/{platform}/{board_type}')
        cmd_load_sbl = img_data.get('cmd_load_sbl')
        sbl_pkg = img_data.get('sbl_pkg')
        cmd_exit = img_data.get('cmd_exit')
        spl_info = img_data.get('spl_info')
        mcu_info = img_data.get('mcu_info')
        acore_dtb = img_data.get('acore_dtb')
        acore_bl31 = img_data.get('acore_bl31')
        acore_tee = img_data.get('acore_tee')
        acore_uboot = img_data.get('acore_uboot')

        if cmd_load_sbl:
            hb_check_file(cmd_load_sbl, firmware_path)

        if sbl_pkg:
            hb_check_file(sbl_pkg, firmware_path)

        if cmd_exit:
            hb_check_file(cmd_exit, firmware_path)

        if spl_info:
            hb_check_file(spl_info, firmware_path)

        if mcu_info:
            hb_check_file(mcu_info, firmware_path)

        if acore_dtb:
            hb_check_file(acore_dtb, firmware_path)

        if acore_bl31:
            hb_check_file(acore_bl31, firmware_path)

        if acore_tee:
            hb_check_file(acore_tee, firmware_path)

        if acore_uboot:
            hb_check_file(acore_uboot, firmware_path)

        file_config_data.close()


if __name__ == "__main__":
    current_path = os.getcwd()
    platform = ''
    board_type = ''
    uart_rate = ''
    hw_id = ''
    cmd_load_sbl = {}
    sbl_pkg = {}
    cmd_exit = {}
    spl_info = {}
    mcu_info = {}
    acore_dtb = {}
    acore_bl31 = {}
    acore_tee = {}
    acore_uboot = {}

    if len(sys.argv) < 3:
        print('{}'.format(help_msg))
        sys.exit(1)

    uart_rate = 921600
    config_file = sys.argv[1]
    uart_port = sys.argv[2]
    acore_uart_port = sys.argv[3]

    print('[load info] port: {}'.format(uart_port))
    print('[load info] transfer file config: {}'.format(config_file))

    # check the config
    hb_xmodem_check_config(config_file)

    # # set hw id
    # send_serial_data(uart_port, uart_rate, f"set_hwid {hw_id}")

    # load cmd_load_sbl
    if cmd_load_sbl:
        s_addr = cmd_load_sbl['addr']
        img_file = cmd_load_sbl['file']
        hb_xmodem_send_file('cmd_load_sbl', s_addr, img_file,
                            uart_port, uart_rate)

    # load sbl_pkg
    if sbl_pkg:
        s_addr = sbl_pkg['addr']
        img_file = sbl_pkg['file']
        hb_xmodem_send_file('sbl_pkg', s_addr, img_file, uart_port, uart_rate)

    # load cmd_exit
    if cmd_exit:
        s_addr = cmd_exit['addr']
        img_file = cmd_exit['file']
        hb_xmodem_send_file('cmd_exit', s_addr, img_file, uart_port, uart_rate)

    time.sleep(10)

    # load spl
    if spl_info:
        s_addr = spl_info['addr']
        img_file = spl_info['file']
        hb_xmodem_send_file('spl_info', s_addr, img_file, uart_port, uart_rate)

    # load mcu
    if mcu_info:
        s_addr = mcu_info['addr']
        img_file = mcu_info['file']
        hb_xmodem_send_file('mcu_info', s_addr, img_file, uart_port, uart_rate)

    # load dtb
    if acore_dtb:
        s_addr = acore_dtb['addr']
        img_file = acore_dtb['file']
        hb_xmodem_send_acore_file('acore_dtb', s_addr, img_file,
                                  acore_uart_port, uart_rate)

    # load bl31
    if acore_bl31:
        s_addr = acore_bl31['addr']
        img_file = acore_bl31['file']
        hb_xmodem_send_acore_file('acore_bl31', s_addr, img_file,
                                  acore_uart_port, uart_rate)

    # load tee
    if acore_tee:
        s_addr = acore_tee['addr']
        img_file = acore_tee['file']
        hb_xmodem_send_acore_file('acore_tee', s_addr, img_file,
                                  acore_uart_port, uart_rate)

    # load uboot
    if acore_uboot:
        s_addr = acore_uboot['addr']
        img_file = acore_uboot['file']
        hb_xmodem_send_acore_file('acore_uboot', s_addr, img_file,
                                  acore_uart_port, uart_rate)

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
