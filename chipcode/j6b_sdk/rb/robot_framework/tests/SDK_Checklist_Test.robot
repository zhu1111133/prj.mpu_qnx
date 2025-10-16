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
#Suite Teardown   simple_ssh.Close All Connections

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

#SCP Target Test Script Folder
#    [Documentation]  SDK_CHECKLIST_000  Copy test scripts folder to target.
#    [Tags]    Verification
#    [Setup]    Open Connection And Log In
#    ${stdout}=    Run   scp -r ../target_test_scripts/ root@10.43.0.28:/userdata/
#    Log To File And Console    ${stdout}
#    [Teardown]    simple_ssh.Close Connection

Check Pidin info
    [Documentation]  SDK_CHECKLIST_001  Pidin info check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    info
    Log To File And Console    ${stdout}
    Should Contain X Times    ${stdout}    Unknown    4
    Should Contain X Times    ${stdout}    1800MHz   4
    [Teardown]    simple_ssh.Close Connection

Check Pidin Procnto
    [Documentation]  SDK_CHECKLIST_002  Pidin procnto check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    -p procnto-smp-instr threads
    Log To File And Console    ${stdout}
    Should Contain  ${stdout}    RUNNING
    [Teardown]    simple_ssh.Close Connection

Check Pidin Syspage
    [Documentation]  SDK_CHECKLIST_003  Pidin syspage check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Pidin    syspage=asinfo
    Log To File And Console    ${stdout}
    Should Contain  ${stdout}    asinfo
    [Teardown]    simple_ssh.Close Connection

Check System Parition
    [Documentation]  SDK_CHECKLIST_004  System parition check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${dfh}=    Run Command    df -h
    Log To File And Console    ${dfh}
    Should Contain  ${dfh}    /ota/
    Should Contain  ${dfh}    /opt/
    Should Contain  ${dfh}    /asw/
    Should Contain  ${dfh}    /log/
    Should Contain  ${dfh}    /system/
    Should Contain  ${dfh}    /userdata/
    ${mount}=    Run Command    mount
    Log To File And Console    ${mount}
    Should Contain  ${mount}    /ota type qnx6
    Should Contain  ${mount}    /opt type qnx6
    Should Contain  ${mount}    /asw type qnx6
    Should Contain  ${mount}    /log type qnx6
    Should Contain  ${mount}    /system type qnx6
    Should Contain  ${mount}    /userdata type qnx6
    ${devhd0}=    Run Command    ls -l /dev/hd0*
    Log To File And Console    ${devhd0}
    Should Contain X Times    ${devhd0}    /dev/hd0.    25
    [Teardown]    simple_ssh.Close Connection

Check Pinmux Configuration
    [Documentation]  SDK_CHECKLIST_005  Pinmux configuration check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${peri}=    Run Command    cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins
    Log To File And Console    ${peri}
    Should Contain  ${peri}    mux(25009064: 1)
    Should Contain  ${peri}    mux(25009068: 1)
    Should Contain  ${peri}    mux(2500906c: 0)
    Should Contain  ${peri}    mux(25009070: 0)
    Should Contain  ${peri}    mux(25009074: 0)
    Should Contain  ${peri}    mux(25009078: 0)
    ${cam}=    Run Command    cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins
    Log To File And Console    ${cam}
    Should Contain  ${cam}    mux(24060060: 0)
    [Teardown]    simple_ssh.Close Connection

Check GPIO Status
    [Documentation]  SDK_CHECKLIST_006  GPIO status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${peri0}=    Run Command    /system/sbin/gpio_debug -l peri0
    Log To File And Console    ${peri0}
    Should Contain  ${peri0}    Num:[481], Group:[peri0], mux:[0x1]
    Should Contain  ${peri0}    Num:[482], Group:[peri0], mux:[0x1]
    Should Contain  ${peri0}    Num:[483], Group:[peri0], mux:[0x0]
    Should Contain  ${peri0}    Num:[484], Group:[peri0], mux:[0x0]
    Should Contain  ${peri0}    Num:[485], Group:[peri0], mux:[0x0]
    Should Contain  ${peri0}    Num:[486], Group:[peri0], mux:[0x0]
    ${camsys}=    Run Command    /system/sbin/gpio_debug -l camsys
    Log To File And Console    ${camsys}
    Should Contain  ${camsys}    Num:[450], Group:[camsys], mux:[0x3]
    Should Contain  ${camsys}    Num:[451], Group:[camsys], mux:[0x3]
    Should Contain  ${camsys}    Num:[452], Group:[camsys], mux:[0x3]
    [Teardown]    simple_ssh.Close Connection

