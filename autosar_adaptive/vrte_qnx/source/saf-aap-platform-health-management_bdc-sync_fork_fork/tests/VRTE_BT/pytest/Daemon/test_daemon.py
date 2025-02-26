# ====================================================================================
#  C O P Y R I G H T
# ------------------------------------------------------------------------------------
#  copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# ====================================================================================
"""Test for PHM daemon.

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

    The test verifies the rb-phmd internal state via DLT messages
"""
import logging
import signal
import time
from pathlib import PosixPath
from typing import Tuple

import pytatoo
import pytest
from conftest import (
    K_SUPERVISED_ENTITY_IPC_SIZE,
    PhmParams,
    TedParams,
    get_phm_process_config_without_parameterized,
)

from tools.check_dlt.check_dlt import CountBehavior, check_dlt_messages, phm_filter, wait_for_matches
from tools.process_handler.process_handler import (
    Process,
    get_shared_memory_path,
    remove_shmem_files,
    search_string,
)
from tools.ted_facade.ted_facade import (
    PHMTEST0_PROTOTYPE0_SPECIFIER,
    CheckpointReport,
    CheckpointReportInLoop,
    Delay,
    ProcessEvents,
    TedFacade,
)
from tools.tester_daemon_com.ted_exm_plugin import (
    FG0_MON1_INIT_FGSTATE,
    LOG_PROC_RUNNING,
    LOG_PROC_TERMINATED,
    PHMTEST_0_PROCESS,
    PHMTEST_1_PROCESS,
    PROC_INITIALIZING,
    PROC_RUNNING,
    PROC_STARTING,
    PROC_TERMINATED,
    PROC_TERMINATING,
)


