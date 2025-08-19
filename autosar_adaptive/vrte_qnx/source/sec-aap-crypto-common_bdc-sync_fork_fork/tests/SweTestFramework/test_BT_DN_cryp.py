from asyncio.log import logger
import unittest
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process import Process
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path
import os
import json
import validators.rsa_kem
import time

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    report_suffix = "seccfg"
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
        for line in self.logs:
            logger.info(line)

    def run_test(self, test_binary: str) -> bool:
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/opt/vrte/share/{test_binary}_{self.report_suffix}.xml"

        cmd = f"export {ld_path} && export {self.process_identifier} && cd {bin_path} && ./{test_binary} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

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

        return test_passed

    def testQtSigner(self):
        assert self.run_test("qt_Signer"), "Test execution failed"

    def testQtRandomGenerator(self):
        assert self.run_test("qt_RandomGenerator"), "Test execution failed"

    def testQtMac(self):
        assert self.run_test("qt_Mac"), "Test execution failed"

    def testQtVerifier(self):
        assert self.run_test("qt_Verifier"), "Test execution failed"

    def testQtHash(self):
        assert self.run_test("qt_Hash"), "Test execution failed"

    def testQtSymmetricBlockCipher(self):
        assert self.run_test("qt_SymmetricBlockCipher"), "Test execution failed"

    def testQtStreamCipher(self):
        assert self.run_test("qt_StreamCipher"), "Test execution failed"

    def testQtCryptoProvider(self):
        assert self.run_test("qt_CryptoProvider"), "Test execution failed"

    def testQtKeyEncapsulator(self):
        assert self.run_test("qt_KeyEncapsulator"), "Test execution failed"

        json_data = None
        for line in self.logs:
            if line.startswith("validate-KeyEncapsulator.QT_4:"):
                start = line.find(":") + 1
                json_data = line[start:]
                break

        assert json_data is not None, "Test execution log doesn't contain test details"

        data = json.loads(json_data)

        result = validators.rsa_kem.decapsulate(
            bytes.fromhex(data["inputs"]["private_key"]),
            bytes.fromhex(data["inputs"]["encrypted_keying_data"]),
            bytes.fromhex(data["inputs"]["kdf_salt"]),
            data["inputs"]["kdf_iter"],
            data["inputs"]["kdf_key_len"],
            data["inputs"]["kdf_hash_fn"],
        )

        assert result == bytes.fromhex(data["expected"]), "Validation failed"

    def testQtSymmetricKeyWrapper(self):
        assert self.run_test("qt_SymmetricKeyWrapper"), "Test execution failed"

    def testQtDecapsulator(self):
        assert self.run_test("qt_KeyDecapsulator"), "Test execution  failed"

    def testQtAuthCipher(self):
        assert self.run_test("qt_AuthCipher"), "Test execution  failed"

    def testQtKeyAgreement(self):
        assert self.run_test("qt_KeyAgreement"), "Test execution  failed"

    def testQtKeyDerivationFunction(self):
        assert self.run_test("qt_KeyDerivationFunction"), "Test execution  failed"

    def testQtAllowedUsageFlags(self):
        assert self.run_test("qt_AllowedUsageFlags"), "Test execution  failed"

    def testQtEncryptorPublic(self):
        assert self.run_test("qt_EncryptorPublic"), "Test execution  failed"

    def testQtDecryptorPrivate(self):
        assert self.run_test("qt_Decryptor"), "Test execution  failed"

    def testQtCryptoObjectUid(self):
        assert self.run_test("qt_CryptoObjectUid"), "Test execution  failed"

    def testQtFcInit(self):
        assert self.run_test("qt_FcInit"), "Test execution  failed"

    def testQtCryptoObject(self):
        assert self.run_test("qt_CryptoObject"), "Test execution  failed"
