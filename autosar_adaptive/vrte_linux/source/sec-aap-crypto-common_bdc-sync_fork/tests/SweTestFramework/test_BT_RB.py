from asyncio.log import logger
import unittest
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path
import os


class Crypto_BT_RB(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"

    def executeAndAssert(self, cmd):
        assert (
            self.machine_client is not None
        ), "self.machine_client needs to be initialized before calling executeAndAssert"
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
            args=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin"],
            env={
                "LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib",
                "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
        )
        self.machine_client.create_daemon(crypto_appconfig)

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
        self.machine_client.start_all_daemons()

    def tearDown(self):
        print("tearDown()")
        self.machine_client.kill_all_daemons()
        self.machine_client.close()
        for info in self.logs:
            logger.info(info)

    def test_BT_RB(self):
        # launch QT app
        xml_report_path = "/opt/vrte/share/bt_rb_report.xml"
        cmd = (
            "(export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib "
        )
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
        stdout, stderr, ret = self.machine_client.execute(cmd)

        # Evaluate test results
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

        assert test_passed, "Test execution failed"
