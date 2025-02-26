########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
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

from lib.udstest import UdsTestCase, tests, draft, TEST_RESULT_PATH, _initial_file_time_stamp


class ResponseOnEvent(UdsTestCase):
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
        '''
        Initialize and prepare second tester instance
        '''
        super().setUp()
        dc2_log = TEST_RESULT_PATH/_initial_file_time_stamp / \
            f'{self.id()}_0x0787.html'
        self.dc2 = self.createDoipClient(0x0787, dc2_log)
        self.dc2.connect()

    def tearDown(self):
        '''
        Stop and shutdown second tester insatnce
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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        3.2 Receive positive response

        4.1 Change diagnostic session to 0x03 extended session
        4.2 Receive positive response

        5.1 Request unlocking security level 0x01
        5.2 Receive positive response

        6.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        6.2 Receive positive response

        7.1 Update RoE configured DID via WDBI
        7.2 Receive positive response
        7.3 Receive RoE configured DID STRT response

        5.1 Send RoE.Stop
        5.2 Receive ACK

        6.1 Send RoE.RequestClearResponseOnEvent
        6.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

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

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        sleep(1)

        test_step = 'Write new values to F1 8A, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 FF',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A 00 02 01 00 03 06 06 00 02 01 00 03 06 06 01 FF', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Request default session
        3.2 Receive positive response

        4.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        5.2 Receive positive response

        6.1 Wait for scheduler in the TestApp to increase DID value
        6.2 Receive RoE configured DID STRT response

        7.1 Request default session
        7.2 Receive positive response

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))
        sleep(1)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )
        sleep(1)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_non_default_to_same_non_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test RoE.onChangeOfDataIdentifier with session transition default to default

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Request extended session
        3.2 Receive positive response

        4.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        5.2 Receive positive response

        6.1 Wait for scheduler in the TestApp to increase DID value
        6.2 Receive RoE configured DID STRT response

        7.1 Request extended session
        7.2 Receive positive response

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))
        sleep(1)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )
        sleep(1)
        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(
            self.dc, '', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_DIDChange_non_default_to_different_non_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test RoE.onChangeOfDataIdentifier with session transition default to default

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Request extended session
        3.2 Receive positive response

        4.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        5.2 Receive positive response

        6.1 Wait for scheduler in the TestApp to increase DID value
        6.2 Receive RoE configured DID STRT response

        7.1 Request programming session
        7.2 Receive positive response

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        RoE STRT response is sent right after changing the configured DID value
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Diagnostic_extended_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))
        sleep(1)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )
        sleep(1)
        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(
            self.dc, '', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        4.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        5.2 Receive positive response

        6.1 Wait for scheduler in the TestApp to increase DID value
        6.2 Receive RoE configured DID STRT response

        7.1 Send RoE.RequestClearResponseOnEvent
        7.2 Receive positive response

        8.1 No STRT response is sent

        9.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        9.2 Receive positive response

        10.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        10.2 Receive positive response

        11.1 Wait for scheduler in the TestApp to increase DID value
        11.2 Receive RoE configured DID STRT response

        12.1 Send RoE.Stop
        12.2 Receive ACK

        13.1 Send RoE.RequestClearResponseOnEvent
        13.2 Receive positive response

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
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))
        sleep(1)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        sleep(1)
        test_step = 'Do not receive any STRT responses'
        self.assertFalse(self.receiveWrapper(
            self.dc, '', ignoreTimeout=True))

        test_step = 'Setup RoE logic for DIDChange'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStartResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))
        sleep(2)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        3.2 Receive positive response

        4.1 Change diagnostic session to 0x03 extended session
        4.2 Receive positive response

        5.1 Request unlocking security level 0x01
        5.2 Receive positive response

        6.1 Update RoE configured DID via WDBI
        6.2 Receive positive response
        6.3 No RoE configured DID STRT response is received

        7.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        7.2 Receive positive response
        7.3 No RoE configured DID STRT response is received

        8.1 Send RoE.Stop
        8.2 Receive ACK
        8.3 No RoE configured DID STRT response is received

        Verification
        ~~~~~~~~~~~~
        No STRT response is sent when RoE configured DID was changed
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 >', ignoreTimeout=True))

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

        test_step = 'Wait for RoE logic to be setup and started'
        sleep(1)

        test_step = 'Write values to F1 92, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 92',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'No RoE STRT response as RoE is not yet started'
        self.assertFalse(self.receiveWrapper(self.dc, '', ignoreTimeout=False))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        test_step = 'No RoE STRT response as DID did not change since RoE activation'
        self.assertFalse(self.receiveWrapper(self.dc, '', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

        test_step = 'Write values to F1 92, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='FF 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 92',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'No RoE STRT response as RoE has been stopped'
        self.assertFalse(self.receiveWrapper(self.dc, '', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_Stop_RoE_on_session_change_and_resume_in_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        3.2 Receive positive response

        4.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        4.2 Receive positive response

        5.1 Change diagnostic session to 0x03 extended session
        5.2 Receive positive response

        6.1 Request unlocking security level 0x01
        6.2 Receive positive response

        7.1 Update RoE configured DID via WDBI
        7.2 Receive positive response
        7.3 No RoE configured DID STRT response is received

        8.1 Change diagnostic session to 0x01 default session
        8.2 Receive positive response
        8.3 Receive RoE configured DID STRT response

        9.1 2nd Tester: Change diagnostic session to 0x03 extended session
        9.2 2nd Tester: Receive positive response

        10.1 2nd Tester: Request unlocking security level 0x01
        10.2 2nd Tester: Receive positive response

        11.1 2nd Tester: Update RoE configured DID via WDBI
        11.2 2nd Tester: Receive positive response
        11.3 RoE configured DID STRT response is received

        12.1 Send RoE.Stop
        12.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        RoE configured STRT response is received once tester which started RoE returned to default session after the DID has been changed in extended session before. Also receive STRT response when a second tester modifies the RoE configured DID.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        test_step = 'Wait for RoE logic to be setup and started'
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
        test_step = 'Write values to F1 8A, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F 10',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'No RoE STRT response as session has changed'
        self.assertFalse(self.receiveWrapper(self.dc, '', ignoreTimeout=True))

        test_step = 'Diagnostic Session Control - Set default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        sleep(2)
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Change diagnostic session to 0x03 extended session
        3.2 Receive positive response

        4.1 Request unlocking security level 0x01
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        5.2 Receive positive response

        6.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        6.2 Receive positive response

        7.1 Change diagnostic session to 0x01 default session
        7.2 Receive positive response

        8.1 Change diagnostic session back to 0x03 extended session
        8.2 Receive positive response

        9.1 Request unlocking security level 0x01
        9.2 Receive positive response

        10.1 Update RoE configured DID via WDBI
        10.2 Receive positive response
        10.3 No RoE configured DID STRT response is received as RoE is stopped after switch to default session

        11.1 Send RoE request with subfunction 0x05 (re)StartResponseOnEvent
        11.2 Receive positive response

        12.1 Update RoE configured DID via WDBI
        12.2 Receive positive response
        12.3 RoE configured DID STRT response is received

        13.1 Send RoE.Stop
        13.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        No RoE STRT response is sent after switching back to extended session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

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
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 92 22 F1 92', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 92 22 F1 92', ignoreTimeout=True))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        test_step = 'Wait for RoE logic to be setup and started'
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
        test_step = 'Write values to F1 92, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 FF 05 FF 07 08 09 0A FF 0C 0D 0E 0F FF',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 92',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'No RoE STRT response as RoE only automatically resumes in default session'
        self.assertFalse(self.receiveWrapper(self.dc, '', ignoreTimeout=True))

        test_step = 'Restart RoE logic in extended session'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        test_step = 'Wait for RoE logic to be setup and started'
        sleep(1)

        test_step = 'Write values to F1 92, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 FF 07 FF 09 FF 0B 0C 0D 0E 0F FF',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 92',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        # TODO: Fails! doublecheck!!!
        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 92 >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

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
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Change diagnostic session to 0x03 extended session
        3.2 Receive positive response

        4.1 Unlock security level
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        5.2 Receive positive response

        6.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        6.2 Receive positive response

        7.1 Update RoE configured DID via WDBI
        7.2 Receive positive response
        7.3 Wait for STRT response

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Confirm RoE STRT response is received when started and triggered in extended session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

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
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

        test_step = 'Wait for RoE logic to be setup and started'
        sleep(1)

        test_step = 'Write values to F1 8A, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 EE 03 FF 05 FF EE 08 EE 0A FF 0C 0D 0E 0F FF',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_in_default_session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Change diagnostic session back to 0x01 default session
        3.2 Receive positive response

        4.1 Send RoE request with subfunction 0x03 onChangeOfDataIdentifier
        4.2 Receive positive response

        5.1 Send RoE request with subfunction 0x05 StartResponseOnEvent
        5.2 Receive positive response

        6.1 Change diagnostic session back to 0x03 extended session
        6.2 Receive positive response

        7.1 Request unlocking security level 0x01
        7.2 Receive positive response

        8.1 Update RoE configured DID via WDBI
        8.2 Receive positive response
        8.4 Wait for session timeout (S3server)
        8.3 RoE configured DID STRT response is received as RoE is stopped after switch to default session

        9.1 Send RoE.Stop
        9.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive the configured RoE STRT response after the session returned to default when P2 timer expired for exteded session
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Diagnostic Session Control - Set default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 8A 22 F1 8A', ignoreTimeout=True))

        test_step = 'Start RoE logic'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 00 ', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00', ignoreTimeout=True))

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
        test_step = ' Write values to F1 8A, len=16'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc2,
                dataRecord='01 DD DD FF 05 FF 07 08 09 0A FF 0C 0D 0E 0F FF',
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'No STRT response shall be sent'
        self.assertFalse(self.receiveWrapper(
            self.dc, '>', ignoreTimeout=True))

        test_step = 'Wait for S3server timeout'
        sleep(6)

        test_step = 'Wait for RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '62 F1 8A >', ignoreTimeout=True))

        test_step = 'Send RoE.StopRoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))


if __name__ == '__main__':
    unittest.main()
