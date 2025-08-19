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
import pytest
from tools.check_dlt.check_dlt import check_dlt_messages, check_dlt_messages_count, wait_for_matches, wait_for_matches_timestamps, phm_filter # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin  # pylint: disable=import-error
from conftest import PhmParams, wait_for_process_restart
from tools.tester_daemon_com.ted_exm_plugin import * # pylint: disable=import-error
from tools.ted_facade.ted_facade import CheckpointReport, Delay, ProcessEvent, TedFacade # pylint: disable=import-error

def test_supervised_entity_checkpoints(restart_phm_and_ted, get_ted_plugin, get_dlt):
    """
    .. test_spec:: test_supervised_entity_checkpoints
        :id: TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS
        :status: accepted
        :tests:
            TPS_MANI_03500,
            SB_EXE_RB-PHMD,
            SB_PHM-LIB

        **Verify that the supervised entity receives the configured no.of checkpoints.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - For below supervised entity, report 5 checkpoints
                    - Process: "/librb_phmtest/librb_phmtest_process_0"
                    - RPortPrototype: "/librb_phmtest/librb_phmtest_executable_0/rootswcomp"
                    - Instance specifier: "librb_phmtest_executable_0/rootswcomp/prototype_0"
                - Note: Currently "Process, thread, instance" cannot be passed to checkpoint flow generator. So this
                  test for multiple processes cannot be executed.

            **Expected Result:**
                - Supervised entity instance "phm_librb_phmtest_process_0_1589586269_prototype_0" received 5
                  checkpoints in its buffer.

    """
    # 1. Start/Restart PHM daemon and tester daemon
    restart_success, restart_messages = restart_phm_and_ted
    assert restart_success is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Report 5 checkpoints
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=0, DelayInMs=1))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=1, DelayInMs=1))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=2, DelayInMs=1))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=3, DelayInMs=1))
    part_flow.append(CheckpointPartFlow("proc1", "thread1",
                                        "proc1/root/instance1", CheckpointId=4, DelayInMs=1))

    dlt: pytatoo.dlt.DltReader = get_dlt

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    time.sleep(3)

    # Expected Result:
    #   - Supervised entity instance "phm_librb_phmtest_process_0_1589586269_prototype_0" received 5 checkpoints.

    messages = dlt.get_list_filtered(filters=[phm_filter])

    flag_found = check_dlt_messages(messages,
                                    ["SupervisedEntity", "Instance", "phm_librb_phmtest_process_0_1589586269_prototype_0"])
    assert flag_found is True

    total_checkpoints = 0
    total_checkpoints += (1 * check_dlt_messages_count(messages,
                                                       ["Amount of checkpoints", " 1"]))
    total_checkpoints += (2 * check_dlt_messages_count(messages,
                                                       ["Amount of checkpoints", " 2"]))
    total_checkpoints += (3 * check_dlt_messages_count(messages,
                                                       ["Amount of checkpoints", " 3"]))
    total_checkpoints += (4 * check_dlt_messages_count(messages,
                                                       ["Amount of checkpoints", " 4"]))
    total_checkpoints += (5 * check_dlt_messages_count(messages,
                                                       ["Amount of checkpoints", " 5"]))

    assert (total_checkpoints == 5) is True


@pytest.mark.parametrize('restart_phm_exm', [PhmParams(cycle_time=2000, exec="rb-phmd-exm", config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_2000ms_small_supervisedentity_buffer").to_param()], indirect=True)
def test_supervised_entity_buffer_size_usage(restart_phm_exm, restart_ted, get_ted_facade, get_dlt):
    """
    .. test_spec:: test_supervised_entity_buffer_size_usage
        :id: TS_BINARY_SUPERVISED_ENTITY_BUFFER_SIZE_USAGE
        :status: draft
        :tests:
            SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032,
            SB_EXE_RB-PHMD

        **Supervised Entity is initialized with the buffer size that is specified in machine configuration**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
                - Machine configuration with alive supervision buffer size is loaded
            2. Get TED interface
            3. Setup and trigger event flow:
                - Process is started in FG state FG0_INIT_FGSTATE
                - Report checkpoints to fill 90% of the configured supervised entity buffer size
                - Restart process to robustly enter next phm daemon cycle
                - Report checkpoints to fill 110% of the configured supervised entity buffer size

            **Expected Result:**
                - Machine configuration is loaded with expected supervised entity buffer size
                - No buffer overflow occurs as long as buffer size is not exceeded
                - Shared memory buffer overflows when buffer size is exceeded

    """
    restart_phm_success, restart_messages = restart_phm_exm
    restart_ted_success = restart_ted
    assert restart_phm_success and restart_ted_success
    # Currently, Buffer size from machine config is ignored and default supervised entity buffer is used
    bufferSize = 500

    # 1
    assert check_dlt_messages(restart_messages, ["SupervisedEntity buffer size", str(bufferSize)])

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
        event_flow.append(CheckpointReport(CheckpointId=0))
    ted.setup(event_flow)
    ted.start_flow()

    assert wait_for_matches(dlt, [LOG_PROC_RUNNING]) is True
    assert wait_for_matches(dlt, ["SupervisedEntityInterface", "data loss of checkpoint ring buffer occurred"], timeoutInSeconds=1) is False

    # Restart process
    wait_for_process_restart(ted, dlt)

    # Verify that overflow occurs, when buffer size is exceeded
    dlt.clear_list()
    event_flow = []
    for _ in range(int(1.1 * bufferSize)):
        event_flow.append(CheckpointReport(CheckpointId=0))
    ted.setup(event_flow)
    ted.start_flow()
    assert wait_for_matches(dlt, ["SupervisedEntityInterface", "data loss of checkpoint ring buffer occurred"]) is True

