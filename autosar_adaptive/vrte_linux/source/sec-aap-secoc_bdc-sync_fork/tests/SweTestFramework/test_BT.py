import unittest
from asyncio.log import logger
from pytatoo.machine_config import MachineConfig
from pytatoo.machine_client import MachineClient
from pytatoo import AppConfig
from pytatoo import FileInterfaceSsh
from pathlib import Path

class SecOC_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"

    def executeAndAssert(self, cmd):
        assert self.machine_client is not None, "self.machine_client needs to be initialized before calling executeAndAssert"
        _, _, ret = self.machine_client.execute(cmd)
        assert ret == 0, cmd

    def setUp(self):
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

        test_objects_path = self.fs_extra_path + "/share/test/testObjects"
        crypto_daemon_path = "/opt/vrte/crypto_daemon"

        # Copy flatbuffer file
        target_config_path = f"{crypto_daemon_path}/etc"
        self.executeAndAssert(f"mkdir -p {target_config_path}")
        self.executeAndAssert(f"cp {test_objects_path}/config/crypto__prp_class1_SWCL_flatcfg.bin {target_config_path}")

        # Copy the persistent keys
        target_key_path = f"{crypto_daemon_path}/per/type2/"
        self.executeAndAssert(f"mkdir -p {target_key_path}")
        self.executeAndAssert(f"cp -p {test_objects_path}/keyfiles/* {target_key_path}")

        crypto_daemonconfig = AppConfig(
            src_path="",
            tgt_path=crypto_daemon_path,
            exe_path=f"{crypto_daemon_path}/bin/crypto_daemon",
            name="Crypto Daemon",
            args=["-k", "ecucfg"],
            env={"LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/lib"},
        )
        self.machine_client.create_daemon(crypto_daemonconfig)
        self.machine_client.start_all_daemons()

    def tearDown(self):
        print("tearDown()")
        self.machine_client.kill_all_daemons()
        self.machine_client.close()

        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)            

    def run_test(self, test_suite):
        xml_report_filename = f"{test_suite}.xml"
        xml_report_path = "/opt/vrte/share/"

        # launch QT app
        cmd = "(export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib && "
        cmd += "export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/sec-aap-secoc/etc/ecu-cfg && "
        cmd += f"{self.fs_extra_path}/share/test/bin/qt_localReporter "
        cmd += f"--gtest_filter={test_suite}.* "
        cmd += f"--gtest_output=xml:{xml_report_path + xml_report_filename}"
        cmd += ")"
        stdout, stderr, ret = self.machine_client.execute(cmd)

        # Evaluate test results
        test_passed = ret == 0
        for line in stdout:
            if "[  FAILED  ]" in line:
                self.additional_error.append(line)
            if "[  PASSED  ]" in line:
                self.additional_info.append(line)

        # Upload results
        with FileInterfaceSsh(self.machine_config) as myssh:
            local_report_path = Path.cwd()
            # In case, no xml report was created (e.g. crash), we get some trouble durig the download
            # With this filter approach, it looks better
            myssh.download(xml_report_path, local_report_path/'SWEReports', xml_report_filename)

        return test_passed

    def test_SecOC_Authenticate(self):
        assert self.run_test("SecOC_Authenticate"), "Test execution failed"

    def test_SecOC_Verify(self):
        assert self.run_test("SecOC_Verify"), "Test execution failed"

    def test_SecOC_CompleteFlow(self):
        assert self.run_test("SecOC_CompleteFlow"), "Test execution failed"