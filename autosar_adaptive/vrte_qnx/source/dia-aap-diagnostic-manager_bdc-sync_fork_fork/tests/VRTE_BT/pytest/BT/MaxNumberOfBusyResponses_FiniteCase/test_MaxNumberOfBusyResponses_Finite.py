# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
MaxNumberOfBusyResponseFinite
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
from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp
from lib.doip_low_level_if import doipclient

class MaxNumberOfBusyResponsesFinite(UdsTestCase):

    @classmethod
    def setUpClass(cls):
        '''
        Test Design
        -----------
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having p2StarServerMax configured to 1s to speed up the test.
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

        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/MaxNumOfBusyRespFinite/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)


    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_RDBI(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for ReadDataByIdentifier is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to response to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application ReadDataByIdentifier request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'General Reject After Timeout'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_RDBI_DefaultSession(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for ReadDataByIdentifier is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to respond to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application ReadDataByIdentifier request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'General Reject After Timeout'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_RDBI_ExtendedSession(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for ReadDataByIdentifier is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to respond to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application ReadDataByIdentifier request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'General Reject After Timeout'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                dataIdentifier='F1 8A',
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)

        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_StartRoutine(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for RoutineControl is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to response to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application RoutineControl request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")), msg=test_step)

        test_step = 'Switch to Diagnostic Extended Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Sending Start Routine Request'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc, routineControlType='01',
                Routine_Identifier='F0 0D',
                routineControlOptionRecord='01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10 01 02 03 04 05 06 07 08 09 10',
                expectedResponseOrNRC='10',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)
        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

        test_step = 'Switch to Diagnostic Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_EcuReset(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for EcuReset is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to response to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application EcuReset request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")), msg=test_step)

        test_step = 'Switch to Diagnostic Extended Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'Sending ECUReset Request - General Reject After Timeout'
        self.assertTrue(
            utils.testEcuReset(
                self.dc,
                in_reset_type= '01',
                expectedNRC='10',
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)
        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

        test_step = 'Switch to Diagnostic Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_DM_00368', 'SWS_DM_00369', 'SWS_DM_00277', 'SWS_DM_00278')
    def test_Maximum_number_of_busyresponses_SecurityAccess(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that service handler for SecurityAccess is cancelled when maximum number of NRC 0x78 reaches the configured number

        Procedure
        ~~~~~~~~~

        The tester prepares a timeout value larger than the configured maximum number of NRC 0x78 for the application to response to Diagnostic Manager.
        This timeout is added in json file and transferred to TestApplication using SendTimeoutFromJson() function.
        The tester sends to the application SecurityAccess request with correct format and valid value.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        Result of VRTE_CheckCancellationStatus() match expected values:
            f_IsCanceledStatus_1 == 0x01
            f_SetNotifierCalled_1 == 0x01
        '''

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")), msg=test_step)

        test_step = 'Switch to Diagnostic Extended Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (31) * (p2StarServerMax (1.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 31 * (1000 - 500) = 15500 ms
        # This timeout is added in json file which is extracted and transferred to TestApplication using SendTimeoutFromJson() function.
        test_step = 'Setup timeout for response'
        self.assertTrue(
            ConfigUpdater.SendTimeoutFromJsonToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_MaxNumberOfBusyResponses_Finite.json")),
            msg=test_step
        )

        test_step = 'Reset_CancellationStatus'
        self.assertTrue(utils.VRTE_ResetCancellationStatus(self.netConfig), msg=test_step)

        test_step = 'Check if Cancellation status is reset'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = 'ee',
                f_SetNotifierCalled_1 = 'ee',
            ), msg=test_step
        )

        test_step = 'SecurityAccess getSeed - General Reject After Timeout'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='10',
                countNRC78=True,
                minNumOfNRC78=29,
                maxNumOfNRC78=30
            ),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)
        test_step = 'Check if Cancellation status is set to true'
        self.assertTrue(
            utils.VRTE_CheckCancellationStatus(
                f_netConfig           = self.netConfig,
                f_IsCanceledStatus_1  = '01',
                f_SetNotifierCalled_1 = '01',
            ), msg=test_step
        )

        test_step = 'Switch to Diagnostic Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)


    @classmethod
    def tearDownClass(cls):
        '''
        Test Design
        -----------
        Restore the Original configuration aradiagd__prp_class1_SWCL_flatcfg.bin file for further tests and initiate a Reset to load the Actual Configuration.
        '''
        self = cls()
        print('\n>>> tearDownClass <<< g_dc=', cls.g_dc)

        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) with original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)

        super().tearDownClass()


if __name__ == '__main__':
    unittest.main()
