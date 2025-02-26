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
import time
import pytatoo
import paramiko
import logging
import pytest
from conftest import wait_for_process_restart, PhmParams # pylint: disable=import-error
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches, phm_filter  # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, TedFacade  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com import TedCom  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error

# ------------------------------------------------------------------------------
def test_logical_only_configuration_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_only_configuration_pos
        :id: TS_BINARY_LOGICAL-ONLY-CONFIGURATION-POS
        :status: accepted
        :tests:
            ASWS_HM_00296,
            ASWS_HM_00297,
            TPS_MANI_03509,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision does not detect a supervision failure
        if there is no checkpoint reported.**

        **Note** TPS_MANI_03509 is on purpose only linked to one logical supervision test.
        The selection of this single logical supervision test is unimportant.

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - All Logical Supervisions graphs stay inactive ->
                      no switch to EXPIRED for 'lsv_0' and 'lsv_1' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # - / 29 / CP not belonging by any supervision
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=29, DelayInMs=0))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_simplest_supervision_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_simplest_supervision_pos
        :id: TS_BINARY_LOGICAL-SIMPLEST-SUPERVISION-POS
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00273,
            ASWS_HM_00296,
            ASWS_HM_00331,
            TPS_MANI_03510,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision does not detect a supervision failure
        if the simplest graph is configured.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_0' switches to OK state ->
                      no switch to EXPIRED for 'lsv_0' observable
                    - Logical Supervision 'lsv_1' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_1' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_0 / 20 / initial CP
    # lsv_0 / 21 / final CP
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=20, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=21, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_start_with_2nd_initial_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_start_with_2nd_initial_pos
        :id: TS_BINARY_LOGICAL-START-WITH-2ND-INITIAL-POS
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00273,
            ASWS_HM_00296,
            ASWS_HM_00297,
            TPS_MANI_03510,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision does not detect a supervision failure
        if the first reported checkpoint is an initial checkpoint which is a child
        checkpoint of another initial checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 23 / initial CP, child node of initial CP 22
    # -     / 29 / CP not belonging by any supervision
    # lsv_1 / 24 / final CP
    # NOTE: Also checks if a CP not belonging to the logical supervision has no influence
    #       to that logical supervision!
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=23, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=29, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=24, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ", "Logical Supervision ( lsv_1 ", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_cycle_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_cycle_pos
        :id: TS_BINARY_LOGICAL-CYCLE-POS
        :status: accepted
        :tests:
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision does not detect a supervision failure
        if there are cycles in the graph.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 22 / initial CP
    # lsv_1 / 23 / -
    # lsv_1 / 22 / initial CP
    # lsv_1 / 23 / -
    # lsv_1 / 24 / final CP
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=23, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=23, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=24, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_", ") switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_self_transition_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_self_transition_pos
        :id: TS_BINARY_LOGICAL-SELF-TRANSITION-POS
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision does not detect a supervision failure
        if there is a self-transition in the graph.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 22 / initial CP
    # lsv_1 / 25 / -
    # lsv_1 / 25 / -
    # lsv_1 / 25 / -
    # lsv_1 / 24 / final CP
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=24, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_multiple_supervisions_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_multiple_supervisions_pos
        :id: TS_BINARY_LOGICAL-MULTIPLE-SUPERVISIONS-POS
        :status: accepted
        :tests:
            ASWS_HM_00271,
            ASWS_HM_00295,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that multiple Logical Supervisions do not detect supervision failures
        if their graphs are active concurrently.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_0' switches to OK state ->
                      no switch to EXPIRED for 'lsv_0' observable
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 22 / initial CP
    # lsv_0 / 20 / initial CP
    # lsv_1 / 25 / -
    # lsv_0 / 21 / final CP
    # lsv_1 / 24 / final CP
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=20, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=21, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=24, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ", "Logical Supervision ( lsv_1 ", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_start_at_non_initial_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_start_at_non_initial_neg
        :id: TS_BINARY_test_LOGICAL-START-AT-NON-INITIAL-NEG
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if the
        first reported checkpoint is not an initial checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 25 / non-initial CP -> incorrect supervision result
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_1 ) switched to EXPIRED due to invalid graph entry. "
              "Reported checkpoint 25 is no initial checkpoint"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_non_existing_transition_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_non_existing_transition_neg
        :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION-NEG
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if there
        is a checkpoint transition performed which is not configured. The last reported checkpoint
        is neither an initial or final checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 27 / initial CP
    # lsv_1 / 23 / not a child of CP 27 -> incorrect supervision result
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=27, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=23, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_1 ) switched to EXPIRED due to invalid graph transition. "
              "There is no transition from checkpoint 27 to 23"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_non_existing_transition2_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_non_existing_transition2_neg
        :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION2-NEG
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if there
        is a checkpoint transition performed which is not configured. The last reported checkpoint
        is the correct final checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 22 / initial CP
    # lsv_1 / 26 / not a child of CP 22, final CP -> incorrect supervision result
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=26, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_1 ) switched to EXPIRED due to invalid graph transition. "
              "There is no transition from checkpoint 22 to 26"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_non_existing_transition3_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_non_existing_transition3_neg
        :id: TS_BINARY_LOGICAL-NON-EXISTING-TRANSITION3-NEG
        :status: accepted
        :tests:
            ASWS_HM_00252,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if there
        is a checkpoint transition performed which is not configured. Therefore the initial
        checkpoint is reported multiple times in a row.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 27 / initial CP
    # lsv_1 / 27 / not a child of CP 27, initial CP -> incorrect supervision result
    # lsv_1 / 28 / final CP -> keep incorrect supervision result
    # NOTE: Also checks if a EXPIRED state is not revoked by a following valid transition!
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=27, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=27, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=28, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_1 ) switched to EXPIRED due to invalid graph transition. "
              "There is no transition from checkpoint 27 to 27"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_start_at_final_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_start_at_final_neg
        :id: TS_BINARY_LOGICAL-START-AT-FINAL-NEG
        :status: accepted
        :tests:
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if the
        first reported checkpoint is a final checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_1' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_0' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 24 / final CP -> incorrect supervision result
    # lsv_1 / 27 / initial CP -> keep incorrect supervision result
    # lsv_1 / 28 / final CP -> keep incorrect supervision result
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=24, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=27, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=28, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_1 ) switched to EXPIRED due to invalid graph entry. "
              "Reported checkpoint 24 is no initial checkpoint"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_final_after_final_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_final_after_final_neg
        :id: TS_BINARY_LOGICAL-FINAL-AFTER-FINAL-NEG
        :status: accepted
        :tests:
            ASWS_HM_00296,
            ASWS_HM_00331,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is detecting a supervision failure if a
        final checkpoint is reported multiple times in a row.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_0' switches to EXPIRED state
                    - Logical Supervision 'lsv_1' graph stay inactive ->
                      no switch to EXPIRED for 'lsv_1' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_0 / 20 / initial CP
    # lsv_0 / 21 / final CP
    # lsv_0 / 21 / final CP -> incorrect supervision result
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=20, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=21, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=21, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_0 ) switched to EXPIRED due to invalid graph entry. "
              "Reported checkpoint 21 is no initial checkpoint"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_1 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_one_fail_of_multiple_supervisions_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_one_fail_of_multiple_supervisions_neg
        :id: TS_BINARY_LOGICAL-ONE-FAIL-OF-MULTIPLE-SUPERVISIONS-NEG
        :status: accepted
        :tests:
            ASWS_HM_00271,
            ASWS_HM_00296,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that multiple Logical Supervisions are not influencing each other when a
        supervision failure happens in one Logical Supervision.
        The failure is resulting from a checkpoint transition which is not configured.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_0' switches to EXPIRED state
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / checkpoint / note):
    # lsv_1 / 22 / initial CP
    # lsv_0 / 20 / initial CP
    # lsv_1 / 25 / -
    # lsv_0 / 20 / initial CP, not a child of CP 20 -> incorrect supervision result
    # lsv_1 / 26 / final CP
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=22, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=20, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=25, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=20, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=26, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_0 ) switched to EXPIRED due to invalid graph transition. "
              "There is no transition from checkpoint 20 to 20"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_1 ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_across_supervised_entities_pos(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_across_supervised_entities_pos
        :id: TS_BINARY_LOGICAL-ACROSS-SUPERVISED-ENTITIES-POS
        :status: accepted
        :tests:
            ASWS_HM_00460,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Logical Supervision is working across multiple Supervised Entities w/o supervision failure.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_0' switches to OK state ->
                      no switch to EXPIRED for 'lsv_0' observable
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable
                    - Logical Supervision 'lsv_2' switches to OK state ->
                      no switch to EXPIRED for 'lsv_2' observable

    """
    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / Instance Specifier of Supervised Entity / checkpoint / note):
    # lsv_2 / SE1 / 100 / initial CP
    # lsv_2 / SE1 / 101 /
    # lsv_2 / SE1 / 102 /
    # lsv_2 / SE2 / 121 /
    # lsv_2 / SE2 / 122 / final CP
    #
    # with
    # SE1 := librb_phmtest_executable_0/rootswcomp/prototype_0
    # SE2 := librb_phmtest_executable_0/rootswcomp/prototype_1
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=100, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=101, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=102, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread2", "1", CheckpointId=121, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread2", "1", CheckpointId=122, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_2 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_", " ) switched to EXPIRED"], log=True) is False


# ------------------------------------------------------------------------------
def test_logical_across_supervised_entities_neg(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_logical_across_supervised_entities_neg
        :id: TS_BINARY_LOGICAL-ACROSS-SUPERVISED-ENTITIES-NEG
        :status: accepted
        :tests:
            ASWS_HM_00460,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that a Logical Supervision across multiple Supervised Entities is detecting a supervision failure.
        The failure is resulting from a checkpoint transition which is not configured.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:

                **Expected Result:**
                    - Logical Supervision 'lsv_2' switches to EXPIRED state
                    - Logical Supervision 'lsv_0' switches to OK state ->
                      no switch to EXPIRED for 'lsv_0' observable
                    - Logical Supervision 'lsv_1' switches to OK state ->
                      no switch to EXPIRED for 'lsv_1' observable

    """

    # Step 1

    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # Step 2

    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # Step 3

    # Checkpoint sequence (Logical Supervision / Instance Specifier of Supervised Entity / checkpoint / note):
    # lsv_2 / SE1 / 100 / initial CP
    # lsv_2 / SE1 / 101 /
    # lsv_2 / SE1 / 102 /
    # lsv_2 / SE2 / 121 /
    # lsv_2 / SE1 / 101 / not a child of CP 121 -> incorrect supervision result
    # lsv_2 / SE2 / 122 / final CP -> keep incorrect supervision result
    #
    # with
    # SE1 := librb_phmtest_executable_0/rootswcomp/prototype_0
    # SE2 := librb_phmtest_executable_0/rootswcomp/prototype_1
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=100, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=101, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=102, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread2", "1", CheckpointId=121, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "0", CheckpointId=101, DelayInMs=10))
    part_flow.append(CheckpointPartFlow("proc1", "thread2", "1", CheckpointId=122, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    # Wait until startup is finished
    assert wait_for_matches(
        dlt, ["Logical Supervision ( lsv_2 ) switched to EXPIRED due to invalid graph transition. "
              "There is no transition from checkpoint 102 to 101"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_0 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_1 ) switched to OK"]) is True
    assert check_dlt_messages(
        restart_messages, ["Logical Supervision ( lsv_2 ) switched to OK"]) is True
    messages = dlt.get_list_filtered(filters=[phm_filter])
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_0 ) switched to EXPIRED"], log=True) is False
    assert check_dlt_messages(
        messages, ["Logical Supervision ( lsv_1 ) switched to EXPIRED"], log=True) is False


def test_logical_fgstatechange_ok_deactivated(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_logical_fgstatechange_ok_deactivated
        :id: TS_BINARY_LOGICAL_FGSTATE_CONTINUATION_OK_DEACTIVATED
        :status: accepted
        :tests:
            SWS_PHM_00243,
            SB_EXE_RB-PHMD

        **Logical Supervision Status OK and DEACTIVATED are maintained over FG State changes**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in a FGState without supervision configured, leading to Logical Supervision being DEACTIVATED
                - FGState changes to another FG state without supervision configured

                - Process is started in a FGState with logical supervision configured, leading to Logical Supervision OK state
                - FGState is changed to a state where supervision is configured as well

            **Expected Result:**
                - Logical Supervision ( lsv_0 ) stays in DEACTIVATED on FG state without configured supervision

                - Logical Supervision ( lsv_0 ) activated (OK) when a FG state is reached with supervision configured
                - Logical Supervision ( lsv_0 ) still activated (OK) after FG State change with supervision configured
    """
    # 1
    restart_phm_success, phm_startup_msg = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    NonSupervisingFGState1 = "/logical/deactivated1"
    NonSupervisingFGState2 = "/logical/deactivated2"
    dlt: pytatoo.dlt.DltReader = get_dlt
 
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=NonSupervisingFGState1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=NonSupervisingFGState1),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState1),
        Delay(20),
        CheckpointReport(CheckpointId=20),
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState2),
        Delay(20),
        CheckpointReport(CheckpointId=20) 
    ])
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(phm_startup_msg, ["Successfully created", "lsv_0"])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    time.sleep(1)
    assert check_dlt_messages(dlt.get_list(), ["lsv_0 ", "OK"]) is False
    assert check_dlt_messages(dlt.get_list(), ["lsv_0 ", "FAILED"]) is False
    assert check_dlt_messages(dlt.get_list(), ["lsv_0 ", "EXPIRED"]) is False

    ted.setup([
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=20),
        Delay(10),
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE),
    ])

    dlt.clear_list()
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    assert wait_for_matches(dlt, ["asv_32_0_10 ", "OK"]) is True
    time.sleep(1)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["lsv_0 ", "FAILED"]) is False
    assert check_dlt_messages(messages, ["lsv_0 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["lsv_0 ", "DEACTIVATED"]) is False

def test_logical_fgstatechange_expired(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_logical_fgstatechange_expired
        :id: TS_BINARY_LOGICAL_FGSTATE_CONTINUATION_EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00243,
            TPS_MANI_03633,
            SB_EXE_RB-PHMD

        **Logical Supervision Status EXPIRED is maintained over FG State changes**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in a FGState with Logical Supervision configured
                - Report correct initial checkpoint, moving the logical supervision to OK
                - Report wrong next checkpoint, moving the logical supervision to EXPIRED
                - FGState changes to a FG state where the logical supervision is configured as well

            **Expected Result:**
                - Logical Supervision ( lsv_0 ) moves to EXPIRED due to wrong initial checkpoint
                - Logical Supervision ( lsv_0 ) is still EXPIRED after move to another FG state with same supervision configuration
    """
    # 1
    restart_phm_success, phm_startup_msg = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt
 
    ted.setup( [
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE),
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE),
        CheckpointReport(CheckpointId=20),
        Delay(10),
        CheckpointReport(CheckpointId=20),
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE),
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True

    assert wait_for_matches(dlt, ["lsv_0 ", "EXPIRED"]) is True
    time.sleep(1)

    # Verify that only one transition from OK->EXPIRED occurred and no additional transition between those states
    messages = dlt.get_list()
    check_dlt_messages(messages, ["lsv_0 ", "DEACTIVATED"]) is False
    ok_matches, ok_timestamps = check_dlt_messages_timestamps(messages, ["lsv_0 ", "OK"])
    expired_matches, expired_timestamps = check_dlt_messages_timestamps(messages, ["lsv_0 ", "EXPIRED"])
    assert ok_matches is True and len(ok_timestamps) == 1
    assert expired_matches is True and len(expired_timestamps) == 1
    assert ok_timestamps[0] < expired_timestamps[0]


@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=1000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_logical_buffer").to_param()], indirect=True)
def test_logical_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_logical_buffer_size_usage
        :id: TS_BINARY_LOGICAL_BUFFER_SIZE_USAGE
        :status: accepted
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
            SB_EXE_RB-PHMD

        **Logical supervision is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with logical supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with logical lsv_0 active
                - Report checkpoints to fill 90% of the configured buffer size
                - Restart process to robustly enter next phm daemon cycle
                - Report checkpoints to fill 110% of the configured buffer size

            **Expected Result:**
                - Machine configuration is loaded with expected logical buffer size
                - Initially, lsv_0 is in OK state
                - No buffer overflow occurs as long as buffer size is not exceeded
                - lsv_0 moves to expired after history buffer overflow when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    buffer_size = 20

    # 1
    assert check_dlt_messages(restart_messages, ["Logical Supervision buffer size", str(buffer_size)])

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Verify that no overflow occurs when buffer size is not exceeded
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    for _ in range(int( (0.9 * buffer_size)/2)):
        event_flow.append(CheckpointReport(CheckpointId=20))
        event_flow.append(CheckpointReport(CheckpointId=21))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "OK"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "EXPIRED", "due to data loss"], timeoutInSeconds=2) is False

    # Restart process
    wait_for_process_restart(ted, dlt)
    assert wait_for_matches(dlt, ["lsv_0 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["lsv_0 ", "OK"]) is True

    # Verify that overflow occurs, when buffer size is exceeded
    dlt.clear_list()
    event_flow = []
    for _ in range(int((1.1 * buffer_size)/2)):
        event_flow.append(CheckpointReport(CheckpointId=20))
        event_flow.append(CheckpointReport(CheckpointId=21))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["lsv_0 ", "EXPIRED", "due to data loss"]) is True