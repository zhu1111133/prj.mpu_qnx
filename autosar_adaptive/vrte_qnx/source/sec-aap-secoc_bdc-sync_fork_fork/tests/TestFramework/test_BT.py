import unittest
from asyncio.log import logger
from pytatoo.target.connection_details import ConnectionDetails
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process import Process
from pytatoo.fs.fs_remote_scp import FsRemoteScp
from pytatoo.variants import Variants
from pathlib import Path
import os

from pytatoo import (
    ConnectionDetails,
    ConnectionDetailsFactory,
)


class SecOC_BT(unittest.TestCase):
    fs_extra_path = "/opt/vrte/_bin"

    def executeAndAssert(self, cmd):
        # Assert that the SSH client is initialized before executing a command
        assert (
            self.ssh_client is not None
        ), "self.ssh_client needs to be initialized before calling executeAndAssert"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)
        assert exit_code == 0, cmd  # Assert that the command executed successfully

    def setUp(self):
        self.logs = []
        self.additional_info = []
        self.additional_error = []
        print("setUp()")

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

        # Define connection details using the pytatoo framework.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname('localhost') \
            .with_port(2210) \
            .with_credentials_from_variants() \
            .build()

        self.connection_details = connection_details

        self.ssh_client = SshClient(self.connection_details)
        self.ssh_client.connect()  # Connect to the SSH client

        test_objects_path = self.fs_extra_path + "/share/test/testObjects"
        crypto_daemon_path = "/opt/vrte/crypto_daemon"

        # Copy flatbuffer file
        target_config_path = f"{crypto_daemon_path}/etc"
        self.executeAndAssert(f"mkdir -p {target_config_path}")
        self.executeAndAssert(
            f"cp {test_objects_path}/config/crypto__prp_class1_SWCL_flatcfg.bin {target_config_path}"
        )

        # Copy the logger cfg file
        logger_config_path = "/opt/vrte/sec-aap-secoc/etc/ecu-cfg/"
        self.executeAndAssert(f"mkdir -p {logger_config_path}")
        self.executeAndAssert(
            f"cp {test_objects_path}/config/log_qtappprocess__QtAppSoftwareCluster_flatcfg.bin {logger_config_path}"
        )
        # Copy the persistent keys
        target_key_path = f"{crypto_daemon_path}/per/type2/"
        self.executeAndAssert(f"mkdir -p {target_key_path}")
        self.executeAndAssert(
            f"cp -p {test_objects_path}/keyfiles/* {target_key_path}")

        crypto_daemon_config = ProcessConfiguration(
            executable_path=Path(f"{crypto_daemon_path}/bin/crypto_daemon"),
            name="crypto_daemon",
            arguments=["-k", "ecucfg"],
            environment_variables={"LD_LIBRARY_PATH": "/opt/vrte/lib"}
        )
        # Create an instance of the Process class with the SSH client and the configuration
        # for the crypto daemon process
        crypto_daemon_process = Process(self.ssh_client, crypto_daemon_config)
        # Start the crypto daemon process
        crypto_daemon_process.start()
        # Store the process for later cleanup
        self.processes = [crypto_daemon_process]

    def tearDown(self):
        print("tearDown()")
        for process in self.processes:
            process.stop(force=True)  # Stop all running processes
        self.ssh_client.close()  # Close the SSH client connection

        for line in self.logs:
            logger.info(line)

        for info in self.additional_info:
            logger.info(info)
        for error in self.additional_error:
            logger.error(error)

    def run_test(self, test_suite: str) -> bool:
        xml_report_filename = f"{test_suite}.xml"
        xml_report_path = "/opt/vrte/share/"

        # launch QT app
        cmd = "(export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib && "
        cmd += (
            "export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/sec-aap-secoc/etc/ecu-cfg && "
        )
        cmd += f"{self.fs_extra_path}/share/test/bin/qt_localReporter "
        cmd += f"--gtest_filter={test_suite}.* "
        cmd += f"--gtest_output=xml:{xml_report_path + xml_report_filename}"
        cmd += ")"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(cmd)

        stdout_lines = stdout.splitlines()
        stderr_lines = stderr.splitlines()

        for line in stdout_lines:
            self.logs.append(line)

        for line in stderr_lines:
            self.logs.append(line)

        # Evaluate test results
        test_passed = exit_code == 0
        for line in stdout_lines:
            if "[  FAILED  ]" in line:
                self.additional_error.append(line)
            if "[  PASSED  ]" in line:
                self.additional_info.append(line)

        # Upload results
        with FsRemoteScp(self.connection_details) as myssh:
            # In case, no xml report was created (e.g. crash), we get some trouble durig the download
            # With this filter approach, it looks better
            # Convert the remote path to a Path object
            remote_path = Path(os.path.dirname(xml_report_path))
            local_report_path = Path.cwd()/'_test_reports'/'bt_reports'
            file_name = os.path.basename(xml_report_filename)

            myssh.download(
                remote_path,
                local_report_path,
                file_name)  # Download the XML report

        return test_passed

    def test_SecOC_Authenticate(self):
        assert self.run_test("SecOC_Authenticate"), "Test execution failed"

    def test_SecOC_Verify(self):
        assert self.run_test("SecOC_Verify"), "Test execution failed"

    def test_SecOC_CompleteFlow(self):
        assert self.run_test("SecOC_CompleteFlow"), "Test execution failed"
