########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
'''
ConfigurationUpdate
'''

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import os
import sys
import time
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))

import unittest
import pytest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
import lib.dia_startup_watcher as dia_startup_watcher

from lib.udstest import UdsTestCase, tests, MissingTestDesign

class ConfigurationUpdate(UdsTestCase):

    def setUp(self):
        super().setUp()
        test_step = 'Copy aradiagd__prp_class1_SWCL_flatcfg.bin to destination'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/ConfigurationUpdate/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (ConfigurationUpdate) successful')
        else:
           print('copying aradiagd__prp_class1_SWCL_flatcfg.bin (ConfigurationUpdate) Unsuccessful')

    @pytest.mark.skip(reason="Currently context update trigger not implemented")
    @tests('SWS_AUTOSAR_DIAGNOSTICS_EXT_00005')
    def test_ConfigurationUpdate_DID_Read(self):
        '''
        Test Design
        -----------
        To conduct the test there is need to replace the original configuration file (aradiagd__prp_class1_SWCL_flatcfg.bin)
        with the new one having DID F183 (via Context Update Trigger) as this testcase tests the behaviour of DM in case of configuration update.
        Read the DID F183 before the configuration update, NRC 0x31 is expected.
        After the configuration update, a positive response is expected.
        After the test, restore the original configuration aradiagd__prp_class1_SWCL_flatcfg.bin file for further tests.

        Goal
        ~~~~

        Validate that data is sent to the tester after the configuration update.

        Procedure
        ~~~~~~~~~

        Tester requests RDBI F183 and the application sends a positive response with 8 bytes.

        Verification
        ~~~~~~~~~~~~

        8 bytes data is received by the tester
        '''

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(
            utils.VRTE_DiagnosticSession(self.dc, session=0x01),
            msg=test_step
        )

        test_step = '0x31_DID_not_supported_by_DCM'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='31',
                isPositiveResponse=0,
                dataIdentifier='F1 83',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

        test_step = 'Trigger context update'
        self.assertTrue(
            utils.send_0xBD_ContextUpdateTrigger(self.dc),
            msg=test_step
        )

        test_step = 'Setup default'
        self.assertTrue(
            ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")),
            msg=test_step
        )

        test_step = 'Setup for UCM'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Diagnostic_session_default'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Positive response for now configured DID after configuration update.'
        self.assertTrue(
            utils.VRTE_ReadDataByIdentifier_ResponseCheck(
                self.dc,
                furtherDataIdentifier=0,
                expectedResponseOrNRC='01 01 01 01 01 01 01 01',
                isPositiveResponse=1,
                dataIdentifier='F1 83',
                hasInteractionWithApp=0,
            ),
            msg=test_step
        )

    def tearDown(self):
        test_step = 'Restore aradiagd__prp_class1_SWCL_flatcfg.bin (ConfigurationUpdate) with original Configuration'
        if os.system(f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {self.netConfig.sshPort} root@{self.netConfig.ipAddress} \"cp /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/Actual/aradiagd__prp_class1_SWCL_flatcfg.bin /opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin\"") == 0:
           print('Restoring Original configuration file successful')
        else:
           print('Restoring Original configuration file Unsuccessful')

        test_step = 'Trigger context update'
        self.assertTrue(
            utils.send_0xBD_ContextUpdateTrigger(self.dc),
            msg=test_step
        )

        super().tearDown()

if __name__ == '__main__':
    unittest.main()
