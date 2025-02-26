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
    report_suffix = "seccfg"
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
            src_path="",
            tgt_path="/opt/vrte/_bin/crypto_daemon",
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

        for line in self.logs:
            logger.info(line)

    def run_test(self, test_binary: str) -> bool:
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/opt/vrte/share/{test_binary}_{self.report_suffix}.xml"

        cmd = f"export {ld_path} && cd {bin_path} && ./{test_binary} --gtest_output=xml:{xml_report_path}"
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

    def testQtUcmTrigger(self):
        assert self.run_test("qt_UcmTriggerReceiver"), "Test execution  failed"

    def check_stdout_for_termination(self, line):
        print("###", line)
        if hasattr(self, "terminate_called"):
            return
        if "Terminate called during daemon exit" in line:
            self.terminate_called = True

    def test_Qt2_UcmTerminate(self):
        # Terminate the Daemon created from Startup
        self.ssh_client.close()  # Close the SSH client connection
        # Create a new ssh client, without the daemon from the setup
        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect()  # Connect to the SSH client

        # Create a new Daemon instance and attach the callback for stdout logger
        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "seccfg", "-c", "/opt/vrte/_bin/share/test/bin/"],
            environment_variables={
                "LD_LIBRARY_PATH": self.ld_library_path,
            },
        )

        # Create an instance of the Process class with the SSH client and the configuration
        # for the crypto daemon process
        self.crypto_daemon_process = Process(
            self.ssh_client,
            crypto_daemon_config,
            stdout_callback=lambda line: self.check_stdout_for_termination(line),
        )
        # Start the crypto daemon process
        self.crypto_daemon_process.start()

        self.ssh_client.close()  # Close the SSH client connection

        # Verify, that stdout had printed the proper line
        assert (
            hasattr(self, "terminate_called") and self.terminate_called
        ), "Test execution log doesn't contain test details"
