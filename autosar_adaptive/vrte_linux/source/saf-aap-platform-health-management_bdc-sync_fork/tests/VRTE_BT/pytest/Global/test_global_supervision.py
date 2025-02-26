# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test specifies a checkpoint flow and forwards it to the phmtest-lib
    The test trigger the specified checkpoint flow (signal to phmtest-lib)
    The test verifies the rb-phmd internal state via DLT messages
"""
# Import constants for local supervision names
import os, sys
curDir = os.path.dirname(os.path.realpath(__file__))
parent = os.path.dirname(curDir)
sys.path.append(parent)
from Local.test_local_supervision import LocalSupervisionProc0Prot0, LocalSupervisionProc0Prot2, LocalSupervisionProc1Prot0, helper_wait_for_next_phm_cycle, helper_process_restarts

import time
import math
import pytatoo
import pytest
import paramiko

from tools.check_dlt.check_dlt import wait_for_matches, check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches_timestamps # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, ProcessQueueOverflow, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error
from conftest import PhmParams
from tools.tester_daemon_com.ted_com import TedCom # pylint: disable=import-error


def test_global_ok_to_stopped(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_global_ok_to_stopped
        :id: TS_BINARY_GLOBAL-OK-TO-STOPPED
        :status: accepted
        :tests:
            SWS_PHM_00225,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify the Global supervision transition status from OK to STOPPED with a failing deadline supervision.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Alias:
                  ASV1 -> asv_32_0_10
                  DSV1 -> dsv_32_0_0to4
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_33_0
                - Configuration: Alive supervision "ASV1" and Deadline supervision "DSV1" are configured under Local
                  supervision "LSV1".  Local supervision "LSV1" is configured under Global supervision "GSV1".
                - Trigger "OK" state for Local Supervision "LSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "Expired" state for Local Supervision "LSV1"
                    - Error injection is via incorrect state for Deadline Supervision "DSV1". (Failing MaxDeadline)

            **Expected Result:**
                - Global supervision "GSV1" is STOPPED.

    """
    # Configuration for Global Supervision "GSV1":
    #   expiredSupervisionTolerance = 0.0 s
    # Local supervisions under gsv_33_0 ("GSV1") are:
    #   - LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")

    # Configuration for Local Supervision "LSV1":
    # Alive/Deadline supervisions under LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")
    # are:
    #   - dsv_32_0_0to4 ("DSV1")
    #   - dsv_33_0
    #   - dsv_33_1
    #   - dsv_32_0_1to4
    #   - dsv_32_0_1to6
    #   - dsv_32_0_2to5
    #   - dsv_32_0_3to6
    #   - dsv_32_0_6to7
    #   - asv_32_0_10 ("ASV1")
    #   - asv_32_0_11
    #   - asv_32_0_12

    # Configuration for Alive Supervision "ASV1":
    #   AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    #   MinMargin = 1, MaxMargin = 2
    #   MinAliveIndications = 4, MaxAliveIndications = 7
    #   CheckpointID = 10

    # Configuration for Deadline supervision "DSV1":
    #   MinDeadline = 0.01 s, MaxDeadline = 0.1 s
    #   Source checkpoint id = 0, Target checkpoint id = 4

    # Hint: If a deadline supervision or alive supervision is yet to receive first data, it will be in OK state.

    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Trigger "OK" state for Local Supervision "LSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=80))

    # Trigger "Expired" state for Local Supervision "LSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=90))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Global supervision "GSV1" is STOPPED.

    # Note: In future implementation, log message for "OK" will be available for verification.

    flag_found, timeGsvStopped = wait_for_matches_timestamps(dlt, ["gsv_33_0", " STOPPED"])
    assert flag_found is True


