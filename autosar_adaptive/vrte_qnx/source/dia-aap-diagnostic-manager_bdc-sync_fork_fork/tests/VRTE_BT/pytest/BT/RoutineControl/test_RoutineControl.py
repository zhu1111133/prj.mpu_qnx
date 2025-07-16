# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
RoutineControl
'''

# Make sure our lib is on the path .
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
from pathlib import PurePosixPath

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests, MissingTestDesign

import lib.dia_startup_watcher as dia_startup_watcher
processNameRbdiagServiceValidationTestApp = 'RbdiagServiceValidationTestApp'
processNameRbdiagUdsservicesTestApp       = 'RbdiagUdsservicesTestApp'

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

    @tests('SWS_DM_00203')
    def test_0x12_GenericRoutine_RID_0xF00F_Subfunction_Stop_Not_Supported(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative response is sent to tester when the tester sends subfunction 'Stop'.

        Procedure
        ~~~~~~~~~

        The tester sends subfunction 'Stop' for a routine which has only 'Start' and 'RequestResult' allowed.
        The DM sends negative response

        Verification
        ~~~~~~~~~~~~

        Negative response with NRC 0x12 is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_extended_session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StopRoutine'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0F', routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10', expectedResponseOrNRC='12', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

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
    @tests('SWS_DM_00547', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_185793')
    def test_0x31_GenericRoutine_RID_0xF000_Total_Length_Check_SPRBit_SetTRUE(self):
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
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='81', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Start_bigger'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='81', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03 04 05', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Stop_bigger'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='82', Routine_Identifier='F0 00', routineControlOptionRecord='FF 02 03', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'NRC_0x13_TotalLengthNotCorrect_Req'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='83', Routine_Identifier='F0 00', routineControlOptionRecord='FF', expectedResponseOrNRC='13', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00228','SWS_AUTOSAR_DIAGNOSTICS_EXT_00038','SWS_AUTOSAR_DIAGNOSTICS_EXT_00055')
    def test_StopRoutineBySessionChangeWithSmallDelay(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the routines are stopped automatically by changing the session to default session.

        Procedure
        ~~~~~~~~~

        To check the stability of the feature a delay time for the response of the test app is configured in the configuration file TestAppDataWithSmallDelay.json.
        But the delay is not as high that a timeout would occur. The delay is just to simulate a slow response of the test app.
        Immediately after changing to default session a session change to extended session is performed and the same routine is started again
        assuming that the routine was stopped before automatically by the session change to default.
        Caused by the delay time the routine is not stopped completely at this point of time. Therefore some NRC78 will be sent by
        the DM for the start of the routine until the stopping process has finished.

        Verification
        ~~~~~~~~~~~~

        Expected is a positive result after some NRC78. If the routine would not be stopped automatically by the session change, then it would
        result in a sequence error.

        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithSmallDelay.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Setup Delay for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithSmallDelay.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check. Expect 1-3 NRC78 messages.'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 10',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=1,
                maxNumOfNRC78=3
                ),
                msg=test_step)

    @tests('SWS_DM_00228','SWS_AUTOSAR_DIAGNOSTICS_EXT_00055')
    def test_StopRoutineWithTimeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        If a timeout occurs while stopping a routine, then a timeout of 15s will occur and the routine should be nevertheless marked as stopped
        in the RoutineCtrlManager.

        Procedure
        ~~~~~~~~~
        This test case starts a routine. Then a high delay for the next request will be set in the test app.
        A stop of the routine will be called. Caused by the high delay in the test app, a timeout occurs after 15s and the DM returns an NRC24.
        Afterwards the routine will be started again.

        Verification
        ~~~~~~~~~~~~
        Expected is an NRC24 after some NRC78. The 2nd start shall not be delayed and a positive response is expected.

        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")),
            msg=test_step
        )

        test_step = 'StopRoutine_Specific_Timeout_Check'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='02',
                Routine_Identifier='F0 10',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=6,
                maxNumOfNRC78=8
                ),
                msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 10',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=0,
                maxNumOfNRC78=1
                ), msg=test_step)

        test_step = 'StopRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00228','SWS_AUTOSAR_DIAGNOSTICS_EXT_00038','SWS_AUTOSAR_DIAGNOSTICS_EXT_00055')
    def test_StopRoutineBySessionChangeWithTimeoutAndRequestStopRoutineImmediatelyFromTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Validate that a pending routine stop is handled in the same way like stopping a routine which is not running.

        Procedure
        ~~~~~~~~~
        This test case starts a routine which will be stopped automatically by changing the session to default session - with a high delay in the test app.
        The timeout will be set in the configuration file TestAppDataWithTimeout.json and is sent before the diagnostic session is
        set to default session.
        Immediately after changing to default session a session change to extended session is performed and then a request for stopping the same routine
        will be sent.

        Verification
        ~~~~~~~~~~~~
        Expected is immediately an NRC24 for the routine stop request because the stopping process for the routine is already pending.
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Setup timeout for the (internal) response on stopping the routine by the session change to "Default"'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StopRoutine_Specific_Timeout_Check, expect NRC24 because the routine is already in stopping process.'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

    @tests('SWS_DM_00228','SWS_AUTOSAR_DIAGNOSTICS_EXT_00038','SWS_AUTOSAR_DIAGNOSTICS_EXT_00055')
    def test_StopRoutineBySessionChangeWithTimeoutStartSameRoutineAfterwards(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the routines are stopped automatically by changing the session to default session. If a timeout
        occurs while this stopping process, then the routine should be nevertheless marked as stopped in the RoutineCtrlManager.

        Procedure
        ~~~~~~~~~

        This test case starts a routine which will be stopped automatically by changing the session to default session - with a high delay in the test app.
        The timeout will be set in the configuration file TestAppDataWithTimeout.json and is sent before the diagnostic session is
        set to default session.
        Immediately after changing to default session a session change to extended session is performed and the same routine is started again
        assuming that the routine was stopped before automatically by the session change to default.
        Caused by the high timeout time the routine is not stopped completely at this point of time. Therefore some NRC78 will be sent by
        the DM for the start of the routine until the stopping process has finished.
        Due to the fact that the delay is longer than the timeout time, the timeout handling in RoutineCtrlManager takes care that the stopping process
        finishes internally and the routine will be removed from the active stoppable routines.
        After the timeout the 2nd routine start will be performed automatically.

        Verification
        ~~~~~~~~~~~~

        Expected is a positive result after some NRC78. If the routine would not be stopped automatically by the session change, then it would
        result in a sequence error.

        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_TimeoutCheck. Expect 4-6 NRC78 messages.'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 10',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=4,
                maxNumOfNRC78=6
                ),
                msg=test_step)

    @tests('SWS_DM_00228','SWS_AUTOSAR_DIAGNOSTICS_EXT_00038')
    def test_StopRoutineBySessionChangeWithTimeoutStartOtherRoutineAfterwards(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the routines are stopped automatically by changing the session to default session. If a timeout
        occurs while this stopping process, then the routine should be nevertheless marked as stopped in the RoutineCtrlManager.

        Procedure
        ~~~~~~~~~

        This test case starts a routine which will be stopped automatically by changing the session to default session - with a high delay in the test app.
        The timeout will be set in the configuration file TestAppDataWithTimeout.json and is sent before the diagnostic session is
        set to default session.
        Immediately after changing to default session a session change to extended session is performed and another routine is started again
        assuming that the routine was stopped before automatically by the session change to default.
        Caused by the high timeout time the previous routine is not stopped completely at this point of time. This will cause also a delayed start for
        the other routine because the FSM is busy.
        Therefore some NRC78 will be sent by the DM for the start of the routine until the stopping process has finished.
        Due to the fact that the delay is longer than the timeout time, the timeout handling in RoutineCtrlManager takes care that the stopping process
        finishes internally and the routine will be removed from the active stoppable routines.
        After the timeout the 2nd routine start will be started automatically.

        Verification
        ~~~~~~~~~~~~

        Expected is a positive result after some NRC78. If the routine would not be stopped automatically by the session change, then it would
        result in a sequence error.

        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithTimeout.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        # start another routine than the currently to be stopped one
        test_step = 'StartRoutine_System_Supplier_Specific_Typed_Interface. Expect 4-6 NRC78 messages.'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 01',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='33 01',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=4,
                maxNumOfNRC78=6
                ),
                msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00574', 'SWS_DM_00589', 'SWS_DM_00595', 'SWS_DM_00590', 'SWS_DM_00591', 'SWS_DM_00510', 'SWS_DM_00511', 'SWS_DM_00594', 'SWS_DM_00581', 'SWS_DM_00593', 'SWS_DM_00592', 'SWS_DM_00512', 'SWS_DM_00604', 'SWS_DM_00582', 'SWS_DM_00513', 'SWS_DM_00583', 'SWS_DM_00551', 'SWS_DM_00552', 'SWS_DM_00553', 'SWS_DM_00554','SWS_DM_00555', 'SWS_DM_00556', 'SWS_DM_00557', 'SWS_DM_00558', 'SWS_DM_00605','SWS_DM_00633')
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

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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

        test_step = '0x24_RequestResult_Before_StartRoutine_RequestSequenceError'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='03', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'StartRoutine_Request_Sequence_Error'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0D', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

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

        # does not work => to be analyzed
        #test_step = 'StopRoutine'
        #self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='02', Routine_Identifier='F0 0F', routineControlOptionRecord='', expectedResponseOrNRC='24', isPositiveResponse=0, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # does not work => to be analyzed
        # validate, if daemon restart was successful by default session UDS request
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01))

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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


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

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00038')
    def test_Routine_F00C_NonDefault_to_DefaultSession(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is stopped when session transition from NonDefault to
        Default session.

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        requests for routine start
        Switch to Default Session
        Check that Stop Service is called

        Verification
        ~~~~~~~~~~~~

        Stop Service is called after switch to Default Session
        '''

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0C', routineControlOptionRecord='00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagServiceValidationTestApp}.log')

        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Wait DelayTime (2s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 2),
            msg=test_step
        )

        test_step = 'Stop Routine Is Processed'
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_result='\"' + processNameRbdiagServiceValidationTestApp + '\": The Stop service is executed when the session changed from NonDefault to Default session'
        self.assertTrue(serviceCallCountBeforeSessionChange+1 == serviceCallCountAfterSessionChange, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00038')
    def test_Routine_F00C_NonDefault_to_DefaultSession_QuicklyBack_to_NonDefault(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is stopped when session transition from NonDefault to
        Default session and that starting another RoutineControl after a new transition to NonDefault does
        not interfere with the stopping of the old RoutineControl.

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        request for routine start
        Switch to Default Session
        Switch to supported Non-Default Session
        request for routine start
        check that the last start is not leading to a sequence error, i.e. there is no race condition

        Verification
        ~~~~~~~~~~~~

        Stop Service is called after switch to Default Session and there is no sequence error
        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0C', routineControlOptionRecord='00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagServiceValidationTestApp}.log')

        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # do not wait, instead change back to non-default session and start a new routineControl as fast as possible
        # to prove that there is no race condition
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0C', routineControlOptionRecord='00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        # The stop function should have been called when changing to default session
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step='Prove that StopRoutine has been executed a first time'
        self.assertTrue(serviceCallCountBeforeSessionChange+1 == serviceCallCountAfterSessionChange, msg=test_step)

        # finalize the test in default session to ensure that the routine is stopped and does not influence a following test
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Wait DelayTime (5s / Delay_Timer)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5), msg=test_step)

        # The stop function should have been called a second time when changing to default session
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step='Prove that StopRoutine has been executed a second time'
        self.assertTrue(serviceCallCountBeforeSessionChange+2 == serviceCallCountAfterSessionChange, msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00038')
    def test_Routine_F010_NonDefault_to_DefaultSession_QuicklyBack_to_NonDefault_AndSomeFurtherOperations(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is stopped when session transition from NonDefault to
        Default session and that starting another RoutineControl after a new transition to NonDefault does
        not interfere with the stopping of the old RoutineControl.

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        request for routine start
        Switch to Default Session
        Switch to supported Non-Default Session
        request for routine start
        check that the last start is not leading to a sequence error, i.e. there is no race condition

        Following code is from test test_Routine_F010_NonDefault_to_non_supported_NonDefault_Session,
        because running that test directly behind test_Routine_F010_NonDefault_to_DefaultSession_QuicklyBack_to_NonDefault
        lead to pipeline errors. Here the idea is to check if this error also occurs, if both tests are connected directly
        Switch to supported Non-Default Session
        requests for routine start
        Switch to non supported NonDefault Session
        Check that Stop Service is called


        Verification
        ~~~~~~~~~~~~

        Stop Service is called after switch to Default Session and there is no sequence error
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # do not wait, instead change back to non-default session and start a new routineControl as fast as possible
        # to prove that there is no race condition
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        # finalize the test in default session to ensure that the routine is stopped and does not influence a following test
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # here comes code from test test_Routine_F00C_NonDefault_to_non_supported_NonDefault_Session
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_Specific_Timeout_Check'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 10', routineControlOptionRecord='01', expectedResponseOrNRC='01', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')
        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xf010")

        test_step = 'Diagnostic_session_SystemSupplierSpecific'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x60), msg=test_step)

        test_step = 'Wait DelayTime (5s / Delay_Timer)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5), msg=test_step)

        test_step = 'Stop Routine Is Processed'
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xf010")

        test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The Stop service is executed when the session changed from NonDefault to non supported NonDefault session'
        self.assertTrue(serviceCallCountBeforeSessionChange+1 == serviceCallCountAfterSessionChange, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00039')
    def test_Routine_F00C_NonDefault_to_same_NonDefault_Session_without_securityAccess(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is not stopped when session transition from NonDefault to same NonDefault where security access is not required

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        requests for routine start
        Switch to same Non Default Session and security access is not required
        Check that Stop Service is not called

        Verification
        ~~~~~~~~~~~~

        Stop Service is not called after switch to same Non Default Session without security Access
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0C', routineControlOptionRecord='00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagServiceValidationTestApp}.log')

        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Wait DelayTime (2s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 2),
            msg=test_step
        )

        test_step = 'Stop Routine Is Not Processed'
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_result='\"' + processNameRbdiagServiceValidationTestApp + '\": The Stop service is not executed when the session changed from NonDefault to same NonDefault session without security Access'
        self.assertTrue(serviceCallCountBeforeSessionChange == serviceCallCountAfterSessionChange, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00039')
    def test_Routine_F00C_NonDefault_to_non_supported_NonDefault_Session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is stopped when session transition from NonDefault to other NonDefault session not supporting this routine

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        requests for routine start
        Switch to non supported NonDefault Session
        Check that Stop Service is called

        Verification
        ~~~~~~~~~~~~

        Stop Service called after switch to non supported NonDefault Session(SystemSupplierSpecific)
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'StartRoutine_PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='F0 0C', routineControlOptionRecord='00', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagServiceValidationTestApp}.log')

        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_step = 'Diagnostic_session_SystemSupplierSpecific'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x60), msg=test_step)

        test_step = 'Wait DelayTime (4s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 4),
            msg=test_step
        )

        test_step = 'Stop Routine Is Processed'
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="ValidationRoutineControlServiceAppl::Stop RID: 0xf00c")

        test_result='\"' + processNameRbdiagServiceValidationTestApp + '\": The Stop service is executed when the session changed from NonDefault to non supported NonDefault session'
        self.assertTrue(serviceCallCountBeforeSessionChange+1 == serviceCallCountAfterSessionChange, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00039')
    def test_Routine_FF02_NonDefault_to_same_NonDefault_Session_securityAccess_required(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate a started RoutineControl is stopped when session transition from NonDefault to same NonDefault where security access is required

        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        requests for routine start
        Switch to same NonDefault Session with security access required
        Check that Stop Service is called

        Verification
        ~~~~~~~~~~~~

        Stop Service called after switch to same NonDefault Session with security Access
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'Start_Routine Positive Response'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='05',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)


        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeSessionChange = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xff02")

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Wait DelayTime (2s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 2),
            msg=test_step
        )

        test_step = 'Stop Routine Is Processed'
        serviceCallCountAfterSessionChange = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xff02")

        test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The Stop service is executed when the session changed from NonDefault to NonDefault with security Access'
        self.assertTrue(serviceCallCountBeforeSessionChange+1 == serviceCallCountAfterSessionChange, msg=test_result)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_RoutineControl_Start(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test that the meta information of diagnostic Communication context is successfully forwarded to the routine control application.

        Procedure
        ~~~~~~~~~
        Erase the exiting meta information.
        Send the RoutineControl start command.
        Read the meta information from routine application.

        Verification
        ~~~~~~~~~~~~
        The meta information of diagnostic Communication context is forwarded to application is same as expected.
        '''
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

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(utils.VRTE_RoutineControl_ResponseCheck(self.dc, routineControlType='01', Routine_Identifier='FF 01', routineControlOptionRecord='', expectedResponseOrNRC='00', isPositiveResponse=1, hasInteractionWithApp=0), msg=test_step)

        test_step = 'Get MetaInfo of RoutineControl start request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Erase MetaInfo of RoutineControl start request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'Verify that MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

if __name__ == '__main__':
    unittest.main()
