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
import logging
import time
import pytatoo
import pytest
from tools.process_handler.process_handler import Process, restart_process, terminate_process  # pylint: disable=import-error
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_count, check_dlt_messages_timestamps, wait_for_matches, wait_for_matches_timestamps, phm_filter # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error
from conftest import PhmParams, wait_for_process_restart

def get_phm_exm_process(cycle_time_ms: int = 500):
    """
    Helper to build the phm process struct.

    Args:
    wdg_env : The list of environment variables to start watchdog process with
    cycle_time_ms : The phmd cycle time in ms
    """
    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd-exm"
    phmd.start_arguments = "-p " + str(cycle_time_ms)
    phmd.env_variables.append(
        ("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"))
    return phmd

def test_alive_min_max(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_alive_min_max
        :id: TS_BINARY_ALIVE-MIN-MAX
        :status: accepted
        :tests:
            ASWS_HM_00074,
            ASWS_HM_00098,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB
        
        **Verify that alive supervision fails when the number of alive indications are less than the configured 
        minAliveIndications and also when it is greater than configured maxAliveIndications.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Failing MaxAlive
                - Correct Alive
                - Failing MinAlive

            **Expected Result:**
                - Alive Supervision asv_32_0_10 incorrect
                - Alive Supervision asv_32_0_10 correct
                - Alive Supervision asv_32_0_10 incorrect

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for asv_32_0_10:
    # AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    # MinMargin = 1, MaxMargin = 2
    # MinAliveIndications = 4, MaxAliveIndications = 7
    # CheckpointID = 10

    # Failing MaxAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=65))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=75))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Alive Supervision asv_32_0_10 incorrect
    #   - Alive Supervision asv_32_0_10 correct
    #   - Alive Supervision asv_32_0_10 incorrect

    flag_found, timeAsvIncorrect = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " FAILED"])
    assert flag_found is True

    flag_found, timeAsvCorrect = wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " OK"])
    assert flag_found is True

    assert (timeAsvIncorrect[0] <= timeAsvCorrect[0]) is True
    assert (timeAsvCorrect[0] <= timeAsvIncorrect[1]) is True

