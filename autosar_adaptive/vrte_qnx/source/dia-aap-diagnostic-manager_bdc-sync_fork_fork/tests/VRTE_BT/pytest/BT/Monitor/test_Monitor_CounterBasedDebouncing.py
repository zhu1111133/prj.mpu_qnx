# @copyright 2024 ETAS GmbH. All rights reserved.

'''
Monitor - Counter Based Debouncing
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
from pathlib import PurePosixPath

import unittest
import lib.utils as utils
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests

class Monitor_CounterBasedDebouncing(UdsTestCase):

    def cause_prepassed_tests(self, f_instance_specifier, f_times):
        for count in range(f_times):
            if not DiaTestAppManager(self.netConfig).monitor_request_cause_prepassed_event(f_instance_specifier=f_instance_specifier):
                print(f'ERROR: monitor_request_cause_prepassed_event for instance specifier {f_instance_specifier} failed at iteration {count}.')
                return False
        return True

    def cause_prefailed_tests(self, f_instance_specifier, f_times):
        for count in range(f_times):
            if not DiaTestAppManager(self.netConfig).monitor_request_cause_prefailed_event(f_instance_specifier=f_instance_specifier):
                print(f'ERROR: monitor_request_cause_prefailed_event for instance specifier {f_instance_specifier} failed at iteration {count}.')
                return False
        return True

    @tests('SWS_DM_01099', 'SWS_DM_00014', 'SWS_DM_00017', 'SWS_DM_00654', 'SWS_DM_00656', 'SWS_DM_00875', 'SWS_DM_00024', 'SWS_DM_00876', 'SWS_DM_00025', 'SWS_DM_00021', 'SWS_DM_00029', 'SWS_DM_00022', 'SWS_DM_00023')
    def test_Monitor_CounterBasedDebouncing_Report_Qualified_Unqualified_Failed_Passed_Events_DEXT(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the kPrepassed/kPrefailed reports and the direct failed/passed qualifications of counter-based events are working as expected
        when the parameters are taken from DEXT configuration.

        Procedure
        ~~~~~~~~~

        Start with a clear event memory and check the initial event status.
        Cause a qualified test failed report for the event mapped to DTC_0x2288EE and verify that kTestFailed bit is properly set.
        Repeatedly report prepassed events until the counter reaches the passed threshold and verify that kTestFailed bit is reset. The number of the
        needed prepassed reports should reveal that the counter was correctly set to the failed threshold on the previous direct failed qualification.
        Clear the event memory and verify that the event status is reset.
        Cause a qualified test passed report for the event mapped to DTC_0x2288EE and verify that the event status is 0x00.
        Repeatedly report prefailed events until the counter reaches the failed threshold and verify that kTestFailed bit is set. The number of the
        needed prefailed reports should reveal that the counter was correctly set to the passed threshold on the previous direct passed qualification.
        Report kResetTestFailed and verify the update of kTestFailed bit.

        Verification
        ~~~~~~~~~~~~

        Reporting qualified/unqualified failed/passed results is working as expected for a monitor configured with a counter based debouncing algorithm.
        The fault detection counter and the debouncing status are correctly computed/reported according to the internal debounce counter.

        '''
        test_step = 'Clear Diagnostic Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Verify that FDC value is 0 (0x00) when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='00'), msg=test_step )

        test_step = 'Verify debouncing state to be kNeutral when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='00'), msg=test_step )

        test_step = 'Report a qualified test failed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE"), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is 127 (0x7F) when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='7F'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyDefective when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='02'), msg=test_step )

        # To check that the counter was set to the failed threshold, we need to report prepassed events for the expected
        # number of times until the passed threshold is reached
        test_step = 'Report five consecutive prepassed tests for the counter to reach (passedThreshold+1) when jump down behavior is also applied'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=5), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is -96 (0xA0) when the internal debounce counter reaches (passedThreshold+1)=-3'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='A0'), msg=test_step )

        test_step = 'Verify debouncing state to be kTemporarilyHealed when the internal debounce counter reaches (passedThreshold+1)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='04'), msg=test_step )

        test_step = 'Report one more prepassed test for the counter to reach the passed threshold'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is no longer set, the event is now qualified passed'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='02'), msg=test_step )

        test_step = 'Verify that FDC value is -128 (0x80) when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='80'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyHealed when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='08' ), msg=test_step )

        test_step = 'Clear the event memory to further verify the qualified passed scenario'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Report a qualified test passed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE"), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is not set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='00'), msg=test_step )

        test_step = 'Verify that FDC value is -128 (0x80) when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='80'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyHealed when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='08'), msg=test_step )

        # To check that the counter was set to the passed threshold, we need to report prefailed events for the expected
        # number of times until the failed threshold is reached
        test_step = 'Report five consecutive prefailed tests for the counter to reach (failedThreshold-1) when jump up behavior is also applied'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=5), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is not set yet'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='00'), msg=test_step )

        test_step = 'Verify that FDC value is 95 (0x5F) when the internal debounce counter reaches (failedThreshold-1)=3'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='5F'), msg=test_step )

        test_step = 'Verify debouncing state to be kTemporarilyDefective when the internal debounce counter reaches (failedThreshold-1)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='01'), msg=test_step )

        test_step = 'Report one more prefailed test for the counter to reach the failed threshold'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that TestFailed bit is set, the event is now qualified failed'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is 127 (0x7F) when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='7F'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyDefective when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='02'), msg=test_step )

        test_step = 'Report kResetTestFailed to check whether it works for a counter based debouncing monitor'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE"), msg=test_step )

        test_step = 'Verify that kTestFailed bit was reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='02'), msg=test_step )

        test_step = 'Cleanup - clear the event memory'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )


    @tests('SWS_DM_01099', 'SWS_DM_00014', 'SWS_DM_00017', 'SWS_DM_00654', 'SWS_DM_00656', 'SWS_DM_00018', 'SWS_DM_00875', 'SWS_DM_00024', 'SWS_DM_00876', 'SWS_DM_00025', 'SWS_DM_00022', 'SWS_DM_00023')
    def test_Monitor_CounterBasedDebouncing_JumpUp_JumpDown_NotApplied_EvenIf_Configured(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the jump up/down behaviors are not applied when they are configured but the jump conditions are not met.

        Procedure
        ~~~~~~~~~

        Start with a clear event memory and check the initial event status.
        Cause a prefailed report for the event mapped to DTC_0x2288EE for the counter to be incremented to 1.
        Repeatedly report prepassed events until the counter reaches the passed threshold and verify that the counter did not jump to the down value because
        its value is smaller than the jump value. Verify this by counting the number of prepassed reports needed to reach the passed threshold.
        After reaching the passed threshold, verify that the event is qualified passed.
        Clear the event memory and verify that the event status is reset.
        Cause a prepassed report for the event mapped to DTC_0x2288EE for the counter to be decremented to -1.
        Repeatedly report prefailed events until the counter reaches the failed threshold and verify that the counter did not jump to the up value because
        its value is greater than the jump value. Verify this by counting the number of prefailed reports needed to reach the failed threshold.
        After reaching the failed threshold, verify that the event is qualified failed.
        Clear the event memory and verify that the event status is reset.

        Verification
        ~~~~~~~~~~~~

        The internal debounce counter is correctly handled when the jump behavior is configured but the jump conditions are not met.
        The fault detection counter and the debouncing status are correctly computed/reported according to the internal debounce counter.

        '''
        test_step = 'Clear Diagnostic Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Verify that FDC value is 0 (0x00) when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='00'), msg=test_step )

        test_step = 'Verify debouncing state to be kNeutral when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='00'), msg=test_step )

        test_step = 'Report one prefailed test: internal debounce counter should be incremented to 1'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Report one prepassed test: debounce counter should not jump to downValue=2 because its value is smaller than the jump value'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        # To check that the counter does not jump to jumpDownValue, we repeatedly cause four prepassed reports and
        # verify that the event becomes qualified passed only after the fourth prepassed test.
        test_step = 'Cause three consecutive prepassed tests for the debounce counter to reach (passedThreshold+1)'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=3), msg=test_step )

        test_step = 'Read the event status and verify that kTestNotCompletedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Report one more prepassed test for the counter to reach the passed threshold'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that kTestNotCompletedThisOperationCycle is no longer set, we got a qualified passed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='00'), msg=test_step )

        test_step = 'Verify that FDC value is -128 (0x80) when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='80'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyHealed when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='08'), msg=test_step )

        test_step = 'Clear the event memory to further verify if the jump up behavior is correctly applied'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Verify that FDC value is 0 (0x00) when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='00'), msg=test_step )

        test_step = 'Verify debouncing state to be kNeutral when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='00'), msg=test_step )

        test_step = 'Report one prepassed test: internal debounce counter should be decremented to -1'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Report one prefailed test: debounce counter should not jump to upValue=-2 because its value is greater than the jump value'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        # To check that the counter does not jump to jumpUpValue, we repeatedly cause four prefailed reports and
        # verify that the event becomes qualified failed only after the fourth prefailed test.
        test_step = 'Cause three consecutive prefailed tests for the debounce counter to reach (failedThreshold-1)'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=3), msg=test_step )

        test_step = 'Read the event status and verify that kTestNotCompletedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

        test_step = 'Report one more prefailed test for the counter to reach the failed threshold'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed bit is now set, we got a qualified failed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is 127 (0x7F) when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='12', f_expected_fdc='7F'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyDefective when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='12', f_expected_debouncing_status='02'), msg=test_step )

        test_step = 'Cleanup - clear the event memory'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='12', f_expected_status='40'), msg=test_step )

    @tests('SWS_DM_01101', 'SWS_DM_00017', 'SWS_DM_00654', 'SWS_DM_00656', 'SWS_DM_00018', 'SWS_DM_00875', 'SWS_DM_00024', 'SWS_DM_00876', 'SWS_DM_00025', 'SWS_DM_00021', 'SWS_DM_00029', 'SWS_DM_00022', 'SWS_DM_00023')
    def test_Monitor_CounterBasedDebouncing_Report_Qualified_Unqualified_Failed_Passed_Events_DefaultValues(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the kPrepassed/kPrefailed reports and the direct failed/passed qualifications of counter-based events are working as expected
        when the parameters are default values taken from monitor's constructor (mapped DTC is DTC_0x2288FF).

        Procedure
        ~~~~~~~~~

        Start with a clear event memory and check the initial event status.
        Report two prefailed tests for the counter to exceed the failed threshold and check that the event is qualified failed.
        Verify that the counter is limited to failedThreshold by repeatedly causing four prepassed reports and checking that the event becomes qualified passed
        directly after the fourth prepassed test. If it would have not been limited, then it would have taken five reports to reach the passed threshold.
        After the previous consecutive prepassed tests, the debounce counter should theoretically have exceeded the passed threshold.
        Verify that the counter is limited to passedThreshold by repeatedly causing two prefailed reports and checking that the event becomes qualified failed
        after the second prefailed test. If it would have not been limited, then it would have taken three reports to reach the failed threshold.
        Report a qualified test passed event to test the direct passed qualification and verify the event status.
        Report a qualified test failed event to test the direct failed qualification and verify the event status.
        Clear the event memory and verify that the event status is reset.

        Verification
        ~~~~~~~~~~~~

        Reporting qualified/unqualified failed/passed results is working as expected for a monitor constructed with a counter based debouncing algorithm.
        The fault detection counter and the debouncing status are correctly computed/reported according to the internal debounce counter.

        '''
        test_step = 'Clear Diagnostic Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13' , f_expected_status='40'), msg=test_step )

        test_step = 'Verify that FDC value is 0 (0x00) when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='13', f_expected_fdc='00'), msg=test_step )

        test_step = 'Verify debouncing state to be kNeutral when the internal debounce counter is 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='13', f_expected_debouncing_status='00'), msg=test_step )

        test_step = 'Report one prefailed test: internal debounce counter should be incremented to 3'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that kTestNotCompletedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='40'), msg=test_step )

        test_step = 'Report one more prefailed test: internal debounce counter should exceed failedThreshold then limited to the threshold value'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed bit is now set, we got a qualified failed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is 127 (0x7F) when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='13', f_expected_fdc='7F'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyDefective when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='13', f_expected_debouncing_status='02'), msg=test_step )

        # To check that the counter was previously limited to failedThreshold, we repeatedly cause four prepassed reports and
        # verify that the event becomes qualified passed directly after the fourth prepassed test. If it would have not been
        # limited, then it would have taken five reports to reach the passed threshold.
        test_step = 'Cause three consecutive prepassed tests for the debounce counter to reach (passedThreshold+1)'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF", f_times=3), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='03'), msg=test_step )

        test_step = 'Report one more prepassed test: internal debounce counter should exceed passedThreshold then limited to the threshold value'
        self.assertTrue( self.cause_prepassed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF", f_times=1), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed is no longer set, we got a qualified passed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='02'), msg=test_step )

        test_step = 'Verify that FDC value is -128 (0x80) when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='13', f_expected_fdc='80'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyHealed when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='13', f_expected_debouncing_status='08'), msg=test_step )

        # To check that the counter was previously limited to passedThreshold, we repeatedly cause two prefailed reports and
        # verify that the event becomes qualified failed directly after the second prefailed test. If it would have not been
        # limited, then it would have taken three reports to reach the failed threshold.
        test_step = 'Cause two consecutive prefailed tests for the debounce counter to reach failedThreshold when jump up behavior is also applied'
        self.assertTrue( self.cause_prefailed_tests(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF", f_times=2), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed is now set, we got a qualified failed event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='03'), msg=test_step )

        test_step = 'Report a qualified test passed event to test the direct passed qualification'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF"), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed bit was reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='02'), msg=test_step )

        test_step = 'Verify that FDC value is -128 (0x80) when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='13', f_expected_fdc='80'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyHealed when the internal debounce counter reaches passedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='13', f_expected_debouncing_status='08'), msg=test_step )

        test_step = 'Report a qualified test failed event to test the direct failed qualification'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288FF"), msg=test_step )

        test_step = 'Read the event status and verify that kTestFailed bit is now set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='03'), msg=test_step )

        test_step = 'Verify that FDC value is 127 (0x7F) when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='13', f_expected_fdc='7F'), msg=test_step )

        test_step = 'Verify debouncing state to be kFinallyDefective when the internal debounce counter reaches failedThreshold'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='13', f_expected_debouncing_status='02'), msg=test_step )

        test_step = 'Cleanup - clear the event memory'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify initial event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='13', f_expected_status='40'), msg=test_step )

    @tests('SWS_DM_01100')
    def test_Monitor_CounterBasedDebouncing_Wrong_Constructor_Called(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that an abort is raised when the debouncing algorithm is not fitting. That is, the monitor is configured in DEXT with a debouncing algorithm
        that is not the same as the one used in the constructor.

        Procedure
        ~~~~~~~~~

        Try to init the monitor mapped to DTC_0x2288EE using the constructor dedicated for internal debouncing.
        An abort should be raised because that monitor is configured in DEXT with a counter based debouncing algorithm.
        After checking the log file for the abort reason to match the message mentioned in the specifications, restart the EventManagement TestApp.

        Verification
        ~~~~~~~~~~~~

        Verify that abort is signaled when the debounce algorithm is not fitting.

        '''
        test_step = 'Try to init the monitor mapped to DTC_0x2288EE using the internal debouncing constructor'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_wrong_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE"), msg=test_step )

        log_file = PurePosixPath( f'/tmp/RbdiagEventmanagementTestApp.log' )

        test_step = 'Search for the abort message in the log file of EventManagement TestApp'
        numberOfMatchingLines = utils.search_for_string( self.ssh_client, log_file, string="Abort! Mismatching Debounce Algorithm in DEXT CounterBasedDebouncing and runtime InternalDebouncing" )
        self.assertTrue( 1 == numberOfMatchingLines, msg=test_step )

        test_step = 'Restart EventManagement TestApps'
        self.assertTrue( utils.restartEventManagementTestApps(self.ssh_client), msg=test_step )

if __name__ == '__main__':
    unittest.main()