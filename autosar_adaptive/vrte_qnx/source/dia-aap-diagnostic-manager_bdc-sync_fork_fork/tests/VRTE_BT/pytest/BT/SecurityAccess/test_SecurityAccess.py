# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
SecurityAccess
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
from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp
from lib.doip_low_level_if import doipclient
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class SecurityAccess(UdsTestCase):
    def cleanup_SecurityAccessLevels(self):
        # cleanup by sending correct seed-key policy to avoid that the number of failed attempts gets increased and
        # that the delay timer for invalid requestSeed influences the following test
        # State (A) --2--> (B) or (C) --8--> (D), depending on the start state
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C) or (D) --10--> (D), depending on the start state
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        test_step = 'SecurityAccess - sendKey success'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        return True

    @tests('SWS_DM_00236', 'SWS_DM_00761','SWS_DM_00764','SWS_DM_00760')
    def test_SecurityAccessGoodCase(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        It shall be tested that a pair of getSeed/sendKey leads to an unlocked security level.

        Procedure
        ~~~~~~~~~
        - perform getSeed and check for success
        - perform sendKey and check for success

        Verification
        ~~~~~~~~~~~~
        No error occurred.
        '''

        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @tests('SWS_DM_00761','SWS_DM_00764','SWS_DM_00760','SWS_DM_00236')
    def test_SecurityAccessRequestSeedTwice_ZeroSeedCheck(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        It shall be tested that a pair of getSeed/sendKey leads to an unlocked security level.
        After the security level is unlocked again a getSeed will be sent. This has to lead to a ZeroSeed.

        Procedure
        ~~~~~~~~~
        - perform getSeed and check for success
        - perform sendKey and check for success
        - perform getSeed again and check for ZeroSeed

        Verification
        ~~~~~~~~~~~~
        No error occurred.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed ZeroSeed'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

    @MissingTestDesign()
    @tests(' SWS_DM_00236', 'SWS_DM_00764', 'SWS_DM_00760')
    def test_SecurityAccessRequestSequenceError_EmptyKey(self):
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        #Empty key should also yield NRC 0x24
        test_step = 'SecurityAccess - sendKey : Empty key - requestSequenceError / RSE / 0x24'
        key = ''
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00864', 'SWS_DM_00760', 'SWS_DM_00766', 'SWS_DM_00236', 'SWS_DM_00765', 'SWS_DM_00763', 'SWS_DM_00863', 'SWS_DM_00764', 'SWS_DM_00272', 'SWS_DM_00761', 'SWS_DM_00271', 'SWS_DM_00762', 'SWS_DM_00767', 'SWS_DM_00270')
    def test_SecurityAccessAttemptCounter(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times (Att_Count)'
        key = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x01,
                keyValueInvalid=key,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='37'),
            msg=test_step
        )

        test_step = 'Wait DelayTime (20s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 20),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @tests('SWS_DM_00864', 'SWS_DM_00760', 'SWS_DM_00766', 'SWS_DM_00236', 'SWS_DM_00765', 'SWS_DM_00763', 'SWS_DM_00863', 'SWS_DM_00764', 'SWS_DM_00272', 'SWS_DM_00761', 'SWS_DM_00271', 'SWS_DM_00762', 'SWS_DM_00767', 'SWS_DM_00270')
    def test_SecurityAccessAttemptCounter_WrongKeys(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        It shall be tested that the attemptCounter is handled correctly, especially that it is reset after a delay time exceeding.

        Procedure
        ~~~~~~~~~
        Test the sequence with 3 wrong keys after 3 GetSeed.
        The first two results should give NRC 0x35 (invalidKey), the third result should give NRC 0x36 (exceededNumberOfAttempts).
        Then let the delay time exceed. This should lead to a reset of the attemptCounter.
        Then again send 3 wrong keys after 3 GetSeed.
        Again, the first two results should give NRC 0x35 (invalidKey), the third result should give NRC 0x36 (exceededNumberOfAttempts).
        This is the behaviour of UDS version 2020 compared to 2013 where the attemptCounter is not reset and NRC 0x36 was given already as first result.
        At the end of the test, a correct key is provided after a further delay time exceeding to ensure that the following tests also work. Otherwise this test would break them.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''

        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times (Att_Count)'
        key = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x01,
                keyValueInvalid=key,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='37'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey requestSequenceError / RSE / 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'Wait DelayTime (17s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 17),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey requestSequenceError / RSE / 0x24'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times (Att_Count)'
        key = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x01,
                keyValueInvalid=key,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        # The code which comes next is needed to ensure that the following tests also work. Otherwise this test would break them.
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='37'),
            msg=test_step
        )

        test_step = 'Wait DelayTime (17s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 17),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236', 'SWS_DM_00102')
    def test_SecurityAccessSubFunctionNotSupportedInActiveSession(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed sub-functionNotSupportedInActiveSession / SFNSIAS / 0x7E'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='7E'),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed sub-functionNotSupportedInActiveSession / SFNSIAS / 0x7E'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x02,
                expectedNRC='7E'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236', 'SWS_DM_00101')
    def test_SecurityAccessServiceNotSupportedInActiveSession(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed serviceNotSupportedInActiveSession / SNSIAS / 0x7F'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='7F'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed serviceNotSupportedInActiveSession / SNSIAS / 0x7F'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x02,
                expectedNRC='7F'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00236', 'SWS_DM_00766', 'SWS_DM_00765', 'SWS_DM_00762', 'SWS_DM_00864', 'SWS_DM_00863', 'SWS_DM_00761', 'SWS_DM_00763', 'SWS_DM_00767')
    def test_SecurityAccessRequestSequenceError(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey requestSequenceError / RSE / 0x24'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - SecurityAccess - sendKey invalidKey / IK / 0x35'
        invalidKey = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=invalidKey,
                expectedNRC='35'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey requestSequenceError / RSE / 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236', 'SWS_DM_00363', 'SWS_DM_00100')
    def test_SecurityAccessSubFunctionNotSupportedInvalidSecurityAccessType(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Diagnostic Session Control - programmingSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed sub-functionNotSupported / SFNS / 0x12'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x21,
                expectedNRC='12'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey sub-functionNotSupported / SFNS / 0x12'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x21,
                keyValue=key,
                expectedNRC='12'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00507', 'SWS_DM_00236')
    def test_SecurityAccessgetSeedWithDataNotSupported(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed incorrectMessageLengthOrInvalidFormat / IMLOIF / 0x13'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='13',
                seedData='01 02 03 04'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00863', 'SWS_DM_00767', 'SWS_DM_00763', 'SWS_DM_00761', 'SWS_DM_00760', 'SWS_DM_00762', 'SWS_DM_00764', 'SWS_DM_00236', 'SWS_DM_00765', 'SWS_DM_00864', 'SWS_DM_00766', 'SWS_DM_00846')
    def test_SecurityAccesslockViaSessionControlAfterUnlock(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''

        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Wait DelayTime (1s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 1),
            msg=test_step
        )

        test_step = 'Checking that security level is in locked state and session is default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
               f_netConfig         = self.netConfig,
               f_diagSessionPolled ='01',
               f_diagSecLvlPolled  ='00',
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00767', 'SWS_DM_00761', 'SWS_DM_00763', 'SWS_DM_00764', 'SWS_DM_00846', 'SWS_DM_00864', 'SWS_DM_00236', 'SWS_DM_00762', 'SWS_DM_00863', 'SWS_DM_00766')
    def test_SecurityAccessS3SessionTimeout(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - StopTesterPresent'
        # TODO?: no TesterPresent msg sent so far

        test_step = 'Wait DelayTime (10s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 10, testerPresent=False),
            msg=test_step
        )

        test_step = 'SecurityAccess - StartTesterPresent'
        # TODO?: no TesterPresent msg sent so far

        test_step = 'Checking that security level is in locked state and session is default'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
               f_netConfig         = self.netConfig,
               f_diagSessionPolled ='01',
               f_diagSecLvlPolled  ='00',
            ),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236')
    def test_SecurityAccessGetSeedRequestedAgain(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed first'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed Again'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00763', 'SWS_DM_00767', 'SWS_DM_00760', 'SWS_DM_00236', 'SWS_DM_00762', 'SWS_DM_00764', 'SWS_DM_00766', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00761', 'SWS_DM_00765')
    def test_SecurityAccessTwoSecurityLevelsWaitKeyForSecondSecurityLevel(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236')
    def test_SecurityAccessTwoSecurityLevelsInSameSession(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1 again'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
				zeroSeed=True),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for another level'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for another level'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00236', 'SWS_DM_00270', 'SWS_DM_00760', 'SWS_DM_00766', 'SWS_DM_00765', 'SWS_DM_00271', 'SWS_DM_00864', 'SWS_DM_00763', 'SWS_DM_00761', 'SWS_DM_00863', 'SWS_DM_00762', 'SWS_DM_00767', 'SWS_DM_00764', 'SWS_DM_00272')
    def test_SecurityAccessTwoSecurityLevelsInSameSessionAttCount_0x36_NrcCheck(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times for Level 3(Att_Count)'
        invalieKey = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x03,
                keyValueInvalid=invalieKey,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='37'),
            msg=test_step
        )

        test_step = 'Wait DelayTime (20s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 20),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00765', 'SWS_DM_00760', 'SWS_DM_00863', 'SWS_DM_00763', 'SWS_DM_00762', 'SWS_DM_00767', 'SWS_DM_00761', 'SWS_DM_00766', 'SWS_DM_00864', 'SWS_DM_00764', 'SWS_DM_00236')
    def test_SecurityAccessTwoSecurityLevelsInSameSessionRSE_0x24_NrcCheck(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey requestSequenceError / RSE / 0x24 for Level 3'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00767', 'SWS_DM_00761', 'SWS_DM_00764', 'SWS_DM_00762', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00507', 'SWS_DM_00863', 'SWS_DM_00763', 'SWS_DM_00766', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessTwoSecurityLevelsInSameSessionIMLOIF_0x13_NrcCheck(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey invalidLength key for Level 3 / IMLOIF / 0x13'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue='01 02 03 04',
                expectedNRC='13'),
            msg=test_step
        )

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateMinLengthNOK(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the subFunctionId is missing)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send service 0x27 without subFunctionId (i.e. without seed or key specifier)
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey success'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - Service 0x27 (without subFunction getSeed / sendKey)'
        self.assertTrue(
            utils.transmitMessage(
                self.dc,
                f_SendString             = '27',
                f_LogString              = 'Request service 0x27 without SID',
                f_LogEnabled             = 1,
                f_ExpectedResponseString = '7F 27 13',
                f_ecu_logical_address    = None
            ),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateTotalLengthTooLong(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too long message (i.e. where the key is too long)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too long key
        and check that NRC 0x13 is returned (message too long).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey success'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 with too many bytes and expect NRC 0x13'
        wrong_key = correct_key + ' 01'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateTotalLengthTooShort(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the key is too short)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too short key
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey success'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 with too few bytes and expect NRC 0x13'
        wrong_key = correct_key[:len(correct_key)-2]
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInLockedStateMinLengthNOK(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the subFunctionId is missing)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in a locked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in a locked state, we send a valid GetSeed and are now waiting for the key.
        Then send service 0x27 without subFunctionId (i.e. without seed or key specifier)
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - Service 0x27 (without subFunction getSeed / sendKey)'
        self.assertTrue(
            utils.transmitMessage(
                self.dc,
                f_SendString             = '27',
                f_LogString              = 'Request service 0x27 without SID',
                f_LogEnabled             = 1,
                f_ExpectedResponseString = '7F 27 13',
                f_ecu_logical_address    = None
            ),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInLockedStateTotalLengthTooLong(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too long message (i.e. where the key is too long)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in a locked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in a locked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too long key
        and check that NRC 0x13 is returned (message length not ok).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 with too many bytes and expect NRC 0x13'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        wrong_key = correct_key + ' 01'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInLockedStateTotalLengthTooShort(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the key is too short)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in a locked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in a locked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too short key
        and check that NRC 0x13 is returned (message length not ok).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 with too few bytes and expect NRC 0x13'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        wrong_key = correct_key[:len(correct_key)-2]
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateSameSessionMinLengthNOK(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the subFunctionId is missing)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send service 0x27 without subFunctionId (i.e. without seed or key specifier)
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - Service 0x27 (without subFunction getSeed / sendKey)'
        self.assertTrue(
            utils.transmitMessage(
                self.dc,
                f_SendString             = '27',
                f_LogString              = 'Request service 0x27 without SID',
                f_LogEnabled             = 1,
                f_ExpectedResponseString = '7F 27 13',
                f_ecu_logical_address    = None
            ),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateSameSessionTotalLengthTooLong(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too long message (i.e. where the key is too long)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too long key
        and check that NRC 0x13 is returned (message length not ok).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 with too many bytes and expect NRC 0x13'
        wrong_key = correct_key + ' 01'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateSameSessionTotalLengthTooShort(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the key is too short)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too short key
        and check that NRC 0x13 is returned (message length not ok).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 with too few bytes and expect NRC 0x13'
        wrong_key = correct_key[:len(correct_key)-2]
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateOtherSessionMinLengthNOK(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the subFunctionId is missing)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state in another session, we change the session and send a valid GetSeed and are now waiting for the key.
        Then send service 0x27 without subFunctionId (i.e. without seed or key specifier)
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - ProgrammingSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 2'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x02,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 2 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x02,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --6--> (A)
        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - Service 0x27 (without subFunction getSeed / sendKey)'
        self.assertTrue(
            utils.transmitMessage(
                self.dc,
                f_SendString             = '27',
                f_LogString              = 'Request service 0x27 without SID',
                f_LogEnabled             = 1,
                f_ExpectedResponseString = '7F 27 13',
                f_ecu_logical_address    = None
            ),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateOtherSessionTotalLengthTooLong(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too long message (i.e. where the key is too long)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state in another session, we change the session and send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too long key
        and check that NRC 0x13 is returned (message too long).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - ProgrammingSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 2'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x02,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 2 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x02,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --6--> (A)
        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 with too many bytes and expect NRC 0x13'
        wrong_key = correct_key + ' 01'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessNoSubFunction_0x13_NrcCheckAndStateCheckStartingInUnlockedStateOtherSessionTotalLengthTooShort(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When waiting for a key, it shall be tested that a too short message (i.e. where the key is too short)
        brings us back to the state, where a getSeed is expected, i.e. a valid sendKey is not accepted anymore without a new getSeed.
        In this test we start the operations when being in an unlocked state.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state in another session, we change the session and send a valid GetSeed and are now waiting for the key.
        Then send sendKey with a too short key
        and check that NRC 0x13 is returned (message too short).
        Then send a valid key and check that NRC 0x24 is received, because we are in a state where the original getSeed is not valid anymore
        and we expect a new getSeed before a sendKey.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - ProgrammingSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 2'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x02,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 2 and expect a positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x02,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --6--> (A)
        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 with too few bytes and expect NRC 0x13'
        wrong_key = correct_key[:len(correct_key)-2]
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=wrong_key,
                expectedNRC='13'),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect NRC 0x24'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessRequestSeedTwice_0x24_NrcCheck(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        When sending a request seed for Level 3 and afterwards for level 1, a correct key for Level 3 shall not be accepted.
        Instead an NRC 0x24 shall be sent.
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed for Level 3 and then for level 1. The key for Level 3 shall then not be accepted.
        Check that NRC 0x24 is returned.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )


        test_step = 'Diagnostic Session Control - default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --5--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect negative response (NRC 0x24)'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessRequestKeyForWrongLevels_0x24_NrcCheck(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        We start in a locked state.
        When sending a request seed for Level 3 and afterwards for level 1, a correct key for Level 3 shall not be accepted.
        Instead an NRC 0x24 shall be sent.
        When then sending a key for level 1, it shall also not be accepted
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in a locked state, we send a valid GetSeed for Level 3 and then for level 1. The key for Level 3 shall then not be accepted.
        Check that NRC 0x24 is returned.
        Then send a valid key for level 1 which also shall not be accepted.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --5--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --9--> (A)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect negative response (NRC 0x24)'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        # State (A) --4--> (A)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect negative response (NRC 0x24)'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'CleanUp - requestSeed, sendValidKey, set to default session'
        self.assertTrue(self.cleanup_SecurityAccessLevels(), msg=test_step)

    @tests('SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00863', 'SWS_DM_00864', 'SWS_DM_00236')
    def test_SecurityAccessRequestKeyForWrongLevelsStartingInUnlockedState_0x24_NrcCheck(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        This test case performs an automated test for the diagnostic service 0x27-Security Access.
        We start in an unlocked state.
        When sending a request seed for Level 3 and afterwards for level 1, a correct key for Level 3 shall not be accepted.
        Instead an NRC 0x24 shall be sent.
        When then sending a key for level 1, it shall also not be accepted
        The comments to the states are related to figure I.1 - SecurityAccess state chart of ISO_14229-1_2020-02.

        Procedure
        ~~~~~~~~~
        Being in an unlocked state, we send a valid GetSeed for Level 3 and then for level 1. The key for Level 3 shall then not be accepted.
        Check that NRC 0x24 is returned.
        Then send a valid key for level 1 which also shall not be accepted.

        Verification
        ~~~~~~~~~~~~
        Check that the NRCs are sent as described.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Diagnostic Session Control - default session'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # State (A) --2--> (B)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        # State (B) --3--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect positive response'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='00'),
            msg=test_step
        )

        # State (C) --8--> (D)
        test_step = 'SecurityAccess - getSeed for Level 3'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        # State (D) --5--> (D)
        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

        # State (D) --10--> (C)
        test_step = 'SecurityAccess - sendKey for Level 3 and expect negative response (NRC 0x24)'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        # State (C) --7--> (C)
        test_step = 'SecurityAccess - sendKey for Level 1 and expect negative response (NRC 0x24)'
        correct_key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=correct_key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'Wait DelayTime (1s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 1),
            msg=test_step
        )

        test_step = 'Check if session is still Extended and security is still unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 ='03',
                f_diagSecLvlFromCallback_1  ='01',
            ), msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00864', 'SWS_DM_00236', 'SWS_DM_00863', 'SWS_DM_00764', 'SWS_DM_00760', 'SWS_DM_00765', 'SWS_DM_00766', 'SWS_DM_00767', 'SWS_DM_00762', 'SWS_DM_00761', 'SWS_DM_00763')
    def test_SecurityAccessTwoSecurityLevelsSessionTimeout(self):
        '''
        Test Design
        -----------

        This test case performs an automated test for the diagnostic service 0x27-Security Access

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are carried out in Canoe with DM and GenericTestApp being the black-box.Diagnostic requests are sent to DM and responses are interpreted to obtain test results.

        1.2. Dependencies for the test setup and how they are handled,

        The rb-dm runs in a virtual machine and its interfaced to Canoe via DoIP

        1.3 Usage of mocks or stubs ?

        None
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 1'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - StopTesterPresent'
        # TODO?: no TesterPresent msg sent so far

        test_step = 'Wait DelayTime (12s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 12, testerPresent=False),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 1'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='7F'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 3'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='7F'),
            msg=test_step
        )

        test_step = 'SecurityAccess - StartTesterPresent'
        # TODO?: no TesterPresent msg sent so far

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00016')
    def test_SecurityAccessInvalidSeedResponseLength(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the DiagnosticManager responds correctly to the SecurityAccess request in case seed response from application contains less or more seed data as configured.

        Procedure
        ~~~~~~~~~

        Prepare test application that will send less or more seed data than the configured size for the SecurityAccess request.
        The tester sends to the DiagnosticManager the SecurityAccess-requestSeed request.
        The DiagnosticManager response is verified to be negative with NRC 0x10 (GeneralReject)

        Verification
        ~~~~~~~~~~~~

        For all sent SecurityAccess-requestSeed requests, the DiagnosticManager responses are checked to be negative and have NRC 0x10 (GeneralReject).
        '''

        test_step = 'Setup for short seed response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_287ByteSeed.json")),
            msg=test_step
        )

        test_step = 'Reset Activity Counter'
        self.assertTrue(utils.VRTE_ResetActivityCounter(self.netConfig), msg=test_step)

        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed with short seed response'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='10'),
            msg=test_step
        )

        test_step = 'Setup for long seed response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_289ByteSeed.json")),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed with long seed response'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='10'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey after failed getSeed'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

        test_step = 'Setup for correct seed response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed with correct seed response'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey after successful getSeed'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Setup for short seed response'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_287ByteSeed.json")),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed again with short seed response'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00',
                zeroSeed=True),
            msg=test_step
        )

        test_step = 'Check if session is still Extended and security is still unlocked'
        self.assertTrue(
            utils.VRTE_CheckConversationStatus(
                f_netConfig                 = self.netConfig,
                f_diagSessionFromCallback_1 ='03',
                f_diagSecLvlFromCallback_1  ='01',
            ), msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222982')
    def test_SecurityAccessNegativeResponseApplicationNotAvailable(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that rb-dm returns correct NRC 0x10 for SecurityAccess service, subfunction requestSeed when the test app is not available.
        Validate that sendKey Function returns an NRC 0x24 if requestSeed failed earlier.

        Procedure
        ~~~~~~~~~

        Enter extended session and attempt unlocking of security level 4 which is not offered by any application..

        Verification
        ~~~~~~~~~~~~

        The correct NRCs for both requestSeed and sendKey subfunctions are received.
        '''
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Diagnostic Session Control - extendedSession'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed for Level 4'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x04,
                expectedNRC='10'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey for Level 4'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x04,
                keyValue=key,
                expectedNRC='24'),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_SecurityAccess(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        Test that the meta information of diagnostic Communication context is successfully forwarded to security access application.

        Procedure
        ~~~~~~~~~
        Erase the existing meta information.
        Send the SecurityAccess GetSeed command.
        Read the meta information from the application.
        Compare it with the expected meta info.
        Erase the meta information of GetSeed request.
        Send SecurityAccess SendKey request.
        Read the meta information from application.
        Compare it with the expected meta info.

        Verification
        ~~~~~~~~~~~~
        In both GetSeed and SendKey cases the meta information of diagnostic Communication context is forwarded to application are as expected.
        '''

        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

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

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Get MetaInfo of previous request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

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

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'Get MetaInfo of previous request via Command'
        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']
        self.assertTrue(
            DiaTestAppManager(self.netConfig).get_meta_info_of_last_req(expectedMetaInfo),
            msg=test_step
        )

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

class SecurityAccess_lockOnBoot(UdsTestCase):
    @classmethod
    def setUpClass(cls):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Replace the original configuration file (radiagd__prp_class1_SWCL_flatcfg.bin) with configuration having securityDelayTimeOnBoot > 0 for some security levels.

        Procedure
        ~~~~~~~~~

        Copy over config with securityDelayTimeOnBoot > 0 to target and restart target to get the new config in effect.

        Verification
        ~~~~~~~~~~~~

        -
        '''
        super().setUpClass()
        self = cls()

        print('\n>>> setUpClass <<< create instance of DoipClient')

        # create instance of DoipClient
        cls.g_dc = doipclient.DoipClient(
            self.netConfig.ipAddress,
            self.netConfig.doipPort,
            0x0787,
            logFilePath=str(TEST_RESULT_PATH/_initial_file_time_stamp/f'{cls().id()}_0x0787.html'),
            routeActivationType=0x00,
            routeActRsvMfData=0x00,
            logWriteImmediate=False
        )

        # set the P2 timing
        cls.g_dc.setP2(.5)
        cls.g_dc.setP3Max(5.0)
        cls.g_dc.setP2Star(5.0)
        cls.g_dc.__p2_P3_Delta=0.5

        print('>>> setUpClass <<< g_dc=', cls.g_dc)

        # replace the original configuration file with the one required by SecurityAccess_lockOnBoot
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (SecurityAccessDelayTimeOnBoot) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/SecurityAccessDelayTimeOnBoot/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)

        # after restart, wait 15 seconds for SECA_LEV_3's timer to expire
        test_step = 'Wait DelayTime (15s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(cls.g_dc, 15),
            msg=test_step
        )

    @classmethod
    def tearDownClass(cls):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Restore the original configuration aradiagd__prp_class1_SWCL_flatcfg.bin where all security levels have securityDelayTimeOnBoot = 0.

        Procedure
        ~~~~~~~~~

        Copy over original config to target and restart target to get the original config in effect.

        Verification
        ~~~~~~~~~~~~

        -
        '''
        self = cls()
        print('\n>>> tearDownClass <<< g_dc=', cls.g_dc)

        # restore the original configuration to not affect other further tests
        test_step = 'Restore original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)

        super().tearDownClass()

    @tests("SWS_DM_00478", 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00035', 'SWS_DM_00236', 'SWS_DM_00863', 'SWS_DM_00272', 'SWS_DM_00271', 'SWS_DM_00270')
    def test_SecurityAccess_LockTimerStartsOnBoot_failedAttemptsThresholdNotReached(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the security delay timer is correctly started on power up when the timer value is valid and
        the failed attempts counter does not reach the threshold before shutdown.

        Procedure
        ~~~~~~~~~

        Use SECA_LEV_1 which has securityDelayTimeOnBoot configured to 0 seconds.
        Use SECA_LEV_3 which has securityDelayTimeOnBoot configured to 10 seconds.
        Send only an invalid key request for SECA_LEV_1 in order to not reach the failed attempts threshold.
        Send only an invalid key request for SECA_LEV_3 in order to not reach the failed attempts threshold.
        Initiate an ECU reset.

        Verification
        ~~~~~~~~~~~~

        After restart:
        Check that SECA_LEV_1 is not locked since the timer value is invalid.
        Send a getSeed/sendKey requests for SECA_LEV_1 and verify they succeeded (i.e. no NRC expected).
        Check that SECA_LEV_3 is locked since the timer value is valid.
        Send a getSeed request for SECA_LEV_3 and verify it failed (i.e. requiredTimeDelayNotExpired NRC is expected).
        Wait 15 seconds for SECA_LEV_3's timer to expire and then verify the request from 1) succeeded.

        '''
        # setup test app
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # send an invalid key request for SECA_LEV_1
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - SecurityAccess - sendKey invalidKey / IK / 0x35'
        invalidKey = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=invalidKey,
                expectedNRC='35'),
            msg=test_step
        )

        # send an invalid key request for SECA_LEV_3
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - SecurityAccess - sendKey invalidKey / IK / 0x35'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=invalidKey,
                expectedNRC='35'),
            msg=test_step
        )

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # successfully send a valid key for SECA_LEV_1 because it has a zero value for the lock timer
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_3.
        # expected NRC since the level is locked with securityDelayTimeOnBoot
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='37'),
            msg=test_step
        )

        # wait 15 seconds for SECA_LEV_3's timer to expire
        test_step = 'Wait DelayTime (15s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 15),
            msg=test_step
        )

        # check that SECA_LEV_3 is now unlocked
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @tests("SWS_DM_00478", 'SWS_DM_00479', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00035', 'SWS_DM_00236', 'SWS_DM_00863', 'SWS_DM_00272', 'SWS_DM_00271', 'SWS_DM_00270')
    def test_SecurityAccess_LockTimerStartsOnBoot_failedAttemptsThresholdReached(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the security delay timer is correctly started on power up when the timer value is valid or
        the failed attempts counter reaches the threshold before shutdown.

        Procedure
        ~~~~~~~~~

        Use SECA_LEV_1 which has securityDelayTimeOnBoot configured to 0 seconds.
        Use SECA_LEV_3 which has securityDelayTimeOnBoot configured to 10 seconds.
        Send three invalid key requests for SECA_LEV_1 in order to reach the failed attempts threshold. The lock timer for this level shall start.
        Send only an invalid key request for SECA_LEV_3 in order to not reach the failed attempts threshold.
        Initiate an ECU reset.

        Verification
        ~~~~~~~~~~~~

        After restart:
        Check that SECA_LEV_1 is locked since the failed attempts threshold was reached before shutdown.
        Send a getSeed request SECA_LEV_1 that and verify it failed (i.e. requiredTimeDelayNotExpired NRC is expected).
        Check that SECA_LEV_3 is locked since the timer value is valid.
        Send a getSeed request for SECA_LEV_3 and verify it failed (i.e. requiredTimeDelayNotExpired NRC is expected).
        Wait 15 seconds for both timers to expire and then verify the getSeed/sendKey requests for tested security levels succeeded.

        '''
        # setup test app
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # send three invalid key requests for SECA_LEV_1
        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times'
        invalidKey = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x01,
                keyValueInvalid=invalidKey,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_1.
        # expected NRC since the level is locked because threshold was reached
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='37'),
            msg=test_step
        )

        # send an invalid key request for SECA_LEV_3
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - SecurityAccess - sendKey invalidKey / IK / 0x35'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=invalidKey,
                expectedNRC='35'),
            msg=test_step
        )

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_1.
        # expected NRC since the level is locked because threshold was reached before shutdown
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='37'),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_3.
        # expected NRC since the level is locked with securityDelayTimeOnBoot
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='37'),
            msg=test_step
        )

        # wait 15 seconds for both timers to expire
        test_step = 'Wait DelayTime (15s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 15),
            msg=test_step
        )

        # check that both SECA_LEV_1 and SECA_LEV_3 are now unlocked
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

    @tests("SWS_DM_00478", 'SWS_DM_00479', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00035', 'SWS_DM_00236', 'SWS_DM_00863', 'SWS_DM_00272', 'SWS_DM_00271', 'SWS_DM_00270')
    def test_SecurityAccess_LockTimerStartsOnBoot_failedAttemptsThresholdReached_invalidTimerValue(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the security delay timer is correctly started on power up only when the timer value is valid and/or
        the failed attempts counter reaches the threshold before shutdown.

        Procedure
        ~~~~~~~~~

        Use SECA_LEV_1 which has securityDelayTimeOnBoot configured to 0 seconds.
        Use SECA_LEV_3 which has securityDelayTimeOnBoot configured to 10 seconds.
        Send only an invalid key request for SECA_LEV_1 in order to not reach the failed attempts threshold.
        Send three invalid key requests for SECA_LEV_3 in order to reach the failed attempts threshold. The lock timer for this level shall start.
        Initiate an ECU reset.

        Verification
        ~~~~~~~~~~~~

        After restart:
        Check that SECA_LEV_1 is not locked since the timer value is invalid and the failed attempts threshold was not reached.
        Send a getSeed/sendKey requests for SECA_LEV_1 and verify they succeeded (i.e. no NRC expected).
        Check that SECA_LEV_3 is locked since the failed attempts threshold was reached before shutdown.
        Send a getSeed request for SECA_LEV_3 and verify it failed (i.e. requiredTimeDelayNotExpired NRC is expected).
        Wait 15 seconds for SECA_LEV_3's timer to expire and then verify the request from 1) succeeded.

        '''
        # setup test app
        test_step = 'Setup'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # send an invalid key request for SECA_LEV_1
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - SecurityAccess - sendKey invalidKey / IK / 0x35'
        invalidKey = 'FF 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=invalidKey,
                expectedNRC='35'),
            msg=test_step
        )

        # send three invalid key requests for SECA_LEV_3
        test_step = 'SecurityAccess - sendKey invalidKey numFailedSecurityAccess 3 times'
        self.assertTrue(
            utils.securityAccess_SendKeyWithInvalidKeyAndExceededNumberOfAttempts(
                self.dc,
                secLevel=0x03,
                keyValueInvalid=invalidKey,
                numFailedSecurityAccess=3),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_3.
        # expected NRC since the level is locked because threshold was reached
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='37'),
            msg=test_step
        )

        # Restart diagnostic daemon
        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        # switch to extended session
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        # successfully send a valid key for SECA_LEV_1
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

        # try to send a getSeed request for SECA_LEV_3.
        # expected NRC since the level is locked because threshold was reached before shutdown
        test_step = 'SecurityAccess - getSeed requiredTimeDelayNotExpired / RTDNE / 0x37'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='37'),
            msg=test_step
        )

        # wait 15 seconds for SECA_LEV_3's timer to expire
        test_step = 'Wait DelayTime (15s / Delay_Timer)'
        self.assertTrue(
            utils.VRTE_SleepFor(self.dc, 15),
            msg=test_step
        )

        # check that SECA_LEV_3 is now unlocked
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x03,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x03,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
