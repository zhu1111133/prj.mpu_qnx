########################################################################################################################
#
# \copyright (c) 2023 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
TesterPresentFunctional
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import time
import pytest
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests

class TesterPresentFunctional(UdsTestCase):
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_222983')
    #@pytest.mark.skip(reason="Skipping this test for Now,will be resolved with Problem WI 7065.")
    def test_TesterPresent_Functional(self):
        '''
        Test Design
        -----------

        1.1.  Tests are carried out by using Python scripts that address the requests to DM on a Virtual machine and are Physically-addressed

        Tester Present 3E 00 used and is functionally addressed. SPR bit is set to 1. Subsequent diagnostic session change requests are sent to check the keep-alive logic.

        1.2. Dependencies for the test setup and how they are handled,

        1.3 Usage of mocks or stubs ?
        '''
        test_step = 'Diagnostic Session Control - extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )
        test_step = 'Tester_present_positive_resp- Functionally-addressed with SPR bit set'
        # Positive response suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000,f_ResponseExpected=False),
        )
        test_step = 'Diagnostic Session Control - default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01, f_ecu_logical_address=0xE000), # Positive response expected
            msg=test_step
        )
        test_step = 'Tester_present_positive_resp- Functionally-addressed with SPR bit set'
        # Positive response suppressed
        self.assertTrue(
            utils.VRTE_TesterPresent(self.dc, f_SendString='3E 80', f_ecu_logical_address=0xE000,f_ResponseExpected=False),
        )

       

if __name__ == '__main__':
    unittest.main()
