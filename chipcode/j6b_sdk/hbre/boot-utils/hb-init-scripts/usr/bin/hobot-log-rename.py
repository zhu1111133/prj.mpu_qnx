#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#

import argparse
import os
import sys
import time
import logging
from glob import glob
from typing import List

GLOBAL_MODE = None
AUTO_RESET_COUNT = None
AUTO_RESET_COUNT_NOW = None
AUTO_RESET_COUNT_INT = 0


logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s %(levelname)s: %(message)s',
    handlers=[logging.StreamHandler()]
)
logger = logging.getLogger(__name__)


def get_last_line(file_path: str) -> str:
    try:
        with open(file_path, 'rb') as f:
            f.seek(0, 2)
            file_size = f.tell()
            if file_size == 0:
                return ""

            # move to the end of the file
            pos = min(file_size, 1024)
            f.seek(-pos, 2)

            # read the last line
            lines = f.read().decode().splitlines()
            return lines[-1] if lines else ""

    except Exception as e:
        logger.error(f"Error reading last line from {file_path}: {e}")
        return ""


def get_reset_count(file_path: str) -> str:
    try:
        if GLOBAL_MODE == "auto":
            return AUTO_RESET_COUNT if AUTO_RESET_COUNT is not None else "none"
        else:
            # GLOBAL_MODE == "manual":
            last_line = get_last_line(file_path)
            if 'resetcount:' in last_line:
                count_str = last_line.split('resetcount:')[-1].strip().zfill(4)
                return count_str
            logger.debug(f"resetcount not found in {file_path}")
            return AUTO_RESET_COUNT_NOW if AUTO_RESET_COUNT_NOW is not None else "none"
    except Exception as e:
        logger.error(f"Error getting reset count from {file_path}: {e}")
        return AUTO_RESET_COUNT_NOW if AUTO_RESET_COUNT_NOW is not None else "none"


def get_file_time(file: str) -> str:
    if os.path.isfile(file):
        mtime = os.stat(file).st_mtime
        return time.strftime("%Y_%m_%d_%H_%M_%S", time.localtime(mtime))
    return ""


def check_log_cnt(log_dir: str, max_count: int):
    if GLOBAL_MODE != "auto":
        return

    while True:
        files = [f for f in os.listdir(log_dir) if os.path.isfile(os.path.join(log_dir, f))]
        if len(files) <= max_count:
            break

        file_numbers = [int(f.split('-')[1]) for f in files if len(f.split('-')) > 1 and f.split('-')[1].isdigit()]
        if not file_numbers:
            return

        # get oldest file number
        val = min((n for n in file_numbers if n > AUTO_RESET_COUNT_INT), default=None)
        if val is None:
            val = min((n for n in file_numbers if n <= AUTO_RESET_COUNT_INT), default=None)
            if val is None:
                return

        try:
            val_str = f"{val:04d}"
            oldest = sorted([os.path.join(log_dir, f) for f in files if f"-{val_str}-" in f], key=os.path.getmtime)[0]
            logger.debug(f"remove {oldest}")
            os.remove(oldest)
        except Exception as e:
            logger.debug(f"check_log_cnt sort or remove failed: {str(e)}")
            return


def check_log(
    device_node: str,
    origin_dir: str,
    prefix: str,
    suffix: str,
    max_count: int,
    max_size: int,
    log_file_name: str,
    log_archive_dir: str,
    is_sleep: bool = True
):
    if not os.path.exists(device_node) and device_node != "support":
        return

    save_path = os.path.join(origin_dir, log_archive_dir)
    os.makedirs(save_path, exist_ok=True)

    while True:
        files = sorted(glob(os.path.join(origin_dir, f"{log_file_name}.*")), key=lambda x: int(x.split('.')[-1]))
        if not files:
            return

        for file in files:
            if not os.path.exists(file):
                continue

            reset_count = get_reset_count(file)

            timestamp = get_file_time(file)
            if not timestamp:
                continue

            try:
                new_name = os.path.join(save_path, f"{prefix}-{reset_count}-{timestamp}{suffix}")
                if os.path.exists(new_name):
                    timestamp = get_file_time(new_name)
                    repeat_file_new_name = os.path.join(save_path, f"{prefix}-{reset_count}-{timestamp}{suffix}")
                    if os.path.exists(repeat_file_new_name):
                        inode = os.stat(new_name).st_ino
                        repeat_file_new_name = os.path.join(
                            save_path, f"{prefix}-{reset_count}-{timestamp}-{inode}{suffix}")
                    os.rename(new_name, repeat_file_new_name)

                logger.debug(f"rename {file} to {new_name}")
                os.rename(file, new_name)
            except Exception as e:
                logger.debug(f"check_log rename failed: {e}")
                continue
            check_log_cnt(save_path, max_count)
            if is_sleep is True:
                time.sleep(0.05)


