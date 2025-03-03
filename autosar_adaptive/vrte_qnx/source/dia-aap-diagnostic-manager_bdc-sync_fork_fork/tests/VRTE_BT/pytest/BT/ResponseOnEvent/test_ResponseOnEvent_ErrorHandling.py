# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ResponseOnEvent_ErrorHandling
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.udstest import UdsTestCase, tests

class ResponseOnEvent_ErrorHandling(UdsTestCase):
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
        receive_rtn = dc_instance.receive(payload, timeout=2)
        print('RX: %s' % receive_rtn.hex)
        return receive_rtn.outcome.ok
    
    def setUp(self):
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

        Send request for service 0x86 invalid subservice 0x0A and receive NRC 0x12 (subfunction not supported).

        Verification
        ~~~~~~~~~~~~

        NRC 0x12 is received due to ISO-reserved subfunction request.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Send RoE request with invalid subfunction'
        self.assertTrue(self.sendWrapper(self.dc, '86 0A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier without STRT field.

        Verification
        ~~~~~~~~~~~~

        NRC 0x13 is received due to malformed RoE configuration request.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Send RoE.RequestOnChangeOfDataIdentifier without STRT field'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 13'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request for 0x03 onChangeOfDataIdentifier with invalid eventWindow value (0xFF is ISOSAEReserved).

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'NRC the specified eventWindowTime is invalid;'
        # According to ISO-14229-1:2020: EWT range 09 to FF is reserved for ISO/SAE
        self.assertTrue(self.sendWrapper(self.dc, '86 03 FF F1 90 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier with invalid combination of event window and storage request.

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'NRC if a combination of finite event window and storageState equal to storeEvent is requested;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(self.dc, '86 43 03 F1 90 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier for unsupported DID.

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'NRC if the requested DID is not supported ...'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 FF FF 22 F1 90', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier with “suppressPosResponseMessageIndicationBit” set to 1.

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'Send Roe.onChangeOfDataIdentifier with “suppressPosResponseMessageIndicationBit” set to 1;'
        self.assertTrue(self.sendWrapper(self.dc, '86 83 02 F1 82 22 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier for DID which exceeds DEXT configured DiagnosticResponseOnEventClass.maxSupportedDIDLength.

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'if the serviceToRespondToRecord is larger than the maximum length supported in the server'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 82 22 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier for undefined STRT record refers to invalid DID.

        Verification
        ~~~~~~~~~~~~

        For each test case a NRC 0x31 is received as the request or response condition are not correct.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'if the serviceToRespondToRecord defines a not supported service'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 82 09 F1 82', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier for DID F1 82, F1 90, F1 8A, F1 92.

        Verification
        ~~~~~~~~~~~~

        Receive positive responses for request of subfunction 0x03 onChangeOfDataIdentifier as long as the configured maximum number of RoE onChangeOfDataIdentifier is not reached. Receive NRC 0x31 in case the onChangeOfDataIdentifier request would exceed the configured maximum number of RoE onChangeOfDataIdentifier.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'if the SubFunction is equal to onChangeOfDataIdentifier and the number of active configured onChangeOfDataIdentifier events of this kind is already equal to MaxNumChangeOfDataIdentfierEvents'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 93 22 F1 93', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 93 22 F1 93'))

        test_step = 'register 2nd RoE DID'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 91 22 F1 91', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 03 00 02 F1 91 22 F1 91'))

        test_step = 'try registering 3nd RoE DID, expect NRC 0x31'
        self.assertTrue(self.sendWrapper(self.dc, '86 03 02 F1 8A 22 F1 8A', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 31'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request 0x03 onChangeOfDataIdentifier and enabled storge bit (0x40). (Subfunction will result in 0x43)

        Verification
        ~~~~~~~~~~~~

        Receive NRC 0x12 when requesting a subfunction other then startResponseOnEvent (0x05) in combination with enabled storage bit.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'the storeEvent bit is set and a SubFunction different to startResponseOnEvent was requested;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(self.dc, '86 43 02 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefined
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE subfunction request for with storage bit enabled and event window time is not 'infinite'.

        Verification
        ~~~~~~~~~~~~

        NRC 0x12 is received due to mismatching RoE request parameters
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'the storeEvent bit is set and the eventWindowTime is different to infinite;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(self.dc, '86 43 06 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefinition
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))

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

        Send RoE request for with storage bit enabled and subfunction is not supported.

        Verification
        ~~~~~~~~~~~~

        NRC 0x12 is received due to mismatching RoE request parameters
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 06 00 00'))

        test_step = 'the storeEvent bit is set and subfunction is not supported;'
        # storageStage=1 => LEV_ETP + 0x40
        self.assertTrue(self.sendWrapper(self.dc, '86 4A 06 F1 82 22 F1 82', test_step))
        # ISO defines NRC 0x31 for this use case, project required redefinition
        self.assertTrue(self.receiveWrapper(self.dc, '7F 86 12'))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(self.dc, 'C6 00 00 00'))


if __name__ == '__main__':
    unittest.main()
