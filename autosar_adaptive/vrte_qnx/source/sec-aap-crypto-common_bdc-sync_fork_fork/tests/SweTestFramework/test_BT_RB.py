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


class Crypto_BT_RB(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    process_identifier = "PROCESSIDENTIFIER=CryptoQTProcess"

    def executeAndAssert(self, cmd):
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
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

        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin"],
            environment_variables={
                "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib",
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        self.crypto_daemon_process = Process(self.ssh_client, crypto_daemon_config)

        # Copy flatbuffer file
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/etc")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/flatcfgdata/crypto__prp_class1_SWCL_flatcfg.bin /opt/vrte/crypto_daemon/etc"
        )

        # Copy the persistent keys
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/per/type2/")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/PersistentKeysRbQT/* /opt/vrte/crypto_daemon/per/type2/"
        )

        # launch the crypto daemon
        self.crypto_daemon_process.start()

        time.sleep(1)  # wait for daemon to start

    def tearDown(self):
        print("tearDown()")
        self.crypto_daemon_process.stop()
        self.ssh_client.close()
        for info in self.logs:
            logger.info(info)

    def test_BT_RB(self):
        # launch QT app
        xml_report_path = "/opt/vrte/share/bt_rb_report.xml"
        cmd = f"(export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib && export {self.process_identifier} "
        cmd += "&& cd /opt/vrte/_bin/share/test/bin && ./crypto_qtapp "
        cmd += f"--gtest_output=xml:{xml_report_path} "
        cmd += "--gtest_filter=Cmac.*"
        cmd += ":CrypMessageAuthCode.*"
        cmd += ":CrypHashFunction.*"
        cmd += ":CrypSignerVerifier.*"
        cmd += ":CrypAuthCipher.*"
        cmd += ":CrypBlockCipher.*"
        cmd += ":CrypStreamCipher.*"
        cmd += ":CrypRandomGenerator.*"
        cmd += ":CrypKeyDerivationFunction.*"
        cmd += ":CrypCryptoProvider.*"
        cmd += ":KeyStorageProvider.*"
        cmd += ":X509*.*"
        cmd += ")"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

        for line in stdout_lines:
            self.logs.append(line)

        for line in stderr_lines:
            self.logs.append(line)

        # Evaluate test results
        test_passed = exit_code == 0

        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd()
            remote_path = Path(
                os.path.dirname(xml_report_path)
            )  # Convert the remote path to a Path object
            local_path = local_report_path / "BTReports"
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_path, file_name)

        assert test_passed, "Test execution failed"
