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
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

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

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close()
        for line in self.logs:
            logger.info(line)

    def run_test(self, exe, proc, config_dir):
        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "seccfg", "-c", f"{config_dir}"],
            environment_variables={
                "LD_LIBRARY_PATH": self.ld_library_path,
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        crypto_daemon = Process(self.ssh_client, crypto_daemon_config)

        # Start the crypto daemon process
        crypto_daemon.start()
        time.sleep(1)  # wait for daemon to start

        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/opt/vrte/share/{exe}.xml"

        cmd = f"export {ld_path} && export PROCESSIDENTIFIER={proc} && cd {bin_path} && ./{exe} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        # stop daemon
        crypto_daemon.stop()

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

    def testQtSeccfgConfigurationAraCom(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_AraCom",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/",
        ), "Test execution  failed"

    def testQtSeccfgConfigurationKeyManager(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_KeyManager",
            proc="KeyManagerProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/",
        ), "Test execution  failed"

    def testQtSeccfgConfigurationExampleAppProcess1(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_ExampleAppProcess1",
            proc="ExampleAppProcess1",
            config_dir="/opt/vrte/_bin/share/test/bin/",
        ), "Test execution  failed"

    def testQtSeccfgConfigurationExampleAppProcess2(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_ExampleAppProcess2",
            proc="ExampleAppProcess2",
            config_dir="/opt/vrte/_bin/share/test/bin/",
        ), "Test execution  failed"

    def testQtSeccfgConfigurationDefaultCryptoProvider(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_DefaultCryptoProvider",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/DefaultCryptoProvider",
        ), "Test execution failed"

    def testQtSeccfgConfigurationMissingCryptoProviderMappings(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_MissingCryptoProviderMappings",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/MissingCryptoProviderMappings",
        ), "Test execution failed"

    def testQtSeccfgConfigurationCorruptCryptoProviderMappings(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_CorruptCryptoProviderMappings",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/CorruptCryptoProviderMappings",
        ), "Test execution failed"

    def testQtSeccfgConfigurationMissingKeystore(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_MissingKeystore",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/MissingKeystore",
        ), "Test execution failed"

    def testQtSeccfgConfigurationMissingKeyslot(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_MissingKeyslot",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/MissingKeyslot",
        ), "Test execution failed"

    def testQtSeccfgConfigurationCorruptKeyslot(self):
        assert self.run_test(
            exe="qt_SeccfgConfiguration_CorruptKeyslot",
            proc="CryptoQTProcess",
            config_dir="/opt/vrte/_bin/share/test/bin/qt/SeccfgConfiguration/CorruptKeyslot",
        ), "Test execution failed"
