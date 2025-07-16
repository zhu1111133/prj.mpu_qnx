# @copyright 2023-2024 ETAS GmbH. All rights reserved.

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
import lib.dtc_helper as helper

class DtcInformationClear(UdsTestCase):

    @tests('SWS_DM_00900')
    def test_DTCInformation_Clear_PrimaryMemory_MemoryError(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear returns kMemoryError in case there are memory errors while trying to clear all DTCs from the primary memory.

        Procedure
        ~~~~~~~~~

        Prepare event memory for 0001-Primary group
        Corrupt event memory by renaming storage file
        Request clear from application
        Clean up/restore event memory

        Verification
        ~~~~~~~~~~~~

        Verify the DM returns error code according to definition:
            kMemoryError = 0x6f ///<  Errors occurred while clearing the non-volatile memory.

        '''

        folder_name = "0001-demPrimary"

        # if 0001-demPrimary folder does not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demPrimary/master file exists, rename master to master_save.
        test_step = 'Corrupt user memory storage file'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        # Request ClearDTC via TestApp
        test_step = 'Request ClearDTC for demPrimary with id 11'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='11', f_dtc_group='FF FF FF', f_expected_result='6f'), msg=test_step ) # Clear event memory via test application interface

        # rename 0001-demPrimary/master_save to 0001-demPrimary/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demPrimary folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @tests('SWS_DM_00900')
    def test_DTCInformation_Clear_UserDefinedMemory_MemoryError(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear returns kMemoryError in case there are memory errors while trying to clear all DTCs from an user defined memory.

        Procedure
        ~~~~~~~~~

        Prepare event memory for 0001-demUser000 group
        Corrupt event memory by renaming storage file
        Request clear from application.
        Clean up/restore event memory

        Verification
        ~~~~~~~~~~~~

        Verify the DM returns error code according to definition:
            kMemoryError = 0x6f ///<  Errors occurred while clearing the non-volatile memory.

        '''

        folder_name = "0001-demUser000"

        # if 0001-demUser000 folder does not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demUser000/master file exists, rename master to master_save.
        test_step = 'Corrupt user memory storage file'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        # Request ClearDTC via TestApp
        test_step = 'Request ClearDTC for demUser000 with id 13'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='13', f_dtc_group='FF FF FF', f_expected_result='6f'), msg=test_step ) # Clear event memory via test application interface

        # rename 0001-demUser000/master_save to 0001-demUser000/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demUser000 folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @tests('SWS_DM_00562', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00032')
    def test_DTCInformation_Clear_PrimaryMemory(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear is executed successfully and primary event memory is cleared.

        Procedure
        ~~~~~~~~~

        Clear primary event memory.
        Restart OC.
        Cause fail event.
        Verify DTC entry.
        Request clear from application.

        Verification
        ~~~~~~~~~~~~

        Verify that Clear returns kNoError.
        Verify monitor is kClear.
        Verify emtpy primary event memory.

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

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'verify_initMonitor'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='01'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='11', f_DTC='AB CD EF', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='11', f_DTC='AB CD EF', f_expected_status='65'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x27

        # Request ClearDTC via TestApp
        test_step = 'Request ClearDTC'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='11', f_dtc_group='FFFFFF', f_expected_result='00'), msg=test_step ) # Clear event memory via test application interface

        test_step = 'Wait_until_clearing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_kClear'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        # test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='11', f_DTC='AB CD EF', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x50

    @tests('SWS_DM_00562', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00032')
    def test_DTCInformation_Clear_UserDefinedMemory000(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear is executed successfully and user defined event memory is cleared.

        Procedure
        ~~~~~~~~~

        Clear user defined event memory.
        Restart OC.
        Cause fail event.
        Verify DTC entry.
        Request clear from application.

        Verification
        ~~~~~~~~~~~~

        Verify that Clear returns kNoError.
        Verify monitor is kClear.
        Verify emtpy user defined event memory.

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

        test_step = 'verify_initMonitor'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa", f_expected_status='01'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='13', f_DTC='BC DE FA', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='13', f_DTC='BC DE FA', f_expected_status='27'), msg=test_step ) #  Call GetDTCInformation for DTC 0xBCDEFA. expected state: 0x27

        # Request ClearDTC via TestApp
        test_step = 'Request ClearDTC'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='13', f_dtc_group='FF FF FF', f_expected_result='00'), msg=test_step ) # Clear event memory via test application interface

        test_step = 'Wait_until_clearing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_kClear'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa", f_expected_status='00'), msg=test_step )

        # test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='13', f_DTC='BC DE FA', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x50

    @tests('SWS_DM_00562', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00032')
    def test_DTCInformation_Clear_UserDefinedMemory255(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear is executed successfully and user defined event memory is cleared.

        Procedure
        ~~~~~~~~~

        Clear user defined event memory.
        Restart OC.
        Cause fail event.
        Verify DTC entry.
        Request clear from application.

        Verification
        ~~~~~~~~~~~~

        Verify that Clear returns kNoError.
        Verify monitor is kClear.
        Verify emtpy user defined event memory.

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

        test_step = 'verify_initMonitor'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab", f_expected_status='01'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'verify_DTC_status_changed_notification_trigger'
        self.assertTrue( DiaTestAppManager(self.netConfig).verify_DTC_status_changed_notification(f_id='14', f_DTC='CD EF AB', f_expected_status='27'), msg=test_step ) # expected state: 0x27

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='14', f_DTC='CD EF AB', f_expected_status='27'), msg=test_step ) #  Call GetDTCInformation for DTC 0xCDEFAB. expected state: 0x27

        # Request ClearDTC via TestApp
        test_step = 'Request ClearDTC'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='14', f_dtc_group='FFFFFF', f_expected_result='00'), msg=test_step ) # Clear event memory via test application interface

        test_step = 'Wait_until_clearing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_kClear'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab", f_expected_status='00'), msg=test_step )

        # test_step = 'Verify_event_status_is_initial'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_verify_event_status(f_id='14', f_DTC='CD EF AB', f_expected_status='50'), msg=test_step ) #  Call GetDTCInformation for DTC 0xABCDEF. expected state: 0x50

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00033')
    def test_DTCInformation_Clear_WrongDTC(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear returns kWrongDtc if dtc_group is not equal to GroupOfAllDTCs.

        Procedure
        ~~~~~~~~~

        Request clear from application with dtc_group different of GroupOfAllDTCs.

        Verification
        ~~~~~~~~~~~~

        Verify that Clear returns kWrongDtc.

        '''

        test_step = 'Request ClearDTC'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='14', f_dtc_group='FF FF 33', f_expected_result='70'), msg=test_step ) # Clear event memory via test application interface

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00034')
    def test_DTCInformation_Clear_Busy(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate Clear returns kBusy if it is called while another Clear process is already in progress.

        Procedure
        ~~~~~~~~~

        Request clear from application with 6d expectation (kBusy).
        In the TestApp, 2 threads will execute Clear, the second one being expected to return kBusy.

        Verification
        ~~~~~~~~~~~~

        Verify that Clear returns kBusy.
        '''

        test_step = 'Request ClearDTC'
        self.assertTrue( DiaTestAppManager(self.netConfig).information_request_clearDTC(f_id='14', f_dtc_group='FF FF FF', f_expected_result='6d'), msg=test_step ) # Clear event memory via test application interface


if __name__ == '__main__':
    unittest.main()
