# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import re
import os
import logging
from pathlib import Path
import shutil
import itertools
import xml.etree.ElementTree as ET
import glob
import time
import threading

from junit_xml import TestSuite, TestCase, to_xml_report_file

from pytatoo import (ConnectionDetails,
                     ConnectionDetailsFactory,
                     FsLocal,
                     FsRemoteScp,
                     ProcessConfiguration,
                     RemoteTestExecutor,
                     QemuCtrl,
                     RunComponentTest,
                     RemoteTest)
from pytatoo import SshClient
from pytatoo import GTestParse as gt

LOGGER: logging.Logger = logging.getLogger(__name__)

finished = False
xfailreason = {
    #"test case": "skip reason"
}

def runSshExecute(connection_details):
    global finished
    ssh_client: SshClient = SshClient(connection_details=connection_details)
    with ssh_client:
        exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/ && ls ./lib)')
        LOGGER.info(stdout)
        LOGGER.info('Executing ./run_all_ct_batches.sh')
        exit_status, stdout, _ = ssh_client.exec_command_blocking('(cd /opt/vrte/share/test && ./run_all_ct_batches.sh)')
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

class ExmRunComponentTests(RunComponentTest):
    """ Execute component tests. """

################################### New way of launching Component tests - does not support XFAIL yet ########################################
    # component_tests = [
    # ]
################################### ///New way of launching Unit tests - does not support XFAIL yet ########################################

    def custom_arguments(self):
        """ Custom argument handler. """
        self.arguments.add_argument('w', 'wait', help='Wait for key press before terminating QEMU.', action='store_true')

    def extract_variables(self, line):
        """ extract test within squigly braces `{{ }}`
            returns a list of dict where if the key is var, then that text was inside {{}}
                    otherwise if key is string 
        """
        segmented_line = []
        segments = line.split("{{")
        if len(segments) > 1: # if there's at least a variable
            segmented_line.append({"string": segments[0]})
            for segment in segments[1:]:
                var, rest = segment.split("}}")
                segmented_line.append({"var": var})
                segmented_line.append({"string": rest})
            return segmented_line
        else: # no variables
            return segments # return the whole line

    def transform_line(self, segmented_line):
        """ takes a list of strings and vars and composes the regular expression string 
            the string elements are escaped (to be matched literally), and the var elements are raw
            so the regular expression as a whole is parsed
            returns a string representing the final regular expression to be checked
        """
        final_line = []
        if len(segmented_line) > 1: # line can be transformed
            for element in segmented_line:
                log = element.get("string")
                var = element.get("var")
                if log:
                    final_line.append(re.escape(log))
                if var:
                    final_line.append(var)
            return ''.join(final_line).strip()
        else: # nothing to transform (no variables found previously)
            return re.escape(''.join(segmented_line).strip())

    def match_line_in_logs(self, line, logs):
        """ checks a line as a regular expression in a list of lines (logs excerpt)
            returns true if line is found, false otherwise
        """
        for actual_line in logs.split("\n"):
            if re.search(line, actual_line.strip()):
                return True
        return False

    def check_logs(self, test_suite, actual_logs_per_testcase, xml_test_cases, machinetype):
        """ function to check all logs pertaining to a test_suite against the expected logs
            it also writes an xml file with same name as the test suite containing the logs check result
            returns a string which represents errors, if they are found, or empty if no errors
        """
        errors = ''
        check_log_filepath = self.paths.cwd.joinpath(f"_logs_to_check/{test_suite}_logs.txt")
        logs = None
        try:
            with open(check_log_filepath, 'r') as fp:
                logs = fp.read()
        except IOError:
            LOGGER.info(f"Expected logs for {test_suite} not found in {check_log_filepath}, no logs to check")
            return

        if not logs:
            return
        
        expected_logs = {}
        qnx_flag = False # Flag to check logs only for a QNX test
        test_separator = "CTEST: "
        qnx_test_separator = "CTEST_QNX: "
        latest_test = ""
        for line in logs.split("\n"):
            if test_separator in line:
                latest_test = line[len(test_separator)-1:].strip()
                expected_logs[latest_test] = []
                qnx_flag = False
            elif not("Linux" in machinetype) and (qnx_test_separator in line): # run on qnx and "CTEST_QNX:" found
                qnx_flag = True
                latest_test = line[len(qnx_test_separator)-1:].strip()
                expected_logs[latest_test] = []
            elif ("Linux" in machinetype) and (qnx_test_separator in line or qnx_flag == True): # run on Linux and "CTEST_QNX:" found or log for QNX
                qnx_flag = True # skip QNX logs for running on Linux
            else:
                expected_logs[latest_test].append(line)

        lines_not_found = []
        for exp_test_name, exp_test_logs in expected_logs.items():
            exp_suite, exp_test_case = exp_test_name.strip().split(".")
            try:
                xml_test_case = next(filter(
                    lambda el: el.name == exp_test_case,
                    xml_test_cases
                ))
            except StopIteration:
                LOGGER.warn(f"The testcase {exp_test_case} doesn't have any actual logs {[el.name for el in xml_test_cases]}")
                errors = errors or "failure"
                continue
            if exp_suite != test_suite:
                continue
            if exp_test_case not in actual_logs_per_testcase:
                LOGGER.info(f"NOK: '{exp_test_case}' not in actual logs!")
                xml_test_case.add_skipped_info(f"Test skipped because: {xfailreason.get(test_suite)}")
                errors = errors or "failure"
                continue
            actual_logs = actual_logs_per_testcase[exp_test_case]
            for line in exp_test_logs:
                # line may contain a regular expression
                segmented_line = self.extract_variables(line)
                parsed_line = self.transform_line(segmented_line)
                if self.match_line_in_logs(parsed_line, actual_logs):
                    LOGGER.info(f"OK: {exp_test_name}: <{line}> found!")
                    xml_test_case.stdout += f"\nTEST_RESULT=PASS: {line}"
                else:
                    LOGGER.info(f"NOK: {exp_test_name}: <{line}> not found!")
                    xml_test_case.stdout += f"\nTEST_RESULT=FAILED: {line}"
                    xml_test_case.add_failure_info(
                        message=f"Log not found: {line}",
                        output=actual_logs,
                        failure_type="check_logs"
                    )
                    lines_not_found.append(line)

        if lines_not_found:
            errors = errors or "failure"
            LOGGER.info("FAILURE: EXPECTED LOGS NOT FOUND IN TEST")
        return errors

    def execute(self):
        """ Run method. """
        LOGGER.info('Running EXM component tests.')
        LOGGER.info('%s', self.paths.cwd.joinpath("qemu-config.json"))

        testassess = gt()

        #retrieve the csv file
        csvfolder = os.getcwd()
        xpectedtofail = testassess.csv_read(csvfolder + '/_ct/XFailList.csv')

        # Copy over the qcow2 image, that the original qcow2 stays unchanged.
        shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-ct-tmp.qcow2'))

        # Start target system using QEMU.
        qemu = QemuCtrl(self.paths.cwd.joinpath("qemu-config.json"))
        qemu.start()

        # Create connection details for QEMU.
        connection_details: ConnectionDetails = ConnectionDetailsFactory() \
            .with_name('qemu') \
            .with_hostname_port('localhost', 2210) \
            .with_credentials_from_variants() \
            .build()

        #create a new thread which executes ./run_all_ct_batches.sh on machine
        t = threading.Thread(target=runSshExecute, args=(connection_details, ))
        t.daemon = True
        t.start()

        files = glob.glob(f"../_ct_fs_extra/share/test/cts*")
        cts=[]
        LOGGER.info(files)
        for file in files:
            cts_file = open(file, "r")
            line = cts_file.readline()
            line = line[12:len(line)-1]
            cts.extend(line.split())
        LOGGER.info(cts)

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
            #wait for the thread which is executing the CTs to finish or wait for maximum 300 seconds
            #this is used in order to not wait for the pipeline to auto cancel itself after 90 minutes
            while finished!=True:
                time.sleep(5)
                _, stdout, _ = ssh_client.exec_command_blocking(f'{ps}')
                if timeout>300:
                    LOGGER.info(stdout)
                    for ct in cts:
                        pid = parse_grep(stdout, ct, machinetype)
                        if pid!=-1:
                            LOGGER.info(pid)
                            #make the CTs which are still running to go into a core dump 
                            _, stdout, _=ssh_client.exec_command_blocking(f"{killSIGSEGV} {pid}")
                            LOGGER.info(f"{ct}, killed!")
                timeout=timeout+5
                LOGGER.info(f"{timeout} seconds have passed!")
                    
        #t.join() is not necessary because t.daemon = True will make the thread to exit after setting 
        #finished global variable to true

        # Fetch the test reports from the target.
        with FsRemoteScp(connection_details) as scp_client:
            LOGGER.info('Downloading component test reports.')
            scp_client.download(remote_path=Path('/opt/vrte/share/test/VRTE_CT'),
                                local_path=self.paths.component_test_report_path,
                                file_filter=r'\.(txt|xml)$',
                                recursive=False,
                                skip_last_folder=True)

        text_file = open(self.paths.component_test_report_path.joinpath('function-cluster-comptest_reports.txt'))

        finalstatus = ''

        for xml_file in os.listdir(self.paths.component_test_report_path):
            if xml_file.endswith(".xml"):
                tree = ET.parse(self.paths.component_test_report_path.joinpath(xml_file))
                root = tree.getroot()

                testsuites = root.findall('.//testsuite')
                junit_suites = []
                for suite in testsuites:
                    text_file.seek(0) # reset file pointer to beginning
                    actual_logs_per_testcase = {}
                    junit_cases = []
                    logs_errors = ''
                    for case in suite.findall('.//testcase'):
                        if case in suite:
                            start_pattern = '[ RUN      ] ' + suite.attrib['name'] + '.' + case.attrib['name']
                            end_pattern_ok = '[       OK ] ' + suite.attrib['name'] + '.' + case.attrib['name']
                            end_pattern_failed = '[  FAILED  ] ' + suite.attrib['name'] + '.' + case.attrib['name']

                            take = itertools.takewhile(lambda x: end_pattern_ok not in x and end_pattern_failed not in x,
                                    itertools.dropwhile(lambda x: start_pattern not in x, text_file))
                            log_string = ' '.join(list(take))

                            junit_case = TestCase(
                                name=case.attrib.get("name"),
                                classname=case.attrib.get("classname"),
                                timestamp=case.attrib.get("timestamp"),
                                stdout=""
                            )

                            # check for test failures and add them to the junit TestCase
                            failures = case.findall(".//failure")
                            for failure in failures:
                                junit_case.add_failure_info(message=failure.attrib.get("message"), failure_type=failure.attrib.get("type"))

                            junit_cases.append(junit_case)
                            actual_logs_per_testcase[case.attrib.get("name")] = log_string

                    ts_log_errors = self.check_logs(xml_file[:-len("_report.xml")], actual_logs_per_testcase, junit_cases, machinetype)
                    logs_errors = logs_errors or ts_log_errors
                    junit_suites.append(TestSuite(name=suite.attrib['name'], test_cases=junit_cases))

                # write xml report file
                with open(self.paths.component_test_report_path.joinpath(xml_file), 'w') as fp:
                    to_xml_report_file(fp, junit_suites)

                # Checking the reports for failures and XFails
                status = testassess.xml_parse((str(self.paths.component_test_report_path) + f"/"), xml_file, xpectedtofail)
                LOGGER.info("%s - %s", xml_file, status)

                if (finalstatus == ''):
                    finalstatus = status
                else:
                    if (status == 'failures'):
                        finalstatus = status
                if logs_errors: # if log reported failures, then test failed
                    finalstatus = 'failures'

        assert finalstatus

        if self.arguments.get_argument('wait'):
            input('Press Enter to terminate QEMU ...')


        text_file.seek(0) # reset file pointer to beginning
        LOGGER.info(f"Outputting the function-cluster-comptest_reports.txt \n {text_file.read()}")

