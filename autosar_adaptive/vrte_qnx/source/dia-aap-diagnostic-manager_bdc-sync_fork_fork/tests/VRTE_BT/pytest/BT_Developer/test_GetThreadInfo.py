# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
GetThreadInfo
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent))

import unittest
from lib.uds_if.uds_if import UdsIf

from lib.udstest import UdsTestCase

class GetThreadInfo(UdsTestCase):
    def test_GetThreadInfo(self):

        # create high level interface to diagnostic manager (dm)
        dm = UdsIf(self.dc)

        # initiate trace for thread info
        dm.SVC_BA_SetTraceContext.get_threadinfo()


if __name__ == '__main__':
    unittest.main()
