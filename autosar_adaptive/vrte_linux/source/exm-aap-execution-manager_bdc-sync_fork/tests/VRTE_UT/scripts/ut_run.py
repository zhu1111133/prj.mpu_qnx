#
# Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
#

# execute the unit tests - script is located and executed in the "_ut" folder

import os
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

    # restore variant data
    variant_management: VariantManagement = VariantManagement.from_store()

    # target info not used here, added for demo purposes
    target_info = variant_management.variant_data.target_info

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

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

    # Execute UTs
    print("\n=> Execute UTs")
    result = os.system("sshpass -p 'root' ssh -o StrictHostKeyChecking=no -p 2210 root@localhost \"(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)\"")
    print('ssh run_all_ut_batches.sh returned value:', result)

    # Collect intermediate files from target
    result1 = os.system("sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.xml UTReports")
    print('scp *.xml returned value:', result1)
    result2 = os.system("sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.txt UTReports")
    print('scp *.txt returned value:', result2)
    # Collect potential core files from target
    result3 = os.system("sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/*.core UTReports")
    print('scp *.core returned value:', result3) # it is OK if scp failed in this case.

    # do not end with sys.exit(1) in error case here because otherwise the logfiles will not be copied
    if((result != 0) or (result1 != 0) or (result2 != 0)):
       print("ERROR in ut_run.py")

    if args.wait:
        input("Press Enter to terminate QEMU ...")
