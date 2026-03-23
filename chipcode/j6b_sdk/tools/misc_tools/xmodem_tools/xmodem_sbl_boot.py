import os
import sys
import serial
import time
import json
import argparse
from types import SimpleNamespace
from xmodem import XMODEM
from rich.progress import (
    Progress,
    TextColumn,
    BarColumn,
    TimeElapsedColumn,
    TimeRemainingColumn,
)


loggers = {}
base_path = "./out/j6b/mpc4"


class ImgPath:
    def __init__(self, json_file, secure_mode=False):
        with open(json_file, "r", encoding="utf-8") as f:
            data = json.load(f)

        self.image_list = [
            "cmd_load_sbl", "sbl_pkg", "cmd_exit", "spl_info", "mcu_info",
            "acore_dtb", "acore_bl31", "acore_tee", "acore_uboot"
        ]
        if secure_mode:
            self.image_list = [
                "cmd_load_hsmfw", "hsmfw_se_pkg", "cmd_exit_hsmfw", "fpt",
                "keyimage", "SBL", "spl", "mcu_info", "acore_dtb",
                "acore_bl31", "acore_tee", "acore_uboot"
            ]

        for img in self.image_list:
            img_data = data.get("img_data", {}).get(img, {})
            addr = img_data.get("addr")
            file_path = os.path.join(
                os.getcwd(),
                base_path,
                img_data.get("file")
            )
            uart_mode = img_data.get("uart")
            time_delay = img_data.get("time", 1)

            if addr is None:
                raise ValueError(f"Cannot find {img} in config")
            if not os.path.exists(file_path):
                raise FileNotFoundError(f"File not found: {file_path}")

            setattr(self, img, SimpleNamespace(
                addr=addr,
                file=file_path,
                uart_mode=uart_mode,
                time_delay=time_delay
            ))

        self.uart_rate = data.get("uart_rate") or 921600


class SerialLogger:
    def __init__(
        self,
        port,
        baudrate,
        print_enable=True,
        log_file=None,
        retry_interval=1
    ):
        self.port = port
        self.baudrate = baudrate
        self.print_enable = print_enable
        self.log_file = log_file
        self.retry_interval = retry_interval
        self._fh = (
            open(log_file, "a", encoding="utf-8", newline="")
            if log_file
            else None
        )
        self.buffer = ""
        self.ser = None
        self._open_serial()

    def _open_serial(self):
        while self.ser is None:
            try:
                self.ser = serial.Serial(self.port, self.baudrate, timeout=1)
                if self.print_enable:
                    print(f"[{self.port}] Connected.")
            except (serial.SerialException, OSError):
                print(
                    f"[{self.port}] Connect failed, "
                    f"retrying in {self.retry_interval}s..."
                )
                time.sleep(self.retry_interval)

    def stop(self):
        if self._fh:
            self._fh.close()
        if self.ser:
            try:
                self.ser.close()
            except Exception:
                pass

    def read_and_log(self):
        if not self.ser:
            return -1
        try:
            if self.ser.in_waiting:
                chunk = (
                    self.ser.read(self.ser.in_waiting)
                    .decode("utf-8", "ignore")
                )
                if chunk:
                    self.buffer += chunk
                    if self.print_enable:
                        print(f"[{self.ser.port}] {chunk}", end="")
                    if self._fh:
                        self._fh.write(chunk)
                        self._fh.flush()
            return 0
        except (serial.SerialException, OSError):
            print(f"[{self.port}] Serial error")

    def send_data(self, data):
        if not self.ser:
            return
        try:
            if isinstance(data, str):
                data = data.encode("utf-8")
            self.ser.write(data)
            self.ser.flush()
        except (serial.SerialException, OSError):
            print(f"[{self.port}] Serial send error")

    def wait_for_pattern(self, pattern, timeout):
        start = time.time()
        while time.time() - start < timeout:
            self.read_and_log()
            if pattern in self.buffer:
                return True
            time.sleep(0.05)
        return False

    def clear_buffer(self):
        self.buffer = ""


def get_file_size_kb(filepath):
    return (os.path.getsize(filepath) + 1023) // 1024


def s_callback(total, success, error, task_id, progress):
    progress.advance(task_id, 1)


def start_serial_logger(port, baudrate, log_file=None, print_log=True):
    if port in loggers:
        return loggers[port]
    logger = SerialLogger(
        port,
        baudrate,
        print_enable=print_log,
        log_file=log_file
    )
    loggers[port] = logger
    return logger


def stop_serial_logger(port=None):
    global loggers
    if port:
        logger = loggers.pop(port, None)
        if logger:
            logger.stop()
    else:
        for logger in loggers.values():
            logger.stop()
        loggers.clear()


