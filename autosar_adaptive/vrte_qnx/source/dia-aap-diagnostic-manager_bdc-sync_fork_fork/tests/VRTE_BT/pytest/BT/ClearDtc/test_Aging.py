# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

"""
ClearDtc
The meaning of the status bits which are checked throughout the following tests is as follows:
   kTestFailed                         = 0x01, ///< bit 0: TestFailed
   kTestFailedThisOperationCycle       = 0x02, ///< bit 1: TestFailedThisOperationCycle
   kPendingDTC                         = 0x04, ///< bit 2: PendingDTC
   kConfirmedDTC                       = 0x08, ///< bit 3: ConfirmedDTC
   kTestNotCompletedSinceLastClear     = 0x10, ///< bit 4: TestNotCompletedSinceLastClear
   kTestFailedSinceLastClear           = 0x20, ///< bit 5: TestFailedSinceLastClear
   kTestNotCompletedThisOperationCycle = 0x40, ///< bit 6: TestNotCompletedThisOperationCycle
   kWarningIndicatorRequested          = 0x80  ///< bit 7: WarningIndicatorRequested

"""

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests
from lib.dia_dem_log_master_file import DemLogMasterFile
import lib.dtc_helper as helper

class ClearDtc_Aging(UdsTestCase):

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

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 000'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 255'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF FF' ), msg = test_step )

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

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 000'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 255'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF FF' ), msg = test_step )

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

    def __init__(self, *args, **kwargs):
        """
        constructor

        - defines folder names for the DEM memory
        - defines variable for result of read master files (self.cat_result)
        - defines a map for the ITCs and their corresponding needed information (most info is a copy of the values from FlatConfig)

        """
        self.folder_name_primary         = "0001-demPrimary"
        self.folder_name_user_defined000 = "0001-demUser000"
        self.folder_name_user_defined255 = "0001-demUser255"
        self.cat_result = { '0001-demPrimary': None, '0001-demUser000': None, '0001-demUser255': None }
        helper.DiagnosticEventDatabase.init_diagnostic_event_database()
        super().__init__(*args, **kwargs)

    def init_aging_test(self):
        '''
        - Setup default
        - Default Session
        - ExtendedSession
        '''
        # send json file to UDSServicesTestpp
        if not ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")):
            print("ERROR: send json file to UdsservicesTestApp FAILED")
            return False

        # change to Default session
        if not utils.VRTE_DiagnosticSession(self.dc, session=0x01):
            print("ERROR: change to default session FAILED")
            return False

        # change to Extended session
        if not utils.VRTE_DiagnosticSession(self.dc, session=0x03):
            print("ERROR: change to extended session failed")
            return False

        # Check that 0001-demPrimary/master file exists and contains only cleared DTCs
        if not self.check_master_file('0001-demPrimary'):
            print('ERROR: check_master_file(\'0001-demPrimary\') FAILED')
            return False

        # Check that 0001-demUser000/master file exists and contains only cleared DTCs
        if not self.check_master_file('0001-demUser000'):
            print('ERROR: check_master_file(\'0001-demUser000\') FAILED')
            return False

        # Check that 0001-demUser255/master file exists and contains only cleared DTCs
        if not self.check_master_file('0001-demUser255'):
            print('ERROR: check_master_file(\'0001-demUser255\') FAILED')
            return False

        # check aging persistency ( AgingThreshold is configured as 2 for ITC7; AgingAllowed=false for ITC8 )
        if not self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x112211_Event": 0x00, "DTC_0x112233_Event": 0x03, "DTC_0x123456_Event": 0x03, "DTC_0x321654_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0xbbccdd_Event": 0x03, "DTC_0xbcdefa_Event": 0x03, "DTC_0xcdefab_Event": 0x02, "DTC_0xefabcd_Event": 0x00, "DTC_0xccddbb_EventWithoutDebouncing": 0x03, "DTC_0x654321_Event": 0x00, "DTC_0x2288EE_Event": 0x00, "DTC_0x2288FF_Event": 0x00 }):
            print('ERROR: check aging persistency in memory layout FAILED')
            return False

        return True

    def check_master_file(self, folder_name):
        '''
        - Test if master file in <folder_name> already exists. It should exist, because ClearDTC had been called before.
        - Check that master file in <folder_name> only contains cleared DTCs
        '''
        self.read_dem_log_files()

        return_value = self.cat_result[folder_name].is_initialized()

        if return_value:
            return_value = self.cat_result[folder_name].contains_only_cleared_dtc()
            if not return_value:
                print(f'ERROR: self.catResult[{folder_name}].contains_only_cleared_dtc() failed')
        else:
            print(f'ERROR: self.catResult[{folder_name}].is_initialized() failed')

        return return_value

    def restart_operation_cycle_persist_error_memory_read_logfiles(self, f_op_cycle_id):
        '''
            - Restart_OperationCycle
            - Force the persistence of current variables into Event Memory
        '''
        if not DiaTestAppManager(self.netConfig).operation_cycle_restart( f_id = f_op_cycle_id ):
            print("ERROR: operation_cycle_restart() failed")
            return False

        if not helper.persist_error_memory(self.dc, self.ssh_client):
            print("ERROR: persist_error_memory() failed")
            return False

        # read dem log files again
        self.read_dem_log_files()

        print('Content of 0001-demPrimary:')
        print(self.cat_result['0001-demPrimary'].get_printable_content())

        print('Content of 0001-demUser000:')
        print(self.cat_result['0001-demUser000'].get_printable_content())

        print('Content of 0001-demUser255:')
        print(self.cat_result['0001-demUser255'].get_printable_content())

        return True

    def check_aging_counter_for_itc_in_memory_layout(self, f_event_short_name, f_compare_value):
        '''
        Determine the aging counter for the ITC with the event short name f_event_short_name.
        '''
        record_number = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_record_number()
        location      = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_location()
        aging_counter = self.cat_result[location].getIntEntryAtIndexOfRecord(2, record_number)
        return_value = (f_compare_value == aging_counter)
        if not return_value:
            print(f'ERROR: f_compare_value ({f_compare_value}) does not fit with aging_counter ({aging_counter}) for f_itc_index ({f_event_short_name})')
        return return_value

    def check_aging_counter_for_dict_of_itc_in_memory_layout(self, f_itc_value_dict):
        '''
        Determine the aging counter for all ITCs in the f_itc_value_dict.
        '''
        return_value = True
        for event_short_name, compare_value in f_itc_value_dict.items():
            if self.check_aging_counter_for_itc_in_memory_layout(event_short_name, compare_value):
                print(f'ITC{event_short_name} fits with compare_value {compare_value} SUCCESS')
            else:
                print(f'ITC{event_short_name} fits with compare_value {compare_value} FAILED')
                return_value = False
        return return_value

    def check_dtc_status_for_dict_of_itc_subfunction_02(self, f_itc_value_dict, f_dtc_status_mask):
        '''
        Call ReadDTCInformation and check if the DTC from the value f_compare_status for all items of f_itc_value_dict
        '''
        return_value = True
        for itc_index, compare_status in f_itc_value_dict.items():
            if self.check_dtc_status_for_itc_subfunction_02(itc_index, f_dtc_status_mask, compare_status):
                print(f'ITC{itc_index} fits with compare_status {compare_status} SUCCESS')
            else:
                print(f'ITC{itc_index} fits with compare_value {compare_status} FAILED')
                return_value = False
        return return_value

    def check_dtc_status_for_itc_subfunction_helper(self, data, part_string_1, part_string_2 ):
        '''
        Helper sub method for request and compare ReadDTCInformation
        '''
        if part_string_2 == '':
            return utils.send_0x19_ReadDTCInformation(self.dc,
                                                          data,
                                                          f_ExpectedResponseString=part_string_1
                                                     )
        else:
            return utils.send_0x19_ReadDTCInformation(self.dc,
                                                          data,
                                                          f_ExpectedResponseString=[ part_string_1,
                                                                                     part_string_2]
                                                     )

    def check_dtc_status_for_itc_subfunction_02(self, f_event_short_name, f_dtc_status_mask, f_compare_status ):
        '''
        Call ReadDTCInformation for subfunction 0x02 (reportDTCByStatusMask) and
        check if the DTC from f_event_short_name has the value f_compare_status
        '''
        subfunction = '02'

        dtc = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_dtc()
        data = subfunction + ' ' + f_dtc_status_mask
        part_string_1 = 'regex(59 ' + subfunction + ' 7F.*)'
        part_string_2 = 'regex(.*' + dtc + ' '  + f_compare_status + '.*)'
        return self.check_dtc_status_for_itc_subfunction_helper(data, part_string_1, part_string_2)


    def check_dtc_status_for_itc_subfunction_04(self, f_event_short_name, f_dtc_snapshot_record_number, f_compare_status, f_compare_snapshot_data ):
        '''
        Call ReadDTCInformation for subfunction 0x04 (reportDTCSnapshotRecordByDTCNumber) and
        check if the DTC from f_event_short_name has the value f_compare_status
        '''
        subfunction = '04'
        dtc = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_dtc()

        data = subfunction + ' ' + dtc + ' ' + f_dtc_snapshot_record_number
        part_string_1 = '59 ' + subfunction + ' ' + dtc + ' ' + f_compare_status
        part_string_2 = ''

        if f_compare_snapshot_data != '':
            part_string_1 = 'regex(59 ' + subfunction + ' ' + dtc + ' ' + f_compare_status + '.*)'
            part_string_2 = 'regex(.*' + f_compare_snapshot_data + '.*)'
        return self.check_dtc_status_for_itc_subfunction_helper(data, part_string_1, part_string_2)

    def check_dtc_status_for_itc_subfunction_06(self, f_event_short_name, f_dtc_ext_data_record_number, f_compare_status, f_compare_snapshot_data ):
        '''
        Call ReadDTCInformation for subfunction 0x06 (reportDTCExtDataRecordByDTCNumber) and
        check if the DTC from f_event_short_name has the value f_compare_status
        '''
        subfunction = '06'
        dtc = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_dtc()

        data = subfunction + ' ' + dtc + ' ' + f_dtc_ext_data_record_number
        part_string_1 = '59 ' + subfunction + ' ' + dtc + ' ' + f_compare_status
        part_string_2 = ''

        if f_compare_snapshot_data != '':
            part_string_1 = 'regex(59 ' + subfunction + ' ' + dtc + ' ' + f_compare_status + '.*)'
            part_string_2 = 'regex(.*' + f_compare_snapshot_data + '.*)'
        return self.check_dtc_status_for_itc_subfunction_helper(data, part_string_1, part_string_2)

    def check_dtc_status_for_itc_subfunction_18(self, f_event_short_name, f_user_def_dtc_snapshot_record_number, f_memory_selection, f_compare_status, f_compare_snapshot_data ):
        '''
        Call ReadDTCInformation for subfunction 0x18 and
        check if the DTC from f_event_short_name has the value f_compare_status
        '''
        subfunction = '18'
        dtc = helper.DiagnosticEventDatabase.get_diagnostic_event(f_event_short_name).get_dtc()

        data = subfunction + ' ' + dtc + ' ' + f_user_def_dtc_snapshot_record_number + ' ' + f_memory_selection
        part_string_1 = '59 ' + subfunction + ' ' + f_memory_selection + ' ' + dtc + ' ' + f_compare_status
        part_string_2 = ''

        if f_compare_snapshot_data != '':
            part_string_1 = 'regex(59 ' + subfunction + ' ' + f_memory_selection + ' ' + dtc + ' ' + f_compare_status + '.*)'
            part_string_2 = 'regex(.*' + f_compare_snapshot_data + '.*)'
        return self.check_dtc_status_for_itc_subfunction_helper(data, part_string_1, part_string_2)

    def generate_fail_event(self, f_list_of_event_short_name):
        '''
        Generate a fail event for each ITC in f_list_of_event_short_name.
        '''
        return_value = True
        for event_short_name in f_list_of_event_short_name:
            if helper.cause_fail_event(f_net_config= self.netConfig, f_event_short_name= event_short_name):
                print(f'cause fail event for ITC{event_short_name} SUCCESS')
            else:
                print(f'cause fail event for ITC{event_short_name} FAILED')
                return_value = False
        if not utils.VRTE_SleepFor(self.dc, seconds=1):
           print("ERROR: sleep failed")
           return_value = False
        return return_value

    def generate_passed_event(self, f_list_of_event_short_name):
        '''
        Generate a passed event for each ITC in f_list_of_event_short_name.
        '''
        return_value = True
        for event_short_name in f_list_of_event_short_name:
            if helper.cause_passed_event(f_net_config= self.netConfig, f_event_short_name = event_short_name):
                print(f'cause passed event for ITC{event_short_name} SUCCESS')
            else:
                print(f'cause passed event for ITC{event_short_name} FAILED')
                return_value = False
        if not utils.VRTE_SleepFor(self.dc, seconds=1):
           print("ERROR: sleep failed")
           return_value = False
        return return_value

    def read_dem_log_files(self):
        '''
           - read the content of "0001-demPrimary" and store it in self.cat_result['0001-demPrimary']
           - print out the content to console

           - read the content of "0001-demUser000" and store it in self.catResult_user_defined000
           - print out the content to console
        '''
        self.cat_result['0001-demPrimary'] = DemLogMasterFile(self.ssh_client, self.folder_name_primary)
        print(f"len {self.cat_result['0001-demPrimary'].get_content_len()} and catResult after a passed OperationCycle: {self.cat_result['0001-demPrimary'].get_printable_content()}")

        self.cat_result['0001-demUser000'] = DemLogMasterFile(self.ssh_client, self.folder_name_user_defined000)
        print(f"len {self.cat_result['0001-demUser000'].get_content_len()} and catResult of user defined memory 0000 after a passed OperationCycle: {self.cat_result['0001-demUser000'].get_printable_content()}")

        self.cat_result['0001-demUser255'] = DemLogMasterFile(self.ssh_client, self.folder_name_user_defined255)
        print(f"len {self.cat_result['0001-demUser255'].get_content_len()} and catResult of user defined memory 0255 after a passed OperationCycle: {self.cat_result['0001-demUser255'].get_printable_content()}")


    @tests('SWS_DM_00240', 'SWS_DM_00241', 'SWS_DM_00243', 'SWS_DM_00239', 'SWS_DM_00237', 'SWS_DM_01264', 'SWS_DM_01265', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00026')
    def test_0x14_ClearDtc_TestAgingCounter_StartInNonConfirmedState(self):
        '''

        Test Design
        -----------

        Goal
        ~~~~

        Validate that AgingCounter is handled, persisted and cleared correctly.

        Procedure
        ~~~~~~~~~

        Set three DTCs to failed. This should reset the AgingCounters.
        Afterwards let one DTC pass 3 times, such that the AgingCounter reaches its threshold.
        This should lead to the effect, that the DTC is removed again. One of the other DTCs (called
        the second DTC in the following), which is configured as AgingRequiresTestedCycle = true
        shall not be affected. The third DTC, which is configured as AgingRequiresTestedCycle = false,
        will reach the aging threshold together with the explicitly passed first DTC.
        The second DTC will also be set to passed explicitly, such that it also reaches the aging threshold
        one operation cycle later. Since the second DTC is configured to StatusBitHandlingTestFailedSinceLastClear=AGING_AND_DISPLACEMENT,
        the corresponding status bit 0x20 will be removed then, while this bit is not removed for the
        first DTC which is configured as StatusBitHandlingTestFailedSinceLastClear=NORMAL.

        I.e.:
        Report failed
        OperationCycle.ReStart()
        Report passed
        OperationCycle.Restart()
        Report passed
        OperationCycle.Restart()
        Report passed
        OperationCycle.Restart()
        Now the AgingCounter of the first and third DTC has reached the threshold value and the snapshot and extended data of the failed DTC can be removed.
        Also confirmed bit (and dependent on configuration also TestFailedSinceLastClear bit) of the failed DTC are reset.
        Note that the reset of the confirmed bit is not visible in this test since the confirmed bit has never been set before.
        The snapshot data shall not be present anymore.
        Report passed for the second DTC
        OperationCycle.Restart()
        Now also the second DTC reached its threshold. Its snapshot data is removed and the status bits do not contain the TestFailedSinceLastClear bit anymore.

        Verification
        ~~~~~~~~~~~~

        Test that the status bits for the first DTC are reset after 3 passes and that snapshot and extended data is cleared.
        Also test that the second DTC is not reset and it still contains snapshot data.
        Test the AgingCounter is persisted correctly.
        Let the second DTC pass one operation cycle later and test that the handling of StatusBitTestFailedSinceLastClear is correct.
        The correct handling of AgingRequiresTestedCycle is implicitly tested by different behaviour of the second and third DTC.

        '''
        test_step = 'Initialize Test'
        self.assertTrue(self.init_aging_test(), msg=test_step)

        test_step = 'Cause fail event for ITC3, ITC5 and ITC7'
        self.assertTrue(self.generate_fail_event({"DTC_0x123456_Event","DTC_0xabcdef_Event","DTC_0xbcdefa_Event"}), msg=test_step )

        # check status of ITC3 and ITC5
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for ITC3 and ITC5. It is important that testFailedSinceLastClear and testFailedThisOperationCycle are set to True.'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '27', "DTC_0xabcdef_Event": '27'}, 'FF'), test_step)

        # We restart the Operation Cycle and expect that pendingDTC is still set for ITC3
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        # Check AgingCounter persistency after a failed OperationCycle
        test_step = 'Check that agingCounter has not changed after a failed Operation Cycle for ITC3, ITC5 and ITC7'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0xbcdefa_Event": 0x03}), msg=test_step)

        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        # 0x65 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 04 -- we expect 0x65 for ITC3 and snapshot data. Important is that snapshot data are existing for ITC3.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '65', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        # 1st PASSED
        test_step = '(1) Generate PASSED entry for ITC3 to skip some status bits)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event"}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        # 0x24 =                                             testFailedSinceLastClear (0x20) | pendingDTC (0x04)
        # 0x65 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 02 -- we expect 0x24 for ITC3 and 0x65 for ITC5. Important is that testNotCompletedThisOperatingCycle and testFailed is different.'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '24', "DTC_0xabcdef_Event": '65'}, 'FF'), test_step)

        test_step = 'Restart_OperationCycle (DEM_POWER) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '12') )

        # Aspect of SWS_DM_00241
        test_step = 'Check that agingCounter is not changed, because the agingCycle is irrelevant'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0xbcdefa_Event": 0x03}), msg=test_step)

        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        # Aspect of SWS_DM_00241 and SWS_DM_01265
        test_step = 'Check that agingCounter is decreased after the previous PASSED Operation Cycle for ITC3 and ITC5 but not for ITC7 because the corresponding DTC for ITC6 requires a tested cycle.'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x02, "DTC_0xabcdef_Event": 0x02, "DTC_0xbcdefa_Event": 0x03}), msg=test_step)

        # 2nd PASSED
        test_step = '(2) Generate PASSED entry for ITC3 and ITC7)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event","DTC_0xbcdefa_Event"}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        # 0x20 =                                             testFailedSinceLastClear (0x20)
        # 0x65 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 02 -- we expect 0x20 for ITC3 and 0x65 for ITC5. Important is that the status bits are different between ITC3 and ITC5.'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '20', "DTC_0xabcdef_Event": '65'}, 'FF'), test_step)

        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is decreased again after the previous PASSED Operation Cycle for ITC3 and ITC5 and also for ITC7.'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x01, "DTC_0xabcdef_Event": 0x01, "DTC_0xbcdefa_Event": 0x02}), msg=test_step)

        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 04 -- we expect 0x60 for ITC3 and snapshot data is still there.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '60', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        # 3rd PASSED
        test_step = '(3) Generate PASSED entry for ITC3 and ITC7)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event","DTC_0xbcdefa_Event"}), msg=test_step)

        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        # 0x20 =                                             testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 04 -- we expect 0x20 for ITC3 and snapshot data because operation cycle is not complete yet.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '20', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        # Aspect of SWS_DM_00241
        test_step = 'Check that agingCounter is reset to initial value (i.e. threshold=3) for ITC3 and ITC5 and has changed for ITC7 because of a tested cycle'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0xbcdefa_Event": 0x01}), msg=test_step)

        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0x00
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x60 and snapshot data for ITC7. Important is that the snapshot data is still there.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xbcdefa_Event", 'FF', '00', '60', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

        # Aspect of SWS_DM_00241
        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        test_step = 'ReadDTC subfunction 04 -- we expect 0x60 for ITC3 and we expect that its snapshot data has been deleted.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '60', ''), msg=test_step )

        test_step = '(4) Generate PASSED entry for ITC3 and ITC7)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event","DTC_0xbcdefa_Event"}), msg=test_step)

        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        test_step = 'ReadDTC subfunction 04 -- we expect 0x20 for ITC3 (because the TestFailedSinceLastClear bit is still present due to statusBitHandlingTestFailedSinceLastClear==NORMAL)'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '20', ''), msg=test_step )

        # Perform one more operation cycle to check that ITC 7 handles the TestFailedSinceLastClear bit differently when reaching the aging threshold
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter has changed for ITC3 and ITC5 and has been reset to 3 (after reaching the threshold) for ITC7'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x02, "DTC_0xabcdef_Event": 0x02, "DTC_0xbcdefa_Event": 0x03}), msg=test_step)

        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0x00
        test_step = 'ReadDTC subfunction 18 -- we expect 0x40 (because the TestFailedSinceLastClear bit is not present anymore due to statusBitHandlingTestFailedSinceLastClear==AGING_AND_DISPLACEMENT) and no snapshot data for ITC7'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xbcdefa_Event", 'FF', '00', '40', ''), msg=test_step)

        # Aspect of SWS_DM_00243. TestFailedSinceLastClear bit is not reset for ITC3
        # Subfunction 04 (reportDTCSnapshotRecordByDTCNumber) for checking snapshot data
        test_step = 'ReadDTC subfunction 04 -- we expect 0x60 for ITC3 and that the snapshot data is still cleared.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '60', ''), msg=test_step )

        test_step = '(4) Generate PASSED entry for ITC7)'
        self.assertTrue(self.generate_passed_event({"DTC_0xbcdefa_Event"}), msg=test_step)

        # Perform one more operation cycle to check that the aging counter of ITC 7 does not change anymore, because the TestFailedSinceLastClear bit is false
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter has not changed for ITC7, but for ITC3 and ITC5'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x01, "DTC_0xabcdef_Event": 0x01, "DTC_0xbcdefa_Event": 0x03}), msg=test_step)

        # Aspect of SWS_DM_00243. TestFailedSinceLastClear bit is reset for ITC7. SWS_DM_01264
        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0x00
        test_step = 'ReadDTC subfunction 18 -- we expect 0x40 and no snapshot data for ITC7'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xbcdefa_Event", 'FF', '00', '40', ''), msg=test_step)

    @tests('SWS_DM_00240', 'SWS_DM_00241', 'SWS_DM_00243', 'SWS_DM_00239', 'SWS_DM_00237', 'SWS_DM_01264', 'SWS_DM_01265', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00026')
    def test_0x14_ClearDtc_TestAgingCounter_StartInConfirmedStateWithIntermediateFail(self):
        '''

        Test Design
        -----------

        Goal
        ~~~~

        Validate that AgingCounter is handled, persisted and cleared correctly.

        Procedure
        ~~~~~~~~~

        Set some DTCs to failed three, two or one times (depending on their configured confirmation thresholds)
        to ensure that the DTCs are confirmed. This should reset the AgingCounters.
        Afterwards let one of the DTCs pass 3 times, such that the AgingCounter reaches its threshold.
        This should lead to the effect, that the DTC is removed again. All other DTCs should still be present,
        except that agingRequiresTestedCycle is false for them.
        I.e.:
        Report failed
        OperationCycle.ReStart()
        Report failed
        OperationCycle.ReStart()
        Report failed
        OperationCycle.ReStart(). Now confirmed bit is set.
        Report passed
        OperationCycle.Restart()
        Report passed
        OperationCycle.Restart()
        Report failed
        OperationCycle.ReStart(). Now AgingCounter is reset
        Report passed
        OperationCycle.Restart()
        Report passed
        OperationCycle.Restart()
        Report passed
        OperationCycle.Restart()
        Now the AgingCounter has reached the threshold value and the snapshot and extended data of the failed DTC can be removed.
        Also confirmed bit (and dependent on configuration also TestFailedSinceLastClear bit) of the failed DTC are reset.

        Verification
        ~~~~~~~~~~~~

        Test that the status bits for the DTC are reset after 3 consecutive passes and that snapshot and extended data is cleared.
        Test that other DTCs are also affected, because of agingRequiresTestedCycle = false.
        Test the AgingCounter is persisted correctly.
        '''
        test_step = 'Initialize Test'
        self.assertTrue(self.init_aging_test(), msg=test_step)

        test_step = 'Cause fail event for ITC3, ITC5 and ITC4'
        self.assertTrue(self.generate_fail_event({"DTC_0x123456_Event","DTC_0xabcdef_Event","DTC_0x321654_Event"}), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for ITC3 and ITC58 and 0x2F for ITC4, because ITC4 only needs one fail event to be confirmed while ITC3 needs 3 and ITC5 needs 2 fail events'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '27', "DTC_0xabcdef_Event": '27', "DTC_0x321654_Event": '2F'}, 'FF'), test_step)

        # We restart the Operation Cycle and expect that pendingDTC is still set for ITC3
        test_step = 'Restart_OperationCycle and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is not changed after a failed Operation Cycle for ITC3, ITC5 and ITC4'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0x321654_Event": 0x03}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for ITC3 and ITC5, 0x6D for ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '65', "DTC_0xabcdef_Event": '65', "DTC_0x321654_Event": '6D'}, 'FF'), test_step)

        test_step = 'Cause fail event for ITC3 and ITC5'
        self.assertTrue(self.generate_fail_event({"DTC_0x123456_Event","DTC_0xabcdef_Event"}), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for ITC3, 0x2F for ITC5 and 0x6D for ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '27', "DTC_0xabcdef_Event": '2F', "DTC_0x321654_Event": '6D'}, 'FF'), test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3
        test_step = 'Restart_OperationCycle'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is not changed after a failed Operation Cycle for ITC3 and ITC5 but ITC4 has changed because it does not require a tested cycle and did not fail'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x03, "DTC_0x321654_Event": 0x02}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for ITC3 and 0x6D for ITC5 and ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '65', "DTC_0xabcdef_Event": '6D', "DTC_0x321654_Event": '6D'}, 'FF'), test_step)

        test_step = 'ReadDTC subfunction 04 -- we expect 0x65 for ITC3 and we expect snapshot data'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '65', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        test_step = 'Cause fail event for ITC3'
        self.assertTrue(self.generate_fail_event({"DTC_0x123456_Event"}), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x2F for ITC3 and 0x6D for ITC5 and ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '2F', "DTC_0xabcdef_Event": '6D', "DTC_0x321654_Event": '6D'}, 'FF'), test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3
        test_step = 'Restart_OperationCycle'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is not changed after a failed Operation Cycle for ITC3 but decreased for ITC5 and ITC4'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x02, "DTC_0x321654_Event": 0x01}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x6D for ITC3, ITC5 and ITC4, i.e. the confirmed bit is set for all ITCs'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '6D', "DTC_0xabcdef_Event": '6D', "DTC_0x321654_Event": '6D'}, 'FF'), test_step)

        test_step = 'ReadDTC subfunction 04 -- we expect 0x6D and snapshot data for ITC3'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '6D', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect 0x6D for ITC3 and we expect extended data'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x123456_Event", 'FF', '6D', 'AA BB BB CC CC CC CC DD'), msg=test_step )

        test_step = 'Generate FAILED entry for ITC5 to check if its aging counter is reset to 3'
        self.assertTrue(self.generate_fail_event({"DTC_0xabcdef_Event"}), msg=test_step)

        test_step = 'Generate second PASSED entry to skip some status bits)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event"}), msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is back to false for ITC 3
        test_step = 'Restart_OperationCycle'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is decreased after the Operation Cycle for ITC3 and ITC4. For ITC4 it is decreased to 0 and then reset to 3. For ITC5 it is reset to 3 because of the fail event'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x02, "DTC_0xabcdef_Event": 0x03, "DTC_0x321654_Event": 0x03}), msg=test_step)

        test_step = 'ReadDTC subfunction 04 -- we expect 0x65 without snapshot data for ITC4, i.e. confirmed bit is deleted. TestFailedSinceLastClear bit is still present, because StatusBitHandlingTestFailedSinceLastClear=NORMAL'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x321654_Event", 'FF', '65', ''), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect status 0x68 for ITC2 and 0x6D for ITC5 and ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '68', "DTC_0xabcdef_Event": '6D', "DTC_0x321654_Event": '65'}, 'FF'), test_step)

        # Note that it is not necessary to generate a passed event, because the three tested ITCs do not require a tested cycle.
        test_step = 'Generate second PASSED entry to skip some status bits)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event"}), msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is back to false for ITC 3
        test_step = 'Restart_OperationCycle'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is decreased after the previous PASSED Operation Cycle for ITC3, ITC5 and ITC4'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x01, "DTC_0xabcdef_Event": 0x02, "DTC_0x321654_Event": 0x02}), msg=test_step)

        test_step = 'Generate third PASSED entry to skip some status bits)'
        self.assertTrue(self.generate_passed_event({"DTC_0x123456_Event"}), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x28 for ITC3 and 0x6D for ITC5 and 0x65 for ITC4'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0x123456_Event": '28', "DTC_0xabcdef_Event": '6D', "DTC_0x321654_Event": '65'}, 'FF'), test_step)

        test_step = 'ReadDTC subfunction 04 -- we expect 0x28 for ITC3 and we expect snapshot data'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '28', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect 0x28 for ITC3 and we expect extended data'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x123456_Event", 'FF', '28', 'AA BB BB CC CC CC CC DD'), msg=test_step )

        # We restart the Operation Cycle and expect that DTCPending is back to false for ITC 3
        test_step = 'Restart_OperationCycle'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        test_step = 'Check that agingCounter is reset to initial value (i.e. threshold=3) for ITC3 and decreased for ITC5 and ITC4.'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0x123456_Event": 0x03, "DTC_0xabcdef_Event": 0x01, "DTC_0x321654_Event": 0x01}), msg=test_step)

        test_step = 'ReadDTC subfunction 04 -- we expect 0x60 without snapshot data for ITC3, because confirmed bit is deleted and TestFailedSinceLastClear bit is still present, because StatusBitHandlingTestFailedSinceLastClear=NORMAL'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0x123456_Event", 'FF', '60', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect 0x60 without extended data for ITC3'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x123456_Event", 'FF', '60', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 04 -- we expect 0x6D with snapshot data for ITC5'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_04("DTC_0xabcdef_Event", 'FF', '6D', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step )

    @tests('SWS_DM_00237', 'SWS_DM_00241')
    def test_0x14_ClearDtc_TestAgingCounter_NoAging_DifferentAgingCycle(self):
        '''

        Test Design
        -----------

        Goal
        ~~~~

        Validate that AgingCounter is handled, persisted and cleared correctly for DTCs with different configured attributes.

        Procedure
        ~~~~~~~~~

        Select 1st DTC with AgingCycle = DEM_POWER.
        Select 2nd DTC with AgingAllowed = false.
        Set both DTCs to failed. This should reset the AgingCounters.
        Let both DTCs pass, and restart DEM_IGNITION Operation Cycle. AgingCounters are not impacted with irrelevant AgingCycle.
        Afterwards let both DTCs pass 2 times with DEM_POWER Operation Cycle restarted, such that the AgingCounter reaches its threshold.
        This should lead to the effect, that the 1st DTC is removed. The 2nd DTC, which is configured as AgingAllowed = false, is not impacted.

        Verification
        ~~~~~~~~~~~~

        Test that the status bits for the first DTC are reset after 2 passes and that snapshot and extended data is cleared.
        Test that the second DTC is not reset and it still contains snapshot data.
        Test the AgingCounter is persisted correctly.

        '''
        test_step = 'Initialize Test'
        self.assertTrue(self.init_aging_test(), msg=test_step)

        test_step = 'Cause fail event for ITC8 and ITC9'
        self.assertTrue(self.generate_fail_event({"DTC_0xcdefab_Event","DTC_0xefabcd_Event"}), msg=test_step )

        # check status of ITC8 and ITC9
        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0xFF and 0x00
        # 0x27 =                                            testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailedThisOperationCycle (0x02) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x27 and snapshot data for ITC8'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xcdefab_Event", 'FF', 'FF', '27', 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06'), msg=test_step)

        test_step = 'ReadDTC subfunction 18 -- we expect 0x27 and snapshot data for ITC9'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xefabcd_Event", 'FF', '00', '27', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

        # We restart the Operation Cycle
        test_step = 'Restart_OperationCycle (DEM_POWER) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '12') )

        # Check AgingCounter persistency after a failed OperationCycle
        test_step = 'Check that agingCounter has not changed after a failed Operation Cycle for ITC8, and still set as 0x00 for ITC9 because aging is not allowed for ITC9'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0xcdefab_Event": 0x02, "DTC_0xefabcd_Event": 0x00}), msg=test_step)

        # check status of ITC8 and ITC9
        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0xFF and 0x00
        # 0x65 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x65 and snapshot data for ITC8'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xcdefab_Event", 'FF', 'FF', '65', 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06'), msg=test_step)

        test_step = 'ReadDTC subfunction 18 -- we expect 0x65 and snapshot data for ITC9'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xefabcd_Event", 'FF', '00', '65', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

        # 1st PASSED
        test_step = '(1) Generate PASSED entry for ITC8 and ITC9'
        self.assertTrue(self.generate_passed_event({"DTC_0xcdefab_Event","DTC_0xefabcd_Event"}), msg=test_step)

        # check status of ITC8 and ITC9
        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0xFF and 0x00
        # 0x24 =                                             testFailedSinceLastClear (0x20) | pendingDTC (0x04)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x24 and snapshot data for ITC7'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xcdefab_Event", 'FF', 'FF', '24', 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06'), msg=test_step)

        test_step = 'ReadDTC subfunction 18 -- we expect 0x24 and snapshot data for ITC8'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xefabcd_Event", 'FF', '00', '24', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '0e') )

        # Aspect of SWS_DM_00241
        test_step = 'Check that agingCounter is not changed, because the agingCycle is irrelevant'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0xcdefab_Event": 0x02, "DTC_0xefabcd_Event": 0x00}), msg=test_step)

        test_step = 'Restart_OperationCycle (DEM_POWER) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '12') )

        # Aspect of SWS_DM_00241
        test_step = 'Check that agingCounter is decreased after the previous PASSED Operation Cycle for ITC8, but still set as 0x00 for ITC8 because aging is not allowed for ITC9.'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0xcdefab_Event": 0x01, "DTC_0xefabcd_Event": 0x00}), msg=test_step)

        # 2nd PASSED
        test_step = '(2) Generate PASSED entry for ITC8 and ITC9'
        self.assertTrue(self.generate_passed_event({"DTC_0xcdefab_Event","DTC_0xefabcd_Event"}), msg=test_step)

        # check status of ITC8 and ITC9
        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0xFF and 0x00
        # 0x20 =                                             testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x20 and snapshot data for ITC8 because operation cycle is not complete yet.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xcdefab_Event", 'FF', 'FF', '20', 'F1 91 00 02 01 00 03 06 06 00 02 01 00 03 06 06'), msg=test_step)

        test_step = 'ReadDTC subfunction 18 -- we expect 0x20 and snapshot data for ITC9 because operation cycle is not complete yet.'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xefabcd_Event", 'FF', '00', '20', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

        test_step = 'Restart_OperationCycle (DEM_POWER) and persist error memory'
        self.assertTrue(self.restart_operation_cycle_persist_error_memory_read_logfiles(f_op_cycle_id = '12') )

        # Aspect of SWS_DM_00241
        test_step = 'Check that agingCounter is reset to initial value (i.e. threshold=2) for ITC8 and still set as 0x00 for ITC9 because aging is not allowed for ITC9'
        self.assertTrue(self.check_aging_counter_for_dict_of_itc_in_memory_layout({"DTC_0xcdefab_Event": 0x02, "DTC_0xefabcd_Event": 0x00}), msg=test_step)

        # Subfunction 18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) because of checking user defined memory 0xFF and 0x00
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 18 -- we expect 0x60 and no snapshot data for ITC7'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xcdefab_Event", 'FF', 'FF', '60', ''), msg=test_step)

        test_step = 'ReadDTC subfunction 18 -- we expect 0x60 and snapshot data is still there for ITC8 because aging is not allowed for ITC8'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_18("DTC_0xefabcd_Event", 'FF', '00', '60', 'F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38'), msg=test_step)

    @tests('SWS_DM_00955', 'SWS_DM_00956', 'SWS_DM_00957', 'SWS_DM_00958', 'SWS_DM_00959', 'SWS_DM_00393', 'SWS_DM_00949')
    def test_0x14_TestAgingCounter_Configured_And_Default(self):
        '''

        Test Design
        -----------

        Goal
        ~~~~

        Validate that AgingCounter is handled, persisted and cleared correctly for DTCs with different configured attributes.

        Procedure
        ~~~~~~~~~

        Select 1st DTC with AgingAllowed = true.
        Select 2nd DTC with AgingAllowed = false.
        Set both DTCs to failed. This should reset the AgingCounters.
        Let both DTCs pass, and restart DEM_POWER Operation Cycle. AgingCounters are not impacted with irrelevant AgingCycle.
        Afterwards let both DTCs pass 3 times with DEM_IGNITION Operation Cycle restarted, such that the AgingCounter reaches its threshold.
        This should lead to the effect, that the 1st DTC is removed. The 2nd DTC, which is configured as AgingAllowed = false, is not impacted.

        Verification
        ~~~~~~~~~~~~

        Test that the status bits for the first DTC are reset after 2 passes and that snapshot and extended data is cleared.
        Test that the second DTC is not reset and it still contains snapshot data.
        Test the AgingCounter is persisted correctly.

        '''
        test_step = 'Initialize Test'
        self.assertTrue(self.init_aging_test(), msg=test_step)

        test_step = 'Cause fail event for ITC10 and ITC11'
        self.assertTrue(self.generate_fail_event({"DTC_0xccddbb_EventWithoutDebouncing","DTC_0x654321_Event"}), msg=test_step )

        # check status of ITC10 and ITC11
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for ITC10 and ITC11. It is important that testFailedSinceLastClear and testFailedThisOperationCycle are set to True.'
        self.assertTrue(self.check_dtc_status_for_dict_of_itc_subfunction_02({"DTC_0xccddbb_EventWithoutDebouncing": '27', "DTC_0x654321_Event": '27'}, 'FF'), test_step)

        # We restart the Operation Cycle for Aging
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id = '0e'), msg=test_step  )

        # check status of ITC10 and ITC11 agingcounter not changed after failed event
        # 0x65 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20) | pendingDTC (0x04) | testFailed (0x01)
        test_step = 'ReadDTC subfunction 06 -- we expect UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = 03 extended data for ITC10'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0xccddbb_EventWithoutDebouncing", '06', '65 06 00 AA 03', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect default values UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = FF extended data for ITC11'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x654321_Event", '07', '65 07 BB FF CC CC 00', ''), msg=test_step )

        # 1st PASSED
        test_step = '(1) Generate PASSED entry for ITC10 and ITC11)'
        self.assertTrue(self.generate_passed_event({"DTC_0xccddbb_EventWithoutDebouncing","DTC_0x654321_Event"}), msg=test_step)

        # Irrelavent operation cycle
        test_step = 'Restart_OperationCycle (DEM_POWER) and persist error memory'
        self.assertTrue(DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id = '12'), msg=test_step  )

        # check status of ITC10 and ITC11 agingcounter not changed as aging cycle is irrelavent
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 06 -- we expect UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = 3 extended data for ITC10 as aging cycle is irrelevant'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0xccddbb_EventWithoutDebouncing", '06', '60 06 00 AA 03', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect default values UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = FF extended data for ITC11'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x654321_Event", '07', '60 07 BB FF CC CC 00', ''), msg=test_step )

        # tested operation cycles
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id = '0e'), msg=test_step  )

        # check status of ITC10 and ITC11
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 06 -- we expect UP_AGING_COUNTER = 1, and DOWN AGING COUNTER = 2 extended data for ITC10 as aging counter requires a tested cycle'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0xccddbb_EventWithoutDebouncing", '06', '60 06 01 AA 02', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect default values UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = FF extended data for ITC11'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x654321_Event", '07', '60 07 BB FF CC CC 00', ''), msg=test_step )

        # 2n PASSED
        test_step = '(2) Generate PASSED entry for ITC10 and ITC11)'
        self.assertTrue(self.generate_passed_event({"DTC_0xccddbb_EventWithoutDebouncing","DTC_0x654321_Event"}), msg=test_step)

        # tested operation cycles
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue(DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id = '0e'), msg=test_step )

        # check status of ITC10 and ITC11
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 06 -- we expect UP_AGING_COUNTER = 2, and DOWN AGING COUNTER = 1 extended data for ITC10'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0xccddbb_EventWithoutDebouncing", '06', '60 06 02 AA 01', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect default values UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = FF extended data for ITC11'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x654321_Event", '07', '60 07 BB FF CC CC 00', ''), msg=test_step )

        # 3rd PASSED
        test_step = '(3) Generate PASSED entry for ITC10 and ITC11)'
        self.assertTrue(self.generate_passed_event({"DTC_0xccddbb_EventWithoutDebouncing","DTC_0x654321_Event"}), msg=test_step)

        # tested operation cycles
        test_step = 'Restart_OperationCycle (DEM_IGNITION) and persist error memory'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id = '0e'), msg=test_step)

        # check status of ITC10 and ITC11
        # 0x60 = testNotCompletedThisOperatingCycle (0x40) | testFailedSinceLastClear (0x20)
        test_step = 'ReadDTC subfunction 06 -- no extended data for ITC10'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0xccddbb_EventWithoutDebouncing", '06', '60', ''), msg=test_step )

        test_step = 'ReadDTC subfunction 06 -- we expect default values UP_AGING_COUNTER = 0, and DOWN AGING COUNTER = FF extended data for ITC11'
        self.assertTrue(self.check_dtc_status_for_itc_subfunction_06("DTC_0x654321_Event", '07', '60 07 BB FF CC CC 00', ''), msg=test_step )



if __name__ == '__main__':
    unittest.main()