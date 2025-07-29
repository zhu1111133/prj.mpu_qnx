# @copyright 2023-2024 ETAS GmbH. All rights reserved.

'''
Authentication
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

from lib.test_app_manager.dia_test_app_manager import AuthenticationType
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.udstest import UdsTestCase, tests
import lib.utils as utils
import unittest
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager


class Authentication(UdsTestCase):

    @tests('SWS_DM_01226')
    def test_0x12_subFunctionNotSupported(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x12 (subFunctionNotSupported) for not supported Authentication subFunctions
        verifyProofOfOwnershipUnidirectional(0x06)
        verifyProofOfOwnershipBidirectional(0x07)
        requestChallengeForAuthentication(0x05)

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction verifyProofOfOwnershipUnidirectional(0x06)
        Send request for service 0x29 subFunction verifyProofOfOwnershipBidirectional(0x07)
        Send request for service 0x29 subFunction requestChallengeForAuthentication(0x05)

        Verification
        ~~~~~~~~~~~~

        DM sends a negative response with NRC 0x12 (subFunctionNotSupported).

        '''
        test_step = '0x12_verifyProofOfOwnershipUnidirectional_subFunctionNotSupported'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='06', commConfig='01', clientCertLength='03',
                                                        certClient='11 22 11', clientChallengeLength='', challengeClient='00', expectedResponseOrNRC='12', isPositiveResponse=0),
            msg=test_step
        )

        test_step = '0x12_verifyProofOfOwnershipVidirectional_subFunctionNotSupported'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='07', commConfig='01', clientCertLength='03',
                                                        certClient='11 22 33', clientChallengeLength='', challengeClient='00', expectedResponseOrNRC='12', isPositiveResponse=0),
            msg=test_step
        )

        test_step = '0x12_requestChallengeForAuthentication_subFunctionNotSupported'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='05', commConfig='01', clientCertLength='03',
                                                        certClient='22 11 33', clientChallengeLength='', challengeClient='00', expectedResponseOrNRC='12', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01230')
    def test_VerifyCertificateUnidirectional_InputParameters(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM correctly serialize the input parameters and sends to the Application.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateUnidirectional(0x01)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateUnidirectional'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='11 00 05 01 02 03 04 05 00 04 05 02 02 03', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01231')
    def test_VerifyCertificateUnidirectional_0x13_incorrectMessageLengthOrInvalidFormat(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x13 for Authentication subFunction VerifyCertificateUnidirectional(0x01) with  if the length of the request message is less than expected length.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateUnidirectional(0x01) with a message length less than the minimum of 8 Bytes and expect negative response.

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x13 (Incorrect Message Length Or Invalid Format).

        '''
        test_step = 'Diagnostic_VerifyCertificateUnidirectional_invalid payload length'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04',
                                                        certClient='11 22 33 44', clientChallengeLength='', challengeClient='55 44 33 22', expectedResponseOrNRC='13', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01231')
    def test_VerifyCertificateUnidirectional_0x54_certificateVerificationFailedInvalidContent(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for  Authentication subFunction VerifyCertificateUnidirectional(0x01) with NRC 0x54 if the application sends a negative response with NRC 0x54.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateUnidirectional(0x01) and expect a negative response..

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x54 (certificate validation failed - invalid content).

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_NRC_54.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateUnidirectional'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04',
                                                        certClient='11 44 22 11', clientChallengeLength='00 01', challengeClient='11', expectedResponseOrNRC='54', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01233')
    def test_VerifyCertificateUnidirectional_PositiveResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction VerifyCertificateUnidirectional(0x01) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateUnidirectional(0x01)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateUnidirectional'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='11 00 05 01 02 03 04 05 00 04 05 02 02 03', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01235','SWS_DM_01238')
    def test_VerifyCertificateBidirectional_InputParameters_PositiveResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction VerifyCertificateBidirectional(0x02) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateBidirectional(0x02)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateBidirectional'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='02', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='11 00 05 01 02 03 04 05 00 04 AA BB CC DD 00 02 AB CD 00 04 05 02 02 03', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01235','SWS_DM_00098')
    def test_VerifyCertificateBidirectional_0x13_incorrectMessageLengthOrInvalidFormat(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a NRC 0x13 for service subFunction VerifyCertificateBidirectional(0x02) if the length of the request message is less than expected length.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateBidirectional(0x02)

        Verification
        ~~~~~~~~~~~~

        DM sends NRC 0x13 (Incorrect Message Length Or Invalid Format) when the request length is invalid.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateBidirectional_InvalidLength'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='02', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='13', isPositiveResponse=0),  # Negative response (NRC 0x13) expected
            msg=test_step
        )

    @tests('SWS_DM_01235','SWS_DM_01236')
    def test_VerifyCertificateBidirectional_0x54_certificateVerificationFailedInvalidFormat(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for Authentication subFunction VerifyCertificateBidirectional(0x02) with NRC 0x54 if the application sends a negative response with NRC 0x54.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateBidirectional(0x02)

        Verification
        ~~~~~~~~~~~~

        DM sends a negative response with NRC 0x54 (certificate validation failed - invalid format).

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC_54.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateBidirectional_NRC54'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='02', commConfig='01', clientCertLength='00 04', certClient='11 11 33 44', clientChallengeLength='00 01',
                                                        challengeClient='55', expectedResponseOrNRC='54', isPositiveResponse=0),  # Negative response (NRC 0x54) expected
            msg=test_step
        )

    @tests('SWS_DM_01235','SWS_DM_01236')
    def test_VerifyCertificateBidirectional_0x55_certificateVerificationFailedInvalidContent(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends the same NRC (e.g. NRC 0x55) set by application for service subFunction VerifyCertificateBidirectional(0x02).

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateBidirectional(0x02) with incorrect certificate client.

        Verification
        ~~~~~~~~~~~~

        DM sends NRC 0x55 (kcertificateVerificationFailedInvalidContent) set by the application when an invalid client certificate is received.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_VerifyCertificateBidirectional_NRC55'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='02', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 11', expectedResponseOrNRC='55', isPositiveResponse=0),  # Negative response (NRC 0x55) expected
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01240')
    def test_proofOfOwnership_InputParameters(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM correctly serialize the input parameters and sends to the Application.

        Procedure
        ~~~~~~~~~
        Send request for service 0x29 subFunction proofOfOwnership(0x03)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_proofOfOwnership'
        self.assertTrue(
            utils.VRTE_Authentication_proofOfOwnership(self.dc, authSubFunction='03', pownClientLength='00 04', pownClient='44 33 22 11', ephemeralPublicKeyClientLength='00 04',
                                                       ephemeralPublicKeyClient='55 44 22 11', expectedResponseOrNRC='12 00 05 01 02 03 04 05', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01241')
    def test_proofOfOwnerShip_NRCHandling(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that tester receives a negative response 0x24 for proofOfOwnership from application.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction proofOfOwnership(0x03)

        Verification
        ~~~~~~~~~~~~

        Tester received a negative response with NRC 0x24 (requestSequenceError).

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_NRC_24.json")),
            msg=test_step
        )

        test_step = 'ProofOfOwnership_RequestSequenceError'
        self.assertTrue(
            utils.VRTE_Authentication_proofOfOwnership(self.dc, authSubFunction='03', pownClientLength='00 04', pownClient='11 22 33 22',
                                                       ephemeralPublicKeyClientLength='00 00', ephemeralPublicKeyClient='', expectedResponseOrNRC='24', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01241')
    def test_proofOfOwnership_0x13_incorrectMessageLengthOrInvalidFormat(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x13 for Authentication subFunction proofOfOwnership(0x03) with  if the length of the request message is less than expected length.

        Procedure
        ~~~~~~~~~
        Send request for service 0x29 subFunction proofOfOwnership(0x03) with a message length is not correctly encoded in the payload

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x13 (Incorrect Message Length Or Invalid Format).

        '''
        test_step = '0x13_proofOfOwnership_incorrectMessageLengthOrInvalidFormat'
        self.assertTrue(
            utils.VRTE_Authentication_proofOfOwnership(self.dc, authSubFunction='03', pownClientLength='00 04', pownClient='44 33 22 11',
                                                       ephemeralPublicKeyClientLength='00 03', ephemeralPublicKeyClient='55 44 22 11', expectedResponseOrNRC='13', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01241')
    def test_proofOfOwnership_0x51_conditionsNotCorrect(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x51 for Authentication subFunction proofOfOwnership(0x03) if the application sends a negative response with NRC 0x51.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction proofOfOwnership(0x03) and expect a negative response.

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x51 (conditionNotCorrect).

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData_NRC_51.json")),
            msg=test_step
        )

        test_step = '0x22_proofOfOwnership_conditionNotCorrect'
        self.assertTrue(
            utils.VRTE_Authentication_proofOfOwnership(self.dc, authSubFunction='03', pownClientLength='00 03', pownClient='01 11 12',
                                                       ephemeralPublicKeyClientLength='00 02', ephemeralPublicKeyClient='11 22', expectedResponseOrNRC='51', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01243')
    def test_proofOfOwnership_PositiveResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction proofOfOwnership(0x03) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~
        Send request for service 0x29 subFunction proofOfOwnership(0x03)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_proofOfOwnership'
        self.assertTrue(
            utils.VRTE_Authentication_proofOfOwnership(self.dc, authSubFunction='03', pownClientLength='00 04', pownClient='44 33 22 11', ephemeralPublicKeyClientLength='00 04',
                                                       ephemeralPublicKeyClient='55 44 22 11', expectedResponseOrNRC='12 00 05 01 02 03 04 05', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01244')
    def test_Authentication_deAuthenticate(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction deAuthenticate(0x00) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction deAuthenticate(0x00)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response with return Value 10( DeAuthentication successfull ).

        '''

        test_step = 'Diagnostic_deAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01246')
    def test_Authentication_Configuration(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction AuthenticationConfiguration(0x08) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 with subFunction AuthenticationConfiguration(0x08)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response with return Value 02( AuthenticationConfiguration APCE ).

        '''

        test_step = 'Diagnostic_AuthenticationConfiguration'
        self.assertTrue(
            utils.VRTE_Authentication_Configuration(
                self.dc, authSubFunction='08', expectedResponseOrNRC='02', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01244', 'SWS_DM_01245')
    def test_authentication_transition_using_deauthenticate_subfunction(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test the behavior for authentication state transition from 'kAuthenticated' to 'kDeAuthenticated' after sending request with deAuthenticate subfunction.

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of authentication and check if state is 'kDeAuthenticated'.
        Send read data by identifier request with DID = 0xF1AF to validate default roles.
        Send write data by indentifier request with DID = 0xF1AF to validate behaviour for default roles.
        Send request to test application for authentication.
        Send write data by indentifier request with DID = 0xF1AF (Access Permission = AP_DeveloperAndProduction) and expect positive response.
        Send request with deAuthenticate subfunction.
        Validate authentication state change.
        Send read data by identifier request with DID = 0xF1AF to validate roles are set to default.
        Send write data by indentifier request with DID = 0xF1AF to validate roles are set to default.

        Verification
        ~~~~~~~~~~~~

        Verify that WDBI service with DID=0xF1AF is accepted and positive response for the same is received when state is authenticated.
        Verify that roles are set to default after deauthentication.
        '''
        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Read default authentication state.'
        self.assertTrue(
            utils.DiaTestAppManager(self.netConfig).get_client_authentication_state(
                f_expectedState=AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) with default authentication role.'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            utils.DiaTestAppManager(self.netConfig).authenticate_client(
                f_auth_roles='Developer'),
            msg=test_step
        )

        test_step = 'Check state after authentication.'
        self.assertTrue(
            utils.DiaTestAppManager(self.netConfig).get_client_authentication_state(
                f_expectedState=AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response after authentication.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Send deauthenticate request'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

        test_step = 'Read authentication state after deauthentication.'
        self.assertTrue(
            utils.DiaTestAppManager(self.netConfig).get_client_authentication_state(
                f_expectedState=AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) DID positive response after roles set to default.'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) negative response after roles set to default.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01226')
    def test_VerifyTransmitCertificate_0x13_incorrectmessageLength(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x13 for Authentication subFunction TransmitCertificate(0x04) if the length of the request message is less than expected length.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction TransmitCertificate(0x04) with a message length is not correctly encoded in the payload.

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x13 (Incorrect Message Length Or Invalid Format).

        '''
        # incorrect message payload with only 4 byte of certificate data for length 5
        test_step = '0x13_transmitCertificate_incorrectMessageLengthOrInvalidFormat'
        self.assertTrue(
            utils.VRTE_Authentication_transmitCertificate(self.dc, authSubFunction='04', certificateEvaluationId='00 0A', lengthOfCertificateData='00 05',
                                                          certificateData='11 44 22 11', expectedResponseOrNRC='13', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01248', 'SWS_DM_01249')
    def test_VerifyTransmitCertificate_0x55_certificateVerificationFailedInvalidContent(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for Authentication subFunction TransmitCertificate(0x04) with NRC 0x55 if the send certificate data is not equal to certificate data stored in application.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction TransmitCertificate(0x04) with random certificate data and expect a negative response..

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x55 (certificate validation failed - invalid content).

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # incorrect certificate data test
        test_step = 'Diagnostic_TransmitCertificate'
        self.assertTrue(
            utils.VRTE_Authentication_transmitCertificate(self.dc, authSubFunction='04', certificateEvaluationId='00 0A', lengthOfCertificateData='00 05',
                                                          certificateData='11 44 22 11 12', expectedResponseOrNRC='55', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01247')
    def test_VerifyTransmitCertificate_0x31_incorrectEvaluationID(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x31 for Authentication subFunction TransmitCertificate(0x04) if the evaluationID is incorrect.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction TransmitCertificate(0x04) with a incorrect Evalutation id.

        Verification
        ~~~~~~~~~~~~
        DM sends a negative response with NRC 0x31 (Incorrect Message Length Or Invalid Format).

        '''
        # incorrect certificateEvaluationId test with random id,expected 00 0A
        test_step = '0x31_transmitCertificate_incorrectEvaluationID'
        self.assertTrue(
            utils.VRTE_Authentication_transmitCertificate(self.dc, authSubFunction='04', certificateEvaluationId='00 08', lengthOfCertificateData='00 05',
                                                          certificateData='11 44 22 11 12', expectedResponseOrNRC='31', isPositiveResponse=0),
            msg=test_step
        )

    @tests('SWS_DM_01226', 'SWS_DM_01248', 'SWS_DM_01251')
    def test_VerifyTransmitCertificate_PositiveResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service subFunction TransmitCertificate(0x04) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~
        Send request for service 0x29 subFunction TransmitCertificate(0x04)

        Verification
        ~~~~~~~~~~~~

        DM sends a positive response.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_transmitCertificate'
        self.assertTrue(
            utils.VRTE_Authentication_transmitCertificate(self.dc, authSubFunction='04', certificateEvaluationId='00 0A', lengthOfCertificateData='00 05',
                                                          certificateData='01 02 03 04 05', expectedResponseOrNRC='13', isPositiveResponse=1),
            msg=test_step
        )


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_VerifyTransmitCertificate(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test that MetaInfo of diagnostic Communication context is forwarded to the authentication application successfully.

        Procedure
        ~~~~~~~~~
        Erase the existing meta info.
        Transmit the authentication subfunction transmitCertificate.
        Read the meta information from the authentication application.

        Verification
        ~~~~~~~~~~~~
        The meta information of diagnostic Communication context is forwarded to application is same as expected.
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of previous request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'Validate that MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Diagnostic_transmitCertificate'
        self.assertTrue(
            utils.VRTE_Authentication_transmitCertificate(self.dc, authSubFunction='04', certificateEvaluationId='00 0A', lengthOfCertificateData='00 05',
                                                          certificateData='01 02 03 04 05', expectedResponseOrNRC='13', isPositiveResponse=1),
            msg=test_step
        )

        test_step = 'Get MetaInfo of TransmitCertificate request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of TransmitCertificate request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'Validate that MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