class TestDaemon:
    """Test specification of PHM daemon.

    .. test_spec:: TestDaemon
        :id: TS_BINARY_QUAL_DAEMON
        :status: accepted
        :tags:
           test_equi_class,
           test_req_based,
           test_fault_inj,
           test_boundary,
           no_test_interface
        :tests:
            SB_PHM-LIB,
            SB_EXE_RB-PHMD

        **Test Techniques**

        Detailed tests for initialization and cyclic execution of PHM Daemon are covered exhaustively on component test level (refer to :need:`TS_CT_DAEMON`).

        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Feature                | Classes/Partitions/Faults                                 | Test                                                        |
        +========================+===========================================================+=============================================================+
        | Daemon startup         | startup_arguments: [-h, -v, -invalid]                     | :any:`test_daemon_startup_request`                          |
        | arguments              |                                                           |                                                             |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Daemon periodicity     | periodicity: min [10ms], mid [500ms], max [60000ms]       | :any:`test_phmdaemon_periodicity_min_mid_max`               |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Singular daemon        | number_of_phm_daemons: [1]                                | :any:`test_phm_daemon_single_instance`                      |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | number_of_phm_daemons: [2]                                | :any:`test_phm_daemon_two_instances`                        |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Daemon shutdown        | *enableTerminationRequest*: [true]                        | :any:`test_phm_shutdown_interrupted_sleep`,                 |
        |                        |                                                           | :any:`test_phm_shutdown_enabled`                            |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | *enableTerminationRequest*: [false]                       | :any:`test_phm_shutdown_disabled`,                          |
        |                        |                                                           | :any:`test_phm_shutdown_disabled_by_default`                |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Flatbuffer             | phm_swcl_flatbuffer_file_version: [compatible]            | :any:`test_phm_shutdown_enabled`                            |
        | compatibility          +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | phm_swcl_flatbuffer_file_version: [incompatible]          | :any:`test_daemon_swcl_flatbuffer_compatibility`            |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | machine_cfg_flatbuffer_file_version: [compatible]         | :any:`test_phm_shutdown_enabled`                            |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | machine_cfg_flatbuffer_file_version: [incompatible]       | :any:`test_daemon_machine_config_flatbuffer_compatibility`  |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | IPC access             | permission_mode: [0460]                                   | :any:`test_phm_ipc_permissions`                             |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Checkpoint consistency | reported_checkpoints: [204,301],                          | :any:`test_daemon_restricted_checkpoint_reporting`          |
        |                        | reported_process: [process0],                             |                                                             |
        |                        | configured_process: [process1]                            |                                                             |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | reported_checkpoints: [65535, 65536, ..., (65535 + 499)], | :any:`test_daemon_ignores_undefined_checkpoint`             |
        |                        | reported_process: [process0],                             |                                                             |
        |                        | configured_process: [none]                                |                                                             |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Preempted supervised   | supervised_entities: [process0,process1],                 | :any:`test_daemon_preempted_supervisedentities`             |
        | entities               | processor_cores: [same_core]                              |                                                             |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+
        | Flatbuffer             | phm_swcl_flatbuffer_config: [process, IPC, interface,     | :any:`test_swcl_configuration_loader`                       |
        | loading                | checkpoint, alive, deadline, logical, local, global,      |                                                             |
        |                        | recovery]                                                 |                                                             |
        |                        +-----------------------------------------------------------+-------------------------------------------------------------+
        |                        | machine_cfg_flatbuffer_config: [buffer sizes for all      | :any:`test_machine_configuration_loader`                    |
        |                        | supervisions, buffer size for supervised entity,          |                                                             |
        |                        | shutdown enabling, periodicity, watchdog]                 |                                                             |
        +------------------------+-----------------------------------------------------------+-------------------------------------------------------------+

        .. note::
            - Configuration values are highlighted in *italic*.

        +--------------------------------------------------------------------------------+--------------------------------+
        | Requirements                                                                   | Feature                        |
        +================================================================================+================================+
        | :need:`SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002`                      | Daemon periodicity,            |
        |                                                                                | Flatbuffer loading             |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003`                               | Singular daemon                |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`SWS_SAF_PHM_SHUTDOWN_00026`                                             | Daemon shutdown                |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033`,          | Flatbuffer compatibility,      |
        | :need:`SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035` | Flatbuffer loading             |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`SWS_PHM_01229`, :need:`SWS_PHM_01228`                                   | Checkpoint consistency         |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`ASWS_HM_00461`                                                          | Preempted supervised entities  |
        +--------------------------------------------------------------------------------+--------------------------------+
        | :need:`SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027`,               | Flatbuffer loading             |
        | :need:`SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028`,            |                                |
        | :need:`SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029`,             |                                |
        | :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`,               |                                |
        | :need:`SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031`,              |                                |
        | :need:`SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032`                |                                |
        +--------------------------------------------------------------------------------+--------------------------------+

    """
    @pytest.mark.parametrize(('startup_argument','expected','log_file','exit_code'), \
                             [('-h', 'Displays this help', 'rb-phmd.log', 0), \
                              ('-v', 'Name and version of Platform Health Management', 'rb-phmd.log', 0), \
                              ('-invalid', 'option --' , 'rb-phmd-err.log', 1)])
    @pytest.mark.usefixtures('start_phmd_required_processes')
    def test_daemon_startup_request(self, get_ssh, startup_argument, expected, log_file, exit_code):
        """Test start arguments of PHM daemon.

        .. test_spec:: test_daemon_startup_request
            :id: TS_BINARY_DAEMON_STARTUP_REQUEST
            :status: accepted
            :tests:
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify support of help and version info startup request**

            **Test Steps**
                1. Start PHM daemon with startup argument: [-h, -v, -invalid]

                **Expected Result:**
                    - "-h": displays help
                    - "-v": displays version info
                    - "-invalid": displays 'option --' error
                    - QNX: "illegal option -- i"
                    - Linux: "invalid option -- 'i'"

        """
        logger = logging.getLogger()
        ssh: pytatoo.SshClient = get_ssh
        watcher = pytatoo.LogWatcher(ssh)

        process_config_phmd = get_phm_process_config_without_parameterized()
        process_config_phmd.arguments = [startup_argument]
        process_config_phmd.expected_exit_code = exit_code
        process_phmd = Process(ssh, process_config_phmd)

        logger.info('Starting PHM daemon with argument: %s', process_config_phmd.arguments)
        process_phmd.start()
        search_string(watcher, PosixPath('/tmp/'+log_file), expected)

    periodicity_ms: Tuple[int, ...] = (10, 11, 500, 60000, 59999)
    @pytest.mark.parametrize(('restart_phm', 'get_periodicity'), \
        [(PhmParams(cycle_time=per_iter).to_param(),per_iter) for per_iter in periodicity_ms], indirect=True)
    @pytest.mark.usefixtures('restart_ted')
    def test_phmdaemon_periodicity_min_mid_max(self, restart_phm, get_periodicity):
        """Test configuration of periodicity of PHM daemon.

        .. test_spec:: test_phmdaemon_periodicity_min_mid_max
            :id: TS_BINARY_PHMDAEMON-PERIODICITY-MIN-MID-MAX
            :status: accepted
            :tests:
                SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that the Phm daemon starts up successfully when valid min, mid and max periodicity values are
            configured.**

            **Configuration:**

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_10ms
                    :end-before: end_machine_10ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_11ms
                    :end-before: end_machine_11ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_500ms
                    :end-before: end_machine_500ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_60000ms
                    :end-before: end_machine_60000ms

                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_59999ms
                    :end-before: end_machine_59999ms

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon for periodicity values in milliseconds
                ['10','11','500', '60000','59999']

                **Expected Result:**
                    - Phm Daemon periodicity in [ns] 10000000
                    - Phm Daemon periodicity in [ns] 11000000
                    - Phm Daemon periodicity in [ns] 500000000
                    - Phm Daemon periodicity in [ns] 60000000000
                    - Phm Daemon periodicity in [ns] 59999000000

        """
        restart_messages, _ = restart_phm

        assert check_dlt_messages(restart_messages, ['Phm Daemon:', 'periodicity', 'in [ns]', \
            str(get_periodicity*1000000)])

    def test_phm_daemon_single_instance(self, restart_phm):
        """Test for single instance of PHM daemon.

        .. test_spec:: test_phm_daemon_single_instance
            :id: TS_BINARY_PHMD-SINGLE-INSTANCE
            :status: accepted
            :tests:
                SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that when one phm daemon instance is started, the startup of the phm daemon instance is successful.**

            **Test Steps**
                1. Start first instance of PHM daemon
                    - This step triggers error-free start of PHM.

                **Expected Result:**
                    - For first instance, construction of supervised entity interface IPC is successful.
                    - For first instance, construction of supervision checkpoint is successful.
                    - For first instance, construction of alive supervision is successful.
                    - For first instance, construction of deadline supervision is successful.
                    - For first instance, construction of logical supervision is successful.
                    - For first instance, construction of local supervision is successful.
                    - For first instance, construction of global supervision is successful.
                    - For first instance, construction of recovery notification is successful.

        """
        # 1. Start first instance of PHM daemon
        messages_phm_run, _ = restart_phm

        # Expected Result:
        #   - First instance: Successful PHM daemon factory messages

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created supervised entity interface IPC'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created supervision checkpoint'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created alive supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created deadline supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created logical supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created local supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created global supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Successfully created recovery notification'])
        assert flag_found

    def test_phm_daemon_two_instances(self, restart_phm, get_ssh, get_dlt):
        """Test for two instances of PHM daemon.

        .. test_spec:: test_phm_daemon_two_instances
            :id: TS_BINARY_PHMD-TWO-INSTANCES
            :status: accepted
            :tests:
                SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that when two phm daemon instances are started, the startup of the second phm daemon instance fails.**

            **Test Steps**
                1. Start first instance of PHM daemon
                    - This step triggers error-free start of PHM.
                2. Start second instance of PHM daemon
                    - This step injects error as two phm daemons are not intended to run on the same machine.

                **Expected Result:**
                    - For first instance, construction of supervised entity interface IPC is successful.
                    - For first instance, construction of supervision checkpoint is successful.
                    - For first instance, construction of alive supervision is successful.
                    - For first instance, construction of deadline supervision is successful.
                    - For first instance, construction of logical supervision is successful.
                    - For first instance, construction of local supervision is successful.
                    - For first instance, construction of global supervision is successful.
                    - For first instance, construction of recovery notification is successful.
                    - For second instance, initialization of middleware fails

        """
        # 1. Start first instance of PHM daemon
        messages_phm_run_1, _ = restart_phm

        # 2. Start second instance of PHM daemon
        dlt: pytatoo.dlt.DltReader = get_dlt
        ssh: pytatoo.SshClient = get_ssh
        logger = logging.getLogger()


        process_config_phmd = get_phm_process_config_without_parameterized()
        process_config_phmd.expected_exit_code = 1
        process_phmd = Process(ssh, process_config_phmd)
        process_phmd.start()

        assert not wait_for_matches(dlt, ['report execution state'], timeout_seconds=3)

        messages_phm_run_2 = dlt.get_list_filtered(filters=[phm_filter])
        for message in messages_phm_run_2:
            logger.info(message.payload.get_payload_as_string())

        # Expected Result:
        #   - First instance: Successful PHM daemon factory messages
        #   - Second instance: Failed PHM daemon factory messages

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created supervised entity interface IPC'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created supervision checkpoint'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created alive supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created deadline supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created logical supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created local supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created global supervision'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_1, ['Successfully created recovery notification'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run_2, ['Successfully created supervised entity interface IPC'])
        assert not flag_found

    @pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=50000).to_param()], indirect=True)
    def test_phm_shutdown_interrupted_sleep(self, restart_phm, get_dlt):
        """Test for shutdown of PHM daemon with interrupted sleep.

        .. test_spec:: test_phm_shutdown_interrupted_sleep
            :id: TS_BINARY_PHMD-TERMINATION-SLEEP-INTERRUPT
            :status: accepted
            :tests:
                DD_DAEMON_SLEEP_INTERRUPT_TERMINATION,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phm daemon wakes up immediately upon issuing termination while it is sleeping.**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_50000ms
                    :end-before: end_machine_50000ms

            **Test Steps**
                1. Start PHM daemon with large cycle time
                    - Large cycle time makes sure that process is sleeping
                2. Terminate PHM daemon with SIGTERM while it is sleeping

                **Expected Result:**
                    - PHM Daemon terminates immediately and logs the sleep interrupt

        """
        # Step 1
        dlt: pytatoo.dlt.DltReader = get_dlt

        # Make sure PHM is stuck in cyclic sleep
        time.sleep(2)

        # Step 2
        _, process_phmd = restart_phm
        process_phmd.stop()
        time.sleep(2)

        # Verify
        assert check_dlt_messages(dlt.get_list(), ['Sleep was interrupted by termination signal'])


    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_shutdown_enabled').to_param()], indirect=True)
    @pytest.mark.parametrize('shutdown_signal', [signal.Signals.SIGTERM, signal.Signals.SIGINT])
    def test_phm_shutdown_enabled(self, shutdown_signal, restart_phm):
        """Test for shutdown of PHM daemon.

        .. test_spec:: test_phm_shutdown_enabled
            :id: TS_BINARY_PHM_SHUTDOWN_ENABLED
            :status: accepted
            :tests:
                SWS_SAF_PHM_SHUTDOWN_00026,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phmd is shutting down when receiving a SIGTERM or SIGINT signal, if shutdown is enabled in machine configuration**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_shutdown_enabled
                    :end-before: end_machine_shutdown_enabled

            **Test Steps**
                1. Start PHM daemon
                    - Machine Configuration "shutdown_enabled" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.
                2. Send SIGTERM/SIGINT to PHM Daemon process

                **Expected Result:**
                    - Machine Configuration file is correctly loaded
                    - Values from machine configuration are applied.
                    - phmd process shuts down after receiving SIGTERM/SIGINT signal

        """
        restart_messages, process_phmd = restart_phm

        assert check_dlt_messages(restart_messages, ['Loading of PHM Machine Configuration succeeded'])
        assert check_dlt_messages(restart_messages, ['Shutdown enabled', 'true'])

        assert process_phmd.is_running()

        process_phmd.send_signal(shutdown_signal)


    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_shutdown_disabled').to_param()], indirect=True)
    def test_phm_shutdown_disabled(self, restart_phm, get_ssh):
        """Test for disabled shutdown of PHM daemon.

        .. test_spec:: test_phm_shutdown_disabled
            :id: TS_BINARY_PHM_SHUTDOWN_DISABLED
            :status: accepted
            :tests:
                SWS_SAF_PHM_SHUTDOWN_00026,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phmd is not shutting down when receiving a SIGTERM/SIGINT signal, if shutdown is disabled in machine configuration**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/machine_configs.arxml
                    :language: html
                    :start-after: begin_machine_shutdown_disabled
                    :end-before: end_machine_shutdown_disabled

            **Test Steps**
                1. Start PHM daemon
                    - Machine Configuration "shutdown_disabled" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.
                2. Send SIGTERM/SIGINT signal to PHM daemon process
                3. Send SIGKILL signal to PHM daemon process

                **Expected Result:**
                    - Machine Configuration file is correctly loaded
                    - Values from machine configuration are applied.
                    - phmd process is not shutting down after receiving SIGTERM/SIGINT signal
                    - phmd process is shutting down after receiving SIGKILL signal (cannot be ignored by a process)

        """
        restart_messages, process_phmd = restart_phm

        ssh: pytatoo.SshClient = get_ssh

        assert check_dlt_messages(restart_messages, ['Loading of PHM Machine Configuration succeeded'])
        assert check_dlt_messages(restart_messages, ['Shutdown enabled', 'false'])

        assert process_phmd.is_running()

        process_phmd.send_signal(signal.Signals.SIGTERM)
        assert process_phmd.is_running()

        process_phmd.send_signal(signal.Signals.SIGINT)
        assert process_phmd.is_running()

        process_phmd.stop(force=True) # SIGKILL

        remove_shmem_files(ssh)


    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/no_machine_config').to_param()], indirect=True)
    def test_phm_shutdown_disabled_by_default(self, restart_phm, get_ssh):
        """Test for default behaviour of disabled shutdown of PHM daemon.

        .. test_spec:: test_phm_shutdown_disabled_by_default
            :id: TS_BINARY_PHM_SHUTDOWN_DISABLED_BY_DEFAULT
            :status: accepted
            :tests:
                DD_OPTIONAL_MACHINE_CONFIGURATION,
                SWS_SAF_PHM_SHUTDOWN_00026,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phmd is not shutting down when receiving a SIGTERM or SIGINT signal, if no machine configuration is provided**

            **Test Steps**
                1. Start PHM daemon
                    - No machine configuration is loaded.
                2. Send SIGTERM/SIGINT signal to PHM daemon process
                3. Send SIGKILL signal to PHM daemon process

                **Expected Result:**
                    - No Machine configuration is loaded, default values are taken.
                    - phmd process is not shutting down after receiving SIGTERM/SIGINT signal
                    - phmd process is shutting down after receiving SIGKILL signal (cannot be ignored by a process)

        """
        restart_messages, process_phmd = restart_phm

        ssh: pytatoo.SshClient = get_ssh

        assert check_dlt_messages(restart_messages, ['No PHM Machine Configuration found', 'Using default configuration'])
        assert check_dlt_messages(restart_messages, ['Shutdown enabled', 'false'])

        assert process_phmd.is_running()

        process_phmd.send_signal(signal.Signals.SIGTERM)
        assert process_phmd.is_running()

        process_phmd.send_signal(signal.Signals.SIGINT)
        assert process_phmd.is_running()

        process_phmd.stop(force=True) # SIGKILL
        remove_shmem_files(ssh)


    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/swcl_invalid_major_20ms',exit_code=1).to_param(),
                                            PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/swcl_invalid_minor_20ms',exit_code=1).to_param()], indirect=True)
    def test_daemon_swcl_flatbuffer_compatibility(self, restart_phm):
        """Test for compatibility of software cluster flatbuffer.

        .. test_spec:: test_daemon_swcl_flatbuffer_compatibility
            :id: TS_BINARY_DAEMON_SWCL_FLATBUFFER_COMPATIBILITY
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033,
                DD_DAEMON_INVALID_CONF,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phmd startup fails if a swcl flatbuffer file has an incompatible version**

            **Test Steps**
                1. Start PHM daemon
                    - Deploy a swcl flatbuffer file with incompatible version

                **Expected Result:**
                    - PHM Daemon startup fails and error is logged

        """
        # 1
        restart_messages, _ = restart_phm

        assert check_dlt_messages(restart_messages, ['Loading Software Cluster', 'failed with error'])
        assert check_dlt_messages(restart_messages, ['Unexpected major version']) or check_dlt_messages(restart_messages, ['Unexpected minor version'])


    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_invalid_major_20ms', exit_code=1).to_param(),
                                            PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_invalid_minor_20ms', exit_code=1).to_param()], indirect=True)
    def test_daemon_machine_config_flatbuffer_compatibility(self, restart_phm):
        """Test for compatibility of machine configuration flatbuffer.

        .. test_spec:: test_daemon_machine_config_flatbuffer_compatibility
            :id: TS_BINARY_DAEMON_MACHINE_CONFIG_FLATBUFFER_COMPATIBILITY
            :status: accepted
            :tests:
                SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phmd startup fails if a machine config flatbuffer file has an incompatible version**

            **Test Steps**
                1. Start PHM daemon
                    - Deploy a machine config flatbuffer file with incompatible version

                **Expected Result:**
                    - PHM Daemon startup fails and error is logged

        """
        # 1
        restart_messages, _ = restart_phm

        assert check_dlt_messages(restart_messages, ['Loading of PHM Machine Configuration failed'])
        assert check_dlt_messages(restart_messages, ['Unexpected major version']) or check_dlt_messages(restart_messages, ['Unexpected minor version'])


    def get_file_permissions (self, path : str, ssh : pytatoo.SshClient):
        """Return the permission string for the provided file path.

        Example output: "-rw-r--r--"
        """
        _, stdout, stderr = ssh.exec_command(f'ls -l {path}')
        if stderr.readline() != '':
            raise Exception('Cannot read file permissions for file ' + path)
        ls_output = stdout.readline()
        assert ls_output != ''
        # Extract the first part of ls output, which is the permission section
        return ls_output.split()[0]

    @pytest.mark.usefixtures('restart_phm')
    def test_phm_ipc_permissions(self, get_ssh, get_os_info):
        """Test for IPC channels.

        .. test_spec:: test_phm_ipc_permission
            :id: TS_BINARY_PHMD-IPC-PERMISSION
            :status: accepted
            :tests:
                DD_IPC_PERMISSION,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that phm daemon creates IPC channels with permission mode 0460**

            **Test Steps**
                1. Start PHM daemon
                2. Fetch the file permissions of a shared memory file, that was created by phmd

                **Expected Result:**
                    - The shared memory file has permissions: owner (Read), group (Write), others(None)

        """
        # Step 1
        ssh: pytatoo.SshClient = get_ssh

        # Step 2
        path = get_shared_memory_path() + '/phm_librb_phmtest_process_0_e6676fb75ebf295d'
        permissions = self.get_file_permissions(path, ssh)

        # Verify
        if get_os_info != 'neutrino':
            assert permissions == '-r--rw----'
        else:
            assert permissions == 'nr--rw----'

    @pytest.mark.usefixtures('restart_phm')
    def test_daemon_restricted_checkpoint_reporting(self, restart_ted, get_ted_facade, get_dlt):
        """Test for tracking of checkpoint with respect to process.

        .. test_spec:: test_daemon_restricted_checkpoint_reporting
            :id: TS_BINARY_DAEMON-RESTRICTED-CHECKPOINT-REPORTING
            :status: accepted
            :tests:
                SWS_PHM_01229,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Checkpoint is ignored when the Checkpoint has not been configured for the reporting process**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc1_prt0_204
                    :end-before: end_asv_prc1_prt0_204

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc1_prt0_301_302
                    :end-before: end_dsv_prc1_prt0_301_302

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc1_prt0_301_302
                    :end-before: end_logsv_prc1_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    - Process1 is started with alive (asv_prc1_prt0_204), deadline (dsv_prc1_prt0_301_302) and logical supervision (logsv_prc1_prt0_301_302) configured
                    - Checkpoints for the configured supervisions are reported by wrong process Process0:
                        * Continuously report checkpoint 204 to satisfy alive supervision
                        * Report Checkpoint 301 to start deadline supervision and logical supervision
                        * Report Checkpoint 301 twice to fail deadline and logical supervision

                **Expected Result:**
                    - Alive supervision asv_prc1_prt0_204 stays in deactivated because it is not configured to run in FG0_MON1_INIT_FGSTATE.
                    - Deadline supervision dsv_prc1_prt0_301_302 stays in ok and is never started, due to ignored source checkpoint from Process0
                    - Logical supervision logsv_prc1_prt0_301_302 stays in Ok, due to ignored checkpoints from Process0

        """
        # 1
        ted_cfg_name, _ = restart_ted
        assert 'process_0' in ted_cfg_name

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        ted.setup( [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # The following checkpoints are reported by Process0. (Note: Process1 checkpoints need to be reported via get_second_ted_facade.)
            CheckpointReportInLoop(CheckpointId=204, times=5, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), # Pretend to satisfy asv_prc1_prt0_204
            CheckpointReport(CheckpointId=301, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), # Pretend to start dsv_prc1_prt0_301_302 and logsv_prc1_prt0_301_302
            CheckpointReport(CheckpointId=301, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER), # Pretend to fail dsv_prc1_prt0_301_302 and logsv_prc1_prt0_301_302
            Delay(2000),
            Delay(500),
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE),
        ])
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert not wait_for_matches(dlt, ['asv_prc1_prt0_204 ', 'OK'], timeout_seconds=1)
        assert wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'OK'])

        assert not wait_for_matches(dlt, ['asv_prc1_prt0_204 ', 'FAILED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['dsv_prc1_prt0_301_302 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'EXPIRED'], timeout_seconds=1)
        assert wait_for_matches(dlt, [LOG_PROC_TERMINATED])

    @pytest.mark.usefixtures('restart_phm','restart_ted')
    def test_daemon_ignores_undefined_checkpoint(self, get_ted_facade, get_dlt):
        """Test for undefined checkpoint.

        .. test_spec:: test_daemon_ignores_undefined_checkpoint
            :id: TS_BINARY_DAEMON-IGNORE-UNDEFINED-CHECKPOINT
            :status: accepted
            :tests:
                SWS_PHM_01228,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Checkpoint is ignored when the Checkpoint has not been configured for the used SupervisedEntity**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_asv_prc0_prt0_201
                    :end-before: end_asv_prc0_prt0_201

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_dsv_prc0_prt1_303_304
                    :end-before: end_dsv_prc0_prt1_303_304

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

            **Test Steps**
                1. Start/Restart PHM daemon and tester daemon
                2. Get TED interface
                3. Setup and trigger event flow:
                    * Setup: gsv_1 is configured with Alive Supervision asv_prc0_prt0_201, \
                        Deadline Supervision dsv_prc0_prt1_303_304, Logical Supervision logsv_prc0_prt0_511_517
                    * Start Process0
                    * Report Logical Supervision initial checkpoint 511
                    * Report various checkpoint ids that have not been configured for the SupervisedEntity
                    * Terminate Process0

                **Expected Result:**
                    - asv_prc0_prt0_201 will transition to FAILED and EXPIRED state, since the correct checkpoint was not reported
                    - dsv_prc0_prt1_303_304 will stay in OK state, since the source checkpoint was not reported
                    - logsv_prc0_prt0_511_517 will stay in OK state, since no valid checkpoint from the graph was reported after the initial checkpoint

        """
        # 1
        # see input fixtures

        # 2
        ted : TedFacade = get_ted_facade

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt

        events = [
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            # Initial checkpoint of logsv_prc0_prt0_511_517
            CheckpointReport(CheckpointId=511, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
        ]
        # Report 500 checkpoints that are not configured for the Supervised Entity
        for checkpoint_id in range(0xFFFF, 0xFFFF + 500):
            events.append(Delay(1))
            events.append(CheckpointReport(CheckpointId=checkpoint_id, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER))
        # Terminate the process
        events.append(ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_TERMINATING, PROC_TERMINATED], fgStatePath=FG0_MON1_INIT_FGSTATE))

        ted.setup(events)
        ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'FAILED'])
        assert wait_for_matches(dlt, ['asv_prc0_prt0_201 ', 'EXPIRED'])

        assert wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', 'OK'])
        assert not wait_for_matches(dlt, ['dsv_prc0_prt1_303_304 ', 'EXPIRED'], timeout_seconds=1)

        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'OK'])
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED'], timeout_seconds=1)


    def get_cpu_core_qnx(self, pid : int, ssh: pytatoo.SshClient):
        """Returns the cpu cores that the process with given pid is running on."""
        cmd = f'pidin -F \"%l\" -p {pid}'
        _, pipe_out, _ = ssh.exec_command(cmd)
        output = ''
        for out in pipe_out:
            output += out

        lines = output.split()
        assert len(lines) >= 2, 'Process with pid ' + str(pid) + ' not found'
        # Skip first line, which is the table header
        cores = [int(line) for line in lines[1:]]
        # Filter out duplicate cores (e.g. different threads running on the same core)
        cores = set(cores)
        return list(cores)

    def get_cpu_core_linux(self, pid : int, ssh: pytatoo.SshClient):
        """Returns the cpu core that the process with given pid was last running on."""
        cmd = f'cat /proc/{pid}/stat'
        _, pipe_out, _ = ssh.exec_command(cmd)
        output = ''
        for out in pipe_out:
            output += out
        processor_index = 38
        last_cpu = output.split(' ')[processor_index]
        return [int(last_cpu)]

    def get_cpu_core(self, pid : int, ssh: pytatoo.SshClient, os_info: str):
        """Returns the list of unique cores that the process with the given pid is running on.

        Note: QNX version returns a list of CPU core ids whereas Linux version will only return
        the id of the last CPU core that the process ran on
        """
        if os_info == 'neutrino':
            return self.get_cpu_core_qnx(pid, ssh)
        return self.get_cpu_core_linux(pid, ssh)

    def get_start_end_timestamps(self, ssh : pytatoo.SshClient, ted_process : Process, ted_cfg_name: str, retries=10) -> Tuple[int, int]:
        """When TED starts and ends execution of a command queue, the timestamps are written in the TED logs.

        The start and end timestamp are extracted from the log and returned as tuple (start_timestamp_ns, end_timestamp_ns)
        """
        import re
        start_time_match = False
        end_time_match = False

        while(retries > 0):
            _, pipe_out, _ = ssh.exec_command_blocking(f'cat /tmp/{ted_process.get_name()}_{ted_cfg_name}.log')
            log_file = ''
            for line in pipe_out:
                log_file += line

            # Start/End time string may be mixed with other output, therefore allowing newline in between
            start_time_match = re.search(r'Start Time:[\s\n]*[0-9]+', log_file)
            end_time_match = re.search(r'End Time:[\s\n]*[0-9]+', log_file)
            if start_time_match and end_time_match:
                break

            logging.info('Did not find start and end timestamp in TED log, retries %d', retries)
            retries = retries-1
            time.sleep(1)

        assert start_time_match, 'Did not found start timestamps'
        assert end_time_match, 'Did not found start timestamps'
        start_time = int(re.sub(r'Start Time:[\n\t\s]*', '', start_time_match.group()))
        end_time = int(re.sub(r'End Time:[\n\t\s]*', '', end_time_match.group()))

        logging.info('TED with config %s start execution: %sns end execution: %sns', ted_cfg_name, str(start_time), str(end_time))
        return (start_time, end_time)


    @pytest.mark.parametrize('restart_ted', [TedParams(core_affinity=1).to_param()], indirect=True)
    @pytest.mark.parametrize('restart_second_ted', [TedParams(core_affinity=1).to_param()], indirect=True)
    @pytest.mark.usefixtures('restart_phm')
    def test_daemon_preempted_supervisedentities(self, restart_ted, restart_second_ted, get_ted_facade, get_second_ted_facade, get_ssh, get_dlt, get_os_info):
        """Test for preempted supervised entities.

        .. test_spec:: test_daemon_preempted_supervisedentities
            :id: TS_BINARY_DAEMON-PREEMPTED-SUPERIVSED-ENTITIES
            :status: accepted
            :tests:
                ASWS_HM_00461,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **PHM can supervise graphs of two different SupervisedEntities in two different processes simultaneously although one process may be preempted by the other**

            **Configuration:**
                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc0_prt0_511_517
                    :end-before: end_logsv_prc0_prt0_511_517

                .. literalinclude:: ../../../_doc/_gen/phm-PhmContributions_TestFramework.arxml
                    :language: html
                    :start-after: begin_logsv_prc1_prt0_301_302
                    :end-before: end_logsv_prc1_prt0_301_302

            **Test Steps**
                1. Start/Restart PHM daemon and two tester daemons
                2. Verify that both tester daemons are running on the same CPU core to force preemption
                3. Get ted facades
                4. Setup and trigger event flow:
                    * Start Process0 and Process1
                    * Report checkpoints simultaneously from Process0 and Process1:
                        - Report checkpoints for logsv_prc0_prt0_511_517 in Process0 100 times while not giving up the CPU voluntarily
                        - Report checkpoints for logsv_prc1_prt0_301_302 in Process1 100 times while not giving up the CPU voluntarily
                    * Verify that checkpoint reporting by Process0 and Process1 occurred simultaneously, forcing the OS to preempt Process0 and Process1
                    * Report faulty checkpoint sequence to make logsv_prc0_prt0_511_517 fail in Process0
                    * Report faulty checkpoint sequence to make logsv_prc1_prt0_301_302 fail in Process1

                **Expected Result:**
                    - Process0 and Process1 are running on the same cpu core
                    - logsv_prc0_prt0_511_517 and logsv_prc1_prt0_301_302 stay in OK state while Process0 and Process1 are reporting checkpoint sequence
                    - The checkpoint reporting time between Process0 and Process1 overlaps, i.e. they were reporting checkpoint simultaneously forcing preemption
                    - Upon failure injection in Process0, logsv_prc0_prt0_511_517 moves to EXPIRED, but logsv_prc1_prt0_301_302 stays in OK
                    - Upon failure injection in Process1, logsv_prc1_prt0_301_302 moves to EXPIRED

        """

        # 1
        ted1_cfg_name, process_ted1 = restart_ted
        ted2_cfg_name, process_ted2 = restart_second_ted
        assert ted1_cfg_name == 'librb_phmtest_process_0'
        assert ted2_cfg_name == 'librb_phmtest_process_1'

        # 2
        ted1_cores = self.get_cpu_core(pid=process_ted1.get_pid(), ssh = get_ssh, os_info=get_os_info)
        ted2_cores = self.get_cpu_core(pid=process_ted2.get_pid(), ssh = get_ssh, os_info=get_os_info)
        assert ted1_cores == ted2_cores
        assert ted2_cores == [1]
        logging.info('TED process with pid %d is running on core: %d', process_ted1.get_pid(), ted1_cores[0])
        logging.info('TED process with pid %d is running on core: %d', process_ted2.get_pid(), ted2_cores[0])

        # 3
        dlt: pytatoo.dlt.DltReader = get_dlt
        first_ted : TedFacade = get_ted_facade
        second_ted : TedFacade = get_second_ted_facade

        # 4
        first_ted.setup([
            ProcessEvents(asrPath=PHMTEST_0_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            ProcessEvents(asrPath=PHMTEST_1_PROCESS, events=[PROC_STARTING, PROC_INITIALIZING, PROC_RUNNING], fgStatePath=FG0_MON1_INIT_FGSTATE),
            CheckpointReportInLoop(checkpoints=[512, 511, 514, 515], busyWaitInMs=10, times=100, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
        ])
        second_ted.setup([CheckpointReportInLoop(checkpoints=[301, 302], busyWaitInMs=10, times=100, instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER)])
        first_ted.start_flow()
        second_ted.start_flow()

        assert wait_for_matches(dlt, [LOG_PROC_RUNNING],  count=2, count_behavior=CountBehavior.EXACT)
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'OK'])
        assert wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'OK'])
        assert not wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'EXPIRED'], timeout_seconds=1)

        # Verify that both TED instances were executing at the same time, therefore requiring preemption
        ted1_start, ted1_end = self.get_start_end_timestamps(get_ssh, process_ted1, ted1_cfg_name)
        ted2_start, ted2_end = self.get_start_end_timestamps(get_ssh, process_ted2, ted2_cfg_name)
        assert ted2_start < ted1_end
        assert ted1_start < ted2_end
        shared_time_ms = (min([ted1_end, ted2_end]) - max([ted1_start, ted2_start])) / 1000000 # ns per ms
        logging.info('Ted1 and Ted2 were sharing the same CPU core for %sms', str(shared_time_ms))

        # Fail logsv_prc0_prt0_511_517
        first_ted.setup( [
            CheckpointReportInLoop(checkpoints=[512, 512], instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
        ])
        first_ted.start_flow()
        assert wait_for_matches(dlt, ['logsv_prc0_prt0_511_517 ', 'EXPIRED'], timeout_seconds=1)
        assert not wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'EXPIRED'], timeout_seconds=1)

        # Fail logsv_prc1_prt0_301_302
        second_ted.setup( [
            CheckpointReportInLoop(checkpoints=[301,301], instanceSpecifier=PHMTEST0_PROTOTYPE0_SPECIFIER),
        ])
        second_ted.start_flow()
        assert wait_for_matches(dlt, ['logsv_prc1_prt0_301_302 ', 'EXPIRED'], timeout_seconds=1)

    def test_swcl_configuration_loader(self, restart_phm):
        """Test for loading of software cluster configuration.

        .. test_spec:: test_swcl_configuration_loader
            :id: TS_BINARY_SWCL_CONFIGURATION-LOADER
            :status: accepted
            :tests:
                TPS_MANI_03544,
                SB_EXE_RB-PHMD,
                SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033,
                SB_PHM-LIB
            :tags: no_test_*

            **Verify that the configuration files are read and the corresponding constructions of process states,
            supervised entity interfaces, supervision checkpoints and all supervisions and recovery notifications
            are successfully done.**

            **Test Steps**
                1. Start PHM daemon
                    - Configuration from files "tests/framework/phmtest-plugin/model_ar-21-11/`*`.arxml" are loaded.
                    - For the target, above configuration files are converted into a software cluster specific file \
                        "phm__PhmTestFrameworkA_flatcfg.bin".

                **Expected Result:**
                    - Number of constructed Process States : 6
                    - Number of constructed supervised entity interface IPCs : 9
                    - Number of constructed supervised entity interfaces : 9
                    - Number of constructed supervision checkpoints: 145
                    - Number of constructed alive supervisions: 11
                    - Number of constructed deadline supervisions: 11
                    - Number of constructed logical supervisions: 9
                    - Number of constructed local supervisions: 9
                    - Number of constructed global supervisions: 11
                    - Number of constructed recovery notifications: 15

        """
        # 1
        messages_phm_run, _ = restart_phm

        # Expected Result:
        #   - Successful DLT construction messages

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed Process States', ' 6'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed supervised entity interface IPCs', ' 9'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed supervised entity interfaces', ' 9'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed supervision checkpoints', ' 145'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed alive supervisions', ' 11'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed deadline supervisions', ' 11'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed logical supervisions', ' 9'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed local supervisions', ' 9'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed global supervisions', ' 11'])
        assert flag_found

        flag_found = check_dlt_messages(messages_phm_run, ['Number of constructed recovery notifications', ' 15'])
        assert flag_found

    @pytest.mark.parametrize('restart_phm', [PhmParams(config='/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_config_loader_test').to_param()], indirect=True)
    def test_machine_configuration_loader(self, restart_phm):
        """Test for loading of machine configuration.

        .. test_spec:: test_machine_configuration_loader
            :id: TS_BINARY_MACHINE_CONFIGURATION-LOADER
            :status: accepted
            :tests:
                SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
                SWS_SAF_PHM_CONFIGURABLE_ALIVE_SUPERVISION_BUFFER_00027,
                SWS_SAF_PHM_CONFIGURABLE_DEADLINE_SUPERVISION_BUFFER_00028,
                SWS_SAF_PHM_CONFIGURABLE_LOGICAL_SUPERVISION_BUFFER_00029,
                SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030,
                SWS_SAF_PHM_CONFIGURABLE_GLOBAL_SUPERVISION_BUFFER_00031,
                SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032,
                SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_MACHINE_CONFIG_00035,
                SB_EXE_RB-PHMD
            :tags: no_test_*

            **Verify that the machine configuration file is correctly loaded**

            **Test Steps**
                1. Start PHM daemon
                    - Machine Configuration "config_loader_test" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.

                **Expected Result:**
                    - Machine Configuration file is correctly loaded
                    - Values from machine configuration are applied.
                    - Default value of 'K_SUPERVISED_ENTITY_IPC_SIZE' is taken for SupervisedEntity buffer size

        """
        messages_phm_run, _ = restart_phm

        assert check_dlt_messages(messages_phm_run, ['Loading of PHM Machine Configuration succeeded'])
        assert check_dlt_messages(messages_phm_run, ['Alive Supervision buffer size', '102'])
        assert check_dlt_messages(messages_phm_run, ['Deadline Supervision buffer size', '103'])
        assert check_dlt_messages(messages_phm_run, ['Logical Supervision buffer size', '104'])
        assert check_dlt_messages(messages_phm_run, ['Local Supervision buffer size', '105'])
        assert check_dlt_messages(messages_phm_run, ['Global Supervision buffer size', '106'])
        assert check_dlt_messages(messages_phm_run, ['SupervisedEntity buffer size', str(K_SUPERVISED_ENTITY_IPC_SIZE)])
        assert check_dlt_messages(messages_phm_run, ['Shutdown enabled', 'true'])
        assert check_dlt_messages(messages_phm_run, ['Periodicity', '11000000 ns'])
        assert check_dlt_messages(messages_phm_run, ['Configured watchdogs', '0'])
        assert check_dlt_messages(messages_phm_run, ['The (configured) periodicity in [ns] is set to:', '11000000'])
