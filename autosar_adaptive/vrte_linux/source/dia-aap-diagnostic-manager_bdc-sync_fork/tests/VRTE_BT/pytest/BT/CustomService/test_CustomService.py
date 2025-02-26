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
CustomService
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
import pytest

sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class CustomService(UdsTestCase):

    def test_CustomService_0xBE_06(self):
        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )
        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='BE',
                dataRecord='06 00 60',
                expectedResponseOrNRC='06',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00502' , 'SWS_DM_00983', 'SB_dia_service_interfaces_vrte')
    def test_CustomService_0xBE_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for Custom service request for SID 0xBE when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0xBE and expect a positive response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a positive response with the already defined bytestream.

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='BE',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

    @tests('SWS_DM_00502' , 'SWS_DM_00983', 'SB_dia_service_interfaces_vrte')
    def test_CustomService_0xBE_0x22_conditionsNotCorrect_by_app(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for custom service request 0xBE with NRC 0x22 if the application sends a negative response with NRC 0x22.

        Procedure
        ~~~~~~~~~

        Send request for service 0xBE and expect a negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response .

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0xBE_NRC_0x22.json")),
            msg=test_step
        )

        test_step = '0x22_CustomService_0xBE_conditionsNotCorrect'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='BE',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='22',
                isPositiveResponse=0,
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    @tests('WAVE3_DIAGNOSTICS_00001' )
    def test_CustomService_0x14_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for Custom service request for SID 0x14 when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x14 and expect a positive response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a positive response with the already defined bytestream.

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x14.json")),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='14',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='0A 0B 0C 0D 0E 0F',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

    @tests('WAVE3_DIAGNOSTICS_00002' )
    def test_CustomService_0x19_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for Custom service request for SID 0x19 when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~
        Send Session change request to Extended Session.

        Send request for service 0x19 and expect a positive response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a positive response with the already defined bytestream.

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x19.json")),
            msg=test_step
        )

        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )

        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='19',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='00 01 02 03 04 05',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

    @tests('WAVE3_DIAGNOSTICS_00002' )
    def test_CustomService_0x19_Negative_Response_SessionNotSupported(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a negative response for Custom service request for SID 0x19 since 0x19 is only supported in extended session.

        Procedure
        ~~~~~~~~~

        Send request for service 0x19 and expect a negative response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a negative response since 0x19 was requested in programming session

        '''
        test_step = 'Diagnostic_session_programming'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x02),
            msg=test_step
        )

        test_step = 'NegativeResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='19',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='7F',
                isPositiveResponse=0,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )

    @tests('WAVE3_DIAGNOSTICS_00003')
    def test_CustomService_0x85_Positive_Response(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Test that DM sends a positive response for Custom service request for SID 0x85 when all the mandatory checks in DM are satisfied.

        Procedure
        ~~~~~~~~~

        Send request for service 0x85 and expect a positive response.

        Verification
        ~~~~~~~~~~~~

        The DM sends a positive response with the already defined bytestream.

        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData_0x85.json")),
            msg=test_step
        )
        test_step = 'Diagnostic_session_extended'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x03),
            msg=test_step
        )
        test_step = 'PositiveResponse'
        self.assertTrue(
            utils.VRTE_CustomService_ResponseCheck(
                self.dc,
                serviceIdentifier='85',
                dataRecord='01 02 03 04 05 06 07 08',
                expectedResponseOrNRC='0D 0E 0F',
                isPositiveResponse=1,
                hasInteractionWithApp=1,
            ),
            msg=test_step
        )
 
if __name__ == '__main__':
    unittest.main()
