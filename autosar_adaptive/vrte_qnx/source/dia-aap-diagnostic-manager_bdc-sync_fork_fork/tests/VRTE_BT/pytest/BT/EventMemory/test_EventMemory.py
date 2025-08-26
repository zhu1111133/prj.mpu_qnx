# @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
EventMemory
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
from lib.udstest import UdsTestCase, tests, MissingTestDesign

class EventMemory(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00056')
    def test_EventMemory(self):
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
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='02', parameter='FF', expectedResponseString='59 02 7F 11 22 11 50 11 22 33 50 12 34 56 50>'), # ReadDTCbyStatusMask, Positive Response expected
            msg=test_step
        )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456") , msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Verify_event_status_is_TestFailedThisOperationCycle_set'
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='02', parameter='FF', expectedResponseString='59 02 7F 11 22 11 50 11 22 33 50 12 34 56 27>'), # ReadDTCbyStatusMask, Positive Response expected
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
