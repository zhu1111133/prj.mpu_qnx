# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
Event
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import pytest
import unittest
import lib.utils as utils
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests

class Event(UdsTestCase):
    @tests('SWS_DM_00873', 'SWS_DM_01024', 'SWS_DM_01025', 'SWS_DM_01026', 'SWS_DM_01028', 'SWS_DM_00886')
    def test_Event_TestFailed_bit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that TestFailed bit transitions are received in the ara::diag::Event object upon the report of monitor action, restart of operation cycle and ClearDiagnosticInformation request.

        Procedure
        ~~~~~~~~~

        One test application offers the DiagnosticMonitorInterface, and another separate "EventInfo" test application requires the DiagnosticEventInterface.
        Start with a cleared DEM and check for initial event status.
        Report Passed and Failed for the event (Mapped DTC is 0x00abcdef) and verify that TestFailed is updated accordingly.
        Restart the operation cycle and verify the update of kTestFailedThisOperationCycle.
        Provoke Reset_Test_failed and veify the update of kTestFailed.
        Call Clear DTC and ensure that event status are reset.

        Verification
        ~~~~~~~~~~~~

        All transitions in the event status (TestFailed) bit state machines from the ISO-14229-1 are stimulated and the resulting state is observed in the separate "EventInfo" test application.
        Therefore it is verified that the actions trigger the correct event status bit transitions and the status is correctly visible in the DiagnosticEventInterface.
        '''
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_initial_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is not Set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='00'), msg=test_step ) # expected state: 0x00

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is Reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Restart the Operation Cycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='02'), msg=test_step ) # expected state: 0x02

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        #send tester present to avoid that we come into trouble due to too many sleeps caused by the monitor_request calls
        utils.send_0x3E_TesterPresent(self.dc)

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='02'), msg=test_step ) # expected state: 0x02

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that TestFailed bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='41'), msg=test_step ) # expected state: 0x41

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

    @tests('SWS_DM_00873', 'SWS_DM_01024', 'SWS_DM_01025', 'SWS_DM_01026', 'SWS_DM_01027', 'SWS_DM_01028', 'SWS_DM_00886')
    def test_Event_TestFailedThisOperationCycle_bit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that TestFailedThisOperationCycle bit transitions are received in the ara::diag::Event object upon the report of monitor action, restart of operation cycle and ClearDiagnosticInformation request.

        Procedure
        ~~~~~~~~~

        Start with a cleared DEM and check for initial event status.
        Report Passed and Failed for the event (Mapped DTC is 0x00abcdef) and verify that TestFailedThisOperationCycle is updated accordingly.
        Restart the operation cycle and verify the update of TestFailedThisOperationCycle.
        Provoke Reset_Test_failed and ensure that TestFailedThisOperationCycle is unchanged.
        Call Clear DTC and ensure TestFailedThisOperationCycle is reset.

        Verification
        ~~~~~~~~~~~~

        All transitions in TestFailedThisOperationCycle bit state machines from the ISO-14229-1 are stimulated and the resulting state is observed in the separate "EventInfo" test application.
        Therefore it is verified that the actions trigger the correct event status bit transitions and the status is correctly visible in the DiagnosticEventInterface.
        '''

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify TestFailedThisOperationCycle is not set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle is not set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='00'), msg=test_step ) # expected state: 0x00

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is Reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Restart the Operation Cycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'verify that bit 1:TestFailedThisOperationCycle bit is unchanged'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='02'), msg=test_step ) # expected state: 0x02

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        #send tester present to avoid that we come into trouble due to too many sleeps caused by the monitor_request calls
        utils.send_0x3E_TesterPresent(self.dc)

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify bit 1:TestFailedThisOperationCycle is not changed due to Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='02'), msg=test_step ) # expected state: 0x02

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is Reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Use getEventStatus to read the event status and verify that bit 1:TestFailedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

    @tests('SWS_DM_00873', 'SWS_DM_01024', 'SWS_DM_01025', 'SWS_DM_01026', 'SWS_DM_01027', 'SWS_DM_01028', 'SWS_DM_00886')
    def test_Event_TestNotCompletedThisOperationCycle_bit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that TestNotCompletedThisOperationCycle bit transitions are received in the ara::diag::Event object upon the report of monitor action, restart of operation cycle and ClearDiagnosticInformation request.

        Procedure
        ~~~~~~~~~

        Start with a cleared DEM and check for initial event status.
        Report Passed and Failed for the event (Mapped DTC is 0x00abcdef) and verify that TestNotCompletedThisOperationCycle is updated accordingly.
        Restart the operation cycle and verify the update of TestNotCompletedThisOperationCycle.
        Provoke Reset_Test_failed and ensure that TestNotCompletedThisOperationCycle is unchanged.
        Call Clear DTC and ensure TestNotCompletedThisOperationCycle is set.

        Verification
        ~~~~~~~~~~~~

        All transitions in TestFailedThisOperationCycle bit state machines from the ISO-14229-1 are stimulated and the resulting state is observed in the separate "EventInfo" test application.
        Therefore it is verified that the actions trigger the correct event status bit transitions and the status is correctly visible in the DiagnosticEventInterface.
        '''
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify bit 6: TestNotCompletedThisOperationCycle is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle is reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='00'), msg=test_step ) # expected state: 0x00

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify bit 6: TestNotCompletedThisOperationCycle is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify that bit 6: TestNotCompletedThisOperationCycle bit is unchanged'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Restart the Operation Cycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'verify that bit 6: TestNotCompletedThisOperationCycle bit is unchanged'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that that bit 6: TestNotCompletedThisOperationCycle bit is reset'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that that bit 6: TestNotCompletedThisOperationCycle bit is unchanged'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='02'), msg=test_step ) # expected state: 0x02

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        #send tester present to avoid that we come into trouble due to too many sleeps caused by the monitor_request calls
        utils.send_0x3E_TesterPresent(self.dc)

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is unchanged'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='41'), msg=test_step ) # expected state: 0x41

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Use getEventStatus to read the event status and verify that that bit 6: TestNotCompletedThisOperationCycle bit is set to 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is set to 1'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

    @tests('SWS_DM_01029')
    def test_Notification_about_Event_status_changes(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the registered notifier callback is triggred for every event status change.

        Procedure
        ~~~~~~~~~

        Start with a cleared DEM and check for initial event status.
        Report Passed and Failed for the event (Mapped DTC is 0x00abcdef) and verify that registered notifier callback is triggred for every event status change.
        Restart the operation cycle and verify that registered notifier callback is triggred.
        Call Clear DTC and verify that registered notifier callback is triggred.

        Verification
        ~~~~~~~~~~~~

        Transitions in event status are stimulated and the registered notifier callback is observed in the separate "EventInfo" test application.
        Therefore it is verified that for all event status bit transitions, callback is triggred with the expected event status.
        '''
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_initial_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_passed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='00'), msg=test_step ) # expected state: 0x00

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='00'), msg=test_step ) # expected state: 0x00

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_Reset_Test_failed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_report_Reset_Test_failed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Verify that EventStatusChanged notification is not triggred'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification_negAck(f_id='10'), msg=test_step ) # expected Rx: 7F BF 00 - negAck

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Restart the Operation Cycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify that EventStatusChanged notification is not triggred'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification_negAck(f_id='10'), msg=test_step ) # expected Rx: 7F BF 00 - negAck

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify that EventStatusChanged notification is not triggred'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification_negAck(f_id='10'), msg=test_step ) # expected Rx: 7F BF 00 - negAck

        test_step = 'Verify_event_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='41'), msg=test_step ) # expected state: 0x41

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='41'), msg=test_step ) # expected state: 0x41

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify that EventStatusChanged notification is not triggred'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification_negAck(f_id='10'), msg=test_step ) # expected Rx: 7F BF 00 - negAck

        test_step = 'Use getEventStatus to read the event status'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='03'), msg=test_step ) # expected state: 0x03

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_event_status_changed_notification(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40

        test_step = 'Use getEventStatus to read the event status and verify that bit 6: TestNotCompletedThisOperationCycle bit is still set'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_status_verify(f_id='10' , f_expected_status='40'), msg=test_step ) # expected state: 0x40
    
    @tests('SWS_DM_00654', 'SWS_DM_00656')
    def test_Event_FaultDetectionCounter_And_DebouncingStatus(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the fault detection counter and the debouncing status are correctly reported when the application uses the according Event APIs.

        Procedure
        ~~~~~~~~~

        Set FDC to a positive value for the monitor mapped to event 0xabcdef and check the debouncing status to be kTemporarilyDefective.
        Set FDC to a negative value and check the debouncing status of the event to be kTemporarilyHealed.
        Set FDC to max (127) and check the debouncing status of the event to be kFinallyDefective.
        Set FDC to min (-128) and check the debouncing status of the event to be kFinallyHealed.
        Set FDC to zero and check the debouncing status to be kNeutral.

        Verification
        ~~~~~~~~~~~~

        The fault detection counter and the debouncing status reported by the Event APIs are checked against the expected values.
        '''

        # Set FDC to a positive value
        test_step = 'Set FDC to a positive value, 111 (0x6F)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_set_fault_detection_counter(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef" , f_value='6F') , msg=test_step )
        
        test_step = 'Verify that the FDC has the expected value, 111 (0x6F)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='10' , f_expected_fdc='6F'), msg=test_step )
        
        test_step = 'Verify the debouncing status to be kTemporarilyDefective'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='10' , f_expected_debouncing_status='01'), msg=test_step )

        # Set FDC to a negative value
        test_step = 'Set FDC to a negative value, -111 (0x91)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_set_fault_detection_counter(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef" , f_value='91') , msg=test_step )
        
        test_step = 'Verify that the FDC has the expected value, -111 (0x91)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='10' , f_expected_fdc='91'), msg=test_step )
        
        test_step = 'Verify the debouncing status to be kTemporarilyHealed'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='10' , f_expected_debouncing_status='04'), msg=test_step )

        # Set FDC to FDC_MAX
        test_step = 'Set FDC to its maximum value, 127 (0x7F)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_set_fault_detection_counter(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef" , f_value='7F') , msg=test_step )
        
        test_step = 'Verify that the FDC has the expected value, 127 (0x7F)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='10' , f_expected_fdc='7F'), msg=test_step )
        
        test_step = 'Verify the debouncing status to be kFinallyDefective'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='10' , f_expected_debouncing_status='02'), msg=test_step )

        # Set FDC to FDC_MIN
        test_step = 'Set FDC to its minimum value, -128 (0x80)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_set_fault_detection_counter(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef" , f_value='80') , msg=test_step )
        
        test_step = 'Verify that the FDC has the expected value, -128 (0x80)'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='10' , f_expected_fdc='80'), msg=test_step )
        
        test_step = 'Verify the debouncing status to be kFinallyDefective'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='10' , f_expected_debouncing_status='08'), msg=test_step )

        # Set FDC to 0
        test_step = 'Set FDC to 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_set_fault_detection_counter(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef" , f_value='00') , msg=test_step )

        test_step = 'Verify that the FDC has the expected value, 0'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_fault_detection_counter(f_id='10' , f_expected_fdc='00'), msg=test_step )

        test_step = 'Verify the debouncing status to be kNeutral'
        self.assertTrue( DiaTestAppManager(self.netConfig).event_verify_debouncing_status(f_id='10' , f_expected_debouncing_status='00'), msg=test_step )

if __name__ == '__main__':
    unittest.main()
