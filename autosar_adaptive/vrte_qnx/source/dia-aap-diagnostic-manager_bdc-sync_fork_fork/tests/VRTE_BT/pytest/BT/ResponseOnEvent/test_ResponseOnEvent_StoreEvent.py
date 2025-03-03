# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ResponseOnEvent - storeEvent and windowTime tests
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
import time
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests

class ResponseOnEvent_StoreEvent(UdsTestCase):
    ''' Wrapper method to produce same log output as highlevel UDS functions '''

    def sendWrapper(self, dc_instance, payload, logmsg=None):
        print('TX: 0x%04X -> 0x%04X: %s --> %s' % (dc_instance.get_tester_logical_address(),
            dc_instance.get_ecu_logical_address(), payload, logmsg))
        return dc_instance.send(payload)

    ''' Wrapper method to produce same log output as highlevel UDS functions '''

    def receiveWrapper(self, dc_instance, payload):
        receive_rtn = dc_instance.receive(payload, timeout=3)
        print('RX: %s' % receive_rtn.hex)
        return receive_rtn.outcome.ok
    
    def setUp(self):
        super().setUp()

    def tearDown(self):
        super().tearDown()

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_ROE_storeEvent_not_allowed_for_subFunctions_different_of_startResponseOnEvent(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received in case of sending ROE requests that do not support the storeEvent bit.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends multiple ROE requests that are not allowed to have the storageState bit set: onChangeOfDataIdentifier,
        stopResponseOnEvent, clearResponseOnEvent.

        Verification
        ~~~~~~~~~~~~

        The server response is verified to be negative and have NRC 0x12 [subFunctionNotSupported].
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Try to send a onChangeOfDataIdentifier request with storeEvent - receive with NRC $12 [subFunctionNotSupported]
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier with storeEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 43 06 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        # Try to send a stopResponseOnEvent request with storeEvent - receive NRC $12 [subFunctionNotSupported]
        test_step = 'Send ROE.RequestStopResponseOnEvent with storeEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 40 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        # Try to send a clearResponseOnEvent request with storeEvent - receive NRC $12 [subFunctionNotSupported]
        test_step = 'Send ROE.RequestClearResponseOnEvent with storeEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 46 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_storeEvent_not_allowed_with_finite_windowTime(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that a negative response is received in case of using an invalid combination of windowTime and storeEvent.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for a finite windowTime (powerWindowTime), then requests to start the ROE logic
        by sending a startResponseOnEvent request with the storageState bit set.

        Verification
        ~~~~~~~~~~~~

        The ROE response is verified to be negative and have NRC 0x31 [requestOutOfRange].
        '''

        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/RoePowerWindowTimeConfigured/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status == 0:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) successful')
        else:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) Unsuccessful')

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Configure DID F192, powerWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 06 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 06 F1 92 22 F1 92'))

        # Try to send a startResponseOnEvent request with storeEvent - receive NRC $31 [requestOutOfRange]
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Restore original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status == 0:
            print('Restoring Original configuration file successful')
        else:
            print('Restoring Original configuration file unsuccessful')

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_powerWindowTime_not_supported_by_configuration(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that a negative response is received in case of using an invalid windowTime.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for a finite windowTime (powerWindowTime).

        Verification
        ~~~~~~~~~~~~

        The ROE response is verified to be negative and have NRC 0x31 [requestOutOfRange].
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Configure DID F192, powerWindowTime - receive NRC $31 [requestOutOfRange]
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 06 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_storeEvent_not_allowed_in_nonDefault_sessions(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that a negative response is received in case of sending a startResponseOnEvent with storeEvent in non-default sessions.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime, then requests to start the ROE logic in a non-default
        session by sending a startResponseOnEvent request with the storageState bit set.

        Verification
        ~~~~~~~~~~~~

        The ROE response is verified to be negative and have NRC 0x31 [requestOutOfRange].
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Switch to extended session
        test_step = 'Switch to extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(
            self.dc, session=0x03), test_step)

        # Try to send a startResponseOnEvent request with storeEvent - receive NRC $31 [requestOutOfRange]
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_storeEvent_resume_sending_STRT_responses_at_startup(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE resumes sending STRT responses at startup in case a valid combination of infinite windowTime and storeEvent was used.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime and starts the ROE logic instructing the server to resume
        the processing after a power OFF->power ON sequence.

        Verification
        ~~~~~~~~~~~~

        At startup, ROE resumes sending STRT responses when the data of the configured DID changes.
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup DID in test app
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with storeEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 45 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        time.sleep(3) # Sleep for 3 seconds to ensure that the DoIP plugin has started successfully

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)
        
        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_storeEvent_resume_sending_STRT_responses_at_startup_multiple_ecuResets(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE resumes sending STRT responses after multiple ECU resets in case a valid combination of infinite windowTime and
        storeEvent was used.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime and starts the ROE logic instructing the server to resume
        the processing after a power OFF->power ON sequence.

        Verification
        ~~~~~~~~~~~~

        After multiple ECU resets, ROE resumes sending STRT responses when the data of the configured DID changes.
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup DID in test app
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with storeEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 45 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                            testerPresent=False), msg=test_step)

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        time.sleep(3) # Sleep for 3 seconds to ensure that the DoIP plugin has started successfully

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_no_STRT_responses_at_startup_for_doNotStoreEvent_and_infiniteWindowTime(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE sends STRT responses until a power off and does not resume sending any responses at startup when a combination
        of infinite windowTime and doNotStoreEvent is used.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime and starts the ROE logic instructing the server to not
        resume the processing after a power OFF->power ON sequence.

        Verification
        ~~~~~~~~~~~~

        At startup, ROE does not send any STRT responses when the data of the configured DID changes.
        '''
        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup DID in test app
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with doNotStoreEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # Verify that no STRT responses are received
        test_step = 'No ROE STRT response as ROE did not store the configured event'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_no_STRT_responses_at_startup_for_doNotStoreEvent_and_powerWindowTime(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE sends STRT responses until a power off and does not resume sending any responses at startup when a combination
        of power windowTime and doNotStoreEvent is used.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an finite time(powerWindowTime) and starts the ROE logic instructing the server
        to not resume the processing after a power OFF->power ON sequence.

        Verification
        ~~~~~~~~~~~~

        At startup, ROE does not send any STRT responses when the data of the configured DID changes.
        '''

        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/RoePowerWindowTimeConfigured/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status == 0:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) successful')
        else:
            print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Roe PowerWindowTime) Unsuccessful')

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # First clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup DID in test app
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, powerWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 06 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 06 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with doNotStoreEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # Verify that no STRT responses are received
        test_step = 'No ROE STRT response as ROE did not store the configured event'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Restore original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status == 0:
            print('Restoring Original configuration file successful')
        else:
            print('Restoring Original configuration file unsuccessful')

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_no_STRT_responses_at_startup_after_resetting_the_persisted_start_onChangeOfDataIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE does not resume sending any STRT responses at startup if the persisted start is reset after configuring a new DID.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime and starts the ROE logic instructing the server to resume the
        processing after a power OFF->power ON sequence. Before power OFF the tester configures one more DID to be monitored by the ROE, causing
        the persisted start to be reset.

        Verification
        ~~~~~~~~~~~~

        At startup, ROE does not send any STRT responses when the data of the configured DIDs changes.
        '''
        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup F18A in test app
        test_step = 'Setup F18A in test app'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with storeEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 45 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response for F18A'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Configure a new DID F192, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 F1 92'))

        # Setup F192 in test app
        test_step = 'Setup F192 in test app'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F192.json")), msg=test_step)
        
        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Sending another json file triggers a data update for F18A due to resetting it to default values
        # So wait 1.5 seconds for this STRT response to be consumed
        self.assertTrue(utils.VRTE_SleepFor(
            self.dc, seconds=1.5, testerPresent=True), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F192
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response for F192'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # Verify that no STRT responses are received  for F18A
        test_step = 'No ROE STRT response for F18A as ROE persisted start has been reset'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Verify that no STRT responses are received for F192
        test_step = 'No ROE STRT response for F192 as ROE persisted start has been reset'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025', 'SWS_DM_01117')
    def test_ROE_no_STRT_responses_at_startup_after_resetting_the_persisted_start_doNotStore(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that ROE does not resume sending any STRT responses at startup if the persisted start is reset after sending a startResponseOnEvent
        request without storeEvent.

        Procedure
        ~~~~~~~~~

        The tester configures the ROE to monitor a DID for an infinite windowTime and starts the ROE logic instructing the server to resume the
        processing after a power OFF->power ON sequence. Before power OFF the tester sends a startResponseOnEvent request with doNoStoreEvent, causing
        the persisted start to be reset.

        Verification
        ~~~~~~~~~~~~

        At startup, ROE does not send any STRT responses when the data of the configured DID changes.
        '''
        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Setup F18A in test app
        test_step = 'Setup F18A in test app'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        # Configure DID F18A, infiniteWindowTime
        test_step = 'Send ROE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with storeEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 45 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 45 00 00'))

        # Wait for ROE to start and begin monitoring the F18A DID
        test_step = "Wait 1s for ROE to start and begin monitoring the configured events"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1,
                        testerPresent=False), msg=test_step)

        # Wait for STRT (ReadDataByIdentifier) response for F18A
        test_step = 'Wait for ROE serviceToRespondTo (STRT) response for F18A'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        # Send a startResponseOnEvent request with doNotStoreEvent
        test_step = 'Send ROE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # Verify that no STRT responses are received  for F18A
        test_step = 'No ROE STRT response for F18A as ROE persisted start has been reset'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Stop ROE
        test_step = 'Send ROE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Clear the ROE logic
        test_step = 'Send ROE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

if __name__ == '__main__':
    unittest.main()
