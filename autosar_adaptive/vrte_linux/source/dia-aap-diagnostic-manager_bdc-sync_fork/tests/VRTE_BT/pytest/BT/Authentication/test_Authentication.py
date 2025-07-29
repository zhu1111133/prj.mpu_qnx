# Copyright (c) 2023 ETAS GmbH. All rights reserved.

'''
Authentication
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
from lib.udstest import UdsTestCase, tests
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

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


if __name__ == '__main__':
    unittest.main()
