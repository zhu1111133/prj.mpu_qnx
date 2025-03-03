########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ControlDtcSetting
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
from lib.udstest import UdsTestCase, tests, MissingTestDesign

class ControlDtcSetting(UdsTestCase):
    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_Off_ExtendedSession_WithoutDTC(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = '',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_On_ExtendedSession_WithoutDTC(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = '',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_OutOfRange_0x31_ROOR(self):
        test_step = 'CheckControlDTCSetting'
        # Extended Session
        utils.VRTE_DiagnosticSession(self.dc, session=0x03)

        self.assertTrue(
           utils.send_0x85_ControlDTCSetting(self.dc,'01 12 34 56', f_ExpectedResponseString='7F 85 31'),
           msg=test_step
        )

    # Requirement [SWS_DM_00229]: Support of UDS service ControlDTCSetting (0x85)
    @MissingTestDesign()
    @tests('SWS_DM_00229')
    def test_0x85_ControlDTCSetting_incorrectMessageLengthOrInvalidFormat_0x13_IMLOIF(self):
        test_step = 'CheckControlDTCSetting'
        # Extended Session
        utils.VRTE_DiagnosticSession(self.dc, session=0x03)

        self.assertTrue(
           utils.send_0x85_ControlDTCSetting(self.dc,'01 12 34 56 78', f_ExpectedResponseString='7F 85 13'),
           msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    @MissingTestDesign()
    @tests('SWS_DM_00444')
    def test_0x85_ControlDTCSetting_Off_DefaultSession(self):
        test_step = 'CheckControlDTCSetting'
        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x01,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = False
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    @MissingTestDesign()
    @tests('SWS_DM_00444')
    def test_0x85_ControlDTCSetting_On_DefaultSession(self):
        test_step = 'CheckControlDTCSetting'
        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x01,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = False,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    @MissingTestDesign()
    @tests('SWS_DM_00444')
    def test_0x85_ControlDTCSetting_Off_ProgrammingSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x02,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    @MissingTestDesign()
    @tests('SWS_DM_00444')
    def test_0x85_ControlDTCSetting_On_ProgrammingSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x02,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    # Requirement [SWS_DM_00230]: Check for supported subfunctions
    # Requirement [SWS_DM_00910]: fDRAFTg Support of Subfunction 0x02 (OFF)
    @MissingTestDesign()
    @tests('SWS_DM_00444','SWS_DM_00230','SWS_DM_00910')
    def test_0x85_ControlDTCSetting_Off_ExtendedSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00444]: Check Support of UDS service ControlDTCSetting (0x85) in active session
    # Requirement [SWS_DM_00230]: Check for supported subfunctions
    # Requirement [SWS_DM_00909]: fDRAFTg Support of Subfunction 0x01 (ON)
    @MissingTestDesign()
    @tests('SWS_DM_00444','SWS_DM_00230','SWS_DM_00909')
    def test_0x85_ControlDTCSetting_On_ExtendedSession(self):
        test_step = 'CheckControlDTCSetting'

        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_Session                        = 0x03,
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00445]: Check Support of UDS service ControlDTCSetting (0x85) on active security level
    @MissingTestDesign()
    @tests('SWS_DM_00445')
    def test_0x85_ControlDTCSetting_Off_SecurityAccessEnabled(self) :
        test_step = 'CheckControlDTCSetting'
        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_EnableSecurityAccess           = True, # contains implicit ExtendedSession
               f_ControlDTCSettingOn            = False,
               f_ExpectErrorMemoryEntry         = False,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

    # Requirement [SWS_DM_00445]: Check Support of UDS service ControlDTCSetting (0x85) on active security level
    @MissingTestDesign()
    @tests('SWS_DM_00445')
    def test_0x85_ControlDTCSetting_On_SecurityAccessEnabled(self) :
        test_step = 'CheckControlDTCSetting'
        self.assertTrue(
            utils.VRTE_CheckControlDTCSetting(
               self.netConfig,
               self.dc,
               f_DTC                            = 'FF FF FF',
               f_EnableSecurityAccess           = True, # contains implicit ExtendedSession
               f_ControlDTCSettingOn            = True,
               f_ExpectErrorMemoryEntry         = True,
               f_ExpectControlDTCSettingSuccess = True,
            ),
            msg=test_step
        )

if __name__ == '__main__':
    unittest.main()
