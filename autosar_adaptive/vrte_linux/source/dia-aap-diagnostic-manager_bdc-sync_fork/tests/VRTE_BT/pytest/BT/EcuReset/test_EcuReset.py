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
EcuReset
'''
# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import pytest
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class EcuReset(UdsTestCase):
    @MissingTestDesign()
    @tests('SB_dia_ukernel', 'SWS_DM_00234', 'SB_rb_dm')
    def test_EcuResetRequest_SIDNotSupportedInActiveSession(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour if DUT receives ECU reset request with invalid session and invalid format with all the reset types.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.

        '''

        test_step = "Hard reset request with invalid session and invalid format"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '01 00', expectedNRC='7F'), msg=test_step)

        test_step = "KeyOffOn reset request with invalid session and invalid format"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02 00', expectedNRC='7F'), msg=test_step)

        test_step = "Soft reset request with invalid session and invalid format"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03 00', expectedNRC='7F'), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00234', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuResetRequest_IncorrectMessageLengthOrInvalidFormat(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU reset request with invalid length(NRC 0x13) for all the reset types.

        '''
        test_step = "Diagnostic Session Control - Default"
        self.assertTrue(utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x03, expectedResponseString='50 03 00 32 01 F4'), msg=test_step)

        test_step = "Hard reset incorrectMessageLengthOrInvalidFormat NRC"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '01 00', expectedNRC='13'), msg=test_step)

        test_step = "Soft reset incorrectMessageLengthOrInvalidFormat NRC"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03 00', expectedNRC='13'), msg=test_step)

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = "KeyOffOn reset incorrectMessageLengthOrInvalidFormat NRC"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02 00', expectedNRC='13'), msg=test_step)


    @MissingTestDesign()
    @tests('SWS_DM_00269', 'SWS_DM_00234', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuResetRequest_subfunctionNotSupported(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU reset request with unsupported reset types (NRC 0x12) for all the reset types.

        '''
        test_step = "Diagnostic Session Control - Default"
        self.assertTrue(utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x03, expectedResponseString='50 03 00 32 01 F4'), msg=test_step)

        test_step = "ISOReserved (0x06) reset types are not supported"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '06', expectedNRC='12'), msg=test_step)

        test_step = "ISOReserved (0x3F) reset types are not supported"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '3F', expectedNRC='12'), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00234', 'SWS_DM_00450', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuResetRequest_securityAccessDenied(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU reset request without unlocking the security (NRC 0x33).

        '''
        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x03, expectedResponseString='50 03 00 32 01 F4'), msg=test_step)

        test_step = "Key on off reset securityAccessDenied  NRC"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='33'), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00234', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuReset_SubFunctionNotSupportedInActiveSession(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU reset request in a session where it is not supported(NRC 0x7E).

        '''
        test_step = "Diagnostic Session Control - Programming"
        self.assertTrue(utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x02, expectedResponseString='50 02 00 C8 01 F4'), msg=test_step)

        test_step = "KeyOffOn reset request with invalid session (SubFunctionNotSupported)"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='7E'), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00361', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuReset_KeyOffOn_ConditionsNotCorrect(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU reset request with invalid conditions or criateris(NRC 0x22).

        '''
        test_step = 'Setup KeyOffOn Reset NRC 0x22'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_KeyOffOnReset_NRC_0x22.json")),
            msg=test_step
        )

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x03, expectedResponseString='50 03 00 32 01 F4'), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = "KeyOffOn reset request with ConditionsNotCorrect (NRC 22) "
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='22'), msg=test_step)

        test_step = "KeyOffOn reset request with ConditionsNotCorrect (NRC 22) "
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='22'), msg=test_step)

        test_step = "KeyOffOn reset request with ConditionsNotCorrect (NRC 22) "
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='22'), msg=test_step)

        test_step = "KeyOffOn reset request with ConditionsNotCorrect (NRC 22) "
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='22'), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00268', 'SWS_DM_00234', 'SWS_DM_00235', 'SWS_DM_01018', 'SWS_DM_01022', 'SWS_DM_01023', 'SWS_DM_01009', 'SWS_DM_01007', 'SWS_DM_01017', 'SWS_DM_01016', 'SWS_DM_01013', 'SWS_DM_01014', 'SWS_DM_01011', 'SWS_DM_01010', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_222413', 'SB_rb_dm', 'SB_dia_ukernel')
    @pytest.mark.longrunning
    def test_EcuReset_KeyOffOn_PosResp(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU KeyOffOn reset request with valid conditions (Positive Response).

        '''
        test_step = 'Setup KeyOffOn Reset Positive Response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_KeyOffOnReset_PosResp.json")),
            msg=test_step
        )

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = "Key on off reset security level unlocked and positive response"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '02', expectedNRC='00'), msg=test_step)

        test_step = "Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "Wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # TODO: This should be replaced by waiting for the DoIP VehicleAnnouncement
        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        test_step = "Retry DiagnosticSessionControl after reconnect"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00268', 'SWS_DM_00234', 'SWS_DM_00235', 'SWS_DM_01018', 'SWS_DM_01022', 'SWS_DM_01023', 'SWS_DM_01009', 'SWS_DM_01007', 'SWS_DM_01017', 'SWS_DM_01016', 'SWS_DM_01013', 'SWS_DM_01014', 'SWS_DM_01011', 'SWS_DM_01010', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_222413', 'SB_rb_dm', 'SB_dia_ukernel')
    @pytest.mark.longrunning
    def test_EcuResetRequest_HardReset_PosResp(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU Hard reset request with valid conditions (Positive Response).

        '''
        test_step = 'Setup HardReset Positive Response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_HardReset_PosResp.json")),
            msg=test_step
        )

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = "Hard reset positive response"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '01', expectedNRC='00'), msg=test_step)

        test_step = "Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "Wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # TODO: This should be replaced by waiting for the DoIP VehicleAnnouncement
        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 15s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 15, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        test_step = "Retry DiagnosticSessionControl after reconnect"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00268', 'SWS_DM_00234', 'SWS_DM_00235', 'SWS_DM_01018', 'SWS_DM_01022', 'SWS_DM_01023', 'SWS_DM_01009', 'SWS_DM_01007', 'SWS_DM_01017', 'SWS_DM_01016', 'SWS_DM_01013', 'SWS_DM_01014', 'SWS_DM_01011', 'SWS_DM_01010', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_222413', 'SB_rb_dm', 'SB_dia_ukernel')
    def test_EcuReset_Soft_PosResp(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.

        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using localhost. The python scripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is committed in the folder for ensuring the consistency of the Test Setup.

        - Test starts with sending ECU reset request initially with different invalid conditions which will be then handeled by rb-dm and appropriate response code will be transmitted which in turn will be validated by test case. Once all the NRCs are validated, then test case will test the behaviour in case of positive response i.e. for all the ECU reset, currently, QXN will be restarted which will be validated by positive test cases. All the test cases validates NRCs as well as positive responses in case of Hard, Soft as well as KeyOffOn reset types.

        This Test case tests the behaviour of unit under test once it receives ECU Soft reset request with valid conditions (Positive Response).

        '''
        test_step = 'Setup SoftReset Positive Response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_SoftReset_PosResp.json")),
            msg=test_step
        )

        test_step = "Diagnostic Session Control - extended"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = "Soft reset positive response"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "Wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # TODO: This should be replaced by waiting for the DoIP VehicleAnnouncement
        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        test_step = "Retry DiagnosticSessionControl after reconnect"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)


if __name__ == '__main__':
    unittest.main()
