# @copyright 2023-2024 ETAS GmbH. All rights reserved.

'''
Authentication of multiple clients
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

from lib.test_app_manager.dia_test_app_manager import AuthenticationType,DiaTestAppManager
from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp
import lib.utils as utils
import time
import pytest


class AuthenticationMultipleClients(UdsTestCase):
   def setUp(self):
      super().setUp()
      log_file_path = TEST_RESULT_PATH/_initial_file_time_stamp/('{}_0x787.html'.format(self.id()))

      self.dc_second_client = utils.createDoipClient(self.netConfig.ipAddress, self.netConfig.doipPort, 0x787, log_file_path)
      if (self.dc_second_client.connect() == False):
         return False

   def tearDown(self):
      time.sleep(0.2)
      self.dc_second_client.close()
      time.sleep(0.5)
      self.dc_second_client.generateReport()
      super().tearDown()

   @tests('SWS_DM_01229_EXT')
   @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
   def test_authenticate_multiple_clients(self):
      '''
      Test Design
      -----------

      Goal
      ~~~~

      Test that two clients are authenticated simultaneously.

      Procedure
      ~~~~~~~~~

      Create 2 doip clients with client address 0x767 and 0x787.
      Send a secured service (22 F1 B0) from both clients and expect NRC $34
      Authenticate both clients with "Production" role
      Send the secured service again and expect positive response
      Wait for authentication timeout and get authentication state of both clients
      Expect that both the clients are in kDeauthenticated state.

      Verification
      ~~~~~~~~~~~~

      Verify that DM can authenticate and maintain state for multiple clients simultaneously.
      '''

      test_step = 'Send RDBI from tester 0x767. Expect NRC 0x34 as tester is not authenticated'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )
      test_step = 'Authenticate client (0x767) with "Production" role.'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).authenticate_client(f_clientAddress='0767', f_auth_roles='Production'),
         msg=test_step)

      test_step = 'Get current authentication state'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0767', f_expectedState = AuthenticationType.kAuthenticated),
         msg=test_step
      )

      test_step = 'Send RDBI from tester 0x767. Expect positive response'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 33 44',
                isPositiveResponse=1,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )

      test_step = 'Send RDBI from tester 0x787. Expect NRC 0x34 as tester is not authenticated'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc_second_client,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='34',
                isPositiveResponse=0,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )
      test_step = 'Authenticate client (0x787) with "Production" role.'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).authenticate_client(f_clientAddress='0787', f_auth_roles='Production'),
         msg=test_step)

      test_step = 'Get current authentication state'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0787', f_expectedState = AuthenticationType.kAuthenticated),
         msg=test_step
      )

      test_step = 'Send RDBI from tester 0x787. Expect positive response'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc_second_client,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 33 44',
                isPositiveResponse=1,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )
      test_step = 'Wait for the authentication timer to be elapsed'
      self.assertTrue(
         utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False ),
         msg=test_step
      )

      test_step = 'Get current authentication state of client 0x767'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0767', f_expectedState = AuthenticationType.kDeAuthenticated),
         msg=test_step
      )

      test_step = 'Get current authentication state of client 0x787'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0787', f_expectedState = AuthenticationType.kDeAuthenticated),
         msg=test_step
      )

   @tests('SWS_DM_01229_EXT')
   @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
   def test_deAuthentication_conversation_replacement(self):
      '''
      Test Design
      -----------

      Goal
      ~~~~

      Test that the authentication timer starts correctly after a higher priority tester replaces a lower priority tester in a non-default session.

      Procedure
      ~~~~~~~~~

      Create two DoIP clients, assigning them client addresses 0x767 and 0x787.
      Get the initial authentication state for both clients.
      Authenticate both clients with the "Production" role.
      Switch the tester with address 0x787 to an extended session.
      From the tester with address 0x787 send the secured service and expect a positive response.
      From the tester with address 0x767, which has a higher priority, send the secured service and expect a positive response. This acion will replace the tester that is currently in a non-default session.
      Wait for the authentication timeout period to expire then obtain the authentication state of both clients.
      Verify that both clients are in the kDeauthenticated state following the authentication timeout.

      Verification
      ~~~~~~~~~~~~

      Verify that DM can starts the timer correctly when a conversation is replaced.
      '''

      test_step = 'Authenticate client (0x767) with "Production" role.'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).authenticate_client(f_clientAddress='0767', f_auth_roles='Production'),
         msg=test_step)

      test_step = 'Get current authentication state'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0767', f_expectedState = AuthenticationType.kAuthenticated),
         msg=test_step
      )

      test_step = 'Authenticate client (0x787) with "Production" role.'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).authenticate_client(f_clientAddress='0787', f_auth_roles='Production'),
         msg=test_step)

      test_step = 'Get current authentication state'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0787', f_expectedState = AuthenticationType.kAuthenticated),
         msg=test_step
      )

      test_step = 'Switch conversation of tester 0x787 to extended session'
      self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc_second_client, session=0x03),
            msg=test_step
        )

      test_step = 'Send RDBI from tester 0x787. Expect positive response'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc_second_client,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 33 44',
                isPositiveResponse=1,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )

      test_step = 'Send RDBI from tester 0x767. Expect positive response'
      self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 22 33 44',
                isPositiveResponse=1,
                dataIdentifier='F1 B0',
                hasInteractionWithApp=0,
            ),
            msg=test_step
      )

      test_step = 'Wait for the authentication timer of client in default session (i.e. 0x767) to be elapsed'
      self.assertTrue(
         utils.VRTE_SleepFor(self.dc_second_client, seconds=6, testerPresent=True ),
         msg=test_step
      )

      test_step = 'Check that client in default session (i.e. 0x767) is not authenticated any more'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0767', f_expectedState = AuthenticationType.kDeAuthenticated),
         msg=test_step
      )

      test_step = 'Check that client in extended session (i.e. 0x787) is still authenticated'
      self.assertTrue(
         DiaTestAppManager(self.netConfig).get_client_authentication_state(f_clientAddress='0787', f_expectedState = AuthenticationType.kAuthenticated),
         msg=test_step
      )

      test_step = 'Deauthenticate client 0x787'
      self.assertTrue(
          utils.VRTE_Authentication_deAuthenticate(
              self.dc_second_client, authSubFunction='00', expectedResponseOrNRC='10', isPositiveResponse=1),#DM sends a positive response with return Value 10( DeAuthentication successfull ).
          msg=test_step
      )
