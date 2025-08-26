import unittest
import logging
import paramiko
import os
import shutil

from asyncio.log import logger

from pytatoo.machine_client import MachineClient
from pytatoo import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path

class SecOC_UT(unittest.TestCase):
    logger = logging.getLogger(__name__)
    fs_extra_path = "/opt/vrte/_bin"

    def executeAndAssert(self, cmd):
        assert ret == 0, cmd

    def setUp(self):
        print("setUp()")

    def tearDown(self):
        print("tearDown()")


    def test_SecOC_UT(self):
        # create log files dir from scratch
        ut_dir = Path.cwd()
        ut_logs_dir = ut_dir/"logs"
        ut_reports_dir = ut_dir/"UTReports"
        if ut_logs_dir.exists():
            shutil.rmtree(ut_logs_dir)
        ut_logs_dir.mkdir()

        # create report files dir from scratch
        if ut_reports_dir.exists():
            shutil.rmtree(ut_reports_dir)
        ut_reports_dir.mkdir()

        # Execute UTs
        logger.info("\n=> Execute UTs")
        result = os.system("sshpass -p 'root' ssh -o StrictHostKeyChecking=no -p 2210 root@localhost \"(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)\"")
        logger.info('ssh run_all_ut_batches.sh returned value: %d ', result)

        # Collect intermediate files from target
        result1 = os.system("sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.xml UTReports")
        logger.info('scp *.xml returned value: %d ', result1)
        result2 = os.system("sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.txt UTReports")
        logger.info('scp *.txt returned value: %d ', result2)


        # do not end with sys.exit(1) in error case here because otherwise the logfiles will not be copied
        if((result != 0) or (result1 != 0) or (result2 != 0)):
            logger.error("ERROR in ut_run.py")
            assert False


