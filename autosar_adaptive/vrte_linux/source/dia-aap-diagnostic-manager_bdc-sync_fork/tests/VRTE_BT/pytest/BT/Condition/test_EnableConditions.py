########################################################################################################################
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
EnableConditions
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
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, tests

class EnableConditions(UdsTestCase):
    @tests('SWS_DM_00568','SWS_DM_01095')
    def test_monitor_gets_disabled_when_controlDtcSetting_is_On_and_enableCondition_not_fulfilled_anymore(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kDisabled when ControlDTC setting ON and switching EnableCondition from ON to OFF, cause fail event and check the reported event is ignored in this case.

        Procedure
        ~~~~~~~~~

        Start with ControlDTC setting ON, EnableCondition ON.
        Set EnableCondition to OFF and ensure the initMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.

        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting ON and EnableCondition OFF and that DTC status bits are same as initial value.
                
        '''
        
        #test setup - clear DTC, set DTC on, EC on

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step)

        test_step = 'Set_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'SetCondition_state_on id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='01'), msg=test_step )


        #test run - set EC off , verify monitor state, trigger event fail, verify DTC status
        
        test_step = 'SetCondition_state_off id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='00'), msg=test_step )

        test_step = 'Wait_until_changing_monitor_state (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_disabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='15', f_expected_status='03'), msg=test_step )
        
        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)
        
    @tests('SWS_DM_00568','SWS_DM_01094')    
    def test_monitor_gets_reenabled_when_controlDtcSetting_is_On_and_enableCondition_becomes_fulfilled(self):
        
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kReenabled when ControlDTC setting ON and EnableCondition changes from OFF to ON. Cause fail event and check DTC status bits are updated.

        Procedure
        ~~~~~~~~~

        Start with ControlDTC setting ON, EnableCondition OFF.
        Set EnableCondition to ON and ensure the initMonitor status is kReenabled.
        Report a failed event and test that the DTC status bits are updated.

        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kReenabled when ControlDTC setting ON and EnableCondition changes from OFF to ON, cause fail event and check the DTC status bits are updated.
                
        '''
        
        #test setup - clear DTC, set DTC on, EC off

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step)

        test_step = 'Set_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'SetCondition_state_off id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='00'), msg=test_step )

        #test run - set EC on , verify monitor state, trigger event fail, verify DTC status

        test_step = 'SetCondition_state_on id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='01'), msg=test_step )

        test_step = 'Wait_until_changing_monitor_state (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)        

        test_step = 'verify_initMonitor_status_reenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='15', f_expected_status='02'), msg=test_step )
        
        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_event_status_failure_and_DTC_status_bit_updated'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*65 43 21 27.*)']),
                        msg=test_step)

    @tests('SWS_DM_00568','SWS_DM_01095') 
    def test_monitor_gets_disabled_when_enableCondition_is_fulfilled_and_controlDtcSetting_switches_to_Off(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kDisabled when EnableCondition ON, ControlDTC setting changes from ON to OFF, cause fail event and check the reported event is ignored in this case.

        Procedure
        ~~~~~~~~~

        Start with ControlDTC setting ON, EnableCondition ON.
        Set ControlDTC setting to OFF and ensure the initMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.

        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when EnableCondition ON, ControlDTC setting changes from ON to OFF and DTC status bits are same as initial value.
        '''

        #test setup - clear DTC, set DTC on, set EC on
        
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step)

        test_step = 'Set_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'SetCondition_state_on id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='01'), msg=test_step )

        #test run - set DTC off, verify monitor state, trigger event fail, verify DTC status 

        test_step = 'Set_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_disabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='15', f_expected_status='03'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)
        
    @tests('SWS_DM_00568','SWS_DM_01094')    
    def test_monitor_gets_reenabled_when_enableCondition_is_fulfilled_and_controlDtcSetting_switches_to_On(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kReenabled when EnableCondition ON, ControlDTC setting changes from OFF to ON, cause fail event and check the reported event is ignored in this case.

        Procedure
        ~~~~~~~~~

        Start with ControlDTC setting OFF, EnableCondition ON.
        Set ControlDTC setting to ON, ensure the initMonitor status is kReenabled.
        Report a failed event and test that the DTC status bits are updated.

        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kReenabled when ControlDTC setting changes from OFF to ON, EnableCondition is ON and DTC status bits are updated.
        '''

        #test setup - clear DTC, set EC on, set DTC off

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step)

        test_step = 'Set_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'SetCondition_state_on id 0x18/ monitor 0x15(654321)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='18', f_condState='01'), msg=test_step )

        #test run - set DTC on, verify monitor state reenabled, trigger event fail, veridy DTC status updated
        
        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (2s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2), msg=test_step)

        test_step = 'verify_initMonitor_status_reenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='15', f_expected_status='02'), msg=test_step )
        
        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='15'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_event_status_failure_and_DTC_status_bit_updated'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*65 43 21 27.*)']),
                        msg=test_step)
        
    @tests('SWS_DM_00568','SWS_DM_01095')    
    def test_monitor_gets_disabled_when_some_enableConditions_are_not_fulfilled_and_controlDtcSetting_switches_to_On(self):        
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kDisabled when switching ControlDTC setting from OFF to ON and  EnableConditions are OFF

        Procedure
        ~~~~~~~~~

        Set ControlDTC setting to OFF, cause fail event and ensure  that the DTC status bits are not updated.
        Set EnableCondition to OFF, set ControlDTC setting to ON and ensure the initMonitor status is kDisabled. Cause fail event and ensure DTC status bits are not updated.

        Verification
        ~~~~~~~~~~~~

        Set ControlDTC setting to OFF, cause fail event and verify that DTC status bits are same as initial value. 
        Set one EnableCondition to OFF, ControlDTC setting to ON and verify that the initMonitor status is kDisabled and that a failed event not does update the DTC status bits.

        '''

        #test setup - ClearDTC, DTC off
        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status_cleared'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='00'), msg=test_step )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step
        )
        
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )
 
        #test run - cause fail event verify DTC bits, switch EC off to on, DTC off to on, verify initMonitor status

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'SetCondition_state_off id 0x16/ monitor 0x0B(abcdef)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='16', f_condState='00'), msg=test_step )

        test_step = 'GetCondition_state for id 0x17/monitor 0x0B(abcdef) expect 01'
        self.assertTrue( DiaTestAppManager(self.netConfig).get_condition(f_id='17', f_expected_condState='01'), msg=test_step )


        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'verify_initMonitor_status_disabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='03'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)


    @tests('SWS_DM_00568','SWS_DM_01094','SWS_DM_01095')    
    def test_monitor_gets_reenabled_when_enableConditions_repeatedly_become_fulfilled_and_controlDtcSetting_switches_to_On(self):        
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate initMonitor status is kDisabled when ControlDTC and at least one EnableCondition settings are OFF, and that the reported event is ignored in this case.
        Validate initMonitor status is kReenabled when switching ControlDTC and both EnableConditions settings from OFF to ON, and that the reported event is not ignored in this case.

        Procedure
        ~~~~~~~~~

        Disable ControlDTC setting and EnableConditions, and ensure the initMonitor status is kDisabled.
        Report a failed event and test that the DTC status bits are not updated.
        Set one of the EnableConditions to ON and ensure the initMonitor status is still kDisabled beacuse both ControlDTC setting and the other EnableCondition are OFF.
        Report a failed event and test that the DTC status bits are not updated.
        Set the other EnableCondition to ON and ensure the initMonitor status is still kDisabled because ControlDTC setting is OFF.
        Report a failed event and test that the DTC status bits are not updated.
        Enable ControlDTC setting and ensure the initMonitor status is kReenabled.
        Report a failed event and test that DTC status bits are updated.

        Verification
        ~~~~~~~~~~~~

        Verify that initMonitor status is kDisabled when ControlDTC setting is disabled and DTC status bits are same as initial value.
        Verify that initMonitor status is kReenabled when ControlDTC setting is enabled and DTC status bits are updated as per failure reported.
                
        )'''

        test_step = 'Clear_Diagnostic_Information'
        self.assertTrue(
            utils.VRTE_ClearDiagnosticInformation(self.dc, groupOfDTC='FF FF FF'), # Clear All, Positive response expected
            msg=test_step
        )

        test_step = 'verify_initMonitor_status_cleared'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='00'), msg=test_step )

        test_step = 'Diagnostic_Session_Control-programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02), # Positive response expected
            msg=test_step
        )
        
        test_step = 'Change_ControlDTCSetting_off'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '02', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'SetCondition_state_off id 0x16/ monitor 0x0B(abcdef)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='16', f_condState='00'), msg=test_step )

        test_step = 'SetCondition_state_off id 0x17/ monitor 0x0B(abcdef)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='17', f_condState='00'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        
        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)
        
        test_step = 'verify_initMonitor_status_kDisabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='03'), msg=test_step )
        
        test_step = 'SetCondition_state_on id 0x16/ monitor 0x0B(abcdef)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='16', f_condState='01'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)


        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        test_step = 'verify_initMonitor_status_still_kDisabled_because_one condition and controlDTC is still false'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='03'), msg=test_step )

        test_step = 'SetCondition_state_on id 0x17/ monitor 0x0B(abcdef)'
        self.assertTrue( DiaTestAppManager(self.netConfig).set_condition(f_id='17', f_condState='01'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)


        test_step = 'Verify_DTCstatus_bit_update_stopped'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)
        
        test_step = 'verify_initMonitor_status_still_kDisabled_because_controlDTC is still off'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='03'), msg=test_step )

        test_step = 'Change_ControlDTCSetting_on'
        self.assertTrue(
            utils.VRTE_ControlDTCSetting(self.dc, '01', 'FF FF FF'),
            msg=test_step
        )

        test_step = 'Wait 1s (to avoid sporadically failing the test in Linux environment)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=2), msg=test_step)
       
        test_step = 'verify_initMonitor_status_kReenabled'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='02'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step )

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_event_status_failure_and_DTC_status_bit_updated'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                                    reportType='02',
                                                                    parameter='FF',
                                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                            'regex(.*AB CD EF 27.*)']),
                        msg=test_step)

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
        test_step = 'Wait 1s (to avoid sporadically failing the test in Linux environment)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=5), msg=test_step)

if __name__ == '__main__':
    unittest.main()