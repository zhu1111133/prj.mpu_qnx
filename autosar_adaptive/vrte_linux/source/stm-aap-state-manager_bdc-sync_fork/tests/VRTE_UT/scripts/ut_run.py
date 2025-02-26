#!/usr/bin/env python3
#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ut" folder

import os
import sys
import argparse
import logging
import shutil
import re
from pathlib import Path
from pytatoo.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.file_interface_scp import FileInterfaceScp

ut_dir = Path(__file__).resolve().parent
ut_logs_dir = ut_dir/"logs"
ut_reports_dir = ut_dir/"UTReports"

config = {
    "name": "qnx-machine",
    "ip": "localhost",
    "port": 2210,
    "username": "root",
    "password": "root",
}

if __name__ == '__main__':
    parser = argparse.ArgumentParser("ut_run.py")
    parser.add_argument("--wait", help=" wait for key press before terminating QEMU", type=bool, default=False)
    parser.add_argument("--tests", help=" run test for specific binaries" , type=str, default="")
    parser.add_argument("--ctc", help=" unittest builds ctc option", type=bool, default=True)
    parser.add_argument("--gen_ctc_report", help=" gen ctc report", type=bool, default=False)
    parser.add_argument("--trace", help="run ctc coverage", type=bool, default=False)
    args=parser.parse_args()

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # restore variant data
    variant_management: VariantManagement = VariantManagement.from_store()

    # target info
    target_info = variant_management.target_info
    logging.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # create log files dir from scratch
    if args.gen_ctc_report == False:
        if ut_logs_dir.exists():
            shutil.rmtree(ut_logs_dir)
        ut_logs_dir.mkdir()

        # create report files dir from scratch
        if ut_reports_dir.exists():
            shutil.rmtree(ut_reports_dir)
        ut_reports_dir.mkdir()

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(ut_dir/'qemu-disk.qcow2', ut_dir/'qemu-disk-ut-tmp.qcow2')
         # start target (QEMU)
        qemu = QemuCtrl("qemu-config.json")
        qemu.start()
        machine_config = MachineConfig(config)
        machine_client = MachineClient(machine_config)

        # Execute UTs
        print("\n=> Execute UTs")
        machine_client.execute("chmod +x /opt/vrte/tests/run_tests.sh")
        command = "cd /opt/vrte/tests/ && ./run_tests.sh %s %s" %(args.trace,args.tests)
        stdout , stderr, ret = machine_client.execute(command)
        for log in stdout:
            print(str(log))
        for log in stderr:
            print(str(log))
        scp = FileInterfaceScp(machine_config)
        remote_path = "/opt/vrte/tests/ut/"
        local_path = str(ut_dir) + "/UTReports"
        print("remote path = ", remote_path)
        print("local path = ", local_path)
        scp.download(remote_path, local_path, "xml")
        if args.ctc:
            scp.download(remote_path, local_path, "MON.txt", False)
        scp.close()
    else:
        print("Gen ctc coverage")
        # read environment variable CODECOVERAGE_PATH
        environment_file = os.getcwd() + "/../environment.sh.env"
        coverage_path = ""
        ctc_bin_path=""
        if os.path.isfile(environment_file):
            with open(environment_file, "r") as fp:
                for line in fp:
                    line = line.rstrip()
                    if "CODECOVERAGE_PATH=" in line:
                        result = re.search('CODECOVERAGE_PATH="(.*)"', line)
                        coverage_path = result.group(1)
                        os.environ["CODECOVERAGE_PATH"] = coverage_path
                    if "CTCHOME=" in line:
                        result = re.search('CTCHOME="(.*)"', line)
                        os.environ["CTCHOME"] = result.group(1)
                    if "CTC=" in line:
                        result = re.search('CTC="(.*)"', line)
                        os.environ["CTC"] = result.group(1)
                        ctc_bin_path = result.group(1).replace("/bin/ctc","/bin/")
                        break
        else:
            print("Environment variable CODECOVERAGE_PATH doesn't exist - Stop running ctc coverage")
        command = "cp UTReports/MON.txt ."
        result = os.system(command)
        print('%s returned value: %s' %(command, result))
        if (os.path.exists("_build")):
            os.system("rm -rf _build")
        os.mkdir("_build")
        command = "cp ../_build/ALL.sym _build"
        result = os.system(command)
        print('%s returned value: %s' %(command, result))
        command = "export PATH=${PATH}:%s && python3 -u %s/do_ctc_coverage.py -l \"*/tests/*\"" %(ctc_bin_path,coverage_path)
        result = os.system(command)
        print('%s returned value: %s' %(command, result))

    if args.wait:
        input("Press Enter to terminate QEMU ...")
