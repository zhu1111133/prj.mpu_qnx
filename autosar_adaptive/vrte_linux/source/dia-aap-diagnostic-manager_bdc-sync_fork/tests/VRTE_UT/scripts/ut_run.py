#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ut" folder

import os
import sys
import argparse
import logging
import shutil
from pathlib import Path
from pytatoo.target.qemu_ctrl import QemuCtrl
from pytatoo.variant_management import VariantManagement

ut_dir = Path.cwd()
ut_logs_dir = ut_dir/"logs"
ut_reports_dir = ut_dir/"UTReports"

if __name__ == '__main__':
    parser = argparse.ArgumentParser("ut_run")
    parser.add_argument("--wait", help="wait for key press before terminating QEMU", type=bool, default=False)
    args=parser.parse_args()

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    # Restore variant data.
    variant_management: VariantManagement = VariantManagement.instance(profiles=Path.cwd(), from_store=True)

    # target info
    target_info = variant_management.variant_data.target_info
    logging.info('os: %s v%s', target_info.operating_system.name, target_info.operating_system.version)
    logging.info('architecture: %s', target_info.architecture)

    # create log files dir from scratch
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

    # Remove root pw under QNX
    if target_info.operating_system.name == 'Neutrino':
        print("\n=> Remove root pw")
        result = os.system("sshpass -p 'root' ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost /opt/vrte/share/test/remove_pw.sh")
        print('ssh remove_pw.sh returned value:', result)
        if(result != 0): sys.exit(1)

    # Execute UTs
    print("\n=> Execute UTs")
    result = os.system("ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p 2210 root@localhost \"(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)\"")
    print('ssh run_all_ut_batches.sh returned value:', result)

    # Collect intermediate files from target
    result1 = os.system("scp -q -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 root@localhost:/opt/vrte/share/test/ut/*.xml UTReports")
    print('scp *.xml returned value:', result1)
    result2 = os.system("scp -q -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -P 2210 root@localhost:/opt/vrte/share/test/ut/*.txt UTReports")
    print('scp *.txt returned value:', result2)

    # do not end with sys.exit(1) in error case here because otherwise the logs will not be copied
    if((result != 0) or (result1 != 0) or (result2 != 0)):
       print("ERROR in ut_run.py")
       print('result = ', result)
       print('result1 = ', result1)
       print('result2 = ', result2)

    if args.wait:
        input("Press Enter to terminate QEMU ...")
