# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

# execute the unit tests - script is located and executed in the "_ut" folder

import os
import argparse
import sys
import logging
import shutil
from pathlib import Path
from pytatoo.target import QemuCtrl
from pytatoo.variants import Variants
from pytatoo import RunUnitTest
from pytatoo.test import PytestRunner
from test_utils.core_dump_utils import print_core_dumps, CORE_DUMPS_PATH

ut_dir = Path.cwd()
ut_logs_dir = ut_dir/"logs"
ut_reports_dir = ut_dir/"UTReports"

def specify_variant_store(store_path: str) -> None:
    """Add the variant store to the program arguments if not already present."""
    if "-s" not in sys.argv and "--variant-store" not in sys.argv:
        sys.argv.insert(1, "--variant-store")
        sys.argv.insert(2, store_path)

class SomeipRunUnitTests(RunUnitTest):
    def execute(self):
        try:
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

            # load variants
            tar_gz_path = ut_dir/'variant-store.tar.gz'
            variant_management : Variants = Variants()
            variant_management.load_from_store(store_tar_gz_path = tar_gz_path)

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
            result3 = os.system(f"sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:{CORE_DUMPS_PATH}/*.core UTReports")
            print('scp *.core returned value:', result3) # it is OK if scp failed in this case.

            # do not end with sys.exit(1) in error case here because otherwise the logfiles will not be copied
            if (result != 0) or (result1 != 0) or (result2 != 0):
                raise Exception("ERROR in ut_run.py")
        except Exception as e:
            logging.Logger.error(f'An error occurred when running the UTs: {e}')
        print_core_dumps('UTReports', 'Unit')
        
        if self.arguments.get_argument('wait'):
             print('SSH connections allowed... Press CTRL-C to stop process')
             while True: pass

    def custom_arguments(self):
        self.arguments.add_argument("w", "wait", help="wait for key press before terminating QEMU", type=bool, default=False)
        self.arguments.add_argument("b", "skipbatches", help="choose if you want to skip the run for all batches or not", type=bool, default=False)


if __name__ == '__main__':

    logging.basicConfig(level=logging.INFO, format='%(asctime)s [%(levelname)-5s] %(name)s %(message)s')

    specify_variant_store(f'{ut_dir}/variant-store.tar.gz')

    UTClass = SomeipRunUnitTests()

    if not UTClass.arguments.get_argument('skipbatches'):
        UTClass.ara_dev_execute()
