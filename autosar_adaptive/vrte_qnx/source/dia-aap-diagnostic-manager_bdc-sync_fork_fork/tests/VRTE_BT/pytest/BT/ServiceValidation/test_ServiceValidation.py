# @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ServiceValidation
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
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from pathlib import PurePosixPath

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

        if(not self.g_dc.connect()):
            return False

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.g_dc, session=0x03), msg=test_step)

        test_step = 'Reset test case to default'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.g_dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.g_dc, session=0x01), msg=test_step)

        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (Service Validation Enabled) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ServiceValidationEnabled/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)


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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)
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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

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
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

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
        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00042', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00043', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00044', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00045', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00046', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00047', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00048', 'SWS_AUTOSAR_DIAGNOSTICS_EXT_00049')
    def test_MetaInfo_Context_Diagnostic_Communication_for_ServiceValidation(self):
        '''
        Test Design
        -----------
        Goal
        ~~~~
        Test that the meta information of diagnostic Communication context is successfully forwarded to service  validation applications.

        Procedure
        ~~~~~~~~~
        Enable the meta information logging in service validation application using routinne control.
        Send another routine control request which will call the Validate and Confirmation calls of service validation interface.
        Disable the meta information logging.
        Read the logged information from the test app log to obtain the meta information.
        Verification
        ~~~~~~~~~~~~
        The meta information of diagnostic Communication context is passed to the application is same ase expected.
        '''
        log_file = PurePosixPath(f'/tmp/RbdiagServiceValidationTestApp.log')

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        countBeforeValidate = utils.search_for_string(self.ssh_client, log_file, string="ServiceValidationAppl::Validate MetaInfo: ")
        countBeforeConfirm = utils.search_for_string(self.ssh_client, log_file, string="ServiceValidationAppl::Confirmation MetaInfo: ")

        test_step = 'Get the meta info from log and erase the meta info using RC'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='07',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        countAfterValidate = utils.search_for_string(self.ssh_client, log_file, string="ServiceValidationAppl::Validate MetaInfo: ")
        countAfterConfirm = utils.search_for_string(self.ssh_client, log_file, string="ServiceValidationAppl::Confirmation MetaInfo: ")

        # [context, kSA, kTA, kTAType, kRequestHandle, kLocalIP, kLocalPort, kRemoteIP, kRemotePort, kDtc(not relevant for diagnostic communication context)]
        expectedMetaInfo = ['1', '0767', '0747', 'PHYS', '*', '192.168.115.20', '13400', '*', '*', '*']

        test_step = "Check that there are two occurrences of Validate and Confirmation each for manufacturer and supplier validation"
        self.assertEqual((countAfterValidate-countBeforeValidate), 2, msg=test_step)
        self.assertEqual((countAfterConfirm-countBeforeConfirm), 2, msg=test_step)

        logResult = utils.read_text_file(self.ssh_client, log_file)

        test_step = "Check that meta information for both manufacturer and supplier validation are as expected"
        self.assertTrue(
            DiaTestAppManager(self.netConfig).use_count_to_read_string(logResult, ["ServiceValidationAppl::Validate MetaInfo: ", " received!"], countAfterValidate-1, expectedMetaInfo),
            msg=test_step
        )
        self.assertTrue(
            DiaTestAppManager(self.netConfig).use_count_to_read_string(logResult, ["ServiceValidationAppl::Validate MetaInfo: ", " received!"], countAfterValidate, expectedMetaInfo),
            msg=test_step
        )

        test_step = "Check that meta information for both manufacturer and supplier validation confirmation are as expected"
        self.assertTrue(
            DiaTestAppManager(self.netConfig).use_count_to_read_string(logResult, ["ServiceValidationAppl::Confirmation MetaInfo: ", " received!"], countAfterConfirm-1, expectedMetaInfo),
            msg=test_step
        )
        self.assertTrue(
            DiaTestAppManager(self.netConfig).use_count_to_read_string(logResult, ["ServiceValidationAppl::Confirmation MetaInfo: ", " received!"], countAfterConfirm, expectedMetaInfo),
            msg=test_step
        )

        test_step = "MetaInfo Erased"
        try:
            utils.wait_for_string(self.ssh_client, log_file, string="The MetaInfo Successfully Erased", timeout=7.0, time_between_checks=0.333)
        except TimeoutError:
            test_result = "String not found!"
            self.assertTrue(False, msg=test_result)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

    def tearDown(self):
        print("\nclosing socket")
        self.dc.close()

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

        test_step = "Reconnect the DoIP connection"
        self.assertTrue(cls.g_dc.connect(), msg=test_step)

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.g_dc, session=0x03), msg=test_step)

        test_step = 'Reset test case to default'
        self.assertTrue(
            utils.VRTE_RoutineControl_ResponseCheck(
                self.g_dc,
                routineControlType='01',
                Routine_Identifier='F0 0C',
                routineControlOptionRecord='00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0
                ),
            msg=test_step
        )

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.g_dc, session=0x01), msg=test_step)

        test_step = 'Restore original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, cls.g_dc), msg=test_step)
        super().tearDownClass()


if __name__ == '__main__':
    unittest.main()
