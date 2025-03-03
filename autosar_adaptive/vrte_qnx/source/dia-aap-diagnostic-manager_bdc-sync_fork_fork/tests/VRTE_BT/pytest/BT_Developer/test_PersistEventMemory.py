# @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
Call of utility function for persisting the event memory immediately.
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

class PersistEventMemory(UdsTestCase):
    def test_PersistEventMemory(self):
        UdsIf(self.dc).SVC_BB_Utility.send_persist_error_memory()

if __name__ == '__main__':
    unittest.main()
