########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ResponseHandling
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
#import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase ,tests, MissingTestDesign

class ResponseHandling_Physical(UdsTestCase):
    # Requirement [SWS_DM_00376] : Positive response processing
    @tests('SWS_DM_00376', 'SWS_DM_00390')
    @MissingTestDesign()
    def test_ResponseHandling_Positive_Response(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box.Physically-addressed diagnostic requests are sent to DM and responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set to 0.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

    # Requirement [SWS_DM_00861] : Negative response processing
    @tests('SWS_DM_00861', 'SWS_DM_00390')
    @MissingTestDesign()
    def test_ResponseHandling_Negative_Response(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Physically-addressed diagnostic requests(invalid) are sent to DM and negative responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set to 0 and 1 as NRC are independent of the setting when requests are physically addressed.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic Session Control - Subfuction not supported'
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x08, expectedResponseString='7F 10 12'), # subfunc not supported expected NRC 0x12
            msg=test_step
        )

    # Requirement [SWS_DM_00365] : Non-suppression of Negative response
    @MissingTestDesign()
    @tests('SWS_DM_00365')
    def test_ResponseHandling_Negative_Response_NonSuppression(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Physically-addressed diagnostic requests(invalid) are sent to DM and negative responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set to 0 and 1 as NRC are independent of the setting when requests are physically addressed.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Diagnostic Session Control - Unsupported Subfunc with SPR bit set to 1'
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x88, expectedResponseString='7F 10 12'), # SPR bit set to 1 in subfunc but subfunc is not supported, expected NRC 0x12
            msg=test_step
        )

    # Requirement [SWS_DM_00365] : Suppression of positive response
    @tests('SWS_DM_00365')
    @MissingTestDesign()
    def test_ResponseHandling_Positive_Response_Suppression(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box.Physically-addressed diagnostic request is sent to DM. DiagSessionControl request is used for testing. SPR bit is set to 1.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic Session Control - Default with SPR bit set to 1'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x81, expectedResponseString=' ', f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

    # Requirement ID 222979 : Execution of service in case of suppression of positive response
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222979')
    @MissingTestDesign()
    def test_ResponseHandling_Positive_Response_Suppression_Execution(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box.Physically-addressed diagnostic request is sent to DM. DiagSessionControl request is used for testing. SPR bit is set to 1.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Reset RingBuffers'
        self.assertTrue(
           utils.VRTE_ResetRingbuffers(self.netConfig),
           msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming'
        #Positive response is not suppressed
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x02, expectedResponseString='50 02 00 c8 01 f4', f_ResponseExpected=True),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default with SPR bit set to 1'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x81, expectedResponseString=' ', f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

        utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False)

        test_step = 'Check active diag session - Default'
        self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                  = self.netConfig,
            f_diagSessionFromCallback_1  ='01', #latest Session   (kDefaultSession)
            f_diagSessionFromCallback_2  ='02', #previous Session (kProgrammingSession)
         ), msg=test_step
        )

        test_step = 'Reset RingBuffers'
        self.assertTrue(
           utils.VRTE_ResetRingbuffers(self.netConfig),
           msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming with SPR bit set to 1'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x82, expectedResponseString=' ', f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False)

        test_step = 'After Session Timeout, Check active diag session changed from Programming to Default'
        self.assertTrue(
        utils.VRTE_CheckConversationStatus(
            f_netConfig                  = self.netConfig,
            f_diagSessionFromCallback_1  ='01', #latest Session   (kDefaultSession)
            f_diagSessionFromCallback_2  ='02', #previous Session (kProgrammingSession)
         ), msg=test_step
        )

        test_step = 'Reset RingBuffers'
        self.assertTrue(
           utils.VRTE_ResetRingbuffers(self.netConfig),
           msg=test_step
        )

        test_step = 'After Session Timeout, Check active diag session changed from Extended to Default'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x83, expectedResponseString=' ', f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False)

        test_step = 'Check active diag session - Extended'
        self.assertTrue(
        utils.VRTE_CheckConversationStatus(
            f_netConfig                  = self.netConfig,
            f_diagSessionFromCallback_1  ='01', #latest Session   (kDefaultSession)
            f_diagSessionFromCallback_2  ='03', #previous Session (kExtendedSession)
         ), msg=test_step
        )

        test_step = 'Reset RingBuffers'
        self.assertTrue(
           utils.VRTE_ResetRingbuffers(self.netConfig),
           msg=test_step
        )

        test_step = 'After Session Timeout, Check active diag session changed from Programming to Default'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x82, expectedResponseString=' ', f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False)

        test_step = 'Check active diag session - Default'
        self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                  = self.netConfig,
            f_diagSessionFromCallback_1  ='01', #latest Session   (kDefaultSession)
            f_diagSessionFromCallback_2  ='02', #previous Session (kProgrammingSession)
         ), msg=test_step
        )

    # Requirement ID 222980 : Non-Suppression of positive response, when SPR bit is set but intermediate NRC 0x78 is received
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222980', 'SWS_DM_00368')
    @MissingTestDesign()
    def test_ResponseHandling_WithSPR_And_NRC0x78(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out by using Python scripts that address the requests to DM on a Virtual machine and are Physically-addressed

        Internal Utility request with wait time (BB 06) is used and is physically addressed. SPR bit is set to 1 and an intermediate NRC0x78 is simulated by using an internal utility service with wait time configuration. . SPR bit is set to 1 and an intermediate NRC0x78 is simulated by using an internal utility service with wait time configuration.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Internal service- with wait time more than P2 time'
        #Positive response is expected  but after timeout
        self.assertTrue(
            utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 60', f_ExpectedNRC='', f_IsPositiveResponse=1),
            msg=test_step
        )

        test_step = 'Internal service- with wait time less than P2 time'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
           utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 10', f_ExpectedNRC='', f_IsPositiveResponse=1,f_ResponseExpected=False),
           msg=test_step
        )

        test_step = 'Internal service- with wait time more than P2 time and wrong length'
        #Negative response is expected  but after timeout
        self.assertTrue(
            utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 60 11 11', f_ExpectedNRC='13', f_IsPositiveResponse=0),
            msg=test_step
        )

        test_step = 'Internal service- with wait time less than P2 time and wrong subfunc'
        #Negative response is not suppressed
        self.assertTrue(
           utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 82 00 10', f_ExpectedNRC='12', f_IsPositiveResponse=0),
           msg=test_step
        )

