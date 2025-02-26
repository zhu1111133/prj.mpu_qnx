# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
TransferData
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import pytest
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class TransferData(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00097', 'SWS_DM_00137', 'SWS_DM_00103')
    def test_TransferData_0x33_security_access_denied(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36-TransferData

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = "0x33_security_access_denied"
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_DM_00097', 'SWS_DM_00870', 'SWS_DM_00869', 'SWS_DM_00137')
    def test_TransferData_0x13_wrong_minimum_length(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for service TransferData (0x36) with NRC 0x13 if the length of the request message is less than 2 bytes.

        Procedure
        ~~~~~~~~~

        Switch DM to programming session.
        Send request to unlock security level.
        Send request for service 0x36 with a message length less than the minimum of 2 Bytes and expect negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response with NRC 0x13 (Incorrect Message Length Or Invalid Format).

        '''
        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_wrong_minimum_length_check'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='',
                transferRequestParameterRecord='',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00870', 'SWS_DM_00869', 'SWS_DM_00578', 'SWS_DM_00618', 'SWS_DM_00620', 'SWS_DM_00584', 'SWS_DM_00098', 'SWS_DM_00619', 'SWS_DM_00137', 'SWS_DM_00602', 'SWS_DM_00097', 'SWS_DM_00616', 'SWS_DM_00632')
    def test_TransferData_0x13_invalid_format_detected_by_app(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x13.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_invalid_message_length_or_invalid_format'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00619', 'SWS_DM_00602', 'SWS_DM_00616', 'SWS_DM_00097', 'SWS_DM_00618', 'SWS_DM_00584', 'SWS_DM_00620', 'SWS_DM_00870', 'SWS_DM_00869', 'SWS_DM_00578', 'SWS_DM_00137', 'SWS_DM_00632')
    def test_TransferData_0x24_request_sequence_error(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x24.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_invalid_message_length_or_invalid_format'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='24',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00870', 'SWS_DM_00578', 'SWS_DM_00137', 'SWS_DM_00618', 'SWS_DM_00869', 'SWS_DM_00097', 'SWS_DM_00584', 'SWS_DM_00602', 'SWS_DM_00620', 'SWS_DM_00616', 'SWS_DM_00619', 'SWS_DM_00632')
    def test_TransferData_0x31_request_out_of_range(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x31.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x31_request_out_of_range'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00097', 'SWS_DM_00584', 'SWS_DM_00869', 'SWS_DM_00870', 'SWS_DM_00578', 'SWS_DM_00137', 'SWS_DM_00602', 'SWS_DM_00619', 'SWS_DM_00618', 'SWS_DM_00616', 'SWS_DM_00620', 'SWS_DM_00632')
    def test_TransferData_0x71_transfer_data_suspended(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x71.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x71_transfer_data_suspended'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='71',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00619', 'SWS_DM_00137', 'SWS_DM_00618', 'SWS_DM_00620', 'SWS_DM_00616', 'SWS_DM_00602', 'SWS_DM_00578', 'SWS_DM_00870', 'SWS_DM_00584', 'SWS_DM_00869', 'SWS_DM_00632')
    def test_TransferData_0x72_general_programming_failure(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x72.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x72_general_programming_failure'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='72',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00619', 'SWS_DM_00137', 'SWS_DM_00584', 'SWS_DM_00618', 'SWS_DM_00870', 'SWS_DM_00578', 'SWS_DM_00869', 'SWS_DM_00620', 'SWS_DM_00616', 'SWS_DM_00602', 'SWS_DM_00632')
    def test_TransferData_0x73_wrong_block_sequence_counter(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x73.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x73_wrong_block_sequence_counter'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='00',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='73',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00616', 'SWS_DM_00620', 'SWS_DM_00137', 'SWS_DM_00584', 'SWS_DM_00618', 'SWS_DM_00619', 'SWS_DM_00602', 'SWS_DM_00578', 'SWS_DM_00869', 'SWS_DM_00870', 'SWS_DM_00632')
    def test_TransferData_0x92_voltage_too_high(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x92.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x92_voltage_too_high'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='92',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00616', 'SWS_DM_00584', 'SWS_DM_00137', 'SWS_DM_00620', 'SWS_DM_00578', 'SWS_DM_00870', 'SWS_DM_00602', 'SWS_DM_00618', 'SWS_DM_00869', 'SWS_DM_00619', 'SWS_DM_00632')
    def test_TransferData_0x93_voltage_too_low(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_0x36_NRC_0x93.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = '0x93_voltage_too_low'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='93',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00618', 'SWS_DM_00137', 'SWS_DM_00869', 'SWS_DM_00602', 'SWS_DM_00619', 'SWS_DM_00620', 'SWS_DM_00578', 'SWS_DM_00616', 'SWS_DM_00584', 'SWS_DM_00632')
    def test_TransferData_Positive_response(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x36 Transfer Data

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = 'positive response'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