def test_global_ok_to_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_global_ok_to_expired
        :id: TS_BINARY_GLOBAL-OK-TO-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00224,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify the Global supervision status from OK to EXPIRED in the event of alive supervision failure.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - alias:
                  ASV1 -> asv_32_0_10
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_32_0
                - Configuration: Alive supervision "ASV1" is configured under Local supervision "LSV1".  Local
                  supervision "LSV1" is configured under Global supervision "GSV1".
                - Trigger "OK" state for Local Supervision "LSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "Expired" state for Local Supervision "LSV1"
                    - Error injection is via incorrect state for Alive Supervision "ASV1".
                      (Failing MinAlive for 3 cycles - 0.3 s)

            **Expected Result:**
                - Global supervision "GSV1" is EXPIRED.

    """
    # Configuration for Global Supervision "GSV1":
    #   expiredSupervisionTolerance = 0.1 s
    # Local supervisions under gsv_32_0 ("GSV1") are:
    #   - LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")

    # Configuration for Local Supervision "LSV1":
    # Alive/Deadline supervisions under LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")
    # are:
    #   - dsv_32_0_0to4
    #   - dsv_33_0
    #   - dsv_33_1
    #   - dsv_32_0_1to4
    #   - dsv_32_0_1to6
    #   - dsv_32_0_2to5
    #   - dsv_32_0_3to6
    #   - dsv_32_0_6to7
    #   - asv_32_0_10 ("ASV1")
    #   - asv_32_0_11
    #   - asv_32_0_12

    # Configuration for Alive Supervision "ASV1":
    #   AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    #   MinMargin = 1, MaxMargin = 2
    #   MinAliveIndications = 4, MaxAliveIndications = 7
    #   CheckpointID = 10

    # Hint: If a deadline supervision or alive supervision is yet to receive first data, it will be in OK state.

    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Trigger "OK" state for Local Supervision "LSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Trigger "Expired" state for Local Supervision "LSV1"
    # Failed cycle 1
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))

    # Failed cycle 2
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))

    # Expired cycle
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Global supervision "GSV1" is EXPIRED.

    # Note: In future implementation, log message for "OK" will be available for verification.

    flag_found, timeGsvExpired = \
        wait_for_matches_timestamps(dlt, ["gsv_32_0 ", " EXPIRED"])
    assert flag_found is True

def test_global_ok_to_expired_logical_only(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_global_ok_to_expired_logical_only
        :id: TS_BINARY_GLOBAL-OK-TO-EXPIRED-LOGICAL-ONLY
        :status: accepted
        :tests:
            SWS_PHM_00224,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify the Global supervision status from OK to EXPIRED in the event of logical supervision failure, 
        when the Global supervision is only configured with a logical supervision (no alive, no deadline)**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Report initial checkpoint 20 for logical supervision lsv_no_deadline_no_alive twice

            **Expected Result:**
                - Global supervision "gsv_only_logical" is EXPIRED.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Trigger "EXPIRED" state for Local Supervision "lsv_no_deadline_no_alive"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=20, DelayInMs=0))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=20, DelayInMs=5))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    assert wait_for_matches(dlt, ["lsv_no_deadline_no_alive ", " EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_only_logical ", " EXPIRED"]) is True


def test_global_expired_to_stopped(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_global_expired_to_stopped
        :id: TS_BINARY_GLOBAL-EXPIRED-TO-STOPPED
        :status: accepted
        :tests:
            SWS_PHM_00231,
            TPS_MANI_03514,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify the Global supervision status transition from EXPIRED to STOPPED after the ExpiredSupervisionTolerance
        lapses when the associated local supervisions is/are in EXPIRED state.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - alias:
                  ASV1 -> asv_32_0_10
                  LSV1 -> LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0
                  GSV1 -> gsv_32_0
                - Configuration: Alive supervision "ASV1" is configured under Local supervision "LSV1".  Local
                  supervision "LSV1" is configured under Global supervision "GSV1".
                - Trigger "OK" state for Local Supervision "LSV1"
                    - All Alive/Deadline supervisions of local supervision "LSV1" are correct.
                - Trigger "Expired" state for Local Supervision "LSV1"
                    - Error injection is via incorrect state for Alive Supervision "ASV1".
                      (Failing MinAlive for 4 cycles - 0.4 s)

            **Expected Result:**
                - Global supervision "GSV1" is EXPIRED.
                - Global supervision "GSV1" is STOPPED.

    """
    # Configuration for Global Supervision "GSV1":
    #   expiredSupervisionTolerance = 0.1 s
    # Local supervisions under gsv_32_0 ("GSV1") are:
    #   - LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")

    # Configuration for Local Supervision "LSV1":
    # Alive/Deadline supervisions under LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("LSV1")
    # are:
    #   - dsv_32_0_0to4
    #   - dsv_33_0
    #   - dsv_33_1
    #   - dsv_32_0_1to4
    #   - dsv_32_0_1to6
    #   - dsv_32_0_2to5
    #   - dsv_32_0_3to6
    #   - dsv_32_0_6to7
    #   - asv_32_0_10 ("ASV1")
    #   - asv_32_0_11
    #   - asv_32_0_12

    # Configuration for Alive Supervision "ASV1":
    #   AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    #   MinMargin = 1, MaxMargin = 2
    #   MinAliveIndications = 4, MaxAliveIndications = 7
    #   CheckpointID = 10

    # Hint: If a deadline supervision or alive supervision is yet to receive first data, it will be in OK state.

    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Trigger "OK" state for Local Supervision "LSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Trigger "Expired" state for Local Supervision "LSV1"
    # Failed cycle 1
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))

    # Failed cycle 2
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))

    # Expired cycle
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=205))

    # Stopped cycle

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Global supervision "GSV1" is EXPIRED.
    #   - Global supervision "GSV1" is STOPPED.

    flag_found, timeGsvExpired = \
        wait_for_matches_timestamps(dlt, ["gsv_32_0 ", " EXPIRED"])
    assert flag_found is True

    flag_found, timeGsvStopped = \
        wait_for_matches_timestamps(dlt, ["gsv_32_0 ", " STOPPED"])
    assert flag_found is True

    assert (timeGsvExpired[0] < timeGsvStopped[0]) is True
    # Once Global Supervision reaches "Expired" state, it should take another 0.1 s to reach "Stopped" state. (if
    # associated local supervision(s) is/are in "Expired" state.)
    # Tolerance 0.02 s is applied for handling timing tolerance for DLT logging and automated tests in pipeline.
    assert (((timeGsvStopped[0] - timeGsvExpired[0]) > (0.100 - 0.020)) and \
            ((timeGsvStopped[0] - timeGsvExpired[0]) < (0.100 + 0.020))) is True


