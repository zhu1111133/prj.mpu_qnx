########################################################################################################################
# \file
#
# \brief      BT for ServiceValidation
#
# \details
#
# \component  Diagnostics
#
# \ingroup    tests/VRTE
#
# \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ServiceValidation
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import os
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher

from lib.udstest import UdsTestCase, tests, TEST_RESULT_PATH, _initial_file_time_stamp

from lib.doip_low_level_if import doip
from lib.doip_low_level_if import doipclient

class ServiceValidation(UdsTestCase):

    @classmethod
    def setUpClass(cls):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Replace the original configuration file (DIA__prp_class1_SWCL_nodeData.bin) with configuration having active ServiceValidation.

        Procedure
        ~~~~~~~~~

        Copy over config with active ServiceValidation to target and restart target to get the new config in effect.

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
            flashcedereEnv=False,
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

        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (Service Validation Enabled) to destination'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ServiceValidationEnabled/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Service Validation Enabled) successful')
        else:
           print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (Service Validation Enabled) Unsuccessful')

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x03), msg=test_step)

        test_step = "Initiate a Soft reset to reload the new configuration with activate Manufacturer/Supplier validation."
        self.assertTrue(utils.testEcuReset(cls.g_dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(cls.g_dc.waitForClose(30), msg=test_step)

        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(cls.g_dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(cls.g_dc.connect(), msg=test_step)

        test_step = "Change to extended session as DID 0xF18A is supported in that session"
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x03), msg=test_step)



    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859')
    def test_Manufacturer_Validation_Invalid_SID_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Manufacturer validation.
        The application response is verified to be negative and have NRC 0x86 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x86 (as configured).
        '''
        print('>>> test_Manufacturer_Validation_Invalid_SID_Rejected_With_Negative_Response <<<')
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )


        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Manufacturer validation rejected for invalid SID_0xFF (forbidden_in_ISO) with NRC 0x86'
        self.assertTrue(
            utils.transmitMessage(
            self.dc,
            f_SendString             = 'FF',
            f_LogString              = 'Send SID 0xFF forbidden in ISO',
            f_LogEnabled             = 1,
            f_ExpectedResponseString = '7F FF 86',
            f_ecu_logical_address    = None
            ).outcome.ok
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859')
    def test_Manufacturer_Validation_NotAllowed_SID_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Manufacturer validation.
        The application response is verified to be negative and have NRC 0x86 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x86 (as configured).
        '''
        print('>>> test_Manufacturer_Validation_NotAllowed_SID_Rejected_With_Negative_Response <<<')

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Manufacturer validation rejected for service TransferData(0x36) (allowed only in programming session with SECA_LEV_2) with NRC 0x86'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='86',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859')
    def test_Manufacturer_Validation_RDBI_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Manufacturer validation.
        The application response is verified to be negative and have NRC 0x86 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x86 (as configured).
        '''
        print('>>> test_Manufacturer_Validation_RDBI_Rejected_With_Negative_Response <<<')

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Manufacturer validation rejected for invalid DID'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='FF FF',
                expectedResponseOrNRC='86',
                isPositiveResponse=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='01',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Manufacturer validation rejected for valid DID'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='86',
                isPositiveResponse=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859', 'SWS_DM_00770', 'SWS_DM_00771', 'SWS_DM_00772', 'SWS_DM_00773', 'SWS_DM_00774', 'SWS_DM_00775', 'SWS_DM_00776', 'SWS_DM_00777')
    def test_Supplier_Validation_Invalid_SID_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Supplier validation.
        The application response is verified to be negative and have NRC 0x11.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x11.
        '''
        print('>>> test_Supplier_Validation_Invalid_SID_Rejected_With_Negative_Response <<<')

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='02',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Supplier validation rejected for invalid SID_0xFF (forbidden_in_ISO) with NRC 0x86'
        self.assertTrue(
            utils.transmitMessage(
            self.dc,
            f_SendString             = 'FF',
            f_LogString              = 'Send SID 0xFF forbidden in ISO',
            f_LogEnabled             = 1,
            f_ExpectedResponseString = '7F FF 11',
            f_ecu_logical_address    = None
            ).outcome.ok
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859', 'SWS_DM_00770', 'SWS_DM_00771', 'SWS_DM_00772', 'SWS_DM_00773', 'SWS_DM_00774', 'SWS_DM_00775', 'SWS_DM_00776', 'SWS_DM_00777')
    def test_Supplier_Validation_NotAllowed_SID_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Supplier validation.
        The application response is verified to be negative and have NRC 0x7F.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x7F.
        '''
        print('>>> test_Supplier_Validation_NotAllowed_SID_Rejected_With_Negative_Response <<<')

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='02',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Supplier validation rejected for service TransferData(0x36) (allowed only in programming session with SECA_LEV_2) with NRC 0x86'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='7F',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00857', 'SWS_DM_00858', 'SWS_DM_00859', 'SWS_DM_00770', 'SWS_DM_00771', 'SWS_DM_00772', 'SWS_DM_00773', 'SWS_DM_00774', 'SWS_DM_00775', 'SWS_DM_00776', 'SWS_DM_00777')
    def test_Supplier_Validation_RDBI_Rejected_With_Negative_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special requests which is supposed to be rejected
        by the application's Supplier validation.
        The application response is verified to be negative and have NRC 0x87 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative and have NRC 0x87 (as configured).
        '''
        print('>>> test_Supplier_Validation_RDBI_Rejected_With_Negative_Response <<<')

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='02',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Supplier validation rejected for invalid DID'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='FF FF',
                expectedResponseOrNRC='87',
                isPositiveResponse=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 02',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Enable test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='02',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )
        test_step = 'Supplier validation rejected for valid DID'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='87',
                isPositiveResponse=0,
            ),
            msg=test_step
        )
        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 02',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00860')
    def test_Manufacturer_Validation_Rejected_With_No_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that no response responses are received from the application in case of rejected Manufacturer validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special ReadDataByIdentifier request which is supposed to not pass
        Manufactuer validation from the application.
        The application response is NoProcessingNoResponse.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NoProcessingNoResponse.
        '''
        print('>>> test_Manufacturer_Validation_Rejected_With_No_Response <<<')
        test_step = 'Change test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='03',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Manufacturer Validation rejected with no response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='',
                f_ResponseExpected=False
            ),
            msg=test_step
        )

        test_step = 'Sleep for 3s without Tester Present'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False), msg=test_step)

        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='07 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_DM_00860', 'SWS_DM_00770', 'SWS_DM_00771', 'SWS_DM_00772', 'SWS_DM_00773', 'SWS_DM_00774', 'SWS_DM_00775', 'SWS_DM_00776', 'SWS_DM_00777')
    def test_Supplier_Validation_Rejected_With_No_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that no response responses are received from the application in case of rejected Supplier validation.

        Procedure
        ~~~~~~~~~

        The tester prepares the RoutineControl and sends to the Diagnostic Manager special request which is supposed to not pass
        Supplier validation from the application.
        The application response is NoProcessingNoResponse.

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NoProcessingNoResponse.
        '''
        print('>>> test_Supplier_Validation_Rejected_With_No_Response <<<')
        test_step = 'Change test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='04',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Supplier Validatio rejected with no response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='',
                f_ResponseExpected=False
            ),
            msg=test_step
        )

        test_step = 'Sleep for 3s without Tester Present'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=3, testerPresent=False), msg=test_step)

        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='07 07',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )


    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00001')
    def test_Manufacturer_Validation_Rejected_With_Timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Manufacturer Validation.

        Procedure
        ~~~~~~~~~

        The tester prepares RoutineControl and sends to the Diagnostic Manager special request which is supposed to not pass
        Manufacturer validation from the application.
        The application response is verified to be negative and have NRC 0x10 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative response and have NRC 0x10 (as configured).
        '''
        print('>>> test_Manufacturer_Validation_Rejected_With_Timeout <<<')
        test_step = 'Change test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='05',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Manufacturer Validation rejected with timeout'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='10',
                isPositiveResponse=0
            ),
            msg=test_step
        )

        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 FF',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00001')
    def test_Supplier_Validation_Rejected_With_Timeout(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that negative responses are received from the application in case of rejected Supplier Validation.

        Procedure
        ~~~~~~~~~

        The tester prepares RoutineControl and sends to the Diagnostic Manager special request which is supposed to not pass
        Supplier validation from the application.
        The application response is verified to be negative and have NRC 0x10 (as configured).

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be negative response and have NRC 0x10 (as configured).
        '''
        print('>>> test_Supplier_Validation_Rejected_With_Timeout <<<')
        test_step = 'Change test case using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='06',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Supplier Validation rejected with timeout'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                dataIdentifier='F1 8A',
                expectedResponseOrNRC='10',
                isPositiveResponse=0
            ),
            msg=test_step
        )

        test_step = 'Check confirmation result using RoutineControl'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='03',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='',
                expectedResponseOrNRC='02 02',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

    @tests('SWS_DM_00368')
    def test_Supplier_Validation_Maximum_Busyresponses_Session(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that when application is processing the suplier/manufacturer validation for 10 02 , rb-dm doesnt cancel the conversation and return NRC10.

        Procedure
        ~~~~~~~~~

        Service Validation waits for 30s when 10 02 is sent due to which rb-dm sends out NRC78 .

        Verification
        ~~~~~~~~~~~~

        The application response is checked to be NRC 0x10 (General Reject) after the configured timeout.

        '''
        self.assertTrue(
            utils.send_GenerateTrace(self.dc, identifier='07'),
            msg = 'send_GenerateTrace'
        )

        test_step = "Diagnostic Session Control -Programming"
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='10',
                dataRecord='02',
                expectedResponseOrNRC='02 >',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
                countNRC78=True,
                minNumOfNRC78=5,
                maxNumOfNRC78=7
            ),
            msg=test_step
        )

        test_step = "Wait 5s to give the Test Application time for complete request"
        self.assertTrue(utils.VRTE_SleepFor(self.dc, 5, testerPresent=False), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

    @classmethod
    def tearDownClass(cls):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Restore the original configuration aradiagd__prp_class1_SWCL_flatcfg.bin (Service Validation Enabled).

        Procedure
        ~~~~~~~~~

        Copy over original config to target and restart target to get the original config in effect.

        Verification
        ~~~~~~~~~~~~

        -
        '''
        self = cls()
        print('\n>>> tearDownClass <<< g_dc=', cls.g_dc)

        test_step = 'Restore original configuration'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('Restoring Original configuration file successful')
        else:
           print('Restoring Original configuration file unsuccessful')

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x03), msg=test_step)

        test_step = "Initiate a Soft reset to reload the original configuration"
        self.assertTrue(utils.testEcuReset(cls.g_dc, in_reset_type= '03', expectedNRC='00'), msg=test_step)

        test_step = "Validate that ECU Reset request is under process. Diagnostic Session Control - default, Expect ResponsePending as request will not be accepted."
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x01, f_ExpectedResponseString='7F 10 78', f_ignoreTimeout=True), msg=test_step)

        test_step = "As DM will be restarted, wait for the closing of the DoIP connection"
        self.assertTrue(cls.g_dc.waitForClose(30), msg=test_step)

        test_step = "Wait 10s to give the VM time for restart"
        self.assertTrue(utils.VRTE_SleepFor(cls.g_dc, 10, testerPresent=False), msg=test_step)

        test_step = "Wait for rb-dm and test app to be ready"
        self.assertTrue(dia_startup_watcher.waitForStartupOfSwBinUnderTest(self.netConfig))

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(cls.g_dc.connect(), msg=test_step)

        test_step = "Validate if ECU Reset is successful by changing the Session"
        self.assertTrue(utils.VRTE_DiagnosticSession(cls.g_dc, session=0x03), msg=test_step)

        super().tearDownClass()


if __name__ == '__main__':
    unittest.main()
