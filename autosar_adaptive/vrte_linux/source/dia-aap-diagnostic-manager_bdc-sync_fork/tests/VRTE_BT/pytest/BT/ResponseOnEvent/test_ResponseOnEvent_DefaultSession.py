########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ResponseOnEvent_ErrorHandling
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

from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp

class ResponseOnEvent_DefaultSession(UdsTestCase):
    def sendWrapper(self, dc_instance, payload, logmsg=None, ignoreTimeout=False):
        '''
        Wrapper method to produce same log output as highlevel UDS funcions
        '''
        print('TX: 0x%04X -> 0x%04X: %s --> %s' % (dc_instance.get_tester_logical_address(),
              dc_instance.get_ecu_logical_address(), payload, logmsg))
        return dc_instance.send(payload)

    def receiveWrapper(self, dc_instance, payload, ignoreTimeout=False):
        '''
        Wrapper method to produce same log output as highlevel UDS funcions
        '''
        receive_rtn = dc_instance.receive(payload)
        print('RX: %s' % receive_rtn.hex)
        return receive_rtn.outcome.ok

    def setUp(self):
        super().setUp()


    def tearDown(self):
        super().tearDown()

    @tests('SWS_DM_00491')
    def test_RoE_in_default_session_no_timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test behavior for RoE implementation in default session. STRT response is sent after RoE DIDs have been changed after 1s delay as specified plus 1s increment interval offset.

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE.RequestOnChangeOfDataIdentifier for DID 0xF192
        3.2 Receive ACK

        4.1 Send RoE.StartRoE
        4.2 Receive ACK
        4.3 Increment timer initiated as specified in TestAppData.json

        5.1 Wait until increment timer elaspes and modifies one byte of DID 0xF192 (TestApp)
        5.2 Change is detected and STRT response will be sent (TestApp)
        5.3 Wait for RoE STRT resonse message

        6.1 Repeat steps in 5.x

        7.1 Repeat steps in 5.x

        8.1 Stop RoE processing

        9.1 Assure no RoE STRT responses are sent


        Verification
        ~~~~~~~~~~~~
        STRT responses are received in interval as configured in TestAppData.json.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 F1 92', ignoreTimeout=True))

        # start ROE
        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 02', ignoreTimeout=True))

        sleep(3)
        test_step = 'wait for STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        sleep(1)
        test_step = 'wait for STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        sleep(1)
        test_step = 'wait for STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        sleep(1)
        test_step = 'Assure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(self.dc, '>', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session_conversation_inactive(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test behavior for RoE implementation in default session and diagnostic conversation is discarded. After the in TestAppData.json defined delay the RoE DID 0xF192 get modified. This causes the diagnostic conversation to get reenabled and the STRT response is sent.

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE.RequestOnChangeOfDataIdentifier for DID 0xF192
        3.2 Receive ACK

        4.1 Send RoE.StartRoE
        4.2 Receive ACK
        4.3 Increment timer initiated as specified in TestAppData_timeout.json

        5.1 Wait until conversation has elapsed and diagnostic conversation is discarded
        5.2 TestAppData_timeout has a delay of 1 seconds before the RoE DID 0xF192 gets modified

        6.1 Wait for STRT response as RoE DID 0xF192 gets modified

        7.1 Stop RoE processing

        Verification
        ~~~~~~~~~~~~
        After diagnostic conversation has ended the RoE DID change causes a reestablishment of th diagnost conversation and resume of the STRT response transmission.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData_timeout.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 F1 92', ignoreTimeout=True))

        # start ROE
        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 02', ignoreTimeout=True))

        test_step = 'Wait until RoE logic is started'
        sleep(1)

        test_step = 'wait for STRT response after timeout'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_in_default_session_after_session_switch(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test behavior for RoE implementation in default session after RoE onDIDChange configuration for DID 0xF192 in default session and switch to non-default session. No RoE STRT responses shall be receive in non-default session. After returning back to default session, the previously configured RoE logic for DID 0xF192 shall resume and send STRT responses.


        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear

        3.1 Send RoE.RequestOnChangeOfDataIdentifier for DID 0xF192

        4.1 Send RoE.StartRoE
        4.2 Increment timer initiated as specified in TestAppData.json

        5.1 Receive STRT response for RoE DID 0xF192

        6.1 Receive STRT response for RoE DID 0xF192

        7.1 Switch to extended session
        7.2 Assure no SRTR responses are sent

        8.1 Switch back to default session
        8.2 Wait for STRT responses for RoE DID 0xF192 transmission to resume

        Verification
        ~~~~~~~~~~~~
        RoE STRT responses are sent before session switch to extended session and will resume being sent after switching back to default session.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 F1 92', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 02', ignoreTimeout=True))

        sleep(2)
        test_step = 'wait for first STRT responses in default session'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))
        sleep(0.5)
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Switch to extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(
            self.dc, session=0x03), test_step)

        sleep(2)
        test_step = 'Assure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(
            self.dc, '', ignoreTimeout=True), test_step)

        test_step = 'Switch back to default session'
        self.assertTrue(utils.VRTE_DiagnosticSession(
            self.dc, session=0x01), test_step)

        test_step = 'wait for STRT response resuming in default session'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session_after_session_timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test behavior for RoE implementation in default session after RoE onDIDChange configuration for DID 0xF192 in default session and switch to non-default session. No RoE STRT responses shall be receive in non-default session. After returning back to default session, the previously configured RoE logic for DID 0xF192 shall resume and send STRT responses.


        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear

        3.1 Send RoE.RequestOnChangeOfDataIdentifier for DID 0xF192

        4.1 Send RoE.StartRoE
        4.2 Increment timer initiated as specified in TestAppData.json

        5.1 Receive STRT response for RoE DID 0xF192

        6.1 Receive STRT response for RoE DID 0xF192

        7.1 Switch to extended session
        7.2 Assure no SRTR responses are sent

        8.1 Wait for session timeout and return to default session
        8.2 Wait for STRT responses for RoE DID 0xF192 transmission to resume

        Verification
        ~~~~~~~~~~~~
        RoE STRT responses are sent before session switch to extended session and will resume being sent after switching back to default session.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        # add DID F192 len=16
        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 F1 92', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 02', ignoreTimeout=True))

        sleep(2)
        test_step = 'wait for first STRT responses in default session'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))
        sleep(0.5)
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Switch to extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(
            self.dc, session=0x03), test_step)

        sleep(2)
        test_step = 'Assure no STRT responses are sent'
        self.assertFalse(self.receiveWrapper(
            self.dc, '', ignoreTimeout=True), test_step)

        sleep(6)
        test_step = 'wait for STRT response resuming in default session'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))


if __name__ == '__main__':
    unittest.main()
