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
MaxNumberOfBusyResponseInfinite
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import os
import sys
import time
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher

from lib.udstest import UdsTestCase, tests, MissingTestDesign
class MaxNumberOfBusyResponsesInfinite(UdsTestCase):
    def setUp(self):
        '''
        Test Design
        -----------
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having MaxNumberOfBusyResponse value configured to 255 as this testcase tests the behaviour of DM in case of MaxNumberOfBusyResponse set to infinite i.e. 255.
        '''
        super().setUp()
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin to destination'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/MaxNumOfBusyRespInfinite/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) successful')
        else:
          print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) Unsuccessful')

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = "Initiate a Soft reset to reload the new configuration with MaxNumberOfBusyResponse set to 255"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        test_step = "Change to extended session as DID 0xF18A is supported in that session"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

    @MissingTestDesign()
    @tests('SB_dia_coreplugin_props', 'SWS_DM_00368', 'SWS_DM_00369')
    @pytest.mark.longrunning
    def test_Maximum_number_of_busyresponses_infinite(self):
        '''
        Test Design
        -----------

        1.1. Explain the test setup and how does it meet the test objective for the test case

        Tests are designed treating DM as a black box, a diagnostic request is sent and the number of busy responses and time consumed are recorded and evaluated.
        Ethernet connection between python scripts running on PC and target running DM for virtual targets (QNX x86 in Docker Container):

        - The communication between Python Scripts and target is established using the target IP address. The python sccripts create a sockets required for communication and hence host OS Tcp/IP stack is used for communication with QNX.

        - For performing the test, a host machine running python BT scripts is required for sending UDS messages to and receiving responses from the Device Under Test (DUT), respectively. The DUT runs a QNX system with at least DM, COM and Test Application running. The Test Application and python scripts use the same JSON file which is attached to the parent Test Plan for ensuring the consistency of the Test Setup.

        - ECUTest starts and runs python scripts sending UDS messages to the DUT and expects responses from the DUT. The Test Application is not involved in the execution of the test, but it is required for "activating" the port mapping in ARA::COM for the ReadDataByIdentifier Servcie Interface. The response exepcted during this test is sent by DM after timeout configured in JSON file.

        - This test case validates behaviour of the DM when MaxNumberrOfBusyResp set to 255 i.e. Infinite. Test validates that if MaxNumberrOfBusyResp set to 255 then DM shall not send any general reject after timeout rather it will keep tranmitting Pending Responses (i.e. NRC 0x78) unless application sends Positive / Negative response.

        - To test functionality, setup() function will relace the EcuCfg file with new one having configuration value MaxNumberOfBusyResponse set to 255 and initiates Soft reset to load the new configuration. After restart, once new configuration is loaded, Timeout value is set in TestAppData_MaxNumberOfBusyResponses_Finite.json file which is sent to application using TCP socket. Timeout is calculated such that, within that timeout, DM will transmit 256 Pending responses. Test case will then initiate ReadDataByIdentifer service with DID = 0xF18A where test application will send a response after the timeout configured as per json file. Test case then validates the count of the totl pending responses (NRC 0x78) received and positive response.

        1.2. Dependencies for the test setup and how they are handled,

        The test setup relies on the configuration of the Service Interfaces using a DEXT file. The tool vrte_processor_cli is used to generate the configuration for the test setup based on the DEXT file during the compilation of the DM.

        1.3 Usage of mocks or stubs ?

        There are no mocks or stubs used in this Test Case.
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

        #Timeout calculation = (maxNumberOfRequestCorrectlyReceivedResponsePending (30) * (p2StarServerMax (5.0 * 1000) - p2StarServerMaxThreshold (0.5 * 1000))) + 50 ms
        #                    = 256 * (5000 - 500) = 1152000 ms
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
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (MaxNumOfBusyResp) with original Configuration'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('Restoring Original configuration file successful')
        else:
          print('Restoring Original configuration file Unsuccessful')

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = "Initiate a Soft reset to reload the original configuration"
        self.assertTrue(utils.testEcuReset(self.dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(self.dc.waitForClose(30), msg=test_step)

        # TODO: This should be replaced by waiting for the DoIP VehicleAnnouncement
        # We need to wait for the target to reboot before rb_dm.log file can be polled. Otherwise, old file will be polled
        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(self.dc.connect(), msg=test_step)

        test_step = "Validate if ECU Reset is successful by changing the Session"
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        super().tearDown()


if __name__ == '__main__':
    unittest.main()
