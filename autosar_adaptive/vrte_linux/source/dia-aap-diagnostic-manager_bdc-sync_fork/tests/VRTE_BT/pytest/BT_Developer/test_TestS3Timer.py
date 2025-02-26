########################################################################################################################
#
# \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
TestS3Timer
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent))

import pytest
import unittest
from lib.uds_if.uds_if import UdsIf
import lib.utils as utils

from lib.udstest import UdsTestCase, MissingTestDesign

class TestS3Timer(UdsTestCase):
    @MissingTestDesign()
    def test_S3Timer(self):

        # create high level interface to diagnostic manager (dm)
        dm = UdsIf(self.dc)

        test_step = 'Diagnostic_Session_Control_Programming'
        self.assertTrue(
            # Positive response expected
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        # wait 2 seconds without tester present
        dm.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=2, testerPresent = False)

        # request in state Active
        dm.SVC_BA_SetTraceContext.get_threadinfo()


if __name__ == '__main__':
    unittest.main()
