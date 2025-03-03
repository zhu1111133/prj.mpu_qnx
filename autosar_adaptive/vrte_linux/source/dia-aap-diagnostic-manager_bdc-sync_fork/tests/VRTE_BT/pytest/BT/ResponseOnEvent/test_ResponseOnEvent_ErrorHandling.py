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

from lib.udstest import UdsTestCase, tests, draft, TEST_RESULT_PATH, _initial_file_time_stamp


class ResponseOnEvent_ErrorHandling(UdsTestCase):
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

    def tearDown(self):
        super().tearDown()

    @tests('SWS_DM_00491', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00025')
    def test_RoE_request_NRC_12_SFNS(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x12 (subfunction not supported) according to ISO-14229-1:2020.
        According to ISO RoE subfunctions 0x0A to 0x3F are ISO/SAE reserved and will therefore be used to demonstrate NRC 0x12.

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send invalid subfunction request
        3.2 Receive NRC 0x12 (subfunction not supported)

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        NRC 0x12 is received due to ISO-reserved subfunction request.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE request with invalid subfunction'
        self.assertTrue(self.sendWrapper(self.dc, '86 0A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 12', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_13_IMLOIF_request_too_short(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x13 (incorrect message length or invalid format) according to ISO-14229-1:2020 based on RoE request for subservice 0x03 onChangeOfDataIdentifier with a payload too short.

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE.RequestOnChangeOfDataIdentifier without STRT field
        3.2 Receive ACK

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        NRC 0x13 is received due to malformed RoE configuration request.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier without STRT field'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 13', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00494')
    @pytest.mark.skip(reason="draft - Roe features not yet activated")
    @draft()
    def test_RoE_request_NRC_31_ROOR_eventTypeRecord_invalid(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if it detects an error in the eventTypeRecord parameter;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        !! Test case 4.x disabled for now as functionality is not yet implemented
        3.1 Send RoE request for subfunction 0x07 (onComparisonOfValues)
        3.2 Receive NRC 0x31 due to "if it detects an error in the eventTypeRecord parameter"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'NRC if it detects an error in the eventTypeRecord parameter;'
        self.assertTrue(self.sendWrapper(self.dc, '86 07 01 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_DM_01117')
    def test_RoE_request_NRC_31_ROOR_eventWindowTime_invalid(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the specified eventWindowTime is invalid;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request for 0x03 onChangeOfDataIdentifier with invalid eventWindow value (0xFF is ISOSAEReserved)
        3.2 Receive NRC 0x31 due to "if the specified eventWindowTime is invalid"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'NRC the specified eventWindowTime is invalid;'
        # According to ISO-14229-1:2020: EWT range 09 to FF is reserved for ISO/SAE
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 FF F1 90 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_DM_01117')
    def test_RoE_request_NRC_12_SFNS_finite_EWT_storage_on(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if a combination of finite event window and storageState equal to storeEvent is requested;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request 0x03 onChangeOfDataIdentifier with invalid combination of event window and storage request
        3.2 Receive NRC 0x31 due to "if a combination of finite event window and storageState equal to storeEvent is requested"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'NRC if a combination of finite event window and storageState equal to storeEvent is requested;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(
            self.dc, '86 43 03 F1 90 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 12', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_31_ROOR_DID_unsupported(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the requested DID is not supported or the DID length exceeds the supported length of the server;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request 0x03 onChangeOfDataIdentifier for unsupported DID
        3.2 Receive NRC 0x31 due to "NRC if the requested DID is not supported ..."

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'NRC if the requested DID is not supported ...'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 FF FF 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_31_ROOR_suprPosRespBit(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the serviceToRespondToRecord has the “suppressPosResponseMessageIndicationBit” set to '1';

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        !! Test case 8.x currently disabled as a matching DID needs to be identified
        3.1 Send RoE request 0x03 onChangeOfDataIdentifier with “suppressPosResponseMessageIndicationBit” set to 1
        3.2 Receive NRC 0x31 due to "if the serviceToRespondToRecord has the “suppressPosResponseMessageIndicationBit” set to '1'"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send Roe.onChangeOfDataIdentifier with “suppressPosResponseMessageIndicationBit” set to 1;'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 83 02 F1 82 22 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_DM_01121')
    def test_RoE_request_NRC_31_ROOR_DID_exceeds_maxLen(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the serviceToRespondToRecord is larger than the maximum length supported in the server;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        !! Test case 3.x currently disabled as details not fully clear up to now
        3.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID which exceeds DEXT configured DiagnosticResponseOnEventClass.maxSupportedDIDLength
        3.2 Receive NRC 0x31 due to "if the serviceToRespondToRecord is larger than the maximum length supported in the server"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'if the serviceToRespondToRecord is larger than the maximum length supported in the server'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 82 22 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_31_ROOR_STRT_unsupported(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the serviceToRespondToRecord defines a not supported service

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request 0x03 onChangeOfDataIdentifier for undefined STRT record refers to invalid DID
        3.2 Receive NRC 0x31 due to "if the serviceToRespondToRecord defines a not supported service"

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'if the serviceToRespondToRecord defines a not supported service'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 82 09 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_DM_01119')
    def test_RoE_request_NRC_31_ROOR_MaxNumChangeOfDataIdentfierEvents_exeeded(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the SubFunction is equal to onChangeOfDataIdentifier and the number of active configured onChangeOfDataIdentifier events of this kind is already equal to MaxNumChangeOfDataIdentfierEvents


        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID F1 82
        3.2 Receive positive respone

        4.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID F1 90
        4.2 Receive positive respone

        5.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID F1 8A
        5.2 Receive positive respone

        6.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID F1 92
        6.2 Receive positive respone

        7.1 Send RoE request 0x03 onChangeOfDataIdentifier for DID F1 98
        7.2 Receive NRC 0x31 as the configured maximum number of RoE DIDs is exceeded

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive positive responses for request of subfunction 0x03 onChangeOfDataIdentifier as long as the configured maximum number of RoE onChangeOfDataIdentifier is not reached. Receive NRC 0x31 in case the onChangeOfDataIdentifier request would exceed the configured maximum number of RoE onChangeOfDataIdentifier.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'if the SubFunction is equal to onChangeOfDataIdentifier and the number of active configured onChangeOfDataIdentifier events of this kind is already equal to MaxNumChangeOfDataIdentfierEvents'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 93 22 F1 93', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 93 22 F1 93', ignoreTimeout=True))

        test_step = 'register 2nd RoE DID'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 91 22 F1 91', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 03 00 02 F1 91 22 F1 91', ignoreTimeout=True))

        test_step = 'try registering 3nd RoE DID, expect NRC 0x31'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 31', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_01120')
    @pytest.mark.skip(reason="draft - Roe features not yet implemented")
    @draft()
    def test_RoE_request_NRC_31_ROOR_MaxNumComparisionOfValueEvents_exeeded(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Receive NRC 0x31 (request out of range) according to ISO-14229-1:2020.
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        This test case shall cover the following requirements from ISO:
        - if the SubFunction is equal to onComparisonOfValues and the number of active configured onComparisonOfValues events of this kind is already equal to MaxNumComparisionOfValueEvents


        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        Test not yet covered as subfunction 0x07 onComparisonOfValues is not yet supported

        X.1 Send RoE.Stop
        X.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive positive responses for request of subfunction 0x07 onComparisonOfValues as long as the configured maximum number of RoE onComparisonOfValues is not reached. Receive NRC 0x31 in case the onComparisonOfValues request would exceed the configured maximum number of RoE onComparisonOfValues.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'if the SubFunction is equal to onComparisonOfValues and the number of active configured onComparisonOfValues events of this kind is already equal to MaxNumComparisionOfValueEvents;'

        # ToDo: Not yet supported

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_12_SFNS_storebit_for_non_start_subfunction(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        See chapter "Known Limitations" for further details.
        This test case shall cover the following requirements from ISO:
        - the storeEvent bit is set and a SubFunction different to startResponseOnEvent was requested


        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE subfunction 0x03 onChangeOfDataIdentifier and enabled storge bit (0x40). (Subfunction will result in 0x43)
        3.2 Receive NRC 0x12 as storage bit is contained in a subfunction request other then startResponseOnEvent (0x5)

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive NRC 0x12 when requesting a subfunction other then startResponseOnEvent (0x05) in combination with enabled storage bit.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'the storeEvent bit is set and a SubFunction different to startResponseOnEvent was requested;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(
            self.dc, '86 43 02 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefined
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 12', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491', 'SWS_DM_01117')
    def test_RoE_request_NRC_12_SFNS_storebit_with_non_inifinite_EWT(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        See chapter "Known Limitations" for further details.
        This test case shall cover the following requirements from ISO:
        - the storeEvent bit is set and the eventWindowTime is different to infinite

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request for with storage bit enabled and event window time is not 'infinite'
        3.2 Receive NRC 0x12 as combination of storage bit with EWT not 'infinite'

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        NRC 0x12 is received due to mismatching RoE request parameters
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'the storeEvent bit is set and the eventWindowTime is different to infinite;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(
            self.dc, '86 43 06 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefinition
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 12', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00491')
    def test_RoE_request_NRC_12_SFNS_storebit_with_unsupported_subfunction(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        ISO-14229-1:2020 lists multiple scenarios which will cause NRC 0x31.
        See chapter "Known Limitations" for further details.
        This test case shall cover the following requirements from ISO:
        - a SubFunction different to startResponseOnEvent was requested;

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request for with storage bit enabled and subfunction is not supported
        3.2 Receive NRC 0x12 due to storeEvent bit set and unsupported subfunction requested

        4.1 Send RoE.Stop
        4.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        NRC 0x12 is received due to mismatching RoE request parameters
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'the storeEvent bit is set and subfunction is not supported;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(
            self.dc, '86 4A 06 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefinition
        self.assertTrue(self.receiveWrapper(
            self.dc, '7F 86 12', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))


if __name__ == '__main__':
    unittest.main()
