import unittest
import os
import shutil
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from asyncio.log import logger
from pathlib import Path
from pytatoo.util import Util


class Crypto_UT(unittest.TestCase):
    def executeAndAssert(self, cmd):
        assert (
            self.machine_client is not None
        ), "self.machine_client needs to be initialized before calling executeAndAssert"
        _, _, ret = self.machine_client.execute(cmd)
        assert ret == 0, cmd

    def setUp(self):
        self.additional_info = []
        self.additional_error = []
        print("setUp()")

        machine_configuration = {
            "name": "qemu",
            "ip": "127.0.0.1",
            "port": 2210,
            "username": "root",
            "password": "root",
        }
        self.machine_config = MachineConfig(machine_configuration)
        self.machine_client = MachineClient(self.machine_config)

        # Copy flatbuffer file
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/VRTE_UT/crypto__prp_class1_SWCL_flatcfg.bin /opt/vrte/share/test/ut"
        )

    def tearDown(self):
        print("tearDown()")
        self.machine_client.close()

        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)

    def test_UT(self):
        ut_dir = Path.cwd()
        ut_logs_dir = ut_dir / "logs"
        ut_reports_dir = ut_dir / "UTReports"
        Util.create_directory(ut_logs_dir)

        # create report files dir from scratch

        Util.create_directory(ut_reports_dir)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(ut_dir / "qemu-disk.qcow2", ut_dir / "qemu-disk-ut-tmp.qcow2")

        # Execute UTs
        logger.info("\n=> Execute UTs")
        cmd = "(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)"
        stdout, stderr, ret = self.machine_client.execute(cmd)

        # Evaluate test results
        test_execution_passed = ret == 0
                # Evaluate test results
        test_passed = ret == 0
        for line in stdout:
            if "[  FAILED  ]" in line:
                self.additional_error.append(line)
            if "[  PASSED  ]" in line:
                self.additional_info.append(line)
                
        # Collect intermediate files from target
        
        stdout, stderr, ret = self.machine_client.execute(cmd)
        result1 = os.system(
            "sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.xml UTReports"
        )
        logger.info("scp *.xml returned value: %d ", result1)
        result2 = os.system(
            "sshpass -p 'root' scp -q -o StrictHostKeyChecking=no -P 2210 root@localhost:/opt/vrte/share/test/ut/*.txt UTReports"
        )
        logger.info("scp *.txt returned value: %d ", result2)

        # do not end with sys.exit(1) in error case here because otherwise the logfiles will not be copied
        if (not test_execution_passed) or (result1 != 0) or (result2 != 0):
            logger.error("ERROR in ut_run.py")
            assert False
