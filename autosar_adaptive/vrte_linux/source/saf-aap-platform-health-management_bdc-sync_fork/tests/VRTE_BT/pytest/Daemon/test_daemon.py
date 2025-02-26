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

    The test verifies the rb-phmd internal state via DLT messages
"""
import logging
import time
import pytest
from tools.check_dlt.check_dlt import check_dlt_messages, wait_for_matches, phm_filter # pylint: disable=import-error
from tools.process_handler.process_handler import Process # pylint: disable=import-error
from tools.process_handler.process_handler import restart_process, start_process, terminate_process, is_process_running, send_terminate_signal # pylint: disable=import-error
from conftest import PhmParams

def test_phm_daemon_single_instance(request, start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_phm_daemon_single_instance
        :id: TS_BINARY_PHMD-SINGLE-INSTANCE
        :status: accepted
        :tests:
            SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003,
            SB_EXE_RB-PHMD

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
    assert start_phmd_required_processes is True

    all_restarted = True
    ssh: paramiko.SSHClient = get_ssh
    logger = logging.getLogger()

    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.start_arguments = ""
    phmd.env_variables.append(("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg"))

    dlt: pytatoo.dlt.DltReader = get_dlt

    # 1. Start first instance of PHM daemon
    dlt.clear_list()
    restart_process(ssh, phmd, get_os_info)
    assert wait_for_matches(dlt, ["report execution state"]) is True

    messages_phm_run_1 = dlt.get_list_filtered(filters=[phm_filter])

    for message in messages_phm_run_1:
        logger.info(message.payload.get_payload_as_string())

    # 2. Start second instance of PHM daemon
    dlt.clear_list()
    start_process(ssh, phmd, get_os_info)
    assert wait_for_matches(dlt, ["report execution state"], timeoutInSeconds=3) is False

    messages_phm_run_2 = dlt.get_list_filtered(filters=[phm_filter])

    for message in messages_phm_run_2:
        logger.info(message.payload.get_payload_as_string())

    # Expected Result:
    #   - First instance: Successful PHM daemon factory messages
    #   - Second instance: Failed PHM daemon factory messages

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created supervised entity interface IPC"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created supervision checkpoint"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created alive supervision"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created deadline supervision"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created logical supervision"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created local supervision"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created global supervision"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_1, ["Successfully created recovery notification"])
    assert flag_found is True

    flag_found = check_dlt_messages(messages_phm_run_2, ["Successfully created supervised entity interface IPC"])
    assert flag_found is False


@pytest.mark.parametrize('restart_phm', [PhmParams(cycle_time=50000).to_param()], indirect=True)
def test_phm_shutdown_interrupted_sleep(restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_phm_shutdown_interrupted_sleep
        :id: TS_BINARY_PHMD-TERMINATION-SLEEP-INTERRUPT
        :status: accepted
        :tests:
            DD_DAEMON_SLEEP_INTERRUPT_TERMINATION,
            SB_EXE_RB-PHMD

       **Verify that phm daemon wakes up immediately upon issuing termination while it is sleeping.**

        **Test Steps**
            1. Start PHM daemon with large cycle time
                - Large cycle time makes sure that process is sleeping
            2. Terminate PHM daemon with SIGTERM while it is sleeping

            **Expected Result:**
                - PHM Daemon terminates immediately and logs the sleep interrupt

    """
    # Step 1
    assert restart_phm[0] is True
    dlt: pytatoo.dlt.DltReader = get_dlt

    # Make sure PHM is stuck in cyclic sleep
    time.sleep(2)

    # Step 2
    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.force_shutdown = False
    terminate_process(get_ssh, phmd, get_os_info)
    time.sleep(2)

    # Verify
    assert check_dlt_messages(dlt.get_list(), ["Sleep was interrupted by termination signal"]) is True


