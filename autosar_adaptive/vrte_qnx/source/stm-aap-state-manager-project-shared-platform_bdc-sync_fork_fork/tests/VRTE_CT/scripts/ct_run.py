#!/usr/bin/env python3
#
# Copyright (c) 2023 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ct" folder

import glob
import os
import sys
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo import QemuCtrl, ConnectionDetails, MachineClient, FsRemoteScp, RunComponentTest

LOGGER: logging.Logger = logging.getLogger(__name__)

ct_dir = Path(__file__).resolve().parent
ct_logs_dir = ct_dir/"logs"
ct_reports_dir = ct_dir/"CTReports"

config = {
    "name": "qnx-machine",
    "hostname": "localhost",
    "port": 2210,
    "username": "root",
    "password": "root",
}

class StmRunComponentTest(RunComponentTest):

    def execute(self):
        """ Run method. """
        LOGGER.info('Running STM component tests.')
        parser = argparse.ArgumentParser("ct_run.py")
        parser.add_argument("--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
        parser.add_argument("--tests", help="Run test for specific binaries" , type=str, default="")
        parser.add_argument("--trace", help="enable dlt trace [True/False]", type=bool, default=False)
        args=parser.parse_args()

        logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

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

        connection_details = ConnectionDetails(**config)
        machine_client = MachineClient(connection_details)
        # Execute CTs
        print("\n=> Execute CTs")
        machine_client.execute("chmod +x /opt/vrte/tests/run_tests.sh")
        command = "/opt/vrte/tests/run_tests.sh %s %s" %(args.trace,args.tests)
        stdout , stderr, ret = machine_client.execute(command)
        for log in stdout:
            print(str(log))
        for log in stderr:
            print(str(log))
        scp = FsRemoteScp(connection_details)
        remote_path = Path('/opt/vrte/tests/ct/')
        local_path = ct_dir / 'CTReports'
        print("remote path = ", remote_path)
        print("local path = ", local_path)
        scp.download(remote_path, local_path, "xml")

        # Check for core dumps and download them.

        stdout, _, _ = machine_client.execute('ls -l /tmp')
        # Check for QNX variants
        if '.core' in '\n'.join(stdout):
            scp.download('/tmp/', f'{ct_reports_dir}/', file_filter='.core')
            logging.error('Core file found')
        # check for Linux  variants
        elif 'core.' in '\n'.join(stdout):
            scp.download('/tmp/', f'{ct_reports_dir}/', file_filter='core.')
            logging.error('Core file found')

            # Rename core-dump files for debugging
            # Core pattern: core.%E ~= core.!path!program_name.pid
            # Formatted (same as QNX): pid_program.core
            for file in glob.glob(f'{ct_reports_dir}/core.*'):
                source_name = os.path.basename(file)
                pid = source_name.split('.')[2]
                dest_name = source_name.split('.')[1].split('!')[-1]
                os.rename(file, f'{ct_reports_dir}/{pid}_{dest_name}.core')
        scp.close()

        if args.wait:
            input("Press Enter to terminate QEMU ...")

if __name__ == '__main__':
    StmRunComponentTest().ara_dev_execute()