def hb_xmodem_send_file(
    tag,
    addr,
    file_path,
    port,
    logger,
    baudrate,
    handshake_timeout=15
):
    if logger is None or logger.ser is None:
        print(f"[error] Logger for port {port} not started")
        return False

    def getc(size, _timeout=1):
        try:
            return logger.ser.read(size) or None
        except serial.SerialException:
            return None

    def putc(data, _timeout=1):
        try:
            return logger.ser.write(data)
        except serial.SerialException:
            return None

    file_size = get_file_size_kb(file_path)

    if not logger.wait_for_pattern("CC", handshake_timeout):
        print(f"[load info] {tag} XMODEM handshake timeout.")
        return False

    logger.ser.reset_input_buffer()
    logger.ser.reset_output_buffer()
    logger.clear_buffer()

    with Progress(TextColumn("[progress.description]{task.description}"),
                  BarColumn(),
                  TextColumn("[progress.percentage]{task.percentage:>3.0f}%"),
                  TimeRemainingColumn(),
                  TimeElapsedColumn()) as progress:

        task_id = progress.add_task(
            description=f"Loading {tag}",
            total=file_size
        )

        modem = XMODEM(getc, putc, mode="xmodem1k")
        with open(file_path, "rb") as stream:
            success = modem.send(
                stream,
                timeout=60,
                quiet=False,
                callback=lambda t, s, e: s_callback(t, s, e, task_id, progress)
            )
        progress.stop()

    if success:
        print(f"[load info] {tag} sent successfully.")
    else:
        print(f"[load info] {tag} send failed.")
    return success


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="XMODEM SBL loader")
    parser.add_argument(
        '-m', '--mcu_img_name', type=str, default='Default',
        help='mcu img name used, if not, it will use the config file.'
    )
    parser.add_argument(
        '-c', '--config_file', type=str, default='j6b_sbl_xmodem_config.json',
        help='config file used, default is j6b_sbl_xmodem_config.json'
    )
    parser.add_argument(
        '-mp', '--mcu_uart_port', type=str, required=True,
        help='mcu uart port'
    )
    parser.add_argument(
        '-ap', '--acore_uart_port', type=str, required=True,
        help='acore uart port'
    )
    parser.add_argument(
        '-ml', '--mcu_log_path', type=str,
        help='mcu log storage path'
    )
    parser.add_argument(
        '-al', '--acore_log_path', type=str,
        help='acore log storage path'
    )
    parser.add_argument(
        '-bp', '--base_dir_path', type=str,
        help='image files base path'
    )
    parser.add_argument(
        '-dm', '--download_mode', type=str, default='kernel',
        help='download mode: kernel/uboot/mcu_only, default is kernel'
    )
    parser.add_argument(
        '-mt', "--mcu_test_time", type=float, default=-1,
        help='mcu test time, if not, it will use the config file'
    )
    parser.add_argument(
        '-se', '--security_mode', action='store_true',
        help='if use secure mode'
    )
    parser.add_argument(
        '-pr', '--log_to_screen', action='store_true',
        help='if print log to screen when downloading'
    )
    args = parser.parse_args()

    if args.base_dir_path:
        base_path = args.base_dir_path

    print('[load info] MCU port:', args.mcu_uart_port)
    print('[load info] ACORE port:', args.acore_uart_port)
    print('[load info] config file:', args.config_file)

    ImageConfig = ImgPath(args.config_file, secure_mode=args.security_mode)

    logger_mcu = start_serial_logger(
        args.mcu_uart_port,
        ImageConfig.uart_rate,
        log_file=args.mcu_log_path,
        print_log=args.log_to_screen
    )
    logger_acore = start_serial_logger(
        args.acore_uart_port,
        ImageConfig.uart_rate,
        log_file=args.acore_log_path,
        print_log=args.log_to_screen
    )

    exit_code = 0
    try:
        for img in ImageConfig.image_list:
            cfg = getattr(ImageConfig, img)
            uart_port = (
                args.mcu_uart_port
                if cfg.uart_mode == "MCU"
                else args.acore_uart_port
            )
            logger_use = (
                logger_mcu
                if cfg.uart_mode == "MCU"
                else logger_acore
            )
            file_path = cfg.file
            time_delay = cfg.time_delay
            if img == "mcu_info":
                if args.mcu_img_name != "Default":
                    file_path = os.path.join(
                        os.getcwd(),
                        base_path,
                        args.mcu_img_name
                    )
                if args.mcu_test_time != -1:
                    time_delay = args.mcu_test_time

            success = hb_xmodem_send_file(
                img,
                cfg.addr,
                file_path,
                uart_port,
                logger_use,
                ImageConfig.uart_rate,
                handshake_timeout=20
            )
            if not success:
                print(f"[error] Failed to send {img}, aborting.")
                exit_code = -1
                break

            if img == "acore_uboot":
                for i in range(10):
                    logger_acore.send_data(b'\x03')
                    time.sleep(0.5)
                if args.download_mode == "uboot":
                    break
                elif args.download_mode == "kernel":
                    logger_acore.send_data("boot\n")

            start_time = time.time()
            while time.time() - start_time < time_delay:
                logger_use.read_and_log()

            if img == "mcu_info" and args.download_mode == "mcu_only":
                break
    finally:
        stop_serial_logger()
    sys.exit(exit_code)
