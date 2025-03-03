import subprocess
import pytest
import pytatoo
from pytatoo import ConnectionDetails, ConnectionDetailsFactory, SshClient, FsLocal, FsRemoteScp
import logging
from pathlib import Path, PurePosixPath
import time
import os
from junit_xml import TestSuite, TestCase
import time
from datetime import datetime
import json

from tools import wait_for_matches, check_dlt_messages, check_dlt_messages_timestamps, check_variant_to_kill, parse_grep, terminate_process, running_would_be_a_mistake, check_logs, assume_test_stopped

testlist_nowait = [
            '090009_ExM_OS_Interactions_QT',
            "090080_EXM_exceed_max_dependency_QT",
            "090083_EXM_exceed_max_functiongroup_state_QT",
            "090084_ExM_exceed_max_functiongroup_QT",
            "090085_ExM_exceed_max_process_QT",
            "090086_EXM_exceed_max_sgid_QT",
            "090087_EXM_exceed_max_secpolname_QT",
            "090088_ExM_exceed_max_argenvlength_QT",
            "090089_EXM_exceed_max_resolver_QT",
            "090091_ExM_exceed_max_startup_config_QT",
            "090092_ExM_exceed_max_modeDeclarations_arpath_QT",
            "090093_ExM_exceed_max_process_arpath_QT",
            ]

testlist_mp = [
            "080001_ExM_exec_client_header_mp_QT",
            "080002_ExM_Mgmt_error_codes_mp_QT",
            "080003_ExM_state_client_header_mp_QT",
            "080005_ExM_function_group_header_mp_QT",
            "080006_ExM_function_group_state_header_mp_QT",
            "080007_ExM_execution_error_event_header_mp_QT",
            "080008_ExM_exec_error_domain_header_mp_QT",
            "080009_ExM_state_client_header_mp_QT",
            "080014_ExM_PSCErrorCodes_header_QT",
            "090003_ExM_IProcStateCl_mp_QT",
            "090004_ExM_IProcDataBaseCl_mp_QT",
            "090005_ExM_POSIXStruct_mp_QT",
            ]


testlist = [
            '070020_ExM_execution_states_QT',
            '070021_ExM_exec_states_QT',
            "070030_ExM_process_states_QT",
            "070031_ExM_process_state_transitions_behavior_QT",
            "070032_ExM_termination_timeout_QT",
            '070033_ExM_process_startup_timeout_QT',
            "070034_ExM_process_startup_timeout_restart_QT",
            "070035_ExM_unexpectedly_terminated_process_QT",
            "070040_ExM_env_var_QT",
            "070060_ExM_state_management_more_than_one_fg_QT",
            "070061_ExM_state_management_unexpected_termination_QT",
            "070062_ExM_state_management_machinefg_off_QT",
            '070063_ExM_stateclient_usage_restriction_QT',
            '070064_ExM_stm_SWS_EM_02314_QT',
            "070065_ExM_machine_configuration_QT",
            "070066_ExM_startup_machine_state_QT",
            "070067_ExM_startup_machine_state_error_QT",
            "070068_ExM_state_management_parallel_set_state_QT",
            "070069_ExM_state_management_parallel_GetExecutionError_QT",
            "070070_ExM_process_argument_QT",
            "070071_ExM_state_management_parallel_frequently_set_state_QT",
            "070080_ExM_scheduling_policy_QT",
            "070081_ExM_scheduling_priority_QT",
            "070082_ExM_maximum_system_memory_usage_QT",
            "070083_ExM_maximum_heap_QT",
            "070084_ExM_cpu_memory_usage_QT",
            "070085_ExM_core_affinity_shall_run_on_QT",
            "071001_ExM_process_dependency_error_QT",
            "071002_ExM_startup_terminating_sequence_QT",
            '080004_ExM_ch8_error_codes_QT',
            "080010_ExM_GetInitialMachineState_kGeneralError_QT",
            "080011_ExM_GetInitialMachineState_kCancelled_QT",
            "080012_ExM_error_handling_QT",
            "080013_ExM_GetInitialMachineState_kFailed_QT",
            "090001_ExM_PHM_API_QT",
            "090002_ExM_PHM_API_overflow_QT",
            '090006_ExM_CleanProcessDatabase_QT',
            '090007_ExM_alive_supervision_QT',
            '090008_ExM_default_max_polling_time_QT',
            '090010_ExM_executable_path_configuration_QT',
            '090011_EXM_reload_process_config_QT',
            '090012_EXM_reload_fg_config_QT',
            "090013_EXM_UCM_rollback_fail_QT",
            '090020_ExM_internal_logging_QT',
            '090030_EXM_QNX_security_policy_QT',
            '090031_ExM_uid_gid_configuration_QT',
            '090033_ExM_sgid_configuration_QT',
            '090040_ExM_thread_client_QT', # note currently, there is no Linux ThreadClient implementation, so only QNX will properly work, and blocked because of PWI 52748
            '090050_ExM_default_scheduling_config_QT',
            "090051_ExM_exm_daemon_scheduling_rr_QT",
            '090052_ExM_exm_daemon_scheduling_fifo_QT',
            '090053_ExM_exm_daemon_scheduling_other_QT',
            '090060_ExM_signal_handling_QT',
            "090070_EXM_limit_max_processes_QT",
            "090071_ExM_max_parallel_setState_QT",
            "090072_EXM_max_arg_env_fgs_QT",
            "090073_EXM_max_dependency_resolver_QT",
            "090075_EXM_max_arg_env_size_QT",
            "090090_ExM_maximum_length_arpath_QT",
            "090014_ExM_stm_no_comm_QT",
            "090015_ExM_stm_no_startup_QT",
            "090016_ExM_stm_startup_timeout_QT",
            "090074_EXM_QNX_max_security_policy_QT",
            '090081_EXM_exceed_max_arg_QT' ,
            '090082_EXM_exceed_max_env_QT' ,
           ]

