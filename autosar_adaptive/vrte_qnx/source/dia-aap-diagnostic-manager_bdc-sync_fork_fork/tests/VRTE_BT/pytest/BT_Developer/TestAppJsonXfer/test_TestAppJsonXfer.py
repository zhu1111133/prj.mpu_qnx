# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
TestAppJsonXfer
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import tests

class TestAppJsonXfer(unittest.TestCase):
    @tests()
    def test_TestAppJsonXfer(self):
        test_step = 'TestAppJsonXfer 14000'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