def test_alive_min_disabled(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_alive_min_disabled
        :id: TS_BINARY_ALIVE-MIN-DISABLED
        :status: accepted
        :tests:
            TPS_MANI_03575,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB
        
        **Verify that alive supervision is successful when the number of alive indications is less than the 
        expected alive indications.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Failing MaxAlive (Alive Indications > Maximum Alive Indications)
                - Correct Alive (Alive Indications << Expected Alive Indications)

            **Expected Result:**
                - Alive Supervision asv_32_0_11 incorrect
                - Alive Supervision asv_32_0_11 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for asv_32_0_11:
    # AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 1
    # MinMargin = 0, MaxMargin = 2
    # MinAliveIndications = 0, MaxAliveIndications = 7
    # CheckpointID = 11

    # Failing MaxAlive (Alive Indications > Maximum Alive Indications)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=70))

    # Correct Alive (Alive Indications << Expected Alive Indications)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=11, DelayInMs=100))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Alive Supervision asv_32_0_11 incorrect
    #   - Alive Supervision asv_32_0_11 correct

    flag_found, timeAsvIncorrect = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_11", " FAILED", "expected <="])
    assert flag_found is True

    flag_found, timeAsvCorrect = wait_for_matches_timestamps(dlt, ["asv_32_0_11", " OK"])
    assert flag_found is True

    assert (timeAsvIncorrect[0] <= timeAsvCorrect[0]) is True

def test_alive_max_disabled(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_alive_max_disabled
        :id: TS_BINARY_ALIVE-MAX-DISABLED
        :status: accepted
        :tests:
            TPS_MANI_03576,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that alive supervision is successful when configured with infinite max alive indications and the 
        alive indications is greater than the expected alive indications.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Failing MinAlive (Alive Indications < Minimum Alive Indications)
                - Correct Alive (Alive Indications >> Expected Alive Indications)

            **Expected Result:**
                - Alive Supervision asv_32_0_12 incorrect
                - Alive Supervision asv_32_0_12 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for asv_32_0_12:
    # AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 1
    # MinMargin = 1, MaxMargin = 4294967295 (INF)
    # MinAliveIndications = 4, MaxAliveIndications = 4294967295
    # CheckpointID = 12

    # Failing MinAlive (Alive Indications < Minimum Alive Indications)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=95))

    # Correct Alive (Alive Indications >> Expected Alive Indications)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=12, DelayInMs=45))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Alive Supervision asv_32_0_12 incorrect
    #   - Alive Supervision asv_32_0_12 correct

    flag_found, timeAsvIncorrect = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_12", " FAILED", "expected >="])
    assert flag_found is True

    flag_found, timeAsvCorrect = wait_for_matches_timestamps(dlt, ["asv_32_0_12", " OK"])
    assert flag_found is True

    assert (timeAsvIncorrect[0] <= timeAsvCorrect[0]) is True

def test_alive_increment_alive_debounce_counter(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_alive_increment_alive_debounce_counter
        :id: TS_BINARY_INCREMENT-ALIVE-DEBOUNCE-COUNTER
        :status: accepted
        :tests:
            ASWS_HM_00075,
            TPS_MANI_03508,
            TPS_MANI_03515,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that when alive supervision fails the failed reference cycles counter shall be incremented until it 
        reaches FailedReferenceCyclesTolerance, post which alive supervision is set to EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Failing MinAlive
                - Correct Alive
                - Correct Alive
                - Correct Alive
                - Failing MinAlive
                - Failing MinAlive
                - Failing MinAlive

            **Expected Result:**
                - Alive Supervision asv_32_0_10 incorrect (FAILED)
                - Alive Supervision asv_32_0_10 correct (OK)
                - Alive Supervision asv_32_0_10 incorrect (FAILED)
                - Alive Supervision asv_32_0_10 incorrect (EXPIRED)

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for asv_32_0_10:
    # AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    # MinMargin = 1, MaxMargin = 2
    # MinAliveIndications = 4, MaxAliveIndications = 7
    # CheckpointID = 10

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Alive Supervision asv_32_0_10 incorrect (FAILED)
    #   - Alive Supervision asv_32_0_10 correct (OK)
    #   - Alive Supervision asv_32_0_10 incorrect (FAILED)
    #   - Alive Supervision asv_32_0_10 incorrect (EXPIRED)

    # Check for the last DLT messages which is of interest to ensure we
    # should be able to see all other messages before
    # NOTE: "FAILED" is reported twice, so it is not always ensured that timeAsvIncorrectFailed
    #       holds both matches!
    flag_found, timeAsvIncorrectExpired = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " EXPIRED"])
    assert flag_found is True

    flag_found, timeAsvIncorrectFailed = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " FAILED"])
    assert flag_found is True

    flag_found, timeAsvCorrectOk = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " OK"])
    assert flag_found is True

    assert (timeAsvIncorrectFailed[0] <= timeAsvCorrectOk[0]) is True
    assert (timeAsvCorrectOk[0] <= timeAsvIncorrectFailed[1]) is True
    assert (timeAsvIncorrectFailed[1] <= timeAsvIncorrectExpired[0]) is True

