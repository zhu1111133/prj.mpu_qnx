# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
MultiClient
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
import time
import pytest
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.udstest import tests
from parallelClientsUtils import *

class MultiClient_Basic(ParallelClients_Utils):
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test if an incomming lower priority request is refused when the assigned diagnostic conversation is in non-default session. To check if the incomming request is refused, its ensured that the assigned diagnostic sesssion is still in non-default session and security access remains unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in extended session
        While 1st tester is keeping extended session, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
    
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00431')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an incoming higher priority request for default session superseeds the a non-default session and locks security access.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is keeping programing session, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1, securityUnlock=False)

        test_step = 'Wait_for_1s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )
    
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test proves the diagnostic session cannot be superseeded by a lower priority request. This is achieved by starting a higher priority programming session and the refusal of a lower priority default session request. As result the programming session shall still be active and the security access remains unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in programming session
        While 1st tester is in external processing, start thread for 2nd tester udsTester2_p1 with lower priority as 1st tester in default session
        Check if session is pogramming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
    
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00482', 'SWS_DM_00277', 'SWS_DM_00847', 'SWS_DM_00431', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified with non-default session active and locked security access.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default and security is locked
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )
    
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_nonDefault_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active non-default session cannot be superseeded by the diagnostic request with same priority. Additionally security access stays unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in programming session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is programming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sidbe', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s (let the first tester start executing its task: unlock security level, send request for sid 0xBE)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )
    
    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00429', 'SWS_DM_00482', 'SWS_DM_00278', 'SWS_DM_00431')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        In this test case a lower priority request to programming session is responded with NRC 0x21 (provocated by test app) while the higher priority request to default session is accepted. Additionally security access stays locked all the time.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sidbe', RESPONSE_NEGATIVE, result1, securityUnlock=False)

        test_step = 'Wait_for_1s (let the first tester start executing its task: unlock security level, send request for sid 0xBE)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_Default_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a second tester with same priority cannot connect to the same diagnostic session at the same time. This is verified by checking the values of respective callbacks.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in default session
        While 1st tester is in external processing, start thread for 2nd tester udsTester3_p0 with same priority as 1st tester in default session
        Check if session is default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s (let the first tester start executing its task: send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430', 'SWS_DM_00482', 'SWS_DM_00277', 'SWS_DM_00431')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_Default_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures the NRC 0x21 when the application delays the response to the lower priority request and accepts the higher priority request to default session.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default and activity/inactivity counters are the expected ones

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
            f_activityCounter           == 0x02,
            f_inactivityCounter         == 0x02
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_1s (let the first tester start executing its task: send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
                f_activityCounter           = '02',
                f_inactivityCounter         = '02',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_Default_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures a lower priority request cannot superseed an active higher priority conversation.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in default session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester2_p1 with lower priority as 1st tester in default session
        Check if session is Default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sidbe', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_1s (let the first tester start executing its task: send request for sid 0xBE)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00049', 'SWS_DM_00427', 'SWS_DM_00428', 'SWS_DM_00430', 'SWS_DM_00482', 'SWS_DM_00278', 'SWS_DM_00431')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_Default_InternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active delay of the application results in NRC 0x21 to the lower priority request and the higher priority request is accepted.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        While 1st tester is in internal processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sidbe', RESPONSE_NEGATIVE, result1)

        test_step = 'Wait_for_1s (let the first tester start executing its task: send request for sid 0xBE)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_ReceiveTP_SameSA_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test sets up two connections of higher priority to default and extended session. Active session is extended and security access is unlocked. After waiting for timeout on server side (S3server) active session is default and security access is locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester1_p0 with higher priority in extended session
        While 1st tester is keeping extended session, start thread for same tester
        Check if session is extended and security is unlocked (1)
        After S3Timer is terminated, check if session is default and security is locked (2)

        Verification
        ~~~~~~~~~~~~

        1. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        2. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, securityUnlock=False)

        test_step = 'Wait_for_1s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_same_tester_with_TesterPresent'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False), msg=test_step)

        # extended->default
        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00126')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_ReceiveTP_OtherSA_nonDefault_SessionExist(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active extended session with lower priority can be superseded by a request of higher priority.
        Nevertheless, when sending tester present messages via the lower priority thread, this thread is active again and the server
        is in extended session with security access unlocked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session.
        While 1st tester is keeping extended session, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session.
        After sending tester present messages for the first thread, check if session is extended and security is unlocked.

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, securityUnlock=False)

        test_step = 'Wait for 1s with TP (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority_with_TesterPresent'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00126')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_ReceiveTP_OtherSA_nonDefault_SessionExist_TimeoutS3Server(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that an active extended session with lower priority can be superseded by a request of higher priority.
        Because there are no tester present or other messages provided for the lower priority thread, the server
        changes its session back to default and the security access shall be locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session.
        While 1st tester is keeping extended session, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session.
        Check if session is default and security is locked, because within several seconds there are no tester present messages provided for the lower priority thread.

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, securityUnlock=False)

        test_step = 'Wait for 4s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=4, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority_with_TesterPresent'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00126')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_ReceiveTP_OtherSA_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a request for default session with higher priority is ignored without response supression when active session is extended and of lower priority.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'tp', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00277')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_RBDIMulti_Cancel_nonDefault_ExternalProcessing(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a lower priority extended session can be superseeded by a higher priority request for default session. Additionally the security access shall be locked.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default, security is locked and activity/inactivity counters are the expected ones

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
            f_activityCounter          == 0x02
            f_inactivityCounter        == 0x02
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid22Multi', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
                f_activityCounter           = '02',
                f_inactivityCounter         = '02',
            ), msg=test_step
        )

    @tests('SWS_DM_00421')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_PositiveResponse_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test enures the diagnostic session has changed to extended and SID 0x22 (RDBI) can be executed.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session and issue SID22
        Check SID22_Response (1)
        Check if session is extended

        Verification
        ~~~~~~~~~~~~

        1. Result of VRTE_ReadDataByIdentifier_ResponseCheck() returns positive response
        2. Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Diagnostic_session_non_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03), msg=test_step)

        expectedResponse = self.getExpectedResponse('sid22', RESPONSE_POSITIVE)

        test_step = 'SID22_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC=expectedResponse,
                isPositiveResponse=RESPONSE_POSITIVE,
                dataIdentifier='F1 91',
                hasInteractionWithApp=0,
                f_suppressPosResp=False,
            ),
            msg=test_step
        )

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383', 'SWS_DM_00421')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_P2Timeout_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure NRC 0x10 is sent after timeout

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Unlock security access to level 0x01
        Setup timeout for response
        Verify General Reject After Timeout

        Verification
        ~~~~~~~~~~~~

        NRC 0x10 (general reject) is received
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClientTimeout.json")), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc2_p1, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (5.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (5000 - 500) = 139500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataMultiClientTimeout.json")),
            msg=test_step
        )

        test_step = 'General Reject After Timeout'
        now = time.time()
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=0,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        later = time.time()
        # the time which has already passed
        difference = int(later - now)

        if (difference < 140):
            sleepTime = 140 - difference
            test_step = "We will wait for MAX 140s to give the Test Application time for complete request"
            self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, sleepTime, testerPresent=False), msg=test_step)

    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383', 'SWS_DM_00421')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_S3Timeout_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure session resets to default session after timeout

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Change diagnostic session to extended
        Request (RDBI F1 93)
        Sleep for 8s, waiting for S3Timer is terminated
        Check if session is default

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
        '''
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x01), msg=test_step)

        test_step = 'Sleep for 3s without TP (let the TestApp time to recognize the ActivityStatus)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=3, testerPresent=False), msg=test_step)

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Reset Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Send DSC with NonDefaultSession (ExtendedSession)'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03), msg=test_step)

        test_step = 'Request (RDBI F1 93)'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 93',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1    = '01',
                f_diagSessionFromCallback_2    = '03',
                f_diagSessionFromCallback_3    = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00421')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_S3KeepAlive_with_AdditionalTester(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        1. Ensure session stays non-default as long as TP messages are sent
        2. Ensure timeout for non-default session and return to default session after expiration

        Procedure
        ~~~~~~~~~

        Change diagnostic session to extended and unlock security level 0x01
        Check if session is Extended and security is unlocked
        Request (RDBI F1 93)
        Send TP message every second
        Check if session is still Extended and security is unlocked
        Wait for 3s without TP
        Check if session is Default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x03
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x01
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversations()

        test_step = 'Reset Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Diagnostic session extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc2_p1, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc2_p1, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Request (RDBI F1 93)'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc2_p1,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 93',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc2_p1, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Check if session is still Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '03',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '01',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_Default_ExternalProcessing_ReadDataByIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for ReadDataByIdentifier.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is keeped default.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled = '01'
            f_diagSessionFromCallback_1 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )
 
    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_StartRoutine(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for StartRoutine of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x31)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_StopRoutine(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for StopRoutine of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31StopNotStarted', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x31)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = 'ee',
                f_SetNotifierCalled_2 = 'ee',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = 'ee',
                f_SetNotifierCalled_2 = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_RoutineControl_RequestResult(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for RequestResult of RoutineControl.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31RequestResult', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '00',
                f_SetNotifierCalled_2 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '01',
                f_SetNotifierCalled_2 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_WriteDataByIdentifier(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for WriteDataByIdentifier.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session and security are updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended, security is unlocked and activity/inactivity counters are the expected ones
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0x00
            f_diagSecLvlFromCallback_3 == 0x01
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_activityCounter == 0x02
            f_inactivityCounter == 0x02
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid2e', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid2e', RESPONSE_POSITIVE, result2, securityUnlock=False)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended and security is Unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = '00',
                f_diagSecLvlFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (S3 Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if activity status was set right'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_activityCounter           = '02',
                f_inactivityCounter         = '02',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_CommunicationControl(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for CommunicationControl. (GenericService)
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid28', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x28)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid28', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_SecurityAccess_GetSeed(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for GetSeed of SecurityAccess.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session is reset to default and change to extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27GetSeed', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x27)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27GetSeed', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_SecurityAccess_CompareKey(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for CompareKey of SecurityAccess.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as tester udsTester2_p1 in extended session
        Check if session is reset to default and change to extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_2 == 0x01
            f_SetNotifierCalled_2 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27CompareKey', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x27)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '00',
                f_SetNotifierCalled_2 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid27CompareKey', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_2  = '01',
                f_SetNotifierCalled_2 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_Hard(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(Hard reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid11Hard', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x11)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_KeyOffOn(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(KeyOffOn reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended and security level transition as Unlocked(0x01) -> Locked(0x00) -> Unlocked(0x01)
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0x00
            f_diagSecLvlFromCallback_3 == 0x01
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_3 == 0x01
            f_SetNotifierCalled_3 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED, 'sid11KeyOffOn', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x11)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '00',
                f_SetNotifierCalled_3 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result2, securityUnlock=False)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended and security level is 0x01'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = '00',
                f_diagSecLvlFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_3  = '01',
                f_SetNotifierCalled_3 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00577', 'SWS_DM_00984', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_EcuReset_Soft(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for EcuReset(Soft reset).
        1. This test ensures that a higher priority request can supersede a lower priority request. This is verified that session is updated.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in extended session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in extended session
        Check if session transition as (dc2)Extended -> (dc1)Default -> (dc1)Extended
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0x01
            f_diagSessionFromCallback_3 == 0x03
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid11Soft', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x11)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED_NO_SECURITY_UNLOCK, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is (dc2)Extended -> (dc1)Default -> (dc1)Extended'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = '01',
                f_diagSessionFromCallback_3 = '03',
            ), msg=test_step
        )

        test_step = 'Wait_for_2s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if dc2 Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00277', 'SWS_DM_00614', 'SWS_DM_00615')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_Default_ExternalProcessing_ReadByDataElement(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test is for ReadByDataElement.
        1. This test ensures that a higher priority request can superseed a lower priority request. This is verified that session is keeped default.
        2. This test ensures that the application is called and the f_IsCanceledStatus and f_SetNotifierCalled are updated when canceling a low priority request.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in default session
        Check if IsCanceled is false and notification registered with SetNotifier is not called
        Start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is default
        Check if IsCanceled is true and notification registered with SetNotifier is called

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionPolled == 0x01
            f_diagSessionFromCallback_1 == 0xee
        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''
        self.initConversations()

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_F1AA.json")), msg=test_step)

        test_step = 'Start_thread_for_1st_tester_with_lower priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22Element', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_2s (let the first tester start executing its task: send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to false'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '00',
                f_SetNotifierCalled_1 = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22Element', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionPolled         = '01',
                f_diagSessionFromCallback_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (let the TestApp time to recognize the cancellation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

class MultiClient_ResponseOnSecondDeclineRequest(ParallelClients_Utils):
    def setUp(self):
        '''
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having responseOnSecondDeclineRequest value configured to FALSE as this testcase tests the behaviour of DM in case of responseOnSecondDeclineRequest set to FALSE.
        '''
        super().setUp()
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ResponseOnSecondDeclineRequest/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        test_step = "Reconnect the DoIP connections"
        self.assertTrue(self.dc2_p1.connect(), msg=test_step)
        self.assertTrue(self.dc3_p0.connect(), msg=test_step)

    def tearDown(self):
        '''
        Restore the Original configuration aradiagd__prp_class1_SWCL_flatcfg.bin file for further tests and initiate a Reset to load the Actual Configuration.
        '''
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (ResponseOnSecondDeclineRequestFalse) with original Configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        super().tearDown()
    
    @tests('SWS_DM_00290')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_nonDefault_ExternalProcessing_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test case for NRC 21 is not responding when the request is refused

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with higher priority in extended session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with lower priority as 1st tester in default session
        Check if session is extended and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x03
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x01
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NONE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '03',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '01',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00290')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Cancel_nonDefault_ExternalProcessing_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures NRC 21 is not responding when the request is canceled

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with lower priority in programming session
        While 1st tester is in external processing, start thread for 2nd tester udsTester1_p0 with higher priority as 1st tester in default session
        Check if session is Default and security is locked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x01
            f_diagSessionFromCallback_2 == 0x02
            f_diagSessionFromCallback_3 == 0xee
            f_diagSecLvlFromCallback_1 == 0x00
            f_diagSecLvlFromCallback_2 == 0x02
            f_diagSecLvlFromCallback_3 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING, 'sid22', RESPONSE_PENDING, result1, DELAY_RESPONSE, securityUnlock=False)

        test_step = 'Wait_for_2s (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '01',
                f_diagSessionFromCallback_2 = '02',
                f_diagSessionFromCallback_3 = 'ee',
                f_diagSecLvlFromCallback_1  = '00',
                f_diagSecLvlFromCallback_2  = '02',
                f_diagSecLvlFromCallback_3  = 'ee',
            ), msg=test_step
        )

    @tests('SWS_DM_00290')
    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    def test_MultiClient_Refuse_nonDefault_SessionExist_with_responseOnSecondDeclinedRequest_FALSE(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test case for refusing before response transmission

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester udsTester2_p1 with higher priority in programming session
        While 1st tester is keeping programing session, start thread for 2nd tester udsTester1_p0 with lower priority as 1st tester in default session
        Check if session is programming and security is unlocked

        Verification
        ~~~~~~~~~~~~

        Result of VRTE_CheckConversationStatus() match expected values:
            f_diagSessionFromCallback_1 == 0x02
            f_diagSessionFromCallback_2 == 0xee
            f_diagSecLvlFromCallback_1 == 0x02
            f_diagSecLvlFromCallback_2 == 0xee
        '''
        self.initConversations()

        test_step = 'Start_thread_for_1st_tester_with_higher_priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_PROGRAMMING, 'sid22', RESPONSE_POSITIVE, result1, securityUnlock=False)

        test_step = 'Wait for 1s with TP (let the first tester start executing its task: unlock security level, send request for sid 0x22)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NONE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        # Wait for TestApp getting the Conversation status
        # testerPresent=True: sustain the current session for verification
        test_step = 'Wait for 1s with TP (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=True), msg=test_step)

        test_step = 'Check if session is Programming and security is unlocked'
        self.assertTrue(
            self.checkConversationStatusWithRetry(
                f_diagSessionFromCallback_1 = '02',
                f_diagSessionFromCallback_2 = 'ee',
                f_diagSecLvlFromCallback_1  = '02',
                f_diagSecLvlFromCallback_2  = 'ee',
            ), msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
