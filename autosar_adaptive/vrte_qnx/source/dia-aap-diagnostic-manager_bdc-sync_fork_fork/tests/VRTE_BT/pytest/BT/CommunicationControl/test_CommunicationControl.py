# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
CommunicationControl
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
from lib.udstest import UdsTestCase, tests
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

class CommunicationControl(UdsTestCase):
    @tests('SWS_DM_00140', 'SWS_DM_00199', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00011','SWS_DM_01204')
    def test_0x28_CommunicationControl_positive_response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that application correctly receives valid CommunicationControl requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the application multiple CommunicationControl requests,
        these requests are correctly formated and have valid values.
        The application response is verified to be positive.

        Verification
        ~~~~~~~~~~~~

        For all sent CommunicationControl requests, the application responses are checked to be positive.
        '''

        test_step = 'Request the rb-dm to enter the extended diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Expect Positive Response for CommunicationControl request (28 00 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='00', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='00', isPositiveResponse=1 ), msg=test_step)

        test_step = 'Expect Positive Response for CommunicationControl request (28 01 02) with default authentication role'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='01', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='01', isPositiveResponse=1 ), msg=test_step)

        test_step = 'Expect Positive Response for CommunicationControl request (28 03 01)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='03', communicationType='01', nodeIdentificationNumber='', expectedResponseOrNRC='03', isPositiveResponse=1 ), msg=test_step)

        test_step = 'Request the rb-dm to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00140', 'SWS_DM_00252', 'SWS_DM_00100')
    def test_0x28_CommunicationControl_SubFunctionNotSupported_0x12(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to CommunicationControl requests with unsupported Subfunction sent by tester.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager special CommunicationControl requests,
        these requests contain Subfunction values that are expected to be unsupported (not configured) by the DiagnosticManager.
        The DiagnosticManager response is verified to be negative with NRC 0x12 (SubFunctionNotSupported).

        Verification
        ~~~~~~~~~~~~

        For all sent CommunicationControl requests, the DiagnosticManager responses are checked to be negative and have NRC 0x12 (SubFunctionNotSupported).
        '''

        test_step = 'Request the DiagnosticManager to enter the extended diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Expect NRC 0x12 (SubFunctionNotSupported) response for CommunicationControl request (28 02 01)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='02', communicationType='01', nodeIdentificationNumber='', expectedResponseOrNRC='12', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Expect NRC 0x12 (SubFunctionNotSupported) response for CommunicationControl request (28 04 01 00 0A)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='04', communicationType='01', nodeIdentificationNumber='00 0A', expectedResponseOrNRC='12', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Expect NRC 0x12 (SubFunctionNotSupported) response for CommunicationControl request (28 06 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='06', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='12', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Request the DiagnosticManager to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00140', 'SWS_DM_00098')
    def test_0x28_CommunicationControl_IncorrectMessageLengthOrInvalidFormat_0x13(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to invalidly formated CommunicationControl requests.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a special CommunicationControl request,
        this request has invalid length.
        The DiagnosticManager response is verified to be negative with NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).

        Verification
        ~~~~~~~~~~~~

        For all sent CommunicationControl requests, the DiagnosticManager responses are checked to be negative and have NRC 0x13 (IncorrectMessageLengthOrInvalidFormat).
        '''

        test_step = 'Request the DiagnosticManager to enter the extended diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Expect NRC 0x13 (IncorrectMessageLengthOrInvalidFormat) response for CommunicationControl request (28)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='', communicationType='', nodeIdentificationNumber='', expectedResponseOrNRC='13', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Request the DiagnosticManager to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00140', 'SWS_DM_00101')
    def test_0x28_CommunicationControl_NotSupportedInActiveSession_0x7F(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to unsupported CommunicationControl requests while in specific Diagnostic Sessions.

        Procedure
        ~~~~~~~~~

        The tester requests the DiagnosticManager to enter specific Diagnostic Sessions then it
        prepares and sends to the DiagnosticManager special CommunicationControl requests,
        these requests are expected to be unsupported in the specific Diagnostic Session.
        The DiagnosticManager response is verified to be negative with NRC 0x7F (NotSupportedInActiveSession).

        Verification
        ~~~~~~~~~~~~

        For all sent CommunicationControl requests, the DiagnosticManager responses are checked to be negative and have NRC 0x7F (NotSupportedInActiveSession).
        '''

        test_step = 'Setup default configuration'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Request the DiagnosticManager to enter the programming diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'Expect NRC 0x7F (NotSupportedInActiveSession) response for CommunicationControl request (28 01 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='01', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='7F', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Request the DiagnosticManager to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Expect NRC 0x7F (NotSupportedInActiveSession) response for CommunicationControl request (28 01 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='01', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='7F', isPositiveResponse=0 ), msg=test_step)

    @tests('SWS_DM_00140', 'SWS_DM_00866', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00011')
    def test_0x28_CommunicationControl_NRC_Processing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that any negative responses are passed back from the application to the tester.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the application CommunicationControl requests,
        these requests are valid so they will be passed by the DiagnosticManager to the application.
        The application responses are verified to be negative with NRC 0x31 (as configured).

        Verification
        ~~~~~~~~~~~~

        For all sent CommunicationControl requests, the DiagnosticManager responses are checked to be negative and have NRC 0x31 (as configured).
        '''

        test_step = 'Setup the test application with NRC 31 configuration'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x28_NRC_0x31.json")),
            msg=test_step
        )

        test_step = 'Request the DiagnosticManager to enter the extended diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Expect NRC 0x31 response for CommunicationControl request (28 01 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='01', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='31', isPositiveResponse=0 ), msg=test_step)

        test_step = 'Request the DiagnosticManager to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_GenericUdsService_Communication_Control(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that the meta information of diagnostic Communication context is forwarded to GenericUdsService application can be successfully read.

        Procedure
        ~~~~~~~~~
        Erase the existing meta info from previous request.
        Tester requests communication control which uses the GenericUdsService interface.
        Get the complete meta information from the GenericUdsService application and compare it with the expected meta information.

        Verification
        ~~~~~~~~~~~~
        Verify that the meta information of DiagnosticCommunication context obtained is same as the expected.
        '''
        test_step = 'Request the rb-dm to enter the extended diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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

        test_step = 'Expect Positive Response for CommunicationControl request (28 00 02)'
        self.assertTrue(utils.VRTE_CommunicationControl_ResponseCheck(
            self.dc, controlType='00', communicationType='02', nodeIdentificationNumber='', expectedResponseOrNRC='00', isPositiveResponse=1 ), msg=test_step)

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

        test_step = 'Request the rb-dm to enter the default diagnostic session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

if __name__ == '__main__':
    unittest.main()