########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
EventMemoryPersistent
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import os
import time
import pytest
import unittest
import lib.utils as utils
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from   lib.dia_dem_log_master_file import DemLogMasterFile
import lib.dia_startup_watcher as dia_startup_watcher
from lib.udstest import UdsTestCase, tests
import BT.ClearDtc.clear_dtc_helper as helper

class EventMemoryPersistent(UdsTestCase):

    def setUp(self):
        '''
        Ensure we have an operation cycle active and a clean EventMemory
        - clear ALL EventMemories
        - Restart Operation Cycle
        '''

        # setup DoIP Client
        super().setUp()

        # Run preparation steps
        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        ## Check if we reset everything
        # Subfunction 03 (ReportSnapshotIdentification): Answer: no DTCs, no RecNo, no Records
        test_step = 'ReadDTC subfunction 03 -- we expect no DTCs, no RecNo, no Records'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'03',f_ExpectedResponseString='59 03'), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect for all DTC status 0x50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation( self.dc,'02 FF',
                                                f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                                                msg=test_step)

        test_step = 'Verify_UserDefined_DTCInformation_Cleared'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='17', parameter='FF 00', expectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
            msg=test_step
        )

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart( f_id = '12' ), msg = test_step )


    def tearDown(self):
        '''
        Ensure we have a clean EventMemory at the end of this test.
        - clear ALL EventMemories
        '''

        print("tearDown")
        ##
        ## Clear Event Memory after the test
        ##
        test_step = 'ClearDTC'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF', f_ExpectedResponseString = '54' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        ## Check if we reset everything
        # Subfunction 03 (ReportSnapshotIdentification): Answer: no DTCs, no RecNo, no Records
        test_step = 'ReadDTC subfunction 03 -- we expect no DTCs, no RecNo, no Records'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'03',f_ExpectedResponseString='59 03'), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect for all DTC status 0x50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation( self.dc,'02 FF',
                                                f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                                                msg=test_step
        )

        # tear down DoIP Client
        super().tearDown()

    # DID 61823 (0xF17F)
    F17F_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 01 01'

    # DID 61840 (0xF190)
    F190_DATA = '00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 02 '\
                '03'

    # DID 61456 (0xF010)
    F010_DATA = '00 02 01 00 03 06 06'

    # DID 61825 (0xF181)
    F181_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
                '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
                '00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 '\
                '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
                '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
                '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
                '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
                '00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 '\
                '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
                '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
                '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
                '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
                '00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 '\
                '01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 '\
                '02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 '\
                '00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 '\
                '02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 '\
                '00 02 01 00 02 01 00 02'

    # DID 61842 (0xF192)
    F192_DATA = '01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 20'

    @tests('SWS_DM_00148','SWS_AUTOSAR_DIAGNOSTICS_EXT_00010')
    def test_EventMemoryPersistentWithEcuReset(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that TripCounter, OperationCycles and snapshot data information has been stored at ECU reset.
        Check, that the trip counter and operation cycles are re-stored from persistent memory without resetting it.

        Procedure
        ~~~~~~~~~

        Start with a cleared DEM. Provoke some test failed information. Among others the DTC 0x123456 has a threshold of 2.
        For this DID the trip counter should become 1 after an operation cycle restart.

        Verification
        ~~~~~~~~~~~~

        Provoke a soft ECU reset and read the error memory. Check that TripCounter is 1 for DTC 0x123456.
        Also check that snapshot data has been written and that the OperationCycles which had been active before,
        are again active and that those OperationCycles which had been inactive before, are again inactive.
        Note that the soft ECU reset terminates the system and restarts it. There does not remain any data in caches or structures.
        Only the file will hold persisted data.


        Test Execution
        --------------
        '''

        file_name_primary = "0001-demPrimary"
        file_name_user_defined = "0001-demUser000"

        # --- Initialize

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup for ucm process'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        # Test if 0001-demPrimary/master file already exists. It should exist, because ClearDTC had been called before.
        test_step = 'Check that 0001-demPrimary/master file exists'
        masterfile_after_clear = DemLogMasterFile(self.netConfig, file_name_primary)
        self.assertTrue(masterfile_after_clear.is_initialized(), msg=test_step)

        test_step = 'Check that 0001-demPrimary/master file only contains cleared DTCs'
        print(f"len {masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {masterfile_after_clear.get_printable_content()}")
        self.assertTrue(masterfile_after_clear.contains_only_cleared_dtc(6), msg=test_step)

        test_step = 'Check that tripCounter is 0 for second DTC (0x123456)'
        self.assertTrue(masterfile_after_clear.getIntEntryAtIndex(21) == 0x50 and masterfile_after_clear.getIntEntryAtIndex(22) == 0x0, msg=test_step)

        # --- Fail event

        test_step = 'Cause_fail_event_for_Primary_DTC_123456_THRESHOLD_is_2'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Cause_fail_event_for_Primary_DTC_321654_THRESHOLD_is_1_DidSet_not_Configured'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0E'), msg=test_step )

        test_step = 'Cause_fail_event_UserDefined_DTC_bcdefa_THRESHOLD_is_1'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        # We need to restart the Operation Cycle
        test_step = 'Restart_OperationCycle 0x12'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # --- Check snapshot data

        test_step = 'Verify_Primary_SnapshotData_and_DTC_Status_Before_ECUReset'
        expected_response_string = ' '.join([
            '59 04',
            '12 34 56 65',
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA,
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='04', parameter='12 34 56 FF',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_Primary_SnapshotData_and_DTC_Status_Before_ECUReset_DidSet_not_Configured'
        expected_response_string = ' '.join([
            '59 04',
            '32 16 54 6D'
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='04', parameter='32 16 54 FF',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_Before_ECUReset'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 65',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])

        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='18', parameter='BC DE FA FF 00',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )

        # --- Soft reset

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = "Soft reset security level unlocked and positive response"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig), msg=test_step)

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        # Test if DemGeneralInfo/master file exists. It should exist.
        test_step = 'Check that DemGeneralInfo/master file exists'
        general_info_file = DemLogMasterFile(self.netConfig, "DemGeneralInfo")
        self.assertTrue(general_info_file.is_initialized(), msg=test_step)

        test_step = 'Check length of DemLogMasterFile sufficient for further tests'
        self.assertTrue(general_info_file.get_content_len() > 64)

        test_step = 'Check that DemGeneralInfo/master file contains Operation Cycle status'
        self.assertTrue(general_info_file.getIntEntryAtIndex(64) == 0x01, msg=test_step)


        # --- Check snapshot data
        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.netConfig, file_name_primary)
        print(f"len {catResult2.get_content_len()} and catResult after adding fake error: {catResult2.get_printable_content()}")
        self.assertFalse(masterfile_after_clear.has_same_content(catResult2), msg=test_step)

        test_step = 'Check that tripCounter is 1 for second DTC (0x123456)'
        self.assertTrue(catResult2.getIntEntryAtIndex(21) == 0x65 and catResult2.getIntEntryAtIndex(22) == 0x1, msg=test_step)

        snapshots = [(0xF190, self.F190_DATA), (0xF17F, self.F17F_DATA), (0xF010, helper.F010_PADDING_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData, expectedNumberOfDTCs=6)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        # TODO: Snapshot data of 'F192' is different before and after reset.
        test_step = 'Verify_Primary_SnapshotData_and_DTC_Status_After_ECUReset'
        expected_response_string = ' '.join([
            '59 04',
            '12 34 56 65',
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='04', parameter='12 34 56 FF',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_Primary_SnapshotData_and_DTC_Status_After_ECUReset_DidSet_not_Configured'
        expected_response_string = ' '.join([
            '59 04',
            '32 16 54 6D'
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='04', parameter='32 16 54 FF',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_After_ECUReset'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 65',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='18', parameter='BC DE FA FF 00',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )


if __name__ == '__main__':
    unittest.main()
