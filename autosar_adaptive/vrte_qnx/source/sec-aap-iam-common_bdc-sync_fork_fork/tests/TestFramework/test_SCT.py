from array import array
from asyncio.log import logger
import unittest
import logging
from pytatoo import ConnectionDetails, ConnectionDetailsFactory
from pytatoo.target.process import Process
from pytatoo.target.process_configuration import ProcessConfiguration
from pytatoo.target.process_state import ProcessState
from pytatoo.ssh.ssh_client import SshClient
from pytatoo.fs.fs_remote_scp import FsRemoteScp
import os
from pathlib import Path
from pytatoo.variants import Variants

class IAM_CT(unittest.TestCase):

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
        self.ssh_client.close()

    def test_CT(self):
        # add ct name to this list to exclude them from execution
        exclude_ct_list = [
        ]
        # grep all executables ending in _CT from ct_path
        qt_path = "/opt/vrte/_bin/share/test/CT/bin"
        exit_code, stdout, stderr = self.ssh_client.exec_command_blocking(
        f"ls {qt_path}")
        qt_array = stdout.splitlines()
        print("The Array is: ", qt_array)
        
        self.testFailedStatus=False	
        for iam_ct_name in qt_array:
            # check if ct is found in exclude list
            if iam_ct_name in exclude_ct_list:
                logging.info(f"skipping execution of {iam_ct_name} from exclude list")
                continue
            else:
                logging.info(f"executing test {iam_ct_name}")
 
                logging.info(f"Executing CT = {str(iam_ct_name)}")
                self.executeCT(iam_ct_name)
        assert self.testFailedStatus==False, "Test execution failed"
                
    # Function to execute CT app, evaluate and upload test report
    def executeCT(self, iam_ct_name):
        # launch CT App

        xml_report_path = Path(f"/opt/vrte/_bin/share/{iam_ct_name}.xml")
        process_configuration = ProcessConfiguration(
            executable_path=Path(f"/opt/vrte/_bin/share/test/CT/bin/{iam_ct_name}"),
            name=f"{iam_ct_name}",
            environment_variables={"LD_LIBRARY_PATH": "$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/_bin/lib",
            "ECUCFG_ENV_VAR_ROOTFOLDER":"/opt/vrte/etc/config/flatcfg"},
            arguments=[f"--gtest_output=xml:{xml_report_path}",
                        "--gtest_color=yes"],
            monitor_process=False#process is not monitored, since process ends before pytatoo can read the PID
        )
        # Create an instance of the Process class with the SSH client and the configuration
        iam_process = Process(self.ssh_client, process_configuration)
        iam_process.append_stderr_callback(self.stderr_callback)
        iam_process.append_state_callback(self.state_callback_failed)
        iam_process.start()
        iam_process.wait_for_termination()
        
        # Upload results
        with FsRemoteScp(self.connection_details) as myssh:
            local_report_path = Path.cwd()/'_test_reports'/'ct_reports'
            myssh.download(xml_report_path, local_report_path)
    
    def stderr_callback(self, process: Process, line: str) -> None:
        logger.error("Stderr from : %s", line)
        self.testFailedStatus = True
    def state_callback_failed(self, process: Process, state: ProcessState) -> None:
        if state == ProcessState.FAILED:
            self.testFailedStatus = True
