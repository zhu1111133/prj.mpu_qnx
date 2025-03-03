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
        bin_path = "/opt/vrte/_bin/share/test/bin/"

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

    def test_SecOC_SCT(self):
        assert self.run_test("SecOC_SCT"), "Test execution failed"

