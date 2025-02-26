from asyncio.log import logger
import unittest
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path
import os
import json
import validators.rsa_kem


class Crypto_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    report_suffix = "seccfg"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

    def executeAndAssert(self, cmd):
        assert self.machine_client is not None, "self.machine_client nnot initialized"
        _, _, ret = self.machine_client.execute(cmd)
        assert ret == 0, cmd

    def setUp(self):
        self.logs = []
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

        crypto_appconfig = AppConfig(
            src_path="",
            tgt_path="/opt/vrte/_bin/crypto_daemon",
            exe_path="/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon",
            name="Crypto Daemon",
            args=["-k", "seccfg", "-c", "/opt/vrte/_bin/share/test/bin/"],
            env={
                "LD_LIBRARY_PATH": self.ld_library_path,
            },
        )
        self.machine_client.create_daemon(crypto_appconfig)

        # launch the crypto daemon
        self.machine_client.start_all_daemons()

    def tearDown(self):
        print("tearDown()")
        self.machine_client.kill_all_daemons()
        self.machine_client.close()
        for line in self.logs:
            logger.info(line)

    def run_test(self, test_binary):
        ld_path = f"LD_LIBRARY_PATH={self.ld_library_path}"
        bin_path = "/opt/vrte/_bin/share/test/bin/qt"

        xml_report_path = f"/opt/vrte/share/{test_binary}_{self.report_suffix}.xml"

        cmd = f"export {ld_path} && cd {bin_path} && ./{test_binary} --gtest_output=xml:{xml_report_path}"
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
