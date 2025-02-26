# @copyright 2023-2024 ETAS GmbH. All rights reserved.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import pytest
import lib.utils as utils
from lib.udstest import tests, TEST_RESULT_PATH, _initial_file_time_stamp
from parallelClientsUtils import *
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

class ParallelConversations_Basic(ParallelClients_Utils):

    @classmethod
    def setUpClass(cls):
        '''
        Initialize and prepare tester instances
        '''
        super().setUpClass()

        test_step = 'Replace the original configuration file with the one required by ParallelConversations'
        tmp_ssh_client = cls().ssh_client
        tmp_dc = utils.createDoipClient(cls().netConfig.ipAddress, cls().netConfig.doipPort, cls().tester_logical_address, TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(cls().id())), port_tls=cls.netConfig.doip_port_tls)

        test_step = 'Replace RbdiagUdsservicesTestApp_Process flatcfg with custom maxTester>1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/RbdiagUdsservicesTestApp_Process/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        cls().assertEqual(exit_status, 0 , msg=test_step)

        test_step = 'Replace ucm_aap_pkgmanager flatcfg with custom maxTester>1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/ucm_aap_pkgmanager/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restore original DM flatcfg bin'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Replace comclient RbdiagUdsservicesTestApp_Process flatcfg with custom maxTester>1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/RbdiagUdsservicesTestApp_Process/comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        cls().assertEqual(exit_status, 0 , msg=test_step)

        test_step = 'Replace comclient ucm_aap_pkgmanager flatcfg with custom maxTester>1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/ucm_aap_pkgmanager/comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restore original comclient DM flatcfg bin'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/comclient_rb_dm__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/comclient_rb_dm__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restart Uds service test app and the daemon'
        cls().assertTrue(utils.restartUdsServiceTestAppAndDaemon(tmp_ssh_client, tmp_dc), msg=test_step)

        tmp_dc.close()

    @classmethod
    def tearDownClass(cls):
        test_step = 'Restore the original configuration to not affect other further tests'
        tmp_ssh_client = cls().ssh_client
        tmp_dc = utils.createDoipClient(cls().netConfig.ipAddress, cls().netConfig.doipPort, cls().tester_logical_address, TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(cls().id())), port_tls=cls.netConfig.doip_port_tls)

        test_step = 'Replace RbdiagUdsservicesTestApp_Process with default maxTester==1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/RbdiagUdsservicesTestApp_Process/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Replace ucm_aap_pkgmanager with default maxTester==1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/ucm_aap_pkgmanager/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restore DM FlatCfg'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Replace comclient RbdiagUdsservicesTestApp_Process with default maxTester==1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/RbdiagUdsservicesTestApp_Process/comclient_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Replace comclient ucm_aap_pkgmanager with default maxTester==1'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/ucm_aap_pkgmanager/comclient_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restore comclient DM FlatCfg'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/comclient_rb_dm__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/comclient_rb_dm__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restart Uds service test app and the daemon'
        cls().assertTrue(utils.restartUdsServiceTestAppAndDaemon(tmp_ssh_client, tmp_dc), msg=test_step)

        tmp_ssh_client.close()
        tmp_dc.close()

        super().tearDownClass()

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00425', 'SWS_DM_00840')

    def test_refuse_request_with_lower_priority(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that if the maximum number of parallel conversations is reached, higher priority requests cannot be superseded by an incoming lower one.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with the highest priority in default session.
        While 1st tester is in processing, start thread for 2nd tester with the same priority as 1st tester in default session.
        While 1st and 2nd tester are processing, start thread for 3rd tester with lower priority in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester to be positive.
        Verify the response for the 3rd tester is negative.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_highest_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid31Start_F002', RESPONSE_POSITIVE, result2)

        test_step = 'Wait_for_0.1s'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_3rd_tester_with_lower_priority.'
        result3 = ['']
        th3 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid27GetSeed', RESPONSE_NEGATIVE, result3)

        th1.join()
        th2.join()
        th3.join()

        self.checkThreadResult(result1, result2, result3)

        test_step = 'Check the conversation used by 1st tester'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

        test_step = 'Check the conversation used by 2nd tester'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00425', 'SWS_DM_00840')
    def test_assign_tester_after_one_processing_request_is_finished(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that if the maximum number of parallel conversations is reached and then one of the requests finishes processing, another tester can be assigned.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with the highest priority in default session.
        While 1st tester is in processing, start thread for 2nd tester with the same priority as 1st tester in default session.
        Wait for 1st thread to finish.
        While 2nd tester is processing, start thread for 3rd tester with lower priority in default session.


        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st, 2nd and 3rd tester to be positive.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_highest_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_same_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid29_verifyCertUni', RESPONSE_POSITIVE, result2)

        th1.join()

        self.checkThreadResult(result1)

        test_step = 'Start_thread_for_3rd_tester_with_lower_priority.'
        result3 = ['']
        th3 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid31Start_F002', RESPONSE_POSITIVE, result3)

        th2.join()
        th3.join()

        self.checkThreadResult(result2, result3)

        test_step = 'Check the conversation used by 1st tester'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_activityStatusFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Check the conversation used by 2nd tester'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00425', 'SWS_DM_00840')
    def test_cancel_request_with_lower_priority(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that if the maximum number of parallel conversations is reached, the lowest priority request is superseded by incoming request with higher priority.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with the lowest priority in default session.
        While 1st tester is in processing, start thread for 2nd tester with higher priority in default session.
        While 1st and 2nd tester are processing, start thread for 3rd tester with same priority as 2nd in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 2nd and 3rd tester to be positive.
        Verify the response for the 1st tester is negative.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_lowest_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        test_step = 'Wait_for_0.1s'
        self.assertTrue(utils.VRTE_SleepFor(self.dc3_p0, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_3rd_tester_with_same_priority_as_2nd.'
        result3 = ['']
        th3 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_proofOfOwnership', RESPONSE_POSITIVE, result3)

        th1.join()
        th2.join()
        th3.join()

        self.checkThreadResult(result1, result2, result3)

        test_step = 'Check if the conversation used by 1st and 3rd testers is inactive'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_activityStatusFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Check if the conversation used by 2nd tester is inactive'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00843', 'SWS_DM_00425', 'SWS_DM_00840')
    def test_ParallelClients_NonDefault_Cancels_All_Default_Conversations(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that all active Default conversations are cancelled when a high-prio tester switches to a non-default session.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with the lowest priority in default session.
        While 1st tester is in processing, start thread for 2nd tester with higher priority who wants to switch to extended session.
        While 1st and 2nd tester are processing, start thread for 3rd tester with same priority as 2nd (high-prio) in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st tester to be negative because it gets replaced by the 3rd one which has a higher priority.
        Verify the response for 2nd tester to be positive because it gets the priority. Check if session is extended and security is un-locked.
        Verify the response for 3rd tester to be negative because it gets cancelled when the 2nd tester switches to extended session.
        Check if service instance fields are reset on end of the conversations.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_lower_priority'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid31Start', RESPONSE_POSITIVE, result2)

        test_step = 'Wait_for_0.1s (let the second tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc3_p0, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_3rd_tester_with_same_priority.'
        result3 = ['']
        th3 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result3)

        th1.join()
        th2.join()
        th3.join()

        self.checkThreadResult(result1, result2, result3)

        test_step = 'Check if session is Extended and the conversation of 2nd tester is active'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '02',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '00',
                f_diagSessionPolled             = '03',
                f_diagSecLvlPolled              = '01',
                f_activityCounter               = '01',
                f_inactivityCounter             = '00',
                f_activityStatusFromCallback_1  = '00',
            ), msg=test_step
        )

        test_step = 'Check if the conversation used by 1st and 3rd testers is inactive'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '01',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_activityStatusFromCallback_3  = '01',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (S3 timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and the conversation of 2nd tester is now inactive'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '02',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00046', 'SWS_DM_00047', 'SWS_DM_00841', 'SWS_DM_00844', 'SWS_DM_00843', 'SWS_DM_00840')
    def test_ParallelClients_HighPrio_Cancels_LowPrio_Then_Processed_Sequentially(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a low prio conversation is replaced by a high prio one that is requesting a NonDefault session and
        the existing conversations/requests are sequentially processed.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester in Default session with the higher priority.
        While 1st tester is in processing, start thread for 2nd tester in Default session with lower priority.
        While 1st and 2nd tester are processing, start thread for 3rd tester with same priority as 1st (high-prio) in extended session.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st tester to be positive because it has a high priority.
        Verify the response for 2nd tester to be negative because it gets replaced by the 3rd one which has a higher priority.
        Verify the response for 3rd tester to be positive because it has a high priority and it is processed after the 1st tester gets its response.
        Check if service instance fields are reset on end of the conversations.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Check_the_conversationIdentifier_for_1st_tester'
        self.assertTrue(
            utils.VRTE_CheckConversationIdentifier(
                f_netConfig                     = self.netConfig,
                f_conversationId                ='01',
                f_protocolKindPolled            ='UDS',
                f_serverAddressPolled           ='0x747',
                f_sourceAddressPolled           ='0x767'
            ), msg=test_step
        )

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_NEGATIVE, result2)

        test_step = 'Wait_for_0.1s (let the second tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Check_the_conversationIdentifier_for_2nd_tester'
        self.assertTrue(
            utils.VRTE_CheckConversationIdentifier(
                f_netConfig                     = self.netConfig,
                f_conversationId                ='02',
                f_protocolKindPolled            ='UDS',
                f_serverAddressPolled           ='0x747',
                f_sourceAddressPolled           ='0x787'
            ), msg=test_step
        )

        test_step = 'Start_thread_for_3rd_tester_with_higher_priority.'
        result3 = ['']
        th3 = self.startThread(self.dc3_p0, SESSION_EXTENDED, 'sid31Start', RESPONSE_POSITIVE, result3)

        test_step = 'Wait_for_0.1s (let the third tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc3_p0, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Check_the_conversationIdentifier_for_3rd_tester'
        self.assertTrue(
            utils.VRTE_CheckConversationIdentifier(
                f_netConfig                     = self.netConfig,
                f_conversationId                ='02',
                f_protocolKindPolled            ='UDS',
                f_serverAddressPolled           ='0x747',
                f_sourceAddressPolled           ='0x7a7'
            ), msg=test_step
        )

        th1.join()
        th2.join()
        th3.join()

        self.checkThreadResult(result1, result2, result3)

        test_step = 'Check if session is Extended and the conversation of 3rd tester is active'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '02',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '00',
                f_diagSessionPolled             = '03',
                f_diagSecLvlPolled              = '01',
                f_activityCounter               = '02',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '00',
                f_activityStatusFromCallback_2  = '01',
                f_activityStatusFromCallback_3  = '00',
                f_diagSessionFromCallback_1     = '03',
                f_diagSecLvlFromCallback_1      = '01',
            ), msg=test_step
        )

        test_step = 'Check if the conversation used by 1st tester is inactive'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '01',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_diagSessionFromCallback_1     = 'ee',
                f_diagSecLvlFromCallback_1      = 'ee',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (S3 timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and the conversation of 3rd tester is now inactive'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '02',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00843', 'SWS_DM_00425')
    def test_ParallelClients_NonDefault_Rejects_Low_Prio_Default_Conversation(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a Default conversation is rejected when a high prio non-Default conversation is already active.
        After S3 Timer is finished two conversations can process in parallel.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with the highest priority in Extended session.
        While 1st tester is in processing, start thread for 2nd tester with lower priority in Default session.
        After S3 Timer is finished, start thread for 1st tester in Default session.
        While 1st tester is in processing, start thread for 2nd tester in Default session.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st request of 1st tester to be positive because it has the higher priority. Check if session is extended and security is un-locked.
        Verify the response for 1st request of 2nd tester to be negative because it gets rejected due to its lower priority.
        Check if service instance fields are reset on end of the conversations.
        Verify the response for 2nd request of 1st tester to be positive.
        Verify the response for 2nd request of 2nd tester to be positive.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_1st_tester_with_higher_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid31Start', RESPONSE_POSITIVE, result1)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_NEGATIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check if the conversation used by 1st tester is active'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '00',
                f_diagSessionPolled             = '03',
                f_diagSecLvlPolled              = '01',
                f_activityCounter               = '01',
                f_inactivityCounter             = '00',
                f_activityStatusFromCallback_1  = '00',
            ), msg=test_step
        )

        test_step = 'Check that the 2nd conversation has never became active'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '00',
                f_inactivityCounter             = '00',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (S3 timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and the conversation of 1st tester is now inactive'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

        test_step = 'Start_thread_for_1st_tester_with_higher_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_lower_priority'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check the conversation used by 1st tester'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_activityStatusFromCallback_3  = '01',
                f_diagSessionFromCallback_1     = '01',
                f_diagSessionFromCallback_2     = '03',
            ), msg=test_step
        )

        test_step = 'Check the conversation used by 2nd tester'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00843', 'SWS_DM_00425')
    def test_ParallelClients_HighPrio_NonDefault_Cancels_LowPrio_NonDefault_Conversation(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that a NonDefault conversation is canceled when a high prio non-Default conversation is accepted.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester with a lower priority in Programming session.
        While 1st tester is in processing, start thread for 2nd tester with higher priority in Extended session.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st tester to be negative because it gets replaced by the 2nd one which has a higher priority.
        Verify the response for 2nd tester to be positive because it has a higher priority and it is processed after the 1st tester gets canceled.
        Check if service instance fields are reset on end of the conversations.

        '''
        self.initConversations(f_noOfConversations=2)


        test_step = 'Start_thread_for_1st_tester_with_lower_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc2_p1, SESSION_PROGRAMMING_NO_SECURITY_UNLOCK, 'sid22', RESPONSE_NEGATIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.5s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.5, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_higher_priority'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid31Start', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Check the conversation used by both 1st and 2nd testers'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '00',
                f_diagSessionPolled             = '03',
                f_diagSecLvlPolled              = '01',
                f_activityCounter               = '02',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '00',
                f_activityStatusFromCallback_2  = '01',
                f_activityStatusFromCallback_3  = '00',
                f_diagSessionFromCallback_1     = '03',
                f_diagSessionFromCallback_2     = '01',
                f_diagSessionFromCallback_3     = '02',
                f_diagSecLvlFromCallback_1      = '01',
            ), msg=test_step
        )

        test_step = 'Check that the 2nd conversation has never became active'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '00',
                f_inactivityCounter             = '00',
            ), msg=test_step
        )

        test_step = 'Wait_for_5s (S3 timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and the conversation of 2nd tester is now inactive'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '02',
                f_inactivityCounter             = '02',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
                f_activityStatusFromCallback_3  = '01',
                f_diagSessionFromCallback_1     = '01',
                f_diagSessionFromCallback_2     = '03',
                f_diagSessionFromCallback_3     = '01',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00843', 'SWS_DM_00425', 'SWS_DM_00426')
    def test_Request_From_Same_Tester_NonDefault(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that if the conversation in NonDefault is already assigned to a tester, a new request from the tester will be assigned to the same conversation.

        Procedure
        ~~~~~~~~~

        Start thread for tester in Extended session.
        When the tester processed the request and the S3 Timer hasn't expired, start another thread for tester in Extended session.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st thread to be positive.
        Verify the response for 2nd thread to be negative. It is silently rejected because another request from the same tester is processing.
        Check if the activity status changed just once.
        Check if service instance fields are reset on end of the conversation.

        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Start_thread_for_tester.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_EXTENDED, 'sid22', RESPONSE_POSITIVE, result1)

        th1.join()

        test_step = 'Start_thread_for_same_tester.'
        result2 = ['']
        th2 = self.startThread(self.dc, SESSION_EXTENDED, 'sid19', RESPONSE_POSITIVE, result2)

        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Wait_for_6s (S3 timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if activity status changed once'
        self.assertTrue(self.checkConversationStatusWithRetry(
                f_conversationId                = '01',
                f_maxNumberOfRetrials           = '03',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '01',
                f_inactivityCounter             = '01',
                f_activityStatusFromCallback_1  = '01',
                f_activityStatusFromCallback_2  = '00',
            ), msg=test_step
        )

        test_step = 'Check that the 2nd conversation has never become active'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                     = self.netConfig,
                f_conversationId                = '02',
                f_activityStatusPolled          = '01',
                f_diagSessionPolled             = '01',
                f_diagSecLvlPolled              = '00',
                f_activityCounter               = '00',
                f_inactivityCounter             = '00',
            ), msg=test_step
        )

    @pytest.mark.skip(reason="This test case is expected to fail as the Multiclient is Disabled for Wave3 due to DoIP Priority Check")
    @tests('SWS_DM_01581_EXT', 'SWS_DM_00844', 'SWS_DM_00843', 'DoIP-152')
    def test_ParallelClients_Distinguished_LogicalConnections(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test ensures that different testers are distinguishable with different logical connections based on socket handle and SA.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester in Default session with the high priority.
        While 1st tester is processing, start thread for 2nd tester with same priority as 1st (high-prio) in Default session.
        Get the complete meta information of 2 testers from the Test application and compare them with each other.

        Verification
        ~~~~~~~~~~~~

        Verify the response for 1st tester to be positive because it has a high priority.
        Verify the response for 2nd tester to be positive because it has the same priority.
        Verify that the meta information of DiagnosticCommunication context obtained are different in kRemotePort and kSA.
        '''
        self.initConversations(f_noOfConversations=2)

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_F1AA.json")), msg=test_step)

        test_step = 'Erase MetaInfo of previous request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Start thread for 1st tester (request RDBI 0xF1AA) with high priority'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22Element', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait for 2s (let the first tester start executing its task)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Get MetaInfo of RDBI 0xF1AA request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', str(self.dc.get_tester_tcp_port()), '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        test_step = 'Start thread for 2nd tester (request RDBI 0xF1AA) with same priority'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22Element', RESPONSE_POSITIVE, result2)

        test_step = 'Wait for 2s (let the second tester start executing its task)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc3_p0, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Get MetaInfo of RDBI 0xF1AA request via Command; kSA and kRemotePort are different for 2nd tester'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '07A7', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', str(self.dc3_p0.get_tester_tcp_port()), '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

        test_step = 'Wait for 1s (let the TestApp time to recognize the conversation status)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Erase MetaInfo of previous RDBI request via Command'
        self.assertTrue(
            DiaTestAppManager(self.netConfig).erase_meta_info_of_last_req(),
            msg=test_step
        )

        test_step = 'MetaInfo is successfully erased'
        expectedMetaInfo = []
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
