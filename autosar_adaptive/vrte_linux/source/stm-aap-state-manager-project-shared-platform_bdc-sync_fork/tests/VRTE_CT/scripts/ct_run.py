#!/usr/bin/env python3
#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ut" folder

import sys
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.file_interface_scp import FileInterfaceScp

ct_dir = Path(__file__).resolve().parent
ct_logs_dir = ct_dir/"logs"
ct_reports_dir = ct_dir/"CTReports"

config = {
    "name": "qnx-machine",
    "ip": "localhost",
    "port": 2210,
    "username": "root",
    "password": "root",
}

if __name__ == '__main__':
    parser = argparse.ArgumentParser("ct_run.py")
    parser.add_argument("--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
    parser.add_argument("--tests", help="Run test for specific binaries" , type=str, default="")
    parser.add_argument("--trace", help="enable dlt trace [True/False]", type=bool, default=False)
    args=parser.parse_args()

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # restore variant data
    variant_management: VariantManagement = VariantManagement.from_store()

    # target info
    target_info = variant_management.target_info
    logging.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # create log files dir from scratch
    if ct_logs_dir.exists():
        shutil.rmtree(ct_logs_dir)
    ct_logs_dir.mkdir()

    # create report files dir from scratch
    if ct_reports_dir.exists():
        shutil.rmtree(ct_reports_dir)
    ct_reports_dir.mkdir()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(ct_dir/'qemu-disk.qcow2', ct_dir/'qemu-disk-ct.qcow2')

    # start target (QEMU)
    qemu = QemuCtrl("qemu-config.json")
    qemu.start()

    machine_config = MachineConfig(config)
    machine_client = MachineClient(machine_config)
    # Execute CTs
    print("\n=> Execute CTs")
    machine_client.execute("chmod +x /opt/vrte/tests/run_tests.sh")
    command = "/opt/vrte/tests/run_tests.sh %s %s" %(args.trace,args.tests)
    stdout , stderr, ret = machine_client.execute(command)
    for log in stdout:
        print(str(log))
    for log in stderr:
        print(str(log))
    scp = FileInterfaceScp(machine_config)
    remote_path = "/opt/vrte/tests/ct/"
    local_path = str(ct_dir) + "/CTReports"
    print("remote path = ", remote_path)
    print("local path = ", local_path)
    scp.download(remote_path, local_path, "xml")
    scp.close()

    if args.wait:
        input("Press Enter to terminate QEMU ...")
