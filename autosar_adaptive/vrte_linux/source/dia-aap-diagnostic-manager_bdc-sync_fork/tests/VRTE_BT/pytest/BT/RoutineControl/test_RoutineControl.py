########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
RoutineControl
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

class RoutineControl(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00203')
    def test_0x12_subfunction_not_supported(self):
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
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x12_subfunction_not_supported'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='12', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_0x13_incorrectMessageLengthOrInvalidFormat(self):
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = '0x13_incorrectMessageLengthOrInvalidFormat'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF', routineControlOptionRecord='', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_0x31_requestOutOfRange_OptionRecord_invalid(self):
        test_step = 'Setup 0x31'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x31.json")), msg=test_step)

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x31_routineControlOptionRecord_invalid'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00202')
    def test_0x31_requestOutOfRange_invalid_RID(self):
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
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x31_routineControl_RID_invalid'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='5A 5A', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00448')
    def test_0x31_requestOutOfRange_unpermissed_session(self):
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
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = '0x31_routineControl_unpermissed_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00103', 'SWS_DM_00437')
    def test_0x33_SecurityAccessDenied(self):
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
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = '0x33_SecurityAccessDenied'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='33', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_0x22_conditionsNotCorrect(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''

        test_step = 'Setup 0x22'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x22.json")), msg=test_step)

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x22_conditions_not_correct'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='22', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_0x72_GeneralProgrammingFailure(self):
        test_step = 'Setup 0x72'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x72.json")), msg=test_step)

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x72_GeneralProgrammingFailure'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='72', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_Positive_Response_Start(self):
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
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201', 'SWS_DM_00574')
    def test_Positive_Response_Start_WithOptionRecord(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00365')
    def test_Routine_FF01_SuppressPosResp(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='81', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00365')
    def test_Routine_0202_SuppressPosResp(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='81', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_0x13_GenericRoutine_RID_0xF000_Minimum_Length_Check(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = '0x13_incorrectMessageLengthOrInvalidFormat'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0', routineControlOptionRecord='', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00448')
    def test_0x31_GenericRoutine_RID_0xF000_RID_Not_Supported_In_Active_Session(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs1.2. Dependencies for the test setup and how they are handled,

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = '0x31_routineControl_unpermissed_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00437')
    def test_0x33_GenericRoutine_RID_0xF000_SecurityAccessDenied(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = '0x33_SecurityAccessDenied'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='33', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00203')
    def test_0x12_GenericRoutine_RID_0xF000_Subfunction_Not_Supported(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x12_subfunction_not_supported'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='04', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='12', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00547', 'SWS_DM_00574')
    def test_0x31_GenericRoutine_RID_0xF000_OptionRecord_invalid(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x31_routineControlOptionRecord_invalid'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='01 FF FF FF', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201', 'SWS_DM_00547')
    def test_0x24_GenericRoutine_RID_0xF000_RequestSequenceError(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x24_StopRoutine_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 00', routineControlOptionRecord='FF 0A 0B 0C', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_RequestResult_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_StartRoutine_Successfully'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='FF 0A 0B 0C', expectedResponseOrNRC='00 00 00 00 00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_StartRoutine_After_SuccessfulStartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='FF 01 02 03', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_StopRoutine_Successfully'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 00', routineControlOptionRecord='FF 01 02 03', expectedResponseOrNRC='00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00547', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_185793')
    def test_0x31_GenericRoutine_RID_0xF000_Total_Length_Check(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Ethernet connection between PC running CANoe and target running DM

        for virtual targets (QNX x86 in VMware):

        - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Start_smaller'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03 04 05 06 07', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Start_bigger'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03 04 05', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Req'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 00', routineControlOptionRecord='FF', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_185792', 'SWS_DM_00576')
    def test_GenericRoutine_RID_0xF000_Positive_Response_RequestResult(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03 04', expectedResponseOrNRC='00 00 00 00 00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult1_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult2_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03 04', expectedResponseOrNRC='00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult3_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 00', routineControlOptionRecord='', expectedResponseOrNRC='00 00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00589', 'SWS_DM_00595', 'SWS_DM_00590', 'SWS_DM_00591', 'SWS_DM_00510', 'SWS_DM_00511', 'SWS_DM_00594', 'SWS_DM_00581', 'SWS_DM_00593', 'SWS_DM_00592', 'SWS_DM_00512', 'SWS_DM_00604', 'SWS_DM_00582', 'SWS_DM_00513', 'SWS_DM_00583', 'SWS_DM_00551', 'SWS_DM_00552', 'SWS_DM_00553', 'SWS_DM_00554','SWS_DM_00555', 'SWS_DM_00556', 'SWS_DM_00557', 'SWS_DM_00558', 'SWS_DM_00605','SWS_DM_00633')
    def test_Routine_Typed_Interface(self):
        '''
        Test Design
        -----------

        This test case performs a test for the feature of calling a specific routine subfunction based on its input parameters of different types

        1) change to default session

        2) Deserialize - For each datatype defined in the configuration send the request from Canoe so that the proper routine subfunction is called with the correct parameters

        3) Serialize - the answer back from the typed input parameter is composed of 2 out parameters : one containing the value 0x33 and the second is the input value

        4) Check that the application for a routine subfunction can return an NRC to tester

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Diagnosis Routine control request are sent from Canoe with values for different parameter types, and the response is obtained.The responses are checked for the expected values

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'StartRoutine_uint8_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 02', routineControlOptionRecord='01', expectedResponseOrNRC='33 01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_int8'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 03', routineControlOptionRecord='01', expectedResponseOrNRC='33 01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_uint16_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 04', routineControlOptionRecord='01 02', expectedResponseOrNRC='33 01 02', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_int16_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 05', routineControlOptionRecord='01 02', expectedResponseOrNRC='33 01 02', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_uint32_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 06', routineControlOptionRecord='01 02 03 04', expectedResponseOrNRC='33 01 02 03 04', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_int32_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 07', routineControlOptionRecord='FF 02 03 04', expectedResponseOrNRC='33 FF 02 03 04', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_float'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0A', routineControlOptionRecord='3F 8C CC CD', expectedResponseOrNRC='33 3F 8C CC CD', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_boolean'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 08', routineControlOptionRecord='01', expectedResponseOrNRC='33 01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_System_Supplier_Specific_Typed_Interface'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 01', routineControlOptionRecord='01', expectedResponseOrNRC='33 01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_System_Supplier_Specific_Typed_Interface'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 01', routineControlOptionRecord='', expectedResponseOrNRC='00 00 00 02 00 00 00 01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResults_System_Supplier_Specific_Typed_Interface'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 01', routineControlOptionRecord='', expectedResponseOrNRC='00 00 00 03', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_vector_uint16_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0B', routineControlOptionRecord='01 02 03 04', expectedResponseOrNRC='33 01 02 03 04', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_uint8_t_uint16_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0E', routineControlOptionRecord='FA 02 FB', expectedResponseOrNRC='FA 02 FB', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_array_int16_t'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 09', routineControlOptionRecord='FA 02 FB 04 FA 02 FB 04 FA 02 FB 04 FA 02 FB 04 FA 02 FB 04', expectedResponseOrNRC='33 FA 02 FB 04 FA 02 FB 04 FA 02 FB 04 FA 02 FB 04 FA 02 FB 04', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_uint8_t_NRC_12'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 02', routineControlOptionRecord='88', expectedResponseOrNRC='12', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_185794', 'SWS_DM_00575')
    def test_Routine_Variable_Length_Positive_Response(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_185795')
    def test_Routine_Variable_Length_IMLOIF_0x13_NrcCheck(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Invalid_Length_check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_Invalid_Length_check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_Invalid_Length_check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_Routine_Variable_Length_Not_Supported_In_the_Current_Session(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'StartRoutine_Not supported_Current_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_Not supported_Current_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_Not supported_Current_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00201')
    def test_Routine_Variable_Length_Request_Sequence_Error(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x24_0xF00D.json")), msg=test_step)

        test_step = 'Diagnostic_extended_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = '0x24_StopRoutine_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_ReqeustResult_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse_Request_Sequence_Error'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x24_StopRoutine_Successfully'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00096', 'SWS_DM_00097', 'SWS_DM_00202')
    def test_0x31_requestOutOfRange_SF_RID_OptionRecord_not_supported(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x31_requestOutOfRange_SF_RID_OptionRecord_not_supported'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='07', Routine_Identifier='5A 5A', routineControlOptionRecord='FF 07', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00096', 'SWS_DM_00097', 'SWS_DM_00098')
    def test_0x13_incorrectMessageLengthOrInvalidFormat_SF_supported_RID_not_exist(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x13_incorrectMessageLengthOrInvalidFormat_SF0x01_RID_not_exist'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='', routineControlOptionRecord='', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00096', 'SWS_DM_00097', 'SWS_DM_00098')
    def test_0x13_incorrectMessageLengthOrInvalidFormat_SF_not_supported_RID_not_exist(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = '0x13_incorrectMessageLengthOrInvalidFormat_SF0x07_RID_not_exist'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='07', Routine_Identifier='', routineControlOptionRecord='', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00096', 'SWS_DM_00097', 'SWS_DM_00203')
    def test_0x12_SubFunctionNotSupported_SF_not_supported_RID_supported_OptionRecord_wrongLength(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = '0x12_SubFunctionNotSupported_SF0x07_not_supported_RID_supported_OptionRecord_wrongLength'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='07', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='12', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00096', 'SWS_DM_00097', 'SWS_DM_00437')
    def test_0x33_securityAccessDenied_SF_not_supported_RID_supported_wrongSecLevel(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = '0x33_securityAccessDenied_SF0x02_not_supported_RID_supported_wrongSecLevel'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='33', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = '0x33_securityAccessDenied_SF0x07_not_supported_RID_supported_wrongSecLevel'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='07', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='33', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_186011')
    def test_Routine_Variable_Length_Negative_Response_0x14(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when application sends response with length larger than configured length (variable size)for the RID.

        Procedure
        ~~~~~~~~~

        The application sends response that is greater than the configured length,
        The DM checks for response length and sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x14.json")), msg=test_step)

        test_step = 'Diagnostic_extended_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_0x14_ResponseTooLarge_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='14', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine_0x14_ResponseTooLarge_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='14', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestRoutineResult_0x14_ResponseTooLarge_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='14', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00004')
    def test_Routine_Request_Results_Inparams_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that positive response is sent to tester when the tester sends request results with option record for the RID.

        Procedure
        ~~~~~~~~~

        The tester sends request with option record that is empty, equal to the configured length and lesser than the configured length
        The DM sends positive response

        Verification
        ~~~~~~~~~~~~

        Positive response is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_RoutineControlOptionRecord_Empty_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_RoutineControlOptionRecord_Equal_to_Configured_Length_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_RoutineControlOptionRecord_Less_than_Configured_Length_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00004')
    def test_Routine_Request_Results_Inparams_IMLOIF_0x13_NrcCheck(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x13 is sent to tester when the tester sends request with length larger than configured length (variable size) for the RID.

        Procedure
        ~~~~~~~~~

        The tester sends request that is greater than the configured length,
        The DM checks for request length and sends NRC 0x13 if request is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x13 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Invalid_Length_check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_Invalid_Length_check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00004')
    def test_Routine_Request_Results_Inparams_Not_Supported_In_the_Current_Session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x31 is sent to tester when the tester requests for routine results in the not supported session.

        Procedure
        ~~~~~~~~~

        The tester requests for routine results before start or stop routine
        The DM sends NRC 0x31

        Verification
        ~~~~~~~~~~~~

        NRC 0x31 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_programming_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'StartRoutine_Not supported_Current_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestResult_Not supported_Current_session'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='01', expectedResponseOrNRC='31', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00004')
    def test_Routine_Request_Results_Inparams_Request_Sequence_Error(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x24 is sent to tester when the tester requests for routine results before start or stop for the RID.

        Procedure
        ~~~~~~~~~

        The tester requests for routine results before start or stop routine
        The DM sends NRC 0x24

        Verification
        ~~~~~~~~~~~~

        NRC 0x24 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x24_0xF00F.json")), msg=test_step)

        test_step = 'Diagnostic_extended_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = '0x24_RequestResult_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='01', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00004')
    def test_Routine_Request_Results_Inparams_Negative_Response_0x14(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x14 is sent to tester when application sends response with length larger than configured length (variable size) for the RID.

        Procedure
        ~~~~~~~~~

        The application sends response that is greater than the configured length,
        The DM checks for response length and sends NRC 0x14 if response is too large

        Verification
        ~~~~~~~~~~~~

        NRC 0x14 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x14.json")), msg=test_step)

        test_step = 'Diagnostic_extended_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_0x14_ResponseTooLarge_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='14', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'RequestRoutineResult_0x14_ResponseTooLarge_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='14', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00014')
    def test_Routine_0202_Negative_Response_0x10_Scalar_RespGreaterThanConfigured(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Given a routine response with scalar value, verify that General Reject (NRC 0x10) is sent to the tester if application returns from the GenericRoutine APIs less or more data than the expected size

        Procedure
        ~~~~~~~~~

        The application sends response that is greater than the configured length,
        The DM checks for response length and sends NRC 0x10 if response is greater than the configured value

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x14.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'StartRoutine_0x10_GeneralReject_NegativeResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='10', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00014')
    def test_Routine_0202_Negative_Response_0x10_Scalar_RespLessThanConfigured(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that NRC 0x10 is sent to tester when application sends response with length smaller than configured length (fixed size) for the RID.

        Procedure
        ~~~~~~~~~

        The application sends response that is smaller than the configured length,
        The DM checks for response length and sends NRC 0x10 if response is less than the configured value

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x31-0x10.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'StartRoutine_0x14_GeneralReject_DueToSmallResponseLength'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='02 02', routineControlOptionRecord='00 00 00 00', expectedResponseOrNRC='10', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

if __name__ == '__main__':
    unittest.main()
