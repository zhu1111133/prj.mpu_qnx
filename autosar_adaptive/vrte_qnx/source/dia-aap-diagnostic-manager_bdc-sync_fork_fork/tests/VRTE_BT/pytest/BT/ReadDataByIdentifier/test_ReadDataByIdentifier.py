# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ReadDataByIdentifier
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

from lib.udstest import UdsTestCase, tests, draft, MissingTestDesign
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from pathlib import PurePosixPath

processName = 'RbdiagUdsservicesTestApp'

class ReadDataByIdentifier(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00170')
    def test_0x13_DID_has_bigger_and_smaller_length(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sending UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the length of the UDS message does not correspond to the length expected by DM, the DM sends back an NRC 0x13. The length of the DID is specified by ISO 14229.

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

        test_step = '0x13_DID_has_bigger_length'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 90 FF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x13_DID_has_smaller_length'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413')
    def test_0x31_DID_not_supported_in_active_session(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the length of the requested ReadDataByIdentifier is not supported in the currently active session, the DM sends back an NRC 0x31.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 3 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = '0x31_DID_not_supported_by_DCM'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 83',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x31_DID_not_supported_in_active_session'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 10',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00170', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_186010')
    def test_0x14_Response_too_long(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when application sends response with length larger than configured length for DID.

        Procedure
        ~~~~~~~~~

        The application sends response that is larger than the configured length,
        The DM checks for response length and sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x22-0x14.json")),
            msg=test_step
        )

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x22-0x14.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x14_Response_too_long'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='14',
                isPositiveResponse=0,
                dataIdentifier='F1 8C',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222414')
    def test_0x14_Response_larger_than_response_buffer(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when application sends response with length larger than buffer size of underlying layer.

        Procedure
        ~~~~~~~~~

        The application sends response that is larger than buffer size of underlying layer,
        The DM sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''
        test_step = 'Update TcpMaxMessageSize == 65536 in target configuration'
        _src_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/TcpMaxMessageSize/aradiagd__prp_class1_SWCL_flatcfg.bin'
        _dest_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        self.assertTrue(
            utils.update_ConfigFile(
                self.ssh_client,
                self.dc,
                f_oldFileName=_src_flatcfg,
                f_newFileName=_dest_flatcfg,
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = '0x14_Response_too_long'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='14',
                isPositiveResponse=0,
                dataIdentifier='F1 76 F1 77 F1 78 F1 79 F1 7A F1 7B F1 7C F1 7D',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Restore original configuration'
        _src_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin'
        self.assertTrue(
            utils.update_ConfigFile(
                self.ssh_client,
                self.dc,
                f_oldFileName=_src_flatcfg,
                f_newFileName=_dest_flatcfg,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00170')
    def test_Positive_Response_with_VariableSize_NoDataBytes(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        Validate that Positive Response is sent to tester when application sends no data bytes in response with data element configured as Variable Data.
        Procedure
        ~~~~~~~~~
        The application sends positive response that consist of no data bytes,
        The DM checks for response length and sends Positive response as data element is variable size.

        Verification
        ~~~~~~~~~~~~
        Positive Response is received by the tester
        '''

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_short_resp.json")), msg=test_step)
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )
        test_step = 'No response byte for variable size positive response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 8C',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00170','SWS_DM_00414')
    def test_0x33_DID_security_access_denied(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sends UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the requested ReadDataByIdentifier is denied in the current Security Access Level, the DM sends back an NRC 0x33.

        For executing the Test Case, the ECUTest Workspace and CANoe test scripts which are attached to the parent Test Plan must be downloaded. When starting the CANoe test sequence, this Test Case corresponds to Test Case 5 in CANoe setup.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool pyDEXT is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'VRTE_DiagnosticSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = '0x33_DID_security_access_denied'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F0 10',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00170','SWS_DM_00570')
    def test_Positive_Response(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Setup for UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='00 02 01 00 02 01 00 02 01 00 02 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 80',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02',
                isPositiveResponse=1,
                dataIdentifier='F1 85',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00170')
    def test_0x13_DID_has_bigger_and_smaller_Request_length_for_0xF18A_R(self):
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

        test_step = '0x13_DID_has_bigger_length'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 8A FF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x13_DID_has_smaller_length'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00571')
    def test_Negative_Response_From_TestApp_for_0xF18A_R(self):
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

        test_step = 'Setup 0x22'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI_NRC0x22.json")),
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

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00571', 'SWS_DM_00526_EXT')
    def test_Negative_Response_ResourceTemporarilyNotAvailable_From_TestApp_for_0xF18A_R(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x94 is sent to tester when the application replies that a resource is temporarily not available.

        Procedure
        ~~~~~~~~~

        Prepare TestApp to respond that a resource is temporarily not available.
        Send a RDBI request for DID=F18A.

        Verification
        ~~~~~~~~~~~~

        NRC 0x94 is received by the tester.
        '''

        test_step = 'Setup TestApp to reply with NRC=0x94'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI_NRC0x94.json")),
            msg=test_step
        )

        test_step = 'Check for negative response - ResourceTemporarilyNotAvailable'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='94',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00607', 'SWS_DM_00848', 'SWS_DM_00641', 'SWS_DM_00634', 'SWS_DM_00639', 'SWS_DM_00635', 'SWS_DM_00638', 'SWS_DM_00636', 'SWS_DM_00570', 'SWS_DM_01038')
    def test_Positive_Response_for_0xF18A_R(self):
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

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")),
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

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 12 13 14 15 16 17 18 19 1A 1B 1C 1D 1E 1F 20',
                isPositiveResponse=1,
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
    # Requirement [SWS_DM_00640]: DataIdentifier::Read function
    @MissingTestDesign()
    @tests('SWS_DM_00848', 'SWS_DM_00601', 'SWS_DM_00579', 'SWS_DM_00585', 'SWS_DM_00586', 'SWS_DM_00599', 'SWS_DM_00600', 'SWS_DM_00640')
    def test_DID_Typed_Interface_FixedLength(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the DID values read are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending Read Data By Identifier request initially with different Typed Interface DIDs of fixed length data elements which will be then handeled by rb-dm and positive / negative response will be transmitted which in turn will be validated by test case. All the Typed data DIDs are validated (uint8,int8,uint16, int16,uint32,int32,float,boolean&array types)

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
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 02',
                isPositiveResponse=1,
                dataIdentifier='F1 94',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int8'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='02 03',
                isPositiveResponse=1,
                dataIdentifier='F1 95',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint16_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='03 04 05 06 07 08',
                isPositiveResponse=1,
                dataIdentifier='F1 96',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int16_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='05 06 07 08 09 0A 0B 0C',
                isPositiveResponse=1,
                dataIdentifier='F1 97',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint32_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='AA BB CC DD 01 02 03 04 05 06 07 08',
                isPositiveResponse=1,
                dataIdentifier='F1 9A',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int32_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='DD CC BB AA 11 22 33 44 55 66 77 88 99 AA BB CC',
                isPositiveResponse=1,
                dataIdentifier='F1 9B',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_float'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='3F 8C CC CD 3F 8C CC CD 3F 8C CC CD',
                isPositiveResponse=1,
                dataIdentifier='F1 9C',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_boolean'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 9D',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Array'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10 00 10 01 10 02 10 03 10 04 10 05 10 06 10 07 10 08 10 09',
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
    # Requirement [SWS_DM_00640]: DataIdentifier::Read function
    @MissingTestDesign()
    @tests('SWS_DM_00848', 'SWS_DM_00601', 'SWS_DM_00579', 'SWS_DM_00585', 'SWS_DM_00586', 'SWS_DM_00599', 'SWS_DM_00600', 'SWS_DM_00640')
    def test_DID_Typed_Interface_VariableLength(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the DID values read are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending Read Data By Identifier request initially with Typed Interface DID with multiple data elements with Fixed Length & one vector data element of Variable size which will be then handeled by rb-dm and positive / negative response will be transmitted which in turn will be validated by test case. Vector Typed data DID is validated for postive / negative response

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
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 02 03 04 05 AA AA BB BB',
                isPositiveResponse=1,
                dataIdentifier='F1 9F',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    # From here, there are some tests related to Multiple DID.
    # The test name should start with "test_RunMultipleDID_" so that they can run after tests of Single DID.

    @MissingTestDesign()
    @tests('SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_All_DIDs_are_Positive_Response_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'positive_Response_DIDs'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 7F F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_is_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F1 30 F1 7F F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_2nd_is_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 31 F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_3rd_is_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 7F F1 32',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_and_2nd_are_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F1 30 F1 31 F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_and_3rd_are_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 ',
                isPositiveResponse=1,
                dataIdentifier='F1 30 F1 7F F1 32',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_2nd_and_3rd_are_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 31 F1 32',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00409', 'SWS_DM_00170')
    def test_RunMultipleDID_0x31_All_DIDs_are_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 30 F1 31 F1 32',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_is_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F0 11 F1 7F F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_2nd_is_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F0 12 F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_3rd_is_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 7F F0 13',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_and_2nd_are_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 86 01',
                isPositiveResponse=1,
                dataIdentifier='F0 11 F0 10 F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_1st_and_3rd_are_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F0 11 F1 7F F0 13',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_2nd_and_3rd_are_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Posotive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F0 12 F0 13',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00413', 'SWS_DM_00170')
    def test_RunMultipleDID_0x31_All_DIDs_are_session_not_supported_in_3DIDs(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative_Response_0x31'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F0 11 F0 12 F0 13',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00414', 'SWS_DM_00170')
    def test_RunMultipleDID_0x33_1st_is_security_access_denied_2nd_and_3rd_are_session_not_spported_in_3DIDs(self):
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

        test_step = 'Negative_Response_0x33'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F0 10 F0 12 F0 13',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00414', 'SWS_DM_00170')
    def test_RunMultipleDID_0x33_2nd_is_security_access_denied_in_3DIDs(self):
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

        test_step = 'Negative_Response_0x33'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F0 10 F1 7F',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00414', 'SWS_DM_00170')
    def test_RunMultipleDID_0x33_3rd_is_security_access_denied_and_application_error_in_3DIDs(self):
        test_step = 'Setup 0x13 error'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MultipleDID_NRC0x13.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Negative_Response_0x33'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7F F0 10',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00571', 'SWS_DM_00170')
    def test_RunMultipleDID_0x14_1st_is_application_error_0x14_and_3rd_is_security_access_denied_in_3DIDs(self):
        test_step = 'Setup 0x14 error'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MultipleDID_NRC0x14.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Negative_Response_0x14'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='14',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7f F1 10',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00571', 'SWS_DM_00170')
    def test_RunMultipleDID_Positive_Response_2nd_is_application_error_0x31_in_3DIDs(self):
        test_step = 'Setup 0x31 error'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MultipleDID_NRC0x31.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 81 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 7F F1 81',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00571', 'SWS_DM_00170')
    def test_RunMultipleDID_0x22_3rd_is_application_error_0x22_in_3DIDs(self):
        test_step = 'Setup 0x22 error'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MultipleDID_NRC0x22.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7F F1 81',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00412')
    def test_RunMultipleDID_Positive_Response_Number_of_DIDs_is_same_as_maxDidToRead(self):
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

        test_step = 'Positive_Response_DIDs'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 03 F0 11 0A F0 13 0A 0B 0C F1 7E 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 80 00 02 01 00 02 01 00 02 01 00 02 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 8C F1 7F F1 86 F0 11 F0 13 F1 7E F1 7F F1 80',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00412')
    def test_RunMultipleDID_0x13_Number_of_DIDs_is_exceeded_maxDidToRead(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative_Response_0x13'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7F F1 86 F0 11 F0 13 F1 7E F1 7F F1 80 F1 81',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00170')
    def test_RunMultipleDID_0x13_DIDs_have_bigger_and_smaller_length(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        For performing the test a host machine running ECUTest and CANoe is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and CANoe configuration use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and controls Vector CANoe. Vector CANoe executes a test script checking and sending UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM immediately.

        If the length of the UDS message does not correspond to the length expected by DM, the DM sends back an NRC 0x13. The length of the DID is specified by ISO 14229.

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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='13',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7F F1',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00170', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_186010')
    def test_RunMultipleDID_0x14_Response_message_length_is_too_long(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when application sends response with length larger than configured length for DID.

        Procedure
        ~~~~~~~~~

        The application sends response that is larger than the configured length,
        The DM checks for response length and sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''

        test_step = 'Setup too long data'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x22-0x14.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Negative Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='14',
                isPositiveResponse=0,
                dataIdentifier='F1 8C F1 7F F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00015')
    def test_0x10_Response_short(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x10 is sent to tester when data identifier is configured as fixed sized array and application sends response with length smaller than configured length for DID.

        Procedure
        ~~~~~~~~~

        The application sends positive response with response bytes that is smaller than the configured length,
        The DM checks for response length and sends NRC 0x10 if response is smaller than the configured value

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_short_resp.json")),
            msg=test_step
        )

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_short_resp.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = '0x14_Response_short_Fixed_Size'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 85',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00015')
    def test_0x10_Response_large(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        Validate that NRC 0x10 is sent to tester when data identifier is configured as fixed sized array and application sends response with length greater than configured length for DID.
        Procedure
        ~~~~~~~~~
        The application sends positive response with response bytes that is greater than the configured length,
        The DM checks for response length and sends NRC 0x10 if response is greater than the configured value

        Verification
        ~~~~~~~~~~~~
        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_large_resp.json")),
            msg=test_step
        )
        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_large_resp.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = '0x14_Response_short_Fixed_Size'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 85',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00017')
    def test_DID_Read_10KB(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that 10KB data is sent to the tester from the application.

        Procedure
        ~~~~~~~~~

        Tester requests RDBI F182 and the application sends positive response with 10 KB response bytes

        Verification
        ~~~~~~~~~~~~

        10KB data is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")),
            msg=test_step
        )

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 82',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00978', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_RDBI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that the meta information of diagnostic Communication context is forwarded to RDBI application can be successfully read.

        Procedure
        ~~~~~~~~~
        Erase the existing meta info from previous request.
        Tester requests RDBI 0xF1AE which reads the SA from the meta info.
        Application reads the tester address from meta information and then sends positive response with the SA as data bytes.
        Get the complete meta information from the application and compare it with the expected meta information.

        Verification
        ~~~~~~~~~~~~

        Validate that Positive response is received and Tester address is received as data bytes.
        Also verify that the meta information of DiagnosticCommunication context obtained is same as the expected.
        '''
        test_step = 'Erase MetaInfo of previous RDBI request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='30 37 36 37',
                isPositiveResponse=1,
                dataIdentifier='F1 AE',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Get MetaInfo of previous RDBI request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of previous RDBI request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

    @tests('SWS_DM_00855', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00051')
    def test_readVinByDataIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that readVinByDid reads the vehicle identification number from application in both the cases i.e. in case of vehicle announcements as well as when read from tester.
        Test that when readVinByDid is called in case of vehicle annoucements, its message context in meta information is set to kDoIP.
        Test that when readVinByDid is called from tester as RDBI request, its message context in meta information is set to kDiagnosticCommunication.

        Procedure
        ~~~~~~~~~
        Read the test application log and check that readVinByDid is called for vehicle announcements.
        Read the context for meta information.
        Erase the existing meta info from previous request.
        Tester requests RDBI 0xF190 which reads the vehicle identification number from application.
        Application reads the vehicle identification number from test application config json file and sends positive response.
        Get the complete meta information from the application and compare it with the expected meta information.

        Verification
        ~~~~~~~~~~~~

        Validate that vehicle identification number is same as given in default test application configuration in the case of vehicle announcements.
        Validate that for the case of vehicle announcements, message context in meta information is set to kDoIP.
        Validate that vehicle identification number is same as given in test application configuration in the case of RDBI request to read VIN.
        Validate that for the case of vehicle announcements, message context in meta information is set to kDiagnosticCommunication.
        '''
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processName}.log')
        test_step = 'Check Default VIN for Vehicle Announcements.'
        try:
            search_string = "GenericDataIdentifierServiceAppl::Read() Called for DID: 61840 ResponseData: 00112233445566778"
            utils.wait_for_string(self.ssh_client, log_file, string=search_string, timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            test_result='\"' + processName + '\": Failed to read VIN for vehicle announcements.'
            self.assertTrue(False, msg=test_result)

        test_step = 'Get MetaInfo of read VIN by DID request for vehicle announcements via Command'
        # [context = kDoIP]
        expectedMetaInfo = ['3', '*', '*', '*', '*', '*', '*', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of previous RDBI request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Read VIN via RDBI with DID 0xF190'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='30 31 32 33 34 35 36 37 38 39 30 31 32 33 34 35 36',
                isPositiveResponse=1,
                dataIdentifier='F1 90',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Get MetaInfo of previous read VIN by DID request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of previous RDBI request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00021')
    def test_Positive_Response_genericDataIdentifier_withGaps(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test behaviour of GenericReadDataByIdentifier in case of Gaps in between data elements as well as after all data elements.

        Procedure
        ~~~~~~~~~

        The tester sends RDBI request with gaps in between data elements as well as at the end of all data elements.
        The DM sends positive response with response data padded with 0x00 by number of bytes given by the gap.

        Verification
        ~~~~~~~~~~~~

        Positive response is received by the tester and response data is padded with 0x00.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'RDBI request for DID with Gap after data elements: Positive Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='AA BB BB BB BB 00 00 00 CC CC DD 00 00 00 00',
                isPositiveResponse=1,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00021')
    def test_Negative_Response_genericDataIdentifier_withGaps(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test handling of response for GenericReadDataByIdentifier in case application does not pad the gaps in between data elements.

        Procedure
        ~~~~~~~~~

        The tester sends RDBI request with gaps in between data elements as well as at the end of all data elements.
        Request is accepted and forwarded to application.
        Application sends positive response without consideration of the padding.
        The DM sends negative response with NRC 0x10.

        Verification
        ~~~~~~~~~~~~

        Negative response is received by the tester with NRC 0x10.
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_RDBI_NegativeResponseForGaps.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'RDBI request for DID with Gap after data elements: Negative Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
