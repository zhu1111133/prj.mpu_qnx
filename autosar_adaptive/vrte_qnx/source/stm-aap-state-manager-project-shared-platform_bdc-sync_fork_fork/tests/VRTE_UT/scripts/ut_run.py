#!/usr/bin/env python3
#
# Copyright (c) 2023 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ut" folder

import os
import sys
import argparse
import logging
import shutil
import re
from pathlib import Path
from pytatoo import ConnectionDetails, FsRemoteScp, MachineClient, QemuCtrl, RunUnitTest

LOGGER: logging.Logger = logging.getLogger(__name__)

ut_dir = Path(__file__).resolve().parent
ut_logs_dir = ut_dir/"logs"
ut_reports_dir = ut_dir/"UTReports"

config = {
    "name": "qnx-machine",
    "hostname": "localhost",
    "port": 2210,
    "username": "root",
    "password": "root",
}

class StmRunUnitTest(RunUnitTest):

    def execute(self):
        """ Run method. """
        LOGGER.info('Running STM unit tests.')

        # ToDo: Adapt to custom_argumets method provided by Pytatoo
        parser = argparse.ArgumentParser("ut_run.py")
        parser.add_argument("--wait", help=" wait for key press before terminating QEMU", type=bool, default=False)
        parser.add_argument("--tests", help=" run test for specific binaries" , type=str, default="")
        parser.add_argument("--ctc", help=" unittest builds ctc option", type=bool, default=True)
        parser.add_argument("--gen_ctc_report", help=" gen ctc report", type=bool, default=False)
        parser.add_argument("--trace", help="enable dlt trace", type=bool, default=False)
        args=parser.parse_args()

        logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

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
            shutil.copy(ut_dir/'qemu-disk.qcow2', ut_dir/'qemu-disk-ut.qcow2')
            # start target (QEMU)
            qemu = QemuCtrl("qemu-config.json")
            qemu.start()
            connection_details = ConnectionDetails(**config)
            machine_client = MachineClient(connection_details)

            # Execute UTs
            LOGGER.info('Execute UTs')
            machine_client.execute("chmod +x /opt/vrte/tests/run_tests.sh")
            command = "cd /opt/vrte/tests/ && ./run_tests.sh %s %s" %(args.trace,args.tests)
            stdout , stderr, ret = machine_client.execute(command)
            for log in stdout:
                print(str(log))
            for log in stderr:
                print(str(log))
            scp = FsRemoteScp(connection_details)
            remote_path = Path('/opt/vrte/tests/ut/')
            local_path = ut_dir / 'UTReports'
            print("remote path = ", remote_path)
            print("local path = ", local_path)
            scp.download(remote_path, local_path, "xml")
            if args.ctc:
                scp.download(remote_path, local_path, "MON.txt")

            # Check for core dumps and download them.
            stdout, _, _ = machine_client.execute('ls -l /tmp')
            # Check for QNX variants
            if '.core' in '\n'.join(stdout):
                scp.download('/tmp/', f'{ut_reports_dir}/', file_filter='.core')
                logging.error('Core file found')
            # check for Linux  variants
            elif 'core.' in '\n'.join(stdout):
                scp.download('/tmp/', f'{ut_reports_dir}/', file_filter='core.')
                logging.error('Core file found')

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
            command = "cp UTReports/ut/MON.txt ."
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

if __name__ == '__main__':
    StmRunUnitTest().ara_dev_execute()