def test_global_initially_deactivated(restart_phm_exm, get_dlt):
    """
    .. test_spec:: test_global_initially_deactivated
        :id: TS_BINARY_GLOBAL_INITIALLY_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00218,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision starts in state DEACTIVATED**

        **Test Steps**
            1. Start/Restart PHM daemon

            **Expected Result:**
                - Global Supervision starts in state DEACTIVATED
    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    assert restart_phm_success is True
    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", "gsv_32_0"]) is True

def move_global_to_ok_state(ted : TedFacade, dlt: pytatoo.dlt.DltReader):
    """
    Helper Method to start the process PHMTEST_0_PROCESS such that Global Supervision gsv_32_0 is moved to OK state
    :param: ted The TED interface
    :param: dlt The DLT interface
    """
    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "OK"]) is True

def test_global_ok_failed(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_ok_failed
        :id: TS_BINARY_GLOBAL_OK_FAILED
        :status: accepted
        :tests:
            SWS_PHM_00223,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from OK to FAILED when at least local supervision is FAILED and none are EXPIRED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Setup: gsv_34_0_1_withtolerance is configured with alive supervision asv_34_0_10 (SE0) and deadline supervision dsv_se1_34_0to1 (SE1)
                - Report too few checkpoints for alive supervision asv_34_0_10 to move local and global supervision to FAILED
                - Restart the process to reset global supervision
                - Report two source checkpoints consecutively to move dsv_se1_34_0to1 and its local supervision to EXPIRED
                - Report too few checkpoints for alive supervision asv_34_0_10 to move its local supervision to FAILED
                
            **Expected Result:**
                - Local supervision for SE0 switches to FAILED, moving also the global supervision to FAILED while Local Supervision for SE1 stays OK
                - Global Supervision is back to OK after process restart
                - Local Supervision for SE1 switches to EXPIRED, moving also the global supervision to EXPIRED
                - Moving Local supervision for SE0 to FAILED does not change the global supervision status
    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=10, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE0_SPECIFIER),
        Delay(110), # 100ms alive reference cycle
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])
    ted.start_flow()
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["asv_34_0_10 ", "FAILED"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1_withtolerance ", "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "FAILED"], timeoutInSeconds=0) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "EXPIRED"], timeoutInSeconds=0) is False
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=0, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE2_SPECIFIER),
        CheckpointReport(CheckpointId=0, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE2_SPECIFIER),
        Delay(20),
        CheckpointReport(CheckpointId=10, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE0_SPECIFIER),
        Delay(110), # 100ms alive reference cycle
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])
    dlt.clear_list()
    ted.start_flow()
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["dsv_se1_34_0to1 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1_withtolerance ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1_withtolerance ", "FAILED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

def test_global_ok_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_ok_deactivated
        :id: TS_BINARY_GLOBAL_OK_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00222,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from OK to DEACTIVATED when its Local Supervisions are DEACTIVATED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - PHMTEST_0_PROCESS starts in FG0_INIT_FGSTATE with several configured supervisions
                - PHMTEST_0_PROCESS is terminated

            **Expected Result:**
                - Local and Global Supervision move to OK state after process startup
                - Local and Global Supervision move to DEACTIVATED state after process termination
    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    move_global_to_ok_state(ted, dlt)

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "OK"]) is False
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "FAILED"]) is False
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "EXPIRED"]) is False

def test_global_failed_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_failed_deactivated
        :id: TS_BINARY_GLOBAL_FAILED_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00222,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from FAILED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - PHMTEST_0_PROCESS starts in FG0_INIT_FGSTATE with several configured supervisions
                - Report checkpoints incorrectly to move alive supervision asv_32_0_10 to FAILED state (and thus the Local Supervision)
                - PHMTEST_0_PROCESS is terminated

            **Expected Result:**
                - Local and Global Supervision move to OK state after process startup
                - Local and Global Supervision move to FAILED state after checkpoint reporting                
                - Local and Global Supervision move to DEACTIVATED state after process termination
    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    move_global_to_ok_state(ted, dlt)

    ted.setup([
        CheckpointReport(CheckpointId=10),
        Delay(110),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, ["gsv_32_0 ", "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "EXPIRED"]) is False

def test_global_expired_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_expired_deactivated
        :id: TS_BINARY_GLOBAL_EXPIRED_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00222,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from EXPIRED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - PHMTEST_0_PROCESS starts in FG0_INIT_FGSTATE with several configured supervisions
                - Report checkpoints incorrectly to move logical supervision lsv_0 to EXPIRED state (and thus the Local Supervision)
                - PHMTEST_0_PROCESS is terminated before Expired Supervision Tolerance for gsv_32_0 is over

            **Expected Result:**
                - Local and Global Supervision move to OK state after process startup
                - Local and Global Supervision move to EXPIRED state after checkpoint reporting
                - Local and Global Supervision move to DEACTIVATED state after process termination
    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    move_global_to_ok_state(ted, dlt)

    ted.setup([
        CheckpointReport(CheckpointId=20),
        CheckpointReport(CheckpointId=20),
        Delay(90), # Expired Supervision Tolerance for gsv_32_0 is 100ms
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, ["gsv_32_0 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "FAILED"]) is False
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "STOPPED"]) is False


def test_global_stopped_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_stopped_deactivated
        :id: TS_BINARY_GLOBAL_STOPPED_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00222,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from STOPPED to DEACTIVATED when its Local Supervisions are DEACTIVATED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - PHMTEST_0_PROCESS starts in FG0_INIT_FGSTATE with several configured supervisions
                - Report checkpoints incorrectly to move logical supervision lsv_0 to EXPIRED state (and thus the Local Supervision)
                - Wait until Expired Supervision Tolerance for gsv_32_0 is over and gsv_32_0 is in STOPPED state
                - PHMTEST_0_PROCESS is terminated

            **Expected Result:**
                - Local and Global Supervision move to OK state after process startup
                - Local and Global Supervision move to STOPPED state after checkpoint reporting and after Expired Supervision Tolerance is over
                - Local and Global Supervision move to DEACTIVATED state after process termination
    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    move_global_to_ok_state(ted, dlt)

    ted.setup([
        CheckpointReport(CheckpointId=20),
        CheckpointReport(CheckpointId=20),
        Delay(110), # Expired Supervision Tolerance for gsv_32_0 is 100ms
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, ["gsv_32_0 ", "STOPPED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "DEACTIVATED"]) is True
    assert check_dlt_messages(dlt.get_list(), ["gsv_32_0 ", "FAILED"]) is False

def test_global_failed_stopped(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_failed_stopped
        :id: TS_BINARY_GLOBAL_FAILED_STOPPED
        :status: accepted
        :tests:
            SWS_PHM_00229,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision with expiration tolerance 0 switches from FAILED to STOPPED when at least one Local Supervisions is EXPIRED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process PHMTEST_0_PROCESS, global supervision gsv_34_0_1 is configured with 2 supervised entities
                * Report wrong checkpoint number to move alive supervision of first supervised entity to FAILED
                
            **Expected Result:**
                * Local Supervision of first supervised entity and global supervision gsv_34_0_1 switches to FAILED
                * Local Supervision of first supervised entity switches to EXPIRED after alive supervision tolerance is over
                * At the same time, Global Supervision gsv_34_0_1 switches from FAILED to STOPPED

    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        # Move alive supervision for prototype 0 to FAILED
        CheckpointReport(CheckpointId=10),
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1 ", "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1 ", "STOPPED"]) is True


def test_global_failed_to_ok_positive(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_failed_to_ok_positive
        :id: TS_BINARY_GLOBAL_FAILED_OK_POSITIVE
        :status: accepted
        :tests:
            SWS_PHM_00227,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from FAILED to OK when at least local supervisions are OK or DEACTIVATED (at least one in OK)**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Setup: gsv_32_p0_p1 spans across PROCESS0 and PROCESS1, having two local supervisions. One is configured with asv_34_0_10
                * Setup: gsv_34_0_1 has two local supervisions within the same PROCESS0. One is configured with asv_34_0_10
                * Start PHMTEST_0_PROCESS
                * Move asv_34_0_10 to FAILED (thus moving both global supervisions to FAILED)
                * Move asv_34_0_10 back to OK (thus moving both global supervisions back to OK)

            **Expected Result:**
                * gsv_32_p0_p1 and gsv_34_0_1 switch to OK upon start of PHMTEST_0_PROCESS
                * When asv_34_0_10 moves to FAILED, gsv_32_p0_p1 and gsv_34_0_1 move to FAILED.
                * When asv_34_0_10 moves back to OK, gsv_32_p0_p1 and gsv_34_0_1 move to OK.
                * gsv_32_p0_p1: (Local 1: OK, Local 2: Deactivated); gsv_34_0_1: (Local 1: OK, Local 2: OK)
    """
    # 1
    restart_phm_success, startup_msg = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        # Move alive supervision to FAILED
        CheckpointReport(CheckpointId=11),
        Delay(110),
        # Move alive supervision back to OK
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        Delay(100),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        Delay(100),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        Delay(100),
        # terminate process so alive supervision does not fail again
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    # gsv_32_p0_p1: Local 1: OK, Local 2: DEACTIVATED
    assert wait_for_matches(dlt, ["gsv_32_p0_p1", "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    # Local supervision 2 starts in DEACTIVATED state upon construction
    assert check_dlt_messages(startup_msg, ["Successfully created", LocalSupervisionProc1Prot0]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "OK"], timeoutInSeconds=1) is False

    # gsv_34_0_1: Local 1: OK, Local 2: OK
    assert wait_for_matches(dlt, ["gsv_34_0_1", "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True

    # gsv_32_p0_p1: Local 1: FAILED, Local 2: DEACTIVATED
    # gsv_34_0_1: Local 1: FAILED, Local 2: OK
    assert wait_for_matches(dlt, ["gsv_32_p0_p1", "FAILED"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1", "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "FAILED"], timeoutInSeconds=0.4) is False
 
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

    time.sleep(1)

    # Global Supervisions moved back to OK
    messages = dlt.get_list()
    foundGlobal1, occurrencesGlobal1 = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1", "OK"])
    foundGlobal2, occurrencesGlobal2 = check_dlt_messages_timestamps(messages, ["gsv_34_0_1", "OK"])
    assert foundGlobal1 and foundGlobal2 and len(occurrencesGlobal1) > 1 and len(occurrencesGlobal2) > 1

    # gsv_32_p0_p1: Local 1: OK, Local 2: DEACTIVATED
    # gsv_34_0_1: Local 1: OK, Local 2: OK
    foundLocal, occurrencesLocal = check_dlt_messages_timestamps(messages, [LocalSupervisionProc0Prot0, "OK"])
    assert foundLocal and len(occurrencesLocal) > 1

def test_global_expired_failed(restart_phm_exm, restart_ted, restart_second_ted, get_ted_facade, get_second_ted_facade, get_dlt, get_ssh):
    """
    .. test_spec:: test_global_expired_failed
        :id: TS_BINARY_GLOBAL_EXPIRED_FAILED
        :status: accepted
        :tests:
            SWS_PHM_00234,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from EXPIRED to FAILED when at least one Local Supervisions is FAILED and none is EXPIRED anymore**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Setup: gsv_32_p0_p1 is configured across two processes (PHMTEST_0_PROCESS, PHMTEST_1_PROCESS)
                * Setup: PHMTEST_0_PROCESS is configured with Alive Supervision asv_32_0, PHMTEST_1_PROCESS is configured with Deadline Supervision dsv_32_1_0to4
                * Start both processes 
                * Move asv_32_0 to FAILED and dsv_32_1_0to4 to EXPIRED
                * Terminate PHMTEST_1_PROCESS

            **Expected Result:**
                * gsv_32_p0_p1 switches to OK after processes have been started
                * gsv_32_p0_p1 switches to EXPIRED when alive and deadline supervision fail
                * gsv_32_p0_p1 switches to FAILED, after PHMTEST_1_PROCESS terminated

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    restart_ted2_success = restart_second_ted
    assert restart_phm_success and restart_ted_success and restart_ted2_success

    # 2 
    ted_process0 : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted_process0.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        # Fail Alive supervision
        CheckpointReport(CheckpointId=10),
        Delay(50),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])

    ted_process1 : TedFacade = get_second_ted_facade
    ted_process1.setup([
        # Fail deadline supervision with consecutive source checkpoint
        CheckpointReport(CheckpointId=0),
        CheckpointReport(CheckpointId=0)
    ])
    ted_process0.start_flow()
    ted_process1.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True

    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "FAILED"]) is True

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

def test_global_deactivated_stopped_ok(restart_phm_exm, restart_ted, restart_second_ted, get_ted_facade, get_second_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_deactivated_stopped_ok
        :id: TS_BINARY_GLOBAL_DEACTIVATED_STOPPED_OK
        :status: accepted
        :tests:
            SWS_PHM_00239,
            SWS_PHM_00235,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision with expiration tolerance 0 switches from DEACTIVATED to STOPPED when at least one Local Supervisions is EXPIRED**
        **Global Supervision switches from STOPPED to OK when previously EXPIRED Local Supervision is back to OK**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Setup: Global Supervision gsv_32_p0_p1_0tolerance is configured with alive asv_32_0 (PHMTEST_0_PROCESS, Local1) and deadline dsv_32_1_0to4 (PHMTEST_1_PROCESS, Local2)
                * Start process PHMTEST_0_PROCESS and PHMTEST_1_PROCESS
                * Report source checkpoint twice to move deadline supervision of Local2 to expired
                * Terminate process PHMTEST_1_PROCESS

            **Expected Result:**
                * Initially gsv_32_p0_p1_0tolerance is DEACTIVATED when the processes have not started
                * gsv_32_p0_p1_0tolerance moves to OK once the processes are started
                * When the two source checkpoints are reported:
                    - Local1 stays OK
                    - Local2 moves to EXPIRED
                    - gsv_32_p0_p1_0tolerance switches to STOPPED

                * Once process PHMTEST_1_PROCESS is terminated, gsv_32_p0_p1_0tolerance moves to OK state

    """
    # 1
    restart_phm_success, startup_msg = restart_phm_exm
    restart_ted_success = restart_ted
    restart_ted2_success = restart_second_ted
    assert restart_phm_success and restart_ted_success and restart_ted2_success

    # 2 
    ted_process0 : TedFacade = get_ted_facade
    ted_process1 : TedFacade = get_second_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted_process0.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
    ])
    ted_process0.start_flow()
    # Implementation guarantees that supervisions are constructed with DEACTIVATED state
    assert check_dlt_messages(startup_msg, ["Successfully created", "gsv_32_p0_p1_0tolerance"])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1_0tolerance ", "OK"]) is True

    ted_process1.setup([
        # Duplicate source checkpoint report leads to expired deadline supervision
        CheckpointReport(CheckpointId=0),
        CheckpointReport(CheckpointId=0)
    ])
    ted_process0.setup([
        Delay(200),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])

    dlt.clear_list()
    ted_process1.start_flow()
    ted_process0.start_flow()
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1_0tolerance ", "STOPPED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1_0tolerance ", "OK"]) is True

    assert wait_for_matches(dlt, ["gsv_32_p0_p1_0tolerance ", "EXPIRED"], timeoutInSeconds=0.4) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"], timeoutInSeconds=0.4) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"], timeoutInSeconds=0.4) is False

    # Assert global supervision state transition order
    messages = dlt.get_list()
    _, gsv_stopped_times = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1_0tolerance ", "STOPPED"])
    _, gsv_ok_times = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1_0tolerance ", "OK"])
    assert len(gsv_stopped_times) == 1 and len(gsv_ok_times) == 1
    assert gsv_stopped_times[0] < gsv_ok_times[0]

