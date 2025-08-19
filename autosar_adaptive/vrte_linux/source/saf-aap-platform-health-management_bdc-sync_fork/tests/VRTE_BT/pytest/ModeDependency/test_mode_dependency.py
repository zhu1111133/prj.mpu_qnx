# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================
"""
**Test Scope**
    The test is using the following artifacts:
        - Executable: rb-phmd
        - Library: librb-phm
        - Dependent libraries without mocking, 
            except process-state-client-lib which has been replaced on the target 
            (original version not available as of now)
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test reports process events to the phmd via the tester daemon and exm plugin.
    The test specifies an event flow and forwards it to the tester daemon
    The test triggers the specified event flow (signal to phmtest-lib or exm plugin)
    The test verifies the rb-phmd internal state via DLT messages
"""
import time
import pytatoo
import pytest
from conftest import PhmParams
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_count, check_dlt_messages_timestamps, wait_for_matches, wait_for_matches_timestamps # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, ProcessQueueOverflow, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error

def verify_global_expiration_time(logs : list, globalName : str, expectedExpirationTime : float, tolerance=0.1):
    """
    Verify the time it takes for global supervision to move from EXPIRED to STOPPED.
    :param: logs List of log messages
    :param: globalName The name of the global supervision
    :param: expectedExpirationTime The expected expiration time in seconds
    :param: tolerance Tolerance for more robust comparison
    """
    _, timeExpired = check_dlt_messages_timestamps(logs, [globalName, "EXPIRED"])
    _, timeStopped = check_dlt_messages_timestamps(logs, [globalName, "STOPPED"])
    assert len(timeExpired) == 1 and len(timeStopped) == 1
    timeDiff = timeStopped[0] - timeExpired[0] 
    assert timeDiff > expectedExpirationTime - tolerance and timeDiff <  expectedExpirationTime + tolerance