xfaillist = [
            '070010_ExM_process_restrictions_QT',
            '070050_ExM_limits_control_QT',
            ]

exm_no_shutdown_list = [
    '090009_ExM_OS_Interactions_QT',
    "090014_ExM_stm_no_comm_QT",
    "090015_ExM_stm_no_startup_QT",
    "090016_ExM_stm_startup_timeout_QT",
]

#enable/disable tests for UCM TRIGGER
UCM_TRIGGER_BUILD=False
ucm_trigger_bts = [
                    '090006_ExM_CleanProcessDatabase_QT',
                    '090011_EXM_reload_process_config_QT',
                    '090012_EXM_reload_fg_config_QT',
                    '090013_EXM_UCM_rollback_fail_QT'
                   ]

customized_ExMConfigs = {
                            '090030_EXM_QNX_security_policy_QT' : 'qnx_security_policy',
                            '090050_ExM_default_scheduling_config_QT' : 'round_robin_sched',
                            '090051_ExM_exm_daemon_scheduling_rr_QT' : 'round_robin_sched',
                            '090052_ExM_exm_daemon_scheduling_fifo_QT' : 'fifo_sched',
                            '090053_ExM_exm_daemon_scheduling_other_QT' : 'other_sched',
                            '090070_EXM_limit_max_processes_QT' : 'round_robin_sched',
                            '090074_EXM_QNX_max_security_policy_QT' : 'qnx_security_policy_dummy',
                            '090087_EXM_exceed_max_secpolname_QT' : 'qnx_security_policy_dummy',
                        }

qnx_only_tests = [
                    '090030_EXM_QNX_security_policy_QT',
                    '090074_EXM_QNX_max_security_policy_QT',
                    '090087_EXM_exceed_max_secpolname_QT',
                ]

tests_which_need_abilities = {
    '090031_ExM_uid_gid_configuration_QT' : 'qnx_security_policy',
    '090033_ExM_sgid_configuration_QT' : 'qnx_security_policy',
                        }

xfailreason = {
            '070010_ExM_process_restrictions_QT' : "Test not yet implemented because of the missing implementation of feature 19056",
            '070050_ExM_limits_control_QT' : "Blocked until the feature 28900 will be implemented",
}

dhat_tests = [
    "090070_EXM_limit_max_processes_QT",
    "070068_ExM_state_management_parallel_set_state_QT_val",
    "090001_ExM_PHM_API_QT_val",
]

