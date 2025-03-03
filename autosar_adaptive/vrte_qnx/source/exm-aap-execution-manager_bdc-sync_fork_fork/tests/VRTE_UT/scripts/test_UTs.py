# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import pytest

import os
import logging
from pathlib import Path
import shutil
import glob
import subprocess
import scp as SCP
import pytatoo
import time
import threading

from pytatoo import (ConnectionDetails,
                     ConnectionDetailsFactory,
                     FsLocal,
                     FsRemoteScp,
                     ProcessConfiguration,
                     RemoteTestExecutor,
                     QemuCtrl,
                     RunUnitTest,
                     RemoteTest)

from pytatoo import SshClient

from pytatoo import GTestParse as gt

LOGGER: logging.Logger = logging.getLogger(__name__)

finished = False

def runSshExecute(connection_details):
    global finished
    ssh_client: SshClient = SshClient(connection_details=connection_details)
    with ssh_client:
        exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/ && ls ./lib)')
        LOGGER.info(stdout)
        LOGGER.info('Executing ./run_all_ut_batches.sh')
        exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/share/test && ./run_all_ut_batches.sh)')
        LOGGER.info('Command returned:')
        LOGGER.info(stdout)
        if exit_status != 0:
            LOGGER.error('Test execution failed. Exit code: %s', exit_status)
        finished=True

def parse_grep(stdinput, processname, machine):
    """
    Parses the grep output and return info for specific processes
    """

    if (machine == 'Linux'):
        pid_column = 0
    else:
        pid_column = 0
    pid = -1
    for line in stdinput.split("\n"):
        if processname in line:
            details = line.strip()
            details = details.split()
            pid=details[pid_column]

    return pid

class ExmRunUnitTests(RunUnitTest):
    """ Execute unit tests implementation. """


################################### New way of launching Unit tests - does not support XFAIL yet ########################################
    # unit_tests = [
    #     "apl_apw_fgm_UT",
    #     "apl_UT",
    #     "apw_UT",
    #     "ara_exec_r2111_UT", # Test FAILS when executed
    #     "cfgldr_UT",

    #     # add_subdirectory("config_loader_comp_UT") # deployment of arxml
    #     "configDriver_UT",
    #     "em_base_UT",
    #     "em_full_UT",
    #     "fds_UT",
    #     "fgchnl_UT",
    #     "fgclt_fgctrl_fgm_UT",
    #     "fgclt_UT",
    #     "fgctrl_UT",
    #     "fgm_UT",

    #     # add_subdirectory("flatbuffer_parser_UT")
    #     "functiongroupchecker_UT",
    #     "ldr_UT",
    #     "log_UT",
    #     "mfe_fgm_UT",
    #     "mfe_mockCfgLdr_UT",
    #     "mfe_UT",
    #     "msm_UT",
    #     "prd_base_UT",
    #     "psc_UT",
    #     "psn_UT",
    #     "rep_UT",
    #     "utils_UT"
    # ]
################################### ///New way of launching Unit tests - does not support XFAIL yet ########################################

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def execute(self):
        """ Run method. """
        LOGGER.info('Running EXM unit tests.')
        LOGGER.info('%s', self.paths.cwd.joinpath("qemu-config.json"))

        testassess = gt()

        #retrieve the csv file
        csvfolder = os.getcwd()
        xpectedtofail = testassess.csv_read(csvfolder + '/_ut/XFailList.csv')

        # Copy over the qcow2 image, that the original qcow2 stays unchanged.
        shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-ut-tmp.qcow2'))

        # Start target system using QEMU.
        qemu = QemuCtrl(self.paths.cwd.joinpath("qemu-config.json"))
        qemu.start()

        # Create connection details for QEMU.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname_port('localhost', 2210) \
            .with_credentials_from_variants() \
            .build()
        
        #create a new thread which executes ./run_all_ut_batches.sh on machine
        t = threading.Thread(target=runSshExecute, args=(connection_details, ))
        t.daemon = True
        t.start()

        files = glob.glob(f"../_ut_fs_extra/share/test/uts*")
        uts=[]
        LOGGER.info(files)
        for file in files:
            uts_file = open(file, "r")
            line = uts_file.readline()
            line = line[12:len(line)-1]
            uts.extend(line.split())
        LOGGER.info(uts)

        #on the main thread create a new SshClient and print the running processes on the machine
        ssh_client: SshClient = SshClient(connection_details=connection_details)
        with ssh_client:
            _, stdout, _ = ssh_client.exec_command_non_blocking("uname")
            machinetype = stdout.readlines()[0].strip()
            if "Linux" in machinetype:
                ps = "ps"
                # on Linux we use kill to kill a process
                killSIGSEGV = 'kill -11'
            else:
                ps = "pidin"
                # on QNX we use slay to kill a process
                killSIGSEGV = 'slay -11'
            
            timeout=0
            #wait for the thread which is executing the UTs to finish or wait for maximum 300 seconds
            #this is used in order to not wait for the pipeline to auto cancel itself after 90 minutes
            while finished!=True:
                time.sleep(5)
                _, stdout, _ = ssh_client.exec_command_blocking(f'{ps}')
                if timeout>600:
                    LOGGER.info(stdout)
                    for ut in uts:
                        pid = parse_grep(stdout, ut, machinetype)
                        if pid!=-1:
                            LOGGER.info(pid)
                            #make the UTs which are still running to go into a core dump 
                            _, stdout, _=ssh_client.exec_command_blocking(f"{killSIGSEGV} {pid}")
                            LOGGER.info(f"{ut}, killed!")
                timeout=timeout+5
                LOGGER.info(f"{timeout} seconds have passed!")
                    

        #t.join() is not necessary because t.daemon = True will make the thread to exit after setting 
        #finished global variable to true
        
        # Fetch the test reports from the target.
        with FsRemoteScp(connection_details) as scp_client:
            LOGGER.info('Downloading unit test reports.')
            scp_client.download(remote_path=Path('/opt/vrte/share/test/ut'),
                                local_path=self.paths.unit_test_report_path,
                                file_filter=r'\.(txt|xml)$',
                                recursive=False,
                                skip_last_folder=True)
            
        file=open(str(self.paths.unit_test_report_path) + f"/function-cluster-unittest_reports.txt", "r")
        while True:
            log = file.readline()
            if log != "":
                LOGGER.info(log)
            else:
                break

        # Checking the reports for failures and XFails
        finalstatus = ''
        for file in os.listdir(self.paths.unit_test_report_path):
            if file.endswith(".xml"):
                LOGGER.info("%s", file)
                status = testassess.xml_parse((str(self.paths.unit_test_report_path) + f"/"), file, xpectedtofail)
                LOGGER.info("%s", status)

                if (finalstatus == ''):
                    finalstatus = status
                else:
                    if (status == 'failures'):
                        finalstatus = status

        assert finalstatus

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')