#
# Test commented out until feature #956 is implemented. Then the requirement SWS_DM_00386 will get verified.
#
# class ResponseHandling_Physical_InvalidTesterCase(UdsTestCase):
#     @MissingTestDesign()
#     def setUp(self):
#        # Use special value for this test because otherwise we will get P2 timeouts when running QNX without HW acceleration.
#        self.p2_time = 1.0
#        super().setUp()

#     # Requirement ID _00386 : fDRAFTg Ignoring UDS message reception because DM is busy
#     @MissingTestDesign()
#     @pytest.mark.skip(reason="Will be addressed with feature #956, currently no NACK will be responded in case of busy conversation.")
#     @tests('SWS_DM_00386')
#     def test_SWS_00386(self):
#        test_step = 'Send doubled Wait for 10s (BB 06)'
#        self.assertTrue(
#           utils.transmitMessage(
#              self.dc,
#              f_SendString             = 'BB 06 27 10',
#              f_LogString              = 'Wait for specified time',
#              f_LogEnabled             = 1,
#              f_ExpectedResponseString = 'FB 06>',
#              f_ecu_logical_address    = None,
#              f_numberOfSends          = 2 # send request twice, expect NACK for 2nd send of request
#           ).outcome.ok
#        )

if __name__ == '__main__':
    unittest.main()
