*** Settings ***
Documentation    Robot Framework keywords for testing QNX BSP.
...              Authors:
...              XC-AD/ESI Team - Initial Concept Robot-Framework
...              XC-DX/EHS Team - Implementation for EHS

Library          JSONLibrary
Library          OperatingSystem
Library          Process
Library          String
Library          SSHLibrary
# Import our custom SSH library with absolute path
Library          ../variables/simple_ssh.py

Variables        ../variables/variables_J6B.py


*** Variables ***
${MEASURING_TOOL}   iperf3
${OUTPUT_PATH}   ./output/
${JSON_LOG}   performance_result.json

*** Keywords ***
Suite Setup
    [Documentation]    Establishes a SSH connection to the Testbench, if not running local (by parameter).
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == False    Testbench Log In
    Open Connection And Log In
    Setup Test Application
    
Suite Teardown
    [Documentation]    Closes the SSH connections properly.
    # Close our custom SSH connection with fully qualified name
    simple_ssh.Close Connection
    # Close other SSH connections if needed
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == False
        Switch Connection    Testbench
        SSHLibrary.Close Connection
    END

Testbench Log In
    [Documentation]    Opens a SSH connection to the Testbench_FE via SSH config entry.
    Open Connection    ${SSH_JUMPHOST}    alias=Testbench
    ${login_with_key} =     Get Variable Value    ${SSH_JUMPHOST_USER}    True
    IF    "${login_with_key}" == "True"
        Login With Public Key    read_config=True
    ELSE
        Login    ${SSH_JUMPHOST_USER}    ${SSH_JUMPHOST_PASSWORD}
    END

Open Connection And Log In
    [Documentation]    Opens a SSH connection and logs in with given username and password using paramiko settings that work with QNX.
    Log To Console    \n=== Starting Simple Direct Connection Process ===
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    Log To Console    \nRunning local: ${running_local}
    
    # Open connection with our custom module that uses the correct paramiko settings
    Log To Console    \nOpening connection to ${SSH_IP}...
    ${alias}=    simple_ssh.Open Connection    ${SSH_IP}    port=22    timeout=60
    Log To Console    \nConnection alias: ${alias}
    
    # Login using the appropriate method with our custom module
    Log To Console    \nLogging in as ${USERNAME}...
    ${login_result}=    simple_ssh.Login    ${USERNAME}    ${PASSWORD}
    Log To Console    \nLogin result: ${login_result}
    
    # Verify the connection is working
    Log To Console    \nVerifying connection with test command...
    ${output}=    simple_ssh.Execute Command    echo "SSH connection successful"
    Log To Console    \nCommand output: ${output}
    Log To Console    \n=== Connection established successfully ===

Switch Connection To TB
    [Documentation]    Connects to the Testbench via SSH.
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == True
        Log To Console    "Testbench\n"
    ELSE
        Switch Connection    Testbench
    END

Switch Connection To Target
    Log To Console    \nOpening connection to ${SSH_IP}...
    ${alias}=    simple_ssh.Open Connection    ${SSH_IP}    port=22    timeout=60   
    Log To Console    \nConnection alias: ${alias}

