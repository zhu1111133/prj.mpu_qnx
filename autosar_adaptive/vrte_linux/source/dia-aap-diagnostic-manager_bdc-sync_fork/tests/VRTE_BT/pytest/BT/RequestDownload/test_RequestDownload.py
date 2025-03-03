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
RequestDownload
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

class RequestDownload(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00867', 'SWS_DM_00128', 'SWS_DM_00618', 'SWS_DM_00602', 'SWS_DM_00098', 'SWS_DM_00128', 'SWS_DM_00584', 'SWS_DM_00097', 'SWS_DM_00578', 'SWS_DM_00619', 'SWS_DM_00620', 'SWS_DM_00616', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_195949', 'SWS_DM_00632')
    def test_RequestDownload_0x13_wrong_length(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x34-RequestDownload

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
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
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

        test_step = "test_0x13_wrong_length"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(
                self.dc,
                dataFormatIdentifier='00',
                addressAndLengthFormatIdentifier='00',
                memorySpecification='00',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                hasInteractionWithApp = 0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00103', 'SWS_DM_00128', 'SWS_DM_00097')
    def test_RequestDownload_0x33_security_access_denied(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x34-RequestDownload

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
            utils.VRTE_RequestDownload_ResponseCheck(
                self.dc,
                dataFormatIdentifier='00',
                addressAndLengthFormatIdentifier='05',
                memorySpecification='00 00 00 00 00',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                hasInteractionWithApp = 0,
            ),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00128')
    def test_RequestDownload_0x31_dataformatidentifier_is_invalid(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x34-Request Download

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
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x34_NRC_0x31.json")),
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

        test_step = "0x31_dataformatidentifier_is_invalid"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='FF',
            addressAndLengthFormatIdentifier='11',
            memorySpecification = "00 00",
            expectedResponseOrNRC = "31",
            isPositiveResponse = 0,
            hasInteractionWithApp = 1),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00128')
    def test_RequestDownload_0x31_addressAndLengthFormatIdentifier_is_invalid(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x34_NRC_0x31.json")),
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

        test_step = "0x31_dataformatidentifier_is_invalid"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='00',
            addressAndLengthFormatIdentifier='05',
            memorySpecification = '00 00 00',
            expectedResponseOrNRC = '31',
            isPositiveResponse = 0,
            hasInteractionWithApp = 0),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00616', 'SWS_DM_00867', 'SWS_DM_00128', 'SWS_DM_00578', 'SWS_DM_00619', 'SWS_DM_00620', 'SWS_DM_00602', 'SWS_DM_00584', 'SWS_DM_00097', 'SWS_DM_00618', 'SWS_DM_00632')
    def test_RequestDownload_0x22_conditions_not_correct(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x34-Request Download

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
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x34_NRC_0x22.json")),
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

        test_step = "0x22_conditions_not_correct"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='00',
            addressAndLengthFormatIdentifier='05',
            memorySpecification = '00 00 00 00 00',
            expectedResponseOrNRC = '22',
            isPositiveResponse = 0,
            hasInteractionWithApp = 0),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00128')
    def test_RequestDownload_0x33_security_access_denied_write_in_memory(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x34_NRC_0x33.json")),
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

        test_step = "0x33_security_access_denied_write_in_memory"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='00',
            addressAndLengthFormatIdentifier='05',
            memorySpecification = '00 00 00 00 00',
            expectedResponseOrNRC = '33',
            isPositiveResponse = 0,
            hasInteractionWithApp = 0),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00128', 'SWS_DM_00619', 'SWS_DM_00867', 'SWS_DM_00618', 'SWS_DM_00620', 'SWS_DM_00602', 'SWS_DM_00578', 'SWS_DM_00584', 'SWS_DM_00616', 'SWS_DM_00632')
    def test_RequestDownload_0x70_upload_download_not_accepted(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x34-Request Download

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
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x34_NRC_0x70.json")),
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

        test_step = "0x70_upload_download_not_accepted"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='00',
            addressAndLengthFormatIdentifier='05',
            memorySpecification = '00 00 00 00 00',
            expectedResponseOrNRC = '70',
            isPositiveResponse = 0,
            hasInteractionWithApp = 0),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00619', 'SWS_DM_00578', 'SWS_DM_00128', 'SWS_DM_00096', 'SWS_DM_00602', 'SWS_DM_00620', 'SWS_DM_00584', 'SWS_DM_00867', 'SWS_DM_00618', 'SWS_DM_00616', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_195949', 'SWS_DM_00632')
    def test_RequestDownload_Positive_response(self):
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
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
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

        test_step = "Positive_response"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(self.dc,
            dataFormatIdentifier='00',
            addressAndLengthFormatIdentifier='05',
            memorySpecification = '00 00 00 00 00',
            expectedResponseOrNRC = '30 01 30 F4',
            isPositiveResponse = 1,
            hasInteractionWithApp = 0),
            msg=test_step
        )

        test_step = "Diagnostic_session_default"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()