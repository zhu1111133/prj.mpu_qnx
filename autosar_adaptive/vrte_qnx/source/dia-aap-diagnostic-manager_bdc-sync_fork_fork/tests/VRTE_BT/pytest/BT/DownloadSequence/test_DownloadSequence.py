########################################################################################################################
#
# \copyright  (c) 2021 Robert Bosch GmbH
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#
########################################################################################################################
'''
Download Sequence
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
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class DownloadSequence(UdsTestCase):
    @MissingTestDesign()
    @tests('SWS_DM_00128' ,'SWS_DM_00137', 'SWS_DM_00869')
    def test_Download_Sequence_Positive_Responses(self):
        test_step = 'Setup1'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'Setup2'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(
                pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = "Diagnostic_session_programming"
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'UnlockSecurityLevel'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.VRTE_UnlockSecurityLevel(
                self.dc, secLevel=0x02, keyValue=key),
            msg=test_step
        )

        test_step = "0x34_Request_Download"
        self.assertTrue(
            utils.VRTE_RequestDownload_ResponseCheck(
                self.dc,
                dataFormatIdentifier='00',
                addressAndLengthFormatIdentifier='05',
                memorySpecification='00 00 00 00 00',
                expectedResponseOrNRC='30 00 01 F4',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = '0x36_TransferData_1'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='01',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x36_TransferData_2'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='02',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x36_TransferData_3'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='03',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x36_TransferData_4'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='04',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x36_TransferData_5'
        self.assertTrue(
            utils.VRTE_TransferData_ResponseCheck(
                self.dc,
                blockSequenceCounter='05',
                transferRequestParameterRecord='00 00 00 00 00 00 00 00 00 00',
                expectedResponseOrNRC='00',
                isPositiveResponse=1,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = '0x37_TransferExit'
        record = ""
        self.assertTrue(
            utils.VRTE_TransferExit_ResponseCheck(
                self.dc,
                transferRequestParameterRecord=record,
                expectedResponseOrNRC='0',
                isPositiveResponse=1,
                hasInteractionWithApp=0),
            msg=test_step
        )

        test_step = 'Diagnostic Session Control - Default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )


if __name__ == '__main__':
    unittest.main()
