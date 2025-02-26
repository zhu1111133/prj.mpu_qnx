# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ResponseOnEvent_DefaultSession
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
from time import sleep
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests

class ResponseOnEvent_DefaultSession(UdsTestCase):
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
        super().setUp()

    def tearDown(self):
        super().tearDown()

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test behavior for RoE implementation in Default session. STRT responses are sent after RoE DIDs have been changed even if the conversation got deactivated meanwhile.

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier for DID 0xF192.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and expect STRT responses.
        Send request for service 0x86 subfunction 0x00 stopResponseOnEvent and expect no RoE STRT responses are sent anymore.

        Verification
        ~~~~~~~~~~~~

        STRT responses are received in Default session.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 F1 92'))

        # start ROE
        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 02'))

        test_step = 'Ensure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(self.dc, '>'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'wait for STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        test_step = 'wait for STRT response'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Ensure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(self.dc, '>'))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # Cleanup: instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

    @tests('SWS_DM_00491')
    def test_RoE_in_default_session_after_session_switch(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test behavior for RoE implementation in default session after RoE onDIDChange configuration for DID 0xF192 in default session and switch to non-default session.
        No RoE STRT responses shall be received in non-default session.
        After returning back to default session, the previously configured RoE logic for DID 0xF192 shall resume and send STRT responses.

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier for DID 0xF192.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and expect to receive STRT responses for RoE DID 0xF192 .
        Switch to extended session and expect no STRT responses.
        Switch back to default session and expect for STRT responses for RoE DID 0xF192.

        Verification
        ~~~~~~~~~~~~

        RoE STRT responses are sent before session switch to extended session and will resume being sent after switching back to default session.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 F1 92'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 02'))

        sleep(2)
        test_step = 'wait for first STRT responses in default session'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))
        sleep(0.5)
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Switch to extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), test_step)

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(2)
        test_step = 'Ensure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(self.dc, ''), test_step)

        test_step = 'Switch back to default session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), test_step)

        test_step = 'wait for STRT response resuming in default session'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session_after_session_timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test behavior for RoE implementation in default session after RoE onDIDChange configuration for DID 0xF192 in default session and switch to non-default session.
        No RoE STRT responses shall be receive in non-default session.
        After returning back to default session, the previously configured RoE logic for DID 0xF192 shall resume and send STRT responses.

        Procedure
        ~~~~~~~~~

        Send request for service 0x86 subfunction 0x03 onChangeOfDataIdentifier for DID 0xF192.
        Send request for service 0x86 subfunction 0x05 startResponseOnEvent and receive STRT responses for RoE DID 0xF192.
        Send request to switch to extended session to ensure no STRT responses are sent.
        After return to default session (0x01) due to session timeout, STRT responses for RoE DID 0xF192 transmission resume.

        Verification
        ~~~~~~~~~~~~

        RoE STRT responses are sent before session switch to extended session and will resume being sent after switching back to default session.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 92 22 F1 92'))

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 05 00 02'))

        sleep(2)
        test_step = 'wait for first STRT responses in default session'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))
        sleep(0.5)
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Switch to extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), test_step)

        # Instruct the TestApp to start updating the F192 DID
        test_step = 'Start updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).start_updating_DIDs_for_ROE(), msg=test_step)

        sleep(2)
        test_step = 'Ensure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(self.dc, ''), test_step)

        sleep(6)
        test_step = 'wait for STRT response resuming in default session'
        self.assertTrue(self.receiveWrapper(self.dc, '62 F1 92 >'))

        # Instruct the TestApp to stop updating the F192 DID
        test_step = 'Stop updating the DIDs configured for ROE'
        self.assertTrue(DiaTestAppManager(self.netConfig).stop_updating_DIDs_for_ROE(), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))


if __name__ == '__main__':
    unittest.main()
