# @copyright 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
'''
RoutingActivation
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
from lib.udstest import UdsTestCase



class RoutingActivation(UdsTestCase):
    def test_RoutingActivation_OemData(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that Oem Specific data is received from rb-dm in Routing Activation.

        Procedure
        ~~~~~~~~~

        The tester sends Routing Activation request to rb-dm with Oem data

        Verification
        ~~~~~~~~~~~~

        dm sends the oem specific bytes back with Routing Activation Response
        '''
        test_step = 'Update OemSpecificResponseBytes == true in target configuration'
        _src_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/OemSpecificResponseBytes/aradiagd__prp_class1_SWCL_flatcfg.bin'
        _dest_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'
        self.assertTrue(
            utils.update_ConfigFile(
                self.ssh_client,
                self.dc,
                f_oldFileName=_src_flatcfg,
                f_newFileName=_dest_flatcfg,
            ),
            msg=test_step
        )

        oemdata = 0x12345678
        test_step = 'Request Routing Activation with specific Oem data'
        self.assertTrue(super().setUp(oemdata), msg=test_step)

        test_step = 'Normal diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = 'Restore original configuration'
        self.dc.routeActRsvMfData = 0
        _src_flatcfg = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin'
        self.assertTrue(
            utils.update_ConfigFile(
                self.ssh_client,
                self.dc,
                f_oldFileName=_src_flatcfg,
                f_newFileName=_dest_flatcfg,
            ),
            msg=test_step
        )

        oemdata = 0x12345678
        test_step = 'Request Routing Activation with specific Oem data but disabled Oem specific response bytes'
        self.assertFalse(super().setUp(oemdata), msg=test_step)


if __name__ == '__main__':
    unittest.main()