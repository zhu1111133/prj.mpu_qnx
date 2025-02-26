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


class Crypto_BT_DN(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"
    process_identifier = "PROCESSIDENTIFIER=CryptoQTProcess"

    def executeAndAssert(self, cmd):
        # Assert that the SSH client is initialized before executing a command
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd  # Assert that the command executed successfully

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
        self.ssh_client.connect()  # Connect to the SSH client

        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "seccfg", "-c", "/opt/vrte/_bin/share/test/bin/"],
            environment_variables={
                "LD_LIBRARY_PATH": self.ld_library_path,
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        # Create an instance of the Process class with the SSH client and the configuration
        # for the crypto daemon process
        self.crypto_daemon_process = Process(self.ssh_client, crypto_daemon_config)
        # Start the crypto daemon process
        self.crypto_daemon_process.start()

        time.sleep(1)  # wait for daemon to start

    def tearDown(self):
        print("tearDown()")
        self.crypto_daemon_process.stop()
        self.ssh_client.close()  # Close the SSH client connection

        for info in self.logs:
            logger.info(info)

    def test_BT_DN(self):
        # launch QT app
        xml_report_path = "/opt/vrte/share/bt_dn_report.xml"
        cmd = f"(export LD_LIBRARY_PATH={self.ld_library_path} && export {self.process_identifier} "
        cmd += "&& cd /opt/vrte/_bin/share/test/bin && ./crypto_qtapp "
        cmd += f"--gtest_output=xml:{xml_report_path} "
        cmd += "--gtest_filter=Cryp*"
        cmd += ")"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

        # Evaluate test results
        test_passed = exit_code == 0
        for line in stdout_lines:
            self.logs.append(line)
        for line in stderr_lines:
            self.logs.append(line)

        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd()
            remote_path = Path(
                os.path.dirname(xml_report_path)
            )  # Convert the remote path to a Path object
            local_path = local_report_path / "BTReports"
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_path, file_name)

        assert test_passed, "Test execution failed"
