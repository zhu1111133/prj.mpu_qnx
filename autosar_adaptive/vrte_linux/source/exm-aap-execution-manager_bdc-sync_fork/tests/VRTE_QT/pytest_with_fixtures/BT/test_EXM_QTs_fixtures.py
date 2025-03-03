import logging
import pytatoo
import time
import glob
import os
import paramiko
import scp as SCP
from pytatoo.util import Util
from pytatoo.fs.fs_local import FsLocal
from junit_xml import TestSuite, TestCase
import time
from datetime import datetime
from pytatoo.dlt import DltMessage, DltReader
import pytest


testlist_mp = ["080001_ExM_exec_client_header_mp_QT",
            "080002_ExM_Mgmt_error_codes_mp_QT",
            "080003_ExM_state_client_header_mp_QT",
            "080005_ExM_function_group_header_mp_QT",
            "080006_ExM_function_group_state_header_mp_QT",
            "080007_ExM_execution_error_event_header_mp_QT",
            "080008_ExM_exec_error_domain_header_mp_QT",
            "080009_ExM_state_client_header_mp_QT",
            "090003_ExM_IProcStateCl_mp_QT",
            "090004_ExM_IProcDataBaseCl_mp_QT",
            "090005_ExM_POSIXStruct_mp_QT"]


testlist = ['070020_ExM_execution_states_QT',
            '070021_ExM_exec_states_QT',
            "070030_ExM_process_states_QT",
            "070031_ExM_process_state_transitions_behavior_QT",
            "070032_ExM_termination_timeout_QT",
            '070033_ExM_process_startup_timeout_QT',
            "070034_ExM_process_startup_timeout_restart_QT",
            "070040_ExM_env_var_QT",
            "070061_ExM_state_management_unexpected_termination_QT",
            "070062_ExM_state_management_machinefg_off_QT",
            '070064_ExM_stm_SWS_EM_02314_QT',
            "070065_ExM_machine_configuration_QT",
            "070066_ExM_startup_machine_state_QT",
            "070067_ExM_startup_machine_state_error_QT",
            "070070_ExM_process_argument_QT",
            "070080_ExM_scheduling_policy_QT",
            "070082_ExM_maximum_system_memory_usage_QT",
            "070083_ExM_maximum_heap_QT",
            "070084_ExM_cpu_memory_usage_QT",
            "071001_ExM_process_dependency_error_QT",
            "071002_ExM_startup_terminating_sequence_QT",
            '080004_ExM_ch8_error_codes_QT',
            "080010_ExM_GetInitialMachineState_kGeneralError_QT",
            "080011_ExM_GetInitialMachineState_kCancelled_QT",
            "080012_ExM_error_handling_QT",
            "090002_ExM_PHM_API_overflow_QT",
            # '090006_ExM_CleanProcessDatabase_QT',
            '090010_ExM_executable_path_configuration_QT',
            '090020_ExM_internal_logging_QT'
            ]

xfaillist = ['070010_ExM_process_restrictions_QT',
             '070050_ExM_limits_control_QT',
             '070060_ExM_state_management_more_than_one_fg_QT',
             '070063_ExM_stateclient_usage_restriction_QT',
             '070081_ExM_scheduling_priority_QT',
             '080013_ExM_GetInitialMachineState_kFailed_QT',
             "090001_ExM_PHM_API_QT"]

@pytest.fixture(scope="module", autouse=True)
def run_around_tests(machine_client_fs1, get_ssh, basic_config):
    # Code that will run before your test, for example:
    logger = logging.getLogger()
    logger.setLevel(logging.INFO)

    root_dir = basic_config.root_dir
    bt_dir = root_dir / "_bt"
    local_bt_reports_dir = bt_dir / "BTReports"
    FsLocal.create_directory(local_bt_reports_dir)

    ssh: paramiko.SSHClient = get_ssh
    scp = SCP.SCPClient(ssh.get_transport())

    global machine
    machine = machine_client_fs1

    # execute startup_test.sh
    machine.execute("/opt/vrte/tests/VRTE_QT/startup_test.sh")

    # A test function will be run at this point
    yield
    # Code that will run after your test, for example:
    logger.info("Finalizing all QTs")



