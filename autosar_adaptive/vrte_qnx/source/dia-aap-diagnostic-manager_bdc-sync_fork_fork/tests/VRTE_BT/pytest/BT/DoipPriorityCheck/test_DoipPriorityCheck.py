########################################################################################################################
#
# \copyright (c) 2024 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
DoipPriorityCheck
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
import pytest
import time

sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

# from lib.udstest import UdsTestCase, tests, MissingTestDesign
from lib.udstest import UdsTestCase, tests, draft,MissingTestDesign, TEST_RESULT_PATH, _initial_file_time_stamp


class DoipPriorityCheck(UdsTestCase):
    @tests('WAVE3_DIAGNOSTICS_00006')
    def test_DoIP_Priority_Checks(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        This test case is to test Priority Control at DoIP Layer.

        Procedure
        ~~~~~~~~~

        Three different Testers (0x767 ,prio = 0), (0x787 ,prio = 0) and (0x7A7 ,prio = 0).
        Are trying to connect in respective order.
        - 0x767 is default tester and is connected first.
        - 0x787 try to connect while 0x767 is still active.
        - 0x787 try to connect after 0x767 conn is closed.
        - 0x7A7 try to connect while 0x787 is still active.

        Verification
        ~~~~~~~~~~~~
        - 0x787 connection fails in Routing Activation while 0x767 is still active.
        - 0x787 connection successful after 0x767 is closed.
        - 0x7A7 connection successful while 0x787 is still active.
        '''

        self.dc.close()
        self.assertTrue(self.dc.connect(), msg='Connect to DoIP client 0x767 successfull')

        log_file_path = TEST_RESULT_PATH/_initial_file_time_stamp/('{}.html'.format(self.id()))
        self.dc_1 = utils.createDoipClient(self.netConfig.ipAddress, self.netConfig.doipPort, 0x0787, log_file_path,port_tls=self.netConfig.doip_port_tls)

        print(self.dc_1.connect())
        self.assertFalse(self.dc_1.connect(), msg='Connect to DoIP client failed 0x787 has lower priority then exisitng 0x767')

        self.dc.close()

        self.assertTrue(self.dc_1.connect(), msg='Connect to DoIP client 0x787 successfull')

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                self.dc_1,
                dataRecord='33 22 22 22 22 00 00 00 33 33 44 00 00 00 00',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
            ),
            msg=test_step
         )

        dc_2 = utils.createDoipClient(self.netConfig.ipAddress,self.netConfig.doipPort, 0x07A7, log_file_path,port_tls=self.netConfig.doip_port_tls)

        self.assertTrue(dc_2.connect(), msg='Connect to DoIP client 0x7A7 successfull')

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_WriteDataByIdentifier_ResponseCheck(
                dc_2,
                dataRecord='44 22 22 22 22 00 00 00 33 33 44 00 00 00 00',
                expectedResponseOrNRC='',
                isPositiveResponse=1,
                dataIdentifier='F1 AD',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        dc_2.close()


if __name__ == '__main__':
    unittest.main()
