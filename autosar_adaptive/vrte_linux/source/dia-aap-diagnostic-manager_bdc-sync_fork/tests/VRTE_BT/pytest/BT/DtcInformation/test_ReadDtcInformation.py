########################################################################################################################
# \file
#
# \brief      BT for ReadDtcInformation
#
# \details
#
# \component  Diagnostics
#
# \ingroup    tests/VRTE
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ReadDtcInformation
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import BT.ClearDtc.clear_dtc_helper as helper

from lib.udstest import UdsTestCase, tests, draft, MissingTestDesign


class ReadDtcInformation(UdsTestCase):

    ### Expected response data for SF04 and SF18
    # DID 61823 (0xF17F)
    F17F_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 01 01'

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

    # DID 61456 (0xF010)
    F010_DATA = '00 02 01 00 03 06 06'

    # DID 61840 (0xF190)
    F190_DATA = '00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 02 '\
                '03'

    # DID 61841 (0xF191)
    F191_DATA = '00 02 01 00 03 06 06 00 02 01 00 03 06 06'

    # DID 61842 (0xF192)
    F192_DATA = '01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 20'
    ### Expected response data for SF04 and SF18

    @MissingTestDesign()
    @tests('SWS_DM_00245', 'SWS_DM_00246', 'SWS_DM_00370', 'SWS_DM_00372', 'SWS_DM_00373')
    def test_ReadDTCInformation_No_Subfunction(self):
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'ReadDTC_No_Subfunction'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='', parameter='12 34 56 FF', expectedResponseString='7F 19 12'), # NRC 0x12 expected
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Invalid_Subfunction(self):
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'ReadDTC_Invalid_Subfunction'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='22', parameter='12 34 56 FF', expectedResponseString='7F 19 12'), # NRC 0x12 expected
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00244', 'SWS_DM_00966')
    def test_ReadDTCInformation_Subfunc_0x01_InvalidLength(self):
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x01_InvalidLength'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='01', parameter='12 10', expectedResponseString='7F 19 13'), # NRC 0x13 expected
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00244', 'SWS_DM_00966', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00003')
    def test_ReadDTCInformation_Subfunc_0x01_PositiveResponse(self):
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

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0X01'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 00 '), # Positive response with count 0 expected
            msg=test_step
        )

        test_step = 'GenerateFakeErrorEntry_FAILED'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0X01_AfterErrorEntry'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 01 '), # Positive response with count 1 expected
            msg=test_step
        )

        test_step = 'GenerateFakeErrorEntry_PASSED'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0A'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0X01_AfterPassed'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 00 '), # Positive response with count 0 expected
            msg=test_step
        )

    # from here, SF02 for primary memory

    @MissingTestDesign()
    @tests('SWS_DM_00055', 'SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Positive_Response_StatusMask_FF(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Positive_Response_StatusMask_50(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02 50',
                f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Positive_Response_StatusMask_2F(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        ##
        #
        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02 2F', f_ExpectedResponseString='59 02 7F AB CD EF 2F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Positive_Response_StatusMask_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_specify_StatusMask_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02 2F', f_ExpectedResponseString='59 02 7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Positive_Response_StatusMask_00(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02 00', f_ExpectedResponseString='59 02 7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Invalid_Length_Short(self):

        test_step = 'Verify_DTCInformation_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00245')
    def test_ReadDTCInformation_Subfunc_0x02_Invalid_Length_Long(self):

        test_step = 'Verify_DTCInformation_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='02 FF 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    # from here, SF03 for primary memory
    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222412')
    def test_ReadDTCInformation_Subfunc_0x03_InvalidLength(self):
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x03_InvalidLength'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='03', parameter='01 02', expectedResponseString='7F 19 13'), # NRC 0x13 expected
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222412')
    def test_ReadDTCInformation_Subfunc_0x03_PositiveResponse(self):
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

        test_step = 'ReadDTC_Subfunc_0x03_PositiveResponse_ReportDTCSnapshotID'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='03', parameter='', expectedResponseString='59 03'), # Positive response with empty snapshot data info
            msg=test_step
        )

        test_step = 'Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'GenerateFakeErrorEntry_FAILED'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'GenerateFakeErrorEntry_FAILED'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'ReadDTC_Subfunc_0x03_PositiveResponse_ReportDTCSnapshotID_After_FailedReport'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='03', parameter='', expectedResponseString='59 03 65 43 21 01 65 43 21 02'), # Positive response with  valid Snaphot data expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x03_PositiveResponse_ReportDTCSnapshotID'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='03', parameter='', expectedResponseString='59 03'), # Positive response with empty Snapshot Data
            msg=test_step
        )

    # from here, SF04 for primary memory
    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Positive_Response_SnapshotRecord_FF_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )


        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_SnapshotData'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 2F',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA,
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Positive_Response_SnapshotRecord_FF_Record_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 11 22 33 FF', f_ExpectedResponseString='59 04 11 22 33 50'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString='59 04 12 34 56 50'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Positive_Response_SnapshotRecord_01_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (2s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2), msg=test_step)

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 2F',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA,
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF 01', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Positive_Response_SnapshotRecord_02_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 27',
            '02 03',
            'F1 90', self.F190_DATA,
            'F1 81', self.F181_DATA,
            'F1 92', self.F192_DATA,
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF 02', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Positive_Response_SnapshotRecord_02_Record_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 11 22 33 02', f_ExpectedResponseString='59 04 11 22 33 50'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 02', f_ExpectedResponseString='59 04 12 34 56 50'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF 02', f_ExpectedResponseString='59 04 AB CD EF 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Invalid_DTCMaskRecord(self):

        test_step = 'Verify_SnapshotData_wrong_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 BC DE FA FF', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Invalid_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_wrong_SnapShotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 11 22 33 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_wrong_SnapShotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_SnapshotData_wrong_SnapShotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Invalid_Length_Short(self):

        test_step = 'Verify_SnapshotData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Invalid_Length_too_Short_no_Parameter(self):

        test_step = 'Verify_SnapshotData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_Invalid_Length_Long(self):

        test_step = 'Verify_SnapshotData_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_incorrectMessageLength_Invalid_Length_and_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_Invalid_Length_and_SnapshotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF 03 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_incorrectMessageLength_Invalid_Length_and_DTCMaskRecord(self):

        test_step = 'Verify_SnapshotData_Invalid_Length_and_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 BC DE FA 01 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00246')
    def test_ReadDTCInformation_Subfunc_0x04_requestOutOfRange_Invalid_DTCMaskRecord_and_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_Invalid_DTCMaskRecord_and_SnapshotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 BC DE FA 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222414')
    @pytest.mark.skip(reason="Response larger than 64kB are possible now")
    @draft()
    def test_ReadDTCInformation_Subfunc_0x04_Response_Too_Long(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly when response is too long.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCSnapshotRecordByDTCNumber request,
        this request demands large SnapshodRecord report over 64KB.
        The DiagnosticManager response is verified to be negative with NRC 0x14 (ResponseTooLong).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCSnapshotRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x14 (ResponseTooLong).
        '''
        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_0x654321'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_Response_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 65 43 21 FF', f_ExpectedResponseString='7F 19 14'),
            msg=test_step
        )

    # from here, SF06 for primary memory

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Positive_Response_ExtDataRecord_Record_NotExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly correctly when Extended Data Records does not exist at the time being requested.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        these requests are correctly formated and have valid values.
        The DiagnosticManager response is verified to be positive with no Extended Data Record.

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be positive.
        '''

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString='59 06 AB CD EF 50'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 11 22 33 FF', f_ExpectedResponseString='59 06 11 22 33 50'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 01', f_ExpectedResponseString='59 06 AB CD EF 50'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 11 22 33 02', f_ExpectedResponseString='59 06 11 22 33 50'),
            msg=test_step
        )

    @tests('SWS_DM_00370', 'SWS_DM_00155', 'SWS_DM_00154', 'SWS_DM_00905')
    def test_ReadDTCInformation_Subfunc_0x06_Positive_Response_ExtDataRecord_Record_Exist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly when Extended Data Records exists at the time being requested.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        these requests are correctly formated and have valid values.
        The DiagnosticManager response is verified to be positive and returned with correct Extended Data Records.

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be positive with returned Extended Data Records.
        '''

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

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_testFailed_trigger_record_exist'
        expected_response_string = ' '.join([
            '59 06',
            'AB CD EF 27',
            '01',
            'AA BB BB CC CC CC CC DD',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 01', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_testFailed_trigger_record_notexist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 02', f_ExpectedResponseString='59 06 AB CD EF 27'),
            msg=test_step
        )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_confirmedDTC_trigger'
        expected_response_string = ' '.join([
            '59 06',
            'AB CD EF 2F',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA CC CC CC CC DD BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )



        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_testFailed_trigger_record_exist'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 27',
            '01',
            'AA BB BB CC CC CC CC DD',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 01', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_testFailed_trigger_record_notexist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 02', f_ExpectedResponseString='59 06 12 34 56 27'),
            msg=test_step
        )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_confirmedDTC_trigger'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 2F',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA CC CC CC CC DD BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Positive_Response_ExtDataRecord_Record_NotConfigured(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly when Extended Data Record is not configured at the time being requested.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        these requests are correctly formated and have valid values.
        However, the DTC is not configured with any Extended Data Records.
        The DiagnosticManager response is verified to be positive and returned with empty data.

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be positive with empty data.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 32 16 54 FF', f_ExpectedResponseString='59 06 32 16 54 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_321654'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0E'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 32 16 54 FF', f_ExpectedResponseString='59 06 32 16 54 2F'),
            msg=test_step
        )

    @tests('SWS_DM_00370', 'SWS_DM_00154', 'SWS_DM_00155', 'SWS_DM_00905')
    def test_ReadDTCInformation_Subfunc_0x06_Positive_Response_ExtDataRecord_MultipleEvents_And_ClearDTC(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly with Extended Data Records after some events.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager several ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests after several events and ClearDTC,
        these requests are correctly formated and have valid values.
        The DiagnosticManager response is verified to be positive with Extended Data Record respectively.

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be positive.
        '''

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

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString='59 06 12 34 56 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_DTCStatus_0x27'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 27',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_ExtendedData_DTCStatus_0x65'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 65',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0A'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_DTCStatus_0x24'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 24',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_ExtendedData_DTCStatus_0x60'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 60',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_ExtendedData_DTCStatus_0x6D'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 6D',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA CC CC CC CC DD BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0A'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Generate PASSED entry to skip some status bits'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0A'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_ExtendedData_DTCStatus_0x2E'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 2E',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA CC CC CC CC DD BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 2 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_ExtendedData_DTCStatus_0x6C'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56 6C',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA CC CC CC CC DD BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Clear_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString='59 06 12 34 56 50'),
            msg=test_step
        )


    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Invalid_DTCMaskRecord(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid DTCMaskRecord.
        The DiagnosticManager response is verified to be negative with NRC 0x31 (requestOutOfRange).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x31 (requestOutOfRange).
        '''

        test_step = 'Verify_ExtendedData_wrong_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA FF', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_wrong_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BB CC DD FF', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_wrong_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 CD EF AB FF', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Invalid_ExtDataRecordNumber(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid ExtDataRecordNumber.
        The DiagnosticManager response is verified to be negative with NRC 0x31 (requestOutOfRange).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x31 (requestOutOfRange).
        '''

        test_step = 'Verify_ExtendedData_wrong_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 11 22 33 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_ExtendedData_wrong_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 12 34 56 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_ExtendedData_wrong_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 32 16 54 01', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_ExtendedData_wrong_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 03', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )
        test_step = 'Verify_ExtendedData_wrong_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 11 22 33 FE', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Invalid_Length_Short(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid length.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'Verify_ExtendedDataData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Invalid_Length_too_Short_no_Parameter(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid length.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'Verify_ExtendedData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_Invalid_Length_Long(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid length.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''


        test_step = 'Verify_ExtendedData_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF FF 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_incorrectMessageLength_Invalid_Length_and_ExtDataRecordNumber(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid length and invalid ExtDataRecordNumber.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'Verify_ExtendedData_Invalid_Length_and_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 03 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_incorrectMessageLength_Invalid_Length_and_DTCMaskRecord(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid length and invalid DTCMaskRecord.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'Verify_ExtendedData_Invalid_Length_and_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA 01 00', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_requestOutOfRange_Invalid_DTCMaskRecord_and_ExtDataRecordNumber(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request has invalid DTCMaskRecord and invalid ExtDataRecordNumber.
        The DiagnosticManager response is verified to be negative with NRC 0x31 (requestOutOfRange).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x31 (requestOutOfRange).
        '''

        test_step = 'Verify_ExtendedData_Invalid_DTCMaskRecord_and_ExtDataRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA 02', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @tests('SWS_DM_00370')
    def test_ReadDTCInformation_Subfunc_0x06_subFunctionNotSupported_Invalid_Session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests in unsupported session.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCExtDataRecordByDTCNumber request,
        this request is sent in unsupported session.
        The DiagnosticManager response is verified to be negative with NRC 0x12 (sub-functionNotSupported).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportDTCExtDataRecordByDTCNumber requests, the DiagnosticManager responses are checked to be negative and have NRC 0x12 (sub-functionNotSupported).
        '''

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA FF', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 11 22 33 01', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF FF 00', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 AB CD EF 03 00', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA 01 00', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_Invalid_Session'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='06 BC DE FA 03', f_ExpectedResponseString='7F 19 7E'),
            msg=test_step
        )

    # from here, SF0A for primary memory

    @tests('SWS_DM_00060', 'SWS_DM_00966', 'SWS_DM_00967', 'SWS_DM_00968')
    def test_ReadDTCInformation_Subfunc_0x0A_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly when status of all DTCs supported by the server being requested.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportSupportedDTC request,
        these requests are correctly formated and have valid values.
        The DiagnosticManager response is verified to be positive and returned with correct DTCStatusAvailabilityMask and status of all DTCs supported by the server.

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportSupportedDTC requests, the DiagnosticManager responses are checked to be positive with returned DTCStatusAvailabilityMask and status of all DTCs supported by the server.
        '''

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x0A_Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='', expectedResponseString='59 0A 7F 11 22 33 50 12 34 56 50 32 16 54 50 65 43 21 50 AB CD EF 50 CC DD BB 50'),
            msg=test_step
        )

        test_step = 'Cause_pass_event_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0A'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue( utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step )

        test_step = 'ReadDTC_Subfunc_0x0A_Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='', expectedResponseString='59 0A 7F 11 22 33 50 12 34 56 00 32 16 54 50 65 43 21 50 AB CD EF 27 CC DD BB 50'),
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x0A_Positive_Response_suppress_posresp'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='', f_suppressPosResp=True, f_ResponseExpected=False, expectedResponseString=''),
            msg=test_step
        )

    @tests('SWS_DM_00967')
    def test_ReadDTCInformation_Subfunc_0x0A_subFunctionNotSupported_Invalid_Session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to ReadDtcInformation-reportSupportedDTC requests in unsupported session.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportSupportedDTC request,
        this request is sent in unsupported session.
        The DiagnosticManager response is verified to be negative with NRC 0x7E (SubFunctionNotSupportedInActiveSession).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportSupportedDTC requests, the DiagnosticManager responses are checked to be negative and have NRC 0x7E (SubFunctionNotSupportedInActiveSession).
        '''

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x0A_NotSupportedInActiveSession'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='', expectedResponseString='7F 19 7E'),
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x0A_NotSupportedInActiveSession_suppress_posresp'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='', f_suppressPosResp=True, expectedResponseString='7F 19 7E'),
            msg=test_step
        )

    @tests('SWS_DM_00967')
    def test_ReadDTCInformation_Subfunc_0x0A_Invalid_Length(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated ReadDtcInformation-reportSupportedDTC requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special ReadDtcInformation-reportSupportedDTC request,
        this request has invalid length.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent ReadDtcInformation-reportSupportedDTC requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'ReadDTC_Subfunc_0x0A_InvalidLength'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='01', expectedResponseString='7F 19 13'),
            msg=test_step
        )

        test_step = 'ReadDTC_Subfunc_0x0A_InvalidLength_suppress_posresp'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='0A', parameter='01', f_suppressPosResp=True, expectedResponseString='7F 19 13'),
            msg=test_step
        )

    # from here, SF17 for user defined memory

    @MissingTestDesign()
    @tests('SWS_DM_00055', 'SWS_DM_00057', 'SWS_DM_00083', 'SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_StatusMask_FF(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_specify_StatusMask_FF'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 00', f_ExpectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_StatusMask_50(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 50 00', f_ExpectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_StatusMask_2F(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 2F 00', f_ExpectedResponseString='59 17 00 7F BC DE FA 27'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_StatusMask_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_specify_StatusMask_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 2F 00', f_ExpectedResponseString='59 17 00 7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_MemorySelection_FF(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_cdefab'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0D'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCInformation_memoryID_max_value'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF FF', f_ExpectedResponseString='59 17 FF 7F CD EF AB 27'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Positive_Response_StatusMask_00(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 00 00', f_ExpectedResponseString='59 17 00 7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Invalid_MemorySelection(self):

        test_step = 'Verify_DTCInformation_specify_wrong_Memory_Selection'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 01', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Invalid_Length_Short(self):

        test_step = 'Verify_DTCInformation_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Invalid_Length_too_Short_no_Parameter(self):

        test_step = 'Verify_DTCInformation_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_Invalid_Length_Long(self):

        test_step = 'Verify_DTCInformation_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 00 01', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00372')
    def test_ReadDTCInformation_Subfunc_0x17_incorrectMessageLength_Invalid_Length_and_MemorySelection(self):

        test_step = 'Verify_DTCInformation_too_long_message_and_invalid_memoryID'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 01 02', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    # from here, SF18 for user defined memory

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_FF_One_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)
        
        test_step = 'Verify_SnapshotData'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 2F',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    # we need to fix session and security check for Snapshot collection steps
    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_FF_Three_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 2nd event
        test_step = 'Cause_normal_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 3rd event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 4th event
        test_step = 'Cause_normal_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 5th event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)        

        test_step = 'Verify_SnapshotData'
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
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_FF_Record_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BB CC DD FF 00', f_ExpectedResponseString='59 18 00 BB CC DD 50'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString='59 18 00 BC DE FA 50'),
            msg=test_step
        )

    # we need to fix session and security check for Snapshot collection steps
    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_01_One_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 01 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    # we need to fix session and security check for Snapshot collection steps
    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_03_Three_Record_Exist(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        # 1st event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 2nd event
        test_step = 'Cause_normal_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 3rd event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 4th event
        test_step = 'Cause_normal_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # 5th event
        test_step = 'Cause_fail_event_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0C'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '03 03',
            'F1 90', self.F190_DATA,
            'F1 7F', self.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 03 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_SnapshotRecord_03_Record_NotExist(self):

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_NotExist'
        expected_response_string = '59 18 00 BB CC DD 50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BB CC DD 03 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_NotExist'
        expected_response_string = '59 18 00 BC DE FA 50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 03 00', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00083')
    def test_ReadDTCInformation_Subfunc_0x18_Positive_Response_MemorySelection_FF(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_cdefab'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0D'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_cdefab'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0D'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_cdefab'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0D'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_SnapshotData_specify_SnapShotRecordNumber_memoryID_max_value'
        expected_response_string = ' '.join([
            '59 18 FF',
            'CD EF AB 2F',
            '01 01',
            'F1 91', self.F191_DATA,
            '02 01',
            'F1 91', self.F191_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 CD EF AB FF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_MemorySelection(self):

        test_step = 'Verify_SnapshotData_wrong_Memory_Selection'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 01', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_DTCMaskRecord(self):

        test_step = 'Verify_SnapshotData_wrong_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 AB CD EF FF 00', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_wrong_SnapShotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 04 00', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_Short(self):

        test_step = 'Verify_SnapshotData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_too_Short_no_Parameter(self):

        test_step = 'Verify_SnapshotData_too_short_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_Long(self):

        test_step = 'Verify_SnapshotData_too_long_message'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00 01', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_and_MemorySelection(self):

        test_step = 'Verify_SnapshotData_too_long_message_and_invalid_memoryID'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 01 02', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_and_DTCMaskRecord(self):

        test_step = 'Verify_SnapshotData_too_long_message_and_DTCMaskRecord'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 AB CD EF FF 00 01', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_Length_and_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_too_long_message_and_SnapshotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 04 00 02', f_ExpectedResponseString='7F 19 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_DTCMaskRecord_and_MemorySelection(self):

        test_step = 'Verify_SnapshotData_Invalid_DTCMaskRecord_and_MemorySelection'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 AB CD EF FF 01', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_DTCMaskRecord_and_SnapshotRecordNumber(self):

        test_step = 'Verify_SnapshotData_Invalid_DTCMaskRecord_and_SnapshotRecordNumber'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 AB CD EF 04 00', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00373')
    def test_ReadDTCInformation_Subfunc_0x18_Invalid_SnapshotRecordNumber_and_MemorySelection(self):

        test_step = 'Verify_SnapshotData_Invalid_SnapshotRecordNumber_and_MemorySelection'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA 04 01', f_ExpectedResponseString='7F 19 31'),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
