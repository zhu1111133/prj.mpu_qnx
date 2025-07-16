from asyncio.log import logger
import unittest
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process import Process
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path
import os
import time

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    report_suffix = "flatcfg"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"
    process_identifier = "PROCESSIDENTIFIER=CryptoQTProcess"

    def executeAndAssert(self, cmd):
        assert self.ssh_client is not None, "self.ssh_client not initialized"
        exit_code, _, _ = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd

    def setUp(self):
        self.logs = []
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

        crypto_process_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin"],
            environment_variables={
                "LD_LIBRARY_PATH": self.ld_library_path,
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )

        self.crypto_process = Process(self.ssh_client, crypto_process_config)

        # Copy flatbuffer file
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/etc")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/flatcfgdata/crypto__prp_class1_SWCL_flatcfg.bin /opt/vrte/crypto_daemon/etc"
        )

        # Start the crypto daemon process
        self.crypto_process.start()

        time.sleep(5)  # wait for daemon to start

    def tearDown(self):
        print("tearDown()")
        self.crypto_process.stop()
        self.ssh_client.close()
        for line in self.logs:
            logger.info(line)

    def run_test(self, test_binary):
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/opt/vrte/share/{test_binary}_{self.report_suffix}.xml"

        cmd = f"export {ld_path} && export {self.process_identifier} && cd {bin_path} && ./{test_binary} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

        for line in stdout_lines:
            self.logs.append(line)

        for line in stderr_lines:
            self.logs.append(line)
        test_passed = exit_code == 0

        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd()
            remote_path = Path(
                os.path.dirname(xml_report_path)
            )  # Convert the remote path to a Path object
            local_path = local_report_path / "BTReports"
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_path, file_name)

        return test_passed

    def testX509Certificate(self):
        assert self.run_test("qt_X509Certificate"), "Test execution failed"

    def testX509DN(self):
        assert self.run_test("qt_X509DN"), "Test execution failed"

    def testQtX509ImportFindAPIs(self):
        assert self.run_test("qt_X509ImportFindAPIs"), "Test execution failed"

    def testQtX509LoadAPIs(self):
        assert self.run_test("qt_X509LoadAPIs"), "Test execution failed"

    def testQtX509DnAPIs(self):
        assert self.run_test("qt_X509DnAPIs"), "Test execution failed"

    def testQtX509Parse(self):
        assert self.run_test("qt_X509Parse"), "Test execution failed"

    def testQtX509Verify(self):
        assert self.run_test("qt_X509Verify"), "Test execution failed"

    def testQtX509PublicKeyInfo(self):
        assert self.run_test("qt_X509PublicKeyInfo"), "Test execution failed"
