########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
RoutingActivationChecks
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
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.udstest import UdsTestCase, tests , MissingTestDesign

class RoutingActivationChecks(UdsTestCase):

    @tests()
    @tests('WAVE3_DIAGNOSTICS_00005')
    def test_RoutingActivation_OemData(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that Oem Specific data is recieved from rb-dm in Routing Activation.

        Procedure
        ~~~~~~~~~

        The tester sends Routing Activation request to rb-dm with Oem data

        Verification
        ~~~~~~~~~~~~

        dm sends the oem specific bytes back with Routing Activation Response
        '''

        
        oemdata = 0xffffffff
        test_step = 'PositiveResponse'
        self.assertTrue(super().setUp(oemdata))



if __name__ == '__main__':
    unittest.main()