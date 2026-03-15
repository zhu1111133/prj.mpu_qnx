*** Settings ***
Documentation    QNX Tests (connection, basic system tests).
...              Authors:
...              XC-AD/ESI Team - Initial Concept Robot-Framework
...              XC-DX/ECD Team - Implementation for MPC4

Library          String
Library          Collections
Library          OperatingSystem
Resource         ../resources/keywords.resource

#Suite Setup      Suite Setup
Suite Teardown   simple_ssh.Close All Connections

*** Test Cases ***
Debug Suite Variables
    [Documentation]    Debug test to examine suite variables and environment
    Log To Console    \n=== Starting Debug Suite Variables ===
    Log To Console    \nCurrent directory: ${CURDIR}
    ${variables}=    Get Variables
    Log Dictionary    ${variables}
    Log To Console    \n=== Debug Suite Variables completed ===

Check SSH Connection And Log In
    [Documentation]   Check if login via SSH is possible.
    Log To Console    \n=== Starting Check SSH Connection And Log In ===
    Open Connection And Log In
    Log To Console    \nRunning uname command...
    ${stdout}=    Run Command    uname -m
    Log To Console    \nCommand output: ${stdout}
    Should Be Equal    ${stdout}    ${NAME}
    simple_ssh.Close Connection
    Log To Console    \n=== Check SSH Connection And Log In completed ===

Check Processes Running
    [Documentation]   SYS_TEST_001 Check if specific processes are running.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    Log To Console    \n=== Checking Processes ===
    Log To Console    \nProcesses to check: ${PROCESSES}
    FOR    ${driver}    IN    @{PROCESSES}
        Log To Console    \nChecking process: ${driver}
        ${pid}=    Get Process ID    ${driver}
        Log To Console    \nProcess ID: ${pid}
        Should Not Be Equal    ${pid}    0    msg=\nNo pid found for ${driver}\n    values=False
    END
    [Teardown]    simple_ssh.Close Connection

Check Send Blocked Processes
    [Documentation]  SYS_TEST_003  Check for send blocked processes.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    -F "%a %b %N %J %B"
    ${lines}=    Get Lines Matching Regexp    ${stdout}    SEND\\s+\\d+    partial_match=True
    Should Be Empty    ${lines}    Found send blocked processes!\n${lines}
    [Teardown]    simple_ssh.Close Connection

Check System Log
    [Documentation]  SYS_TEST_004  Check system log entries for defined messages.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    slog2info -S -t
    Log To File And Console    \n${stdout}\n
    FOR    ${level}    IN    @{SYSTEM_LOG_LEVELS}
        ${ret}=    Get Lines Containing String    ${stdout}    SLOG2_${level}
        @{matched_lines}=    Split To Lines    ${ret}
        FOR    ${matched_line}    IN    @{matched_lines}
            @{log_entry}=    Get Regexp Matches    ${matched_line}    SLOG2_${level}\\s+(.*)    1
            Should Contain    container=@{WHITELISTED_SLOG_ERRORS}    item=${log_entry}[0]
            ...    msg=\nError not known:\n${matched_line}\n    values=False    strip_spaces=True
        END
    END
    [Teardown]    simple_ssh.Close Connection

Check System Information
    [Documentation]  SYS_TEST_005  Log output of pidin info and check processor info.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    info
    Log To File And Console    ${stdout}
    Should Contain X Times    ${stdout}    ${CPU_TYPE}    ${CPU_CORES_COUNT}
    Should Contain X Times    ${stdout}    ${CPU_CORE_SPEED}    ${CPU_CORES_COUNT}
    [Teardown]    simple_ssh.Close Connection

Log System Syspage
    [Documentation]  SYS_TEST_006  Log system syspage information.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin     syspage
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Thread Memory Information
    [Documentation]  SYS_TEST_007  Log thread mem information.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    FOR    ${process}    IN    @{PROCESSES}
        ${stdout}=    Run Pidin    thread mem    process=${process}
        Log To File And Console    ${stdout}
    END
    [Teardown]    simple_ssh.Close Connection

Log Thread Priority
    [Documentation]  SYS_TEST_008  Log thread Priority information.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    FOR    ${process}    IN    @{PROCESSES}
        ${stdout}=    Run Pidin     ${empty}   process=${process}
        Log To File And Console    ${stdout}
    END
    [Teardown]    simple_ssh.Close Connection

Log Arguments Of All Processes
    [Documentation]  SYS_TEST_009  Log arguments of all running processes.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    arguments
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Channels Of All Processes
    [Documentation]  SYS_TEST_010  Log channels of all running processes.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    channels
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Environment
    [Documentation]   SYS_TEST_011 Log environment of pci-server process.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    environment
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Interrupt Handlers
    [Documentation]  SYS_TEST_012  Log interrupt handler information of all processes.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    irqs
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log System Usage
    [Documentation]  SYS_TEST_013  Log system usage with top command.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    top -bi 1
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Free Disk Space
    [Documentation]  SYS_TEST_014  Log free disk space with df command.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    df
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Log Libraries
    [Documentation]  SYS_TEST_015  Log all the libraries.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin     libs
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection
