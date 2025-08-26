# @copyright 2023-2024 ETAS GmbH. All rights reserved.

'''
SafeExecution
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import os
import pathlib
import sys
import time
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import pytest
import process_rmat
import process_tracelogger_result
import lib.utils as utils
from lib.udstest import UdsTestCase, tests
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from pathlib import PurePosixPath

processName = 'RbdiagSafeExecutionTestApp'
memoryAnalysisFileName = f'{processName}_Process.rmat'
threadAnalysisFileName = f'{processName}_Thread.trace'

class SafeExecution(UdsTestCase):

    def check_for_stack_overflow(self, log_file):
        if utils.search_for_string(self.ssh_client, log_file, string=" SIGSEGV ") > 0:
            test_result='\"' + processName + '\": Stack overflow error.'
            self.assertTrue(False, msg=test_result)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_90000', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_90001', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_90002')
    @pytest.mark.skip(reason="Problem work item #10404 for the same is created")
    def test_dia_safeExecution(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Verify that there is no dynamic memory allocation when running in the safety context.
        Verify that stack size does not exceed the predefined limit at any point during execution.
        Verify that there is no thread creation when running in safety context.

        Procedure
        ~~~~~~~~~

        Start the Safe Execution test application, which will conduct analysis and generate the output file.
        Fetch the generated rmat file from target.
        Analyze rmat file for dynamic memory allocations.
        Fetch the trace file to analyze for the thread creation.

        Verification
        ~~~~~~~~~~~~

        Verify that SIGSEGV is observed when the stack size limit is exceeded.
        Verify that there is no dynamic memory allocation or freeing in the rmat file.
        Verify that there is no thread creation between the start and stop trace event.
        '''
        test_step = 'Start Test Application Executable'
        stack_size_limit_in_kB = 64
        ssh_cmd = f'/opt/vrte/etc/runtime_manager.sh -x {stack_size_limit_in_kB}'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if (exit_status != 0):
            test_result='Failed to start Safe Execution test application. Error: ' + str(exit_status)
            self.assertTrue(False, msg=test_result)

        log_file = PurePosixPath(f'/tmp/{processName}.log')
        test_step = 'Check, if setting of stack size limit was successful.'
        try:
            search_string = "Stack size limit is set to:"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": Failed to set stack size limit.'
            self.assertTrue(False, msg=test_result)
        try:
            search_string = "rbdiag_safe_execution_test_app::main: Application ready. Waiting for SIGTERM."
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": Failed to start properly.'
            self.assertTrue(False, msg=test_result)

        test_step = 'Check for setEventStatusCallback'
        try:
            search_string = "EventSafeExecutionTest::setEventStatusCallback: Set callback successful"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": setEventStatusCallback returned with error.'
            self.assertTrue(False, msg=test_result)

        test_step = 'Check for GetDTCNumber'
        try:
            search_string = "EventSafeExecutionTest: GetDTCNumber() called for instance: RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_event_0x112211"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": GetDTCNumber returned with error.'
            self.assertTrue(False, msg=test_result)

        # following two test steps to be enabled with story #73478
        # test_step = 'Check for GetFaultDetectionCounter'
        # try:
        #     search_string = "EventSafeExecutionTest: GetFaultDetectionCounter() invoked"
        #     utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        # except TimeoutError:
        #     self.check_for_stack_overflow(log_file)
        #     test_result='\"' + processName + '\": GetFaultDetectionCounter returned with error.'
        #     self.assertTrue(False, msg=test_result)

        # test_step = 'Check for GetDebouncingStatus'
        # try:
        #     search_string = "EventSafeExecutionTest: GetDebouncingStatus() invoked"
        #     utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        # except TimeoutError:
        #     self.check_for_stack_overflow(log_file)
        #     test_result='\"' + processName + '\": GetDebouncingStatus returned with error.'
        #     self.assertTrue(False, msg=test_result)

        test_step = 'Check for ReportMonitorAction with different actions'
        try:
            search_string = "EventSafeExecutionTest::onEventStatusChange: Callback invoked for instance: RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_event_0x112211 with status: 0x3"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": event status change notifier not called after reporting an event.'
            self.assertTrue(False, msg=test_result)

        try:
            search_string = "EventSafeExecutionTest::onEventStatusChange: Callback invoked for instance: RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_event_0x112211 with status: 0x2"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": event status change notifier not called after reporting an event.'
            self.assertTrue(False, msg=test_result)

        try:
            search_string = "EventSafeExecutionTest::onEventStatusChange: Callback invoked for instance: RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_event_0x112211 with status: 0x40"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": event status change notifier not called after reporting an event.'
            self.assertTrue(False, msg=test_result)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Check for InitMonitor with reason kClear'
        try:
            search_string = "InitMonitor for Monitor instanceSpecifier RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_monitor_0x112211 is called for reason 0"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": initMonitor did not get called after clear DTC.'
            self.assertTrue(False, msg=test_result)

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step
        )

        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Check for InitMonitor with reason kDisabled'
        try:
            search_string = "InitMonitor for Monitor instanceSpecifier RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_monitor_0x112211 is called for reason 3"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": initMonitor did not get called after clear DTC.'
            self.assertTrue(False, msg=test_result)

        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Check for InitMonitor with reason kReenabled'
        try:
            search_string = "InitMonitor for Monitor instanceSpecifier RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_monitor_0x112211 is called for reason 2"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": initMonitor did not get called after clear DTC.'
            self.assertTrue(False, msg=test_result)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Check for InitMonitor with reason kRestart'
        try:
            search_string = "InitMonitor for Monitor instanceSpecifier RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_monitor_0x112211 is called for reason 1"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            self.check_for_stack_overflow(log_file)
            test_result='\"' + processName + '\": initMonitor did not get called after operation cycle restart.'
            self.assertTrue(False, msg=test_result)

        ssh_cmd = f'slay {processName}'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if (exit_status != 1):
            self.check_for_stack_overflow(log_file)
            test_result='Issue while terminating process: \"' + processName + '\". Error: '+ str(exit_status)
            self.assertTrue(False, msg=test_result)

        time.sleep(1)

        test_step = 'Slay tracelogger'
        ssh_cmd = 'slay -f tracelogger'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if (exit_status != 1):
            test_result='Issue while terminating process: \"' + 'tracelogger' + '\". Error: '+ str(exit_status)
            self.assertTrue(False, msg=test_result)

        test_step = 'Log the tracelogger result with traceprinter'
        ssh_cmd = f'/opt/vrte/bin/traceprinter -n -v -f /dev/shmem/dia_tracebuffer.kev -o /tmp/{threadAnalysisFileName}'
        utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)

        rmat_file = PurePosixPath(f'/tmp/{memoryAnalysisFileName}')
        try:
            search_string = "APPSTREAM="
            utils.wait_for_string(self.ssh_client, rmat_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            test_result='file \"' + memoryAnalysisFileName + '\" not present'
            self.assertTrue(False, msg=test_result)

        traceprinter_file = PurePosixPath(f'/tmp/{threadAnalysisFileName}')
        try:
            search_string = "TRACEPRINTER version"
            utils.wait_for_string(self.ssh_client, traceprinter_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            test_result='file \"' + threadAnalysisFileName + '\" not present'
            self.assertTrue(False, msg=test_result)

        test_step = 'Copy rmat file'
        os.system("mkdir -p _test_reports/bt_logs/logs")
        utils.scp_download(self.ssh_client,
                           '/tmp',
                           '_test_reports/bt_logs/logs',
                           memoryAnalysisFileName)

        test_step = 'Copy traceprinter result file'
        utils.scp_download(self.ssh_client,
                           '/tmp',
                           '_test_reports/bt_logs/logs',
                           threadAnalysisFileName)

        test_step = 'Copy tracelogger result file'
        utils.scp_download(self.ssh_client,
                           '/dev/shmem',
                           '_test_reports/bt_logs/logs',
                           'dia_tracebuffer.kev')

        test_step = 'Analyse rmat file for dynamic memory allocations'
        memAnalyzerRetVal = process_rmat.analyzeRmat(f'_test_reports/bt_logs/logs/{memoryAnalysisFileName}')
        if(process_rmat.ErrorTypes.kNoError != memAnalyzerRetVal):
            test_result='Safe Execution returned with error ' + process_rmat.printError(memAnalyzerRetVal)
            self.assertTrue(False, msg=test_result)

        test_step = 'Analyse the traceprinter log for thread creation'
        threadAnalyzerRetVal = process_tracelogger_result.analyzeTraceloggerResult(f'_test_reports/bt_logs/logs/{threadAnalysisFileName}')
        if(process_tracelogger_result.ErrorTypes.kNoError != threadAnalyzerRetVal):
            test_result='Safe Execution for thread analysis returned with error ' + process_tracelogger_result.printError(threadAnalyzerRetVal)
            self.assertTrue(False, msg=test_result)


if __name__ == '__main__':
    unittest.main()
