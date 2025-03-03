# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =================================================================================
"""Test for shared memory.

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

import signal

import pytatoo
import pytest
from conftest import (
    PhmParams,
    get_phm_process_config_without_parameterized,
)

from tools.check_dlt.check_dlt import wait_for_matches
from tools.process_handler.process_handler import (
    Process,
    get_shared_memory_path,
    remove_shmem_files,
)
from tools.ted_facade.ted_facade import (
    CheckpointReport,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    PHMTEST_0_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


class TestSharedMemory:
    """Test specification for shared memory.

    .. test_spec:: TestSharedMemory
        :id: TS_BINARY_QUAL_SHARED_MEMORY
        :status: accepted
        :tags:
            test_equi_class,
            no_test_req_based,
            test_fault_inj,
            no_test_boundary,
            no_test_interface
        :tests:
            SB_PHM-LIB,
            SB_EXE_RB-PHMD

        **Test Techniques**

        There are no requirements-based tests, since the shared memory behavior is not defined by any requirements but an implementation choice.
        There is no boundary that could be tested wrt. to the shared memory behavior in case phmd terminates.

        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+
        | Feature                | Requirements                                                          | Equivalence classes                                        | Test                                                                                                     |
        +========================+=======================================================================+============================================================+==========================================================================================================+
        | Shared memory behavior | :need:`DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY`             | * phmd terminated with SIGKILL signal                      | | :any:`test_shared_memory_sigkill`                                                                      |
        | when phm daemon        |                                                                       | * phmd terminated with SIGTERM signal                      | | :any:`test_shared_memory_sigterm`                                                                      |
        +------------------------+-----------------------------------------------------------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------+

    """

    def helper_get_phm_process_config(self, cycle_time_ms: int = 10):
        """Helper to build the phm process configuration.

        Args:
        cycle_time_ms : The phmd cycle time in ms
        """
        process_config_phm = get_phm_process_config_without_parameterized()
        # Select the correct machine config based on chosen cycle time
        params = PhmParams(cycle_time=cycle_time_ms)
        process_config_phm.environment_variables = dict(params.env)

        return process_config_phm

    def helper_check_shared_memory_available(self, ssh: pytatoo.SshClient) -> bool:
        """Get the shared memory status with the given OS information.

        Args:
        ssh : The remote connection
        """
        shared_memory_exists = True
        shared_memory_path = get_shared_memory_path()

        _, pipe_out1, pipe_err1 = ssh.exec_command(f'ls {shared_memory_path}/phm_librb*')
        _, pipe_out2, pipe_err2 = ssh.exec_command(f'ls {shared_memory_path}/phm_exm_fake*')
        _, pipe_out3, pipe_err3 = ssh.exec_command(f'ls {shared_memory_path}/phm_stm_fake*')
        if 'No such file or directory' in pipe_out1.readline() and \
        'No such file or directory' in pipe_out2.readline() and \
        'No such file or directory' in pipe_out3.readline():
            shared_memory_exists = False

        return shared_memory_exists

    @pytest.mark.usefixtures('start_phmd_required_processes','restart_ted')
    def test_shared_memory_sigkill(self, get_ted_facade, get_dlt, get_ssh):
        """Test for shared memory for SIGKILL signal.

        .. test_spec:: test_shared_memory_sigkill
            :id: TS_BINARY_SHARED-MEMORY-SIGKILL
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB,
                DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY
            :tags: no_test_*

            **Verify that shared memory shall not be removed after the termination (SIGKILL) of PHMD process
            and reporting of checkpoint is not possible after the process re-start.**

            **Test Steps**
                1. Start PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Correct Deadline for dsv_prc0_prt0_307_308 and dsv_prc0_prt1_303_304

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_307_308 correct
                    - Deadline Supervision dsv_prc0_prt1_303_304 correct

                4. Terminate PHMD process with SIGKILL and verify if shared memory files were not removed

                5. Remove shared memory and restart the PHMD process

                6. Setup and trigger checkpoint flow:
                    - Failing MaxDeadline dsv_prc0_prt0_307_308

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_307_308 not EXPIRED

        """
        # 1. Start/Restart PHM daemon and tester daemon
        ssh: pytatoo.SshClient = get_ssh
        dlt: pytatoo.dlt.DltReader = get_dlt

        process_config_phmd = self.helper_get_phm_process_config(25)
        process_phmd_pid1 = Process(ssh, process_config_phmd)
        process_phmd_pid1.start()
        wait_for_matches(dlt, ['report execution state'], timeout_seconds=10)

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Correct Deadline
            CheckpointReport(CheckpointId=307), Delay(25),
            CheckpointReport(CheckpointId=308), Delay(80),
            # Ignored MaxDeadline
            CheckpointReport(CheckpointId=303), Delay(2000),
            CheckpointReport(CheckpointId=304), Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', ' OK'])

        # 4
        process_phmd_pid1.stop(force=True) # SIGKILL
        process_phmd_pid1.wait_for_terminated(timeout=6)
        assert self.helper_check_shared_memory_available(ssh)

        # 5
        remove_shmem_files(ssh, del_exm_shmem = False)

        dlt.clear_list()
        process_phmd_pid2 = Process(ssh, process_config_phmd)
        process_phmd_pid2.start()

        # 6
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Failing MaxDeadline
            CheckpointReport(CheckpointId=307), Delay(210),
            CheckpointReport(CheckpointId=308), Delay(80),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', ' EXPIRED', 'maximum deadline'], timeout_seconds=2)

        # Cleanup for the next test
        process_phmd_pid2.stop(force=True) # SIGKILL
        process_phmd_pid2.wait_for_terminated(timeout=6)
        assert self.helper_check_shared_memory_available(ssh)
        remove_shmem_files(ssh)

    @pytest.mark.usefixtures('start_phmd_required_processes', 'restart_ted')
    def test_shared_memory_sigterm(self, get_ted_facade, get_dlt, get_ssh):
        """Test for shared memory for SIGTERM signal.

        .. test_spec:: test_shared_memory_sigterm
            :id: TS_BINARY_SHARED-MEMORY-SIGTERM
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD,
                SB_PHM-LIB,
                DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY
            :tags: no_test_*

            **Verify that shared memory shall be removed after the termination (SIGTERM) of PHMD process
            and reporting of checkpoint is not possible after the process re-start.**

            **Test Steps**
                1. Start PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger checkpoint flow:
                    - Correct Deadline for dsv_prc0_prt0_307_308 and dsv_prc0_prt1_303_304

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_307_308 correct
                    - Deadline Supervision dsv_prc0_prt1_303_304 correct

                4. Terminate PHMD process with SIGTERM and verify if shared memory files were removed

                5. Re-start the PHMD process

                6. Setup and trigger checkpoint flow:
                    - Failing Deadline for dsv_prc0_prt0_307_308

                **Expected Result:**
                    - Deadline Supervision dsv_prc0_prt0_307_308 not reported

        """
        # 1. Start/Restart PHM daemon and tester daemon
        ssh: pytatoo.SshClient = get_ssh
        dlt: pytatoo.dlt.DltReader = get_dlt

        process_config_phmd = self.helper_get_phm_process_config(25)
        process_phmd_pid1 = Process(ssh, process_config_phmd)
        process_phmd_pid1.start()
        wait_for_matches(dlt, ['report execution state'], timeout_seconds=10)

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Correct Deadline
            CheckpointReport(CheckpointId=307), Delay(25),
            CheckpointReport(CheckpointId=308), Delay(80),
            # Ignored MaxDeadline
            CheckpointReport(CheckpointId=303), Delay(2000),
            CheckpointReport(CheckpointId=304), Delay(10),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        assert wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', ' OK'])
        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', ' OK'])

        # 4
        process_phmd_pid1.send_signal(signal.Signals.SIGTERM)
        process_phmd_pid1.wait_for_terminated(timeout=6)
        assert not self.helper_check_shared_memory_available(ssh)

        # 5
        dlt.clear_list()
        process_phmd_pid2 = Process(ssh, process_config_phmd)
        process_phmd_pid2.start()

        # 6
        ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Failing MaxDeadline
            CheckpointReport(CheckpointId=307), Delay(210),
            CheckpointReport(CheckpointId=308), Delay(80),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        # Expected Result:
        assert not wait_for_matches(dlt, ['dsv_prc0_prt0_307_308 ', ' EXPIRED', 'maximum deadline'], timeout_seconds=2)

        # Cleanup for the next test
        process_phmd_pid2.send_signal(signal.Signals.SIGTERM)
        process_phmd_pid2.wait_for_terminated(timeout=6)
        assert not self.helper_check_shared_memory_available(ssh)
