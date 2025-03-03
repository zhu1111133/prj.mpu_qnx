import logging
from pytatoo import AppConfig, FileInterfaceSsh, MachineClient
import time
from utils import *
import pytest

TEST_TIMEOUT = 300
TEST_TIMEOUT_LONG = 5000

# Test re-work instruction to determine test responsibility:
# If you have re-worked a test and improved test stability to be run in the pipeline,
# please mention your name after the test in the test_list. Before someone else
# moves this test to the xfail list (expected to fail) due to some observed error, you
# shall be contacted first, since this error might not be sporadic but actually a bug.

# list of tests to execute
test_list = [
    'BT_NmCnState_AdditionalStateOnlyCn_BT',
    'BT_NmCnState_ImmediateOnlyCn_BT',
    'BT_NmCnState_PrepareBusSleepFullComCn_BT',
    'BT_NmCnState_PrepareBusSleepRcvCn_BT',
    'BT_NmCnState_RcvNoComtoFullComCn_BT',
    'BT_NmCnState_ReqNoComtoFullComCn_BT',
    'BT_NmCnState_WaitBusSleepTimeZeroCn_BT',
    'BT_NmCnStateIm_InImmediateFullComCn_BT',
    'BT_NmCnStateIm_InImmediateFullComNoComCn_BT',
    'BT_NmCnStateIm_InImmediateNoComCn_BT',
    'BT_NmCnStateIm_InImmediateRepeatOverCn_BT',
    'BT_NmCnStateIm_PrepareBusSleepFullComCnIm_BT',
    'BT_NmCnStateIm_PrepareBusSleepRcvCnIm_BT',
    'BT_NmCnStateIm_RcvNoComtoFullComCnIm_BT',
    'BT_NmCnStateIm_ReqNoComtoFullComCnIm_BT',
    'BT_NmMsg_CnOnly_BT',
    'BT_NmMsg_Rcv0_1_8_BT',
    'BT_NmPerformance_ShortCycleCn_BT',
    'BT_NmSet_CbvOffNid0_BT',
    'BT_NmSet_CbvOffNid1_BT',
    'BT_NmSet_CnTimerCn_BT',
    'BT_NmSet_Default_BT',
    'BT_NmSet_DefaultLowerCn_BT',
    'BT_NmSet_DefaultOut_BT',
    'BT_NmSet_DefaultUpperCn_BT',
    'BT_NmSet_ImmediateAddCn_BT',
    'BT_NmSet_ImmediateCycleZeroCn_BT',
    'BT_NmSet_InLowerNodeId_BT',
    'BT_NmSet_InLowerPort_BT',
    'BT_NmSet_InUpperCn_BT',
    'BT_NmSet_InUpperNodeId_BT',
    'BT_NmSet_KeepAwakeTrueCn_BT',
    'BT_NmSet_MeaninglessImmediateCycleCn_BT',
    'BT_NmSet_NidOffCbv0Cn_BT',
    'BT_NmSet_NidOffCbv1Cn_BT',
    'BT_NmSet_PNDisableAndPn_BT',
    'BT_NmSet_PNDisableWithoutPn_BT',
    'BT_NmSet_ReqFullComCn_BT',
    'BT_NmSet_UnmatchIPv4Cn_BT',
    'BT_NmSet_UnmatchNMClusterCn_BT',
    'BT_NmSet_UnmatchNodeIdCn_BT',
    'BT_NmSetFatal_NoConfigFile_BT',
    'BT_NmSetFatal_SetCbvDisableInPn_BT',
    'BT_NmSetFatal_SetCnInSameHandle_BT',
    'BT_NmSetFatal_SetConflictCbv_BT',
    'BT_NmSetFatal_SetConflictNid_BT',
    'BT_NmSetFatal_SetConflictNidCbv0_BT',
    'BT_NmSetFatal_SetConflictNidCbv1_BT',
    'BT_NmSetFatal_SetErrChar_NmInstantiation_serviceInstanceId_BT',
    'BT_NmSetFatal_SetErrChar_PncMapping_physicalChannel_networkEndpoint_ipv4Address_BT',
    'BT_NmSetFatal_SetErrChar_UdpNmCluster_networkConfiguration_ipv4MulticastIpAddress_BT',
    'BT_NmSetFatal_SetErrChar_UdpNmCluster_UdpNmNode_communicationConnector_ipv4Address_BT',
    'BT_NmSetFatal_SetErrNMsgCycleTime_BT',
    'BT_NmSetFatal_SetErrNum_NmInstantiation_serviceInstanceId_BT',
    'BT_NmSetFatal_SetLower_PncMapping_pncIdentifier_BT',
    'BT_NmSetFatal_SetLower_UdpNmCluster_UdpNmNode_nmNodeId_BT',
    'BT_NmSetFatal_SetLower_UdpNmCluster_networkConfiguration_ipv4MulticastIpAddress_BT',
    'BT_NmSetFatal_SetNidCbvNeither_BT',
    'BT_NmSetFatal_SetTooBigMsgCycleTime_BT',
    'BT_NmSetFatal_SetTooSmallNetworkTime_BT',
    'BT_NmSetFatal_SetUpper_PncMapping_physicalChannel_networkEndpoint_ipv4Address_BT',
    'BT_NmSetFatal_SetUpper_PncMapping_pncIdentifier_BT',
    'BT_NmSetFatal_SetUpper_UdpNmCluster_UdpNmNode_communicationConnector_ipv4Address_BT',
    'BT_NmSetFatal_SetUpper_UdpNmCluster_UdpNmNode_nmNodeId_BT',
    'BT_NmSetFatal_SetUpper_UdpNmCluster_networkConfiguration_ipv4MulticastIpAddress_BT',
    'BT_NmSetFatal_SetUpper_UdpNmCluster_networkConfiguration_udpPort_BT',
    'BT_NmSetFatal_UnsetEnv_BT',
    'BT_NmSetFatal_UnsetTag_NmInstantiation_BT',
    'BT_NmSetFatal_UnsetTag_NmInstantiation_serviceInstanceId_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_ident_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_physicalChannel_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_physicalChannel_networkEndpoint_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_physicalChannel_networkEndpoint_ipv4Address_BT',
    'BT_NmSetFatal_UnsetTag_PncMapping_pncIdentifier_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_UdpNmNode_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_UdpNmNode_communicationConnector_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_UdpNmNode_communicationConnector_ipv4Address_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_UdpNmNode_nmNodeId_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_networkConfiguration_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_networkConfiguration_ipv4MulticastIpAddress_BT',
    'BT_NmSetFatal_UnsetTag_UdpNmCluster_networkConfiguration_udpPort_BT',
    'BT_NmSetFatal_UnsetValue_NmInstantiation_serviceInstanceId_BT',
    'BT_NmSetFatal_UnsetValue_PncMapping_ident_BT',
    'BT_NmSetFatal_UnsetValue_PncMapping_physicalChannel_networkEndpoint_ipv4Address_BT',
    'BT_NmSetFatal_UnsetValue_PncMapping_pncIdentifier_BT',
    'BT_NmSetFatal_UnsetValue_UdpNmCluster_UdpNmNode_communicationConnector_ipv4Address_BT',
    'BT_NmSetFatal_UnsetValue_UdpNmCluster_UdpNmNode_nmNodeId_BT',
    'BT_NmSetFatal_UnsetValue_UdpNmCluster_networkConfiguration_ipv4MulticastIpAddress_BT',
    'BT_NmSetFatal_UnsetValue_UdpNmCluster_networkConfiguration_udpPort_BT',
    'BT_NmSm_CurrentCn_BT',
    'BT_NmSm_RcvFullComCn_BT',
    'BT_NmSm_RequestCn_BT',
    'BT_NmStartStop_StopFullComCn_BT',
    'BT_NmStartStop_StartStopCn_BT',
    'BT_NmUnusual_MsgDisableCn_BT',
    'BT_NmUnusual_MsgTooLongCn_BT',
    'BT_NmUnusual_MsgTooShortCn_BT',
]

