import pytatoo
import typing
import time
import logging
from pytatoo import SshClient
import re
TIMEOUTSTOPPROCCESS = 15

def remove_numbers(s):
    return re.sub(r'\d', '', s)

def compare_strings_ignoring_numbers(str1, str2):
    str1_without_numbers = remove_numbers(str1)
    str2_without_numbers = remove_numbers(str2)
    return str1_without_numbers == str2_without_numbers

def check_for_overseer_logs(dlt_logs, overseerLogs, sshClient: SshClient):
    logger = logging.getLogger()
    logger.info(f"Checking for Overseer logs")
    log_found = False  
    for log in overseerLogs:
        if "state RUNNING in" in log:
            for dlt_log in dlt_logs:
                if compare_strings_ignoring_numbers(log, dlt_log.payload.get_payload_as_string()) :
                    logger.info(f"{log} found!")
                    _, stdout, stderr=sshClient.exec_command_blocking(f"LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/usr/lib /opt/vrte/tests/VRTE_BT/log_sender \"{log}\"")
                    logger.info(f"stdout of log_sender: {stdout}")
                    logger.info(f"stderr of log_sender: {stderr}")
                    log_found=True
                    break
        else:    
            for dlt_log in dlt_logs:
                if log in dlt_log.payload.get_payload_as_string() :
                    logger.info(f"{log} found!")
                    _, stdout, stderr=sshClient.exec_command_blocking(f"LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib:/opt/vrte/usr/lib /opt/vrte/tests/VRTE_BT/log_sender \"{log}\"")
                    logger.info(f"stdout of log_sender: {stdout}")
                    logger.info(f"stderr of log_sender: {stderr}")
                    log_found=True
                    break
        if log_found == True:
            overseerLogs.remove(log)
            break        

def wait_for_matches(dlt : pytatoo.dlt.DltReader, find_matches: typing.List[str], sshClient: SshClient, overseerLogs: typing.List[str], overseerChecks=False, amount = 1, timeoutInSeconds=15, stepInSeconds=0.5, log=False):
    """
    Continuously checks DLT messages for given matches until either the match is found or a timeout occurs
    Precondition:
        dlt is currently tracing so that new log messages are continuously received.
        Call dlt.stop_trace() only afterwards.
    """
    logger = logging.getLogger()
    start = time.time()
    elapsed = 0
    messages = []
    new=False
    while elapsed < timeoutInSeconds:
        new_messages = dlt.get_list(consume=True)
        if len(new_messages)>0:
            new=True
            messages.extend(new_messages)
            if overseerChecks == True:
                check_for_overseer_logs(dlt_logs=new_messages, overseerLogs=overseerLogs, sshClient=sshClient)
            # Single match required
            if amount == 1:
                if check_dlt_messages(new_messages,find_matches,log):
                    return (True, messages, new)
            # Multiple matches required
            else:
                found, times = check_dlt_messages_timestamps(new_messages,find_matches,log)
                if found and len(times) == amount:
                    return (True, messages, new)

        time.sleep(stepInSeconds)
        elapsed = time.time() - start

    # Timeout exceeded and no match found
    return (False, messages, new)


def check_dlt_messages(messages: typing.List[pytatoo.dlt.DltMessage], find_matches: typing.List[str], log=False) -> bool:
    """
    Check content of DLT messages. This function returns boolean state for matched strings.
    """
    logger = logging.getLogger()
    match_found = False

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if all(x in payload for x in find_matches):
            logger.info("Matching message found for : '%s'", "', '".join(find_matches))
            logger.info(payload)
            match_found = True

    if match_found is False:
        logger.info("NO matching message found for : '%s'", "', '".join(find_matches))

    return match_found


def check_dlt_messages_timestamps(messages: typing.List[pytatoo.dlt.DltMessage], find_matches: typing.List[str], \
    log=False) -> typing.Tuple[bool, typing.List[float]]:
    """
    Check content of DLT messages. This function returns boolean state and timestamp list for matched strings.
    """
    logger = logging.getLogger()
    match_found = False

    if log is True:
        logger.info("Received messages:")
        for message in messages:
            logger.info(message.payload.get_payload_as_string())
        logger.info("Received messages - END")

    timestamp = []

    for message in messages:
        payload = message.payload.get_payload_as_string()
        if all(x in payload for x in find_matches):
            logger.info("Matching message found for : '%s'", "', '".join(find_matches))
            timestamp.append(message.header.timestamp)
            logger.info("Timestamp = {:.6f}: ".format(message.header.timestamp))
            logger.info(payload)
            match_found = True

    if match_found is False:
        logger.info("NO matching message found for : '%s'", "', '".join(find_matches))

    return match_found, timestamp



