# @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
CalculatedSnapshotData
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
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher
import lib.dtc_helper as helper
from lib.udstest import UdsTestCase, tests, MissingTestDesign

class CalculatedSnapshotData(UdsTestCase):

    ### Expected response data
    # DID 61823 (0xF17F)
    F17F_DATA = '00 02 01 00 02 01 00 02 01 00 02 01 01 01'

    # DID 61456 (0xF010)
    F010_DATA = '00 02 01 00 03 06 06'

    # DID 61840 (0xF190)
    F190_DATA = '30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 '\
                '38'

    F190_DATA_LIST_AFTER_UPDATE = '38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 '\
                                  '30'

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step ) # Call MonitorAction(fail)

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step ) # Call MonitorAction(fail)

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

        # 4th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

        #send tester present to avoid that we come into trouble due to too many sleeps caused by the monitor_request calls
        utils.send_0x3E_TesterPresent(self.dc)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

        # 6th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

        # 4th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

        # 6th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step )

        test_step = 'Load other json file with different snapshot content for DTC 0xF190'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")),
            msg=test_step
        )

        # 8th event
        test_step = 'Cause_failed_event_UserDefined_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_efabcd") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_efabcd"), msg=test_step )

        test_step = 'Load other json file with different snapshot content for DTC 0xF190'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")),
            msg=test_step
        )

        # 3rd event
        test_step = 'Cause_failed_event_UserDefined_DTC_efabcd'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_efabcd") , msg=test_step )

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
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_efabcd") , msg=test_step )

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_Before_DaemonRestart'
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

        # --- Restart daemon

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # --- Check snapshot data

        test_step = 'Verify_UserDefined_SnapshotData_and_DTC_Status_After_DaemonRestart'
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