def test_global_deactivated_failed_expired(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_deactivated_failed_expired
        :id: TS_BINARY_GLOBAL_DEACTIVATED_FAILED_EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00238,
            SWS_PHM_00228,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision with expiration tolerance > 0 switches from DEACTIVATED to EXPIRED when at least one Local Supervisions is EXPIRED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process PHMTEST_0_PROCESS which is configured with 2 supervised entities
                * Report wrong number of checkpoints to move alive supervision of the first supervised entity to failed and expired

            **Expected Result:**
                * Initially gsv_34_0_1_withtolerance is DEACTIVATED when the process has not started
                * When the two checkpoints are reported:
                    - Local Supervision for the first supervised entity is moved to FAILED and subsequently EXPIRED
                    - Local Supervision for the second supervised entity stays in OK
                * Global Supervision gsv_34_0_1_withtolerance switches to FAILED and subsequently EXPIRED
                * Global Supervision gsv_34_0_1_withtolerance switches to STOPPED after expiration tolerance is over

    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        # Move alive supervision for prototype 0 to failed and subsequently expired
        CheckpointReport(CheckpointId=10),
        Delay(110) # 100ms alive reference cycle
    ])
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", "gsv_34_0_1_withtolerance"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True

    failed_found, failed_time =  wait_for_matches_timestamps(dlt, ["gsv_34_0_1_withtolerance", "FAILED"])
    expired_found, expired_time =  wait_for_matches_timestamps(dlt, ["gsv_34_0_1_withtolerance", "EXPIRED"])
    stopped_found, stopped_time =  wait_for_matches_timestamps(dlt, ["gsv_34_0_1_withtolerance", "STOPPED"])

    assert check_dlt_messages(dlt.get_list(), [LocalSupervisionProc0Prot2, "FAILED"]) is False
    assert check_dlt_messages(dlt.get_list(), [LocalSupervisionProc0Prot2, "EXPIRED"]) is False

    # Verify that configured expiration timeout of 1s is reflected in the logs
    assert failed_found and expired_found and stopped_found is True
    assert len(failed_time) == 1 and len(expired_time) == 1 and len(stopped_time) == 1
    assert failed_time[0] < expired_time[0] < stopped_time[0]
    time_diff = stopped_time[0] - expired_time[0]
    assert time_diff < 1.1 and time_diff > 0.9

