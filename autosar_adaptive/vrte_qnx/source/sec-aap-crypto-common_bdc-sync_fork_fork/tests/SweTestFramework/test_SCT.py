from asyncio.log import logger
import unittest
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pathlib import Path
import os

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class Crypto_SCT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

    def executeAndAssert(self, cmd):
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
        exit_code, _, _ = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd

    def setUp(self):
        self.logs = []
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

        # Copy the persistent keys
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/per/type2/")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/sct/per/*  /opt/vrte/crypto_daemon/per/type2/"
        )

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close()
        for line in self.logs:
            logger.info(line)

    def run_test(self, test_component):
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        processidentifier = "PROCESSIDENTIFIER=CryptoCTProcess"
        ecucfg_path = (
            "ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/_bin/share/test/bin/flatcfgdata/"
        )
        bin_path = "/opt/vrte/_bin/share/test/bin/sct"

        xml_report_path = f"/opt/vrte/share/{test_component}.xml"

        cmd = f"export {ld_path} && export {ecucfg_path} && export {processidentifier} && cd {bin_path} && ./{test_component} --gtest_output=xml:{xml_report_path}"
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
            local_path = local_report_path / "CTReports"
            file_name = os.path.basename(xml_report_path)

            myssh.download(remote_path, local_path, file_name)

        return test_passed

    def testSctIpc(self):
        assert self.run_test("sct_Ipc"), "Test execution failed"

    def testSctIpcFailure(self):
        assert self.run_test("sct_IpcFailure"), "Test execution failed"

    def testSctIpcTimeout(self):
        assert self.run_test("sct_IpcTimeout"), "Test execution failed"

    def testSctFlatCfg(self):
        assert self.run_test("sct_FlatCfg"), "Test execution failed"

    def testSctBlockCipher(self):
        assert self.run_test("sct_BlockCipher"), "Test execution failed"

    def testSctCryptoObject(self):
        assert self.run_test("sct_CryptoObject"), "Test execution failed"

    def testSctCryptoProvider(self):
        assert self.run_test("sct_CryptoProvider"), "Test execution failed"

    def testSctCryptoProviderRegistry(self):
        assert self.run_test("sct_CryptoProviderRegistry"), "Test execution failed"

    def testSctEcuCfgKeyManagerConfig(self):
        assert self.run_test("sct_EcuCfgKeyManagerConfig"), "Test execution failed"

    def testSctEncryptorPublic(self):
        assert self.run_test("sct_EncryptorPublic"), "Test execution failed"

    def testSctDecryptorPrivate(self):
        assert self.run_test("sct_DecryptorPrivate"), "Test execution failed"

    def testSctHashFunc(self):
        assert self.run_test("sct_HashFunc"), "Test execution failed"

    def testSctAuthCipher(self):
        assert self.run_test("sct_AuthCipher"), "Test execution failed"

    def testSctKeyAgree(self):
        assert self.run_test("sct_KeyAgree"), "Test execution failed"

    def testSctKeyWrapper(self):
        assert self.run_test("sct_KeyWrapper"), "Test execution failed"

    def testSctKeyDerivFunc(self):
        assert self.run_test("sct_KeyDerivFunc"), "Test execution failed"

    def testSctKeyEncapsulator(self):
        assert self.run_test("sct_KeyEncapsulator"), "Test execution failed"

    def testSctMessageAuthnCode(self):
        assert self.run_test("sct_MessageAuthnCode"), "Test execution failed"

    def testSctKeyDecapsulator(self):
        assert self.run_test("sct_KeyDecapsulator"), "Test execution failed"

    def testSctRng(self):
        assert self.run_test("sct_Rng"), "Test execution failed"

    def testSctSigEncode(self):
        assert self.run_test("sct_SigEncode"), "Test execution failed"

    def testSctMsgRecovery(self):
        assert self.run_test("sct_MsgRecovery"), "Test execution failed"

    def testSctKeySlotHandler(self):
        assert self.run_test("sct_DaemonKeySlotHandler"), "Test execution failed"

    def testSctKeyStorageProvider(self):
        assert self.run_test("sct_DaemonKeyStorageProvider"), "Test execution failed"

    def testSctDaemonKSPHandler(self):
        assert self.run_test("sct_DaemonKSPHandler"), "Test execution failed"

    def testSctSigner(self):
        assert self.run_test("sct_Signer"), "Test execution failed"

    def testSctStreamCipher(self):
        assert self.run_test("sct_StreamCipher"), "Test execution failed"

    def testSctVerifier(self):
        assert self.run_test("sct_Verifier"), "Test execution failed"

    def testSctX509(self):
        assert self.run_test("sct_svc_x509"), "Test execution failed"
