########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
Monitor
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

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class Monitor(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00565', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00018')
    def test_dia_Monitor(self):
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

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

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step
        )

        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait 1s (to avoid sporadically failing the test in Linux environment)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab", f_expected_status='02'), msg=test_step )

        test_step = 'Verify_event_status_is_initial'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_failure'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 2F.*)']),
                        msg=test_step)

    # Test for kPrepassed and kPrefailed action

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        test_step = 'Cause_prepassed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_prepassed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_event_status_no_change'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'Cause_prefailed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_prefailed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_event_status_no_change'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                            reportType='02',
                                                            parameter='FF',
                                                            expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                msg=test_step)

    @tests('SWS_DM_00565', 'SWS_DM_00540', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00012')
    def test_dia_Monitor_ControlDTCSetting(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kDisabled when switching ControlDTC from ON to OFF state and the reported event is ignored in this case.
        Validate initMonitor status is kReenabled when switching ControlDTC from OFF to ON state and the reported event is not ignored in this case.


        Procedure
        ~~~~~~~~~

        Disable ControlDTC settings and ensure the intiMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Enable ControlDTC setting and ensure the initMonitor status is kReenabled.
        Report a failed event and test that DTC status bits are updated.


        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled and DTC status bits are same as initial value.
        Verify that initMonitor status is kReenabled when ControlDTC setting is enabled and DTC status bits are updated as per failure reported.
        '''
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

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

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )

        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait 1s (to avoid sporadically failing the test in Linux environment)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_kReenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_failure'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 27.*)']),
                        msg=test_step)

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00018')
    def test_dia_Monitor_for_Event_Without_DebouncingAlgorithm(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that when reporting kPrepassed and kPrefailed for an event without any assigned debouncing algorithm, the report is ignored.

        Procedure
        ~~~~~~~~~

        Report a prepassed or prefailed event and test that DTC status bits are not updated.

        Verification
        ~~~~~~~~~~~~

        Verify that report is ignored
        '''
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_ccddbb", f_expected_status='00'), msg=test_step )

        test_step = 'Diagnostic_Session_Control-extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_prepassed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_prepassed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_ccddbb"), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'Cause_prefailed_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_prefailed_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_ccddbb"), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()