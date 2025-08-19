# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

"""
ClearDtc
The meaning of the status bits which are checked throughout the following tests is as follows:
   kTestFailed                         = 0x01, ///< bit 0: TestFailed
   kTestFailedThisOperationCycle       = 0x02, ///< bit 1: TestFailedThisOperationCycle
   kPendingDTC                         = 0x04, ///< bit 2: PendingDTC
   kConfirmedDTC                       = 0x08, ///< bit 3: ConfirmedDTC
   kTestNotCompletedSinceLastClear     = 0x10, ///< bit 4: TestNotCompletedSinceLastClear
   kTestFailedSinceLastClear           = 0x20, ///< bit 5: TestFailedSinceLastClear
   kTestNotCompletedThisOperationCycle = 0x40, ///< bit 6: TestNotCompletedThisOperationCycle
   kWarningIndicatorRequested          = 0x80  ///< bit 7: WarningIndicatorRequested

Mapping of ITC-DTC:
   ITC 1: DTC 0x112211 confirmationThreshold: 1
   ITC 2: DTC 0x112233 confirmationThreshold: 1
   ITC 3: DTC 0x123456 confirmationThreshold: 2
   ITC 4: DTC 0x321654 confirmationThreshold: not defined (will get default value of 1)
   ITC 5: DTC 0xABCDEF confirmationThreshold: 1
   ITC 6: DTC 0xBBCCDD confirmationThreshold: 1
   ITC 7: DTC 0xBCDEFA confirmationThreshold: 1
   ITC 8: DTC 0xCDEFAB confirmationThreshold: 1
   ITC 9: DTC 0xEFABCD confirmationThreshold: 1
"""

# Make sure our lib is on the path.
# Detection based on relative location to this file => if you move the lib folder in relation to the test scripts you
# need to change the following lines in order for the standalone test execution to still work.
import pathlib
import sys
sys.path.append(str(pathlib.Path(__file__).resolve().parent.parent.parent))
import unittest
import lib.utils as utils
import lib.test_app_manager.ConfigUpdater as ConfigUpdater
from lib.test_app_manager.dia_test_app_manager import DiaTestAppManager
from lib.udstest import UdsTestCase, tests, MissingTestDesign
from lib.dia_dem_log_master_file import DemLogMasterFile
import lib.dtc_helper as helper
from lib.uds_if.uds_if import UdsIf

