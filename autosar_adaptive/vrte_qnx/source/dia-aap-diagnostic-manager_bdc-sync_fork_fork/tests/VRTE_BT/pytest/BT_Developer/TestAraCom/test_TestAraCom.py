# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

'''
TestAraCom
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
#import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests

class TestAraCom(UdsTestCase):
    @tests()
    def test_TestAraCom(self):
        test_step = 'RDBI 0xF193 Positive_Response'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='>',
                isPositiveResponse=1,
                dataIdentifier='F1 86',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