# List of tests to run Performance_long test with long TIMEOUT setting.
# Then also make sure to reactivate the test function at the middle of this file.
# test_timeout_long_list = [
#     'BT_NmPerformance_longRunCn_BT'
# ]

# list of tests which always or sporadically fail, but are executed as xfail tests anyway
#
# This file provides a design pattern recommendation for having a single test runner function for
# handling normal tests as well as xfail ones.
# Please refer to this file, if you need to reactivate xfail tests for other test categories.
# Then also make sure to reactivate the test function at the end of this file.
# xfail_tests = [
# ]

# Workaround: Filter out tests, which don't exist
# We have to do this up front due to the pytest fixtures
host_base_path = "_bin/share/tests/BTs"
test_list = keep_existing(test_list, host_base_path)
# test_timeout_long_list = keep_existing(test_timeout_long_list, host_base_path)
# xfail_tests = keep_existing(xfail_tests, host_base_path)


@pytest.mark.skipif(not test_list, reason="No test in test_list to execute")
@pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
@pytest.mark.parametrize("test_name", test_list)
def test_run_BT_Nm(test_name,
                    machine_client_fs1: MachineClient,
                    ssh_fs1: FileInterfaceSsh,
                    kill_apps_and_daemons_restart_arapipcd_fs1: App,
                    machine_client_fs2: MachineClient,
                    ssh_fs2: FileInterfaceSsh,
                    kill_apps_and_daemons_restart_arapipcd_fs2: App,
                    nm_config: AppConfig,
                    root_test_location,
                    basic_config,
                    #tcpdump_machine_client_scapy_fs3, # needed for packet capture
                    #ssh_scapy_fs3: FileInterfaceSsh, # needed for packet capture
                    ):

    logger = logging.getLogger()
    test_app_list = []

    # copy flatcfg files(log and nm_config)
    copy_config_flatcfg_files(
        machine_client_fs1, test_name, root_test_location)

    nm_fs1 = create_nm_daemon(
        machine_client_fs1, nm_config, 'FS1', test_name, root_test_location)

    if test_name.startswith('BT_NmSetFatal_'):
        machine_client_fs1.start_all_daemons(timeout=30, write_to_log=True, pullrate=0.001)
    else:
        machine_client_fs1.start_all_daemons(timeout=30, write_to_log=True)
    # cannot check log based status of daemons currently, therefore sleep some time
    time.sleep(5)

    app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
    for app_name in app_names_fs1:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True))
        else:
            create_app(machine_client_fs1, test_name,
                       root_test_location, 'FS1', app_name)

    app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
    for app_name in app_names_fs2:
        if "main" in app_name:
            test_app_list.append(create_app(
                machine_client_fs2, test_name, root_test_location, 'FS2', app_name, gtest=True))
        else:
            create_app(machine_client_fs2, test_name,
                       root_test_location, 'FS2', app_name)

    if not test_app_list:
        logger.error("No gtest app ('main' in filename) was found")

    machine_client_fs1.start_all_apps(pullrate=0.1, write_to_log=False)
    machine_client_fs2.start_all_apps(pullrate=0.1, write_to_log=False)

    # wait for all test apps to complete. Test passed if all of them exited normally
    success = True
    for test_app in test_app_list:
        success &= (test_app.result() == 0)

    # download logs
    dst_dir = str(basic_config.bt_reports_dir) + "/logs/" + test_name
    if not os.path.exists(dst_dir):
        os.makedirs(dst_dir)
    ssh_fs1.download("/tmp/", dst_dir, "rb-nm.log")
    # display rb-nm logs
    try:
        with open(f"{dst_dir}/rb-nm.log", "r")  as f:
            logger.info(f"\n--------------rb-nm.log--------------:\n" + f.read())
    except FileNotFoundError:
        logger.info(f"{dst_dir}/rb-nm.log does not exists.")
    try:
        with open(f"{dst_dir}/rb-nm-err.log", "r")  as f:
            logger.info(f"\n--------------rb-nm-err.log--------------:\n" + f.read())
    except FileNotFoundError:
        logger.info(f"{dst_dir}/rb-nm-err.log does not exists.")
    # download tcpdump
    #ssh_scapy_fs3.download('/opt/vrte/pcap/', dst_dir) # needed for packet capture

    time.sleep(2)

    # check if test was passed for overall pytest result
    assert success == True

