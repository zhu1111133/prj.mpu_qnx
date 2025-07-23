# @copyright 2024 ETAS GmbH. All rights reserved.

"""
Event Occurrence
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
import lib.dtc_helper as helper

class EventOccurrence(UdsTestCase):

    def setUp(self):
        # setup DoIP Client
        super().setUp()

        # prepare TestApp
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # clear event memory
        test_step = 'Clear DTC'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

    def tearDown(self):
        # clear event memory
        test_step = 'Clear DTC - cleanup'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        # tear down DoIP Client
        super().tearDown()

    def cause_testFailedBit_zero_to_one_transition(self, f_instance_specifier, f_times):
        for count in range(f_times):
            if not DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier=f_instance_specifier, f_waitForEventMemoryUpdated=False):
                print(f'ERROR: monitor_request_cause_normal_event for instance specifier {f_instance_specifier} failed at iteration {count}.')
                return False

            if not DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier=f_instance_specifier, f_waitForEventMemoryUpdated=False):
                print(f'ERROR: monitor_request_cause_fail_event for instance specifier {f_instance_specifier} failed at iteration {count}.')
                return False

            if not utils.VRTE_SleepFor(self.dc, seconds=0.05, testerPresent=False):
                print(f'ERROR: failed to sleep after pass/fail report for monitor {f_instance_specifier}, failed at iteration {count}.')
                return False
        return True

    @tests('SWS_DM_00948')
    def test_OccurrenceCounter_UpperLimit_NoRolloverFrom255ToZero(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that there is no rollover of the occurrence counter from 255 to 0 when the maximum value is reached.

        Procedure
        ~~~~~~~~~

        Repeatedly send pass/fail reports so that the occurrence counter would theoretically exceed its maximum value.
        Use ReadDTCInformation service to check if the occurrence counter is limited to 255.

        Verification
        ~~~~~~~~~~~~

        Test that the occurrence counter latches at its maximum value when more than 255 tests are reported.

        '''
        test_step = "Cause 257 successive kTestFailed bit transitions"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=257)
        )

        test_step = 'Wait for 3s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter remains at its maximum value"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 FF >'),
            msg=test_step
        )

    @tests('SWS_DM_00954')
    def test_OccurrenceCounter_NotReported_in_ExtendedData(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the occurrence counter is not reported by ReadDTCInformation for an ExtendedDataRecord which does not have any data provider
        element configured to DEM_OCCCTR.

        Procedure
        ~~~~~~~~~

        Report a fail test for an event that does not have DEM_OCCCTR as data provider for an ExtendedDataRecord element.
        Use ReadDTCInformation service to check if the occurrence counter is not reported as part of the extended data of the DTC.

        Verification
        ~~~~~~~~~~~~

        Test that the occurrence counter is not reported for an ExtendedDataRecord not configured in that way.

        '''
        test_step = 'Cause fail event for DTC_0xABCDEF'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") ,
            msg=test_step
        )

        test_step = "Verify occurrence counter is not reported as part of the extended data of DTC_0xABCDEF"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 AB CD EF 05', f_ExpectedResponseString='59 06 AB CD EF 27 05 FE AC DC'),
            msg=test_step
        )

    @tests('SWS_DM_00945', 'SWS_DM_00946', 'SWS_DM_00954', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00041')
    def test_OccurrenceCounter_OccurrenceCounterProcessing_is_testFailedBit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the occurrence counter is properly handled when OccurrenceCounterProcessing is set to 'testFailedBit'.

        Procedure
        ~~~~~~~~~

        Report a fail test for an event having DEM_OCCCTR as data provider for one ExtendedDataRecord element.
        This should initialize occurrence counter to 1.
        Use ReadDTCInformation service to check if the occurrence counter is correctly reported as part of the extended data of the DTC.
        Cause a second fail report for the same DTC and verify that occurrence counter remains set to 1 (the event is already failed - no kTestFailed bit transition)
        Repeatedly report consecutive pass and fail tests for our event (order: pass -> fail -> pass -> fail).
        These two transitions from 0 to 1 of kTestFailed bit should increment the counter.
        Restart the DM daemon and verify that the occurrence counter is correctly persisted/restored.

        Verification
        ~~~~~~~~~~~~

        Test that the occurrence counter is correctly handled, persisted and cleared when OccurrenceCounterProcessing = testFailedBit.

        '''
        test_step = 'Cause fail event for DTC_0x2288EE - 1st time'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE") ,
            msg=test_step
        )

        test_step = "Verify occurrence counter to be initialized to 1 after first fail"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 01 >'),
            msg=test_step
        )

        test_step = 'Cause fail event for DTC_0x2288EE - 2nd time'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE") ,
            msg=test_step
        )

        test_step = "Verify that occurrence counter is still 1 because kTestFailed bit does not transition from 0 to 1"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 01 >'),
            msg=test_step
        )

        test_step = "Cause two successive kTestFailed bit transitions"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=2)
        )

        test_step = 'Wait for 1s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter is successfully incremented after two successive kTestFailed bit transitions"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 03 >'),
            msg=test_step
        )

        test_step = 'Persist event data and restart the daemon'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = "Verify that occurrence counter is successfully persisted/restored on restart"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 03 >'),
            msg=test_step
        )

    @tests('SWS_DM_00945', 'SWS_DM_00947', 'SWS_DM_00954', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00041')
    def test_OccurrenceCounter_OccurrenceCounterProcessing_is_confirmedDtcBit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the occurrence counter is properly handled when OccurrenceCounterProcessing is set to 'confirmedDtcBit'.

        Procedure
        ~~~~~~~~~

        Replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having OccurrenceCounterProcessing set to ConfirmedDtcBit for DTC_0x2288EE.
        Restart the daemon for the new configuration to take place.
        Report a fail test for an event having DEM_OCCCTR as data provider for one ExtendedDataRecord element.
        This should initialize occurrence counter to 1.
        Use ReadDTCInformation service to check if the occurrence counter is correctly reported as part of the extended data of the DTC.
        Cause a pass and then a fail report for the same DTC and verify that occurrence counter remains set to 1 (the DTC is not confirmed yet).
        Restart the operation cycle to count the event as being failed this operation cycle (trip counter is increased).
        Verify that occurrence counter is still 1 because the confirmed bit is not set yet.
        Cause one more pass/fail report for our event and restart the operation cycle for the DTC to be confirmed.
        Report two successive pass/fail tests and check that now the occurrence counter has been incremented properly.
        Revert back to the old configuration and restart the daemon.
        Verify that the occurrence counter is correctly persisted/restored.

        Verification
        ~~~~~~~~~~~~

        Test that the occurrence counter is correctly handled, persisted and cleared when OccurrenceCounterProcessing = ConfirmedDtcBit.

        '''
        # copy the edited config file with OccurrenceCounterProcessing set to ConfirmedDtcBit for DTC_0x2288EE
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (OccurrenceCounterProcessing) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/OccurrenceCounterProcessing/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(
            utils.restartDaemon(self.ssh_client, self.dc),
            msg=test_step
        )

        test_step = 'Cause fail event for DTC_0x2288EE'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE") ,
            msg=test_step
        )

        test_step = "Verify occurrence counter to be initialized to 1 after first fail"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 01 >'),
            msg=test_step
        )

        test_step = "Cause 1st kTestFailed bit transition"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1)
        )

        test_step = 'Wait for 1s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter remains set to 1 because the DTC is not confirmed yet"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 01 >'),
            msg=test_step
        )

        # restart the Operation Cycle to get a confirmed test report (testFailedThisOperatingCycle = 1)
        test_step = 'Restart OperationCycle for 1st time'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'),
            msg=test_step
        )

        test_step = "Cause 2nd kTestFailed bit transition"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1)
        )

        test_step = 'Wait for 1s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter remains set to 1 because the DTC is not confirmed yet"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 27 08 01 >'),
            msg=test_step
        )

        # restart the Operation Cycle one more time - at this point the DTC should be confirmed
        test_step = 'Restart OperationCycle for 2nd time'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'),
            msg=test_step
        )

        test_step = "Cause 3rd kTestFailed bit transition"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1)
        )

        test_step = 'Wait for 1s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter is successfully incremented when the DTC is confirmed and kTestFailed bit transitions"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 2F 08 02 >'),
            msg=test_step
        )

        test_step = "Cause 4th kTestFailed bit transition"
        self.assertTrue(
            self.cause_testFailedBit_zero_to_one_transition(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_2288EE", f_times=1)
        )

        test_step = 'Wait for 1s for the daemon to finish processing the reports'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False),
            msg=test_step
        )

        test_step = "Verify that occurrence counter is successfully incremented when the DTC is confirmed and kTestFailed bit transitions"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 2F 08 03 >'),
            msg=test_step
        )

        # copy the Actual config file back to the target
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (OccurrenceCounterProcessing) with original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(
            utils.restartDaemon(self.ssh_client, self.dc),
            msg=test_step
        )

        test_step = "Verify that occurrence counter is successfully persisted/restored on restart"
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(
                self.dc, f_Data='06 22 88 EE 08', f_ExpectedResponseString='59 06 22 88 EE 2F 08 03 >'),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()