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
        - Dependent libraries without mocking
        - Runtime dependent daemons required for:
            - rb-phmd
            - DLT logging

**Test Design**
    The test used the default 'TestFramework' configuration. For details refer to:
        - tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml

    The following abbreviations are used for configuration elements:
        - dsv_32_0_0to4 ("DSV1")
        - asv_32_0_10 ("ASV1")
        - lsv_32_0_17_18_19 ("Logical SV1")
        - LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("Local SV1")

    The test reports checkpoints to the librb-phm via the tester daemon and phmtest-lib (plugin).
    The test specifies a checkpoint flow and forwards it to the phmtest-lib
    The test trigger the specified checkpoint flow (signal to phmtest-lib)
    The test verifies the rb-phmd internal state via DLT messages
"""
import time
import pytatoo
import pytest
import math
from conftest import PhmParams
from tools.check_dlt.check_dlt import check_dlt_messages_timestamps, check_dlt_messages, wait_for_matches_timestamps, wait_for_matches, phm_filter # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, ProcessQueueOverflow, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error

# These configured supervisions are relevant for below test cases:
#
# Configuration for Local Supervision "Local SV1":
# Alive/Deadline/Logical supervisions under LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0 ("Local SV1")
# are:
#   - dsv_32_0_0to4 ("DSV1")
#   - asv_32_0_10 ("ASV1")
#   - lsv_32_0_17_18_19 ("Logical SV1")

# Configuration for Alive Supervision "ASV1":
#   AliveReferenceCycle = 0.1 s, ExpectedAliveIndications = 5, FailedReferenceCyclesTolerance = 2
#   MinMargin = 1, MaxMargin = 2
#   MinAliveIndications = 4, MaxAliveIndications = 7
#   CheckpointID = 10

# Configuration for Deadline Supervision "DSV1":
#   MinDeadline = 0.01 s, MaxDeadline = 0.1 s
#   Source checkpoint id = 0, Target checkpoint id = 4

# Configuration for Logical Supervision "Logical SV1"
#   Initial CP: 17
#   Final CP: 19
#   Transitions: 17->18, 18->19

# Hint: If a deadline, logical or alive supervision is yet to receive first data, it will be in OK state.

LocalSupervisionProc0Prot0="LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0"
LocalSupervisionProc0Prot2="LocalSupervision_of_phm_librb_phmtest_process_0_1071486084_prototype_2"
LocalSupervisionProc1Prot0="LocalSupervision_of_phm_librb_phmtest_process_1_1589586269_prototype_0"

# Assert state transitions for a given supervision
# Args:
#   supervision_name : The name of the supervision
#   startup_msg : The messages from PHM startup to check for the initial state
#   initial : The name of the initial state (e.g. 'OK')
#   source : The name of the subsequent state (e.g. 'FAILED')
#   target : The name of the subsequent state (e.g. 'EXPIRED') (optional)
#
# Postcondition:
#   Chronological order of states initial < source < target
def assert_state_transition(supervision_name : str, startup_msg, dlt: pytatoo.dlt.DltReader, initial : str, source : str, target : str =None):
    
    if initial != None:
        flag_found, timeLsvInitialState = \
            check_dlt_messages_timestamps(startup_msg, [supervision_name, initial])
        assert flag_found is True

    flag_found, timeLsvSourceState = \
        wait_for_matches_timestamps(dlt, [supervision_name, source])
    assert flag_found is True

    if initial != None:
        assert (timeLsvInitialState[0] < timeLsvSourceState[0]) is True

    if target:
        flag_found, timeLsvTargetState = \
            wait_for_matches_timestamps(dlt, [supervision_name, target])
        assert flag_found is True
        assert (timeLsvSourceState[0] < timeLsvTargetState[0]) is True


# see assert_state_transition()
def assert_local_state_transition(startup_msg, dlt: pytatoo.dlt.DltReader, initial : str, source : str, target : str =None):
    assert_state_transition("LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", startup_msg, dlt, initial, source, target)


# see assert_state_transition()
def assert_logical_state_transition(startup_msg, dlt: pytatoo.dlt.DltReader, initial : str, source : str, target : str =None):
    assert_state_transition("lsv_32_0_17_18_19", startup_msg, dlt, initial, source, target)


# see assert_state_transition()
def assert_alive_state_transition(startup_msg, dlt: pytatoo.dlt.DltReader, initial : str, source : str, target : str =None):
    assert_state_transition("asv_32_0_10 ", startup_msg, dlt, initial, source, target)


# see assert_state_transition()
def assert_deadline_state_transition(startup_msg, dlt: pytatoo.dlt.DltReader, initial : str, source : str, target : str =None):
    assert_state_transition("dsv_32_0_0to4 ", startup_msg, dlt, initial, source, target)


def test_local_deadline_ok_to_expired(restart_phm_and_ted, get_ted_plugin, get_dlt, get_ssh, get_os_info):
    """
    .. test_spec:: test_local_deadline_ok_to_expired
        :id: TS_BINARY_LOCAL-DEADLINE-OK-TO-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00206,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->EXPIRED, when deadline supervision switches from OK->EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1" and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Deadline Supervision "DSV1" under local supervision "Local SV1" is incorrect. All other supervisions in that
                  local supervision "Local SV1" are correct.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is EXPIRED.

    """

    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # All Alive/Deadline/Logical supervisions under local supervision "Local SV1" are correct.
    # OK cycle
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=80))

    # Deadline Supervision "DSV1" is incorrect. All other Alive/Deadline/Logical supervisions under local supervision "Local SV1"
    # are correct.
    # Expired cycle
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

    assert_local_state_transition(restart_messages, dlt, "OK", "EXPIRED")


def test_local_alive_ok_to_failed_to_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_ok_to_failed_to_expired
        :id: TS_BINARY_LOCAL-ALIVE-OK-TO-FAILED-TO-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00206,
            SWS_PHM_00207,
            SWS_PHM_00210,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision transitions 
        from OK->FAILED->EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1"and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect (for 3 cycles - 0.3 s). All
                  other supervisions in that local supervision are correct.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is FAILED.
                - Local supervision "Local SV1" is EXPIRED.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # All Alive/Deadline/Logical supervisions under local supervision "Local SV1" are correct.
    # OK cycle
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=85))

    # Alive Supervision "ASV1" is incorrect. All other Alive/Deadline supervisions under local supervision "Local SV1" are
    # correct.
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

    assert_local_state_transition(restart_messages, dlt, "OK", "FAILED", "EXPIRED")

def test_local_logical_ok_to_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_logical_ok_to_expired
        :id: TS_BINARY_LOCAL-LOGICAL-OK-TO-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00206,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->EXPIRED, when logical supervision switches from OK->EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1" and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Logical Supervision "Logical SV1" under local supervision "Local SV1" is incorrect due to invalid initial checkpoint reported.
                  All other supervisions in that local supervision "Local SV1" are correct.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is EXPIRED.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []
    # Wrong initial checkpoint reported for logical supervision "Logical SV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=18, DelayInMs=0))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    assert_logical_state_transition(restart_messages, dlt, "OK", "EXPIRED")
    assert_local_state_transition(restart_messages, dlt, "OK", "EXPIRED")


def test_local_alive_failed_ok(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_failed_ok
        :id: TS_BINARY_LOCAL-ALIVE-FAILED-TO-OK
        :status: accepted
        :tests:
            SWS_PHM_00209,
            SWS_PHM_00207,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->FAILED->OK, when alive supervision switches from 
        OK->FAILED->OK.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1" and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect for only 1 cycle. All
                  other supervisions in that local supervision are correct.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is FAILED.
                - Local supervision "Local SV1" is OK.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # All Alive/Deadline/Logical supervisions under local supervision "Local SV1" are correct initially.

    # Alive Supervision "ASV1" is incorrect (1 failed cycle)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=100))

    # Alive Supervision "ASV1" is correct for the next 3 cycles. Local Supervision will be correct again.
    for i in range(0, 3):
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=0))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    assert_local_state_transition(restart_messages, dlt, "OK", "FAILED", "OK")

def test_local_alive_logical_failed_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_logical_failed_expired
        :id: TS_BINARY_LOCAL-ALIVE-LOGICAL-FAILED-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00207,
            SWS_PHM_00209,
            SWS_PHM_00210,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision switches from 
        OK->FAILED and logical supervision switches from OK->EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1"and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect (for 1 cycle - 0.1 s) thus moving the local supervision to FAILED.
                - Logical Supervision "Logical SV1" is incorrect by reporting an invalid start checkpoint, thus moving the local supervision from FAILED to EXPIRED.
                - Alive Supervision "ASV1" is reported correctly again, but not changing the local supervision status.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is FAILED.
                - Local supervision "Local SV1" is EXPIRED.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Alive Supervision "ASV1" is incorrect (1 failed cycle)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=110))
    # Wrong initial checkpoint for Logical Supervision "Logical SV1" while local supervision is already FAILED
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=18, DelayInMs=0))
    # Report Alive Supervision correctly
    for i in range(0, 2):
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=0))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    assert_local_state_transition(restart_messages, dlt, "OK", "FAILED", "EXPIRED")
    assert_logical_state_transition(restart_messages, dlt, "OK", "EXPIRED")
    assert_alive_state_transition(restart_messages, dlt, "OK", "FAILED")

    # Local Supervision never went back to state "OK"
    assert check_dlt_messages(dlt.get_list(), ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", "OK"]) is False
    # Assert that local supervision did go to EXPIRED because of logical supervision failure and not because alive supervision eventually expired
    alivefound,timestampAliveExpired = wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " EXPIRED"])
    localfound,timestampLocalExpired = wait_for_matches_timestamps(dlt, ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", " EXPIRED"])
    assert alivefound and localfound and timestampLocalExpired[0] < timestampAliveExpired[0]


def test_local_alive_deadline_failed_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_deadline_failed_expired
        :id: TS_BINARY_LOCAL-ALIVE-DEADLINE-FAILED-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00207,
            SWS_PHM_00209,
            SWS_PHM_00210,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->FAILED->EXPIRED, when alive supervision switches from 
        OK->FAILED and deadline supervision switches from OK->EXPIRED.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1"and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect (for 1 cycle - 0.1 s) thus moving the local supervision to FAILED.
                - Deadline Supervision "DSV1" is incorrect by reporting two source checkpoints consecutively, thus moving the local supervision from FAILED to EXPIRED.
                - Alive Supervision "ASV1" is reported correctly again, but not changing the local supervision status.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is FAILED.
                - Local supervision "Local SV1" is EXPIRED.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Alive Supervision "ASV1" is incorrect (1 failed cycle)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=95))
    # Reporting two source checkpoints consecutively for deadline supervision "DSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=5))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=0))
    # Report Alive Supervision correctly
    for i in range(0, 2):
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=0))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))
        part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    assert_local_state_transition(restart_messages, dlt, "OK", "FAILED", "EXPIRED")
    assert_deadline_state_transition(restart_messages, dlt, "OK", "EXPIRED")
    assert_alive_state_transition(restart_messages, dlt, "OK", "FAILED")

    # Local Supervision never went back to state "OK"
    assert check_dlt_messages(dlt.get_list(), ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", "OK"]) is False

    # Assert that local supervision did go to EXPIRED because of deadline supervision failure and not because alive supervision eventually expired
    alivefound,timestampAliveExpired = wait_for_matches_timestamps(dlt, ["asv_32_0_10 ", " EXPIRED"])
    localfound,timestampLocalExpired = wait_for_matches_timestamps(dlt, ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", " EXPIRED"])
    assert alivefound and localfound and timestampLocalExpired[0] < timestampAliveExpired[0]


@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=3000).to_param()], indirect=True)
def test_local_alive_logical_same_cycle_ok_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_logical_same_cycle_ok_expired
        :id: TS_BINARY_LOCAL-ALIVE-LOGICAL-SAME-CYCLE-OK-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00207,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->EXPIRED, when alive supervision and logical supervision 
        fail in the same cycle.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - PHM Daemon is started with a large cycle time to ensure that multiple supervisions fail during the same cycle
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1"and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect (for 1 cycle - 0.1 s) and logical supervision "Logical SV1" fails
                  during the same supervision cycle.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is EXPIRED.
    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Alive Supervision "ASV1" is incorrect (subsequent checkpoints missing)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=0))
    # Wrong initial checkpoint for Logical Supervision "Logical SV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=18, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Assert that local supervision did go to EXPIRED because of logical supervision failure and not because of alive 
    # supervision (eventually expired)
    # Note: Logical supervision detects invalid checkpoint before alive reference cycle. Due to this reason, logical
    # supervision takes local supervision to EXPIRED state.
    alivefound,timestampAliveExpired = wait_for_matches_timestamps(dlt, ["asv_32_0_10", " EXPIRED"])
    logicalfound,timestampLogicalExpired = wait_for_matches_timestamps(dlt, ["lsv_32_0_17_18_19", " EXPIRED"])
    localfound,timestampLocalExpired = wait_for_matches_timestamps(dlt, \
       ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", " EXPIRED", "due to expired Logical"])
    assert alivefound and localfound and timestampLogicalExpired[0] <= timestampLocalExpired[0]


@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=3000).to_param()], indirect=True)
def test_local_alive_deadline_same_cycle_ok_expired(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_local_alive_deadline_same_cycle_ok_expired
        :id: TS_BINARY_LOCAL-ALIVE-DEADLINE-SAME-CYCLE-OK-EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00207,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Local Supervision switches from OK->EXPIRED, when alive supervision and deadline supervision 
        fail in the same cycle.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - PHM Daemon is started with a large cycle time to ensure that multiple supervisions fail during the same cycle
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Configuration: Alive Supervision "ASV1", Logical Supervision "Logical SV1"and Deadline supervision "DSV1" are configured under Local
                  supervision "Local SV1".
                - All supervisions under local supervision "Local SV1" are correct.
                - Alive Supervision "ASV1" under local supervision "Local SV1" is incorrect (for 1 cycle - 0.1 s) and deadline supervision "DSV1" fails
                  during the same supervision cycle.

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" is EXPIRED.
    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Alive Supervision "ASV1" is incorrect (subsequent checkpoints missing)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=10, DelayInMs=0))
    # Reporting source checkpoint, but missing target checkpoint for deadline supervision "DSV1"
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=5))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Assert that local supervision did go to EXPIRED because of deadline supervision failure and not because of alive 
    # supervision (eventually expired)
    # Note: Due to debouncing, alive supervision goes to expired after deadline supervision reaches expired state.
    alivefound,timestampAliveExpired = wait_for_matches_timestamps(dlt, ["asv_32_0_10", " EXPIRED"])
    deadlinefound,timestampDeadlineExpired = wait_for_matches_timestamps(dlt, ["dsv_32_0_0to4", " EXPIRED"])
    localfound,timestampLocalExpired = wait_for_matches_timestamps(dlt, \
        ["LocalSupervision_of_phm_librb_phmtest_process_0_1589586269_prototype_0", " EXPIRED", "due to expired Deadline"])
    assert alivefound and localfound and timestampDeadlineExpired[0] <= timestampLocalExpired[0]

def test_local_ok_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_ok_deactivated
        :id: TS_BINARY_LOCAL-OK-DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00211,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Local Supervision switches from OK->DEACTIVATED, when the process of the Supervised Entity is terminated**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface with phmtest and exm plugins
            3. Setup and trigger checkpoint flow:
                - Report checkpoints for Alive Supervision "ASV1" correctly
                - Send process update for Process Termination

            **Expected Result:**
                - Local supervision "Local SV1" is OK.
                - Local supervision "Local SV1" switches to DEACTIVATED.
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade
    
    # 3. Setup and trigger event flow:
    event_flow = []
    # Process Startup
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(Delay(5))

    # Alive supervision is OK
    for i in range(0,5):
        event_flow.append(CheckpointReport(CheckpointId=10))
        event_flow.append(Delay(20))

    # Process Termination, Alive supervision is DEACTIVATED
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=UNUSED_FG_STATE))

    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert_local_state_transition(restart_messages, dlt, initial=None, source="OK", target="DEACTIVATED")
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True

    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(messages, ["asv_32_0_10 ", " FAILED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", " EXPIRED"]) is False

def test_local_deactivated_ok(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_deactivated_ok
        :id: TS_BINARY_LOCAL-DEACTIVATED-OK
        :status: accepted
        :tests:
            SWS_PHM_00214,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Local Supervision switches from DEACTIVATED->OK**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface with phmtest and exm plugins
            3. Setup and trigger checkpoint flow:
                - Process is not running, Local Supervision state is DEACTIVATED
                - Process is started in a FGState with supervision configured

            **Expected Result:**
                - Local supervision "Local SV1" is DEACTIVATED.
                - Local supervision "Local SV1" switches to OK.
    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade
    
    # 3
    event_flow = []

    dlt: pytatoo.dlt.DltReader = get_dlt

    # Process Startup in FG state without supervision
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=UNUSED_FG_STATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=UNUSED_FG_STATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=UNUSED_FG_STATE))
    ted.setup(event_flow)
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", LocalSupervisionProc0Prot0])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=1) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"], timeoutInSeconds=2) is False

    # FG State changes to a state with supervision
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "OK"])

def verify_failed_alive_reference_cycle_reset(dlt: pytatoo.dlt.DltReader, ted : TedFacade):
    """
    Helper Method: Restart the process and move alive supervision asv_32_0_10 to failed.
    Verify that failed supervision cycles is reset to 0.

    :param: dlt The DLT interface
    :param: ted The TED interface
    """
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LocalSupervisionProc0Prot0, "FAILED"])
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "Failed supervision cycles", "1 / 2"])


def test_local_expired_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_expired_deactivated
        :id: TS_BINARY_LOCAL-EXPIRED-DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00215,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Local Supervision switches from EXPIRED->DEACTIVATED and resets failed alive reference cycle to 0**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface with phmtest and exm plugins
            3. Setup and trigger checkpoint flow:
                - Start process in mode with supervision
                - Bring alive supervision to FAILED and EXPIRED (alive supervision ASV1 has a tolerance of 2 failed cycles)
                - Terminate Process, moving Alive and Local Supervision to DEACTIVATED
                - Restart Process
                - Move Alive Supervision to FAILED

            **Expected Result:**
                - Local supervision "Local SV1" is moved to FAILED and subsequently EXPIRED after three failed alive reference cylces
                - Local supervision "Local SV1" switches to DEACTIVATED upon process termination
                - Local supervision "Local SV1" switches to OK upon process restart
                - Local supervision "Local SV1" switches to FAILED after one failed alive reference cycle
                - Failed supervision cycles for alive supervision start counting again from 1 (so the counter was reset before)
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade
    
    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(320))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_MODEA_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "Failed supervision cycles", "2 / 2"])
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    assert_local_state_transition(restart_messages, dlt, initial=None, source="EXPIRED", target="DEACTIVATED")
    dlt.clear_list()

    verify_failed_alive_reference_cycle_reset(dlt, ted)

def test_local_failed_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_failed_deactivated
        :id: TS_BINARY_LOCAL-FAILED-DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00212,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Local Supervision switches from FAILED->DEACTIVATED and resets failed alive reference cycle to 0**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface with phmtest and exm plugins
            3. Setup and trigger checkpoint flow:
                - Start process in mode with supervision
                - Bring alive supervision to FAILED
                - Terminate Process, moving alive and local supervision to DEACTIVATED
                - Restart Process
                - Move Alive Supervision to FAILED

            **Expected Result:**
                - Local supervision "Local SV1" is moved to FAILED after one failed alive reference cycle
                - Local supervision "Local SV1" switches to DEACTIVATED upon process termination
                - Local supervision "Local SV1" switches to OK upon process restart
                - Local supervision "Local SV1" switches to FAILED after one failed alive reference cycle
                - Failed supervision cycles for alive supervision start counting again from 1 (so the counter was reset before)
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade
    
    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=10))
    event_flow.append(Delay(110))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_MODEA_FGSTATE))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, ["asv_32_0_10 ", "Failed supervision cycles", "1 / 2"])
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert_local_state_transition(restart_messages, dlt, initial=None, source="OK", target="FAILED")
    assert_local_state_transition(restart_messages, dlt, initial=None, source="FAILED", target="DEACTIVATED")
    assert check_dlt_messages(dlt.get_list(), ["asv_32_0_10 ", "EXPIRED"]) is False
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_TERMINATED]) is True
    dlt.clear_list()

    verify_failed_alive_reference_cycle_reset(dlt, ted)

def test_local_deactivated_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_deactivated_deactivated
        :id: TS_BINARY_LOCAL-DEACTIVATED-DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00204,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Local Supervision stays DEACTIVATED and resets failed alive reference cycle to 0**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface with phmtest and exm plugins
            3. Setup and trigger checkpoint flow:
                - Machine is in FG0_INIT_FGSTATE, but process PHMTEST_0_PROCESS is not started (state is TERMINATED)
                - Process PHMTEST_0_PROCESS starts in a FG state without supervision configured

            **Expected Result:**
                - Local supervision "Local SV1" starts in DEACTIVATED
                - Local supervision "Local SV1" stays in DEACTIVATED since process is not started
                - Local supervision "Local SV1" stays in DEACTIVATED when process is started in FG state without configured supervision
                - Same expectation applies to the individual supervisions Alive asv_32_0_10, Deadline dsv_32_0_0to4, Logical lsv_0
    """
    # 1
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2
    ted : TedFacade = get_ted_facade
    
    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE),
        Delay(100),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=UNUSED_FG_STATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=UNUSED_FG_STATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=UNUSED_FG_STATE)
    ])
    ted.start_flow()

    # Verify that local supervision starts and stays DEACTIVATED, as well as configured alive, deadline and logical supervision
    # It is ensured by the implementation that upon construction the supervision is set to DEACTIVATED
    assert check_dlt_messages(restart_messages, ["Successfully created", LocalSupervisionProc0Prot0]) is True
    assert check_dlt_messages(restart_messages, ["Successfully created", "asv_32_0_10"]) is True
    assert check_dlt_messages(restart_messages, ["Successfully created", "dsv_32_0_0to4"]) is True
    assert check_dlt_messages(restart_messages, ["Successfully created", "lsv_0"]) is True
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True

    time.sleep(2)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, [LocalSupervisionProc0Prot0, "OK"]) is False
    assert check_dlt_messages(messages, [LocalSupervisionProc0Prot0, "EXPIRED"]) is False
    assert check_dlt_messages(messages, [LocalSupervisionProc0Prot0, "FAILED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "OK"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["asv_32_0_10 ", "FAILED"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "OK"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "FAILED"]) is False
    assert check_dlt_messages(messages, ["lsv_0 ", "OK"]) is False
    assert check_dlt_messages(messages, ["lsv_0 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["lsv_0 ", "FAILED"]) is False


def helper_process_restarts(processRuns : int, dlt: pytatoo.dlt.DltReader, ted : TedFacade):
    """
    Helper method to send a number of process start and termination events

    Args:
    :param processRuns: The number of process runs. Each run is a start and subsequent termination of a process
    :param dlt: The DLT interface
    :param ted: The TED interface
    """
    event_flow=[]
    for _ in range(processRuns):
        event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
        event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
        event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
        event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATING, fgStatePath=FG0_INIT_FGSTATE))
        event_flow.append(ProcessEvent(asrPath=PHMTEST_1_PROCESS, processStateId=PROC_TERMINATED, fgStatePath=FG0_INIT_FGSTATE))
    ted.setup(event_flow)
    dlt.clear_list()
    ted.start_flow()

def helper_wait_for_next_phm_cycle(dlt: pytatoo.dlt.DltReader, ted : TedFacade):
    """
    Wait for some event to be processed by PHM.
    After PHM reacted to some event (here: process restart) with a DLT log it will go to sleep for the remaining cycle time.

    Args:
    :param dlt: DLT interface
    :param ted: TED interface
    """
    helper_process_restarts(processRuns=1, dlt=dlt, ted=ted)
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"])

@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=1000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_local_buffer").to_param()], indirect=True)
def test_local_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_local_buffer_size_usage
        :id: TS_BINARY_LOCAL_BUFFER_SIZE_USAGE
        :status: accepted
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
            SB_EXE_RB-PHMD

        **Local supervision is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            Setup:
                Local Supervision `LocalSupervisionProc1Prot0` aggregates the status of two elementary supervisions
                dsv_32_1_0to4 and dsv_32_1_0to4_gsv_tolerance
                Note: Both supervisions start with the same prefix and will both be counted if searching the log for the prefix
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with local supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Restart the process1 several times to generate state changes of associated supervisions from OK->DEACTIVATED,
                staying below the configured buffer size
                - Restart the process several times to generate state changes of associated supervisions from OK->DEACTIVATED,
                causing more state changes than the configured local supervision buffer

            **Expected Result:**
                - Machine configuration is loaded with expected local buffer size
                - Initially, local supervision is in OK state
                - No buffer overflow occurs as long as buffer size is not exceeded
                - local supervision moves to expired after history buffer overflow when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    bufferSize = 20
    associatedSupervisions = 2.0
    eventsPerProcessRun = 2.0
    # The percentage of the buffer that should be utilized is described by the `factor` (i.e. 90% = 0.9)
    # Results needs to be divided by `eventsPerProcessRun` because one process run contains two process events (activation and deactivation)
    # Results need to be divided by the number of supervisions, that are attached to the local supervision. Each supervision
    # will push its state change to the local supervision history buffer
    calcProcessRuns = lambda factor : math.ceil((factor * bufferSize) / (eventsPerProcessRun * associatedSupervisions))

    # 1
    assert check_dlt_messages(restart_messages, ["Local Supervision buffer size", str(bufferSize)])

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Verify that no overflow occurs when buffer size is not exceeded
    helper_process_restarts(calcProcessRuns(0.9), dlt, ted)

    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "OK"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED", "due to data loss"], timeoutInSeconds=1) is False
    _, timestampsOk = check_dlt_messages_timestamps(dlt.get_list(), ["dsv_32_1_0to4", "OK"])
    _, timestampsDeactivated = check_dlt_messages_timestamps(dlt.get_list(), ["dsv_32_1_0to4", "DEACTIVATED"])
    assert (len(timestampsOk) + len(timestampsDeactivated)) <= bufferSize

    # We need to make sure the restart of processes does not spread across two daemon cycles
    helper_wait_for_next_phm_cycle(dlt, ted)

    # Verify that overflow occurs, when buffer size is exceeded
    helper_process_restarts(calcProcessRuns(1.1), dlt, ted)

    assert wait_for_matches(dlt, [LocalSupervisionProc1Prot0, "EXPIRED", "due to data loss"]) is True
    _, timestampsOk = check_dlt_messages_timestamps(dlt.get_list(), ["dsv_32_1_0to4", "OK"])
    _, timestampsDeactivated = check_dlt_messages_timestamps(dlt.get_list(), ["dsv_32_1_0to4", "DEACTIVATED"])
    assert (len(timestampsOk) + len(timestampsDeactivated)) > bufferSize
