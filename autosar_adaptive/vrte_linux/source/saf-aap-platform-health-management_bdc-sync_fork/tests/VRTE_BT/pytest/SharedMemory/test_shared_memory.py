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
"""
import sys
import os
import time
import paramiko

from tools.process_handler.process_handler import Process, OsInfo, is_process_running, start_process, get_shared_memory_path, remove_shmem_files, terminate_process  # pylint: disable=import-error
from tools.tester_daemon_com.ted_com_phm_plugin import TedComPhmPlugin  # pylint: disable=import-error
from tools.checkpoint_generator.flow_generator import FlowGenerator, CheckpointPartFlow  # pylint: disable=import-error
from tools.check_dlt.check_dlt import wait_for_matches  # pylint: disable=import-error
from conftest import PhmParams
import pytatoo
import logging

def helper_get_phm_process(cycle_time_ms: int = 10):
    """
    Helper to build the phm process struct.

    Args:
    cycle_time_ms : The phmd cycle time in ms
    """
    params = PhmParams(cycle_time=cycle_time_ms)
    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.optional = False
    phmd.force_shutdown = False

    # Select the correct machine config based on chosen cycle time
    params = PhmParams(cycle_time=cycle_time_ms)
    phmd.env_variables = params.env

    return phmd

def helper_terminate_process(ssh: paramiko.SSHClient, process: Process, os_info: OsInfo, signal: str):
    """
    Terminate the process with the given OS and binary name

    Args:
    ssh : The remote connection
    process  : Process to be terminated
    os_info : The OS information
    signal : The signal for termination
    """
    if signal == "SIGTERM":
        process.force_shutdown = False
    elif signal == "SIGKILL":
        process.force_shutdown = True
    else:
        assert False, "Unsupported signal"

    terminate_process(ssh, process, os_info, cleanup_shmem=False)

def helper_check_shared_memory_available(ssh: paramiko.SSHClient, os_info: OsInfo) -> bool:
    """
    Get the shared memory status with the given OS information

    Args:
    ssh : The remote connection
    os_info : The OS information
    """
    memory_clear_status = True
    shared_memory_path = get_shared_memory_path(os_info)
    _, _, pipe_err = ssh.exec_command(f'ls {shared_memory_path}')
    if "No such file or directory" in pipe_err.readline():
        memory_clear_status = False

    return memory_clear_status

def test_shared_memory_sigkill(start_phmd_required_processes, restart_ted,
 get_ted_plugin, get_dlt, get_ssh, get_os_info):
    """
    .. test_spec:: test_shared_memory_sigkill
        :id: TS_BINARY_SHARED-MEMORY-SIGKILL
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SB_PHM-LIB,
            DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY

        **Verify that shared memory shall not be removed after the termination (SIGKILL) of PHMD process
        and reporting of checkpoint is not possible after the process re-start.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Deadline for dsv_32_0_0to4 and dsv_32_0_6to7

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 correct
                - Deadline Supervision dsv_32_0_6to7 correct

            4. Terminate PHMD process with SIGKILL and verify if shared memory files were not removed

            5. Remove shared memory and re-start the PHMD process

            6. Setup and trigger checkpoint flow:
                - Failing MaxDeadline dsv_32_0_0to4

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 not reported

    """
    # 1. Start/Restart PHM daemon and tester daemon
    ssh: paramiko.SSHClient = get_ssh
    dlt: pytatoo.dlt.DltReader = get_dlt

    assert start_phmd_required_processes is True
    phmd = helper_get_phm_process(25)
    assert start_process(ssh, phmd, get_os_info) is True

    wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=10)

    assert restart_ted is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s
    # Source checkpoint id = 0, Target checkpoint id = 4

    # Correct Deadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    # Configuration for dsv_32_0_6to7:
    # MinDeadline = 0.010 s, MaxDeadline = Infinity s
    # Source checkpoint id = 6, Target checkpoint id = 7

    # Ignored MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=6, DelayInMs=2000))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=7, DelayInMs=10))

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 correct
    #   - Deadline Supervision dsv_32_0_6to7 correct
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_6to7", " OK"]) is True

    # 4. Terminate PHMD process
    phmd = helper_get_phm_process()
    helper_terminate_process(ssh, phmd, get_os_info, "SIGKILL")
    assert helper_check_shared_memory_available(ssh, get_os_info) is True

    # 5. Remove shared memory files
    remove_shmem_files(ssh, get_os_info)

    dlt.clear_list()
    phmd = helper_get_phm_process()
    assert start_process(ssh, phmd, get_os_info) is True

    # 6. Setup and trigger checkpoint flow:
    part_flow = []

    # Failing MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 not reported
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "maximum deadline"], timeoutInSeconds=2) is False

    # Cleanup for the next test
    helper_terminate_process(ssh, phmd, get_os_info, "SIGKILL")
    assert helper_check_shared_memory_available(ssh, get_os_info) is True
    remove_shmem_files(ssh, get_os_info)

def test_shared_memory_sigterm(start_phmd_required_processes, restart_ted,
 get_ted_plugin, get_dlt, get_ssh, get_os_info):
    """
    .. test_spec:: test_shared_memory_sigterm
        :id: TS_BINARY_SHARED-MEMORY-SIGTERM
        :status: accepted
        :tests:
            SB_EXE_RB-PHMD,
            SB_PHM-LIB,
            DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY

        **Verify that shared memory shall be removed after the termination (SIGTERM) of PHMD process
        and reporting of checkpoint is not possible after the process re-start.**

        **Test Steps**
            1. Start/Restart PHM daemon and tester daemon
            2. Load phmtest-lib plugin
            3. Setup and trigger checkpoint flow:
                - Correct Deadline for dsv_32_0_0to4 and dsv_32_0_6to7

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 correct
                - Deadline Supervision dsv_32_0_6to7 correct

            4. Terminate PHMD process with SIGTERM and verify if shared memory files were removed

            5. Re-start the PHMD process

            6. Setup and trigger checkpoint flow:
                - Failing Deadline for dsv_32_0_0to4

            **Expected Result:**
                - Deadline Supervision dsv_32_0_0to4 not reported

    """
    # 1. Start/Restart PHM daemon and tester daemon
    ssh: paramiko.SSHClient = get_ssh
    dlt: pytatoo.dlt.DltReader = get_dlt

    assert start_phmd_required_processes is True
    phmd = helper_get_phm_process()
    assert start_process(ssh, phmd, get_os_info) is True

    wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=10)

    assert restart_ted is True

    # 2 Load phmtest-lib plugin
    ted_phm_plugin: TedComPhmPlugin = get_ted_plugin

    # 3. Setup and trigger checkpoint flow:
    part_flow = []

    # Configuration for dsv_32_0_0to4:
    # MinDeadline = 0.01 s, MaxDeadline = 0.1 s
    # Source checkpoint id = 0, Target checkpoint id = 4

    # Correct Deadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=20))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    # Configuration for dsv_32_0_6to7:
    # MinDeadline = 0.010 s, MaxDeadline = Infinity s
    # Source checkpoint id = 6, Target checkpoint id = 7

    # Ignored MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=6, DelayInMs=2000))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=7, DelayInMs=10))

    flow_gen = FlowGenerator(ted_phm_plugin)
    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 correct
    #   - Deadline Supervision dsv_32_0_6to7 correct
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " OK"]) is True
    assert wait_for_matches(dlt, ["dsv_32_0_6to7", " OK"]) is True

    # 4. Terminate PHMD process
    phmd = helper_get_phm_process()
    helper_terminate_process(ssh, phmd, get_os_info, "SIGTERM")
    assert helper_check_shared_memory_available(ssh, get_os_info) is False

    dlt.clear_list()
    phmd = helper_get_phm_process()
    assert start_process(ssh, phmd, get_os_info) is True

    # 6. Setup and trigger checkpoint flow:
    part_flow = []

    # Failing MaxDeadline
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=0, DelayInMs=110))
    part_flow.append(CheckpointPartFlow("proc1", "thread1", "proc1/root/instance1", CheckpointId=4, DelayInMs=10))

    flow_gen.setup_flow(part_flow)
    flow_gen.start_flow()

    # Expected Result:
    #   - Deadline Supervision dsv_32_0_0to4 not reported
    assert wait_for_matches(dlt, ["dsv_32_0_0to4 ", " EXPIRED", "maximum deadline"], timeoutInSeconds=2) is False

    # Cleanup for the next test
    helper_terminate_process(ssh, phmd, get_os_info, "SIGTERM")
    assert helper_check_shared_memory_available(ssh, get_os_info) is False