LOGGER: logging.Logger = logging.getLogger(__name__)

# Define connection details using the pytatoo framework.
connection_details: ConnectionDetails = ConnectionDetailsFactory() \
    .with_name('qemu') \
    .with_hostname('127.0.0.1') \
    .with_port(2210) \
    .with_credentials_from_variants() \
    .build()

# Create a SSH client using the pytatoo framework.
ssh_client: SshClient = SshClient(connection_details=connection_details)
ssh_client.connect()

class PytestConfig():  # pylint: disable=too-few-public-methods
    """
    Common configuration for pytest
    """
    root_dir = Path.cwd()
    bt_reports_dir = root_dir.joinpath("_test_reports", "_bt_reports")
    bt_qemu_config_dir = root_dir/"tests"/"VRTE_BT"/"scripts"



@pytest.mark.parametrize('test_name', testlist_nowait)
def test_run_nowait(test_name):
    """
    Run all nowait QTs and generate log files
    """
    timeoutvalue = 0
    perform_test(test_name, timeoutvalue)

@pytest.mark.parametrize('test_name', testlist_mp)
def test_run_mp(test_name):
    """
    Run all mp QTs and generate log files
    """

    basic_config = PytestConfig()

    root_dir = basic_config.root_dir
    VRTE_BT_dir = root_dir
    local_VRTE_BT_reports_dir = VRTE_BT_dir / "_test_reports" / "bt_logs"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    # start an mp QT on the QEMU image
    # Use pytatoo framework to run ls command on target.
    stdin, stdout, _ = ssh_client.exec_command_non_blocking(f"QT={qt_name} /opt/vrte/tests/VRTE_BT/test_mp_QT.sh")
    exit_code = stdout.channel.recv_exit_status()
    LOGGER.info("Exit code: %s", exit_code)
    if exit_code != 0:
        raise RuntimeError('ls command failed.')
    stdout = stdout.read().decode('utf-8')

    qtLog = open(f"{local_VRTE_BT_reports_dir}/{qt_name}.log", "w+")
    qtLog.writelines(stdout)
    qtLog.close()
    LOGGER.info(stdout)
    LOGGER.info(f"Run ended and log file created for {qt_name}")
    # FsLocal.copy(
    #     f"{local_VRTE_BT_reports_dir}/{qt_name}.log", f"{basic_config.VRTE_BT_reports_dir}"
    # )
    test = f"{local_VRTE_BT_reports_dir}/{qt_name}.log"
    test_result = check_log(qt_name, test, local_VRTE_BT_reports_dir)
    assert test_result


@pytest.mark.parametrize('test_name', testlist)
def test_run(test_name):
    """
    Run all QTs and generate log files
    """
    timeoutvalue = 30
    perform_test(test_name, timeoutvalue)

@pytest.mark.xfail
@pytest.mark.parametrize('test_name', xfaillist)
def test_run_xfail(test_name):
    """
    Run all QTs marked as XFail and generate log files
    """
    timeoutvalue = 5
    perform_test(test_name, timeoutvalue)


def get_total_allocated_memory(fname):
    data = None
    with open(fname, "r") as f:
        data = json.load(f)

    if data["dhatFileVersion"] != 1:
        print("Error: unsupported dhat version")
        return None

    points = data["aps"]

    total_allocated = 0
    for point in points:
        total_allocated += point["tb"]
    return total_allocated

@pytest.mark.parametrize("test_name", dhat_tests)
def test_dhat(test_name):
    """
    Profile exm-daemon with dhat
    """

    stdin, stdout, _ = ssh_client.exec_command_non_blocking("uname")
    machinetype = stdout.readlines()[0].strip()
    if not "Linux" in machinetype:
        pytest.skip("Test not configured for QNX")

    timeoutvalue = 30
    if (test_name == "090070_EXM_limit_max_processes_QT"):
        perform_dhat_test(test_name, timeoutvalue, "True")
    else:
        perform_dhat_test(test_name, timeoutvalue, "False")

    # Define connection details using the pytatoo framework.
    connection_details: ConnectionDetails = (
        ConnectionDetailsFactory()
        .with_name("qemu")
        .with_hostname("127.0.0.1")
        .with_port(2210)
        .with_credentials_from_variants()
        .build()
    )

    sshDHatFileName = f"/home/root/{test_name}.out"
    with FsRemoteScp(connection_details) as ssh:
        ssh.download(PurePosixPath(sshDHatFileName), Path.cwd())

    total_alloc_bytes = get_total_allocated_memory(f"{test_name}.out")

    print("Total allocated bytes: ", total_alloc_bytes)
    assert (
        total_alloc_bytes <= 109328646
    ), f"Total allocated memory more than expected: ({total_alloc_bytes})"

    assert True

