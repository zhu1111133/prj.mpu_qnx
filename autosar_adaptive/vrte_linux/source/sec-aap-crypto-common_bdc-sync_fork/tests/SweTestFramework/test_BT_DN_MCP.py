from asyncio.log import logger
import unittest
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path
import os


class Crypto_BT_DN(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"

    def executeAndAssert(self, cmd):
        assert self.machine_client is not None, "self.machine_client not initialized"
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
            args=["-k", "seccfg", "-c", "/opt/vrte/_bin/share/test/bin/cp_map_arxml"],
            env={
                "LD_LIBRARY_PATH": self.ld_library_path,
            },
        )
        self.machine_client.create_daemon(crypto_appconfig)

        # Copy keystore to same path as crypto provider mappings file
        self.executeAndAssert(
            "cp -r /opt/vrte/_bin/share/test/bin/keystore /opt/vrte/_bin/share/test/bin/cp_map_arxml/"
        )

        # launch the crypto daemon
        self.machine_client.start_all_daemons()

    def tearDown(self):
        print("tearDown()")
        self.machine_client.kill_all_daemons()
        self.machine_client.close()
        for info in self.logs:
            logger.info(info)

    def test_BT_DN(self):
        # launch QT app
        xml_report_path = "/opt/vrte/share/bt_dn_report.xml"
        cmd = f"(export LD_LIBRARY_PATH={self.ld_library_path} "
        cmd += "&& cd /opt/vrte/_bin/share/test/bin && ./crypto_qtapp "
        cmd += f"--gtest_output=xml:{xml_report_path} "
        cmd += "--gtest_filter=MultiCyptoProvider.SmokeTest"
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