def check_variant_to_kill(stdout):
    """
    Returns OS specific commands for killing the processes
    """

    if "Linux" in stdout:
        ps = "ps"
        # on Linux the last line outputted by ps command is the "grep" command
        # when we are checking for running processes we ignore the last line generated
        # When this script was originally written, there were TWO lines (one for "ps" and one for "grep"), so it is
        # unclear when/why this changed to just one (maybe with the migration to the new framework in 2a62e165c3d0f213e099eca948025f8286eee45e?).
        slicing = -1
        # on Linux we use kill to kill a process
        kill = "kill"
        killSIGKILL = 'kill -9'
    else:
        ps = "pidin"
        # on QNX "pidin | grep" only outputs what we need so in this case slicing is not necessary
        slicing = None
        # on QNX we use slay to kill a process
        kill = "slay"
        killSIGKILL = 'slay -9'

    return ([ps, slicing, kill, killSIGKILL])


def parse_grep(stdinput, processname, machine):
    """
    Parses the grep output and return info for specific processes
    """

    logger = logging.getLogger()

    if (machine == 'Linux'):
        pid_column = 0
        process_column = 4
    else:
        pid_column = 0
        process_column = 2

    pid = []
    processname_result = []
    grepresult = []

    for lines in stdinput.readlines():
        grepresult.append(lines)
        if (processname in grepresult[-1] and not ('grep' in grepresult[-1])):
            logger.info(f"Found process: {grepresult[-1]}")
            details = grepresult[-1].strip()
            details = details.split()
            pid.append(details[pid_column])
            processname_result.append(details[process_column])

    return ([pid, processname_result])


def check_running_processes(ps, process_to_kill, machinetype, ssh_client):
    """
    Check the ps/pidin output
    """

    logger = logging.getLogger()

    runningProcesses, stdoutrunningprocess, _ = ssh_client.exec_command_non_blocking(f"{ps}")
    [processpid, process_processname] = parse_grep(stdoutrunningprocess, process_to_kill, machinetype)

    return ([processpid, process_processname])


def terminate_process(process_to_kill, kill, ssh_client, machinetype, ps):
    """
    Terminates specified processes
    """

    logger = logging.getLogger()

    [processpid, process_processname] = check_running_processes(ps, process_to_kill, machinetype, ssh_client)

    if (process_processname != []):
        wasrunning = True
    else:
        wasrunning = False

    # if processes are still running we kill them and we write a TEST_RESULT=FAILED for each of them
    # on QNX we expect to see multiple TEST_RESULT=FAILED for one process found
    for idx, process in enumerate(process_processname):
        logger.info("Terminating following process: %s with following Id: %s", process, processpid[idx])
        stdin, stdoutexm, _ = ssh_client.exec_command_non_blocking(f"{kill} {processpid[idx]}")    

    return ([wasrunning, process_processname])


def running_would_be_a_mistake(qtLog, process_to_kill, kill, ssh_client, machinetype, ps):
    logger = logging.getLogger()

    waiting_for_shutdown = 0
    wasrunning = True

    # Acts as a timeout before killing processes that should be stopped
    while (wasrunning is True and waiting_for_shutdown <= TIMEOUTSTOPPROCCESS):
        [processpid, process_processname] = check_running_processes(ps, process_to_kill, machinetype, ssh_client)

        if (process_processname != []):
            wasrunning = True
            logger.info(f"Process(es): {process_processname} still running - Attempt #: {waiting_for_shutdown} / {TIMEOUTSTOPPROCCESS}")
        else:
            wasrunning = False
        waiting_for_shutdown += 1
        time.sleep(1)

    [wasrunning, process_processname] = terminate_process(process_to_kill, kill, ssh_client, machinetype, ps)
    
    if (wasrunning == True):
        for process in process_processname:
            logger.error(f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n")
            qtLog.write(f"testing requirement : TEST_RESULT=FAILED--> Process {process} still runs \n")
    return (wasrunning)


def check_logs(messages_exm_run, logsToBeChecked, qtLog):

    logger = logging.getLogger()

    # go through the dlt received messages
    for log in messages_exm_run:
        # display in console and write in the QT log file the log
        # LOGGER.info(log)

        # check if this is a log that needs to be found
        for logToBeChecked in logsToBeChecked:
            # check for normal logs
            if logToBeChecked[1] in log:
                logger.info(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                qtLog.write(
                    f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{logToBeChecked[1]}" found!\n'
                )
                logsToBeChecked.remove(logToBeChecked)
                break

            # special case for logs containing the state of a process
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
                    in log
                    and logToBeChecked[1].split(" ")[1]
                    in log
                ):
                    logger.info(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{log}" found!\n'
                    )
                    qtLog.write(
                        f'testing requirement {logToBeChecked[0]} : TEST_RESULT=PASS--> Log "{log}" found!\n'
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

def assume_test_stopped(dlt_logs, ssh_client, ps, machinetype):
    requestToShutdownFound=False
    for log in dlt_logs:
            if "State transition request to /FunctionGroups/MachineFG/Shutdown" in log.payload.get_payload_as_string():
                requestToShutdownFound=True
    
    _, stdout, _ = ssh_client.exec_command_non_blocking(f"{ps}")
    [processPID, _] = parse_grep(stdout, 'process', machinetype)
    [stmPID, _] = parse_grep(stdout, 'stm_daemon_mock', machinetype)
    [overseerPID, _] = parse_grep(stdout, 'overseer', machinetype)
    if processPID==[] and stmPID == [] and overseerPID==[] and requestToShutdownFound==True:
        return True
    else:
        return False