################################### New way of launching Unit tests - does not support XFAIL yet ########################################

    # def execute(self):
    #     """ Run method. """
    #     LOGGER.info('Running component tests.')

    #     # Create log- and report files directories from scratch using the pytatoo framework.
    #     FsLocal.create_directory(self.paths.component_test_logs_path)
    #     FsLocal.create_directory(self.paths.component_test_report_path)

    #     # Copy over the qcow2 image so that the original qcow2 stays unchanged.
    #     shutil.copy(self.paths.cwd.joinpath('qemu-disk.qcow2'), self.paths.cwd.joinpath('qemu-disk-ct-tmp.qcow2'))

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
    #     # remote_test: RemoteTest = RemoteTest()

    #     # process_config = ProcessConfiguration(executable_path=Path('/opt/vrte/share/test/ut/apl_apw_fgm_UT'))
    #     # arguments: list = [f'--gtest_output=xml:{process_config.name}.xml']
    #     # process_config.arguments = arguments
    #     # process_config.set_environment_variable('LD_LIBRARY_PATH', '/opt/vrte/lib')
    #     # remote_test.add_executable_file(process_configuration=process_config)
    #     # remote_executor.add_test(remote_test=remote_test)
        
    #     for element in self.component_tests:
    #         process_config = ProcessConfiguration(executable_path=Path(f'/opt/vrte/share/test/VRTE_CT/{element}'))
    #         arguments = [f'--gtest_output=xml:{process_config.name}.xml']
    #         process_config.arguments = arguments
    #         process_config.set_environment_variable('LD_LIBRARY_PATH', '/opt/vrte/lib')
    #         remote_test: RemoteTest = RemoteTest()
    #         remote_test.add_executable_file(process_configuration=process_config)
    #         remote_executor.add_test(remote_test=remote_test)

    #     remote_executor.shuffle_tests_to_buckets(max_bucket_size=8)
    #     remote_executor.run_tests(copy_files=True)

    #     # Fetch the test reports from the target using the pytatoo framework.
    #     with FsRemoteScp(connection_details) as scp_client:
    #         LOGGER.info('Downloading component test reports.')
    #         scp_client.download(remote_path=Path('/opt/vrte/share/test/VRTE_CT/'),
    #                             local_path=self.paths.component_test_report_path,
    #                             file_filter='\\.(txt|xml)$',
    #                             recursive=False,
    #                             skip_last_folder=True)

    #     if self.arguments.get_argument('wait'):
    #         input('Press Enter to terminate QEMU ...')

    #     LOGGER.info('Component tests successfully executed.')

if __name__ == '__main__':
    ExmRunComponentTests().ara_dev_execute()