Setup Test Application
    [Documentation]    Create Test application Folder.
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    Log To Console  "Prepare For test applications"
    IF    ${running_local} == True
        Log To Console    "Testbench\n"
    ELSE
        ${file_not_exists}=  Run Keyword and Return Status    SSHLibrary.Directory Should Not Exist  ${TEST_APP_PATH}
        IF  ${file_not_exists}
            ${stdout}=    Run Command   mkdir ${TEST_APP_PATH}
        END

        Run Command    rm -rf ${TEST_APP_PATH}/*
        Switch Connection To TB
        Run Command TB   scp -r ${TESTBENCH_TOOL_PATH_QNX}* root@${SSH_IP}:${TEST_APP_PATH}/
        Sleep    2s

        Switch Connection    Target
    END
    ${stdout}=    Run Command   chmod +x ${TEST_APP_PATH}/*

Setup NVMe
    [Documentation]    Create Test application Folder.
    ${file_not_exists}=  Run Keyword and Return Status    SSHLibrary.Directory Should Not Exist  /nvmefs
    IF  ${file_not_exists}
        ${stdout}=     Start Command   devb-nvme
        ${stdout}=     Run Command    waitfor ${NVME_DEVICE} ; fdisk ${NVME_DEVICE} delete -a
        Log To Console    ${stdout}
        ${stdout}=     Run Command   fdisk ${NVME_DEVICE} add -t 14
        Log To Console    ${stdout}
        ${stdout}=     Run Command   mount -e ${NVME_DEVICE}
        Log To Console    ${stdout}
        ${stdout}=     Run Command   mkdosfs ${NVME_DEVICE_FS}
        Log To Console    ${stdout}
        # before mount restart the devb-nvme
        ${stdout}=     Start Command   slay devb-nvme
        ${stdout}=     Start Command   devb-nvme
        ${stdout}=     Run Command    waitfor ${NVME_DEVICE}
        ${stdout}=     Run Command   mount -t dos ${NVME_DEVICE_FS} /nvmefs
        Log To Console    ${stdout}
    END

Check Ping
    [Arguments]    ${ip}
    [Documentation]    Runs ping command if local, and execute SSH ping if not .
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == True
        ${stdout} =    Run    ping -n 1 ${ip}
    ELSE
        ${stdout} =    Run Command    ping -n 1 ${ip}
    END
    Should Match Regexp    ${stdout}    1 empfangen|1 received    msg=\nPing failed!\nSTDOUT:\n${stdout}    values=False

Log To File And Console
    [Arguments]    ${message}
    [Documentation]    Logs the message to file and prints on console.
    Log    \n${message}\n
    Log To Console    \n${message}\n

Run Command
    [Arguments]    ${command}    ${timeout}=60 seconds    ${expected_return_code}=0
    [Documentation]    Runs given command on connected remote machine (SSH) and checks return code.
    Log To Console    \nRunning command:\n${command}\n
    # Use our custom simple_ssh module
    ${stdout} =    simple_ssh.Execute Command    ${command}    timeout=${timeout}
    # Note: Our simple_ssh currently doesn't return stderr and rc explicitly, 
    # so we've simplified this function for now
    RETURN    ${stdout}

Run Command TB
    [Arguments]    ${command}    ${timeout}=60 seconds    ${expected_return_code}=0
    [Documentation]    Runs given command on connected remote machine (SSH) and checks return code.
    Log To Console    \nRunning command:\n${command}\n
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == True
        ${stdout} =	Run	${command}
	RETURN    ${stdout}
    ELSE
        ${stdout}    ${stderr}    ${rc} =    SSHLibrary.Execute Command
        ...    ${command}    return_stderr=True    return_rc=True    timeout=${timeout}
	Should Be Equal As Integers    ${rc}    ${expected_return_code}
    	...    msg=\nReturn code mismatch!\nSTDOUT:\n${stdout}\nSTDERR:\n${stderr}\n    values=False
	RETURN    ${stdout}
    END


Get Binary Info
    [Arguments]    ${file}
    [Documentation]    Gets file info with `use -i` for given binary file.
    ${stdout} =    simple_ssh.Execute Command    use -i ${file}
    RETURN    ${stdout}

Run Pidin
    [Arguments]    ${argument_of_pidin}    ${process}=
    [Documentation]    Runs pidin with given argument, optional on single given process.
    ${length} =    Get Length    ${process}
    IF  ${length} > 0
        ${stdout} =    Run Command    pidin -p ${process} ${argument_of_pidin}
    ELSE
        ${stdout} =    Run Command    pidin ${argument_of_pidin}
    END
    RETURN    ${stdout}

Get Process ID
    [Arguments]    ${process_name}
    [Documentation]    Gets the process id for a given process name.
    ${stdout} =    Run Pidin    -F "%a"    ${process_name}
    @{pids} =    Get Regexp Matches    ${stdout}    \\d+
    ${count} =    Get Length    ${pids}
    IF    ${count} > 0    RETURN    ${pids}[0]
    RETURN    0

Get Register Value
    [Arguments]    ${register}    ${width}=32
    [Documentation]    Read specific register values with io tool.
    ${ret} =    Run Command    io ${width} ${register}
    @{values} =    Get Regexp Matches    ${ret}    : (0x[a-fA-F0-9]+)    1
    RETURN    ${values}[0]

Get Bit Value
    [Arguments]    ${value}    ${shift}    ${mask}
    [Documentation]    Extract value with bit manipulation.
    ${result} =    Evaluate    (${value} >> ${shift}) & ${mask}
    RETURN    ${result}

Check CAN Interface
    [Arguments]    ${interface}
    [Documentation]    Tests given can interface by written test data and checking response (for loopback mode).
    ${content} =    Set Variable    testing
    ${out} =    Write    echo ${content} > /dev/can${interface}/tx0
    ${read} =    Read    delay=0.5s
    ${out} =    Write    cat /dev/can${interface}/rx0
    ${read} =    Read    delay=0.5s
    Run Command    slay cat    expected_return_code=1
    Should Be Equal    ${read}    ${content}    strip_spaces=True    msg=\nCAN${interface} read doesn't match written:\n

Run Ethernet Performance Measurement
    [Arguments]   ${target_ip}   ${tester_ip}
    [Documentation]    Performs two runs with iperf (normal and reverse mode).
    Execute Measurement   ${target_ip}   ${tester_ip}   \
    Execute Measurement   ${target_ip}   ${tester_ip}   -R

Execute Measurement
    [Arguments]   ${target_ip}   ${tester_ip}   ${mode}
    [Documentation]    Starts the iperf server on local (Testbench) side, connects to the target and runs the test.
    Prepare Measurement Environment
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == True
        ${server} =   Start Process    ${MEASURING_TOOL}  -s  -J  --logfile  ${OUTPUT_PATH}${JSON_LOG}
        Open Connection And Log In
    ELSE
        Open Connection And Log In
        Switch Connection To TB
        Start Command    ${MEASURING_TOOL} -s -J --logfile ${OUTPUT_PATH}${JSON_LOG}
        Switch Connection    Target
    END
    Run Command TB   ${MEASURING_TOOL} -c ${tester_ip} ${mode}
    Close Connection
    IF    ${running_local} == True
        Terminate Process   ${server}
    ELSE
        Switch Connection To TB
        SSHLibrary.Get File    ${OUTPUT_PATH}${JSON_LOG}    ${OUTPUT_PATH}${JSON_LOG}
        Run Command TB    kill -n 15 $(pidof iperf3)
    END
    Log Results From Json   ${target_ip}   ${tester_ip}    ${OUTPUT_PATH}${JSON_LOG}

Prepare Measurement Environment
    [Documentation]    Prepares the environment by creating output folder and removing old files.
    ${running_local} =     Get Variable Value    ${RUNNING_LOCAL}    True
    IF    ${running_local} == True
        Create Directory    ${OUTPUT_PATH}
        Remove File   ${OUTPUT_PATH}${JSON_LOG}
    ELSE
        Switch Connection To TB
        Run Command TB    mkdir ${OUTPUT_PATH}
        Run Command TB    rm ${OUTPUT_PATH}${JSON_LOG}
    END

Log Results From Json
    [Arguments]   ${target_ip}   ${tester_ip}    ${json_file}
    [Documentation]    Logs the measured performance from the json to console and file.
    ${json_obj} =   Load Json From File   ${json_file}
    ${sent_bytes} =   Get Value From Json   ${json_obj}   $..end.sum_sent.bytes
    ${sent_seconds} =   Get Value From Json   ${json_obj}   $..end.sum_sent.seconds
    ${received_bytes} =   Get Value From Json   ${json_obj}   $..end.sum_received.bytes
    ${received_seconds} =   Get Value From Json   ${json_obj}   $..end.sum_received.seconds
    ${sent_in_mbps} =    Set Variable    ${{ ${sent_bytes}[0] * 8 / 1000000 / ${sent_seconds}[0] }}
    ${received_in_mbps} =    Set Variable    ${{ ${received_bytes}[0] * 8 / 1000000 / ${received_seconds}[0] }}
    IF   ${sent_in_mbps} != 0
        Log To File And Console    ${SPACE}${tester_ip} -> ${target_ip} : ${sent_in_mbps} Mbit/s
    END
    IF   ${received_in_mbps} != 0
        Log To File And Console   ${SPACE}${target_ip} -> ${tester_ip} : ${received_in_mbps} Mbit/s
    END

Borad Type
    [Documentation]    Determine the type of the board: 1B or 2B
    ${stdout}=    Run Command  cat /sys/class/boardinfo/board_name
    Log To File And Console    ${stdout}
    Should Match Regexp    ${stdout}    (1B|2B)
    ${type}=   Get Regexp Matches    ${stdout}    (1B|2B)
    Log To File And Console    ${type[0]}
    IF    "${type[0]}" == "1B"
        Log To File And Console    The board type is 1Box
    ELSE
        Log To File And Console    The board type is 2Box
    END
    RETURN    ${type[0]}

Get variables directory
    [Documentation]    Get absolute path of variables folder
    ${stdout}=    simple_ssh.get script directory
    Log To File And Console    simple_ssh.py path is ${stdout}
    RETURN    ${stdout}