def perform_dhat_test(test_name, timeoutvalue, run_dhat="False"):
    """
    Performs the actual tests
    """
    # grepresult = []
    # LOGGER.info("Running processes before starting tests:")
    # runningProcesses, stdoutrunningprocess, _ = ssh_client.exec_command_non_blocking("ps")
    # for lines in stdoutrunningprocess.readlines():
    #     grepresult.append(lines.decode('UTF-8'))
    #     LOGGER.info('%s', lines.decode('UTF-8')))

    basic_config = PytestConfig()
    reader: pytatoo.dlt.DltReader = pytatoo.dlt.DltReader()

    VRTE_BT_dir = Path.cwd()
    local_VRTE_BT_reports_dir = VRTE_BT_dir / "_test_reports" / "bt_logs"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    time.sleep(2)

    # save command for listing processes on system
    # stdout, _, _ = machine.execute("uname")
    stdin, stdout, _ = ssh_client.exec_command_non_blocking("uname")
    machinetype = stdout.readlines()[0].strip()
    [ps, slicing, kill, killSigKill] = check_variant_to_kill(machinetype)

    # Skip any QT not compatible with current target
    if qt_name in qnx_only_tests and "Linux" in machinetype:
        LOGGER.info(
            f"Skipping: {qt_name}. Not compatible with current target {stdout}."
        )
        pytest.skip("QT not compatible with current target")

    LOGGER.info(f"Starting: {qt_name}")
    exmConfig = "default_config"
    if qt_name in customized_ExMConfigs:
        exmConfig = customized_ExMConfigs.get(qt_name)
        LOGGER.info(f"Customized ExMConfig library found for {qt_name} - {exmConfig}")

    if qt_name in tests_which_need_abilities and "Linux" not in machinetype:
        exmConfig = tests_which_need_abilities.get(qt_name)
        LOGGER.info(f"{qt_name} requires custom abilities")

    # make sure that exm-daemon is creating the shared memories with the correct permissions
    stdin, stdout, _ = ssh_client.exec_command_non_blocking("umask 007")

    # create log file for qt
    LOGGER.info("Create log file %s", f"_VRTE_BT/QTReports/{qt_name}.log")
    qtLog = open(f"{local_VRTE_BT_reports_dir}/{qt_name}_DHAT.log", "w+")

    # start a QT on the QEMU image
    stdin, stdoutexm, _ = ssh_client.exec_command_non_blocking(
        f"QT={qt_name} ExMConfig={exmConfig} DHAT={run_dhat} /opt/vrte/tests/VRTE_BT/test_daemon_QT.sh"
    )

    # Wait a short amount of time to have the messages collected by the background thread.
    time.sleep(1)

    if not reader.connect_hostname_port(hostname="localhost", port=3490):
        raise RuntimeError("Failed to connect to DLT daemon.")

    dlt: pytatoo.dlt.DltReader = reader

    # Wait a short amount of time to have the messages collected by the background thread.
    time.sleep(0.5)

    messages_exm_run = []
    # Wait for the exm to start

    _, new_messages, _ = wait_for_matches(dlt, ["*"], timeoutInSeconds=5, overseerLogs=[], sshClient=ssh_client, overseerChecks=False)
    messages_exm_run.extend(new_messages)

    # Wait for the exm to reach the state
    set = False
    start = time.time()
    elapsed = 0
    while elapsed <= timeoutvalue + 5:
        _, new_messages, new = wait_for_matches(
            dlt,
            ["*"],
            timeoutInSeconds=2,
            overseerLogs=[], sshClient=ssh_client, overseerChecks=False
        )
        if new is False and set is False:
            LOGGER.info("Starting timeout")
            start = time.time()
            set = True
        elif new is False and set is True:
            elapsed = time.time() - start
            LOGGER.info(f"Calculate the timeout: current elapsed time: {elapsed}")
        elif new is True:
            LOGGER.info("Resetting the timeout")
            LOGGER.info(
                f"Current values: number of new messages found: {len(new_messages)}, new messages found: {new}"
            )
            set = False
            elapsed = 0
        else:
            elapsed = +1

        if len(new_messages) > 0:
            messages_exm_run.extend(new_messages)

    _, exmpid, _ = ssh_client.exec_command_blocking("cat /tmp/exmpid")
    exmpid = exmpid[:-1]
    # Checking the machine is clean - if not, we report an error and SIGKILL the processes
    running_would_be_a_mistake(
        qtLog, "process", killSigKill, ssh_client, machinetype, ps
    )
    running_would_be_a_mistake(
        qtLog, "stm_daemon_mock", killSigKill, ssh_client, machinetype, ps
    )

    # Sending the kill SIGTERM signal to the exm
    LOGGER.info("PID of Exm process: %s", exmpid)
    _, _, _ = ssh_client.exec_command_blocking(f"{kill} {exmpid}")
    time.sleep(5)

    running_would_be_a_mistake(qtLog, exmpid, killSigKill, ssh_client, machinetype, ps)

    _, new_messages, new = wait_for_matches(
        dlt,
        ["*"],
        timeoutInSeconds=2,
        overseerLogs=[], sshClient=ssh_client, overseerChecks=False
    )

    messages_exm_run.extend(new_messages)

    # we stop the trace
    reader.shutdown()

    # we kill dlt-daemon
    _, _ = terminate_process("dlt", kill, ssh_client, machinetype, ps)

    time.sleep(2)
    running_would_be_a_mistake(qtLog, "dlt", killSigKill, ssh_client, machinetype, ps)

    for message in messages_exm_run:
        LOGGER.info(message.payload.get_payload_as_string())
        qtLog.write(f"{message.payload.get_payload_as_string()}\n")

    assert True

