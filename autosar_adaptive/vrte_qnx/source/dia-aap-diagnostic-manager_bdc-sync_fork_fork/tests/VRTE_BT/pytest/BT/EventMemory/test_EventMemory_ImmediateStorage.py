# @copyright 2023-2024 ETAS GmbH. All rights reserved.

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import lib.dia_startup_watcher as dia_startup_watcher
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.udstest import UdsTestCase, tests
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.utils as utils
import unittest
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

class EventMemoryImmediateStorage(UdsTestCase):
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00036')
    def test_StorageOnShutdown_EcuReset(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Confirm successful event data storage on regular shutdown via UDS EcuReset service 0x11

        Procedure
        ~~~~~~~~~
        - Clear all DTCs
        - Verify DTC 0x123456 has status 0x50 (testNotCompletedSinceLastClear && testNotCompletedThisOperationCycle)
        - Cause fail event for DTC 0x123456
        - Verify ExtendedData record for DTC 0x123456 with status 0x27 (testFailedSinceLastClear && pendingDTC && testFailedThisOperationCycle && testFailed)
        - Switch to extended Diagnostic Session
        - Trigger soft reset via EcuReset with subservice 0x03 and wait for restart
        - Reconnect the DoIP connection
        - Read all DTCs via service 0x19 01, confirm one entry for DTC 0x123456
        - Verify ExtendedData record for DTC 0x123456 with status 0x27

        Verification
        ~~~~~~~~~~~~

        Confirm DTC extended data record contents as specified
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(
                self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString='59 06 12 34 56 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue(DiaTestAppManager(
            self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456") , msg=test_step)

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
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = "Restart daemon"
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc))

        test_step = "Wait for DM and test apps to be up and running again"
        self.assertTrue(
            dia_startup_watcher.waitForUdsServiceTestAppStartupMsg(self.ssh_client))
        self.assertTrue(self.dc.connect())

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0X01'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(
                self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 01'),  # Positive response with count 1 expected
            msg=test_step
        )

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
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00036')
    def test_ImmediateStorageOnFirstOccurence_PowerLoss(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Confirm successful immediate event data storage via simulated power cut (using system call to send SIGKILL to all running applications and daemons)

        Procedure
        ~~~~~~~~~
        - Clear all DTCs
        - Verify DTC 0x123456 has status 0x50 (testNotCompletedSinceLastClear)
        - Cause fail event for DTC 0x123456
        - Verify ExtendedData record for DTC 0x123456 with status 0x27 (testFailedSinceLastClear && pendingDTC && testFailedThisOperationCycle && testFailed)
        - Open ssh to server and send forced restart to simulate power cut, wait until DM is started again
        - Reconnect the DoIP connection
        - Read all DTCs via service 0x19 01, confirm one entry for DTC 0x123456
        - Verify ExtendedData record for DTC 0x123456 with status 0x27

        Verification
        ~~~~~~~~~~~~
        Confirm DTC extended data record contents as specified

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(
                self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString='59 06 12 34 56 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_123456'
        self.assertTrue(DiaTestAppManager(
            self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456") , msg=test_step)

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
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0x01 (TF)'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(
                self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 01'),  # Positive response with count 1 expected
            msg=test_step
        )

        test_step = 'Restart daemon'
        self.assertTrue(utils.simulatePowerLoss(self.ssh_client, self.dc))

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0x24 (PDTC+TNCTOC)'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(
                self.dc, reportType='01', parameter='24', expectedResponseString='59 01 7F 01 00 01'),  # Positive response with count 1 expected
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_DTCStatus_0x27'
        expected_response_string = ' '.join([
            '59 06',
            '12 34 56',
            '27',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(utils.send_0x19_ReadDTCInformation(
            self.dc, f_Data='06 12 34 56 FF', f_ExpectedResponseString=expected_response_string))

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00037')
    def test_ImmediateStorageOnFirstOccurence_Set_To_FALSE_PowerLoss(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Confirm immediate event data storage not applying to DTC with parameter ImmediateNvDataStorage=false via simulated hard reset

        Procedure
        ~~~~~~~~~
        - Clear all DTCs
        - Verify DTC 0x654321 has status 0x50 (testNotCompletedSinceLastClear)
        - Cause fail event for DTC 0x654321
        - Verify ExtendedData record for DTC 0x654321 with status 0x27 (testFailedSinceLastClear && pendingDTC && testFailedThisOperationCycle && testFailed)
        - Open ssh to server and send forced reboot to simulate hard reset, wait for DM is started again
        - Reconnect the DoIP connection
        - Read all DTCs via service 0x19 01, confirm no entry for DTC 0x654321
        - Verify ExtendedData record for DTC 0x654321 with status 0x50

        Verification
        ~~~~~~~~~~~~
        Confirm DTC extended data record contents as specified

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(
                self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_NotExist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 65 43 21 FF', f_ExpectedResponseString='59 06 65 43 21 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_65 43 21'
        self.assertTrue(DiaTestAppManager(
            self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_654321") , msg=test_step)

        test_step = 'Verify_ExtendedData_DTCStatus_0x27'
        expected_response_string = ' '.join([
            '59 06',
            '65 43 21',
            '27',
            '07',
            'FF FF FF FF 00 >',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 65 43 21 FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.simulatePowerLoss(self.ssh_client, self.dc))

        test_step = 'ReadDTC_Subfunc_0x01_PositiveResponse_DTCMask_0X01'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(
                self.dc, reportType='01', parameter='01', expectedResponseString='59 01 7F 01 00 00'),  # Positive response with count 0 expected
            msg=test_step
        )

        test_step = 'Verify_ExtendedData_DTCStatus_0x50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 65 43 21 FF', f_ExpectedResponseString="59 06 65 43 21 50"),
            msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00036')
    def test_EDR_modification_afterFirstOccurence_before_powerLoss(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Confirm that any other change after FIRST_OCCURENCE for a DTC with immediateNvDataStorage=true will be ignored before regular shutdown.

        Procedure
        ~~~~~~~~~
        - Setup custom TestAppData.json for EDRs 1,2 and 5
        - Clear error memory
        - Trigger TestFailed via TestApp for DTC 0xABCDEF
        - Confirm only EDR 1 and 5 is available for DTC 0xABCDEF
        - Restart operation cycle
        - Retrigger event for DTC 0xABCDEF to change status and EDRs
        - Confirm EDR 1, 5 and additionally 2 is available for DTC 0xABCDEF
        - Trigger simulated powerLoss
        - Confirm that any change to the EDRs for DTC 0xABCDEF after FIRST_OCCURENCE of events is not persisted

        Verification
        ~~~~~~~~~~~~
        After the simulated powerLoss only the event data persisted after FIRST_OCCURENCE is available.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Initialize_DTCInformation'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(
                self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify EDRs 1 and 5 exist'
        expected_response_string_EDR_1_5 = ' '.join([
            '59 06',
            'AB CD EF 27',
            '01',
            'AA BB BB CC CC CC CC DD',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString=expected_response_string_EDR_1_5),
            msg=test_step
        )

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify ExtendedDataRecord 2 is now part of EDRs'
        expected_response_string = ' '.join([
            '59 06',
            'AB CD EF 2F',
            '01',
            'AA BB BB CC CC CC CC DD',
            '02',
            'AA FF FF FF FF FF BB BB',
            '05',
            'FE AC DC',
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )
        test_step = 'Restart daemon'
        self.assertTrue(utils.simulatePowerLoss(self.ssh_client, self.dc))

        test_step = 'Verify EDR 2 is not persisted after daemon restart'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 AB CD EF FF', f_ExpectedResponseString=expected_response_string_EDR_1_5),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