def check_and_set_restart_flag():
    flag_file = "/tmp/hb_log_rename_restart_flag"
    try:
        if os.path.exists(flag_file):
            with open(flag_file, "r") as f:
                if f.read().strip() == "1":
                    return True

        with open(flag_file, "w") as f:
            f.write("1")
        return False
    except (IOError, PermissionError):
        return False


def is_restarted():
    flag_file = "/tmp/hb_log_rename_restart_flag"

    try:
        if os.path.exists(flag_file):
            with open(flag_file, "r") as f:
                return f.read().strip() == "1"
        return False
    except (IOError, PermissionError):
        return False


def read_config(config_path: str) -> List[dict]:
    global AUTO_RESET_COUNT
    global AUTO_RESET_COUNT_NOW
    global AUTO_RESET_COUNT_INT
    configs = []
    try:
        with open(config_path, 'r') as f:
            for line_num, line in enumerate(f, 1):
                line = line.strip()
                if not line or line.startswith('#'):
                    continue

                if line.strip().startswith("RESET_COUNT_LAST="):
                    AUTO_RESET_COUNT_LAST = line.split("=", 1)[1].strip()
                    logger.debug("AUTO_RESET_COUNT_LAST: %s" % AUTO_RESET_COUNT_LAST)
                    if not is_restarted():
                        AUTO_RESET_COUNT = AUTO_RESET_COUNT_LAST
                    continue
                if line.strip().startswith("RESET_COUNT_NOW="):
                    AUTO_RESET_COUNT_NOW = line.split("=", 1)[1].strip()
                    logger.debug("AUTO_RESET_COUNT_NOW: %s" % AUTO_RESET_COUNT_NOW)
                    AUTO_RESET_COUNT_INT = int(
                        AUTO_RESET_COUNT_NOW) if AUTO_RESET_COUNT_NOW and AUTO_RESET_COUNT_NOW.isdigit() else 0
                    if is_restarted():
                        AUTO_RESET_COUNT = AUTO_RESET_COUNT_NOW
                    continue

                parts = line.split()
                if len(parts) != 8:
                    continue

                try:
                    config = {
                        'device_node': parts[0],
                        'origin_dir': parts[1],
                        'prefix': parts[2],
                        'suffix': parts[3],
                        'max_count': int(parts[4]),
                        'max_size': int(parts[5]),
                        'log_file_name': parts[6],
                        'log_archive_dir': parts[7]
                    }
                    configs.append(config)
                except Exception as e:
                    logger.error(f"Error parsing line {line_num}: {str(e)}")
                    sys.exit(1)
    except Exception as e:
        logger.error(f"Error reading config file: {str(e)}")
        sys.exit(1)
    return configs


def parse_args():
    parser = argparse.ArgumentParser(
        description="hobot log rename tool",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""Examples:
            python3 hb_log_rename.py /path/to/logs
            python3 hb_log_rename.py /path/to/logs -m auto
            python3 hb_log_rename.py -h (show help message)"""
    )

    parser.add_argument(
        "log_dir",
        help="Directory path containing log files"
    )

    parser.add_argument(
        "--mode", "-m",
        choices=["auto", "manual"],
        default="manual",
        help="Operation mode: auto or manual, default is manual"
    )

    return parser.parse_args()


def get_config_path(log_dir: str):
    config_file_name = "hb_log_rename.conf"
    config_path = os.path.join(log_dir, config_file_name)
    if os.path.exists(config_path):
        return config_path

    log_deploy_dir_config = "/etc/runtime_config"
    try:
        with open(log_deploy_dir_config, 'r') as f:
            for line in f:
                if line.strip().startswith("LOG_DEPLOY_DIR="):
                    log_deploy_dir = line.split('=', 1)[1].strip()
                    config_path = os.path.join(log_deploy_dir, config_file_name)
                    if os.path.exists(config_path):
                        return config_path
                    break
    except Exception:
        return None

    return None


def main_loop(config_path: str):
    global AUTO_RESET_COUNT
    logger.info(f"Starting log rotation service with config {config_path}")
    try:
        configs = read_config(config_path)
        for config in configs:
            logger.debug(f"Processing config: {config['origin_dir']}")
            check_log(**config, is_sleep=False)
            check_and_set_restart_flag()
        AUTO_RESET_COUNT = AUTO_RESET_COUNT_NOW

        while GLOBAL_MODE == "auto":
            time.sleep(600)
            for config in configs:
                logger.debug(f"Processing config: {config['origin_dir']}")
                check_log(**config)

    except KeyboardInterrupt:
        logger.info("Log rotation service stopped by user")
        return 1
    except Exception as e:
        logger.error(f"Error main loop: {str(e)}")
        return 1
    return 0


if __name__ == "__main__":
    args = parse_args()
    GLOBAL_MODE = args.mode
    config_path = get_config_path(args.log_dir)
    if config_path is None:
        logger.error(f"Can't find config file from {args.log_dir}")
        sys.exit(1)
    ret = main_loop(config_path)
    sys.exit(ret)
