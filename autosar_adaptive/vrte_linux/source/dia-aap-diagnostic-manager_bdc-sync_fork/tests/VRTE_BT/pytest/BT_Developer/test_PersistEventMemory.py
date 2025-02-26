########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
Call of utility function for persisting the event memory immediately.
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

from lib.udstest import UdsTestCase, MissingTestDesign

class PersistEventMemory(UdsTestCase):
    @MissingTestDesign()
    @pytest.mark.skip(reason="DeveloperScript")
    def test_PersistEventMemory(self):
        UdsIf(self.dc).SVC_BB_Utility.send_persist_error_memory()

if __name__ == '__main__':
    unittest.main()
