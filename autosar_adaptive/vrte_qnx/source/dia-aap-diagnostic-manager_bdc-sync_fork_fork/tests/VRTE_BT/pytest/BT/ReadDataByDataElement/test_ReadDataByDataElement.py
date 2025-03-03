# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ReadDataByDataElement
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
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

class ReadDataByDataElement(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00401', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00023')
    def test_DataElement_Positive_Response(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request (RDBI) is sent and the positive responses are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        The communication between Python Scripts and target is established using localhost. The python sccripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and runs python scripts sending UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM after timeout configured in JSON file.

        This test case validates that positive response is received for a DID with multiple dataElements mapped to same Application or different application.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.

        '''

        test_step = 'Setup for UCM for did 0xF1AB'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup default for did 0xF1AB'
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
                expectedResponseOrNRC='AA BB BB CC CC CC CC DD 00 00',
                isPositiveResponse=1,
                dataIdentifier='F1 AB',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Setup default for did 0xF1AA'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_F1AA.json")),
            msg=test_step
        )

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 22 00 00 00 33 33 33 33 44 00',
                isPositiveResponse=1,
                dataIdentifier='F1 AA',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_ReadDataByDataElement(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that the meta information of diagnostic Communication context is forwarded to ReadDataByDataElement application can be successfully read.

        Procedure
        ~~~~~~~~~
        Erase the existing meta info from previous request.
        Tester requests RDBI 0xF1AA which uses the ReadDataByDataElement interface.
        Get the complete meta information from the ReadDataByDataElement application and compare it with the expected meta information.

        Verification
        ~~~~~~~~~~~~
        Verify that the meta information of DiagnosticCommunication context obtained is same as the expected.
        '''
        test_step = 'Setup default for did 0xF1AA'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_F1AA.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of previous request via Command'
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

        test_step = 'Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 22 00 00 00 33 33 33 33 44 00',
                isPositiveResponse=1,
                dataIdentifier='F1 AA',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Get MetaInfo of read data by element request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of read data by element request via Command'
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

    @tests('SWS_DM_00905', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00024')
    @MissingTestDesign()
    def test_DID_Typed_DataElement_Interface(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request (RDBI) is sent and the positive responses are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        The communication between Python Scripts and target is established using localhost. The python sccripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        ECUTest starts and runs python scripts sending UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM after timeout configured in JSON file.

        This test case validates that positive response is received for a DID with typed dataElements mapped to same Application or different application.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
        '''

        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'DID_uint8_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                dataIdentifier='F1 A0',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int8'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='03',
                isPositiveResponse=1,
                dataIdentifier='F1 A1',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint16_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 02',
                isPositiveResponse=1,
                dataIdentifier='F1 A2',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int16_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='06 05',
                isPositiveResponse=1,
                dataIdentifier='F1 A3',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_uint32_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='DD CC BB AA',
                isPositiveResponse=1,
                dataIdentifier='F1 A4',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_int32_t'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='AA BB CC DD 00 00 00 00 AA BB CC DD 00 00 00 00',
                isPositiveResponse=1,
                dataIdentifier='F1 A5',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_float'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='40 06 66 66',
                isPositiveResponse=1,
                dataIdentifier='F1 A7',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_boolean'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                dataIdentifier='F1 A6',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Array'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='20 00 20 01 20 02 20 03 20 04 20 05 20 06 20 07 20 08 20 09',
                isPositiveResponse=1,
                dataIdentifier='F1 A8',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

        test_step = 'DID_Vector'
        self.assertTrue(utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='BB BB AA AA',
                isPositiveResponse=1,
                dataIdentifier='F1 A9',
                hasInteractionWithApp=0,
                ),
                msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00013')
    def test_DataElement_NRC_10_Scalar_LargeResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x10 is sent to tester when data element is scalar and application sends positive response with response length larger than configured length for DID.

        Procedure
        ~~~~~~~~~

        The application sends positive response with response bytes that are larger than the configured length.
        The DM checks for response length and sends NRC 0x10 if response length does not match the configured length for dataelement of type FXED-SIZE.

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default for did 0xF1AA'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC0x14_NRC0x10.json")),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 AA',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00013')
    def test_DataElement_NRC_10_Scalar_SmallerResponse(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x10 is sent to tester when data element is scalar and application sends positive response with response length smaller than configured length for DID.

        Procedure
        ~~~~~~~~~

        The application sends positive response with response bytes that are smaller than the configured length.
        The DM checks for response length and sends NRC 0x10 if response length does not match the configured length for dataelement of type FXED-SIZE.

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default for did 0xF1AB'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC0x14_NRC0x10.json")),
            msg=test_step
        )

        test_step = 'Setup default for did 0xF1AB UCM'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC0x14_NRC0x10.json")),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 AB',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00013')
    def test_DataElement_NRC_10_dataElement_size_large_final_response_size_within_range(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x10 is sent to tester when application sends response for one of the data element with length larger than configured length but final response size is as expected for DID whose data element type is FIXED-SIZE.

        Procedure
        ~~~~~~~~~

        The application sends response that is larger than the configured length.
        The DM checks for response length and sends NRC 0x10 if response is large for data lement configure with type FIXED-SIZE

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default for did 0xF1AA'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC0x14.json")),
            msg=test_step
        )

        test_step = 'Negative_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 AA',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_186010')
    def test_DataElement_NRC_14_ResponseTooLarge_dataElement(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when data element is of type variable-size and application sends response with length larger than configured length for respective data element.

        Procedure
        ~~~~~~~~~

        The application sends response that is larger than the configured length,
        The DM checks for response length and sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''

        test_step = 'Setup the expected response data for did 0xF1AC using a json file'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_NRC0x14.json")),
            msg=test_step
        )

        test_step = 'Negative_Response Response too long'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='14',
                isPositiveResponse=0,
                dataIdentifier='F1 AC',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )


if __name__ == '__main__':
    unittest.main()