class ClearDtc(UdsTestCase):
    def __init__(self, *args, **kwargs):
        """
        constructor

        """
        helper.DiagnosticEventDatabase.init_diagnostic_event_database()
        super().__init__(*args, **kwargs)

    def setUp(self):
        '''
        Ensure we have an operation cycle active and a clean EventMemory
        - clear ALL EventMemories
        - Restart Operation Cycle
        '''

        # setup DoIP Client
        super().setUp()

        self.search_string_snapshot = "Failed to read DID F190. Filling the missing data with padding. NRC: 10"
        self.search_string_padding1 = "pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint8_t. Filling the missing data with padding. NRC: 10"
        self.search_string_padding1s = "pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_sint8_t. Filling the missing data with padding. NRC: 10"
        self.search_string_padding2 = "pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint16_t. Filling the missing data with padding. NRC: 10"
        self.search_string_padding4 = "pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint32_t. Filling the missing data with padding. NRC: 10"
        self.search_string_paddinga = "pDataElement_EDRN2_Typed_Interface_array_uint8. Filling the missing data with padding. NRC: 10"
        self.search_string_padding_traces = "Filling the missing data with padding."

        self.log_file = pathlib.PurePosixPath('/tmp') / 'rb_dm2.log'

        # Run preparation steps
        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 000'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 255'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF FF' ), msg = test_step )

        ## Check if we reset everything
        # Subfunction 03 (ReportSnapshotIdentification): Answer: no DTCs, no RecNo, no Records
        test_step = 'ReadDTC subfunction 03 -- we expect no DTCs, no RecNo, no Records'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'03',f_ExpectedResponseString='59 03'), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect for all DTC status 0x50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation( self.dc,'02 FF',
                                                f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                                                msg=test_step)

        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart( f_id = '12' ), msg = test_step )

    def tearDown(self):
        '''
        Ensure we have a clean EventMemory at the end of this test.
        - clear ALL EventMemories
        '''
        print("tearDown")
        ##
        ## Clear Event Memory after the test
        ##
        test_step = 'ClearDTC'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF', f_ExpectedResponseString = '54' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 000'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF 00' ), msg = test_step )

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory 255'
        self.assertTrue( utils.send_0x14_ClearDiagnosticInformation( self.dc, f_Data = 'FF FF FF FF' ), msg = test_step )

        ## Check if we reset everything
        # Subfunction 03 (ReportSnapshotIdentification): Answer: no DTCs, no RecNo, no Records
        test_step = 'ReadDTC subfunction 03 -- we expect no DTCs, no RecNo, no Records'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'03',f_ExpectedResponseString='59 03'), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect for all DTC status 0x50'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation( self.dc,'02 FF',
                                                f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                                                msg=test_step
        )

        # tear down DoIP Client
        super().tearDown()

    @tests('SWS_DM_00213','SWS_DM_00883', 'SWS_DM_00217')
    @MissingTestDesign()
    def test_0x14_ClearDtc_TestPendingDTC_positive(self):
        '''
        positive case for PendingDTC bit
        Report failed
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.ReStart()
        Read back the Pending Status Bit (expect a "1")
        Report passed
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.Restart()
        Read back the Pending Status Bit (expect a "0")
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)
        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Now the main part of the test starts. Cause_fail_event_for_DTC_123456 == ITC 3'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x24 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 24.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is back to false for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect status 0x60 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 60.*)',
                                                                                    ]),
                        msg=test_step)

    @tests('SWS_DM_00213','SWS_DM_00883', 'SWS_DM_00217')
    @MissingTestDesign()
    def test_0x14_ClearDtc_TestPendingDTC_negative_1(self):
        '''
        negative case for PendingDTC bit
        Report failed
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.ReStart()
        Read back the Pending Status Bit (expect a "1")
        Report failed
        Read back the Pending Status Bit (expect a "1")
        Report passed
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.Restart()
        Read back the Pending Status Bit (expect a "1")
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Now the main part of the test starts. Cause_fail_event_for_DTC_123456 == ITC 3'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02 also for the new operation cycle)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that confirmed and DTCPending is set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        # 0x2F for DTC == 12 34 56
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02 also for the new operation cycle)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x2E for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 2E.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect status 0x6C for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 6C.*)',
                                                                                    ]),
                        msg=test_step)

    @tests('SWS_DM_00213','SWS_DM_00883', 'SWS_DM_00217')
    @MissingTestDesign()
    def test_0x14_ClearDtc_TestPendingDTC_negative_2(self):
        '''
        negative case for PendingDTC bit
        Report failed
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.ReStart()
        Read back the Pending Status Bit (expect a "1")
        OperationCycle.Restart()
        Read back the Pending Status Bit (expect a "1")
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Now the main part of the test starts. Cause_fail_event_for_DTC_123456 == ITC 3'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        # We restart the Operation Cycle and expect that DTCPending is still set for ITC 3 (DTC 0x123456)
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect status 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

    # Requirement [SWS_DM_00162]: Support of UDS service ClearDtc (0x14)
    @tests('SWS_DM_00905','SWS_DM_00162', 'SWS_DM_00148', 'SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_01037', 'SWS_DM_00154')
    def test_0x14_ClearDtc(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly.
        Also clear errors and check that no snapshot or extended data is present in the persistent memory anymore.

        Verification
        ~~~~~~~~~~~~

        The ITC 4 (DTC 0x321654) has no confirmation threshold defined. So the default confirmation threshold of 1 should be applied.
        This is required by SWS_DM_01037.
        '''
        uds_if = UdsIf(self.dc)
        folder_name = "0001-demPrimary"

        # dem.log and master file have to either exist both or none of them should exist. For security reasons this could be ensured with the following command.
        # However, this is not really needed and just kept for information.
        # test_step = F'remove {folder_name} file initially'
        # command: "rm -rf /opt/vrte/dia-diagnostic-manager/per/var/user_data/{folder_name} && exit 0 || exit 1"
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(uds_if.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=0x01), msg=test_step)

        # Test if 0001-demPrimary/master file already exists. It should exist, because ClearDTC had been called before.
        test_step = 'Check that 0001-demPrimary/master file exists'
        masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name)
        self.assertTrue(masterfile_after_clear.is_initialized(), msg=test_step)

        test_step = 'Check that 0001-demPrimary/master file only contains cleared DTCs'
        print(f"len {masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {masterfile_after_clear.get_printable_content()}")
        self.assertTrue(masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(uds_if.SVC_10_DiagnosticSessionControl.VRTE_DiagnosticSession(session=0x03), msg=test_step)

        '''
        # TODO: Not sure if this is needed. At least it does not help to get results for 0xF192 which was the intention of GetSeed and SendKey
        test_step = 'SecurityAccess - getSeed success'
        self.assertTrue(
            utils.securityAccess_GetSeed(
                self.dc,
                secLevel=0x01,
                expectedNRC='00'),
            msg=test_step
        )

        test_step = 'SecurityAccess - sendKey success'
        key = '01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08 01 02 03 04 05 06 07 08'
        self.assertTrue(
            utils.securityAccess_SendKey(
                self.dc,
                secLevel=0x01,
                keyValue=key,
                expectedNRC='00'),
            msg=test_step
        )
		'''

        test_step = 'GenerateFakeErrorEntry for DTC which is not connected to snapshot data and which has no explicit confirmationThreshold'
        # Since confirmationThreshold is not defined explicitly, we can test if the default value of 1 is taken ('SWS_DM_01037')
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x321654_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after adding fake error: {catResult2.get_printable_content()}")
        self.assertFalse(masterfile_after_clear.has_same_content(catResult2), msg=test_step)

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertFalse(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ReadDTC which should include an error entry for the unconnected DTC'
        self.assertTrue(uds_if.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*32 16 54 2F.*)',
                                                                                    ]),
                        msg=test_step)

        # We need to restart the Operation Cycle
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is not connected to snapshot data'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x321654_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is not connected to snapshot data'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x321654_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'ReadDTC which should include an error entry for the unconnected DTC'
        self.assertTrue(uds_if.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*32 16 54 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(uds_if.SVC_14_ClearDTC.send_0x14_ClearDiagnosticInformation('FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Check that cleared file is same as initial cleared file'
        catResult3 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"catResult after second ClearDTC: {catResult3.get_printable_content()}")
        self.assertTrue (masterfile_after_clear.has_same_content(catResult3), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x112233_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(uds_if.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                     'regex(.*32 16 54 50.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")
        self.assertFalse (masterfile_after_clear.has_same_content(catResult2), msg=test_step)

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR2_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(uds_if.SVC_14_ClearDTC.send_0x14_ClearDiagnosticInformation('FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'Check that cleared file is same as initial cleared file'
        catResult3 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"catResult after second ClearDTC: {catResult3.get_printable_content()}")
        self.assertTrue (masterfile_after_clear.has_same_content(catResult3), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(uds_if.SVC_19_ReadDTC.send_0x19_ReadDTCInformation('02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataWithoutF190DtcInformation.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        Also EDR1 is not parameterized and should get 8 padding values (0xFF).
        EDR2 has a missing u8 array. Therefore 2 padding values should be filled at the end of EDR2.
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        # dem.log and master file have to either exist both or none of them should exist. For security reasons this could be ensured with the following command.
        # However, this is not really needed and just kept for information.
        # test_step = F'remove {folder_name} file initially'
        # command: "rm -rf /opt/vrte/dia-diagnostic-manager/per/var/user_data/{folder_name} && exit 0 || exit 1"
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutF190DtcInformation.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutF190DtcInformation.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("padding_result_snapshot_before=", padding_result_snapshot_before)
        print("padding_result_a_before=", padding_result_a_before)
        print("padding_result_4_before=", padding_result_4_before)
        print("padding_result_2_before=", padding_result_2_before)
        print("padding_result_1_before=", padding_result_1_before)
        print("padding_result_1s_before=", padding_result_1s_before)
        print("paddingResultsBefore=", paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("padding_result_snapshot_after: ", padding_result_snapshot_after)
        print("padding_result_a_after: ", padding_result_a_after)
        print("padding_result_4_after: ", padding_result_4_after)
        print("padding_result_2_after: ", padding_result_2_after)
        print("padding_result_1_after: ", padding_result_1_after)
        print("padding_result_1s_after: ", padding_result_1s_after)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 5)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after > padding_result_a_before)   # one new occurrence from EDR2
        self.assertTrue(padding_result_4_after > padding_result_4_before)   # one new occurrence from EDR1
        self.assertTrue(padding_result_2_after > padding_result_2_before)   # one new occurrence from EDR1
        self.assertTrue(padding_result_1_after > padding_result_1_before)   # one new occurrences from EDR1
        self.assertTrue(padding_result_1s_after > padding_result_1s_before) # one new occurrences from EDR1

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 01 and 02 have padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 FF FF FF FF FF FF FF FF.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        EDR1_PADDING_LIST = [0xFF for i in range(8)]
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST = helper.EXTENDED_DATA_EDR2_LIST.copy()
        # uint16 value is missing in config. I.e. list[1] and list[2] need to be overwritten with padding values
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[6] = 0xFF
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[7] = 0xFF
        print (F190_PADDING_LIST)
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [EDR1_PADDING_LIST, EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues_Usecase1(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataWithoutEDRN1_F1AA.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        EDR1 has 4 data elements of fixed size, all 4 data elements value not available in the test app, test app returns NRC and should get 8 padding values (0xFF).
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutEDRN1_F1AA.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutEDRN1_F1AA.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("paddingResultsBefore=",paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 4)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after == padding_result_a_before)
        self.assertTrue(padding_result_4_after > padding_result_4_before) # one new occurrence from EDR1
        self.assertTrue(padding_result_2_after > padding_result_2_before) # one new occurrence from EDR1
        self.assertTrue(padding_result_1_after > padding_result_1_before) # one new occurrences from EDR1
        self.assertTrue(padding_result_1s_after > padding_result_1s_before) # one new occurrences from EDR1

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 01 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 FF FF FF FF FF FF FF FF.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD BB BB.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        EDR1_PADDING_LIST = [0xFF for i in range(8)]
        print (F190_PADDING_LIST)
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [EDR1_PADDING_LIST, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues_Usecase2(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataEDRN2_Typed_Array.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        EDR2 has 4 data elements of fixed size, typed array uint8 data element size is greater than configured MaxDataElementSize and should get 2 padding values (0xFF).
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN2_Typed_Array.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN2_Typed_Array.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("paddingResultsBefore=",paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 1)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after > padding_result_a_before) # one new occurrence from EDR2
        self.assertTrue(padding_result_4_after == padding_result_4_before)
        self.assertTrue(padding_result_2_after == padding_result_2_before)
        self.assertTrue(padding_result_1_after == padding_result_1_before)
        self.assertTrue(padding_result_1s_after == padding_result_1s_before)

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 02 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 AA BB BB CC CC CC CC DD.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        print (F190_PADDING_LIST)
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST = helper.EXTENDED_DATA_EDR2_LIST.copy()
        # typed array uint8 value is mismatch with the response length. I.e. list[1] and list[2] need to be overwritten with padding values
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[6] = 0xFF
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[7] = 0xFF
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues_Usecase3(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataWithoutEDRN2_Typed_Array.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        EDR2 has 4 data elements of fixed size, typed array uint8 data element value not available in the test app, test app returns NRC and should get 2 padding values (0xFF).
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutEDRN2_Typed_Array.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithoutEDRN2_Typed_Array.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("paddingResultsBefore=",paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 1)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after == padding_result_a_before + 1) # one new occurrence from EDR2
        self.assertTrue(padding_result_4_after == padding_result_4_before)
        self.assertTrue(padding_result_2_after == padding_result_2_before)
        self.assertTrue(padding_result_1_after == padding_result_1_before)
        self.assertTrue(padding_result_1s_after == padding_result_1s_before)

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)


        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 02 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 AA BB BB CC CC CC CC DD.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        print (F190_PADDING_LIST)
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST = helper.EXTENDED_DATA_EDR2_LIST.copy()
        # typed array uint8 value is missing. I.e. list[1] and list[2] need to be overwritten with padding values
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[6] = 0xFF
        EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST[7] = 0xFF
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, EXTENDED_DATA_EDR2_PARTLY_PADDED_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues_Usecase4(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataEDRN1_GenericData_uint16_LessBytes.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        EDR1 has 4 data elements of fixed size, one data element value from the test app is lesser than the configured size, and should get padding values (0xFF).
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN1_GenericData_uint16_LessBytes.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN1_GenericData_uint16_LessBytes.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("paddingResultsBefore=",paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 1)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after == padding_result_a_before)
        self.assertTrue(padding_result_4_after == padding_result_4_before + 1)
        self.assertTrue(padding_result_2_after == padding_result_2_before)
        self.assertTrue(padding_result_1_after == padding_result_1_before)
        self.assertTrue(padding_result_1s_after == padding_result_1s_before)

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 01 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 AA BB BB FF FF FF FF DD.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD BB BB.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        print (F190_PADDING_LIST)
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST = helper.EXTENDED_DATA_EDR1_LIST.copy()
        # typed vector value mismatch with configured size. I.e. list[3] list[4] list[5] and list[6] need to be overwritten with padding values
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[3] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[4] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[5] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[6] = 0xFF
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_00969','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_SetErrorCodeWithPaddingValues_Usecase5(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly, especially that the correct number
        of padding values (0xFF) is filled if data cannot be accessed.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly including padding values.

        Verification
        ~~~~~~~~~~~~

        TestAppDataEDRN1_GenericData_uint16_MoreBytes.json does not contain information for DTC 0xF190. This should provoke 17 padding values (0xFF).
        EDR1 has 4 data elements of fixed size, one data element value from the test app is greater than the configured size, and should get padding values (0xFF).
        Additionally a warning trace "fill the missing data with the padding value 0xFF" should be found in rb-dm2.log for snapshot data
        and for extended data.
        These strings are searched backwards in the file.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN1_GenericData_uint16_MoreBytes.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataEDRN1_GenericData_uint16_MoreBytes.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log before writing an error entry to memory'
        padding_result_snapshot_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_before = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        paddingResultsBefore = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        print("paddingResultsBefore=",paddingResultsBefore)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data (01)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x112233_Event"), msg=test_step)

        uds_if = UdsIf(self.dc)

        uds_if.SVC_3E_TesterPresent.VRTE_SleepFor(seconds=1)

        test_step = 'Determine number of padding traces "fill the missing data with the padding value 0xFF" in rb_dm2.log after writing an error entry to memory and check if this number increased'
        paddingResultsAfter = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding_traces)
        padding_result_snapshot_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_snapshot)
        padding_result_a_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_paddinga)
        padding_result_4_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding4)
        padding_result_2_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding2)
        padding_result_1_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1)
        padding_result_1s_after = utils.search_for_string(self.ssh_client, self.log_file, self.search_string_padding1s)
        print("paddingResultsAfter: ", paddingResultsAfter)
        self.assertTrue(paddingResultsAfter > paddingResultsBefore + 1)
        self.assertTrue(padding_result_snapshot_after > padding_result_snapshot_before)
        self.assertTrue(padding_result_a_after == padding_result_a_before)
        self.assertTrue(padding_result_4_after == padding_result_4_before + 1)
        self.assertTrue(padding_result_2_after == padding_result_2_before)
        self.assertTrue(padding_result_1_after == padding_result_1_before)
        self.assertTrue(padding_result_1s_after == padding_result_1s_before)

        test_step = 'Persist data'
        self.assertTrue(helper.persist_error_memory(self.dc, self.ssh_client), msg=test_step)

        test_step = 'Check that file contains error entry'
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")

        test_step = 'ReadDTC which should include an error entry'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*11 22 33 2F.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC snapshot data and check that F190 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'04 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 04 11 22 33 2F.*)',
                                                                                     'regex(.*F1 90 FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF FF.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'ReadDTC extended data and check that extended data for 01 has padding information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'06 11 22 33 FF',
                                                           f_ExpectedResponseString=['regex(59 06 11 22 33 2F.*)',
                                                                                     'regex(.*01 AA BB BB FF FF FF FF DD.*)',
                                                                                     'regex(.*05 FE AC DC.*)',
                                                                                     'regex(.*02 AB CC CC CC CC DD BB BB.*)',
                                                                                    ]),
                        msg=test_step)

        F190_PADDING_LIST = [0xFF for i in range(17)]
        print (F190_PADDING_LIST)
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST = helper.EXTENDED_DATA_EDR1_LIST.copy()
        # typed vector value mismatch with configured size. I.e. list[3] list[4] list[5] and list[6] need to be overwritten with padding values
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[3] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[4] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[5] = 0xFF
        EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST[6] = 0xFF
        snapshots = [(0xF190, F190_PADDING_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [EXTENDED_DATA_EDR1_PARTLY_PADDED_LIST, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00905','SWS_DM_01087','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154')
    def test_0x14_ClearDtc_TestTriggerAfterTwoOccurrences(self):
        '''
        The ITC 3 (DTC 0x123456) has a confirmation threshold of 2. This means that after the first generated error entry,
        only one failure entry will be present. After the second generated error entry, there will be a failure entry and a confirmed entry.
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # Collect information from master file
        test_step = 'Check that file only contains cleared DTCs'
        # Note that the subprocess command does not work in docker, if shell=True is not used.
        masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {masterfile_after_clear.get_printable_content()}")
        self.assertTrue(masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        ## Retrigger failed --> but we will not see an change in the status since we only want to increase trip counter once a operation cycle
        #
        #
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        test_step = 'Check that file contains error entry (only failed entry, no confirmed entry)'
        # Collect information from master file
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)

        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")
        lenCatResult2 = catResult2.get_content_len()
        self.assertTrue(masterfile_after_clear.get_content_len() < lenCatResult2)

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        ## Retrigger failed --> but now we want to see a confirmed status
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x2F for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 2F.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        test_step = 'Check that file contains error entry for failed and confirmed section'
        # Collect information from master file
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")
        self.assertTrue(lenCatResult2 < catResult2.get_content_len(), msg=test_step)

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR2_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        ## Expect confirm but not failed this operation cycle
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 6D.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)


    @MissingTestDesign()
    @tests('SWS_DM_00213')
    def test_0x14_ClearDtc_TestSinceLastClearBitsTrigger(self):
        '''
        Test the bits testNotCompletedSinceLastClear, testFailedSinceLastClear and testNotCompletedThisOperationCycle
        Note that these bits are already partially tested by other tests, but here we add tests which handle a PASSED after a ClearDTC
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GeneratePass for DTC which is connected to snapshot data 02)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        # Now bits 4 and 6, i.e. 0x10 and 0x40 should disappear
        test_step = 'ReadDTC subfunction 02 -- we expect that the DTC 0x123456 is gone'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(?!(( [0-9A-F]{2}){4})* 12 34 56))'),
                        msg=test_step)

        # We need to restart the Operation Cycle. Confirmed bit will still not be set, because the confirmationThreshold is not passed
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        # Now bit 6, i.e. 0x40 should be present again
        test_step = 'ReadDTC subfunction 02 -- we expect 0x40 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 40.*)',
                                                                                    ]),
                        msg=test_step)

        # set everything back to original status
        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)


    @MissingTestDesign()
    @tests('SWS_DM_00213','SWS_DM_00218','SWS_DM_00883')
    def test_0x14_ClearDtc_TestConfirmedBitTrigger(self):
        '''
        The ITC 3 (DTC 0x123456) has a confirmation threshold of 2. This means that after the first generated error entry,
        only one failure entry will be present. After the second generated error entry, there will be a failure entry and a confirmed entry.
        Note that only the first part of SWS_DM_00883 is tested here.
        '''
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)

        ## Retrigger failed --> but we will not see a change in the status since we only want to increase trip counter once a operation cycle
        #
        #
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        # We need to restart the Operation Cycle. Confirmed bit will still not be set, because the confirmationThreshold is not passed
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x24 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 24.*)',
                                                                                    ]),
                        msg=test_step)

        # We need to restart the Operation Cycle
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x60 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 60.*)',
                                                                                    ]),
                        msg=test_step)

        ## Retrigger failed --> we will not see a confirmation bit, because the TripCounter has been reset to 0
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x65 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        ## Retrigger failed --> but now we want to see a confirmed status. Note that we do not need an operation cycle restart anymore
        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 0x2F: error, 0x27: error.
        test_step = 'ReadDTC subfunction 02 -- we expect 0x27 for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 27.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        ##
        #
        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info
        test_step = 'ReadDTC subfunction 02 -- we expect 0x6D for DTC 0x123456'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                    ]),
                        msg=test_step)
        #
        ##

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @tests('SWS_DM_00905','SWS_DM_01085', 'SWS_DM_00154', 'SWS_DM_00148', 'SWS_DM_01086','SWS_DM_00151','SWS_DM_00152','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00895')
    def test_0x14_ClearDtc_TestTriggerSnapshotRecordStorageConfiguredWithAndWithoutUpdate_ChangeSnapshotDataAfterTwoFakedErrors(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that snapshot data and extended data is persisted and cleared correctly.

        Procedure
        ~~~~~~~~~

        Set some errors and check that snapshot data and extended data is persisted correctly.
        Also clear errors and check that no snapshot or extended data is present in the persistent memory anymore.

        Verification
        ~~~~~~~~~~~~

        Test that data is only collected in case of first error and not overwritten in case of second error if update flag is not set.
        Test that data is overwritten if update flag is set.
        sequence: fail, fail, snapshotdata changes, pass, fail, fail
        Note that only the configured part is tested here
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # Collect information from master file
        test_step = 'Check that 0001-demPrimary/master file only contains cleared DTCs'
        masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {masterfile_after_clear.get_printable_content()}")
        self.assertTrue(masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'Check that file contains error entry and updated snapshot information for test TEST-FAILED, but not for the CONFIRMED'
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        masterfile_after_first_fake_error = DemLogMasterFile(self.ssh_client, folder_name)
        len_of_masterfile_after_first_fake_error = masterfile_after_first_fake_error.get_content_len()
        print(f"len {masterfile_after_first_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_after_first_fake_error.get_printable_content()}")
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_after_first_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)
        masterfile_after_second_fake_error = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {masterfile_after_second_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_after_second_fake_error.get_printable_content()}")

        print( "len_of_masterfile_after_first_fake_error == " + str( len_of_masterfile_after_first_fake_error ) + "  < len masterfile_after_second_fake_error == " + str( masterfile_after_second_fake_error.get_content_len() ) )
        self.assertTrue(len_of_masterfile_after_first_fake_error < masterfile_after_second_fake_error.get_content_len(), msg=test_step)
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_after_second_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        # We need to restart the Operation Cycle to reset the pending bit
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        # We need to restart the Operation Cycle to reset the pending bit
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Load other json file with different snapshot content for DTC 0xF190)'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")), msg=test_step)
        F190_DATA_LIST_AFTER_UPDATE = [0x38, 0x37, 0x37, 0x36, 0x36, 0x35, 0x35, 0x34, 0x34, 0x33, 0x33, 0x32, 0x32, 0x31, 0x31, 0x30, 0x30]

        test_step = 'GenerateFakeErrorEntry twice for DTC which is connected to snapshot data 02)'
        # since we need two test-failed after each other and only check the file after the second one, we can avoid the extra persist and waiting times
        # by calling monitor_request_cause_fail_event instead of helper.generateFakeErrorEntryAndPersistData
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 2F: error.
        test_step = 'ReadDTC'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 2F.*)',
                                                                                    ]),
                        msg=test_step)

        # the following command could be used to see the snapshot data which is provided via ReadDTC. Note that it will fail, because the expected result is wrong by intention
        #self.assertTrue(
        #    utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
        #    msg=test_step
        #)

        test_step = 'Check that file contains error entry and updated snapshot information'
        # Collect information from master file
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")
        self.assertFalse(masterfile_after_clear.has_same_content(catResult2))

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF190, F190_DATA_LIST_AFTER_UPDATE), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST_AFTER_UPDATE]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that updated snapshot information is present for test TEST-FAILED, but not for CONFIRMED'
        # 01 03 means CONFIRMED, 3 snapshots
        # 02 03 means TEST-FAILED, 3 snapshots
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString=['regex(59 04 12 34 56 2F 01 03 F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38.*)',
                                                                                                           'regex(.*02 03 F1 90 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30.*)']),
            msg=test_step
        )

        # Test content of file against expectation to see that there are exactly 3 snapshots and that the order is correct (record number 1 before record number 2)
        self.assertRegex(
            catResult2.get_printable_content(),
            r'^(50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 )*2f 00 03 02 00 02 00 00 00 00 00 00 00 01 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 0d 0e 0f 02 03 04 05 06 07 08 09 0a 0b 0c 01 02 02 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 01 02 03 02 03 04 05 06 07 08 09 00 01 02 01 02 00 03 00 00 00 00 00 00 00 01 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 99 bb bb cc cc cc cc dd 02 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 ab cc cc cc cc dd bb bb 05 01 00 00 00 00 00 00 00 03 00 00 00 00 00 00 00 de ac dc 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00( 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00)*$',
            msg=test_step
        )

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        # Collect information from master file
        test_step = 'Read masterfile and check that it only contains cleared content'
        catResult3 = DemLogMasterFile(self.ssh_client, folder_name)
        self.assertTrue(catResult3.contains_only_cleared_dtc(), msg=test_step)

        self.assertRegex(
            catResult3.get_printable_content(),
            r'(50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 ?)+$',
            msg=test_step
        )


    @tests('SWS_DM_00905','SWS_DM_01085', 'SWS_DM_00154', 'SWS_DM_00148', 'SWS_DM_01086','SWS_DM_00151','SWS_DM_00152','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00895')
    def test_0x14_ClearDtc_TestTriggerSnapshotRecordStorageConfiguredWithAndWithoutUpdate_ChangeExtendedDataAfterTwoFakedErrors(self):
        '''
        Test Design
        -----------

        Goal
        ~~~~

        Validate that extended data is persisted and cleared correctly.

        Procedure
        ~~~~~~~~~

        Set some errors and check that extended data is persisted correctly.
        Also clear errors and check that no extended data is present in the persistent memory anymore.

        Verification
        ~~~~~~~~~~~~

        Test that data is only collected in case of first error and not overwritten in case of second error if update flag is not set.
        Test that data is overwritten if update flag is set.
        sequence: fail, fail, extended data changes, pass, fail, fail
        '''
        folder_name_primary = "0001-demPrimary"
        folder_name_user_defined000 = "0001-demUser000"
        folder_name_user_defined255 = "0001-demUser255"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # Collect information from master file
        test_step = 'Check that 0001-demPrimary/master file only contains cleared DTCs'
        primary_masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name_primary)
        print(f"len {primary_masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {primary_masterfile_after_clear.get_printable_content()}")
        self.assertTrue(primary_masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Check that 0001-demUser000/master file only contains cleared DTCs'
        user_defined000_masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name_user_defined000)
        print(f"len {user_defined000_masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {user_defined000_masterfile_after_clear.get_printable_content()}")
        self.assertTrue(user_defined000_masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Check that 0001-demUser255/master file only contains cleared DTC 0xcdefab'
        user_defined255_masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name_user_defined255)
        print(f"len {user_defined255_masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {user_defined255_masterfile_after_clear.get_printable_content()}")
        self.assertTrue(user_defined255_masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        '''
        DTC: 0xbcdefa ITC 7
        ExtendedDataRecord_1 (TEST-FAILED, update true) + ExtendedDataRecord_3 (confirmed, update false)
        Belongs to user defined memory 000

        DTC: 0x123456 ITC 3
        ExtendedDataRecord_1 + ExtendedDataRecord_2 (confirmed, update false)
        Belongs to primary memory

        DTC: 0xcdefab ITC 8
        ExtendedDataRecord_4 (TEST-FAILED, update true)
        Belongs to user defined memory 255
        '''


        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02, ExtendedDataRecord_1 and ExtendedDataRecord_2)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_1 and ExtendedDataRecord_3)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xbcdefa_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_4)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0xcdefab_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'Check that primary memory file contains error entry and updated snapshot information for test TEST-FAILED, but not for the CONFIRMED'
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        masterfile_after_first_fake_error = DemLogMasterFile(self.ssh_client, folder_name_primary)
        len_of_masterfile_primary_after_first_fake_error = masterfile_after_first_fake_error.get_content_len()
        print(f"len {masterfile_after_first_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_after_first_fake_error.get_printable_content()}")
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_after_first_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that user-defined memory 000 file contains error entry and updated extended data information for test TEST-FAILED, but not for the CONFIRMED'
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF17F, helper.F17F_DATA_LIST), (0xF010, helper.F010_PADDING_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST]
        user_defined000_masterfile_after_first_fake_error = DemLogMasterFile(self.ssh_client, folder_name_user_defined000)
        len_of_masterfile_user_defined000_after_first_fake_error = user_defined000_masterfile_after_first_fake_error.get_content_len()
        print(f"len {user_defined000_masterfile_after_first_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {user_defined000_masterfile_after_first_fake_error.get_printable_content()}")
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = user_defined000_masterfile_after_first_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that user-defined memory 255 file contains error entry and updated extended data information for test TEST-FAILED, but not for the CONFIRMED'
        snapshots = [(0xF191, helper.F191_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR4_LIST]
        user_defined255_masterfile_after_first_fake_error = DemLogMasterFile(self.ssh_client, folder_name_user_defined255)
        len_of_masterfile_user_defined255_after_first_fake_error = user_defined255_masterfile_after_first_fake_error.get_content_len()
        print(f"len {user_defined255_masterfile_after_first_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {user_defined255_masterfile_after_first_fake_error.get_printable_content()}")
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = user_defined255_masterfile_after_first_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_1 and ExtendedDataRecord_3)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xbcdefa_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_4)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xcdefab_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_1 and ExtendedDataRecord_3)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xbcdefa_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_4)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xcdefab_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_1 and ExtendedDataRecord_3)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0xbcdefa_Event"), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to ExtendedDataRecord_4)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0xcdefab_Event", f_net_config=self.netConfig), msg=test_step)

        masterfile_primary_after_second_fake_error = DemLogMasterFile(self.ssh_client, folder_name_primary)
        print(f"len {masterfile_primary_after_second_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_primary_after_second_fake_error.get_printable_content()}")

        print( "len_of_masterfile_primary_after_first_fake_error == " + str( len_of_masterfile_primary_after_first_fake_error ) + "  < len masterfile_primary_after_second_fake_error == " + str( masterfile_primary_after_second_fake_error.get_content_len() ) )
        self.assertTrue(len_of_masterfile_primary_after_first_fake_error < masterfile_primary_after_second_fake_error.get_content_len(), msg=test_step)
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_primary_after_second_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        masterfile_user_defined000_after_second_fake_error = DemLogMasterFile(self.ssh_client, folder_name_user_defined000)
        print(f"len {masterfile_user_defined000_after_second_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_user_defined000_after_second_fake_error.get_printable_content()}")

        print( "len_of_masterfile_user_defined000_after_first_fake_error == " + str( len_of_masterfile_user_defined000_after_first_fake_error ) + "  < len masterfile_user_defined000_after_second_fake_error == " + str( masterfile_user_defined000_after_second_fake_error.get_content_len() ) )
        self.assertTrue(len_of_masterfile_user_defined000_after_first_fake_error < masterfile_user_defined000_after_second_fake_error.get_content_len(), msg=test_step)
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF17F, helper.F17F_DATA_LIST), (0xF010, helper.F010_PADDING_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR3_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_user_defined000_after_second_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        # Note that ITC 7 has no freeze frame with first and last occurence defined. Therefore the snapshot data is present only once.
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        masterfile_user_defined255_after_second_fake_error = DemLogMasterFile(self.ssh_client, folder_name_user_defined255)
        print(f"len {masterfile_user_defined255_after_second_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_user_defined255_after_second_fake_error.get_printable_content()}")

        print( "len_of_masterfile_user_defined255_after_first_fake_error == " + str( len_of_masterfile_user_defined255_after_first_fake_error ) + "  < len masterfile_user_defined255_after_second_fake_error == " + str( masterfile_user_defined255_after_second_fake_error.get_content_len() ) )
        self.assertTrue(len_of_masterfile_user_defined255_after_first_fake_error < masterfile_user_defined255_after_second_fake_error.get_content_len(), msg=test_step)
        snapshots = [(0xF191, helper.F191_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR4_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_user_defined255_after_second_fake_error.contains_error_entry(snapshots, extendedData, expectedNumberOfDTCs=1)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Generate PASSED entry to skip some status bits for ITC3)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Generate PASSED entry to skip some status bits for ITC7)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Generate PASSED entry to skip some status bits for ITC8)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab"), msg=test_step ) # Call MonitorAction(fail)

        # send tester present to avoid that we come into trouble due to too many sleeps caused by the monitor_request calls
        utils.send_0x3E_TesterPresent(self.dc)

        test_step = 'Load other json file with different snapshot content for DTC 0xF190) and extended data'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")), msg=test_step)
        F190_DATA_LIST_AFTER_UPDATE = [0x38, 0x37, 0x37, 0x36, 0x36, 0x35, 0x35, 0x34, 0x34, 0x33, 0x33, 0x32, 0x32, 0x31, 0x31, 0x30, 0x30]

        test_step = 'GenerateFakeErrorEntry twice for DTC which is connected to snapshot data 02)'
        # since we need two test-failed after each other and only check the file after the second one, we can avoid the extra persist and waiting times
        # by calling monitor_request_cause_fail_event instead of helper.generateFakeErrorEntryAndPersistData
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'GenerateFakeErrorEntry twice for DTC which is connected to ITC7)'
        # since we need two test-failed after each other and only check the file after the second one, we can avoid the extra persist and waiting times
        # by calling monitor_request_cause_fail_event instead of helper.generateFakeErrorEntryAndPersistData
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step ) # Call MonitorAction(fail)
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0xbcdefa_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'GenerateFakeErrorEntry twice for DTC which is connected to ITC8)'
        # since we need two test-failed after each other and only check the file after the second one, we can avoid the extra persist and waiting times
        # by calling monitor_request_cause_fail_event instead of helper.generateFakeErrorEntryAndPersistData
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab"), msg=test_step ) # Call MonitorAction(fail)
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0xcdefab_Event", f_net_config=self.netConfig), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 2F: error.
        test_step = 'ReadDTC'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 2F.*)',
                                                                                    ]),
                        msg=test_step)

        # the following command could be used to see the snapshot data which is provided via ReadDTC. Note that it will fail, because the expected result is wrong by intention
        #self.assertTrue(
        #    utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
        #    msg=test_step
        #)

        test_step = 'Check that primary file contains error entry and updated snapshot information'
        # Collect information from primary master file
        catResult_primary = DemLogMasterFile(self.ssh_client, folder_name_primary)
        print(f"len {catResult_primary.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult_primary.get_printable_content()}")
        self.assertFalse(primary_masterfile_after_clear.has_same_content(catResult_primary))

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF190, F190_DATA_LIST_AFTER_UPDATE), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR2_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult_primary.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that updated snapshot information is present for test TEST-FAILED, but not for CONFIRMED'
        # 01 03 means CONFIRMED, 3 snapshots
        # 02 03 means TEST-FAILED, 3 snapshots
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString=['regex(59 04 12 34 56 2F 01 03 F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38.*)',
                                                                                                           'regex(.*02 03 F1 90 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30.*)']),
            msg=test_step
        )

        # Test content of file against expectation to see that there are exactly 3 snapshots and that the order is correct (record number 1 before record number 2)
        self.assertRegex(
            catResult_primary.get_printable_content(),
            r'^(50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 2f 00 03 02 00 02 00 00 00 00 00 00 00 01 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 0d 0e 0f 02 03 04 05 06 07 08 09 0a 0b 0c 01 02 02 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 01 02 03 02 03 04 05 06 07 08 09 00 01 02 01 02 00 03 00 00 00 00 00 00 00 01 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 99 bb bb cc cc cc cc dd 02 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 ab cc cc cc cc dd bb bb 05 01 00 00 00 00 00 00 00 03 00 00 00 00 00 00 00 fe ac dc 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00)*$',
            msg=test_step
        )

        catResult_user_defined000 = DemLogMasterFile(self.ssh_client, folder_name_user_defined000)
        print(f"len {catResult_user_defined000.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult_user_defined000.get_printable_content()}")
        self.assertFalse(user_defined000_masterfile_after_clear.has_same_content(catResult_user_defined000))

        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF17F, helper.F17F_DATA_LIST), (0xF010, helper.F010_PADDING_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR3_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult_user_defined000.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        catResult_user_defined255 = DemLogMasterFile(self.ssh_client, folder_name_user_defined255)
        print(f"len {catResult_user_defined255.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult_user_defined255.get_printable_content()}")
        self.assertFalse(user_defined255_masterfile_after_clear.has_same_content(catResult_user_defined255))

        snapshots = [(0xF191, helper.F191_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR4_LIST_AFTER_UPDATE]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult_user_defined255.contains_error_entry(snapshots, extendedData, expectedNumberOfDTCs=1)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

        # Collect information from primary master file
        test_step = 'Read masterfile and check that it only contains cleared content'
        catResult3 = DemLogMasterFile(self.ssh_client, folder_name_primary)
        self.assertTrue(catResult3.contains_only_cleared_dtc(), msg=test_step)

        self.assertRegex(
            catResult3.get_printable_content(),
            r'(50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 ?)+$',
            msg=test_step
        )


    @MissingTestDesign()
    @tests('SWS_DM_00905','SWS_DM_01085', 'SWS_DM_01086','SWS_DM_00151','SWS_DM_00152','SWS_DM_00117', 'SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00113', 'SWS_DM_00159', 'SWS_DM_00065', 'SWS_DM_00154', 'SWS_DM_00895')
    def test_0x14_ClearDtc_TestTriggerSnapshotRecordStorageConfiguredWithAndWithoutUpdate__ChangeSnapshotDataAfterOneFakedError(self):
        '''
        Test that data is only collected in case of first error and not overwritten in case of second error if update flag is not set.
        Test that data is overwritten if update flag is set.
        sequence: fail, snapshotdata changes, fail, pass, fail, fail
        Note that only the configured part is tested here
        '''
        folder_name = "0001-demPrimary"

        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)
        test_step = 'Setup for ucm process'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestAppUcm(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Default Session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x01), msg=test_step)

        # Collect information from master file
        test_step = 'Check that file only contains cleared DTCs'
        masterfile_after_clear = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {masterfile_after_clear.get_content_len()} and catResult after first ClearDTC: {masterfile_after_clear.get_printable_content()}")
        self.assertTrue(masterfile_after_clear.contains_only_cleared_dtc(), msg=test_step)

        test_step = 'Set extended session'
        self.assertTrue(utils.VRTE_DiagnosticSession(self.dc, session=0x03), msg=test_step)

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        test_step = 'Check that file contains error entry and updated snapshot information for test TEST-FAILED, but not for the CONFIRMED'
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR5_LIST]
        masterfile_after_first_fake_error = DemLogMasterFile(self.ssh_client, folder_name)
        len_of_masterfile_after_first_fake_error = masterfile_after_first_fake_error.get_content_len()
        print(f"len {masterfile_after_first_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_after_first_fake_error.get_printable_content()}")
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_after_first_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Load other json file with different snapshot content for DTC 0xF190)'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppDataWithOtherF190Values.json")), msg=test_step)
        F190_DATA_LIST_AFTER_UPDATE = [0x38, 0x37, 0x37, 0x36, 0x36, 0x35, 0x35, 0x34, 0x34, 0x33, 0x33, 0x32, 0x32, 0x31, 0x31, 0x30, 0x30]
        F192_DATA_LIST_AFTER_UPDATE = [0x01, 0x02, 0x03, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x00, 0x01, 0x02, 0x01, 0x02]

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.cause_fail_event(f_net_config=self.netConfig, f_event_short_name="DTC_0x123456_Event"), msg=test_step)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'GenerateFakeErrorEntry for DTC which is connected to snapshot data 02)'
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)


        masterfile_after_second_fake_error = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {masterfile_after_second_fake_error.get_content_len()} and catResult after two generateFakeErrorEntry_FAILED: {masterfile_after_second_fake_error.get_printable_content()}")
        print( " len_of_masterfile_after_first_fake_error == " + str( len_of_masterfile_after_first_fake_error ) + "   <   masterfile_after_second_fake_error.get_content_len() == " + str( masterfile_after_second_fake_error.get_content_len() ) )
        self.assertTrue(len_of_masterfile_after_first_fake_error < masterfile_after_second_fake_error.get_content_len(), msg=test_step)
        snapshots = [(0xF190, helper.F190_DATA_LIST), (0xF190, F190_DATA_LIST_AFTER_UPDATE), (0xF181, helper.F181_DATA_LIST), (0xF192, helper.F192_DATA_LIST), (0xF192, F192_DATA_LIST_AFTER_UPDATE)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST, helper.EXTENDED_DATA_EDR2_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = masterfile_after_second_fake_error.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that updated snapshot information is present for test CONFIRMED, but not for TEST-FAILED, because threshold counter is 2'
        # 01 03 means CONFIRMED, 3 snapshots
        # 02 03 means TEST-FAILED, 3 snapshots
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString=['regex(.*02 03 F1 90 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38.*)',
                                                                                                           'regex(59 04 12 34 56 2F 01 03 F1 90 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30.*)']),
            msg=test_step
        )
        # Test content of file against expectation to see that there are exactly 3 snapshots and that the order is correct (record number 1 before record number 2)
        self.assertRegex(
            masterfile_after_second_fake_error.get_printable_content(),
            r'^(50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 2f 00 03 01 00 02 00 00 00 00 00 00 00 01 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 01 02 03 02 03 04 05 06 07 08 09 00 01 02 01 02 02 03 00 00 00 00 00 00 00 90 f1 11 00 00 00 00 00 00 00 30 30 31 31 32 32 33 33 34 34 35 35 36 36 37 37 38 81 f1 18 01 00 00 00 00 00 00 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 01 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 01 00 02 92 f1 10 00 00 00 00 00 00 00 0d 0e 0f 02 03 04 05 06 07 08 09 0a 0b 0c 01 02 00 03 00 00 00 00 00 00 00 01 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 aa bb bb cc cc cc cc dd 02 01 00 00 00 00 00 00 00 08 00 00 00 00 00 00 00 98 cc cc cc cc dd bb bb 05 01 00 00 00 00 00 00 00 03 00 00 00 00 00 00 00 fe ac dc 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 50 00 03 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00)*$',
            msg=test_step
        )

        test_step = 'Generate PASSED entry to skip some status bits)'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_normal_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'GenerateFakeErrorEntry twice for DTC which is connected to snapshot data 02)'
        # since we need two test-failed after each other and only check the file after the second one, we can avoid the extra persist and waiting times
        # by calling monitor_request_cause_fail_event instead of helper.generateFakeErrorEntryAndPersistData
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)
        self.assertTrue(helper.generateFakeErrorEntryAndPersistData(self.dc, self.ssh_client, f_event_short_name="DTC_0x123456_Event", f_net_config=self.netConfig), msg=test_step)

        # Subfunction 02 (ReportDTCByStatusMask): Answer: 0x7F (AvailabilityMask),0x50: no info, 2F: error.
        test_step = 'ReadDTC'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 2F.*)',
                                                                                    ]),
                        msg=test_step)

        # the following command could be used to see the snapshot data which is provided via ReadDTC. Note that it will fail, because the expected result is wrong by intention
        #self.assertTrue(
        #    utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
        #    msg=test_step
        #)

        test_step = 'Check that file contains error entry and updated snapshot information'
        # Collect information from master file
        catResult2 = DemLogMasterFile(self.ssh_client, folder_name)
        print(f"len {catResult2.get_content_len()} and catResult after generateFakeErrorEntry_FAILED: {catResult2.get_printable_content()}")
        self.assertFalse(masterfile_after_clear.has_same_content(catResult2))

        snapshots = [(0xF190, F190_DATA_LIST_AFTER_UPDATE), (0xF181, helper.F181_DATA_LIST), (0xF192, F192_DATA_LIST_AFTER_UPDATE)]
        extendedData = [helper.EXTENDED_DATA_EDR1_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR2_LIST_AFTER_UPDATE, helper.EXTENDED_DATA_EDR5_LIST]
        errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntryFoundExactlyOnce, allExtendedEntryFoundAtLeastOnce = catResult2.contains_error_entry(snapshots, extendedData)
        self.assertTrue(errorEntryFound, msg=test_step)
        self.assertTrue(allSnapshotEntriesFoundAtLeastOnce, msg=test_step)
        self.assertFalse(allSnapshotEntriesFoundExactlyOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundAtLeastOnce, msg=test_step)
        self.assertTrue(allExtendedEntryFoundExactlyOnce, msg=test_step)

        test_step = 'Check that updated snapshot information is present for test TEST-FAILED and for CONFIRMED'
        # 01 03 means CONFIRMED, 3 snapshots
        # 02 03 means TEST-FAILED, 3 snapshots
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 12 34 56 FF', f_ExpectedResponseString=['regex(59 04 12 34 56 2F 01 03 F1 90 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30.*)',
                                                                                                           'regex(.*02 03 F1 90 38 37 37 36 36 35 35 34 34 33 33 32 32 31 31 30 30.*)']),
            msg=test_step
        )

        test_step = 'ClearDTC'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='54'), msg=test_step)

        test_step = 'ReadDTC which should only contain cleared information'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00116', 'SWS_DM_00117', 'SWS_DM_00159', 'SWS_DM_00065')
    def test_0x14_ClearDtc_without_MemorySelection(self):

        test_step = 'Cause_fail_event_for_DTC_123456'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_123456"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Check_DTCInformation_for_Primary_Memory'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*12 34 56 65.*)',
                                                                                     'regex(.*AB CD EF 2F.*)']),
                        msg=test_step)

        test_step = 'Clear_DTCInformation_for_Primary_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_for_Primary_Memory'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString='regex(^59 02 7F(( [0-9A-F]{2}){3} 50)*$)'),
                        msg=test_step)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00116', 'SWS_DM_00117', 'SWS_DM_00159', 'SWS_DM_00065')
    def test_0x14_ClearDtc_without_MemorySelection_check_SnapshotData(self):

        test_step = 'Check_SnapshotData_for_Primary_Memory'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
            msg=test_step
        )

        # We need to restart the Operation Cycle
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Verify_DTCInformation_for_Primary_Memory'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*AB CD EF 2F.*)']),
                        msg=test_step)

        test_step = 'Check_SnapshotData_for_Primary_Memory'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 2F',
            '01 03',
            'F1 90', helper.F190_DATA,
            'F1 81', helper.F181_DATA,
            'F1 92', helper.F192_DATA,
            '02 03',
            'F1 90', helper.F190_DATA,
            'F1 81', helper.F181_DATA,
            'F1 92', helper.F192_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Cause_fail_event_for_DTC_abcdef'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_abcdef"), msg=test_step ) # Call MonitorAction(fail)

        # We need to restart the Operation Cycle to get a confirmed test report
        test_step = 'Restart_OperationCycle'
        self.assertTrue( DiaTestAppManager(self.netConfig).operation_cycle_restart(f_id='12'), msg=test_step )

        test_step = 'Verify_DTCInformation_for_Primary_Memory'
        self.assertTrue(utils.send_0x19_ReadDTCInformation(self.dc,'02 FF',
                                                           f_ExpectedResponseString=['regex(59 02 7F.*)',
                                                                                     'regex(.*AB CD EF 6D.*)']),
                        msg=test_step)

        test_step = 'Check_SnapshotData_for_Primary_Memory'
        expected_response_string = ' '.join([
            '59 04',
            'AB CD EF 6D',
            '01 03',
            'F1 90', helper.F190_DATA,
            'F1 81', helper.F181_DATA,
            'F1 92', helper.F192_DATA,
            '02 03',
            'F1 90', helper.F190_DATA,
            'F1 81', helper.F181_DATA,
            'F1 92', helper.F192_DATA
        ])
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString=expected_response_string),
            msg=test_step
        )

        test_step = 'Clear_DTCInformation_for_Primary_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_for_Primary_Memory'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='04 AB CD EF FF', f_ExpectedResponseString='59 04 AB CD EF 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00159')
    def test_0x14_ClearDtc_group_of_unsupported_emission_dtcs(self):

        test_step = 'Initialize_DTCInformation_for_Primary_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF 33', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

    # TODO implementation for SF06 is not completed.
    # @tests('SWS_DM_00090', 'SWS_DM_00116', 'SWS_DM_00117')
    # def test_0x14_ClearDtc_without_MemorySelection_check_ExtendedData(self):
    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_without_MemorySelection_not_supported_groupOfDTC(self):

        test_step = 'Clear_DTCInformation_DTC_112233'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='11 22 33', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

    # from here, ClearDTC for User defined memory
    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00193', 'SWS_DM_00194', 'SWS_DM_00195', 'SWS_DM_00116', 'SWS_DM_00117')
    def test_0x14_ClearDtc_with_MemorySelection(self):

        test_step = 'Check_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 00', f_ExpectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
           msg=test_step
        )

        test_step = 'Cause_fail_event_for_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Check_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 00', f_ExpectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 27 EF AB CD 50'),
           msg=test_step
        )

        test_step = 'Clear_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF 00', f_ExpectedResponseString='59 17 00 7F BB CC DD 50 BC DE FA 50 EF AB CD 50'),
           msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00193', 'SWS_DM_00194', 'SWS_DM_00195', 'SWS_DM_00116', 'SWS_DM_00117')
    def test_0x14_ClearDtc_with_MemorySelection_maxMemoryId(self):

        test_step = 'Initialize_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF FF'),
            msg=test_step
        )

        test_step = 'Check_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF FF', f_ExpectedResponseString='59 17 FF 7F CD EF AB 50'),
           msg=test_step
        )

        test_step = 'Cause_fail_event_for_DTC_cdefab'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_cdefab"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Check_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF FF', f_ExpectedResponseString='59 17 FF 7F CD EF AB 27'),
           msg=test_step
        )

        test_step = 'Clear_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF FF'),
            msg=test_step
        )

        test_step = 'Verify_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='17 FF FF', f_ExpectedResponseString='59 17 FF 7F CD EF AB 50'),
           msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00193', 'SWS_DM_00194', 'SWS_DM_00195', 'SWS_DM_00116', 'SWS_DM_00117')
    def test_0x14_ClearDtc_with_MemorySelection_check_SnapshotData(self):
        test_step = 'Setup default'
        self.assertTrue(ConfigUpdater.SendJsonFileToUdsservicesTestApp(self.netConfig, str(pathlib.Path(__file__).parent/"TestAppData.json")), msg=test_step)

        test_step = 'Check_SnapshotData_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString='59 18 00 BC DE FA 50'),
            msg=test_step
        )

        test_step = 'Cause_fail_event_for_DTC_bcdefa'
        self.assertTrue( DiaTestAppManager(self.netConfig).monitor_request_cause_fail_event(f_instance_specifier="RbdiagEventmanagementTestApp/RootSwComponentPrototype_0/monitor_bcdefa"), msg=test_step ) # Call MonitorAction(fail)

        test_step = 'Check_SnapshotData_for_User_Defined_Memory'
        expected_response_string = ' '.join([
            '59 18 00',
            'BC DE FA 27',
            '01 03',
            'F1 90', helper.F190_DATA,
            'F1 7F', helper.F17F_DATA,
            'F0 10', helper.F010_PADDING_DATA
        ])
        self.assertTrue(
           utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString=expected_response_string),
           msg=test_step
        )

        test_step = 'Clear_DTCInformation_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00'),
            msg=test_step
        )

        test_step = 'Verify_SnapshotData_for_User_Defined_Memory'
        self.assertTrue(
            utils.send_0x19_ReadDTCInformation(self.dc, f_Data='18 BC DE FA FF 00', f_ExpectedResponseString='59 18 00 BC DE FA 50'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_not_supported_groupOfDTC(self):

        test_step = 'Clear_DTCInformation_DTC_BBCCDD'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='BB CC DD 00', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_Length_Short(self):

        test_step = 'Clear_DTCInformation_too_short_message'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF', f_ExpectedResponseString='7F 14 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_Length_Long(self):

        test_step = 'Clear_DTCInformation_too_long_message'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00 01', f_ExpectedResponseString='7F 14 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00208')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_MemorySelection(self):

        test_step = 'Clear_DTCInformation_invalid_Memory_Selection'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 01', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00115')
    def test_0x14_ClearDtc_with_MemorySelection_Writing_to_User_Memory_Failure(self):
        folder_name = "0001-demUser000"

        # if 0001-demUser000 folder does not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demUser000/master file exists, rename master to master_save.
        test_step = 'Corrupt user memory storage file'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        test_step = 'Clear_DTCInformation_Writing_to_Memory_Failure'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF 00',f_ExpectedResponseString='7F 14 72'), msg=test_step)

        # rename 0001-demUser000/master_save to 0001-demUser000/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demUser000 folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00115')
    def test_0x14_ClearDtc_with_MemorySelection_Writing_to_Primary_Memory_Failure(self):
        folder_name = "0001-demPrimary"

        # if 0001-demPrimary folder does not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demPrimary/master file exists, rename master to master_save.
        test_step = 'Corrupt primary memory storage'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        test_step = 'Clear_DTCInformation_Writing_to_Memory_Failure'
        self.assertTrue(utils.send_0x14_ClearDiagnosticInformation(self.dc,f_Data='FF FF FF',f_ExpectedResponseString='7F 14 72'), msg=test_step)

        # rename 0001-demPrimary/master_save to 0001-demPrimary/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demPrimary folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_Length_and_DTC(self):

        test_step = 'Clear_DTCInformation_too_long_message_and_invalid_DTC'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='00 00 00 00 01', f_ExpectedResponseString='7F 14 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00208')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_Length_and_MemorySelection(self):

        test_step = 'Clear_DTCInformation_too_long_message_and_invalid_memoryID'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 01 01', f_ExpectedResponseString='7F 14 13'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_Length_and_Writing_to_Memory_Failure(self):
        folder_name = "0001-demUser000"

        # if 0001-demUser000 folder not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demUser000/master file exists, rename master to master_save.
        test_step = 'Corrupt memory storage'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        test_step = 'Clear_DTCInformation_too_long_message_and_Writing_to_Memory_Failure'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 00 01', f_ExpectedResponseString='7F 14 13'),
            msg=test_step
        )

        # rename 0001-demUser000/master_save to 0001-demUser000/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demUser000 folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00208')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_DTC_and_MemorySelection(self):

        test_step = 'Clear_DTCInformation_invalid_DTC_and_memoryID'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='00 00 00 01', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_DTC_and_Writing_to_Memory_Failure(self):
        folder_name = "0001-demUser000"

        # if 0001-demUser000 folder not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demUser000/master file exists, rename master to master_save.
        test_step = 'Corrupt memory storage'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        test_step = 'Clear_DTCInformation_invalid_DTC_and_Writing_to_Memory_Failure'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='00 00 00 00', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

        # rename 0001-demUser000/master_save to 0001-demUser000/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demUser000 folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

    @MissingTestDesign()
    @tests('SWS_DM_00090', 'SWS_DM_00091', 'SWS_DM_00208')
    def test_0x14_ClearDtc_with_MemorySelection_Invalid_MemorySelection_and_Writing_to_Memory_Failure(self):
        folder_name = "0001-demUser001"

        # if 0001-demUser001 folder not exist, make the folder.
        test_step = 'Check environment'
        resultMake = helper.make_dem_log_folder(self.ssh_client, folder_name)

        # if 0001-demUser001/master file exists, rename master to master_save.
        test_step = 'Corrupt memory storage'
        resultRename = helper.rename_master_file_name(self.ssh_client, folder_name)

        test_step = 'Clear_DTCInformation_invalid_memoryID_and_Writing_to_Memory_Failure'
        self.assertTrue(
            utils.send_0x14_ClearDiagnosticInformation(self.dc, f_Data='FF FF FF 01', f_ExpectedResponseString='7F 14 31'),
            msg=test_step
        )

        # rename 0001-demUser001/master_save to 0001-demUser001/master
        test_step = 'Cleanup event memory'
        helper.revert_master_file_name(self.ssh_client, resultRename, folder_name)

        # delete 0001-demUser001 folder
        helper.delete_dem_log_folder(self.ssh_client, resultMake, folder_name)

if __name__ == '__main__':
    unittest.main()
