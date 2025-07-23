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
from conftest import PhmParams, wait_for_process_restart
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_timestamps, wait_for_matches # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow # pylint: disable=import-error
from tools.tester_daemon_com.ted_com import TedCom # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin # pylint: disable=import-error
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, ProcessQueueOverflow, TedFacade # pylint: disable=import-error
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error

def test_deadline_ok(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_ok
        :id: TS_BINARY_DEADLINE-OK
        :status: accepted
        :tests:
            ASWS_HM_00294,
            TPS_MANI_03511,
            TPS_MANI_03509,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Note** TPS_MANI_03511 and TPS_MANI_03509 are on purpose only linked to one deadline supervision test.
        The selection of this single deadline supervision test is unimportant.

        **Verify that deadline supervision is OK, with initial and final checkpoints reported on time with correct
        configuration.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Deadline

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Correct Deadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 correct

    assert check_dlt_messages(restart_messages, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 "],timeoutInSeconds=3) is False


def test_deadline_max_error(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_max_error
        :id: TS_BINARY_DEADLINE-MAX-ERROR
        :status: accepted
        :tests:
            ASWS_HM_00228,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Deadline Supervision expires when target checkpoint is not reached until maxDeadline.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Deadline
                - Failing MaxDeadline

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 incorrect
                - Deadline Supervision dsv_32_0_0to4 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Correct Deadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    # Failing MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 correct
    #   - Deadline Supervision dsv_32_0_0to4 incorrect

    assert check_dlt_messages(restart_messages, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "maximum deadline"]) is True


def test_deadline_min_error(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_min_error
        :id: TS_BINARY_DEADLINE-MIN-ERROR
        :status: accepted
        :tests:
            ASWS_HM_00294,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that Deadline supervision expires when target checkpoint is reported before minDeadline.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Deadline
                - Failing MinDeadline

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 correct
                - Deadline Supervision dsv_32_0_0to4 incorrect

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Correct Deadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    # Failing MinDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=1))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=0))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 correct
    #   - Deadline Supervision dsv_32_0_0to4 incorrect

    assert check_dlt_messages(restart_messages, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "minimum deadline"]) is True


def test_deadline_no_max(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_no_max
        :id: TS_BINARY_DEADLINE-NO-MAX
        :status: accepted
        :tests:
            TPS_MANI_03574,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that in the case that maxDeadline is set to infinity seconds and all checkpoints are reported 
        after minDeadline, deadline supervision is successful.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Simulate MaxDeadline (actual deadline = 2 s)

            **Expected Result:**
                - Deadline Supervision dsv_32_0_6to7 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_6to7:
    # MinDeadline = 0.010 s, MaxDeadline = Infinity s
    # Source checkpoint id = 6, Target checkpoint id = 7

    # Ignored MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=6, DelayInMs=2000))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=7, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_6to7 correct

    assert check_dlt_messages(restart_messages, ["dsv_32_0_6to7", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_6to7", " EXPIRED"], timeoutInSeconds=3) is False


def test_deadline_no_min(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_no_min
        :id: TS_BINARY_DEADLINE-NO-MIN
        :status: accepted
        :tests:
            TPS_MANI_03573,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that deadline supervision status doesn't fail if the target checkpoint is reported immediately 
        after the source checkpoint, i.e. when minDeadline is configured as 0 second.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Simulate MinDeadline (actual deadline = 0)

            **Expected Result:**
                - Deadline Supervision dsv_32_0_2to5 correct

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_2to5:
    # MinDeadline = 0 s, MaxDeadline = 1.5 s
    # Source checkpoint id = 2, Target checkpoint id = 5

    # Ignored MinDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=2, DelayInMs=0))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=5, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_2to5 correct

    assert check_dlt_messages(restart_messages, ["dsv_32_0_2to5", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_2to5", " EXPIRED"], timeoutInSeconds=3) is False


def test_deadline_consecutive_source(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_consecutive_source
        :id: TS_BINARY_DEADLINE-CONSECUTIVE-SOURCE
        :status: accepted
        :tests:
            ASWS_HM_00229,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the deadline supervision expires when source checkpoint is reported twice consecutively.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Consecutive source before maxDeadline

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 incorrect

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Missing Target checkpoint
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=40))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 incorrect

    assert check_dlt_messages(restart_messages, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "source", "consecutively"]) is True


def test_deadline_consecutive_target(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_consecutive_target
        :id: TS_BINARY_DEADLINE-CONSECUTIVE-TARGET
        :status: accepted
        :tests:
            ASWS_HM_00354,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the deadline supervision does not expire when target checkpoints are reported before source 
        checkpoint.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Report Target checkpoint 1 time
                - Correct Deadline (Source and Target)
                - Report Target checkpoint 4 times
                - Correct Deadline (Source and Target)

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 does NOT switch to incorrect
                  Note: Correct cannot be checked, only the healing (incorrect -> correct) can be verified.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Report Target checkpoint 1 time
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))

    # Correct Deadline (Source and Target)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))

    # Report Target checkpoint 4 times
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))

    # Correct Deadline (Source and Target)
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 does NOT switch to incorrect

    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED"], timeoutInSeconds=3) is False


def test_deadline_neither_source_target(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_deadline_neither_source_target
        :id: TS_BINARY_DEADLINE-NEITHER-SOURCE-TARGET
        :status: accepted
        :tests:
            ASWS_HM_00299,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the deadline supervision is unaffected by checkpoints which are neither source nor target 
        checkpoints.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Report checkpoints of the same Supervised Entity which are neither Source nor Target

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 does NOT switch to incorrect

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, _ = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s

    # Report checkpoints of the same Supervised Entity which are neither Source nor Target
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=1, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=2, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=3, DelayInMs=110))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 does NOT switch to incorrect

    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED"], timeoutInSeconds=3) is False


def test_deadline_different_processes(restart_phm_and_ted, get_dlt, get_ssh, get_ted_plugin):
    """
    .. test_spec:: test_deadline_different_processes
        :id: TS_BINARY_DEADLINE-DIFFERENT-PROCESSES
        :status: accepted
        :tests:
            TPS_MANI_03503,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that deadline supervision does not report failure when checkpoints which are configured for supervised 
        entity of another process are reported.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow for the first process (librb_phmtest_process_0):
                - Failing MaxDeadline

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 incorrect

            4. Setup and trigger checkpoint flow for the second process (librb_phmtest_process_1):
                - Failing MaxDeadline

            **Expected Result:**
                - Deadline Supervision dsv_32_1_0to4 incorrect

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow for the first process (librb_phmtest_process_0):
    #   - Failing MaxDeadline
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 incorrect

    assert check_dlt_messages(restart_messages, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "maximum deadline"]) is True
    assert wait_for_matches(dlt, ["dsv_32_1_0to4"], timeoutInSeconds=1) is False

    ssh.exec_command(f"\
        . /opt/vrte/phm_setup.sh; \
        PROCESSIDENTIFIER=librb_phmtest_process_1 \
        ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/saf-tester-daemon/etc/ecu-cfg/librb_phmtest_process_1 \
        /opt/vrte/saf-tester-daemon/bin/rb_ted -p 7001 --verbose 255 \
        2> /tmp/rb_ted-err.log > /tmp/rb_ted.log")

    time.sleep(3)
    ted = TedCom("127.0.0.1", 7001, 0.005)
    ted.load_plugin("librb_phmtest.so", "phm")
    ted.enter_plugin_mode("phm")

    ted_phm_plugin = TedComPhmPlugin(ted.get_socket(), "phm", 0.005)

    # 5. Setup and trigger checkpoint flow for the second process (librb_phmtest_process_1):
    #   - Failing MaxDeadline
    part_flow = []
    part_flow.append(CheckpointPartFlow("proc2", "thread1", "proc2/root/instance1", CheckpointId=0, DelayInMs=1001))
    part_flow.append(CheckpointPartFlow("proc2", "thread1", "proc2/root/instance1", CheckpointId=4, DelayInMs=0))

    dlt.clear_list()

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_1_0to4 incorrect

    assert check_dlt_messages(restart_messages, ["dsv_32_1_0to4", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_1_0to4", " EXPIRED", "maximum deadline"]) is True
    assert check_dlt_messages(dlt.get_list(), ["dsv_32_0_0to4 "], log=True) is False

def test_deadline_fgstatechange_deactivated_ok(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_deadline_fgstatechange_deactivated_ok
        :id: TS_BINARY_DEADLINE_FGSTATECHANGE_DEACTIVATED_OK
        :status: accepted
        :tests:
            SWS_PHM_00243,
            SB_EXE_RB-PHMD

        **Deadline Supervision maintains its OK and DEACTIVATED state across FG state changes**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process in a FG State that has deadline supervision not configured
                * Change FG State to a second state that also has deadline supervision not configured
                * Change FG State to a FG state that has deadline supervision configured
                * Initial checkpoint is reported
                * Change FG State to a second FG state that also has deadline supervision configured
                * Target checkpoint is reported in time

            **Expected Result:**
                * Deadline Supervision is deactivated
                * Deadline Supervision state does not change upon first FG state change
                * Deadline Supervision state changes to OK upon second FG state change
                * Deadline Supervision state stays OK upon third FG state change

    """
    # 1
    restart_phm_success, startup_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success

    # 2 
    ted : TedFacade = get_ted_facade

    # 3
    NonSupervisingFGState1 = "/deadline/deactivated1"
    NonSupervisingFGState2 = "/deadline/deactivated2"
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=NonSupervisingFGState1))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=NonSupervisingFGState1))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState1))
    event_flow.append(CheckpointReport(CheckpointId=0))
    event_flow.append(Delay(20))
    # Note: Exm will not actually inform about the FG state since the supervision config stays the same
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=NonSupervisingFGState2))
    event_flow.append(CheckpointReport(CheckpointId=0))
    event_flow.append(Delay(20))

    dlt: pytatoo.dlt.DltReader = get_dlt

    ted.setup(event_flow)
    ted.start_flow()

    # It is ensured by implementation that state is set to DEACTIVATED during construction
    assert check_dlt_messages(startup_messages, ["Successfully created", "dsv_32_0_0to4"])
    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    time.sleep(2)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "OK"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "EXPIRED"]) is False

    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=0))
    event_flow.append(Delay(80))
    # Note: Exm will not actually inform about the FG state since the supervision config stays the same
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE))
    event_flow.append(CheckpointReport(CheckpointId=4))

    dlt.clear_list()
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING], amount=2) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "OK"]) is True
    time.sleep(2)
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "DEACTIVATED"]) is False

