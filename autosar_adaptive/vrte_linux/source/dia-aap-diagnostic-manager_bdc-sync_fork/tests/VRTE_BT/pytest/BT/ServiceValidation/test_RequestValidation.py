########################################################################################################################
# \file
#
# \brief      BT for ServiceValidation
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
ServiceValidation - RequestValidation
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
#import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class RequestValiation(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00099')
    def test_supported_service_check(self):
        test_step = 'NRC_0x11_serviceNotSupported_send_SID_0x00_forbidden_in_ISO'
        self.assertTrue(
            utils.transmitMessage(
            self.dc,
            f_SendString             = '00',
            f_LogString              = 'Send SID 0x00 forbidden in ISO',
            f_LogEnabled             = 1,
            f_ExpectedResponseString = '7F 00 11',
            f_ecu_logical_address    = None
            ).outcome.ok
        )

        test_step = 'NRC_0x11_serviceNotSupported_send_SID_0xFF_forbidden_in_ISO'
        self.assertTrue(
            utils.transmitMessage(
            self.dc,
            f_SendString             = 'FF',
            f_LogString              = 'Send SID 0xFF forbidden in ISO',
            f_LogEnabled             = 1,
            f_ExpectedResponseString = '7F FF 11',
            f_ecu_logical_address    = None
            ).outcome.ok
        )

if __name__ == '__main__':
    unittest.main()
