########################################################################################################################
#
# \copyright  (c) 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
########################################################################################################################
'''
Conversation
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
#import lib.test_app_manager.SendTcpCommandToTestApp as SendTcpCommandToTestApp

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class Conversation(UdsTestCase):
   @MissingTestDesign()
   @tests('SWS_DM_00845', 'SWS_DM_00692', 'SWS_DM_00856', 'SWS_DM_00846', 'SWS_DM_00696', 'SWS_DM_00693', 'SWS_DM_00691', 'SWS_DM_00782', 'SWS_DM_00783', 'SWS_DM_00700', 'SWS_DM_00697', 'SWS_DM_00690', 'SWS_DM_00561', 'SWS_DM_00698', 'SWS_DM_00694', 'SWS_DM_00699', 'SWS_DM_00695', 'SWS_DM_00228')
   def test_Conversation(self):
      '''
      Test Design
      -----------

      1.1. Explain the test setup and how does it meet the test objective for the test case

      Ethernet connection between PC running CANoe and target running DM

      for virtual targets (QNX x86 in VMware):

      - The communication between CANoe and target is established using localhost. The CANoe configuration contains a node layer which has an interface to a .NET application. This .NET application serves as bridge between the CANoe internal representation of sockets - required to use internal features of CANoe - and the winsock required for establishing localhost connections on Windows based PCs

      1.2. Dependencies for the test setup and how they are handled,

      1.3 Usage of mocks or stubs ?
      '''
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)


      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Wait DelayTime (7s / Delay_Timer)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=7, testerPresent=False), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Default_Locked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='01',
            f_diagSessionPolled            ='01',
            f_diagSecLvlPolled             ='00',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
         ), msg=test_step
      )

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Diagnostic_session_programming'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x02), msg=test_step)

      test_step = 'Wait DelayTime (1s / Delay_Timer)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Programming_Locked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='00', # kActive
            f_activityStatusFromCallback_1 ='00', # kActive
            f_diagSessionPolled            ='02', # kProgrammingSession
            f_diagSessionFromCallback_1    ='02', # kProgrammingSession
         ), msg=test_step
      )

      test_step = 'UnlockSecurityLevel'
      key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
      self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x02, keyValue=key), msg=test_step)

      test_step = 'Wait DelayTime (1s / Delay_Timer)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Programming_Unlocked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='00',
            f_activityStatusFromCallback_1 ='00',
            f_diagSessionPolled            ='02',
            f_diagSessionFromCallback_1    ='02',
            f_diagSecLvlPolled             ='02',
            f_diagSecLvlFromCallback_1     ='02',
         ), msg=test_step
      )

      test_step = 'Diagnostic_session_extended'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

      test_step = 'Wait DelayTime (1s / Delay_Timer)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Extended_Locked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='00',
            f_activityStatusFromCallback_1 ='00',
            f_diagSessionPolled            ='03',
            f_diagSessionFromCallback_1    ='03',
            f_diagSessionFromCallback_2    ='02',
            f_diagSecLvlPolled             ='00',
            f_diagSecLvlFromCallback_1     ='00',
            f_diagSecLvlFromCallback_2     ='02',
         ), msg=test_step
      )

      test_step = 'UnlockSecurityLevel'
      key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
      self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

      test_step = 'Wait DelayTime (1s / Delay_Timer)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Extended_Unlocked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='00',
            f_activityStatusFromCallback_1 ='00',
            f_diagSessionPolled            ='03',
            f_diagSessionFromCallback_1    ='03',
            f_diagSessionFromCallback_2    ='02',
            f_diagSecLvlPolled             ='01',
            f_diagSecLvlFromCallback_1     ='01',
            f_diagSecLvlFromCallback_2     ='00',
            f_diagSecLvlFromCallback_3     ='02',
         ), msg=test_step
      )

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Wait DelayTime (7s / Delay_Timer) w/o TP'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=7, testerPresent=False), msg=test_step)

      test_step = 'Check_Conversation_Data_Active_Default_Locked'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityStatusPolled         ='01',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_diagSessionPolled            ='01',
            f_diagSessionFromCallback_1    ='01',
            f_diagSessionFromCallback_2    ='03',
            f_diagSessionFromCallback_3    ='02',
            f_diagSecLvlPolled             ='00',
            f_diagSecLvlFromCallback_1     ='00',
            f_diagSecLvlFromCallback_2     ='01',
            f_diagSecLvlFromCallback_3     ='00',
         ), msg=test_step
      )

      test_step = 'Get shortName for "Default Session" by triggering a call to GetDiagnosticSessionShortName()'
      self.assertTrue(utils.VRTE_GetDiagnosticSessionShortName(self.netConfig, "Default"))

   ## DefaultSession (a)
   #
   # Having responses
   #
   # - Send DSC with DefaultSession
   # - Send 2x physical TesterPresent without SuppressBit
   #
   # - Expectation:
   #   With every request the Activity Status is set and with every response the Activity Status is reset.
   @MissingTestDesign()
   @tests('SWS_DM_00841', 'SWS_DM_00844', 'SWS_DM_00843')
   def test_DefaultSession_a(self):
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='01',
            f_inactivityCounter            ='01',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00'
         ), msg=test_step
      )

      test_step = 'Tester_present'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='02',
            f_inactivityCounter            ='02',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_activityStatusFromCallback_3 ='01',
         ), msg=test_step
      )

      test_step = 'Tester_present'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='03',
            f_inactivityCounter            ='03',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_activityStatusFromCallback_3 ='01',
         ), msg=test_step
      )



   ## DefaultSession (b)
   #
   # Having suppression of positive response
   #
   # - Send DSC with DefaultSession and SuppressBit set
   # - Send 2x physical TesterPresent without SuppressBit
   #
   # - Expectation:
   #   With every request the Activity Status is set and with every response (also the suppressed one) the Activity Status is reset.
   @MissingTestDesign()
   @tests('SWS_DM_00841', 'SWS_DM_00844', 'SWS_DM_00843')
   def test_DefaultSession_b(self):
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x81, f_ResponseExpected=False), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='01',
            f_inactivityCounter            ='01',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00'
         ), msg=test_step
      )

      test_step = 'Tester_present_positive_resp- Functionally-addressed with SPR bit set'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ResponseExpected=False), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='02',
            f_inactivityCounter            ='02',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_activityStatusFromCallback_3 ='01',
         ), msg=test_step
      )

      test_step = 'Tester_present_positive_resp- Functionally-addressed with SPR bit set'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ResponseExpected=False), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      #self.assertTrue(utils.VRTE_CheckConversationStatus(f_expectedResponseRegEx='.. .. .. .. .. .. 03 03'), msg=test_step)
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='03',
            f_inactivityCounter            ='03',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_activityStatusFromCallback_3 ='01',
         ), msg=test_step
      )

   ## DefaultSession (c)
   #
   # Having suppression of negative response
   #
   # - Send functional addressed DSC with a subfunction, which is not configured
   # - Send 2x physical TesterPresent without SuppressBit
   #
   # - Expectation:
   #   With every request the Activity Status is set and with every response (also the suppressed one) the Activity Status is reset.
   @MissingTestDesign()
   @tests('SWS_DM_00841', 'SWS_DM_00844', 'SWS_DM_00843')
   def test_DefaultSession_c(self):
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Sleep for 3s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Send functional addressed DSC with a subfunction, which is not configured'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x09, f_ExpectedResponseString='7F 10 12'), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='01',
            f_inactivityCounter            ='01',
         ), msg=test_step
      )

      test_step = 'Send physical TesterPresent without SuppressBit'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='02',
            f_inactivityCounter            ='02',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00'
         ), msg=test_step
      )

      test_step = 'Send physical TesterPresent without SuppressBit'
      self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      # expect 2 x Activate and 2 x Deactivate
      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='03',
            f_inactivityCounter            ='03',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_activityStatusFromCallback_3 ='01',
         ), msg=test_step
      )

   ## NonDefaultSession (a)
   #
   # Finish a non-default session with S3Server timeout
   #
   # - Send DSC with NonDefaultSession
   # - Request e.g. RDBI
   # - Wait 5 sec
   #
   # - Expectation:
   #   With the S3Server timeout the session falls back into DefaultSession.
   #   The Activity Status is set with the change into Non-DefaultSession and reset with the change back to DefaultSession.
   @MissingTestDesign()
   @tests('SWS_DM_00843')
   def test_NonDefaultSession_a(self):
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Send DSC with NonDefaultSession (ExtendedSession)'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

      test_step = 'Request (RDBI F1 93)'
      self.assertTrue(
         utils.VRTE_ReadDataByIdentifier_ResponseCheck(
             self.dc,
             furtherDataIdentifier=0,
             expectedResponseOrNRC='>',
             isPositiveResponse=1,
             dataIdentifier='F1 93',
             hasInteractionWithApp=0,
         ),
         msg=test_step
      )

      test_step = 'Sleep for 6s without TP'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False), msg=test_step)

      # expect 1 x Activate and 1 x Deactivate
      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='01',
            f_inactivityCounter            ='01',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_diagSessionFromCallback_1    ='01',
            f_diagSessionFromCallback_2    ='03',
         ), msg=test_step
      )

   ## NonDefaultSession (b)
   #
   # Finish a non-default session with DSC DefaultSession command
   #
   # - Send DSC with NonDefaultSession
   # - Request e.g. RDBI
   # - Send DSC with DefaultSession
   #
   # - Expectation:
   #   The Activity Status is set with the change into Non-DefaultSession and reset with the change back to DefaultSession.
   @MissingTestDesign()
   @tests('SWS_DM_00843')
   def test_NonDefaultSession_b(self):
      test_step = 'Setup default'
      self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

      test_step = 'Diagnostic_session_default'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Sleep for 3s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False), msg=test_step)

      test_step = 'Reset Activity Counter'
      self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

      test_step = 'Reset Ringbuffers'
      self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

      test_step = 'Send DSC with NonDefaultSession (ExtendedSession)'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

      test_step = 'Request (RDBI F1 93)'
      self.assertTrue(
         utils.VRTE_ReadDataByIdentifier_ResponseCheck(
             self.dc,
             furtherDataIdentifier=0,
             expectedResponseOrNRC='>',
             isPositiveResponse=1,
             dataIdentifier='F1 93',
             hasInteractionWithApp=0,
         ),
         msg=test_step
      )

      test_step = 'Send DSC with DefaultSession'
      self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

      test_step = 'Sleep for 1s without TP (let the TestApp time to recognize the ActivityStatus)'
      self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

      test_step = 'CheckConversationStatus'
      self.assertTrue(
         utils.VRTE_CheckConversationStatus(
            f_netConfig                    =self.netConfig,
            f_activityCounter              ='01',
            f_inactivityCounter            ='01',
            f_activityStatusFromCallback_1 ='01',
            f_activityStatusFromCallback_2 ='00',
            f_diagSessionFromCallback_1    ='01',
            f_diagSessionFromCallback_2    ='03',
         ), msg=test_step
      )

if __name__ == '__main__':
   unittest.main()