def perform_test(test_name, timeoutvalue, run_dhat="False"):
    """
    Performs the actual tests
    """
    # grepresult = []
    # LOGGER.info("Running processes before starting tests:")
    # runningProcesses, stdoutrunningprocess, _ = ssh_client.exec_command_non_blocking("ps")
    # for lines in stdoutrunningprocess.readlines():
    #     grepresult.append(lines.decode('UTF-8'))
    #     LOGGER.info('%s', lines.decode('UTF-8')))

    basic_config = PytestConfig()
    reader: pytatoo.dlt.DltReader = pytatoo.dlt.DltReader()

    VRTE_BT_dir = Path.cwd()
    local_VRTE_BT_reports_dir = VRTE_BT_dir / "_test_reports" / "bt_logs"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    time.sleep(2)

    # save command for listing processes on system
    # stdout, _, _ = machine.execute("uname")
    stdin, stdout, _ = ssh_client.exec_command_non_blocking("uname")
    machinetype = stdout.readlines()[0].strip()
    [ps, slicing, kill, killSigKill] = check_variant_to_kill(machinetype)


    # Skip UCM trigger relevant tests if the UCM_TRIGGER is not enabled
    if UCM_TRIGGER_BUILD is False and qt_name in ucm_trigger_bts:
        LOGGER.info(f"Skipping: {qt_name}. UCM_TRIGGER_BUILD set to false")
        pytest.skip("QT not compatible with current target")

    # Skip any QT not compatible with current target
    if qt_name in qnx_only_tests and "Linux" in machinetype:
        LOGGER.info(f"Skipping: {qt_name}. Not compatible with current target {stdout}.")
        pytest.skip("QT not compatible with current target")

    LOGGER.info(f"Starting: {qt_name}")
    exmConfig = "default_config"
    if qt_name in customized_ExMConfigs:
        exmConfig = customized_ExMConfigs.get(qt_name)
        LOGGER.info(f"Customized ExMConfig library found for {qt_name} - {exmConfig}")

    if qt_name in tests_which_need_abilities and "Linux" not in machinetype:
        exmConfig=tests_which_need_abilities.get(qt_name)
        LOGGER.info(f"{qt_name} requires custom abilities")


    #make sure that exm-daemon is creating the shared memories with the correct permissions
    stdin, stdout, _ = ssh_client.exec_command_non_blocking("umask 007")

    # logs that needed to be checked
    logsToBeChecked = []

    # if a QT has a check.log file, we append it's content to the logsToBeChecked list
    if os.path.isfile(f"../_bt_fs_extra/tests/VRTE_BT/{qt_name}/check.log"):
        logs = open(f"../_bt_fs_extra/tests/VRTE_BT/{qt_name}/check.log", "r")
        while True:
            log = logs.readline()
            req = logs.readline()
            if log != "":
                LOGGER.info("Values to be checked: %s", (req[:-1], log[:-1]))
                logsToBeChecked.append((req[:-1], log[:-1]))
            else:
                break

    # logs needed by overseer
    overseerLogs = []
    overseerChecks= False
    # if a QT has a overseer.config file, we are saving the logs needed by overseer
    if os.path.isfile(f"../_bt_fs_extra/tests/VRTE_BT/{qt_name}/overseer.config"):
        overseerConfig = open(f"../_bt_fs_extra/tests/VRTE_BT/{qt_name}/overseer.config", "r")
        overseerChecks=True
        while True:
            line = overseerConfig.readline()
            if line != "":
                if "-1" in line:
                    line = overseerConfig.readline()
                    line = line.replace('\n', '')
                    LOGGER.info("Log to be checked for overseer: %s", (line))
                    overseerLogs.append(line)
            else:
                break

    # create log file for qt
    LOGGER.info("Create log file %s", f"_VRTE_BT/QTReports/{qt_name}.log")
    qtLog = open(f"{local_VRTE_BT_reports_dir}/{qt_name}.log", "w+")


    # start a QT on the QEMU image
    stdin, stdoutexm, _ = ssh_client.exec_command_non_blocking(f"QT={qt_name} ExMConfig={exmConfig} DHAT={run_dhat} /opt/vrte/tests/VRTE_BT/test_daemon_QT.sh")

    # Wait a short amount of time to have the messages collected by the background thread.
    time.sleep(1)

    if not reader.connect_hostname_port(hostname='localhost', port=3490):
        raise RuntimeError('Failed to connect to DLT daemon.')

    dlt: pytatoo.dlt.DltReader = reader


    # Wait a short amount of time to have the messages collected by the background thread.
    time.sleep(0.5)

    messages_exm_run=[]
    # we wait until we find "Successful state transition request to /FunctionGroups/MachineFG/Shutdown" log in the dlt
    # messages or until dlt enters in timeout
    # dlt will enter in the timeout after it didn't receive any new payload after a certain amount of time(in this case 30 sec)
    # Wait for the exm to start

    _, new_messages, _=wait_for_matches(dlt, ["Daemon launched. Starting to output traces..."], timeoutInSeconds=5, overseerLogs=overseerLogs, sshClient=ssh_client, overseerChecks=overseerChecks)
    messages_exm_run.extend(new_messages)

    # Wait for the exm to reach the state
    foundShutdownMatch = False
    set=False
    start= time.time()
    elapsed=0

    if test_name in testlist_nowait:
        LOGGER.info("Skip shutdown message confirmation")
    elif check_dlt_messages(messages_exm_run, ["Successful state transition request to /FunctionGroups/MachineFG/Shutdown"], False) == False:
        while (foundShutdownMatch is False and elapsed <= timeoutvalue+5):
            LOGGER.info("Finding Shutdown message")
            foundShutdownMatch, new_messages, new = wait_for_matches(dlt, ["Successful state transition request to /FunctionGroups/MachineFG/Shutdown"], timeoutInSeconds=2, overseerLogs=overseerLogs, sshClient=ssh_client, overseerChecks=overseerChecks)
            if foundShutdownMatch is False and new is False and set is False:
                LOGGER.info("Starting timeout")
                start=time.time()
                set=True
            elif foundShutdownMatch is False and new is False and set is True:
                elapsed=time.time()-start
                LOGGER.info(f"Calculate the timeout: current elapsed time: {elapsed}")
            elif new is True:
                LOGGER.info("Resetting the timeout")
                LOGGER.info(f"Current values: foundShutdownMatch:{foundShutdownMatch}, number of new messages found: {len(new_messages)}, new messages found: {new}")
                set=False
                elapsed=0
            else:
                elapsed=+1
            if len(new_messages)>0:
                messages_exm_run.extend(new_messages)
    else:
        LOGGER.info("Shutdown message already found!")
        foundShutdownMatch=True

    if check_dlt_messages(messages_exm_run, ["Execution Management daemon has been terminated"], False) == False:
        # Sending the kill SIGTERM signal to the exm
        if (foundShutdownMatch is True or assume_test_stopped(messages_exm_run, ssh_client, ps, machinetype)==True):

            _, stdoutrunningprocess, _ = ssh_client.exec_command_non_blocking(f"{ps}")
            [exmpid, exm_processname] = parse_grep(stdoutrunningprocess, 'rb-exmd', machinetype)

            if (exmpid != []):
                LOGGER.info("PID of Exm process: %s", exmpid[0])
                stdin, stdoutexm, stderr = ssh_client.exec_command_blocking(f"{kill} {exmpid[0]}")

                time.sleep(5)
            else:
                LOGGER.error('Exm stopped working...')
            found_terminated_match = False
            set=False
            start= time.time()
            elapsed=0
            while (found_terminated_match is False and elapsed <= timeoutvalue+5):
                LOGGER.info("Finding EXM Terminated message")
                found_terminated_match, new_messages, new = wait_for_matches(dlt, ["Execution Management daemon has been terminated"], timeoutInSeconds=2, overseerLogs=overseerLogs, sshClient=ssh_client, overseerChecks=overseerChecks)
                if found_terminated_match is False and new is False and set is False:
                    LOGGER.info("Starting timeout")
                    start=time.time()
                    set=True
                elif found_terminated_match is False and new is False and set is True:
                    elapsed=time.time()-start
                    LOGGER.info(f"Calculate the timeout: current elapsed time: {elapsed}")
                elif new is True:
                    LOGGER.info("Resetting the timeout")
                    LOGGER.info(f"current values: found_terminated_match:{found_terminated_match}, number of new messages found: {len(new_messages)}, new messages found: {new}")
                    set=False
                    elapsed=0
                else:
                    elapsed=+1
                if len(new_messages)>0:
                    messages_exm_run.extend(new_messages)
        else:
            LOGGER.info("EXM shutdown message not found")
    else:
        LOGGER.info("EXM Terminated message already found, which means that exm is no longer running!")





    bufferrunning = []

    # Checking the machine is clean - if not, we report an error and SIGKILL the processes
    bufferrunning.append(running_would_be_a_mistake(qtLog, 'process', killSigKill, ssh_client, machinetype, ps))
    bufferrunning.append(running_would_be_a_mistake(qtLog, 'stm_daemon_mock', killSigKill, ssh_client, machinetype, ps))
    bufferrunning.append(running_would_be_a_mistake(qtLog, 'overseer', killSigKill, ssh_client, machinetype, ps))
    if test_name in exm_no_shutdown_list:
        terminate_process('rb-exmd', killSigKill, ssh_client, machinetype, ps)
        time.sleep(5)
    else:
        bufferrunning.append(running_would_be_a_mistake(qtLog, 'rb-exmd', killSigKill, ssh_client, machinetype, ps))

    # we stop the trace
    reader.shutdown()

    # we kill dlt-daemon
    [wasrunning, process_processname] = terminate_process('dlt', kill, ssh_client, machinetype, ps)

    time.sleep(2)

    bufferrunning.append(running_would_be_a_mistake(qtLog, 'dlt', killSigKill, ssh_client, machinetype, ps))


    #get latest messages from the machine
    last_exm_messages=reader.get_list(consume=True)
    messages_exm_run.extend(last_exm_messages)

    all_logs = []
    for message in messages_exm_run:
        LOGGER.info(message.payload.get_payload_as_string())
        all_logs.append(message.payload.get_payload_as_string())
        qtLog.write(f"{message.payload.get_payload_as_string()}\n")

    if (logsToBeChecked != []):
        LOGGER.info('****** Checking logs against check.log file ******')
        check_logs(all_logs, logsToBeChecked, qtLog)

    qtLog.close()
    LOGGER.info(f"Run ended and log file created for {qt_name}")

    LOGGER.info("Fetching stdout for %s from target.", qt_name)

    qtLog_cout = open(f"{local_VRTE_BT_reports_dir}/{qt_name}_cout.log", "w+")
    _, stdout, _ = ssh_client.exec_command_non_blocking("cat /tmp/exm-stdout")

    for log in stdout:
        qtLog_cout.write(f"{log}\n")
        LOGGER.info(log)

    qtLog_cout.close()


    FsLocal.copy(
        f"{local_VRTE_BT_reports_dir}/{qt_name}.log", f"{basic_config.bt_reports_dir}"
    )
    test = f"{basic_config.bt_reports_dir}/{qt_name}.log"
    test_result = check_log(qt_name, test, local_VRTE_BT_reports_dir)

    if (True in bufferrunning):
        wasrunning = True
    else:
        wasrunning = False
    assert wasrunning is False
    assert test_result