def test_deadline_fgstatechange_expired(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_deadline_fgstatechange_expired
        :id: TS_BINARY_DEADLINE_FGSTATECHANGE_EXPIRED
        :status: accepted
        :tests:
            SWS_PHM_00243,
            TPS_MANI_03633,
            SB_EXE_RB-PHMD

        **Deadline Supervision maintains its EXPIRED state across FG state changes**
        Note: The negative test case is already addressed by :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Get TED interface
            3. Setup and trigger event flow:
                * Start process in a FG State that has deadline supervision configured
                * Report source checkpoint without target checkpoint, thus moving deadline supervision to EXPIRED
                * Change FG State to a state where deadline supervision is configured as well
                * Report source checkpoint again

            **Expected Result:**
                * Deadline Supervision moves to EXPIRED state
                * EXPIRED state is maintained after FG state change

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
        CheckpointReport(CheckpointId=0),
        Delay(150)
    ])
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_STARTING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_INITIALIZING]) is True
    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "EXPIRED"]) is True

    dlt.clear_list()
    ted.setup([
        # Note: Exm will not actually inform about the FG state since the supervision config stays the same
        ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_MODEA_FGSTATE),
        CheckpointReport(CheckpointId=0)
    ])

    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    
    time.sleep(2)

    # No further log regarding any state change of dsv_32_0_0to4
    messages = dlt.get_list()
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "OK"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "EXPIRED"]) is False
    assert check_dlt_messages(messages, ["dsv_32_0_0to4 ", "DEACTIVATED"]) is False

