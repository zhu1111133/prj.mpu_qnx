from asyncio.log import logger
import unittest
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo import FileInterfaceSsh
import os
from pathlib import Path


class Crypto_SCT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

    def executeAndAssert(self, cmd):
        assert (
            self.machine_client is not None
        ), "self.machine_client needs to be initialized before calling executeAndAssert"
        _, _, ret = self.machine_client.execute(cmd)
        assert ret == 0, cmd

    def setUp(self):
        self.logs = []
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

        # Copy the persistent keys
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/per/type2/")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/sct/per/*  /opt/vrte/crypto_daemon/per/type2/"
        )

    def tearDown(self):
        print("tearDown()")
        self.machine_client.kill_all_daemons()
        self.machine_client.close()
        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)

    def run_test(self, test_component):
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/sct"

        xml_report_path = f"/opt/vrte/share/{test_component}.xml"

        cmd = f"export {ld_path} && cd {bin_path} && ./{test_component} --gtest_output=xml:{xml_report_path}"
        print("cmd:", cmd)
        stdout, stderr, ret = self.machine_client.execute(cmd)

        test_passed = ret == 0
        for line in stdout:
            self.logs.append(line)
        for line in stderr:
            self.logs.append(line)

        # Upload results
        with FileInterfaceSsh(self.machine_config) as myssh:
            local_report_path = Path.cwd()
            myssh.download(
                os.path.dirname(xml_report_path),
                local_report_path / "SWEReports",
                os.path.basename(xml_report_path),
            )

        return test_passed

    def testSctIpc(self):
        assert self.run_test("sct_Ipc"), "Test execution failed"

    def testSctFlatCfg(self):
        assert self.run_test("sct_FlatCfg"), "Test execution failed"

    def testSctBlockCipher(self):
        assert self.run_test("sct_BlockCipher"), "Test execution failed"

    def testSctCryptoObject(self):
        assert self.run_test("sct_CryptoObject"), "Test execution failed"

    def testSctCryptoProvider(self):
        assert self.run_test("sct_CryptoProvider"), "Test execution failed"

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