def test_global_stopped_failed(restart_phm_exm, restart_ted, restart_second_ted, get_ted_facade, get_second_ted_facade, get_dlt, get_ssh):
    """
    .. test_spec:: test_global_stopped_failed
        :id: TS_BINARY_GLOBAL_STOPPED_FAILED
        :status: accepted
        :tests:
            SWS_PHM_00236,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from STOPPED to FAILED when at least one Local Supervision is FAILED and no Local Supervision is EXPIRED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Setup: Global Supervision gsv_32_p0_p1 is configured with alive asv_32_0 (PHMTEST_0_PROCESS, Local1) and deadline dsv_32_1_0to4 (PHMTEST_1_PROCESS, Local2)
                * Start process PHMTEST_0_PROCESS and PHMTEST_1_PROCESS
                * Report wrong number of checkpoints to move dsv_32_1_0to4 to EXPIRED and thus gsv_32_p0_p1 to EXPIRED and eventually STOPPED
                * Report wrong number of checkpoints to move asv_32_0 to FAILED
                * Terminate PHMTEST_1_PROCESS

            **Expected Result:**
                * gsv_32_p0_p1 moves to OK when processes are started (Local1: OK, Local2: OK)
                * gsv_32_p0_p1 moves to EXPIRED and STOPPED when deadline supervision fails (Local1: OK, Local2: EXPIRED)
                * asv_32_0 moves to FAILED when wrong number of checkpoints are reported (Local1: FAILED, Local2: EXPIRED)
                * Upon termination of PHMTEST_1_PROCESS, gsv_32_p0_p1 moves from STOPPED -> FAILED (Local1: FAILED, Local2: DEACTIVATED)

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    restart_ted2_success = restart_second_ted
    assert restart_phm_success and restart_ted_success and restart_ted2_success

    # 2 
    ted_process0 : TedFacade = get_ted_facade
    ted_process1 : TedFacade = get_second_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted_process0.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
    ])
    ted_process0.start_flow()
    assert wait_for_matches(dlt, [LOG_PROC_STARTING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True

    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "OK"]) is True

    ted_process1.setup([
        # Duplicate source checkpoint report leads to expired deadline supervision
        CheckpointReport(CheckpointId=0),
        CheckpointReport(CheckpointId=0)
    ])
    ted_process0.setup([
        # First alive cycle is OK
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        CheckpointReport(CheckpointId=11),
        # FAILED starting from second alive cycle (100ms alive reference cycle, 10 cycles tolerance)
        Delay(200),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
        Delay(200),
        # Terminate Process 0 so that alive supervision does not move to expired
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])

    dlt.clear_list()
    ted_process1.start_flow()
    ted_process0.start_flow()
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED], amount=2) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "STOPPED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "FAILED"]) is True

    # Assert global supervision state transition order
    messages = dlt.get_list()
    _, gsv_expired_times = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1 ", "EXPIRED"])
    _, gsv_stopped_times = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1 ", "STOPPED"])
    _, gsv_failed_times = check_dlt_messages_timestamps(messages, ["gsv_32_p0_p1 ", "FAILED"])
    assert len(gsv_expired_times) == 1 and len(gsv_stopped_times) == 1 and len(gsv_failed_times) == 1
    assert gsv_expired_times[0] < gsv_stopped_times[0] < gsv_failed_times[0]

def test_global_deactivated_failed(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_deactivated_failed
        :id: TS_BINARY_GLOBAL_DEACTIVATED_FAILED
        :status: accepted
        :tests:
            SWS_PHM_00237,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from DEACTIVATED to FAILED when at least one Local Supervision is FAILED and none is EXPIRED**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process PHMTEST_0_PROCESS which is configured with 2 supervised entities
                * Report wrong number of checkpoints to move alive supervision of first supervised entity to FAILED

            **Expected Result:**
                * Alive Supervision for the first supervised entity is moved to FAILED, thus moving its Local Supervision to FAILED
                * Global Supervision gsv_34_0_1 switches to FAILED (Local Supervision of the second supervised entity stays OK)

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=10, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE0_SPECIFIER),
        Delay(120), # Alive reference cycle is 100ms
        # Terminate the process to avoid alive supervision going to expired
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_34_0_1_withtolerance", "FAILED"]) is True

    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "EXPIRED"], timeoutInSeconds=0.4) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "EXPIRED"], timeoutInSeconds=0.4) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot2, "FAILED"], timeoutInSeconds=0.4) is False
    assert wait_for_matches(dlt, ["gsv_34_0_1_withtolerance", "EXPIRED"], timeoutInSeconds=0.4) is False

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

def test_global_deactivated_ok(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_deactivated_ok
        :id: TS_BINARY_GLOBAL_DEACTIVATED_OK
        :status: accepted
        :tests:
            SWS_PHM_00220,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Global Supervision switches from DEACTIVATED to OK when at least one Local Supervision is OK, others are DEACTIVATED**
        Note: Negative test cases where Local1 is DEACTIVATED and Local2 is FAILED or EXPIRED cannot be tested, since Global Supervision
        will always go through OK state as intermediary while Local2 will go through OK state.

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process PHMTEST_0_PROCESS
                * Do not start PHMTEST_1_PROCESS
            
            **Expected Result:**
                * Local supervision of PHMTEST_0_PROCESS moves to OK state
                * Local supervision of PHMTEST_1_PROCESS stays in DEACTIVATED state
                * Global Supervision gsv_32_p0_p1 which is mapped to both processes, moves from DEACTIVATED 
                  to OK once PHMTEST_0_PROCESS is started

    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE)
    ])
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", LocalSupervisionProc1Prot0])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1 ", "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "OK"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "FAILED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED"], timeoutInSeconds=1) is False

def test_global_multiple_global_supervisions(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_multiple_global_supervisions
        :id: TS_BINARY_GLOBAL_MULTIPLE_GLOBAL_SUPERVISIONS
        :status: accepted
        :tests:
            SWS_PHM_00219,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **The state of each configured Global Supervision is updated**

        **Test Steps**
            1. Start/Restart PHM daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Setup: Global Supervision gsv_35_se1 is configured for se1, Global Supervision gsv_32_0 is configured for se0
                - Start process PHMTEST_0_PROCESS
                - Report erroneous checkpoints to move gsv_35_se1 to FAILED, EXPIRED and STOPPED
                - Report erroneous checkpoints to move gsv_32_0 to FAILED, EXPIRED, STOPPED
                - Terminate the process PHMTEST_0_PROCESS

            **Expected Result:**
                - Both global supervisions move from DEACTIVATED -> OK upon process start
                - gsv_35_se1 moves to FAILED, EXPIRED, STOPPED and gsv_32_0 stays at OK
                - gsv_32_0 moves to FAILED, EXPIRED, STOPPED
                - Both global supervisions move to DEACTIVATED
    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Start process PHMTEST_0_PROCESS
    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE)
    ])
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", "gsv_32_0"])
    assert check_dlt_messages(startup_messages, ["Successfully created", "gsv_35_se1"])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_35_se1 ", "OK"]) is True

    # Move gsv_35_se1 to STOPPED
    ted.setup([
        CheckpointReport(CheckpointId=0, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE2_SPECIFIER)
    ])
    dlt.clear_list()
    ted.start_flow()
    assert wait_for_matches(dlt, ["gsv_35_se1", "FAILED"]) is True
    assert wait_for_matches(dlt, ["gsv_35_se1", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_35_se1", "STOPPED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "FAILED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["gsv_32_0", "EXPIRED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["gsv_32_0", "STOPPED"], timeoutInSeconds=1) is False

    # Move gsv_32_0 to STOPPED
    ted.setup([
        CheckpointReport(CheckpointId=10, instanceSpecifier=CheckpointReport.PHMTEST0_PROTOTYPE0_SPECIFIER)
    ])
    dlt.clear_list()
    ted.start_flow()
    assert wait_for_matches(dlt, ["gsv_32_0", "FAILED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "STOPPED"]) is True

    # Terminate process
    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE)  
    ])
    dlt.clear_list()
    ted.start_flow()
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, ["gsv_32_0", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["gsv_35_se1", "DEACTIVATED"]) is True


@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=2000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_small_global_buffer").to_param()], indirect=True)
def test_global_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_global_buffer_size_usage
        :id: TS_BINARY_GLOBAL_BUFFER_SIZE_USAGE
        :status: accepted
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
            SB_EXE_RB-PHMD

        **Global supervision is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            Setup:
                Global Supervision gsv_32_p0_p1 aggregates the status of `LocalSupervisionProc1Prot0` (+ other local supervisions)
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with global supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Restart the process1 several times to generate state changes of associated Local supervision from OK->DEACTIVATED and
                changes in process states (which are stored as well in global history buffer), staying below the configured buffer size
                - Restart the process1 again several times, now causing more local supervision state changes and process updates than
                the configured global supervision buffer can hold

            **Expected Result:**
                - Machine configuration is loaded with expected global buffer size
                - Initially, global supervision is in OK state
                - No buffer overflow occurs as long as buffer size is not exceeded
                - global supervision moves to expired after history buffer overflow when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    bufferSize = 20
    localUpdatesPerProcessRun = 2.0 # Move to OK + Move to DEACTIVATED
    processUpdatesPerProcessRun = 5.0 # One update for each process state stored in global history buffer
    maxProcessRuns = math.ceil(bufferSize / (processUpdatesPerProcessRun + localUpdatesPerProcessRun))

    # 1
    assert check_dlt_messages(restart_messages, ["Global Supervision buffer size", str(bufferSize)])

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Verify that no overflow occurs when buffer size is not exceeded
    helper_process_restarts(maxProcessRuns - 1, dlt, ted)

    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1", "STOPPED", "history buffer overflow"], timeoutInSeconds=1) is False

    # We need to make sure the restart of processes does not spread across two daemon cycles
    helper_wait_for_next_phm_cycle(dlt, ted)

    # Verify that overflow occurs, when buffer size is exceeded
    helper_process_restarts(maxProcessRuns + 1 , dlt, ted)

    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_p0_p1", "STOPPED", "history buffer overflow"]) is True