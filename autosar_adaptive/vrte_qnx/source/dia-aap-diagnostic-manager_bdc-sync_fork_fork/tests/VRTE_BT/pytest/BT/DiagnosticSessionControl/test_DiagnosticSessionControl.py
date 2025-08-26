# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
DiagnosticSessionControl
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file
# => if you move the lib folder in relation to the test scripts you need to change the
# following lines in order for the standalone test execution to still work.

import unittest
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import lib.utils as utils
from lib.udstest import UdsTestCase, tests, MissingTestDesign

class DiagnosticSessionControl(UdsTestCase):

    @tests('SWS_DM_00226')
    def test_diagnostic_session_change(self):
        '''
            Test Design
            -----------

            Goal
            ~~~~

            Validate that DM can change between Session 01, 02, 03 and from 01->01, 02->02, 03->03.
            Checks also if the ConversationStatus recognizes the change of the session.

            Procedure
            ~~~~~~~~~

            Send DSC requests in different alternatives.

            Verification
            ~~~~~~~~~~~~

            Verify that the DM sends a positive answer.
            Verify that the TestApp receives the correct session change.
        '''
        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Diagnostic_Session_Control_Default'
        self.assertTrue(
            # Positive response expected
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='01',
            ), msg=test_step
        )

        test_step = 'Diagnostic_Session_Control_Default'
        self.assertTrue(
            # Positive response expected
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='01',
                f_diagSessionFromCallback_2    ='01',
            ), msg=test_step
        )

        test_step = 'Diagnostic_Session_Control_Programming'
        self.assertTrue(
            # Positive response expected
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='02',
            ), msg=test_step
        )

        test_step = 'Diagnostic_Session_Control_Programming'
        self.assertTrue(
            # Positive response expected
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='02',
                f_diagSessionFromCallback_2    ='02',
            ), msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='03',
            ), msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='03',
                f_diagSessionFromCallback_2    ='03',
            ), msg=test_step
        )

        test_step = 'Diagnostic_Session_Control_Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='01',
            ), msg=test_step
        )

        test_step = 'Diagnostic_Session_Control_Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Wait_for_1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check_Conversation_Status'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                    = self.netConfig,
                f_diagSessionFromCallback_1    ='01',
                f_diagSessionFromCallback_2    ='01',
            ), msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00227')
    def test_Diagnostic_session_change_SubFuncNotSupported(self):
        test_step = 'Diagnostic_Session_Control_NRC_0x12_UnsupportedSubFunc_0x22'
        self.assertTrue(
            utils.VRTE_DiagnosticSession_ResponseCheck(self.dc, session=0x22, expectedResponseString ='7F 10 12'), # NRC 0x12 expected, unsupported subfunc
            msg=test_step
        )

    @tests('SWS_DM_00227')
    def test_Diagnostic_session_change_minimumLengthCheckFailed(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DM request returns an NRC if the minimum length criterion of the DSC request is not fulfilled.
        Minimum length of the request is 2 bytes ( 1 byte SID + 1 byte subfunction id).


        Procedure
        ~~~~~~~~~

        Send DSC request with no subfunction id.

        Verification
        ~~~~~~~~~~~~

        Verify that the DM sends NRC 0x13 (incorrectMessageOrLengthFormat).
        '''

        test_step = 'Send DSC request'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(self.dc, serviceIdentifier='10' , dataRecord= '',  expectedResponseOrNRC ='13', isPositiveResponse=0), # NRC 0x13 expected, incorrect minimum length (= 2 bytes SID + Session Id)
            msg=test_step
        )

    @tests('SWS_DM_00227')
    def test_Diagnostic_session_change_SubFuncNotSupported_withIncorrectLength(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DM request returns an NRC if the subfunction is not supported and the request does not fulfill the maximum length criteria.
        Maximum length of the request is 2 bytes ( 1 byte SID + 1 byte subfunction id).


        Procedure
        ~~~~~~~~~

        Send DSC request with a subfunction not configured in DEXT and an additional byte (10 80 20).

        Verification
        ~~~~~~~~~~~~

        Verify that the DM sends NRC 0x12 (subFunctionNotSupported) according to "General server response behaviour for request messages with SubFunction parameter" as specified in ISO 14229:1-2020.
        '''

        test_step = 'Send DSC request'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(self.dc, serviceIdentifier='10', dataRecord= '80 20', expectedResponseOrNRC ='12',  isPositiveResponse=0), # NRC 0x12 expected, unsupported subfunction
            msg=test_step
        )

    @tests('SWS_DM_00227')
    def test_Diagnostic_session_change_maximumLengthCheckFailed(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DM request returns an NRC if the subfunction is supported but the request doesn't fulfill the criterion of maximum length
        Maximum length of the request is 2 bytes ( 1 byte SID + 1 byte subfunction id).


        Procedure
        ~~~~~~~~~

        Send DSC request with a subfunction configured in DEXT and an additional byte (10 03 20).

        Verification
        ~~~~~~~~~~~~

        Verify that the DM sends NRC 0x13 (incorrectMessageOrLengthFormat) according to "Supported negative response codes" of the "DiagnosticSessionControl service" as specified in ISO 14229:1-2020.
        '''
        test_step = 'Send DSC request'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(self.dc, serviceIdentifier='10', dataRecord= '03 20', expectedResponseOrNRC ='13',  isPositiveResponse=0), # NRC 0x13 expected, incorrect length
            msg=test_step
        )
if __name__ == '__main__':
    unittest.main()