# The following test function is marked as timeout long test. This test runner is used for tests that require a longer timeout setting at this time.
# The test function is commented out, because it misleadingly shows as 'skipped' in the test reports.
# @pytest.mark.test_timeout_long
# @pytest.mark.skipif(not test_timeout_long_list, reason="No test in test_timeout_long_list to execute")
# @pytest.mark.timeout(TEST_TIMEOUT_LONG)  # timeout per test
# @pytest.mark.parametrize("test_name", test_timeout_long_list)
# def test_run_BT_Nm_test_timeout_long(test_name,
#                     machine_client_fs1: MachineClient,
#                     ssh_fs1: FileInterfaceSsh,
#                     kill_apps_and_daemons_restart_arapipcd_fs1: App,
#                     machine_client_fs2: MachineClient,
#                     ssh_fs2: FileInterfaceSsh,
#                     kill_apps_and_daemons_restart_arapipcd_fs2: App,
#                     nm_config: AppConfig,
#                     root_test_location,
#                     basic_config,
#                     #tcpdump_machine_client_scapy_fs3, # needed for packet capture
#                     #ssh_scapy_fs3: FileInterfaceSsh, # needed for packet capture
#                     ):
#
#     logger = logging.getLogger()
#     test_app_list = []
#
#     # copy flatcfg files(log and nm_config)
#     copy_config_flatcfg_files(
#         machine_client_fs1, test_name, root_test_location)
#
#     nm_fs1 = create_nm_daemon(
#         machine_client_fs1, nm_config, 'FS1', test_name, root_test_location)
#
#     machine_client_fs1.start_all_daemons(timeout=30, write_to_log=True)
#     # cannot check log based status of daemons currently, therefore sleep some time
#     time.sleep(5)
#
#     app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
#     for app_name in app_names_fs1:
#         if "main" in app_name:
#             test_app_list.append(create_app(
#                 machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True))
#         else:
#             create_app(machine_client_fs1, test_name,
#                        root_test_location, 'FS1', app_name)
#
#     app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
#     for app_name in app_names_fs2:
#         if "main" in app_name:
#             test_app_list.append(create_app(
#                 machine_client_fs2, test_name, root_test_location, 'FS2', app_name, gtest=True))
#         else:
#             create_app(machine_client_fs2, test_name,
#                        root_test_location, 'FS2', app_name)
#
#     if not test_app_list:
#         logger.error("No gtest app ('main' in filename) was found")
#
#     machine_client_fs1.start_all_apps(pullrate=0.1, write_to_log=False)
#     machine_client_fs2.start_all_apps(pullrate=0.1, write_to_log=False)
#
#     # wait for all test apps to complete. Test passed if all of them exited normally
#     success = True
#     for test_app in test_app_list:
#         success &= (test_app.result() == 0)
#
#     # download logs
#     dst_dir = str(basic_config.bt_reports_dir) + "/logs/" + test_name
#     if not os.path.exists(dst_dir):
#         os.makedirs(dst_dir)
#     ssh_fs1.download("/tmp/", dst_dir)
#     # display rb-nm logs
#     try:
#         with open(f"{dst_dir}/rb-nm.log", "r")  as f:
#             logger.info(f"\n--------------rb-nm.log--------------:\n" + f.read())
#     except FileNotFoundError:
#         logger.info(f"{dst_dir}/rb-nm.log does not exists.")
#     try:
#         with open(f"{dst_dir}/rb-nm-err.log", "r")  as f:
#             logger.info(f"\n--------------rb-nm-err.log--------------:\n" + f.read())
#     except FileNotFoundError:
#         logger.info(f"{dst_dir}/rb-nm-err.log does not exists.")
#     # download tcpdump
#     #ssh_scapy_fs3.download('/opt/vrte/pcap/', dst_dir) # needed for packet capture
#
#     time.sleep(2)
#
#     # check if test was passed for overall pytest result
#     assert success == True

