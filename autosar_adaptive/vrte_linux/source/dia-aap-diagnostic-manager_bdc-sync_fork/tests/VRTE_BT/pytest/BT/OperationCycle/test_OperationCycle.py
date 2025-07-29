########################################################################################################################
# \file
#
# \brief      BT for OperationCycle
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
OperationCycle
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
from lib.udstest import UdsTestCase, tests
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

class OperationCycle(UdsTestCase):

    @tests('SWS_DM_00563', 'SWS_DM_00751', 'SWS_DM_00752', 'SWS_DM_00753')
    def test_OperationCycle_Restart(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test shall indicate whether or not a diagnostic test has reported a testFailed result at any time during the current operation cycle.

        Procedure
        ~~~~~~~~~

        Clear Diagnostic Information and check that all DTCs have the status set to 0x50 or in binary 0b1010000.
        Start the operation cycle and set a failed event.
        Check that the bit 1 testFailedThisOperationCycle is set.
        Restart the operation cycle and set the same failed event again.
        Check that the bit 1 testFailedThisOperationCycle is cleared.

        Verification
        ~~~~~~~~~~~~

        The bit testFailedThisOperationCycle is set 0b101111 to indicate a failed test and then is cleared 0b1101101 when the operation cycle is restarted.

        '''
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

        test_step = 'Verify_event_status_is_initial'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                            reportType='02',
                                                            parameter='FF',
                                                            expectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                msg=test_step)

        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                            reportType='02',
                                                            parameter='FF',
                                                            expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                                    'regex(.*AB CD EF 2F.*)']),
                msg=test_step)

        test_step = 'Re-start_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_InitMonitor_status'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_verify_init(f_id='0B', f_expected_status='01'), msg=test_step )

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_reset'
        self.assertTrue(utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc,
                                                    reportType='02',
                                                    parameter='FF',
                                                    expectedResponseString=['regex(59 02 7F.*)', # ReadDTCbyStatusMask, Positive Response expected
                                                                            'regex(.*AB CD EF 6D.*)']),
        msg=test_step)

    @tests('SWS_DM_00755')
    def test_OperationCycle_Callbacks(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that the callbacks are called correctly when the Operation Cycle is restarted.

        Procedure
        ~~~~~~~~~

        We restart the Operation Cycle and verify that the callbacks are called correctly by returning a bit mask for every configured callback.

        Verification
        ~~~~~~~~~~~~

        At the moment only one callback is configured, so we verify that bit mask should be 0b00000001.

        '''
        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Start_OperationCycle_12'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step)

        test_step = 'Wait DelayTime (1s / Delay_Timer) for the callbacks to be called'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1, testerPresent=False), msg=test_step)

        test_step = 'Verify_the_bit_mask_of_the_callbacks_called'
        self.assertTrue(DiaTestAppManager(self.netConfig).operation_cycle_restart_check_callbacks(expected_callback_bit_count='01'), msg=test_step)


if __name__ == '__main__':
    unittest.main()
