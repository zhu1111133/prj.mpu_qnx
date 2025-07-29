# @copyright 2023-2024 ETAS GmbH. All rights reserved.

'''
ClientAuthentication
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
from lib.udstest import UdsTestCase, tests
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import AuthenticationType

class ClientAuthentication(UdsTestCase):
    @tests('SWS_DM_01205')
    def test_authentication_default_state(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that, on startup, the default authentication state shall be 'kDeAuthenticated'

        Procedure
        ~~~~~~~~~
        Restart daemon.
        Send request to test application to read the state of the authentication.
        Validate the state.

        Verification
        ~~~~~~~~~~~~

        Default state of the authentication is kDeAuthenticated.
        '''

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        test_step = 'Read default authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01202', 'SWS_DM_01206', 'SWS_DM_01207', 'SWS_DM_01208')
    def test_authenticate_client_with_valid_role(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that client is successfully authenticated with a valid role.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a valid role.
        Read the current authentication state of the client.
        Send the service again and expect that authentication check is successful.

        Verification
        ~~~~~~~~~~~~

        Verify that the client is authenticated and can execute a service which requires authentication.

        '''

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Get current authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Execute secured service.'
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

        test_step = 'Authenticate client with "Production" role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'Get current authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Get status of Authentication state notifier.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_notifier_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Execute secured service in authenticated state.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='01',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Deauthenticate client'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )


    @tests('SWS_DM_01214')
    def test_empty_dynamic_access_list_at_startup(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Verify that the dynamic access lists of all clients are empty at startup.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a role in which the service it is not supported.
        Create a dynamic access list to allow the service to be supported.
        Send the service again and expect that authentication check is successful.
        Restart the DM
        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a role in which the service it is not supported and verify that the service is not processed in this role.

        Verification
        ~~~~~~~~~~~~

        Verify that the dynamic access lists of all clients are empty at startup.

        '''

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'Test WDBI (DID=0xF1AF) without AfterSales authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Create and Build Dynamic Access List with Write DID F1AF'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).create_add_and_build_dynamic_access_list('2E'),
            msg=test_step
        )

        test_step = 'Set the Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).set_dynamic_access_list(),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response in AfterSales role'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'Test WDBI (DID=0xF1AF) without AfterSales authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Deauthenticate client'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

    @tests('SWS_DM_01224')
    def test_service_allowed_through_dynamic_access_list(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Verify that a service included in the dynamic access list is processed even if the diagnostic service role verification step fails.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a role in which the service it is not supported.
        Create a dynamic access list to allow the service to be supported.
        Send the service again and expect that authentication check is successful.

        Verification
        ~~~~~~~~~~~~

        Verify that a service included in the dynamic access list is processed even if the diagnostic service role verification step fails.

        '''

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'Test WDBI (DID=0xF1AF) without AfterSales authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Create and Build Dynamic Access List with Write DID F1AF'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).create_add_and_build_dynamic_access_list('34:2EF1AF'),
            msg=test_step
        )

        test_step = 'Set the Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).set_dynamic_access_list(),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response in AfterSales role'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Deauthenticate client'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

    @tests('SWS_DM_01213')
    def test_set_method_for_dynamic_access_list(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Verify that the DynamicAccessList of an authenticated client is replaced with the DynamicAccessList passed by the application when the Set method is called.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a role in which the service it is not supported.
        Create and set a DynamicAccessList to allow the service to be supported.
        Send the service again and expect that authentication check is successful.
        Create and set a new DynamicAccessList to overwrite the existing DynamicAccessList of the client.
        Send the service again and expect NRC $34 since the list has been overwritten.

        Verification
        ~~~~~~~~~~~~

        Verify that the DynamanicAccessList of an authenticated client is replaced with the DynamanicAccessList passed by the application when the Set method is called.

        '''

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'AuthenticateAfterSalesRole'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='AfterSales'),
            msg=test_step)

        test_step = 'Test WDBI (DID=0xF1AF) without AfterSales authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Create and Build Dynamic Access List with Write DID F1AF'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).create_add_and_build_dynamic_access_list('34:2EF1AF'),
            msg=test_step
        )

        test_step = 'Set the Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).set_dynamic_access_list(),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response in AfterSales role'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Create and Build Dynamic Access List with Write DID F1AF'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).create_add_and_build_dynamic_access_list('34:22F1AF'),
            msg=test_step
        )

        test_step = 'Set the Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).set_dynamic_access_list(),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without AfterSales authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Deauthenticate client'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

    @tests('SWS_DM_01218', 'SWS_DM_01219', 'SWS_DM_01222')
    def test_authenticate_client_and_create_dynamic_access_list(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Verify that an authenticated client is able to create, add patterns and build a DynamicAccessList.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a role in which the service it is not supported.
        Create and set a DynamicAccessList to allow the service to be supported.
        Send the service again and expect that authentication check is successful.

        Verification
        ~~~~~~~~~~~~

        Verify that an authenticated client is able to create, add patterns and build a DynamicAccessList.

        '''

        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'Get current authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'NRC 0x34 for RID FF02 supported in Developer Role'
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

        test_step = 'Authenticate client with "Production" role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step)

        test_step = 'Create and Build Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).create_add_and_build_dynamic_access_list('34:22:22F1AF:2A:3101ff02'),
            msg=test_step
        )

        test_step = 'Set the Dynamic Access List'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).set_dynamic_access_list(),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key),
            msg=test_step)

        test_step = 'Positive response for start request of RID FF02 supported in Developer Role'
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

        test_step = 'Deauthenticate client'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

    @tests('SWS_DM_01206')
    def test_authenticate_client_with_invalid_role(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that client is not authenticated if the given role is not configured in DEXT.

        Procedure
        ~~~~~~~~~

        Send service which requires an authentication role and expect NRC $34.
        Authenticate client with a invalid role and expect it to fail
        Read the current authentication state of the client and expect to be kDeauthenticated
        Send the service again and expect that authentication check is still unsuccessful.

        Verification
        ~~~~~~~~~~~~

        Verify that the client is not authenticated if the provided role is not configured.

        '''

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Get current authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Execute secured service.'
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

        test_step = 'Authenticate client with "Factory" role (not configured in DEXT).'
        self.assertFalse(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Factory'),
            msg=test_step)

        test_step = 'Get current authentication state'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Execute secured service.'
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

    @tests('SWS_DM_01204')
    def test_authentication_rdbi_in_default_state(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that client has the Diagnostic roles with "isDefault" set to true in state kDeauthenticated.

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of the authentication and check if state is 'kDeAuthenticated'.
        Send read data by identifier request with DID = 0xF1AF (Access Permission = AP_AfterSales configured with authentication role "AfterSales" having attribute "isDefault" set to true)

        Verification
        ~~~~~~~~~~~~

        Verify that service is accepted and positive response is received.
        '''
        test_step = 'Read default authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) positive response as client has default authentication role.'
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

    @tests('SWS_DM_01210')
    def test_deauthentication_due_to_client_inactivity(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test de-authentication of client due to inactivity in default session.

        Procedure
        ~~~~~~~~~

        Read the default authentication state.
        Authenticate client.
        Send request of VerifyCertificateUnidirectional to activate the conversation associated with client.
        Wait for authentication timeout (5s).
        Validate that the client is deauthenticated.

        Verification
        ~~~~~~~~~~~~

        Verify that client state changes from authenticated to deauthenticated due to client inactivity.
        '''
        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step
        )

        test_step = 'Read authentication state to check if client is authenticated.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Setup response for Verify Certificate Unidirectional.'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        #Note: This step is mandatory after authenticate is called because conversation becomes inactive in default state and as per state
        #      diagram, authentication timer is started when activity status of conversation is changed.
        test_step = 'Call Authentication service with any subfunction to enable conversation.'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='11 00 05 01 02 03 04 05 00 04 05 02 02 03', isPositiveResponse=1),  # positive response expected
            msg=test_step
        )

        test_step = 'Wait for client inactivity timeout (5s) with 1s additional delay'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 6, testerPresent=False), msg=test_step)

        test_step = 'Read authentication state to check if client is deauthenticated.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

    @tests('SWS_DM_01211')
    def test_deauthentication_due_to_s3_timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test de-authentication of client due to S3 timeout (inactivity in non-default session).

        Procedure
        ~~~~~~~~~

        Read the default authentication state.
        Change to extended session.
        Authenticate client.
        Wait for S3 timeout (5s).
        Validate the authentication state change.
        Send read data by identifier request with DID = 0xF1AF to validate NRC 0x31 due to default session.
        Change to extended session.
        Send read data by identifier request with DID = 0xF1AF to validate roles are set to default.
        Send write data by identifier request with DID = 0xF1AF to validate roles are set to default.

        Verification
        ~~~~~~~~~~~~

        Verify that client state changes from authenticated to deauthenticated due to S3 timeout.
        '''
        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Read default authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step
        )

        test_step = 'Check state after authentication.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        #Note: Even if session timeout is 5s, here extra delay is given just not to create any timing related issues.
        test_step = 'Wait for session timeout (5s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 6, testerPresent=False), msg=test_step)

        test_step = 'Read authentication state after deauthentication due to session timeout.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Check session changed to default session.'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='01'
            ), msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) DID not allowed in active session (NRC 0x31) after deauthentication due to default session.'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) DID not allowed in active session (NRC 0x31) after deauthentication due to default session.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'RDBI (DID=0xF1AF) DID positive response after roles set to default.'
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

        test_step = 'Test WDBI (DID=0xF1AF) in deauthenticated state.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01212')
    def test_authentication_transition_from_authenticated_to_deauthenticated(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test the behavior for authentication state transition from 'kAuthenticated' to 'kDeAuthenticated' due to timeout.

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of authentication and check if state is 'kDeAuthenticated'.
        Send read data by identifier request with DID = 0xF1AF (Access Permission = AP_AfterSales configured with authentication role "AfterSales" having attribute "isDefault" set to true).
        Send write data by identifier request with DID = 0xF1AF (Access Permission = AP_DeveloperAndProduction) to get NRC 0x34.
        Send request to test application for authentication.
        Send write data by identifier request with DID = 0xF1AF (Access Permission = AP_DeveloperAndProduction) and expect positive response.
        Send request with deAuthenticate subfunction.
        Validate authentication state change.
        Send read data by identifier request with DID = 0xF1AF to validate roles are set to default.
        Send write data by identifier request with DID = 0xF1AF to validate roles are set to default.

        Verification
        ~~~~~~~~~~~~

        Verify that WDBI service with DID=0xF1AF is accepted and positive response for the same is received when state is authenticated.
        Verify that roles are set to default after deauthentication:

        1. Verify that positive response is received for service RDBI with DID=0xF1AF if state is changed to 'kDeAuthenticated' from 'kAuthenticated' (i.e. roles are set to default).
        2. Verify that NRC 0x34 is received for service WDBI with DID=0xF1AF if state is changed to 'kDeAuthenticated' from 'kAuthenticated' (i.e. roles are set to default).
        '''
        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) before session change (NRC 0x31).'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) before session change with invalid length (NRC 0x31).'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02 03',
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test RDBI (DID=0xF1AF) with default authentication role.'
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

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step
        )

        test_step = 'Check state after authentication.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) before security unlock (NRC 0x33).'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='33',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response after authentication.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Send deauthenticate request'
        self.assertTrue(
            utils.VRTE_Authentication_deAuthenticate(
                self.dc, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),
            msg=test_step
        )

        test_step = 'Read authentication state after deauthentication.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'RDBI (DID=0xF1AF) DID positive response after roles set to default.'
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

        test_step = 'Test WDBI (DID=0xF1AF) in deauthenticated state.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01203')
    def test_external_authentication_getAll(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Get count of all the configured instances of ara::diag::ClientAuthentication.

        Procedure
        ~~~~~~~~~

        Trigger test app to call ara::diag::ExternalAuthentication::GetAll
        Verify the count returned by the application.


        Verification
        ~~~~~~~~~~~~

        Verify that the count returned by the application matches the value configured in SoftwareClusterDiagnosticProps.externalAuthentication (currently 1).
        '''

        test_step = 'Trigger test application to call ara::diag::ExternalAuthentication::GetAll and verify the count'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_count_of_client_authentication_instances(f_expectedCount = 2),
            msg=test_step
        )

    @tests('SWS_DM_01202', 'SWS_DM_01217')
    def test_refresh_client_inactivity_timer(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that client inactivity timer is restarted if application calls ara::diag::ClientAuthenticationHandle::Refresh().

        Procedure
        ~~~~~~~~~

        Read the default authentication state.
        Authenticate client with a valid role.
        Read the current authentication state of the client.
        Call authentication service with any subfunction to enable the conversation (This will start the inactivity timer).
        Wait for 3s. (Hint: Total client inactivity timer is 5s).
        Trigger a command which will invoke ara::diag::ClientAuthenticationHandle::Refresh() from application.
        Wait for 3s. This will add total delay of 6s which is greater than configured value of inactivity timeout.
        Read the authentication state.
        Wait for 3s. This will add delay of 6s after refresh which is greater than the configured value of inactivity timeout.
        Read the authentication state after timeout.
        Send the same secured service and expect negative response due to timeout (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that client inactivity timer is restarted if application calls ara::diag::ClientAuthenticationHandle::Refresh().

        '''

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step
        )

        test_step = 'Setup response for Verify Certificate Unidirectional.'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(
                self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        #Note: This step is mandatory after authenticate is called because conversation becomes inactive in default state and as per state
        #      diagram, authentication timer is started when activity status of conversation is changed.
        test_step = 'Call Authentication service with any subfunction to enable conversation.'
        self.assertTrue(
            utils.VRTE_Authentication_verifyCertificate(self.dc, authSubFunction='01', commConfig='01', clientCertLength='00 04', certClient='11 22 33 44', clientChallengeLength='00 04',
                                                        challengeClient='55 44 33 22', expectedResponseOrNRC='11 00 05 01 02 03 04 05 00 04 05 02 02 03', isPositiveResponse=1),  # positive response expected
            msg=test_step
        )

        test_step = 'Read authentication state to check if client is authenticated.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Wait for 3s before calling refresh'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 3, testerPresent=False), msg=test_step)

        test_step = 'call refresh timer to restart client inactivity timer'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).execute_refresh(f_expectedResult = '01'),
            msg=test_step
        )

        test_step = 'Wait for 3s such that total delay becomes 6s which will validate the refresh functionality. (Hint: Client inactivity timeout is 5s.)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 3, testerPresent=False), msg=test_step)

        test_step = 'Read authentication state to check if client is not yet deauthenticated.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Wait for 2s delay to complete client inactivity timeout after refresh with 1s additional delay .'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 3, testerPresent=False), msg=test_step)

        test_step = 'Read authentication state to check if client is deauthenticated due to client inactivity timeout.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test secured service WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01202', 'SWS_DM_01217')
    def test_refresh_override_default_roles_timer(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that override default roles timer is restarted if application calls ara::diag::ClientAuthenticationHandle::Refresh().

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of authentication and check if state is 'kDeAuthenticated'.
        Send secured service and expect negative response (NRC=0x34).
        Send request to test application for overriding default roles.
        Unlock security level.
        Send secured service and expect positive response
        Wait for 1s. (Hint: Override default role timeout is 2s).
        Trigger a command which will invoke ara::diag::ClientAuthenticationHandle::Refresh() from application.
        Wait for 2s. This will add total delay of 3s which is greater than override default roles timeout.
        Send secured service and expect positive response.
        Wait for 2s. This will add delay of 3s after refresh which is greater than the value of override default roles timeout.
        Send the same secured service and expect negative response due to timeout (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that override default role timer is restarted if application calls ara::diag::ClientAuthenticationHandle::Refresh().

        '''
        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Override default roles for 2s.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).override_default_roles_of_client(f_auth_roles='Production', f_timeoutInMs=2000),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response after override default roles.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 1s before calling refresh'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 1, testerPresent=False), msg=test_step)

        test_step = 'call refresh timer to restart override default roles timer'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).execute_refresh(f_expectedResult = '01'),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response after refresh.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 1s delay to complete override default roles timeout after refresh with 1s additional delay .'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 2, testerPresent=False), msg=test_step)

        test_step = 'Test secured service WDBI (DID=0xF1AF) without overidden default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01209')
    def test_override_default_roles(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that call to ara::diag::ClientAuthentication::OverrideDefaultRoles, overrides the default roles for a client and are valid upto provided timeout.

        Procedure
        ~~~~~~~~~

        Switch to the required session.
        Send secured service and expect negative response (NRC=0x34).
        Trigger ara::diag::ClientAuthentication::OverrideDefaultRoles from test app with Developer role and 2s timeout.
        Access the service (WDBI DID=0xF1AF), within the timeout.
        Wait for the timeout to occur.
        Send the same secured service and expect negative response due to timeout (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that service (WDBI DID=0xF1AF) that needs Developer role is accessible after getting the role via OverrideDefaultRoles.
        Verify that service is only accessible for 2s(timeout). And is not accessible after the timeout.
        '''
        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Trigger ara::diag::ClientAuthentication::OverrideDefaultRoles with specific role and timeout from test app.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).override_default_roles_of_client(f_auth_roles='Developer', f_timeoutInMs=2000),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) positive response after overriding the default role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        #Note: Even if timeout is 2sec, here extra delay is given just not to create any timing related issues.
        test_step = 'Wait for timeout (2s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 2.5, testerPresent=False), msg=test_step)

        test_step = 'Test WDBI (DID=0xF1AF) after the override default role timeout elapsed.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_DM_01209')
    def test_override_default_roles_invalid_role(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~
        Test that call to ara::diag::ClientAuthentication::OverrideDefaultRoles for an invalid role that is not configured results in error.

        Procedure
        ~~~~~~~~~
        Switch to the required session.
        Send secured service and expect negative response (NRC=0x34).
        Trigger ara::diag::ClientAuthentication::OverrideDefaultRoles from test app with invalid role (Factory) and 2s timeout.
        Send secured service and expect negative response (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that service (WDBI DID=0xF1AF) that call ara::diag::ClientAuthentication::OverrideDefaultRoles with invalid role resulted in error.
        Verify that negative response NRC 0x34 received while accessing secured service (WDBI DID=0xF1AF).
        '''
        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Trigger ara::diag::ClientAuthentication::OverrideDefaultRoles with invalid role and timeout from test app.'
        self.assertFalse(
            DiaTestAppManager(self.netConfig).override_default_roles_of_client(f_auth_roles='Factory', f_timeoutInMs=2000),
            msg=test_step
        )

        test_step = 'Test WDBI (DID=0xF1AF) for NRC 0x34'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Change diagnostic session to default.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

    @tests('SWS_DM_01202', 'SWS_DM_01216')
    def test_revoke_authenticated_roles(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test the behavior for revoke after authentication.

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of authentication and check if state is 'kDeAuthenticated'.
        Send secured service and expect negative response (NRC=0x34).
        Send request to test application for authentication.
        Unlock security level.
        Send secured service and expect positive response
        Send request to test application to revoke the roles.
        Validate authentication state change.
        Send same secured service and expect negative response (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that after the call to the Revoke method, the Authentication State of the client is set to ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated.
        '''

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test secured service WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Authenticate client with specific role.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).authenticate_client(f_auth_roles='Production'),
            msg=test_step
        )

        test_step = 'Check state after authentication.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kAuthenticated),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test secured service positive response after authentication.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Send request to revoke roles.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).execute_revoke(f_expectedResult = '01'),
            msg=test_step
        )

        test_step = 'Read authentication state after revoke.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Test secured service response after revoke.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('SWS_DM_01202', 'SWS_DM_01216')
    def test_revoke_overridden_default_roles(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test the behavior for revoke after override default roles.

        Procedure
        ~~~~~~~~~

        Send request to test application to read the state of authentication and check if state is 'kDeAuthenticated'.
        Send secured service and expect negative response (NRC=0x34).
        Send request to test application for overriding default roles.
        Unlock security level.
        Send secured service and expect positive response
        Send request to test application to revoke the overriden roles.
        Send same secured service and expect negative response (NRC=0x34).

        Verification
        ~~~~~~~~~~~~

        Verify that call to the Revoke method clears the overriden default roles.
        '''

        test_step = 'Read current authentication state.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Change diagnostic session to extended.'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Test secured service WDBI (DID=0xF1AF) without default authentication role.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Override default roles of the client with specific role for 3s.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).override_default_roles_of_client(f_auth_roles='Production', f_timeoutInMs=3000),
            msg=test_step
        )

        test_step = 'Unlock security level.'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        test_step = 'Test secured service positive response once default roles are overriden with new roles.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Send request to revoke roles.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).execute_revoke(f_expectedResult = '01'),
            msg=test_step
        )

        test_step = 'Read authentication state after revoke.'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_client_authentication_state(f_expectedState = AuthenticationType.kDeAuthenticated),
            msg=test_step
        )

        test_step = 'Test secured service response after revoke.'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc,
                dataRecord='02',
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 AF',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
