########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
TransferExit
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
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class TransferExit(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00103', 'SWS_DM_00141', 'SWS_DM_00097')
    def test_TransferExit_0x33_security_access_denied(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x37-RequestTransferExit

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Diagnostic Session Control - Programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'TransferExit_0x33_security_access_denied'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC=33,
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00098','SWS_DM_00872', 'SWS_DM_00141', 'SWS_DM_00097', 'SWS_DM_00584', 'SWS_DM_00616', 'SWS_DM_00619', 'SWS_DM_00620', 'SWS_DM_00618', 'SWS_DM_00578', 'SWS_DM_00602', 'SWS_DM_00871', 'SWS_DM_00632')
    def test_TransferExit_0x13_invalid_format_detected_by_app(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x37 Transfer Exit

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x37_NRC_0x13.json")),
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
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = 'TransferExit_0x13_invalid_message_length_or_invalid_format'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00872', 'SWS_DM_00616', 'SWS_DM_00584', 'SWS_DM_00602', 'SWS_DM_00578', 'SWS_DM_00620', 'SWS_DM_00141', 'SWS_DM_00619', 'SWS_DM_00618', 'SWS_DM_00871', 'SWS_DM_00632')
    def test_TransferExit_0x24_request_sequence_error(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x37 TransferExit

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x37_NRC_0x24.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming'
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

        test_step = 'TransferExit_0x24_request_sequence_error'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='24',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00141')
    def test_TransferExit_0x31_request_out_of_range_error(self):
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x37_NRC_0x31.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming'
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

        test_step = 'TransferExit_0x31_request_out_of_range'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00584', 'SWS_DM_00619', 'SWS_DM_00620', 'SWS_DM_00141', 'SWS_DM_00871', 'SWS_DM_00618', 'SWS_DM_00578', 'SWS_DM_00616', 'SWS_DM_00872', 'SWS_DM_00602', 'SWS_DM_00632')
    def test_TransferExit_0x72_general_programming_failure(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x37 Transfer Exit

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x37_NRC_0x72.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming'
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

        test_step = 'TransferExit_0x72_general_programming_failure'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='72',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00141', 'SWS_DM_00584', 'SWS_DM_00602', 'SWS_DM_00618', 'SWS_DM_00620', 'SWS_DM_00616', 'SWS_DM_00871', 'SWS_DM_00578', 'SWS_DM_00619', 'SWS_DM_00632')
    def test_TransferExit_Positive_response(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x37 Transfer Exit

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x37_positive_response.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Programming'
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

        test_step = 'TransferExit_Positive_response'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='0',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
