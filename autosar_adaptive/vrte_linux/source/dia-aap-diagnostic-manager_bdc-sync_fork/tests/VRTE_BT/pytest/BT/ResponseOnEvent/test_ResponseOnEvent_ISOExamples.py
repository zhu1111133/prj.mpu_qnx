########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ResponseOnEvent_ISOExamples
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

class ResponseOnEvent_ISOExamples(UdsTestCase):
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

    @tests('SWS_DM_00494')
    @pytest.mark.skip(reason="draft - Roe features not yet implemented")
    @draft()
    def test_RoE_ISOExample_1_OnDTCChange(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Replicate ISO-14229-1:2020 defined RoE example #1 (page 144ff)

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request with subfunction 0x01 onDTCStatusChange and finite event window time
        3.2 Receive positive response as listed in ISO document

        4.1 Send RoE subfunction 0x05 StartResponseOnEvent
        4.2 Receive positive response as listed in ISO document

        5.1 Change RoE registered DTC (!! TBD)
        5.2 Receive positive response after changing RoE registered DTC
        5.3 Receive RoE STRT response for changed DTC

        6.1 Send RoE subfunction 0x04 reportActivatedEvents
        6.2 Receive positive response with activated events as listed in ISO document

        7.1 Wait until event window time has expired
        7.2 Receive final positive response from RoE according to ISO document

        8.1 Send RoE.Stop
        8.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive responses as defined in ISO
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE request for onDTCStatusChange, doNotStoreEvent, suppressPosRspMsgIndicationBit = FALSE'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 01 08 01 19 01 01', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 01 00 08 01 19 01 01', ignoreTimeout=True))

        test_step = 'Start RoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 08', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00 08', ignoreTimeout=True))

        # Trigger DTC change!

        test_step = 'receive RoE STRT response'
        self.assertTrue(self.receiveWrapper(
            self.dc, '59 01 FF 00 00 04', ignoreTimeout=True))

        test_step = 'Send RoE request for reportActivedEvents, doNotStoreEvent, suppressPosRspMsgIndicationBit = FALSE'
        self.assertTrue(self.sendWrapper(self.dc, '86 04 08', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 04 01 01 08 01 19 01 01', ignoreTimeout=True))

        # wait for event window to get exired

        test_step = 'Wait for final RoE response'
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 04 01 01 08 01 19 01 01', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00494')
    @pytest.mark.skip(reason="draft - Roe features not yet implemented")
    @draft()
    def test_RoE_ISOExample_2_OnDTCStatusChange(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Replicate ISO-14229-1:2020 defined RoE example #2 (page 149ff)

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE configuration request 0x01 onDTCStatusChange with infinite event window time
        3.2 Receive positive response as listed in ISO document

        4.1 Send RoE subfunction 0x05 StartResponseOnEvent
        4.2 Receive positive response as listed in ISO document

        5.1 Change RoE registered DTC (!! TBD)
        5.2 Receive positive response after changing RoE registered DTC
        5.3 Receive RoE STRT response for changed DTC

        6.1 Send RoE.Stop
        6.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive responses as defined in ISO
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE request for onDTCStatusChange, doNotStoreEvent, suppressPosRspMsgIndicationBit = FALSE'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 01 02 01 19 01 01', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 01 00 02 01 19 01 01', ignoreTimeout=True))

        test_step = 'Start RoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00 02', ignoreTimeout=True))

        # Trigger event

        test_step = 'Wait for RoE STRT response'
        # ToDo: double check value of 2nd byte in response
        self.assertTrue(self.receiveWrapper(
            self.dc, '59 00 00 04', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00494')
    @pytest.mark.skip(reason="draft - Roe features not yet activated")
    @draft()
    def test_RoE_ISOExample_4_ReportMostRecentDtcOnStatusChange(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Replicate ISO-14229-1:2020 defined RoE example #4 (page 156ff)

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request subfunction 0x08 reportMostRecentDtcOnStatusChange
        3.2 Receive positive response

        4.1 Send RoE subfunction 0x05 StartResponseOnEvent
        4.2 Receive positive response as listed in ISO document

        5.1 Trigger event (TBD!!!)
        5.2 Receive positive response for event trigger
        5.3 Receive STRT response according to ISO document

        6.1 Send RoE.Stop
        6.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        Receive responses as defined in ISO
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE request for reportMostRecentDtcOnStatusChange, doNotStoreEvent, suppressPosRspMsgIndicationBit = FALSE'
        self.assertTrue(self.sendWrapper(self.dc, '86 08 02 0D', test_step))
        # ToDo: doublecheck response
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 08 >', ignoreTimeout=True))

        test_step = 'Start RoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00 02', ignoreTimeout=True))

        # Trigger event (ISO: set DTC 12A04 to failed)

        test_step = 'Wait for RoE STRT response'
        # ToDo: doublecheck response
        self.assertTrue(self.receiveWrapper(
            self.dc, '59 0D FF 12 A1 04 01', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

    @tests('SWS_DM_00494')
    @pytest.mark.skip(reason="draft - Roe features not yet activated")
    @draft()
    def test_RoE_ISOExample_5_ReportDTCRecordInformationOnDtcStatusChange(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Replicate ISO-14229-1:2020 defined RoE example #5 (page 156ff)

        Procedure
        ~~~~~~~~~
        1.1 Send TestAppData.json file to DM

        2.1 Send RoE.Clear
        2.2 Receive ACK

        3.1 Send RoE request subfunction 0x09 reportDTCRecordInformationOnDcStatusChange
        3.2 Receive positive response

        4.1 Send RoE subfunction 0x05 StartResponseOnEvent
        4.2 Receive positive response as listed in ISO document

        5.1 Trigger event (TBD!!!)
        5.2 Receive positive response for event trigger
        5.3 Receive STRT response according to ISO document

        6.1 Send RoE.Stop
        6.2 Receive ACK

        Verification
        ~~~~~~~~~~~~
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
            pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Send RoE.RequestClearResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 06 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 06 00 00', ignoreTimeout=True))

        test_step = 'Send RoE request for reportDTCRecordInformationOnDtcStatusChange, doNotStoreEvent, suppressPosRspMsgIndicationBit = FALSE'
        self.assertTrue(self.sendWrapper(
            self.dc, '86 09 02 08 06 12', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 09 >', ignoreTimeout=True))

        test_step = 'Start RoE'
        self.assertTrue(self.sendWrapper(self.dc, '86 05 02', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 05 00 00 02', ignoreTimeout=True))

        # Trigger event (ISO: set DTC 12A04 to failed)

        # ToDo: doublecheck response
        self.assertTrue(self.receiveWrapper(
            self.dc, '59 06 12 A1 04 0B 12 03 02 >', ignoreTimeout=True))

        test_step = 'Send RoE.RequestStopResponseOnEvent'
        self.assertTrue(self.sendWrapper(self.dc, '86 00 00', test_step))
        self.assertTrue(self.receiveWrapper(
            self.dc, 'C6 00 00 00', ignoreTimeout=True))

if __name__ == '__main__':
    unittest.main()
