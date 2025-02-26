########################################################################################################################
# \file
#
# \brief      BT for CalculatedSnapshotData
#
# \details
#
# \component  Diagnostics
#
# \ingroup    tests/VRTE
#
# \copyright  (c) 2021 - 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
CalculatedSnapshotData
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
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher
import BT.ClearDtc.clear_dtc_helper as helper

from lib.udstest import UdsTestCase, tests, MissingTestDesign


class CalculatedSnapshotData(UdsTestCase):

    ### Expected response data
    # DID 61823 (0xF17F)
    F17F_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 01 01'

    # DID 61456 (0xF010)
    F010_DATA = '00 02 01 00 03 06 06'

    # DID 61840 (0xF190)
    F190_DATA = '00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 02 '\
                '03'

    F190_DATA_LIST_AFTER_UPDATE = '00 02 01 00 03 07 07 00 02 01 00 03 07 07 01 02 '\
                                  '03'

    @MissingTestDesign()
    @tests('SWS_DM_00151', 'SWS_DM_00152', 'SWS_DM_01084')
    def test_CalculatedSnapshotData_ConsecutiveFreezeFrameRecordNumber_MaxNumberFreezeFrameRecords_CaptureTrigger(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Clear_UserDefined_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 00'
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 2nd event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 3rd event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 4th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)


        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 2F',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 5th event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 6th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 2F',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '03 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00151', 'SWS_DM_00152', 'SWS_DM_01084', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_222158')
    def test_CalculatedSnapshotData_MaxNumberFreezeFrameRecords_GreaterthanOne(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Clear_UserDefined_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 00'
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 2nd event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 3rd event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 4th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 5th event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 6th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '03 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 7th event
        test_step = 'Cause_passed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Load other json file with different snapshot content for DTC 0xF190'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")),
            msg=test_step
        )

        # 8th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA,
            '03 03',
            'F1 90', self.F190_DATA_LIST_AFTER_UPDATE,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00152', 'SWS_DM_01084', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_222157')
    def test_CalculatedSnapshotData_MaxNumberFreezeFrameRecords_EqualtoOne(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Clear_UserDefined_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_failed_event_UserDefined_DTC_efabcd'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0F'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'EF AB CD 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 EF AB CD FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # 2nd event
        test_step = 'Cause_passed_event_UserDefined_DTC_efabcd'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0F'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Load other json file with different snapshot content for DTC 0xF190'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")),
            msg=test_step
        )

        # 3rd event
        test_step = 'Cause_failed_event_UserDefined_DTC_efabcd'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0F'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 18 00',
            'EF AB CD 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])

        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 EF AB CD FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00148')
    def test_CalculatedSnapshotData_PersistentStorage(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Clear_UserDefined_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_UserDefined_DTCInformation_Cleared'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='17', parameter='FF 00', expectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_failed_event_UserDefined_DTC_efabcd'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0F'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_Before_ECUReset'
        expected_response_string = ' '.join([
            '59 18 00',
            'EF AB CD 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 EF AB CD FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        # --- Key on off reset

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = "Key on off reset security level unlocked and positive response"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='00'), msg=test_step)

        test_step = "Wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

       # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        # --- Check snapshot data

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_After_ECUReset'
        expected_response_string = ' '.join([
            '59 18 00',
            'EF AB CD 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 EF AB CD FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
