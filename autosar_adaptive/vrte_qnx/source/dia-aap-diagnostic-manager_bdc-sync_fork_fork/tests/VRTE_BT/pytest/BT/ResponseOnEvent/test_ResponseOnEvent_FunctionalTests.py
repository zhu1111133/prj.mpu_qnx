# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ResponseOnEvent_FunctionalTests
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.

import pathlib
import sys
from time import sleep
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp


class ResponseOnEvent(UdsTestCase):
    def sendWrapper(self, dc_instance, payload, logmsg=None):
        '''
        Wrapper method to produce same log output as highlevel UDS funcions
        '''
        print('TX: 0x%04X -> 0x%04X: %s --> %s' % (dc_instance.get_tester_logical_address(),
            dc_instance.get_ecu_logical_address(), payload, logmsg))
        return dc_instance.send(payload)

    def receiveWrapper(self, dc_instance, payload):
        '''
        Wrapper method to produce same log output as highlevel UDS funcions
        '''
        receive_rtn = dc_instance.receive(payload, timeout=3)
        print('RX: %s' % receive_rtn.hex)
        return receive_rtn.outcome.ok

    def setUp(self):
        '''
        Initialize and prepare second tester instance
        '''
        super().setUp()
        dc2_log = TEST_RESULT_PATH/_initial_file_time_stamp / \
            f'{self.id()}_0x0787.html'
        self.dc2 = utils.createDoipClient(self.netConfig.ipAddress, self.netConfig.doipPort, 0x0787, dc2_log, port_tls=self.netConfig.doip_port_tls)
        self.dc2.connect()

    def tearDown(self):
        '''
        Stop and shutdown second tester instance
        '''
        self.dc2.close()
        self.dc2.generateReport()
        super().tearDown()

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_processing_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test RoE.onChangeOfDataIdentifier with triggering a change for a RoE configured DID and receive the respective STRT response

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and change diagnostic session to 0x03 extended session.
        Send request for unlocking security level 0x01 and send RoE request with subfunction 0x05 StartResponseOnEvent afterwards.

        Verification
        ~~~~~~~~~~~~

        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_default_to_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test RoE.onChangeOfDataIdentifier with session transition default to default

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and send RoE request with subfunction 0x05 StartResponseOnEvent afterwards.

        Verification
        ~~~~~~~~~~~~

        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_non_default_to_same_non_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test RoE.onChangeOfDataIdentifier with session transition from non-default to the same non-default session

        Procedure
        ~~~~~~~~~

        Send request to switch to extended session (0x03).
        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier to configure DID 0xF18A.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and expect STRT responses for configured DID.
        Send request to switch to extended session (0x03) and expect no STRT responses.
        Send request for service 0x86 subfunction 0x00 stopResponseOnEvent

        Verification
        ~~~~~~~~~~~~

        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(1)

        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(self.dc, ''))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_non_default_to_different_non_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test RoE.onChangeOfDataIdentifier with session transition from non-default to a different non-default session

        Procedure
        ~~~~~~~~~

        Send request to switch to extended session (0x03)
        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier for DID 0xF18A.
        Send request for service 0x86 with subfunction 0x05 StartResponseOnEvent and expect STRT responses for configured DID.
        Sent request to switch to programming session (0x02) and expect no STRT responses.
        Send request for service 0x86 subfunction 0x00 stopResponseOnEvent.

        Verification
        ~~~~~~~~~~~~

        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic_extended_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(1)

        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(self.dc, ''))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_stop_RoE_on_clear_without_stop(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        No reception of STRT response was not sent for RoE configured DID even if only RoE clear without RoE stop.

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier to configure a DID.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and expect STRT responses for configured DID.
        Send request for service 0x86 subfunction 0x06 clearResponseOnEvent and expect no STRT responses are sent anymore.
        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier to configure a DID.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and expect STRT responses for configured DID.
        Send request for service 0x86 subfunction 0x00 stopResponseOnEvent 0x.
        Send request for service 0x86 subfunction 0x06 clearResponseOnEvent.

        Verification
        ~~~~~~~~~~~~
        RoE STRT response is sent right after changing the configured DID value
        No STRT response is sent when RoE clear requests without RoE stop
        After RoE clear only requested, RoE STRT response is sent when RoE start and setup RoE logic
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(1)

        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(self.dc, ''))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(2)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_No_STRT_response_while_RoE_is_disabled(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        No reception of STRT response was not sent for RoE configured DID when RoE is not started

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and change diagnostic session to 0x03 extended session.
        Request unlocking security level 0x01 and confirm no RoE configured DID STRT response is received.
        Send request for service 0x86 with subfunction 0x05 StartResponseOnEvent and send RoE.Stop aferwards.

        Verification
        ~~~~~~~~~~~~

        No STRT response is sent when RoE configured DID was changed
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F192.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 >'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        sleep(1)

        test_step = 'No RoE STRT response as RoE is not yet started'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        test_step = 'No RoE STRT response as DID did not change since RoE activation'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 92 >'))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(1.5)

        test_step = 'No RoE STRT response as RoE has been stopped'
        self.assertFalse(self.receiveWrapper(self.dc, ''))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_Stop_RoE_on_session_change_and_resume_in_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and RoE request with subfunction 0x05 StartResponseOnEvent.
        Change diagnostic session to 0x03 extended session and request unlocking security level 0x01.
        Change diagnostic session back to 0x01 default session.

        2nd Tester: Change diagnostic session to 0x03 extended session and request unlocking security level 0x01
        RoE configured DID STRT response is received

        Verification
        ~~~~~~~~~~~~

        RoE configured STRT response is received once tester which started RoE returned to default session after the DID has been changed in extended session before. Also receive STRT response when a second tester modifies the RoE configured DID.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Wait for RoE logic to be setup and started
        sleep(1)

        test_step = 'Diagnostic Session Control - Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'No RoE STRT response as session has changed'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        test_step = 'Diagnostic Session Control - Set default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        sleep(2)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_Stop_RoE_on_session_change_and_no_resume_in_extended_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Assure that RoE processing does not continue in extended session when a switch to default session and back happended after starting RoE in extended session.

        Procedure
        ~~~~~~~~~

        Change diagnostic session to 0x03 extended session and request unlocking security level 0x01.
        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and RoE request with subfunction 0x05 StartResponseOnEvent.
        Change diagnostic session to 0x01 default session and back to 0x03 extended session.
        Request unlocking security level 0x01 and send RoE request with subfunction 0x05 (re)StartResponseOnEvent.

        Verification
        ~~~~~~~~~~~~

        No RoE STRT response is sent after switching back to extended session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F192.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic Session Control - Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 F1 92'))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Wait for RoE logic to be setup and started
        sleep(1)

        test_step = 'Diagnostic Session Control - Set default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'No RoE STRT response as RoE only automatically resumes in default session'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 92 >'))

        test_step = 'Restart RoE logic in extended session'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_extended_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Assure that the configured RoE STRT response is sent when RoE is configured, started in extended session and the RoE configured DID changes in the same extended session iteration.

        Procedure
        ~~~~~~~~~

        Change diagnostic session to 0x03 extended session and unlock security level.
        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and RoE request with subfunction 0x05 StartResponseOnEvent.

        Verification
        ~~~~~~~~~~~~

        Confirm RoE STRT response is received when started and triggered in extended session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic Session Control - Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        # Wait for RoE logic to be setup and started
        sleep(1)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Procedure
        ~~~~~~~~~

        Change diagnostic session back to 0x01 default session.
        Send request for service 0x86 with subfunction 0x03 onChangeOfDataIdentifier and RoE request with subfunction 0x05 StartResponseOnEvent.
        Change diagnostic session back to 0x03 extended session and request unlocking security level 0x01.

        Verification
        ~~~~~~~~~~~~

        Receive the configured RoE STRT response after the session returned to default when P2 timer expired for exteded session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_F18A.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Diagnostic Session Control - Set default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 8A 22 F1 8A'))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 00'))

        test_step = 'Diagnostic Session Control - Set extended session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc2, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc2, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        # Instruct the TestApp to start updating the F18A DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'No STRT response shall be sent'
        self.assertFalse(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Wait for S3server timeout
        sleep(6)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 8A >'))

        # Instruct the TestApp to stop updating the F18A DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))


if __name__ == '__main__':
    unittest.main()