@pytest.mark.parametrize('test_name', testlist_mp)
def test_run_mp(test_name, run_around_tests, basic_config):
    """
    Run all QTs and generate log files
    """

    logger = logging.getLogger()
    logger.setLevel(logging.INFO)

    root_dir = basic_config.root_dir
    bt_dir = root_dir / "_bt"
    local_bt_reports_dir = bt_dir / "BTReports"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    # start an mp QT on the QEMU image
    stdout, _, _ = machine.execute(
        f"QT={qt_name} /opt/vrte/tests/VRTE_QT/test_mp_QT.sh"
    )
    qtLog = open(f"{local_bt_reports_dir}/{qt_name}.log", "w+")
    qtLog.writelines(result + "\n" for result in stdout)
    qtLog.close()
    for line in stdout:
        logger.info(line)
    logger.info(f"Run ended and log file created for {qt_name}")
    FsLocal.copy(
        f"{local_bt_reports_dir}/{qt_name}.log", f"{basic_config.bt_reports_dir}"
    )
    test = f"{basic_config.bt_reports_dir}/{qt_name}.log"
    test_result = check_log(qt_name, test, logger, local_bt_reports_dir)
    assert test_result




@pytest.mark.parametrize('test_name', testlist)
def test_run(test_name, run_around_tests, basic_config):
    """
    Run all QTs and generate log files
    """

    logger = logging.getLogger()
    logger.setLevel(logging.INFO)

    root_dir = basic_config.root_dir
    bt_dir = root_dir / "_bt"
    local_bt_reports_dir = bt_dir / "BTReports"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    # save command for listing processes on system
    stdout, _, _ = machine.execute("uname")
    if "Linux" in stdout:
        ps = "ps"
        # on Linux the last 2 lines outputed by ps command are the "ps | grep" and "grep"
        # when we are checking for running processes we ignore the last 2 lines generated by the combination "ps | grep"
        slicing = -2
        # on Linux we use kill to kill a process
        kill = "kill"
    else:
        ps = "pidin"
        # on QNX "pidin | grep" only outputs what we need so in this case slicing is not necessary
        slicing = None
        # on QNX we use slay to kill a process
        kill = "slay"

    logger.info(f"Starting: {qt_name}")
    if os.path.isdir(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/ExMConfig"):
        logger.info(
            f"Custom ExMConfig found for {qt_name} (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/tests/VRTE_QT/${qt_name}/ExMConfig)"
        )
    else:
        logger.info(
            f"Custom ExMConfig not found for {qt_name} (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/empty_config)"
        )

    # start a QT on the QEMU image
    machine.execute(
        f"QT={qt_name} /opt/vrte/tests/VRTE_QT/test_daemon_QT.sh"
    )

    # logs that needed to be checked
    logsToBeChecked = []

    # if a QT has a check.log file, we append it's content to the logsToBeChecked list
    if os.path.isfile(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/check.log"):
        logs = open(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/check.log", "r")
        while True:
            log = logs.readline()
            req = logs.readline()
            if log != "":
                logsToBeChecked.append((req[:-1], log[:-1]))
            else:
                break

    # create log file for qt
    logger.info("Create log file %s", f"_bt/QTReports/{qt_name}.log")
    qtLog = open(f"{local_bt_reports_dir}/{qt_name}.log", "w+")

    # # init DltReceive and start trace
    dlt: pytatoo.DltReceive = pytatoo.DltReceive(
        hostname="127.0.0.1", port=3490, timeout=10
    )
    time.sleep(3)
    dlt.start_trace()

    # we wait until dlt enters in timeout
    # dlt will enter in the timeout after it didn't receive any new payload after a certain amount of time(in our case 30 sec)
    while dlt.is_timed_out() == False:
        time.sleep(1)

    # go through the dlt received messages
    for payload in dlt.get_messages():
        # display in console and write in the QT log file the log
        # logger.info(payload.get_payload_as_string())
        qtLog.write(f"{payload.get_payload_as_string()}\n")

        # check if this is a log that needs to be found
        for logToBeChecked in logsToBeChecked:
            # check for normal logs
            if logToBeChecked[1] in payload.get_payload_as_string():
                logger.info(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                qtLog.write(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                logsToBeChecked.remove(logToBeChecked)
                break

            # special case for logs cointaining the state of a process
            elif (
                logToBeChecked[1].split(" ")[1] == "RUNNING"
                or logToBeChecked[1].split(" ")[1] == "IDLE"
                or logToBeChecked[1].split(" ")[1] == "TERMINATING"
                or logToBeChecked[1].split(" ")[1] == "TERMINATED"
                or logToBeChecked[1].split(" ")[1] == "STARTING"
                or logToBeChecked[1].split(" ")[1] == "INITIALIZING"
            ):
                if (
                    logToBeChecked[1].split(" ")[0]
                    in payload.get_payload_as_string()
                    and logToBeChecked[1].split(" ")[1]
                    in payload.get_payload_as_string()
                ):
                    logger.info(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{payload.get_payload_as_string()}" found!\n'
                    )
                    qtLog.write(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{payload.get_payload_as_string()}" found!\n'
                    )
                    logsToBeChecked.remove(logToBeChecked)
                    break

    # the remaining logs are written in the QT log with TEST_RESULT=FAILED because they were not found
    for logLeft in logsToBeChecked:
        logger.error(
            f'testing requirement {logLeft[0]} : TEST_RESULT=FAILED --> Log "{logLeft[1]}" not found!\n'
        )
        qtLog.write(
            f'testing requirement {logLeft[0]} : TEST_RESULT=FAILED --> Log "{logLeft[1]}" not found!\n'
        )

    # we stop the trace
    dlt.stop_trace()

    # we kill exm-daemon and dlt-daemon and also remove their tmp pid
    machine.execute("kill $(cat /tmp/exmpid) && rm /tmp/exmpid")
    time.sleep(2)
    machine.execute("kill $(cat /tmp/dltpid) && rm /tmp/dltpid")
    time.sleep(2)


    # we check if on QEMU image there is still any process_(process_A, process_B, etc.) running
    runningProcesses, _, _ = machine.execute(f'{ps} | grep "process_"')

    # if processes are still running we kill them and we write a TEST_RESULT=FAILED for each of them
    # on QNX we expect to see multiple TEST_RESULT=FAILED for one process found
    for process in runningProcesses[:slicing]:
        logger.error(
            f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n"
        )
        qtLog.write(
            f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n"
        )
        logger.info(process)
        machine.execute(f"{kill} {process.split()[0]}")

    # we check if on QEMU image stm_daemon_mock is still running
    runningSTM, _, _ = machine.execute(f'{ps} | grep "stm_daemon_mock"')

    # if stm_daemon_still runs we kill it and we write a TEST_RESULT=FAILED for it
    for stm in runningSTM[:slicing]:
        logger.error(
            f"testing requirement : TEST_RESULT=FAILED--> Process {stm} still runs \n"
        )
        qtLog.write(
            f"testing requirement : TEST_RESULT=FAILED--> Process {stm} still runs \n"
        )
        logger.info(stm)
        machine.execute(f"{kill} {stm.split()[0]}")

    qtLog.close()
    logger.info(f"Run ended and log file created for {qt_name}")

    # while dlt.is_timed_out() == False:
    #     time.sleep(1)


    logger.info("Listing BT")
    machine.execute("ls -aR /opt/vrte > /opt/vrte/list.txt")
    logger.info("Fetching result %s from target.", qt_name)

    FsLocal.copy(
        f"{local_bt_reports_dir}/{qt_name}.log", f"{basic_config.bt_reports_dir}"
    )
    test = f"{basic_config.bt_reports_dir}/{qt_name}.log"
    test_result = check_log(qt_name, test, logger, local_bt_reports_dir)
    assert test_result



def check_log(qt_name, test, logger, local_bt_reports_dir):
    logger.info("Checking test result: %s", qt_name)
    appended_test_name = False
    test_result_found = False
    test_cases = []
    cnt = 1
    successful_shutdown = False
    with open(test, "r") as fp:
        lines = fp.readlines()
        for row in lines:
            if (
                row
                == "Successful state transition request to Function Group State MachineFG::Shutdown\n"
            ):
                successful_shutdown = True
            if "TEST_RESULT" in row:
                start = time.time()
                test_case_name = "[" + str(cnt) + "] " + row.split(":")[0]
                cnt += 1
                end = time.time()
                test_case_time = end - start
                test_case = TestCase(
                    test_case_name,
                    qt_name,
                    test_case_time,
                    timestamp=datetime.now(),
                )

                if "FAIL" in row:
                    test_case_error = row.split("-->")[1].replace("\n", "")
                    test_case.add_failure_info(test_case_error)
                    test_cases.append(test_case)

                    if appended_test_name == False:
                        logger.info("Failed test cases found for test:" + qt_name)
                        f = open(f"{local_bt_reports_dir}/test_errors.log", "a")
                        f.write(
                            "\nTest " + qt_name + " failed with the following errors:\n"
                        )
                        f.close()
                        test_result_found = True
                        appended_test_name = True
                    f = open(f"{local_bt_reports_dir}/test_errors.log", "a")
                    f.write(row)
                    f.close()
                if "PASS" in row:
                    test_cases.append(test_case)

                    test_result_found = True
    if successful_shutdown == False and "mp" not in qt_name:
        logger.warning(
            f'"Successful state transition request to Function Group State MachineFG::Shutdown" was not found in {qt_name}'
        )
    if test_result_found == False:
        f = open(f"{local_bt_reports_dir}/test_errors.log", "a")
        f.write("\nTest " + qt_name + " doesn't have any PASS/FAIL results\n")
        f.close()

    ts = TestSuite(qt_name, test_cases)
    suite = TestSuite.to_xml_string([ts])
    f = open(f"{local_bt_reports_dir}/{qt_name}_report.xml", "a")
    f.write(suite)
    f.close()

    return (test_result_found)



@pytest.mark.xfail
@pytest.mark.parametrize('test_name', xfaillist)
def test_run_xfail(test_name, run_around_tests, basic_config):
    """
    Run all QTs and generate log files
    """

    logger = logging.getLogger()
    logger.setLevel(logging.INFO)

    root_dir = basic_config.root_dir
    bt_dir = root_dir / "_bt"
    local_bt_reports_dir = bt_dir / "BTReports"

    # run all daemon QTs
    qt_name = os.path.basename(test_name)

    # save command for listing processes on system
    stdout, _, _ = machine.execute("uname")
    if "Linux" in stdout:
        ps = "ps"
        # on Linux the last 2 lines outputed by ps command are the "ps | grep" and "grep"
        # when we are checking for running processes we ignore the last 2 lines generated by the combination "ps | grep"
        slicing = -2
        # on Linux we use kill to kill a process
        kill = "kill"
    else:
        ps = "pidin"
        # on QNX "pidin | grep" only outputs what we need so in this case slicing is not necessary
        slicing = None
        # on QNX we use slay to kill a process
        kill = "slay"

    logger.info(f"Starting: {qt_name}")
    if os.path.isdir(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/ExMConfig"):
        logger.info(
            f"Custom ExMConfig found for {qt_name} (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/tests/VRTE_QT/${qt_name}/ExMConfig)"
        )
    else:
        logger.info(
            f"Custom ExMConfig not found for {qt_name} (LD_LIBRARY_PATH=/lib:/opt/vrte/lib:/usr/lib:/proc/boot:/opt/vrte/exm-aap-execution-manager/lib/empty_config)"
        )

    # start a QT on the QEMU image
    machine.execute(
        f"QT={qt_name} /opt/vrte/tests/VRTE_QT/test_daemon_QT.sh"
    )

    # logs that needed to be checked
    logsToBeChecked = []

    # if a QT has a check.log file, we append it's content to the logsToBeChecked list
    if os.path.isfile(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/check.log"):
        logs = open(f"_bt_fs_extra/tests/VRTE_QT/{qt_name}/check.log", "r")
        while True:
            log = logs.readline()
            req = logs.readline()
            if log != "":
                logsToBeChecked.append((req[:-1], log[:-1]))
            else:
                break

    # create log file for qt
    logger.info("Create log file %s", f"_bt/QTReports/{qt_name}.log")
    qtLog = open(f"{local_bt_reports_dir}/{qt_name}.log", "w+")

    # # init DltReceive and start trace
    dlt: pytatoo.DltReceive = pytatoo.DltReceive(
        hostname="127.0.0.1", port=3490, timeout=5
    )
    time.sleep(3)
    dlt.start_trace()

    # we wait until dlt enters in timeout
    # dlt will enter in the timeout after it didn't receive any new payload after a certain amount of time(in our case 30 sec)
    # SoftTimeout
    softtimeout = 0
    while dlt.is_timed_out() == False and softtimeout < 20:
        time.sleep(1)
        softtimeout += 1

    # go through the dlt received messages
    for payload in dlt.get_messages():
        # display in console and write in the QT log file the log
        # logger.info(payload.get_payload_as_string())
        qtLog.write(f"{payload.get_payload_as_string()}\n")

        # check if this is a log that needs to be found
        for logToBeChecked in logsToBeChecked:
            # check for normal logs
            if logToBeChecked[1] in payload.get_payload_as_string():
                logger.info(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                qtLog.write(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                logsToBeChecked.remove(logToBeChecked)
                break

            # special case for logs cointaining the state of a process
            elif (
                logToBeChecked[1].split(" ")[1] == "RUNNING"
                or logToBeChecked[1].split(" ")[1] == "IDLE"
                or logToBeChecked[1].split(" ")[1] == "TERMINATING"
                or logToBeChecked[1].split(" ")[1] == "TERMINATED"
                or logToBeChecked[1].split(" ")[1] == "STARTING"
                or logToBeChecked[1].split(" ")[1] == "INITIALIZING"
            ):
                if (
                    logToBeChecked[1].split(" ")[0]
                    in payload.get_payload_as_string()
                    and logToBeChecked[1].split(" ")[1]
                    in payload.get_payload_as_string()
                ):
                    logger.info(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{payload.get_payload_as_string()}" found!\n'
                    )
                    qtLog.write(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{payload.get_payload_as_string()}" found!\n'
                    )
                    logsToBeChecked.remove(logToBeChecked)
                    break


    # the remaining logs are written in the QT log with TEST_RESULT=FAILED because they were not found
    for logLeft in logsToBeChecked:
        logger.error(
            f'testing requirement {logLeft[0]} : TEST_RESULT=FAILED --> Log "{logLeft[1]}" not found!\n'
        )
        qtLog.write(
            f'testing requirement {logLeft[0]} : TEST_RESULT=FAILED --> Log "{logLeft[1]}" not found!\n'
        )

    # we stop the trace
    dlt.stop_trace()

    # we kill exm-daemon and dlt-daemon and also remove their tmp pid
    machine.execute("kill $(cat /tmp/exmpid) && rm /tmp/exmpid")
    time.sleep(2)
    machine.execute("kill $(cat /tmp/dltpid) && rm /tmp/dltpid")
    time.sleep(2)


    # we check if on QEMU image there is still any process_(process_A, process_B, etc.) running
    runningProcesses, _, _ = machine.execute(f'{ps} | grep "process_"')

    # if processes are still running we kill them and we write a TEST_RESULT=FAILED for each of them
    # on QNX we expect to see multiple TEST_RESULT=FAILED for one process found
    for process in runningProcesses[:slicing]:
        logger.error(
            f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n"
        )
        qtLog.write(
            f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n"
        )
        logger.info(process)
        machine.execute(f"{kill} {process.split()[0]}")

    # we check if on QEMU image stm_daemon_mock is still running
    runningSTM, _, _ = machine.execute(f'{ps} | grep "stm_daemon_mock"')

    # if stm_daemon_still runs we kill it and we write a TEST_RESULT=FAILED for it
    for stm in runningSTM[:slicing]:
        logger.error(
            f"testing requirement : TEST_RESULT=FAILED--> Process {stm} still runs \n"
        )
        qtLog.write(
            f"testing requirement : TEST_RESULT=FAILED--> Process {stm} still runs \n"
        )
        logger.info(stm)
        machine.execute(f"{kill} {stm.split()[0]}")

    qtLog.close()
    logger.info(f"Run ended and log file created for {qt_name}")

    # while dlt.is_timed_out() == False:
    #     time.sleep(1)


    logger.info("Listing BT")
    machine.execute("ls -aR /opt/vrte > /opt/vrte/list.txt")
    logger.info("Fetching result %s from target.", qt_name)

    FsLocal.copy(
        f"{local_bt_reports_dir}/{qt_name}.log", f"{basic_config.bt_reports_dir}"
    )
    test = f"{basic_config.bt_reports_dir}/{qt_name}.log"
    test_result = check_log(qt_name, test, logger, local_bt_reports_dir)
    assert test_result