@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=1000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_1000ms_small_deadline_buffer").to_param()], indirect=True)
def test_deadline_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_deadline_buffer_size_usage
        :id: TS_BINARY_DEADLINE_BUFFER_SIZE_USAGE
        :status: accepted
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
            SB_EXE_RB-PHMD

        **Deadline supervision is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with deadline supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE with deadline dsv_32_0_0to4 active
                - Report checkpoints to fill 90% of the configured buffer size
                - Restart process to robustly enter next phm daemon cycle
                - Report checkpoints to fill 110% of the configured buffer size

            **Expected Result:**
                - Machine configuration is loaded with expected alive buffer size
                - Initially dsv_32_0_0to4 is in state OK
                - No buffer overflow occurs as long as buffer size is not exceeded
                - dsv_32_0_0to4 moves to expired after history buffer overflow when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    buffer_size = 20

    # 1
    assert check_dlt_messages(restart_messages, ["Deadline Supervision buffer size", str(buffer_size)])

    # 2
    ted : TedFacade = get_ted_facade

    # 3
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Verify that no overflow occurs when buffer size is not exceeded
    event_flow = []
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_STARTING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_INITIALIZING, fgStatePath=FG0_INIT_FGSTATE))
    event_flow.append(ProcessEvent(asrPath=PHMTEST_0_PROCESS, processStateId=PROC_RUNNING, fgStatePath=FG0_INIT_FGSTATE))
    for _ in range(int((0.9 * buffer_size) / 2)):
        event_flow.append(CheckpointReport(CheckpointId=0))
        event_flow.append(CheckpointReport(CheckpointId=4))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "EXPIRED", "due to data loss"], timeoutInSeconds=2) is False

    # Restart process
    wait_for_process_restart(ted, dlt)
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "DEACTIVATED"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "OK"]) is True

    # Verify that overflow occurs, when buffer size is exceeded
    dlt.clear_list()
    event_flow = []
    for _ in range(int((1.1 * buffer_size)/ 2)):
        event_flow.append(CheckpointReport(CheckpointId=0))
        event_flow.append(CheckpointReport(CheckpointId=4))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", "EXPIRED", "due to data loss", "History Buffer Overflow"]) is True

