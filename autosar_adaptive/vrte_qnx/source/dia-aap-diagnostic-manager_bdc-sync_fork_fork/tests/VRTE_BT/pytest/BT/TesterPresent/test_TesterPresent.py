########################################################################################################################
#
# \copyright  (c) 2021-2023 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
TesterPresent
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
#import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class TesterPresent(UdsTestCase):
    # Requirement [SWS_DM_00126]:Realisation of UDS service 0x3E TesterPresent
    @MissingTestDesign()
    @tests('SWS_DM_00126')
    def test_0x3E_tester_present_positive_or_negative_response(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x3E - TesterPresent.

        1.1. Tests are carried out in Canoe with DM being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. No dependencies

        1.3 No usage of mocks or stubs

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        for physical targets:

        - For establishing an Ethernet communication between CANoe and target a Vector Network box is required additionally; recommendation: VN5640
        - Also required: License for CANoe with Ethernet option; the license can be installed on the connected VN box or on a dongle connected to the PC.
        '''
        test_step = 'Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'tester_present_positive_resp'
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00'), # Positive response expected
            msg=test_step
        )

        test_step = 'tester_present_neg_resp_invalid_minlength'
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E', f_ExpectedNRC='13', f_IsPositiveResponse=0), # Negative response expected NRC 0x13
            msg=test_step
        )

        test_step = 'tester_present_neg_resp_invalid_subfunction'
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 01', f_ExpectedNRC='12', f_IsPositiveResponse=0), # Negative response expected NRC 0x12
            msg=test_step
        )

        test_step = 'tester_present_neg_resp_invalid_maxlength'
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00 AA', f_ExpectedNRC='13', f_IsPositiveResponse=0), #  Negative response expected NRC 0x13
            msg=test_step
        )

        test_step = 'tester_present_neg_resp_invalid_subfunction_invalid_maxlength'
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 01 AA', f_ExpectedNRC='12', f_IsPositiveResponse=0), #  Negative response expected NRC 0x12
            msg=test_step
        )

    @tests('SWS_DM_00126')
    def test_TesterPresentInAllSessions(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that Tester present sends positive response in all the configured sessions including custom sessions (i.e. vehicleManufacturerSpecific, etc.).

        Procedure
        ~~~~~~~~~

        Change the diagnostic session to respective session ID.
        Send tester present (i.e. 0x3E) request and analyze the response.

        Verification
        ~~~~~~~~~~~~

        Tester present returns positive response in all the configured sessions.
        '''
        test_step = 'Switch to Diagnostic Default Session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Send Tester_present request in Default Session and analyze response'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Switch to Diagnostic Programming Session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'Send Tester_present request in Programming Session and analyze response'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Switch to Diagnostic Extended Session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Send Tester_present request in Extended Session and analyze response'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Switch to SystemSupplierSpecific Diagnostic session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x60),
            msg=test_step
        )

        test_step = 'Send Tester_present request in SystemSupplierSpecific Session and analyze response'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

    # Requirement ID 222983 : Keep-alive logic with TesterPresent
    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222983')
    def test_TesterPresent_Functional(self):
        '''
        Test Design
        -----------

        1.1.  Tests are carried out by using Python scripts that address the requests to DM on a Virtual machine and are Physically-addressed

        Tester Present 3E 00 used and is functionally addressed. SPR bit is set to 1. Subsequent diagnostic session change requests are sent to check the keep-alive logic.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )

        test_step = 'Tester_present_positive_resp- Functionally-addressed without SPR bit set'
        # Positive response expected
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_IsPositiveResponse=1, f_ecu_logical_address=0xE000),
            msg=test_step
        )

        test_step = 'Tester_present_positive_resp- Functionally-addressed with SPR bit set'
        # Positive response suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000,f_ResponseExpected=False),
        )

        test_step = 'Diagnostic Request to check keep-alive logic: Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic Request to check keep-alive logic: Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_subfunction- Functionally-addressed without SPR bit set'
        # Negative response 0x12 is suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 01', f_ExpectedNRC='12', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000, f_ResponseExpected=False),
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_subfunction- Functionally-addressed with SPR bit set'
        # Negative response 0x12 is suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 81', f_ExpectedNRC='12', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000, f_ResponseExpected=False),
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_length- Functionally-addressed without SPR bit set'
        # Negative response 0x13 is expected
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00 AA', f_ExpectedNRC='13', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000), #  Negative response expected NRC 0x13
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_length- Functionally-addressed with SPR bit set'
        # Negative response 0x13 is expected
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80 AA', f_ExpectedNRC='13', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000), #  Negative response expected NRC 0x13
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_length_invalid_subfunction- Functionally-addressed without SPR bit set'
        # Negative response 0x12 is suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 01 AA', f_ExpectedNRC='12', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000, f_ResponseExpected=False),
            msg=test_step
        )

        test_step = 'Tester_present_neg_resp_invalid_length_invalid_subfunction- Functionally-addressed with SPR bit set'
        # Negative response 0x12 is suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 81 AA', f_ExpectedNRC='12', f_IsPositiveResponse=0, f_ecu_logical_address=0xE000, f_ResponseExpected=False),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
