from asyncio.log import logger
import unittest
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo.app_config import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path
import os


class Crypto_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"
    report_suffix = "ecucfg"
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

        # Copy flatbuffer file
        self.executeAndAssert("mkdir -p /opt/vrte/crypto_daemon/etc")
        self.executeAndAssert(
            "cp /opt/vrte/_bin/share/test/bin/flatcfgdata/crypto__prp_class1_SWCL_flatcfg.bin /opt/vrte/crypto_daemon/etc"
        )

        crypto_appconfig = AppConfig(
            src_path="",
            tgt_path="/opt/vrte/_bin/crypto_daemon",
            exe_path="/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon",
            name="Crypto Daemon",
            args=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin/"],
            env={
                "LD_LIBRARY_PATH": self.ld_library_path,
            },
        )
        self.machine_client.create_daemon(crypto_appconfig)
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
        self.machine_client.kill_all_daemons()
        # Create a new machine client, without the daemon from the setup
        self.machine_client = MachineClient(self.machine_config)

        # Create a new Daemon instance and attach the callback for stdout logger
        crypto_appconfig = AppConfig(
            src_path="",
            tgt_path="/opt/vrte/_bin/crypto_daemon",
            exe_path="/opt/vrte/_bin/crypto_daemon/bin/crypto_daemon",
            name="Crypto Daemon",
            args=["-k", "ecucfg", "-c", "/opt/vrte/_bin/share/test/bin/"],
            env={
                "LD_LIBRARY_PATH": self.ld_library_path,
            },
        )
        self.machine_client.create_daemon(
            crypto_appconfig,
            stdout_callback=lambda line: self.check_stdout_for_termination(line),
        )
        self.machine_client.start_all_daemons()
        self.machine_client.kill_all_daemons()

        # Verify, that stdout had printed the proper line
        assert (
            hasattr(self, "terminate_called") and self.terminate_called
        ), "Test execution log doesn't contain test details"
