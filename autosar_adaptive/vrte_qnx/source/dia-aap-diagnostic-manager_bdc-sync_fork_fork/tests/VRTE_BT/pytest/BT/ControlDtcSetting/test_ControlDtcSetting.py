# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
ControlDtcSetting
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
from lib.udstest import UdsTestCase, tests, MissingTestDesign
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

class ControlDtcSetting(UdsTestCase):
    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_Off_ExtendedSession_WithoutDTC(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = '',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_On_ExtendedSession_WithoutDTC(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = '',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_OutOfRange_0x31_ROOR(self):
        test_step = 'CheckControlDTCSetting'
        # Extended Session
        utils.VRTE_DiagnosticSession(self.dc, session=0x03)

        self.assertTrue(
           utils.send_0x85_ControlDTCSetting(self.dc,'01 12 34 56', f_ExpectedResponseString='7F 85 31'),
           msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_incorrectMessageLengthOrInvalidFormat_0x13_IMLOIF(self):
        test_step = 'CheckControlDTCSetting'
        # Extended Session
        utils.VRTE_DiagnosticSession(self.dc, session=0x03)

        self.assertTrue(
           utils.send_0x85_ControlDTCSetting(self.dc,'01 12 34 56 78', f_ExpectedResponseString='7F 85 13'),
           msg=test_step
        )

    # Requirement [SWS_DM_00910]: fDRAFTg Support of Subfunction 0x02 (OFF)
    @MissingTestDesign()
    @tests('SWS_DM_00910')
    def test_0x85_ControlDTCSetting_Off_ExtendedSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00909]: fDRAFTg Support of Subfunction 0x01 (ON)
    @MissingTestDesign()
    @tests('SWS_DM_00909')
    def test_0x85_ControlDTCSetting_On_ExtendedSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00812')
    def test_0x85_ControlDTCSetting_NonDefault_to_Default(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate ControlDTC is re-enabled when session transition from NonDefault to
        Default session.


        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        Disable ControlDTC settings and ensure the intiMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Switch to Default Session and ensure the initMonitor status is kReenabled.
        Report a failed event and test that DTC status bits are updated.


        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled in Non Default Session and DTC status bits are same as initial value.
        Verify that initMonitor status is kReenabled when Session is changed to Default session and DTC status bits are updated as per failure reported.
        '''
        test_step = 'Diagnostic_Session_Control-Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        #------------------------------------------------------------------------------------------------------------------------

        # Extended Sessions
        test_step = 'Diagnostic_Session_Control-Extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )


        # Disable the ControlDTCSetting
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        #---------------------------------------------------------------------------------------------------------------------------

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )


        #----------------------------------------------------------------------------------------------------------------------------

        # Switch to Default Session

        test_step = 'Diagnostic_Session_Control-Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        #----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Wait 1s (time needed for transition )'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_kReenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_failure'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 27.*)']),
                        msg=test_step)

        #-----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00040')
    def test_0x85_ControlDTCSetting_NonDefault_to_same_NonDefault_and_SecurityAccess_NotRequired(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate ControlDTC is remain disabled when session transition from NonDefault to
        same NonDefault session and Security Access is not required.


        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        Disable ControlDTC settings and ensure the intiMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Switch to same Non Default Session and ensure the initMonitor status is kDisabled.
        Report a failed event and test that DTC status bits are not updated.


        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled in Non Default Session and DTC status bits are same as initial value.
        Verify that initMonitor status is kDisabled when Session is changed to same supported NonDefault session and DTC status bits are not updated.
        '''
        test_step = 'Diagnostic_Session_Control-Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        #------------------------------------------------------------------------------------------------------------------------

        # Extended Sessions
        test_step = 'Diagnostic_Session_Control-Extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )


        # Disable the ControlDTCSetting
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )


        #----------------------------------------------------------------------------------------------------------------------------

        # Switch to same Non-Default Session

        test_step = 'Diagnostic_Session_Control-Extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        #----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Wait 1s (time needed for transition )'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_isNot_kReenabled'
        self.assertFalse( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )

        #-----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00040')
    def test_0x85_ControlDTCSetting_NonDefault_to_nonSupported_NonDefault(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate ControlDTC is re-enabled when session transition from NonDefault to
        not supported NonDefault session.


        Procedure
        ~~~~~~~~~

        Switch to supported Non-Default Session
        Disable ControlDTC settings and ensure the intiMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Switch to non-supported Non Default Session and ensure the initMonitor status is kReenabled.
        Report a failed event and test that DTC status bits are updated.


        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled in Non Default Session and DTC status bits are same as initial value.
        Verify that initMonitor status is kReenabled when Session is changed to not supported NonDefault session and DTC status bits are updated as per failure reported.
        '''
        test_step = 'Diagnostic_Session_Control-Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        #------------------------------------------------------------------------------------------------------------------------

        # Extended Sessions
        test_step = 'Diagnostic_Session_Control-Extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )


        # Disable the ControlDTCSetting
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        #---------------------------------------------------------------------------------------------------------------------------

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )


        #----------------------------------------------------------------------------------------------------------------------------

        # Switch to non supported Non-Default Session

        test_step = 'Diagnostic_Session_Control-SystemSupplierSpecific'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x60), # Positive response expected
            msg=test_step
        )

        #----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Wait 1s (time needed for transition )'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_kReenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_failure'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 27.*)']),
                        msg=test_step)

        #-----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00040')
    def test_0x85_ControlDTCSetting_NonDefault_to_same_NonDefault_with_SecurityAccess(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate ControlDTC is re-enabled when session transition from NonDefault session with security access required to
        same NonDefault session.


        Procedure
        ~~~~~~~~~

        replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin) with new one having ControlDTC Service with secuirity access required.
        Switch to Non Default Session.
        Disable ControlDTC settings and ensure the intiMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Switch to Same Non Default Session and ensure the initMonitor status is kReenabled.
        Report a failed event and test that DTC status bits are updated.


        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled in Non Default Session and DTC status bits are same as initial value.
        Verify that initMonitor status is kReenabled when Session is changed to NOnDefault session and DTC status bits are updated as per failure reported.
        '''

        # copy the edited config file with ControlDTC service with AP_Comb_0003 to the target
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin (ControlDTCSecaLev1) to destination'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ControlDTCSecaLev1/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        exit_status, _, _ = utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

        #-----------------------------------------------------------------------------------------------------------------------

        test_step = 'Diagnostic_Session_Control-Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='00'), msg=test_step )

        #------------------------------------------------------------------------------------------------------------------------

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        # Extended Sessions
        test_step = 'Diagnostic_Session_Control-Extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(self.dc, secLevel=0x01, keyValue=key),
            msg=test_step
        )

        # Disable the ControlDTCSetting
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        #---------------------------------------------------------------------------------------------------------------------------

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='03'), msg=test_step )


        #----------------------------------------------------------------------------------------------------------------------------

        # Switch to same Non-Default Session

        test_step = 'Diagnostic_Session_Control-Edxtended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03), # Positive response expected
            msg=test_step
        )

        #----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Wait 1s (time needed for transition )'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_kReenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef", f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef") , msg=test_step )

        test_step = 'Verify_event_status_failure'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 27.*)']),
                        msg=test_step)

        #-----------------------------------------------------------------------------------------------------------------------------

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        #-----------------------------------------------------------------------------------------------------------------------------
        # copy the Actual config file back to the target
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (ControlDTCSecaLev1) with original configuration'
        ssh_cmd = 'cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        utils.exec_ssh_command_blocking(self.ssh_client, ssh_cmd)
        if exit_status != 0:
            self.assertTrue(False, msg=test_step)

        test_step = 'Restart daemon'
        self.assertTrue(utils.restartDaemon(self.ssh_client, self.dc), msg=test_step)

if __name__ == '__main__':
    unittest.main()