def check_log(qt_name, test, local_VRTE_BT_reports_dir):
    LOGGER.info("Checking test result: %s", qt_name)
    appended_test_name = False
    test_result_found = False
    test_cases = []
    test_success = 1
    cnt = 1
    successful_shutdown = False
    with open(test, "r") as fp:
        lines = fp.readlines()
        for row in lines:
            # Successful state transition request to /FunctionGroups/MachineFG/Shutdown
            if (
                row
                == "Unregistered ApID 'EXM'\n"
            ):
                successful_shutdown = True
            if "TEST_RESULT" in row:
                start = time.time()
                test_case_name = "[" + str(cnt) + "] " + row.split(":")[0]
                cnt += 1
                end = time.time()
                test_case_time = end - start

                row_splitted = row.split("-->")
                if len(row_splitted) > 1:
                    test_case_stdout = row_splitted[1].replace("\n", "")
                else:
                    test_case_stdout = row_splitted[0]

                if "FAIL" in row:
                    LOGGER.info(row)
                    test_case = TestCase(
                    name=test_case_name,
                    classname=qt_name,
                    elapsed_sec=test_case_time,
                    timestamp=datetime.now(),
                    stdout="TEST_RESULT=FAILED: "+test_case_stdout
                )
                    test_case.add_skipped_info("Test skipped because: "+xfailreason.get(qt_name))
                    test_success = test_success * 0

                    if appended_test_name == False:
                        LOGGER.info("Failed test cases found for test:" + qt_name)
                        f = open(f"{local_VRTE_BT_reports_dir}/test_errors.log", "a")
                        f.write(
                            "\nTest " + qt_name + " failed with the following errors:\n"
                        )
                        f.close()
                        test_result_found = True
                        appended_test_name = True
                    f = open(f"{local_VRTE_BT_reports_dir}/test_errors.log", "a")
                    f.write(row)
                    f.close()
                if "PASS" in row:
                    test_case = TestCase(
                    name=test_case_name,
                    classname=qt_name,
                    elapsed_sec=test_case_time,
                    timestamp=datetime.now(),
                    stdout="TEST_RESULT=PASS: "+test_case_stdout
                    )
                    test_success = test_success * 1
                    test_result_found = True

                test_cases.append(test_case)
    if successful_shutdown == False and "mp" not in qt_name:
        LOGGER.warning(
            f'"Successful state transition request to /FunctionGroups/MachineFG/Shutdown" was not found in {qt_name}'
        )
    if test_result_found == False:
        test_success = test_success * 0
        f = open(f"{local_VRTE_BT_reports_dir}/test_errors.log", "a")
        f.write("\nTest " + qt_name + " doesn't have any PASS/FAIL results\n")
        f.close()

    ts = TestSuite(qt_name, test_cases)
    suite = TestSuite.to_xml_string([ts])
    f = open(f"{local_VRTE_BT_reports_dir}/{qt_name}_report.xml", "a")
    f.write(suite)
    f.close()

    return (test_success)
