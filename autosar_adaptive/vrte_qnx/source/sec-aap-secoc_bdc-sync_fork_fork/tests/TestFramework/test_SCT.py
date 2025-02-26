from asyncio.log import logger
import unittest
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.variants import Variants
import os
from pathlib import Path

from pytatoo import (
    ConnectionDetailsFactory,
)


class Crypto_SCT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

    def executeAndAssert(self, cmd):
        # Assert that the SSH client is initialized before executing a command
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd  # Assert that the command executed successfully

    def setUp(self):
        self.logs = []
        self.additional_info = []
        self.additional_error = []
        print("setUp()")

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname('localhost') \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()

        self.connection_details = connection_details

        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect()  # Connect to the SSH client

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close()  # Close the SSH client connection
        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)

    def run_test(self, test_component):
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/"

        xml_report_path = f"/opt/vrte/share/{test_component}.xml"

        cmd = f"export {ld_path} && cd {bin_path} && ./{test_component} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        test_passed = exit_code == 0
        for line in stdout:
            self.logs.append(line)
        for line in stderr:
            self.logs.append(line)

        with FsRemoteScp(self.connection_details) as myssh:
            # Convert the remote path to a Path object
            remote_path = Path(os.path.dirname(xml_report_path))
            local_report_path = Path.cwd()/'_test_reports'/'ct_reports'
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_report_path, file_name)

        return test_passed

    def test_SecOC_SCT(self):
        assert self.run_test("SecOC_SCT"), "Test execution failed"