@pytest.mark.parametrize('restart_phm', [PhmParams(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_shutdown_enabled").to_param()], indirect=True)
@pytest.mark.parametrize('shutdown_signal', ["SIGTERM", "SIGINT"])
def test_phm_shutdown_enabled(shutdown_signal, start_phmd_required_processes, restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_phm_shutdown_enabled
        :id: TS_BINARY_PHM_SHUTDOWN_ENABLED
        :status: accepted
        :tests:
            SWS_SAF_PHM_SHUTDOWN_00026,
            SB_EXE_RB-PHMD

        **Verify that phmd is shutting down when receiving a SIGTERM or SIGINT signal, if shutdown is enabled in machine configuration**

        **Test Steps**
            1. Start PHM daemon
                - Machine Configuration "shutdown_enabled" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.
            2. Send SIGTERM/SIGINT to PHM Daemon process

            **Expected Result:**
                - Machine Configuration file is correctly loaded
                - Values from machine configuration are applied.
                - phmd process shuts down after receiving SIGTERM/SIGINT signal

    """
    restart_success, restart_messages = restart_phm
    assert restart_success

    assert check_dlt_messages(restart_messages, ["Loading of PHM Machine Configuration succeeded"])
    assert check_dlt_messages(restart_messages, ["Shutdown enabled", "true"])

    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.force_shutdown = False

    runningBeforeSignal, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert runningBeforeSignal

    # 2
    send_terminate_signal(get_ssh, phmd, get_os_info, shutdown_signal=shutdown_signal)
    time.sleep(1)
    runningAfterSigterm, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert not runningAfterSigterm

@pytest.mark.parametrize('restart_phm', [PhmParams(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/phmcore_shutdown_disabled").to_param()], indirect=True)
def test_phm_shutdown_disabled(start_phmd_required_processes, restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_phm_shutdown_disabled
        :id: TS_BINARY_PHM_SHUTDOWN_DISABLED
        :status: accepted
        :tests:
            SWS_SAF_PHM_SHUTDOWN_00026,
            SB_EXE_RB-PHMD

        **Verify that phmd is not shutting down when receiving a SIGTERM signal, if shutdown is disabled in machine configuration**

        **Test Steps**
            1. Start PHM daemon
                - Machine Configuration "shutdown_disabled" from "tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml" is loaded.
            2. Send SIGTERM signal to PHM daemon process
            3. Send SIGKILL signal to PHM daemon process

            **Expected Result:**
                - Machine Configuration file is correctly loaded
                - Values from machine configuration are applied.
                - phmd process is not shutting down after receiving SIGTERM signal
                - phmd process is shutting down after receiving SIGKILL signal (cannot be ignored by a process)

    """
    restart_success, restart_messages = restart_phm
    assert restart_success

    assert check_dlt_messages(restart_messages, ["Loading of PHM Machine Configuration succeeded"])
    assert check_dlt_messages(restart_messages, ["Shutdown enabled", "false"])

    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.force_shutdown = False

    runningBeforeSigterm, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert runningBeforeSigterm

    # 2
    send_terminate_signal(get_ssh, phmd, get_os_info, shutdown_signal="SIGTERM")
    send_terminate_signal(get_ssh, phmd, get_os_info, shutdown_signal="SIGINT")
    time.sleep(1)
    runningAfterSigterm, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert runningAfterSigterm

    # 3
    phmd.force_shutdown = True
    send_terminate_signal(get_ssh, phmd, get_os_info)
    time.sleep(1)
    runningAfterSigkill, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert not runningAfterSigkill


@pytest.mark.parametrize('restart_phm', [PhmParams(config="/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg/no_machine_config").to_param()], indirect=True)
def test_phm_shutdown_disabled_by_default(start_phmd_required_processes, restart_phm, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_phm_shutdown_disabled_by_default
        :id: TS_BINARY_PHM_SHUTDOWN_DISABLED_BY_DEFAULT
        :status: accepted
        :tests:
            DD_OPTIONAL_MACHINE_CONFIGURATION,
            SWS_SAF_PHM_SHUTDOWN_00026,
            SB_EXE_RB-PHMD

        **Verify that phmd is not shutting down when receiving a SIGTERM or SIGINT signal, if no machine configuration is provided**

        **Test Steps**
            1. Start PHM daemon
                - No machine configuration is loaded.
            2. Send SIGTERM signal to PHM daemon process
            3. Send SIGKILL signal to PHM daemon process

            **Expected Result:**
                - No Machine configuration is loaded, default values are taken.
                - phmd process is not shutting down after receiving SIGTERM signal
                - phmd process is shutting down after receiving SIGKILL signal (cannot be ignored by a process)

    """
    restart_success, restart_messages = restart_phm
    assert restart_success

    assert check_dlt_messages(restart_messages, ["No PHM Machine Configuration found", "Using default configuration"])
    assert check_dlt_messages(restart_messages, ["Shutdown enabled", "false"])

    phmd = Process()
    phmd.identifier = "rb_phmd"
    phmd.bin_folder = "/opt/vrte/saf-aap-platform-health-management/bin/"
    phmd.bin_name = "rb-phmd"
    phmd.force_shutdown = False

    runningBeforeSigterm, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert runningBeforeSigterm

    # 2
    send_terminate_signal(get_ssh, phmd, get_os_info, shutdown_signal="SIGTERM")
    send_terminate_signal(get_ssh, phmd, get_os_info, shutdown_signal="SIGINT")
    time.sleep(1)
    runningAfterSigterm, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert runningAfterSigterm

    # 3
    phmd.force_shutdown = True
    send_terminate_signal(get_ssh, phmd, get_os_info)
    time.sleep(1)
    runningAfterSigkill, _ = is_process_running(get_ssh, phmd, get_os_info)
    assert not runningAfterSigkill

@pytest.mark.skip(reason="Not yet implemented")
def test_daemon_swcl_flatbuffer_compatibility(start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_daemon_swcl_flatbuffer_compatibility
        :id: TS_BINARY_DAEMON_SWCL_FLATBUFFER_COMPATIBILITY
        :status: draft
        :tests:
            SB_EXE_RB-PHMD

        **Verify that phmd startup fails if a swcl flatbuffer file has an incompatible version**

        **Test Steps**
            1. Start PHM daemon
                - Deploy a swcl flatbuffer file with incompatible version

            **Expected Result:**
                - PHM Daemon startup fails and error is logged

    """

@pytest.mark.skip(reason="Not yet implemented")
def test_daemon_machine_config_flatbuffer_compatibility(start_phmd_required_processes, get_ssh, get_dlt, get_os_info):
    """
    .. test_spec:: test_daemon_machine_config_flatbuffer_compatibility
        :id: TS_BINARY_DAEMON_MACHINE_CONFIG_FLATBUFFER_COMPATIBILITY
        :status: draft
        :tests:
            SB_EXE_RB-PHMD

        **Verify that phmd startup fails if a machine config flatbuffer file has an incompatible version**

        **Test Steps**
            1. Start PHM daemon
                - Deploy a machine config flatbuffer file with incompatible version

            **Expected Result:**
                - PHM Daemon startup fails and error is logged

    """