def test_mode_dependency_fgstatechange_configchange(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_mode_dependency_fgstatechange_configchange
        :id: TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE
        :status: accepted
        :tests:
            SWS_PHM_00242,
            SWS_PHM_00240,
            SWS_PHM_00241,
            TPS_MANI_03514,
            SB_EXE_RB-PHMD

        **Supervisions change upon FG state change according to their state-dependent configuration.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with alive, deadline and logical supervision configured
                - Configured supervisions dsv_32_0_0to4, asv_32_0_10, lsv_0 are moved to EXPIRED state 
                - Process is terminated and restarted in FG state FG0_DEGRADED_FGSTATE which has supervisions \*_degraded configured
                - Fail logical supervision lsv_0_degraded, thus also moving gsv_32_0 to EXPIRED and eventually STOPPED

            **Expected Result:**
                - dsv_32_0_0to4, asv_32_0_10 and lsv_0 move to EXPIRED state
                - gsv_32_0 moves from EXPIRED to STOPPED after ~0.1s tolerance (Note: this tolerance is specific to FG0_INIT_FGSTATE)
                - gsv_32_0, dsv_32_0_0to4, asv_32_0_10 and lsv_0 move to DEACTIVATED when process is terminated
                - dsv_32_0_0to4, asv_32_0_10 and lsv_0 stay in DEACTIVATED after process is restarted in different FG state
                - gsv_32_0 and \*_degraded supervisions are activated (OK) in FG state FG0_DEGRADED_FGSTATE
                - lsv_0_degraded fails (EXPIRED) by reporting its initial checkpoint twice
                - gsv_32_0 moves from EXPIRED to STOPPED after ~0.5s tolerance (Note: this tolerance is specific to FG0_DEGRADED_FGSTATE)

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt
 
    # Fail all supervisions
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=10), # To fail Alive Supervision
        CheckpointReport(CheckpointId=20), # To fail Logical Supervision
        CheckpointReport(CheckpointId=20), # To fail Logical Supervision
        CheckpointReport(CheckpointId=0)   # To fail Deadline Supervision
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "STOPPED"]) is True

    # Verify that gsv_32_0 moved to STOPPED with the expiration time 0.1 specific to FG0_INIT_FGSTATE
    verify_global_expiration_time(dlt.get_list(), "gsv_32_0 ", expectedExpirationTime=0.1)

    # Restart in different FG state with different supervision configuration
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
        Delay(1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_DEGRADED_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_DEGRADED_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_DEGRADED_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4_degraded", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded", "OK"]) is True
    assert wait_for_matches(dlt, ["lsv_0_degraded", "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "OK"]) is True

    # Move Global Supervision to expired and verify that tolerance of 0.5s is used which was set only for the degraded mode
    ted.setup( [
        CheckpointReport(CheckpointId=22), # To fail Logical Supervision
        CheckpointReport(CheckpointId=22), # To fail Logical Supervision
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, ["gsv_32_0", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "STOPPED"]) is True
    verify_global_expiration_time(dlt.get_list(), "gsv_32_0", expectedExpirationTime=0.5)

def test_mode_dependency_fgstatechange_nosupervision(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_mode_dependency_fgstatechange_nosupervision
        :id: TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_NOSUPERVISION
        :status: accepted
        :tests:
            SWS_PHM_00244,
            SB_EXE_RB-PHMD

        **Supervisions are not active during FG state with no supervision**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE which is configured with dsv_32_0_0to4, asv_32_0_10, lsv_0.
                - All supervisions have no error. 
                - Process is terminated and restarted in FG state FG0_NOSUPERVISION_FGSTATE which is configured as no supervision.
                - All supervisions have no error. 

            **Expected Result:**
                - dsv_32_0_0to4, asv_32_0_10, lsv_0, dsv_32_0_0to4_degraded, asv_32_0_10_degraded, lsv_0_degraded, gsv_32_0 are in DEACTIVATED state.
                - In FG0_INIT_FGSTATE mode, dsv_32_0_0to4, asv_32_0_10, lsv_0 and gsv_32_0 move to OK state.
                - In FG0_NOSUPERVISION_FGSTATE mode, all supervisions move to DEACTIVATED state.

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # All supervisions are in DEACTIVATED state.

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.DltReceive = get_dlt
 
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE)
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    # 3.1 active mode: FG0_INIT_FGSTATE 
    # 3.1.1 expected messages
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "OK"]) is True
    # 3.2 inactive mode: FG0_DEGRADED_FGSTATE
    # 3.2.1 unexpected messages
    assert wait_for_matches(dlt, ["dsv_32_0_0to4_degraded", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["lsv_0_degraded", "OK"], timeoutInSeconds=0.5) is False
    # 3.3 Global
    # 3.3.1 expected messages
    assert wait_for_matches(dlt, ["gsv_32_0 ", "OK"]) is True

    # Restart in different FG state with different supervision configuration
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
        Delay(1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_NOSUPERVISION_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_NOSUPERVISION_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_NOSUPERVISION_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    # 3.4 inactive mode: FG0_INIT_FGSTATE 
    # 3.4.1 expected messages
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "DEACTIVATED"]) is True
    # 3.4.2 unexpected messages
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["lsv_0 ", "OK"], timeoutInSeconds=0.5) is False
    # 3.5 inactive mode: FG0_DEGRADED_FGSTATE
    # 3.5.1 unexpected messages
    assert wait_for_matches(dlt, ["dsv_32_0_0to4_degraded", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded", "OK"], timeoutInSeconds=0.5) is False
    assert wait_for_matches(dlt, ["lsv_0_degraded", "OK"], timeoutInSeconds=0.5) is False
    # 3.6 Global
    # 3.6.1 expected messages
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    # 3.6.2 unexpected messages
    assert wait_for_matches(dlt, ["gsv_32_0 ", "OK"], timeoutInSeconds=0.5) is False
