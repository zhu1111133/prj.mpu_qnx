# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
MaxNumberOfBusyResponseInfinite
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher
from lib.udstest import UdsTestCase, tests

class MaxNumberOfBusyResponsesInfinite(UdsTestCase):
    def setUp(self):
        '''
        Test Design
        -----------
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having MaxNumberOfBusyResponse value configured to 255 as this testcase tests the behaviour of DM in case of MaxNumberOfBusyResponse set to infinite i.e. 255 and p2StarServerMax configured to 1s to speed up the test.
        '''
        super().setUp()
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/MaxNumOfBusyRespInfinite/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

    @tests('SWS_DM_00368', 'SWS_DM_00369')
    def test_Maximum_number_of_busyresponses_infinite(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for ReadDataByIdentifier infinitely sends NRC 0x78 responses.

        Procedure
        ~~~~~~~~~
        Configure maximum number of NRC response messages to 256 meaning infinite.
        The tester prepares a timeout value larger than the time for 256 NRC 0x78 responses from the application to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application ReadDataByIdentifier request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be positive after 256 pending responses.
        '''

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Setup response values within json parser using TCP socket'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Infinite.json")),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (256) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 256 * (1000 - 500) = 128000 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response of ReadDataByIdentifer'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Infinite.json")),
            msg=test_step
        )

        test_step = 'Initiate ReadDataByIdentifer. Infinite Pending Response case. Check Positive Response after 256 Pending Responses'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='11 12 13 14 15 16 17 18 19 1A 1B 1C 1D 1E 1F 20',
                isPositiveResponse=1,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=255,
                maxNumOfNRC78=256
            ),
            msg=test_step
        )

    def tearDown(self):
        '''
        Test Design
        -----------
        Restore the Original configuration aradiagd__prp_class1_SWCL_flatcfg.bin file for further tests and initiate a Reset to load the Actual Configuration.
        '''
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) with original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        super().tearDown()


if __name__ == '__main__':
    unittest.main()
