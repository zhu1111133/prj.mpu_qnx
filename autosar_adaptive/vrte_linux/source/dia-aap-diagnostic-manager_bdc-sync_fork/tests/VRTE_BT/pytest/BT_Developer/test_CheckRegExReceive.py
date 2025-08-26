########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
Check usage of regular expression as expected response string
'''

import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent))

import pytest
import unittest
import lib.utils as utils

from lib.udstest import UdsTestCase, MissingTestDesign
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

class CheckRegExReceive(UdsTestCase):
    @MissingTestDesign()
    def test_CheckRegExReceive(self):

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'Check w/o regEx'
        self.assertTrue(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = '62 F1 8C 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 03 F0 11 0A F0 13 0A 0B 0C',),
                            msg = test_step)

        test_step = 'Check with regEx test 1'
        self.assertTrue(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = 'regex(62 F1 8C 00 02 01 .. .. 01 .. 02 .. 00 02 .. 00 02 01 00 02 01 00 02 F1 7F 00 02 01 00 02 01 00 02 01 00 02 01 01 01 F1 86 03 F0 11 0A F0 13 0A 0B 0C)',),
                            msg = test_step)

        test_step = 'Check with regEx test 2'
        self.assertTrue(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = 'regex(62 F1 8C 00 02 01 .*)'),
                            msg = test_step)

        test_step = 'Check with regEx test 3 (bad case, expect error)'
        self.assertFalse(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = 'regex(62 F1 99 00 02 01 .*)'),
                            msg = test_step)

        test_step = 'Check with regEx test 4 (list of reg ex, good case)'
        self.assertTrue(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = ['regex(62 F1 8C 00 02 01 .*)','regex(.*02 01 00 02 01.*)']),
                            msg = test_step)

        test_step = 'Check with regEx test 4 (list of reg ex, bad case)'
        self.assertFalse(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = ['regex(62 F1 99 00 02 01 .*)','regex(.*02 01 99 AA 01.*)']),
                            msg = test_step)
        test_step = 'Check with regEx test 5 (mixed reg ex with non regex in list, bad case)'
        self.assertFalse(utils.send_0x22_ReadDataByIdentifier(
                            self.dc,
                            f_Data                   =    'F1 8C F1 7F F1 86 F0 11 F0 13',
                            f_ExpectedResponseString = ['regex(62 F1 99 00 02 01 .*)','02 01 99 AA 01']),
                            msg = test_step)

if __name__ == '__main__':
    unittest.main()