################################### New way of launching Unit tests - does not support XFAIL yet ########################################

    # def execute(self):
    #     """ Run method. """
    #     LOGGER.info('Running swe_reference_comp unit test example.')

    #     # Create log- and report files directories from scratch using the pytatoo framework.
    #     FsLocal.create_directory(self.paths.unit_test_logs_path)
    #     FsLocal.create_directory(self.paths.unit_test_report_path)

    #     # Copy over the qcow2 image so that the original qcow2 stays unchanged.
    #     shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-ut-tmp.qcow2'))

    #     # Define connection details using the pytatoo framework.
    #     connection_details: ConnectionDetails = ConnectionDetailsFactory() \
    #         .with_name('qemu') \
    #         .with_hostname('127.0.0.1') \
    #         .with_port(2210) \
    #         .with_credentials_from_variants() \
    #         .build()


    #     # Start a QEMU target using the pytatoo framework.
    #     qemu: QemuCtrl = QemuCtrl('qemu-config.json')
    #     qemu.start()

    #     remote_executor: RemoteTestExecutor = RemoteTestExecutor(connection=connection_details)
    #     remote_test: RemoteTest = RemoteTest()


    #     # process_config = ProcessConfiguration(executable_path=Path('/opt/vrte/share/test/ut/apl_apw_fgm_UT'))
    #     # arguments: list = [f'--gtest_output=xml:{process_config.name}.xml']
    #     # process_config.arguments = arguments
    #     # process_config.set_environment_variable('LD_LIBRARY_PATH', '/opt/vrte/lib')
    #     # remote_test.add_executable_file(process_configuration=process_config)
    #     # remote_executor.add_test(remote_test=remote_test)
        
    #     for element in self.unit_tests:
    #         process_config = ProcessConfiguration(executable_path=Path(f'/opt/vrte/share/test/ut/{element}'))
    #         arguments = [f'--gtest_output=xml:{process_config.name}.xml']
    #         process_config.arguments = arguments
    #         process_config.set_environment_variable('LD_LIBRARY_PATH', '/opt/vrte/lib')
    #         remote_test: RemoteTest = RemoteTest()
    #         remote_test.add_executable_file(process_configuration=process_config)
    #         remote_executor.add_test(remote_test=remote_test)

    #     remote_executor.shuffle_tests_to_buckets(max_bucket_size=8)
    #     remote_executor.run_tests()

    #     # Fetch the test reports from the target using the pytatoo framework.
    #     with FsRemoteScp(connection_details) as scp_client:
    #         LOGGER.info('Downloading unit test reports.')
    #         scp_client.download(remote_path=Path('/opt/vrte/share/test/ut/'),
    #                             local_path=self.paths.unit_test_report_path,
    #                             file_filter='\\.(txt|xml)$',
    #                             recursive=False,
    #                             skip_last_folder=True)

    #     if self.arguments.get_argument('wait'):
    #         input('Press Enter to terminate QEMU ...')

    #     LOGGER.info('Unit tests successfully executed.')


if __name__ == '__main__':
    ExmRunUnitTests().ara_dev_execute()