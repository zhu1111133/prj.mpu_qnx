# @copyright 2023 ETAS GmbH. All rights reserved.

'''
Service Authentication
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import pytest
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
from pathlib import PurePosixPath

import unittest
import lib.utils as utils
from lib.udstest import UdsTestCase, tests
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.dtc_helper as helper
from lib.test_app_manager.dia_test_app_manager import AuthenticationType

processNameRbdiagUdsservicesTestApp = 'RbdiagUdsservicesTestApp'
processNameRbdiagEventmanagementTestApp = 'RbdiagEventmanagementTestApp'

class ServiceAuthentication(UdsTestCase):
    def tearDown(self):
        utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1)
        return super().tearDown()


    @tests('SWS_DM_01204')
    def test_RDBI_0xF1AF_with_default_authentication_role(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test DID 0xF1AF configured with default authentication role.

        Procedure
        ~~~~~~~~~
        The tester has default role.
        The tester sends RDBI request for DID 0xF1AF.
        The DM responds with positive response.

        Verification
        ~~~~~~~~~~~~
        Positive response is received.

        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Positive response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Check the authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step)

    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_routine_0xFF02_start_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Authentication test checks on service 0x31 for start subfunction.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with any role.
        The tester sends start request for RID 0xFF02.
        The DM responds with negative response.
        The tester is authenticated with developer role.
        The tester sends start routine request for RID 0xFF02.
        Positive response is received from DM.

        Verification
        ~~~~~~~~~~~~
        NRC 0x34 is received for Start Routine request when the tester is not authenticated.
        Positive Response is received for Start Routine when the tester is authenticated successfully.

        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Start RID: 0xff02")

        test_step = 'Negative Response NRC 0x34'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Start Routine Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Start RID: 0xff02")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step)

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'Start Positive Response'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_routine_0xFF02_stop_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Authentication test checks on service 0x31 for stop subfunction.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with any role.
        The tester sends stop request for RID 0xFF02.
        The DM responds with negative response.
        The tester is authenticated with developer role.
        The tester sends start and stop routine requests for RID 0xFF02.
        Positive response is received from DM.

        Verification
        ~~~~~~~~~~~~
        NRC 0x34 is received for Stop Routine request when the tester is not authenticated.
        Positive Response is received for Stop Routine when the tester is authenticated successfully.

        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xff02")

        test_step = 'Negative Response NRC 0x34'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='02',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Stop Routine Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::Stop RID: 0xff02")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step)

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'Start Positive Response'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Stop Positive Response'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='02',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_routine_0xFF02_requestResult_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Authentication test checks on service 0x31 for requestResult subfunction.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with any role.
        The tester sends requestRequest for RID 0xFF02.
        The DM responds with negative response.
        The tester is authenticated with developer role.
        The tester sends request results request for RID 0xFF02.
        Positive response is received from DM.


        Verification
        ~~~~~~~~~~~~
        NRC 0x34 is received for request results when the tester is not authenticated.
        Positive Response is received for request results when the tester is authenticated successfully.

        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::RequestResult RID: 0xff02")

        test_step = 'Negative Response NRC 0x34'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Request Results Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::RequestResult RID: 0xff02")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step)

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'RequestResult Positive Response'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_routine_0xFF02_requestResult_without_authentication_SPRBit_TRUE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test checks on service 0x31 for requestResult subfunction with SPR bit set to true when client is not authenticated.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with any role.
        The tester sends requestRequest for RID 0xFF02 with SPR set to true.
        The DM responds with negative response.

        Verification
        ~~~~~~~~~~~~
        Negative response 0x34 is received.

        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::RequestResult RID: 0xff02")

        test_step = 'Negative Response NRC 0x34'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='83',
                Routine_Identifier='FF 02',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Request Results Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericRoutineServiceAppl::RequestResult RID: 0xff02")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01223')
    def test_validateAuthenticationForRoutine_OnSubfunctionLevel_Routine_FF03(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Authentication test checks on service 0x31 for start subfunction.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with any role.
        The tester sends start routine request for RID 0xFF03.
        The DM sends negative response with NRC 0x34.
        The tester is authenticated with production role.
        The tester sends start routine request for RID 0xFF03.
        The DM sends negative response with NRC 0x34 as start subroutine is not accessible in production role.
        The tester is authenticated with developer role.
        The tester sends start routine request for RID 0xFF03.
        Positive response is received from DM.
        The tester sends stop routine request for RID 0xFF03.
        Positive response is received from DM.
        The tester sends request result routine request for RID 0xFF03.
        Positive response is received from DM.
        The tester sends StartRoutine request for RID 0xFF03
        Then DM sends positive response as start subroutine is accessible in developer role.
        The tester is authenticated with production role.
        The tester sends StopRoutine request for RID 0xFF03
        Then DM sends positive response as stop subroutine is also accessible in production role.

        Verification
        ~~~~~~~~~~~~
        Authentication is validated on Subfunction Level and NRC 0x34 is received for all the subfunctions when the tester is not authenticated with required role.
        Positive Response is received for all the subfunctions when the tester is authenticated successfully with required role configured for that respective subfunction.

        '''
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Change diagnostic session to Programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'RoutineControl RID 0xFF03 before authentication with required role results in Negative Response NRC 0x34'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Unlock security level 0x02'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step)

        test_step = 'Authenticate with Production role'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'StartRoutine results in negative reponse (NRC 0x34) as Authentication is on Subfunction level'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Authenticate with Developer role required for all configured subfunctions.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'StartRoutine results in positive response as tester has developer role'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'StopRoutine also results in positive response with developer role'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='02',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'RequestResult also results in positive response with developer role'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'StartRoutine results in positive response as tester has developer role'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'Authenticate with Production role required by stop subfunction.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'StopRoutine also results in positive response with production role'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='02',
                Routine_Identifier='FF 03',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='01',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
                msg=test_step)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01223', 'SWS_DM_01225')
    def test_clear_DTC_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test authentication checks on user defined memory for ClearDTC service.

        Procedure
        ~~~~~~~~~
        The tester is not authenticated with required role.
        The tester sends clearDTC request for user-defined memory for memID 64.
        The DM responds with negative response.
        The tester is authenticated with required role.
        The tester sends clearDTC request for user-defined memory for memID 64.
        The DM responds with positive response.

        Verification
        ~~~~~~~~~~~~
        NRC 0x34 is received for Clear DTC request when the tester is not authenticated.
        Positive Response is received for Clear DTC request when the tester is authenticated successfully.

        '''
        log_file = PurePosixPath(f'/tmp/{processNameRbdiagEventmanagementTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="InitMonitor for Monitor instanceSpecifier RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_121212 is called for reason 0")

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF 40',f_ExpectedResponseString='7F 14 34'), msg=test_step)

        test_step = 'ClearDTC Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="InitMonitor for Monitor instanceSpecifier RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_121212 is called for reason 0")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagEventmanagementTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'Check the authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF 40',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )
        test_step = 'Check the authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_01225')
    def test_0x2E_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends Negative Response (NRC 0x34) for service 0x2E (requested for a DID with AuthRole configured) when the client is not authenticated.
        Test that DM sends Positive Response for service 0x2E (requested for DID with AuthRole configured) when the client is in authenticated state.

        Procedure
        ~~~~~~~~~

        The tester is not authenticated.
        Send request for service 0x2E for a DID (0xF1AF) with AuthRole configured.
        Negative response received from DM.
        Send request for Extended Session and unlock Security Level 1
        Authenticate the tester with the required role.
        Send request for service 0x2E with DID (0xF1AF) and expect positive response.

        Verification
        ~~~~~~~~~~~~

        NRC 0x34 is received for 0x2E request when the tester is not authenticated.
        Positive Response is received for 0x2E request when the tester is authenticated successfully.

        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericDataIdentifierServiceAppl::Write data_identifier: 0xf1af")

        test_step = 'NegativeResponseAuthenticationRequired'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'WDBI Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericDataIdentifierServiceAppl::Write data_identifier: 0xf1af")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated'
            self.assertTrue(False, msg=test_result)

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_DM_01225')
    def test_0x2E_NRC0x34_IncorrectAuthRole(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends Negative Response (NRC 0x34) for service 0x2E (for a DID with AuthRole configured) when the client is authenticated for a role other than the one configured for the service.

        Procedure
        ~~~~~~~~~

        Authenticate DM for AfterSales AuthRole
        Send request for service 0x2E for a DID (0xF1AF) with AuthRole configured.
        Negative response received from DM.

        Verification
        ~~~~~~~~~~~~

        DM sends Negative Response "AuthenticationRequired" (NRC 0x34) for 0x2E request
        (Service to be allowed only in Developer or Production Auth Roles)

        '''
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        log_file = PurePosixPath(f'/tmp/{processNameRbdiagUdsservicesTestApp}.log')

        serviceCallCountBeforeAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericDataIdentifierServiceAppl::Write data_identifier: 0xf1af")

        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'NegativeResponseAuthenticationRequired'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'WDBI Is Not Processed'
        serviceCallCountAfterAuthentication = utils.search_for_string(self.ssh_client, log_file, string="GenericDataIdentifierServiceAppl::Write data_identifier: 0xf1af")

        if serviceCallCountBeforeAuthentication != serviceCallCountAfterAuthentication :
            test_result='\"' + processNameRbdiagUdsservicesTestApp + '\": The service is executed even when the tester is not authenticated with the correct role'
            self.assertTrue(False, msg=test_result)

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01225','SWS_DM_01223')
    def test_0x19_0x17_withAndWithout_authentication(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends positive response for ReadDTCInformation request (for UserDefinedMemory) request only when the tester is authenticated.

        Procedure
        ~~~~~~~~~

        Send request RDTC Request for Subfunction 0x17 for UserDefinedMemory 0x40
        Authenticate DM for Developer Role
        Send request RDTC Request for Subfunction 0x17 for UserDefinedMemory 0x40

        Verification
        ~~~~~~~~~~~~

        NRC 0x34 is received for 0x19 request when the tester is not authenticated.
        Positive Response is received for 0x19 request when the tester is authenticated successfully.

        '''

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 2F 40', f_ExpectedResponseString='7F 19 34'),
            msg=test_step
        )

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 2F 40', f_ExpectedResponseString='59 17 40 7F'),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01225')
    def test_0x19_0x17_NRC34_IncorrectAuthRole(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends NRC 0x34 when ReadDTCInformation request (for UserDefinedMemory) is requested while the server is in non-authenticated state.

        Procedure
        ~~~~~~~~~

        Authenticate DM for Developer Role
        Send request RDTC Request for Subfunction 0x17 for UserDefinedMemory 0x40

        Verification
        ~~~~~~~~~~~~

        DM sends NRC 0x34 in non-authenticated state (Service should be allowed only in Production AuthRole)

        '''

        test_step = 'Authenticate'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Developer'),
            msg=test_step)

        test_step = 'Verify_DTCInformation_specify_StatusMask_Exist'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 2F 40', f_ExpectedResponseString='7F 19 34'),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

    @tests('SWS_DM_01223')
    def test_MultipleDid_with_authentication_role(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test DID 0xF1B0 configured with 'Production' authentication role and Did 0xF1AE without Authentication role.

        Procedure
        ~~~~~~~~~
        Tester send request for Extended Session and unlock Security Level 1

        1) Validate that diagnostic service is not permitted and DM sends NRC 0x34 if tester is non-authenticated
            Tester sends RDBI request for DID 0xF1B0 and 0xF1AF without any Authentication.
            DM send negative response
        2) Validate that diagnostic service is not permitted and DM sends NRC 0x34 if tester is non-authenticated with required role
            Tester Authenticate with invalid role (AfterSales)
            Tester sends RDBI request for DID 0xF1B0 and 0xF1AF with invalid Authentication.
            DM send negative response
        3) Validate that diagnostic service is permitted and DM sends positive response if tester is authenticated with required role.
            Tester Authenticate with valid roles (Production)
            Tester sends RDBI request for DID 0xF1B0 and 0xF1AF with valid Authentication.
            DM send positive response

        Tester send request for DeAuthentication

        Verification
        ~~~~~~~~~~~~
        DM sends NRC 0x34 in non-authenticated state
        DM sends NRC 0x34 in authenticated with invalid role (Service should be allowed only in Production AuthRole)
        DM sends positive response in authenticated state.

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

        test_step = 'NegativeResponseAuthenticationRequired'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 B0 F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )


        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'NegativeResponse required role not available'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 B0 F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'AuthenticateProductionRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'Positive Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='F1 B0 11 22 33 44 F1 AF 11',
                isPositiveResponse=1,
                dataIdentifier='F1 B0 F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'DeAuthenticate'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),  # Positive response expected
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()