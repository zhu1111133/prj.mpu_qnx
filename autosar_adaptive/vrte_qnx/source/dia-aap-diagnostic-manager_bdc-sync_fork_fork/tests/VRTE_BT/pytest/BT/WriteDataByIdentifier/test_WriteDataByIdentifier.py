# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
WriteDataByIdentifier
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
import pytest

sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class WriteDataByIdentifier(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00186')
    def test_0x13_Incorrect_message_length(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response expected during this test is sent by DM immediately.

        If the length of the UDS message does not correspond to the length expected by DM due to configuration of the Service Interface, the DM sends back an NRC 0x13.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 2 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x13_DID_has_smaller_length'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00186')
    def test_0x13_smaller_length_data_fixed_size(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response expected during this test is sent by DM immediately.

        If the length of the UDS message does not correspond to the length expected by DM due to configuration of the Service Interface, the DM sends back an NRC 0x13.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 2 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_smaller_length_data_fixed_size'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00186')
    def test_0x13_bigger_length_data_fixed_size(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response expected during this test is sent by DM immediately.

        If the length of the UDS message is larger than the length expected by DM due to configuration of the Service Interface, the DM sends back an NRC 0x13.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 3 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x13_bigger_length_data_fixed_size'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00 00',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00186')
    def test_0x22_Conditions_not_correct(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup 0x22 for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x2E-0x22.json")),
            msg=test_step
        )
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x22_conditions_not_correct'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00186', 'SWS_DM_00415')
    def test_0x31_DID_not_supported(self):
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x31_DID_not_supported'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 7F',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00415', 'SWS_DM_00186')
    def test_0x31_only_read_is_supported_for_current_did(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the service WriteDataByIdentifier is not supported for the requested DataIdentifier, the DM sends back an NRC 0x31.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 7 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x31_request_out_of_range'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00186')
    def test_0x31_request_out_of_range(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT.

        The Test Application performs the validity checks and sends back an NRC 0x31 if the requested data is out of range.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 8 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup 0x31 for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x2E-0x31.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x31_request_out_of_range'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00417')
    def test_0x33_security_access_denied(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x33_security_access_denied'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00572', 'SWS_DM_00186', 'SWS_DM_00573')
    def test_0x72(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the data is not altered correctly in memory, the application gives the corresponding feedback to the DM for sending an NRC 0x72.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 10 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup 0x72 for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x2E-0x72.json")),
            msg=test_step
        )
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x72_generic_programming_failure'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='72',
                isPositiveResponse=0,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_185783')
    def test_PositiveResponse_fixed_size(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is involved in the execution of the test for providing the expected data for the CANoe configuration. The response expected during this test is sent by DM immediately.

        If all checks related to Figure 21 in ISO-14229-1 are passed successfully for the requested WriteDataByIdentifier, the DM sends back a positive response after the Test Application has received and written the data.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 11 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup default for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='00 00 00 00',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 99',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests("SWS_AUTOSAR_DIAGNOSTICS_EXT_185784")
    def test_0x13_smaller_length_data_fixed_size_for_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''

        test_step = 'Setup 0x13'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_WDBI_NRC0x13.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_smaller_length_data_fixed_size'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests("SWS_DM_00186")
    def test_0x13_bigger_length_data_fixed_size_for_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''
        test_step = 'Setup 0x13'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_WDBI_NRC0x13.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x13_bigger_length_data_fixed_size'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests("SWS_DM_00416")
    def test_0x31_DID_not_supported_in_actual_session_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = '0x31_active_session_not_supported'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests("SWS_DM_00573", "SWS_DM_00547")
    def test_NegativeResponse_FromTestApp_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''

        test_step = 'Setup NRC0x22'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_WDBI_NRC0x22.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = '0x22_ConditionNotCorrectFromApp'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00906')
    def test_PositiveResponse_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''

        test_step = 'Setup NRC0x22'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @MissingTestDesign()
    @tests("SWS_DM_00417")
    def test_0x33_security_access_denied_0xF18A_W(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.
        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x33_securityCheckFailed'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00601]: Typed DataIdentifier class
    # Requirement [SWS_DM_00579]: diag::DataIdentifier::OperationOutput
    # Requirement [SWS_DM_00585]: DataIdentifier Constructor function
    # Requirement [SWS_DM_00586]: DataIdentifier Destructor function
    # Requirement [SWS_DM_00599]: DataIdentifier ::Offer function
    # Requirement [SWS_DM_00600]: DataIdentifier ::StopOffer function
    # Requirement [SWS_DM_00598]: DataIdentifier::Write function
    @tests('SWS_DM_00601','SWS_DM_00579','SWS_DM_00585', 'SWS_DM_00586', 'SWS_DM_00599', 'SWS_DM_00600', 'SWS_DM_00598', 'SWS_DM_00631', 'SWS_DM_00637', 'SWS_DM_01039')
    @MissingTestDesign()
    def test_DID_Typed_Interface_FixedLength(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the DID values written are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending Write Data By Identifier request initially with Typed Interface DIDs which will be then handeled by rb-dm and positive / negative response will be transmitted which in turn will be validated by test case. All difrent Typed data DIDs is validated for postive / negative response (uint8,int8,uint16,int16,uint32,int32,float,boolean & array types)

        This Test case tests the behaviour if DUT receives Read Data By Identifier request with valid session & valid/invalid invalid format with typed Interface DIDs.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces & Data Identifiers using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.

        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'DID_uint8_t'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 94',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint8_t_NRC'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 94',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int8'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02 03',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 95',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint16_t'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='03 04 05 06 07 08',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 96',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int16_t'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='05 06 07 08 09 0A 0B 0C',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 97',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint32_t'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='AA BB CC DD 01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9A',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int32_t'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='DD CC BB AA 11 22 33 44 55 66 77 88 99 AA BB CC',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9B',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_float'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='CD CC 8C 3F CD CC 8C 3F CD CC 8C 3F',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9C',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_boolean'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 01',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9D',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Array'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='10 00 10 01 10 02 10 03 10 04 10 05 10 06 10 07 10 08 10 09',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9E',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    # Requirement [SWS_DM_00601]: Typed DataIdentifier class
    # Requirement [SWS_DM_00579]: diag::DataIdentifier::OperationOutput
    # Requirement [SWS_DM_00585]: DataIdentifier Constructor function
    # Requirement [SWS_DM_00586]: DataIdentifier Destructor function
    # Requirement [SWS_DM_00599]: DataIdentifier ::Offer function
    # Requirement [SWS_DM_00600]: DataIdentifier ::StopOffer function
    # Requirement [SWS_DM_00598]: DataIdentifier::Write function
    @tests('SWS_DM_00601','SWS_DM_00579','SWS_DM_00585', 'SWS_DM_00586', 'SWS_DM_00599', 'SWS_DM_00600', 'SWS_DM_00598', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_185786', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_185785', 'SWS_DM_00631', 'SWS_DM_00637', 'SWS_DM_01039')
    @MissingTestDesign()
    def test_DID_Typed_Interface_VariableLength(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the DID values written are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending Write Data By Identifier request initially with vector Typed Interface DID which will be then handeled by rb-dm and positive / negative response will be transmitted which in turn will be validated by test case. Vector Typed data DID is validated for postive / negative response

        This Test case tests the behaviour if DUT receives Read Data By Identifier request with valid session & valid/invalid invalid format with typed Interface DIDs.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces & Data Identifiers using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.

        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'DID_Vector'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 AA AA BB BB',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9F',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Vector_Variable_Length'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 9F',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Vector_Variable_MaxLength'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA BB BB CC CC DD DD EE EE AA AA',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 9F',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00017')
    def test_DID_Write_10KB(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that 10KB data is sent from the tester to the application.

        Procedure
        ~~~~~~~~~

        Tester requests WDBI F182 with 10 KB and the application sends positive response

        Verification
        ~~~~~~~~~~~~

        Positive response is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup default for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02 02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 82',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00021')
    def test_DID_F1AD_withGaps(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test behaviour of GenericReadDataByIdentifier in case of Gaps in between data elements as well as after all data elements.

        Procedure
        ~~~~~~~~~

        The tester sends WDBI request with gaps in between data elements as well as at the end of all data elements.
        Request is accepted and DM sends positive response.

        Verification
        ~~~~~~~~~~~~

        Positive response is received by the tester.
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'DID_F1AD_WithGaps'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='11 22 22 22 22 00 00 00 33 33 44 00 00 00 00',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00021')
    def test_DID_F1AD_withGaps_negative_response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test behaviour of GenericReadDataByIdentifier in case of Gaps in between data elements as well as after all data elements.

        Procedure
        ~~~~~~~~~

        The tester sends WDBI request with invalid gap elements.
        Request is rejected and DM sends negative response.

        Verification
        ~~~~~~~~~~~~

        Negative response is received by the tester.
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'DID_F1AD_WithInvalidGaps'
        self.assertTrue(utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='11 22 22 22 22 00 00 33 33 44 00 00 00',
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_WDBI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test that the meta information of diagnostic Communication context is successfully forwarded to WDBI application.

        Procedure
        ~~~~~~~~~
        Erase the existing meta information.
        Send WDBI request.
        Get the meta information from the WDBI application.

        Verification
        ~~~~~~~~~~~~
        The meta information of diagnostic Communication context is forwarded to application is same as expected.
        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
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

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

        test_step = 'Get MetaInfo of WDBI request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of WDBI request via Command'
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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )
if __name__ == '__main__':
    unittest.main()