Check I2C Detection
    [Documentation]  SDK_CHECKLIST_007  I2C detection check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${i2cdetect0}=    Run Command    /system/bin/i2cdetect -r -y 0
    Log To File And Console    ${i2cdetect0}
    ${dash_count0}=      Get Count  ${i2cdetect0}  --
    Should Not Be Equal As Numbers    ${dash_count0}    117
    ${i2cdetect1}=    Run Command    /system/bin/i2cdetect -r -y 1
    Log To File And Console    ${i2cdetect1}
    ${dash_count1}=      Get Count  ${i2cdetect1}  --
    Should Not Be Equal As Numbers    ${dash_count1}    117
    ${i2cdetect2}=    Run Command    /system/bin/i2cdetect -r -y 2
    Log To File And Console    ${i2cdetect2}
    ${dash_count2}=      Get Count  ${i2cdetect2}  --
    Should Not Be Equal As Numbers    ${dash_count2}    117
    [Teardown]    simple_ssh.Close Connection

Check VSPI Status
    [Documentation]  SDK_CHECKLIST_008  VSPI status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    slog2info |grep vspi
    Log To File And Console    ${stdout}
    Should Not Contain    ${stdout}    error   ignore_case=True
    Should Not Contain    ${stdout}    failed   ignore_case=True
    [Teardown]    simple_ssh.Close Connection

Check UART Status
    [Documentation]  SDK_CHECKLIST_009  UART status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    ls /dev/ser*
    Log To File And Console    ${stdout}
    Should Contain    ${stdout}    /dev/ser1
    [Teardown]    simple_ssh.Close Connection

Check EMMC Status
    [Documentation]  SDK_CHECKLIST_010  EMMC status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    dd if=/dev/zero of=/ota/largefile bs=1M count=256
    Log To File And Console    ${stdout}
    Should Contain    ${stdout}    copied
    Run Command    bash /userdata/target_test_scripts/io/Start_fio.sh > /dev/null 2>&1 &
    Sleep  8s   wait fio running
    ${log}=   Run Command   cat /userdata/target_test_scripts/io/fio.log
    ${ret}=    Get Lines Containing String    ${log}    iops
    Log To File And Console   ${ret}
    ${avg_match}=    Get Regexp Matches    ${ret}    avg\s*=\s*([0-9]+\.[0-9]+)    1
    Log To File And Console   ${avg_match}
    Should Not Be Empty    ${avg_match}    msg=avg value not found
    ${avg_value}=    Evaluate    float($avg_match[0])    modules=math
    Run Keyword If    ${avg_value} > 30    Log To File And Console    IOPS Avg ${avg_value} large than 30MB/s    ELSE    Fail    IOPS Avg ${avg_value} not reaching 30MB/s
    [Teardown]    simple_ssh.Close Connection

Log System Usage
    [Documentation]  SDK_CHECKLIST_011  Log system usage with top command.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    top -bi 1
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Camera Sample Test Case
    [Documentation]  SDK_CHECKLIST_00  Test camera sample.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    Run Command    bash /userdata/target_test_scripts/camera/2Box_front/Start_2box_front_camera_sample.sh > /dev/null 2>&1 &
    Sleep  20s   wait sample running
    Run Command   slay camera_sample
    ${log}=    Run Command   cat /userdata/target_test_scripts/camera/2Box_front/2b_front.log
    Log To Console  \nlog output:\n${log}\n
    Should Contain    ${log}    : fps
    [Teardown]    simple_ssh.Close Connection

Timesync Sample Test Case
    [Documentation]  SDK_CHECKLIST_00  Test timesync sample.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    Run Command    bash /userdata/target_test_scripts/timesync/Start_timesync_sample.sh > /dev/null 2>&1 &
    Sleep  3s   wait sample running
    Run Command   slay timesync_sample
    ${log}=    Run Command   cat /userdata/target_test_scripts/timesync/timesync.log
    ${ret}=    Get Lines Containing String    ${log}    rtc:
    ${sec_matches}=    Get Regexp Matches    ${ret}    rtc:\\s*sec\\s*=\\s*([0-9]+)   1
    Should Not Be Empty    ${sec_matches}
    Log To File And Console   ${sec_matches}
    ${sec_value_1}=    Evaluate    float($sec_matches[0])    modules=math
    ${sec_value_2}=    Evaluate    float($sec_matches[10])    modules=math
    Run Keyword If    ${sec_value_1} < ${sec_value_2}    Log To File And Console    RTC timestamp ok    ELSE   Fail  RTC timestamp not ok 
    [Teardown]    simple_ssh.Close Connection
