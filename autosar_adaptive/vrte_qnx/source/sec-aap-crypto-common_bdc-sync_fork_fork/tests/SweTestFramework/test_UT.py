import unittest
import os
import shutil
from pytatoo.ssh.ssh_client import SshClient
from asyncio.log import logger
from pathlib import Path
from pytatoo.fs.fs_local import FsLocal

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_UT(unittest.TestCase):
    def executeAndAssert(self, cmd):
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
        exit_code, _, _ = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd

    def setUp(self):
        self.additional_info = []
        self.additional_error = []
        print("setUp()")

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = (
            ConnectionDetailsFactory()
            .with_name("qemu")
            .with_hostname("localhost")
            .with_port(2210)
            .with_credentials_from_variants()
            .build()
        )

        self.connection_details = connection_details

        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect()

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close()

        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)

    def test_UT(self):
        ut_dir = Path.cwd()
        ut_logs_dir = ut_dir / "logs"
        ut_reports_dir = ut_dir / "UTReports"
        FsLocal.create_directory(ut_logs_dir)

        # create report files dir from scratch

        FsLocal.create_directory(ut_reports_dir)

        # copy over the qcow2 image, that the original qcow2 stays unchanged
        shutil.copy(ut_dir / "qemu-disk.qcow2", ut_dir / "qemu-disk-ut-tmp.qcow2")

        # Execute UTs
        logger.info("\n=> Execute UTs")
        cmd = "(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()

        # Evaluate test results
        test_execution_passed = exit_code == 0
        logger.info("scp *.txt returned value: %d", exit_code)
        for line in stdout_lines:
            if "[  FAILED  ]" in line:
                self.additional_error.append(line)
            if "[  PASSED  ]" in line:
                self.additional_info.append(line)

        # Collect intermediate files from target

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