# The following test function is marked as xfail test. This test runner is used for tests which sporadically fail at the moment.
# This is most likely due to time assumptions whithin the tests which are not always met.
# Those tests need to be improved with regards to robustness and stability and can then be added to the normal test runner function.
# The test function is commented out, because it misleadingly shows as 'skipped' in the test reports.
# @pytest.mark.xfail
# @pytest.mark.skipif(not xfail_tests, reason="No test in xfail_tests to execute")
# @pytest.mark.timeout(TEST_TIMEOUT)  # timeout per test
# @pytest.mark.parametrize("test_name", xfail_tests)
# def test_run_BT_Nm_xfailed(test_name,
#                     machine_client_fs1: MachineClient,
#                     ssh_fs1: FileInterfaceSsh,
#                     kill_apps_and_daemons_restart_arapipcd_fs1: App,
#                     machine_client_fs2: MachineClient,
#                     ssh_fs2: FileInterfaceSsh,
#                     kill_apps_and_daemons_restart_arapipcd_fs2: App,
#                     nm_config: AppConfig,
#                     root_test_location,
#                     basic_config,
#                     #tcpdump_machine_client_scapy_fs3, # needed for packet capture
#                     #ssh_scapy_fs3: FileInterfaceSsh, # needed for packet capture
#                     xfailed_extension):
#
#     logger = logging.getLogger()
#     test_app_list = []
#
#     # copy flatcfg files(log and nm_config)
#     copy_config_flatcfg_files(
#         machine_client_fs1, test_name, root_test_location)
#
#     nm_fs1 = create_nm_daemon(
#         machine_client_fs1, nm_config, 'FS1', test_name, root_test_location)
#
#     machine_client_fs1.start_all_daemons(timeout=30, write_to_log=True)
#     # cannot check log based status of daemons currently, therefore sleep some time
#     time.sleep(5)
#
#     app_names_fs1 = find_app_names(test_name, root_test_location, 'FS1')
#     for app_name in app_names_fs1:
#         if "main" in app_name:
#             test_app_list.append(create_app(
#                 machine_client_fs1, test_name, root_test_location, 'FS1', app_name, gtest=True, report_extension=xfailed_extension))
#         else:
#             create_app(machine_client_fs1, test_name,
#                        root_test_location, 'FS1', app_name)
#
#     app_names_fs2 = find_app_names(test_name, root_test_location, 'FS2')
#     for app_name in app_names_fs2:
#         if "main" in app_name:
#             test_app_list.append(create_app(
#                 machine_client_fs2, test_name, root_test_location, 'FS2', app_name, gtest=True, report_extension=xfailed_extension))
#         else:
#             create_app(machine_client_fs2, test_name,
#                        root_test_location, 'FS2', app_name)
#
#     if not test_app_list:
#         logger.error("No gtest app ('main' in filename) was found")
#
#     machine_client_fs1.start_all_apps(pullrate=0.1, write_to_log=False)
#     machine_client_fs2.start_all_apps(pullrate=0.1, write_to_log=False)
#
#     # wait for all test apps to complete. Test passed if all of them exited normally
#     success = True
#     for test_app in test_app_list:
#         success &= (test_app.result() == 0)
#
#     # download logs
#     dst_dir = str(basic_config.bt_reports_dir) + "/logs/" + test_name
#     if not os.path.exists(dst_dir):
#         os.makedirs(dst_dir)
#     ssh_fs1.download("/tmp/", dst_dir, "rb-nm.log")
#     # display rb-nm logs
#     try:
#         with open(f"{dst_dir}/rb-nm.log", "r")  as f:
#             logger.info(f"\n--------------rb-nm.log--------------:\n" + f.read())
#     except FileNotFoundError:
#         logger.info(f"{dst_dir}/rb-nm.log does not exists.")
#     try:
#         with open(f"{dst_dir}/rb-nm-err.log", "r")  as f:
#             logger.info(f"\n--------------rb-nm-err.log--------------:\n" + f.read())
#     except FileNotFoundError:
#         logger.info(f"{dst_dir}/rb-nm-err.log does not exists.")
#     # download tcpdump
#     #ssh_scapy_fs3.download('/opt/vrte/pcap/', dst_dir) # needed for packet capture
#
#     time.sleep(2)
#
#     # check if test was passed for overall pytest result
#     assert success == True