def test_alive_examination_of_alive_counter(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_examination_of_alive_counter
        :id: TS_BINARY_EXAMINATION_OF_ALIVE_COUNTER
        :status: accepted
        :tests:
            ASWS_HM_00098,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the alive counter is examined at the end of every alive reference cycle**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger checkpoint flow:
                - Setup: asv_32_0_101_slow is configured with 2s alive reference cycle, 2 failed reference cycle tolerance
                - Report too few checkpoints to fail alive supervision, moving it to FAILED and eventually EXPIRED

            **Expected Result:**
                - Initially Alive Supervision is correct (OK)
                - Alive Supervision switches to FAILED after the first alive reference cycle is over (2s +- tolerance)
                - Alive Supervision stays in FAILED for another two alive reference cycles
                - Alive Supervision switches to EXPIRED after another alive reference cycle


    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=20))
    event_flow.append(Delay(110))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    ted.setup(event_flow)
    ted.start_flow()
    
    assert wait_for_matches(dlt, ["asv_32_0_101_slow ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_101_slow ", "FAILED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_101_slow ", "EXPIRED"]) is True

    messages = dlt.get_list()
    _, ok_time = check_dlt_messages_timestamps(messages, ["asv_32_0_101_slow ", "OK"])
    _, failed_time = check_dlt_messages_timestamps(messages, ["asv_32_0_101_slow ", "FAILED"])
    _, expired_time = check_dlt_messages_timestamps(messages, ["asv_32_0_101_slow ", "EXPIRED"])

    # Verify that the time between alive state changes is roughly equal to the alive reference cycle
    # Note: This only works because we have a small daemon cycle (10ms) and a large alive reference cycle configured
    assert len(ok_time) == 1 and len(failed_time) == 2 and len(expired_time) == 1
    assert ok_time[0] < failed_time[0] < failed_time[1] < expired_time[0]
    tolerance_sec = 0.3
    reference_cycle_sec = 2
    state_times = ok_time + failed_time + expired_time
    time_diffs = [state_times[n]-state_times[n-1] for n in range(1,len(state_times))]
    for diff in time_diffs:
        assert diff >= reference_cycle_sec - tolerance_sec and diff <= reference_cycle_sec + tolerance_sec

def test_alive_decrement_alive_debounce_counter(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_alive_decrement_alive_debounce_counter
        :id: TS_BINARY_DECREMENT-ALIVE-DEBOUNCE-COUNTER
        :status: accepted
        :tests:
            ASWS_HM_00079,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB
        
        **Verify that if the result of Alive Supervision is determined to be correct, then the counter for
        failed Alive Supervision reference cycles shall be decremented until it is zero.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Alive
                - Failing MinAlive
                - Failing MinAlive
                - Correct Alive
                - Correct Alive
                - Correct Alive

            **Expected Result:**
                - Alive Supervision asv_32_0_10 incorrect (FAILED)
                - Alive Supervision asv_32_0_10 correct (OK)

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for asv_32_0_10:
    # AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
    # MinMargin = 1, MaxMargin = 2
    # MinAliveIndications = 4, MaxAliveIndications = 7
    # CheckpointID = 10

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Failing MinAlive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Correct Alive
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Alive Supervision asv_32_0_10 incorrect (FAILED)
    #   - Alive Supervision asv_32_0_10 correct (OK)

    flag_found, timeAsvIncorrectFailed = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " FAILED"])
    assert flag_found is True

    flag_found, timeAsvCorrectOk = \
        wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " OK"])
    assert flag_found is True

    assert (timeAsvIncorrectFailed[0] <= timeAsvCorrectOk[0]) is True

