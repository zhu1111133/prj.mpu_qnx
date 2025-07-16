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

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class ResponseHandling_Functional(UdsTestCase):
    # Requirement [SWS_DM_00862] : Suppression of negative response for functional addressing
    @tests('SWS_DM_00862', 'SWS_DM_00391')
    @MissingTestDesign()
    def test_ResponseHandling_Functional_Positive_Response(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Functionally-addressed diagnostic requests are sent to DM and responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set in some cases for positive response suppression testing.
        1.2. No dependencies
        1.3  No usage of mocks or stubs
        '''
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )


    # Requirement [SWS_DM_00862] : Suppression of negative response for functional addressing
    @tests('SWS_DM_00862', 'SWS_DM_00391')
    @MissingTestDesign()
    def test_ResponseHandling_Functional_Negative_Response(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Functionally-addressed diagnostic requests are sent to DM and responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set in some cases for positive response suppression testing.
        1.2. No dependencies
        1.3  No usage of mocks or stubs
        '''
        test_step = 'Diagnostic Session Control - Subfuction not supported'
        self.assertTrue(
             utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x08, expectedResponseString='', f_ecu_logical_address=0xE000, f_ResponseExpected=False), # expect no response
             msg=test_step
        )

    # Requirement [SWS_DM_00862] : Suppression of negative response for functional addressing
    @tests('SWS_DM_00862')
    @MissingTestDesign()
    def test_ResponseHandling_Functional_Negative_Response_NonSuppression(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Functionally-addressed diagnostic requests are sent to DM and responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set in some cases for positive response suppression testing.
        1.2. No dependencies
        1.3  No usage of mocks or stubs
        '''
        test_step = 'Diagnostic Session Control - Unsupported Subfunc with SPR bit set to 1'
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x88, expectedResponseString='', f_ecu_logical_address=0xE000, f_ResponseExpected=False), # SPR bit set to 1 in subfunc but subfunc is not supported, expected no response
            msg=test_step
        )

    # Requirement [SWS_DM_00862] : Suppression of negative response for functional addressing
    @tests('SWS_DM_00862')
    @MissingTestDesign()
    def test_ResponseHandling_Functional_Positive_Response_Suppression(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out in Canoe with DM being the black-box. Functionally-addressed diagnostic requests are sent to DM and responses are interpreted to obtain test results. DiagSessionControl request is used for testing. SPR bit is set in some cases for positive response suppression testing.
        1.2. No dependencies
        1.3  No usage of mocks or stubs
        '''

        test_step = 'Diagnostic Session Control - Default with SPR bit set to 1'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x81, f_ecu_logical_address=0xE000, f_ResponseExpected=False), # SPR bit set to 1 in subfunc to suppress positive response
            msg=test_step
        )

    # Requirement ID 222981 : Suppression of negative response for functional requests, when NRC 0x78 is used
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222981')
    @MissingTestDesign()
    def test_ResponseHandling_Functional_Functional_WithSPR_And_NRC0x78(self):
        '''
        Test Design
        -----------

        1.1. Tests are carried out by using Python scripts that address the requests to DM on a Virtual machine and are Physically-addressed
        Internal Utiity request with wait time (BB 06) is used and is functionally addressed. SPR bit is set to 1 and an intermediate NRC0x78 is simulated by using an internal utility service with wait time configuration.
        1.2. Dependencies for the test setup and how they are handled,
        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Internal service-functionally addressed with wait time more than P2 time'
        #Positive response is expected  but after timeout
        self.assertTrue(
            utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 60', f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=0xE000),
            msg=test_step
        )

        test_step = 'Internal service- functionally addressed with wait time less than P2 time'
        #Positive response is suppressed, hence no response is obtained
        self.assertTrue(
           utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 10', f_ExpectedNRC='', f_IsPositiveResponse=1, f_ecu_logical_address=0xE000,f_ResponseExpected=False),
           msg=test_step
        )

        utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False)

        test_step = 'Internal service- functionally addressed with wait time more than P2 time and wrong length'
        #Negative response is expected  but after timeout
        self.assertTrue(
            utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 86 00 60 11 11', f_ExpectedNRC='13', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000),
            msg=test_step
        )

        test_step = 'Internal service- functionally addressed with wait time less than P2 time and wrong subfunc'
        #Negative response is suppressed because of functional addressing
        self.assertTrue(
           utils.VRTE_InternalService_WaitFor_X_ms_ResponseCheck(self.dc, f_SendString='BE 82 00 10', f_ecu_logical_address=0xE000, f_ResponseExpected=False),
           msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
