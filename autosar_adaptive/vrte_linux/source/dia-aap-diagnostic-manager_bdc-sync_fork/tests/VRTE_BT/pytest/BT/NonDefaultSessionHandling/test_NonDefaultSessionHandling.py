########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
NonDefaultSessionHandling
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

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class NonDefaultSessionHandling(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382')
    def test_SessionTimeout(self):
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_default.json")),
            msg=test_step
        )

        test_step = 'Diagnostic session extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Check if RequestSeed works (still in extended session)'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Wait for 8s without TP expecting session falls back to default'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=8, testerPresent=False), msg=test_step)

        test_step = 'Check if RequestSeed does NOT work (falls back to default session)'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383')
    def test_SessionTimeoutStop(self):
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_default.json")),
            msg=test_step
        )

        test_step = 'Diagnostic session extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Wait for 2s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Tester present'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Wait for 2s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Tester present'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Wait for 2s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2, testerPresent=False), msg=test_step)

        test_step = 'Tester present'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 00', f_ResponseExpected=True), msg=test_step)

        test_step = 'Check if RequestSeed works (still in extended session)'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00380', 'SWS_DM_00381', 'SWS_DM_00382', 'SWS_DM_00383')
    def test_SessionTimeout_no_response(self):
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_default.json")),
            msg=test_step
        )

        test_step = 'Reset Ringbuffers'
        self.assertTrue(utils.VRTE_ResetRingbuffers(self.netConfig), msg=test_step)

        test_step = 'Diagnostic session extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key), msg=test_step)

        test_step = 'Wait for 1s to ensure that unlocked status reaches the testApp'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Check if session is Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 ='03',
                f_diagSecLvlFromCallback_1  ='01',
            ), msg=test_step
        )

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Wait for 1s without TP'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Tester present Functionally-addressed with SPR bit set'
        self.assertTrue(utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000, f_ResponseExpected=False), msg=test_step)

        test_step = 'Check if session is still Extended and security is unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 ='03',
                f_diagSecLvlFromCallback_1  ='01',
            ), msg=test_step
        )

        test_step = 'Wait for 6s without TP (Session Timeout)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=6, testerPresent=False), msg=test_step)

        test_step = 'Check if session is Default and security is locked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 ='01',
                f_diagSessionFromCallback_2 ='03',
                f_diagSecLvlFromCallback_1  ='00',
                f_diagSecLvlFromCallback_2  ='01',
            ), msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