def test_alive_fgstatechange_failed_expired(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_fgstatechange_failed_expired
        :id: TS_BINARY_ALIVE_CONTINUATION_FAILED_EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00243,
            TPS_MANI_03633,
            SB_EXE_RB-PHMD

        **Alive Supervision Status FAILED and EXPIRED is maintained over FG State change when supervision is configured for both FG states**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`


        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger checkpoint flow:
                - Process is started in a FGState with supervision configured
                - Incorrect number of checkpoints reported leading to one failed supervision cycle
                - Function groups state changes, such that process continues executing and continues to be supervised
                - Incorrect number of checkpoints reported leading to a second failed supervision cycle
                - Incorrect number of checkpoints reported leading to EXPIRED state
                - Function groups state changes, such that process continues executing and continues to be supervised

            **Expected Result:**
                - Alive Supervision asv_32_0_10 activated (OK)
                - Alive Supervision asv_32_0_10 incorrect (FAILED) with 1 failed supervision cycle
                - Alive Supervision asv_32_0_10 incorrect (FAILED) with 2 failed supervision cycle after FGState change
                - Alive Supervision asv_32_0_10 incorrect (EXPIRED)
                - Alive Supervision asv_32_0_10 incorrect (EXPIRED) after FGState change

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(110))
    # Note: Exm will not actually inform about the FG state since the supervision config stays the same
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(110))

    dlt: pytatoo.dlt.DltReader = get_dlt
    dlt.clear_list()

    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True

    # Verify that failed supervision cycle count is not reset, but continues to be incremented
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "Failed supervision cycles", "2 / 2"]) is True
    messages = dlt.get_list()
    assert check_dlt_messages_count(messages, ["asv_32_0_10 ", "Failed supervision cycles", "1 / 2"]) == 1
    assert check_dlt_messages_count(messages, ["asv_32_0_10 ", "Failed supervision cycles", "2 / 2"]) == 1
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED"]) is True

    dlt.clear_list()
    event_flow = []
    # Note: Exm will not actually inform about the FG state since the supervision config stays the same
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEB_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(110))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    # Verify that no further state change occurred for Alive supervision: EXPIRED state is retained
    time.sleep(3)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "FAILED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "OK"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "DEACTIVATED"]) is False

def test_alive_fgstatechange_ok_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_fgstatechange_ok
        :id: TS_BINARY_ALIVE_FGSTATE_CONTINUATION_OK_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00243,
            SB_EXE_RB-PHMD

        **Alive Supervision Status OK and DEACTIVATED are maintained over FG State changes.**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in a FGState without supervision configured, leading to Alive Supervision being DEACTIVATED
                - FGState changes to another FG state without supervision configured

                - Process is started in a FGState with supervision configured, leading to Alive Supervision OK state
                - FGState is changed to a state where supervision is configured as well
                - Process is terminated (this is required for alive supervision not to fail after we stop checkpoint reporting)

            **Expected Result:**
                - Alive Supervision asv_32_0_10 stays in DEACTIVATED in FG state without configured supervision
                - Alive Supervision asv_32_0_10 activated (OK) when a FG state is reached with supervision configured
                - Alive Supervision asv_32_0_10 still activated (OK) after FG State change with supervision configured
                - Alive Supervision asv_32_0_10 deactivated after process termination

    """
    # 1
    restart_phm_success, phm_startup_msg = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    NonSupervisingFGState1 = "/NoSupervisionState1"
    NonSupervisingFGState2 = "/NoSupervisionState2"
    dlt: pytatoo.dlt.DltReader = get_dlt
 
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=NonSupervisingFGState1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=NonSupervisingFGState1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState1),
        Delay(20),
        CheckpointReport(CheckpointId=0),
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState2),
        Delay(20),
        CheckpointReport(CheckpointId=0) 
    ])
    dlt.clear_list()
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(phm_startup_msg, ["Successfully created", "asv_32_0_10"])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True

    time.sleep(1)
    assert check_dlt_messages(dlt.get_list(), ["asv_32_0_10 ", "OK"]) is False
    assert check_dlt_messages(dlt.get_list(), ["asv_32_0_10 ", "FAILED"]) is False
    assert check_dlt_messages(dlt.get_list(), ["asv_32_0_10 ", "EXPIRED"]) is False
    dlt.clear_list()

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=10),
        Delay(10),
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE),
        CheckpointReport(CheckpointId=10),
        Delay(10),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_MODEA_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_MODEA_FGSTATE)
    ])

    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True
    time.sleep(1)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "FAILED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "EXPIRED"]) is False

def test_alive_ignored_counter(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_ignored_counter
        :id: TS_BINARY_ALIVE_IGNORED_COUNTER
        :status: accepted
        :tests:
            ASWS_HM_00083,
            TPS_MANI_03513,
            SB_EXE_RB-PHMD

        **Only the alive supervisions are evaluated that are configured for the current mode**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with alive asv_32_0_10 active and asv_32_0_10_degraded inactive
                - Report incorrect checkpoint sequence to move asv_32_0_10 to FAILED and EXPIRED
                - Restart the process in FG state FG0_DEGRADED_FGSTATE
                - Report checkpoint 10 to check if asv_32_0_10 status is changed

            **Expected Result:**
                - In FG state FG0_INIT_FGSTATE, asv_32_0_10 is OK and asv_32_0_10_degraded stays DEACTIVATED
                - asv_32_0_10 moves to FAILED, EXPIRED after reporting wrong sequence of checkpoints
                - In FG state FG0_DEGRADED_FGSTATE, asv_32_0_10 is DEACTIVATED and asv_32_0_10_degraded is activated
                - Reporting Report checkpoint 10 does not influence the state of asv_32_0_10

    """   
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt
 
    # Fail alive supervision asv_32_0_10
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=10)
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "FAILED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "EXPIRED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded ", "OK"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded ", "FAILED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded ", "EXPIRED"], timeoutInSeconds=1) is False

    # Restart in different FG state with different supervision configuration
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
        Delay(1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_DEGRADED_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_DEGRADED_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_DEGRADED_FGSTATE),
        CheckpointReport(CheckpointId=10)
    ])
    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10_degraded ", "OK"]) is True
    assert wait_for_matches(dlt, ["gsv_32_0 ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "FAILED"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED"], timeoutInSeconds=1) is False

@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=3000, exec="rb-phmd-exm").to_param()], indirect=True)
def test_alive_ring_buffer_overflow(restart_phm_exm, restart_ted, get_ted_facade, get_dlt, get_ssh, get_os_info):
    """
    .. test_spec:: test_alive_ring_buffer_overflow
        :id: TS_BINARY_ALIVE_RING_BUFFER_OVERFLOW
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            DD_RING_BUFFER_OVERFLOW

        **Alive supervision maintains the expired state once the ring buffer over flow happens and remains same in the
          expired state after the process restart**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with alive asv_32_0_10 active
                - Report checkpoint more than configured ring buffer size to move asv_32_0_10 to EXPIRED
                - Restart the process in FG state FG0_INIT_FGSTATE
                - Checkpoint asv_32_0_10 status is in EXPIRED state as overflow occurred already

            **Expected Result:**
                - In FG state FG0_INIT_FGSTATE, asv_32_0_10 is OK
                - Checkpoint asv_32_0_10 moves to EXPIRED after reporting checkpoint more than configured ring buffer size
                - Checkpoint asv_32_0_10 moves to DEACTIVATED as the process is terminated
                - Checkpoint asv_32_0_10 moves in EXPIRED after the process restart as the ring buffer overflow occured already

    """
    # 1
    restart_phm_success, _ = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True

    dlt.clear_list()
    event_flow = []
    for _ in range(501):
        event_flow.append(CheckpointReport(CheckpointId=10))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["data loss", "ring buffer occurred", "process_0"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED", "due to data loss"]) is True

    dlt.clear_list()
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True

    dlt.clear_list()
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"], timeoutInSeconds=1) is False
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED"]) is True

@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=1000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_alive_buffer").to_param()], indirect=True)
def test_alive_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_alive_buffer_size_usage
        :id: TS_BINARY_ALIVE_BUFFER_SIZE_USAGE
        :status: accepted
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
            SB_EXE_RB-PHMD

        **Alive supervision is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with alive supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with alive asv_32_0_10 active
                - Report checkpoints to fill 90% of the configured buffer size
                - Restart process to robustly enter next phm daemon cycle
                - Report checkpoints to fill 110% of the configured buffer size

            **Expected Result:**
                - Machine configuration is loaded with expected alive buffer size
                - Initially, asv_32_0_10 is in OK state
                - No buffer overflow occurs as long as buffer size is not exceeded
                - asv_32_0_10 moves to expired after history buffer overflow when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    bufferSize = 20

    # 1
    assert check_dlt_messages(restart_messages, ["Alive Supervision buffer size", str(bufferSize)])

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Verify that no overflow occurs when buffer size is not exceeded
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    for _ in range(int(0.9 * bufferSize)):
        event_flow.append(CheckpointReport(CheckpointId=10))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED", "due to data loss"], timeoutInSeconds=2) is False

    # Restart process
    wait_for_process_restart(ted, dlt)
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True

    # Verify that overflow occurs, when buffer size is exceeded
    dlt.clear_list()
    event_flow = []
    for _ in range(int(1.1 * bufferSize)):
        event_flow.append(CheckpointReport(CheckpointId=10))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "EXPIRED", "due to data loss"]) is True

