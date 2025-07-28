# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
RequestFileTransfer
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests

class RequestFileTransfer(UdsTestCase):
    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_RequestFileTransfer_without_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test RequestFileTransfer configured with authentication role.

        Procedure
        ~~~~~~~~~

        Switch DM to programming session.
        unlock security level.
        Send request for service 0x38 and expect a negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response with NRC 0x34.

        '''
        test_step = 'Negative Response'
        self.assertTrue(
            utils.VRTE_RequestFileTransfer_ResponseCheck(
                self.dc,
                modeOfOperation='01',
                filePathAndNameLength='00 05',
                filePathAndName='42 6F 73 63 68',
                dataFormatIdentifier='00',
                fileSizeParameterLength='02',
                fileSizeUnCompressed='C3 50',
                fileSizeCompressed='75 30',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00019')
    def test_RequestFileTransfer_0x33_security_access_denied(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for service request RequestFileTransfer (0x38) with NRC 0x33 if the associated security level is not unlocked.

        Procedure
        ~~~~~~~~~

        Switch DM to programming session.
        Do not send request to unlock security level.
        Authenticate with required role.
        Send request for service 0x38 and expect a negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response with NRC 0x33 (Security Access Denied).

        '''
        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step
        )

        test_step = "0x33_security_access_denied"
        self.assertTrue(
            utils.VRTE_RequestFileTransfer_ResponseCheck(
                self.dc,
                modeOfOperation='00',
                filePathAndNameLength='00 00',
                filePathAndName='00',
                dataFormatIdentifier='',
                fileSizeParameterLength='',
                fileSizeUnCompressed='',
                fileSizeCompressed='',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00019', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00020', 'SWS_DM_01223')
    def test_RequestFileTransfer_0x22_conditionsNotCorrect_by_app(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for service request RequestFileTransfer (0x38) with NRC 0x22 if the application sends a negative response with NRC 0x22.

        Procedure
        ~~~~~~~~~

        Configure the application using a json file to define the negative response to be sent.
        Switch DM to programming session.
        Send request to unlock security level.
        Authenticate with required role.
        Send request for service 0x38 and expect a negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response with NRC 0x22 (Conditions Not Correct).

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
                pathlib.Path(__file__).parent/"TestAppData_0x38_NRC_0x22.json")),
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

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step
        )

        test_step = '0x22_RequestFileTransfer_conditionsNotCorrect'
        self.assertTrue(
            utils.VRTE_RequestFileTransfer_ResponseCheck(
                self.dc,
                modeOfOperation='00',
                filePathAndNameLength='00 00',
                filePathAndName='00',
                dataFormatIdentifier='',
                fileSizeParameterLength='',
                fileSizeUnCompressed='',
                fileSizeCompressed='',
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00019')
    def test_RequestFileTransfer_0x13_invalid_length_or_format(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for service RequestFileTransfer (0x38) with NRC 0x13 if the length of the request message is less than 5 bytes.

        Procedure
        ~~~~~~~~~

        Switch DM to programming session.
        Send request to unlock security level.
        Authenticate with required role.
        Send request for service 0x38 with a message length less than the minimum of 5 Bytes and expect negative response.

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
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step
        )

        test_step = 'RequestFileTransfer_invalid_message_length_or_invalid_format'
        record = ""
        self.assertTrue(
            utils.VRTE_RequestFileTransfer_ResponseCheck(
                self.dc,
                modeOfOperation='00',
                filePathAndNameLength='00',
                filePathAndName='',
                dataFormatIdentifier='',
                fileSizeParameterLength='',
                fileSizeUnCompressed='',
                fileSizeCompressed='',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00019', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00020', 'SWS_DM_01223')
    def test_RequestFileTransfer_Positive_response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service RequestFileTransfer (0x38) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Configure the application using json file to define the response to be sent back to the tester.
        Switch DM to programming session.
        Send request to unlock security level.
        Authenticate with required role.
        Send request for service 0x38 and expect a positive response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a positive response with the already defined bytestream.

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

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step
        )

        test_step = 'positive response'
        self.assertTrue(
            utils.VRTE_RequestFileTransfer_ResponseCheck(
                self.dc,
                modeOfOperation='01',
                filePathAndNameLength='00 05',
                filePathAndName='42 6F 73 63 68',
                dataFormatIdentifier='00',
                fileSizeParameterLength='02',
                fileSizeUnCompressed='C3 50',
                fileSizeCompressed='75 30',
                expectedResponseOrNRC='01 02 FF FF 00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
