# execute the binary tests - script is located and executed in the "_bt" folder
# This file is only needed for - Alternative 1: Pytest (without fixtures)

import os
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo.qemu_ctrl import QemuCtrl
import paramiko
import scp
from pytatoo.variant_management import VariantManagement
from pytatoo import MachineConfig
from pytatoo import FileInterfaceSsh

bt_dir = Path.cwd()
bt_logs_dir = bt_dir/"logs"
bt_reports_dir = bt_dir/"BTReports"

if __name__ == '__main__':
    parser = argparse.ArgumentParser("bt_run")
    parser.add_argument("--pytestArgs", help="additional args to pytest", default="-v")
    parser.add_argument("--pytestFileOrFolder", help="pytest file or folder to execute (path relative to _bt folder)", default="pytest/BT")
    parser.add_argument("--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
    args=parser.parse_args()

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # restore variant data
    variant_management: VariantManagement = VariantManagement.from_store()

    # target info not used here, added for demo purposes
    target_info = variant_management.variant_data.target_info
    logging.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # create log files dir from scratch
    if bt_logs_dir.exists():
        shutil.rmtree(bt_logs_dir)
    bt_logs_dir.mkdir()

    # create report files dir from scratch
    if bt_reports_dir.exists():
        shutil.rmtree(bt_reports_dir)
    bt_reports_dir.mkdir()

    # copy over the qcow2 image, that the original qcow2 stays unchanged
    shutil.copy(bt_dir/'qemu-disk.qcow2', bt_dir/'qemu-disk-bt-tmp.qcow2')

    # start target (QEMU)
    qemu = QemuCtrl("qemu-config.json")
    qemu.start()

    # once target is up and running execute the tests using pytest
    command = "pytest " + args.pytestArgs + " --log-cli-level=INFO --junitxml=BTReports/bt_report.xml --html=BTReports/bt_report.html " + args.pytestFileOrFolder
    result = os.system(command)
    print(f'"{command}" returned: {result}')

    machine_configuration = {
        "name": "qemu",
        "ip": "127.0.0.1",
        "port": 2210,
        "username": "root",
        "password": "root",
    }
    machine_config = MachineConfig(machine_configuration)

    with FileInterfaceSsh(machine_config) as ssh:
        ssh.download('/opt/vrte/tests/VRTE_QT/070021_ExM_exec_states_QT/070021_ExM_exec_states_QT.log', 'logs/')

    if args.wait:
        input("Press Enter to terminate QEMU ...")
