########################################################################################################################
# \file
#
# \brief      BT for SnapshotData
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
SnapshotData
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
import BT.ClearDtc.clear_dtc_helper as helper
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager

from lib.udstest import UdsTestCase, MissingTestDesign, tests

class SnapshotData(UdsTestCase):

    @tests('SWS_DM_00246')
    def test_SnapshotData(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that DiagnosticManager responds correctly when Snapshot Data Records exist at the time being requested.

        Procedure
        ~~~~~~~~~

        The tester prepares and sends to the DiagnosticManager a ReadDtcInformation-reportDTCSnapshotRecordByDTCNumber request,
        The request is correctly formated and has valid values.
        The DiagnosticManager response is verified to be positive and returned with correct Snapshot Data Records.

        Verification
        ~~~~~~~~~~~~

        For sent ReadDtcInformation-reportDTCSnapshotRecordByDTCNumber requests, the DiagnosticManager responses are checked to be positive with returned Snapshot Data Records.
        '''
        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Diagnostic_Session_Control-default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01), # Positive response expected
            msg=test_step
        )

        test_step = 'Cause_fail_event'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_id='0B'), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Wait_until_changing_DTC (1s)'
        self.assertTrue(utils.VRTE_SleepFor(self.dc, seconds=1), msg=test_step)

        test_step = 'Verify_Primary_SnapshotData_and_DTC_Status'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 27',
            '02 03',
            'F1 90', helper.F190_DATA,
            'F1 81', helper.F181_DATA,
            'F1 92', helper.F192_DATA,
        ])
        self.assertTrue(
            utils.VRTE_ReadDTCInformation_ResponseCheck(self.dc, reportType='04', parameter='AB CD EF FF',
                                    expectedResponseString=expected_response_string),
            msg=test_step
        )


if __name__ == '__main__':
    unittest.main()
