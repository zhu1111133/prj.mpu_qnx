import unittest
import os
import shutil
from pytatoo import ConnectionDetails, ConnectionDetailsFactory
from pytatoo.target.process import Process
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process_state import ProcessState
from pytatoo.ssh.ssh_client import SshClient
from asyncio.log import logger
from pathlib import Path, PosixPath
from pytatoo.util import Util
from pytatoo.variants import Variants
from pytatoo import FsRemoteScp 

class IAM_UT(unittest.TestCase):
    ld_library_path = "$LD_LIBRARY_PATH:/opt/vrte/_bin/lib:/opt/vrte/lib"
    testFailedStatus = False
    def setUp(self):
        print("setUp()")

        # restore variant data
        variants: Variants = Variants()
        variants.load_from_store(store_tar_gz_path=Path("variant-store.tar.gz"))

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
        self.ssh_client.connect() #Connect to an SSH server

    def tearDown(self):
        print("tearDown()")
        self.ssh_client.close() # Close the SSH client connection

    def test_UT(self):

        # Execute UTs
        logger.info("\n=> Execute UTs")

        self.testFailedStatus = False
        self.iam_ut_config = ProcessConfiguration(
            executable_path=Path("/opt/vrte/share/test/run_all_ut_batches.sh"),
            name="test_ut",
            environment_variables={
                "LD_LIBRARY_PATH": self.ld_library_path,
                # "ECUCFG_ENV_VAR_ROOTFOLDER": "/opt/vrte/_bin/share/test/bin/flatcfgdata/",
            },
            arguments=["--gtest_color=yes"],
            monitor_process=False#process is not monitored, since process ends before pytatoo can read the PID
        )
        self.iam_ut_process = Process(self.ssh_client, self.iam_ut_config)
        self.iam_ut_process.append_stderr_callback(self.stderr_callback)
        self.iam_ut_process.append_stdout_callback(self.stdout_callback)
        self.iam_ut_process.append_state_callback(self.state_callback_failed)
        # launch the iam test_ut
        self.iam_ut_process.start()
        self.iam_ut_process.wait_for_termination()#wait for process to execute

        # Create UTReports Folder
        self.iam_ut_config = ProcessConfiguration(
            executable_path=PosixPath('/bin/mkdir'),
            arguments=['-p', '/opt/vrte/share/UTReports/'],
            name="mkdir_ut_reports",
            monitor_process=False
        )
        self.iam_ut_process = Process(self.ssh_client, self.iam_ut_config)
        self.iam_ut_process.append_stderr_callback(self.stderr_callback)
        self.iam_ut_process.append_state_callback(self.state_callback_failed)
        # launch the iam test_ut
        self.iam_ut_process.start()
        self.iam_ut_process.wait_for_termination()#wait for process to execute

        # Copy xml reports to UTReports Folder
        self.iam_ut_config = ProcessConfiguration(
            executable_path=PosixPath('/bin/cp'),
            arguments=['/opt/vrte/share/test/ut/*.xml', '/opt/vrte/share/UTReports/'],
            name="copy_ut_reports",
            monitor_process=False
        )
        self.iam_ut_process = Process(self.ssh_client, self.iam_ut_config)
        self.iam_ut_process.append_stderr_callback(self.stderr_callback)
        self.iam_ut_process.append_state_callback(self.state_callback_failed)
        # launch the iam test_ut
        self.iam_ut_process.start()
        self.iam_ut_process.wait_for_termination()#wait for process to execute

        # Copy txt reports to UTReports Folder
        self.iam_ut_config = ProcessConfiguration(
            executable_path=PosixPath('/bin/cp'),
            arguments=['/opt/vrte/share/test/ut/*.txt', '/opt/vrte/share/UTReports/'],
            name="copy_ut_txtreports",
            monitor_process=False
        )
        self.iam_ut_process = Process(self.ssh_client, self.iam_ut_config)
        self.iam_ut_process.append_stderr_callback(self.stderr_callback)
        self.iam_ut_process.append_state_callback(self.state_callback_failed)
        # launch the iam test_ut
        self.iam_ut_process.start()
        self.iam_ut_process.wait_for_termination()#wait for process to execute

        # Upload results
        xml_report_path = Path("/opt/vrte/share/UTReports/")
        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd().joinpath('_test_reports','ut_reports')
            myssh.download(xml_report_path, local_report_path, skip_last_folder=True)
                
        assert self.testFailedStatus == False, "Test execution failed"
    
    def stderr_callback(self, process: Process, line: str) -> None:
        logger.error("Stderr from : %s", line)
        self.testFailedStatus = True
    def stdout_callback(self, process: Process, line: str):
        # logger.info("Stdout from : %s", line)
        if 'FAILED' in line or 'ERROR' in line:
            #logger.error("FAILED => : %s", line)
            self.testFailedStatus = True
    def state_callback_failed(self, process: Process, state: ProcessState) -> None:
        if state == ProcessState.FAILED:
            self.testFailedStatus = True

