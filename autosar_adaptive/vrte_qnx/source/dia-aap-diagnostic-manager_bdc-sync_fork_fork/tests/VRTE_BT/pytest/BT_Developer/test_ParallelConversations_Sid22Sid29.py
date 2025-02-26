# @copyright 2023-2024 ETAS GmbH. All rights reserved.

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent/"BT/MultiClient"))
import unittest
import lib.utils as utils
from lib.udstest import TEST_RESULT_PATH, _initial_file_time_stamp, tests
from parallelClientsUtils import *


class ParallelConversations_RDBI(ParallelClients_Utils):
    @classmethod
    def setUpClass(cls):
        '''
        Initialize and prepare tester instances
        '''
        super().setUpClass()

        test_step = 'Replace the original configuration file with the one required by ParallelConversations'
        tmp_ssh_client = cls().ssh_client
        tmp_dc = utils.createDoipClient(cls().netConfig.ipAddress, cls().netConfig.doipPort, cls().tester_logical_address, TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(cls().id())), port_tls=cls.netConfig.doip_port_tls)

        test_step = "Replace RbdiagUdsservicesTestApp_Process flatcfg with custom maxTester>1"
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/RbdiagUdsservicesTestApp_Process/libaradiag_rbdiagudsservicestestapp_process__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = "Replace ucm_aap_pkgmanager flatcfg with custom maxTester>1"
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin /opt/vrte/apps/RbdiagUdsservicesTestApp/etc/ucm_aap_pkgmanager/libaradiag_ucm_aap_pkgmanager__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = "Restore original DM flatcfg bin"
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ParallelConversations/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(tmp_ssh_client, ssh_cmd)
        if exit_status != 0:
            cls().assertTrue(False, msg=test_step)

        test_step = 'Restart Uds service test app'
        cls().assertTrue(utils.restartUdsServiceTestAppAndDaemon(tmp_ssh_client, tmp_dc), msg=test_step)

        tmp_ssh_client.close()
        tmp_dc.close()
        print("Done perfoming setup")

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

        test_step = 'Restart diagnostic Uds service test app'
        cls().assertTrue(utils.restartUdsServiceTestAppAndDaemon(tmp_ssh_client, tmp_dc), msg=test_step)

        tmp_ssh_client.close()
        tmp_dc.close()

        print("Done perfoming tearDown")
        super().tearDownClass()


    def test_two_parallel_conversations_RDBI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure that two RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Start thread for 1st tester in Default session with the higher priority - RDBI.
        While 1st tester is in processing, start thread for 2nd tester in Default session with lower priority - ReadDTC.
        While 1st and 2nd tester are processing, start thread for 3rd tester with same priority as 1st (high-prio) - RDBI.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_low_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid19_01_08', RESPONSE_NEGATIVE, result2)

        test_step = 'Wait_for_0.1s (let the second tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc2_p1, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_3rd_tester_with_high_priority.'
        result3 = ['']
        th3 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result3)

        th1.join()
        th2.join()
        th3.join()

        self.checkThreadResult(result1, result2, result3)

    def test_two_parallel_conversations_RDBI_NRC(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Ensure that two RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send RDBI request for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_low_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc2_p1, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF01_with_RDBI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction VerifyCertificateUnidirectional(0x01) when all the mandatory checks in DM are satisfied.
        Ensure that VerifyCertificateUnidirectional and RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateUnidirectional(0x01) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_verifyCertUni', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF02_with_RBDI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction VerifyCertificateBidirectional(0x02) when all the mandatory checks in DM are satisfied.
        Ensure that VerifyCertificateBidirectional and RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction VerifyCertificateBidirectional(0x02) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.


        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_verifyCertBi', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF03_with_RBDI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction proofOfOwnership(0x03) when all the mandatory checks in DM are satisfied.
        Ensure that proofOfOwnership and RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction proofOfOwnership(0x02) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_proofOfOwnership', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF04_with_RBDI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction transmitCert(0x04) when all the mandatory checks in DM are satisfied.
        Ensure that transmitCert and RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction transmitCert(0x04) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_transmitCert', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF08_with_RBDI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction authenticationConfiguration(0x08) when all the mandatory checks in DM are satisfied.
        Ensure that authenticationConfiguration and RDBI requests can be processed in parallel.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction authenticationConfiguration(0x02) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_authConf', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

    def test_SID0x29_SF00_with_RBDI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for service 0x29 subFunction deauthenticate(0x00) when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x29 subFunction deauthenticate(0x00) for 1st tester in default session.
        While 1st tester request is processed, start thread for RDBI request from 2nd tester in default session.

        Verification
        ~~~~~~~~~~~~

        Verify the responses for 1st and 2nd tester are processed and responded positive.

        '''

        test_step = 'Start_thread_for_1st_tester_with_high_priority.'
        result1 = ['']
        th1 = self.startThread(self.dc, SESSION_DEFAULT, 'sid29_deauthenticate', RESPONSE_POSITIVE, result1, DELAY_RESPONSE)

        test_step = 'Wait_for_0.1s (let the first tester start executing its task'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=0.1, testerPresent=False), msg=test_step)

        test_step = 'Start_thread_for_2nd_tester_with_high_priority.'
        result2 = ['']
        th2 = self.startThread(self.dc3_p0, SESSION_DEFAULT, 'sid22_F190', RESPONSE_POSITIVE, result2)

        th1.join()
        th2.join()

        self.checkThreadResult(result1, result2)

if __name__ == '__main__':
    unittest.main()
