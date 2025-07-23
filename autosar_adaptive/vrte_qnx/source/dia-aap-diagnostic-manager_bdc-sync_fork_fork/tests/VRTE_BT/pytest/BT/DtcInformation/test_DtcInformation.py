# @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
DtcInformation
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests

class DtcInformation(UdsTestCase):
    @tests('SWS_DM_00657', 'SWS_DM_00658', 'SWS_DM_00659', 'SWS_DM_00664', 'SWS_DM_00665', 'SWS_DM_00666', 'SWS_DM_00667', 'SWS_DM_00911', 'SWS_DM_01030', 'SWS_DM_01031')
    def test_DTCInformation_PrimaryMemory(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DTCInformation in PrimaryMemory is set correctly.

        Procedure
        ~~~~~~~~~

        Cause fail event and check that event status linked to DTC 0xABCDEF is changeed correctly.

        Verification
        ~~~~~~~~~~~~

        Event status linked to DTC 0xABCDEF is checked that it's 50 right after initializing DTCInformation.
        Event status linked to DTC 0xABCDEF is checked that it's 27 (TestFailedThisOperationCycle is set) after causing fail event.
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

        test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='11', f_DTC='AB CD EF', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x50

        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='11', f_DTC='AB CD EF', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='11', f_DTC='AB CD EF', f_expected_status='27'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x27

    @tests('SWS_DM_00664', 'SWS_DM_00666', 'SWS_DM_00911', 'SWS_DM_01030')
    def test_DTCInformation_UserDefinedMemory000(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DTCInformation in UserDefinedMemory000 is set correctly.

        Procedure
        ~~~~~~~~~

        Cause fail event and check that event status linked to DTC 0xBCDEFA is changeed correctly.

        Verification
        ~~~~~~~~~~~~

        Event status linked to DTC 0xBCDEFA is checked that it's 50 right after initializing DTCInformation.
        Event status linked to DTC 0xBCDEFA is checked that it's 27 (TestFailedThisOperationCycle is set) after causing fail event.
        '''
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF 00'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='13', f_DTC='BC DE FA', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xBCDEFA. expected state: 0x50

        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='13', f_DTC='BC DE FA', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='13', f_DTC='BC DE FA', f_expected_status='27'), msg=test_step ) #  Call GetDTCInformation for DTC 0xBCDEFA. expected state: 0x27

    @tests('SWS_DM_00664', 'SWS_DM_00666', 'SWS_DM_00911', 'SWS_DM_01030')
    def test_DTCInformation_UserDefinedMemory255(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DTCInformation in UserDefinedMemory255 is set correctly.

        Procedure
        ~~~~~~~~~

        Cause fail event and check that event status linked to DTC 0xCDEFAB is changeed correctly.

        Verification
        ~~~~~~~~~~~~

        Event status linked to DTC 0xCDEFAB is checked that it's 50 right after initializing DTCInformation.
        Event status linked to DTC 0xCDEFAB is checked that it's 27 (TestFailedThisOperationCycle is set) after causing fail event.
        '''
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='14', f_DTC='CD EF AB', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xCDEFAB. expected state: 0x50

        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='14', f_DTC='CD EF AB', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='14', f_DTC='CD EF AB', f_expected_status='27'), msg=test_step ) #  Call GetDTCInformation for DTC 0xCDEFAB. expected state: 0x27

if __name__ == '__main__':
    unittest.main()
