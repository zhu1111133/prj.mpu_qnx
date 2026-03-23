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

SCP Target Test Script Folder
    [Documentation]  SDK_CHECKLIST_000  Copy test scripts folder to target.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${var_path}=    Get variables directory
    ${stdout}=    Run   scp -r ${var_path}/../target_test_scripts/ root@${SSH_IP}:/userdata/
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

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

Check System Partition
    [Documentation]  SDK_CHECKLIST_004  System partition check.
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
    Should Contain X Times    ${devhd0}    /dev/hd0.    29
    [Teardown]    simple_ssh.Close Connection

Check Pinmux Configuration
    [Documentation]  SDK_CHECKLIST_005  Pinmux configuration check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${peri}=    Run Command    cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins
    Log To File And Console    ${peri}
    Should Contain  ${peri}    mux(0x25009064: 0x1)
    Should Contain  ${peri}    mux(0x25009068: 0x1)
    Should Contain  ${peri}    mux(0x2500906c: 0x0)
    Should Contain  ${peri}    mux(0x25009070: 0x0)
    Should Contain  ${peri}    mux(0x25009074: 0x0)
    Should Contain  ${peri}    mux(0x25009078: 0x0)
    ${cam}=    Run Command    cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins
    Log To File And Console    ${cam}
    Should Contain  ${cam}    mux(0x24060060: 0x0)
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
    ${stdout}=    Borad Type
    IF    "${stdout}" == "1B"
        ${gpio_480}=    Run Command    /system/sbin/gpio_debug -g 480 0 1
        Should Contain  ${gpio_480}    configured
        ${gpio_491}=    Run Command    /system/sbin/gpio_debug -g 491 0 1
        Should Contain  ${gpio_491}    configured
        ${gpio_451}=    Run Command    /system/sbin/gpio_debug -g 451 0 1
        Should Contain  ${gpio_451}    configured
        ${gpio_479}=    Run Command    /system/sbin/gpio_debug -g 479 0 1
        Should Contain  ${gpio_479}    configured
    END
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

EMMC Speed Test
    [Documentation]  SDK_CHECKLIST_010  Test EMMC speed.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    /bin/dd if=/dev/zero of=/ota/largefile bs=1M count=256
    Log To File And Console    ${stdout}
    Should Contain    ${stdout}    copied
    Run Command    sh /userdata/target_test_scripts/io/Seq_Write_fio.sh > /dev/null 2>&1 &
    Sleep  15s   wait fio running
    ${log_seq_w}=   Run Command   cat /userdata/target_test_scripts/io/Seq_Write_fio.log
    ${ret_seq_w}=    Get Lines Containing String    ${log_seq_w}    iops
    Log To File And Console   ${ret_seq_w}
    ${avg_match_seq_w}=    Get Regexp Matches    ${ret_seq_w}    avg\s*=\s*([0-9]+\.[0-9]+)    1
    Should Not Be Empty    ${avg_match_seq_w}    msg=avg value not found
    ${avg_value_seq_w}=    Evaluate    float($avg_match_seq_w[0])    modules=math
    ### Run Keyword If    ${avg_value_seq_w} > 28.5   Log To File And Console    Seq Write avg speed ${avg_value_seq_w}MiB/s    ELSE    Fail    Seq Write avg speed ${avg_value_seq_w}MiB/s not reaching 28.5MiB/s
    Run Command    sh /userdata/target_test_scripts/io/Seq_Read_fio.sh > /dev/null 2>&1 &
    Sleep  15s   wait fio running
    ${log_seq_r}=   Run Command   cat /userdata/target_test_scripts/io/Seq_Read_fio.log
    ${ret_seq_r}=    Get Lines Containing String    ${log_seq_r}    iops
    Log To File And Console   ${ret_seq_r}
    ${avg_match_seq_r}=    Get Regexp Matches    ${ret_seq_r}    avg\s*=\s*([0-9]+\.[0-9]+)    1
    Should Not Be Empty    ${avg_match_seq_r}    msg=avg value not found
    ${avg_value_seq_r}=    Evaluate    float($avg_match_seq_r[0])    modules=math
    ### Run Keyword If    ${avg_value_seq_r} > 240  Log To File And Console    Seq Read avg speed ${avg_value_seq_r}MiB/s    ELSE    Fail    Seq Read avg speed ${avg_value_seq_r}MiB/s not reaching 240MiB/s
    Run Command    sh /userdata/target_test_scripts/io/Random_Write_fio.sh > /dev/null 2>&1 &
    Sleep  15s   wait fio running
    ${log_random_w}=   Run Command   cat /userdata/target_test_scripts/io/Random_Write_fio.log
    ${ret_random_w}=    Get Lines Containing String    ${log_random_w}    iops
    Log To File And Console   ${ret_random_w}
    ${avg_match_random_w}=    Get Regexp Matches    ${ret_random_w}    avg\s*=\s*([0-9]+\.[0-9]+)    1
    Should Not Be Empty    ${avg_match_random_w}    msg=avg value not found
    ${avg_value_random_w}=    Evaluate    float($avg_match_random_w[0])    modules=math
    ### Run Keyword If    ${avg_value_random_w} > 28.5   Log To File And Console    Random Write avg speed ${avg_value_random_w}MiB/s    ELSE    Fail    Random Write avg speed ${avg_value_random_w}MiB/s not reaching 28.5MiB/s
    Run Command    sh /userdata/target_test_scripts/io/Random_Read_fio.sh > /dev/null 2>&1 &
    Sleep  15s   wait fio running
    ${log_random_r}=   Run Command   cat /userdata/target_test_scripts/io/Random_Read_fio.log
    ${ret_random_r}=    Get Lines Containing String    ${log_random_r}    iops
    Log To File And Console   ${ret_random_r}
    ${avg_match_random_r}=    Get Regexp Matches    ${ret_random_r}    avg\s*=\s*([0-9]+\.[0-9]+)    1
    Should Not Be Empty    ${avg_match_random_r}    msg=avg value not found
    ${avg_value_random_r}=    Evaluate    float($avg_match_random_r[0])    modules=math
    ### Run Keyword If    ${avg_value_random_r} > 130  Log To File And Console    Random Read avg speed ${avg_value_random_r}MiB/s    ELSE    Fail    Random Read avg speed ${avg_value_random_r}MiB/s not reaching 130MiB/s
    Run Command    rm /ota/largefile
    Log To File And Console    Seq Write avg speed ${avg_value_seq_w}MiB/s
    Log To File And Console    Seq Read avg speed ${avg_value_seq_r}MiB/s
    Log To File And Console    Random Write avg speed ${avg_value_random_w}MiB/s
    Log To File And Console    Random Read avg speed ${avg_value_random_r}MiB/s
    [Teardown]    simple_ssh.Close Connection

Log System Usage
    [Documentation]  SDK_CHECKLIST_011  Log system usage with top command.
    [Tags]    Logging
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    top -bi 1
    Log To File And Console    ${stdout}
    [Teardown]    simple_ssh.Close Connection

Check SCMI Status
    [Documentation]  SDK_CHECKLIST_0012  SCMI status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    slog2info |grep scmi
    Log To File And Console    ${stdout}
    Should Not Contain    ${stdout}    error   ignore_case=True
    Should Not Contain    ${stdout}    failed   ignore_case=True
    [Teardown]    simple_ssh.Close Connection

Check BPU Status
    [Documentation]  SDK_CHECKLIST_0013  BPU status check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    Run Command    dmesg -c
    Run Command    echo 1 >/sys/devices/system/bpu/bpu0/power_enable
    Run Command    echo 1 >/sys/devices/system/bpu/bpu0/test
    ${stdout}=   Run Command    dmesg | grep bpu
    Should Contain    ${stdout}    pass   ignore_case=True
    ${version}=    Run Command    cat /sys/devices/system/bpu/bpu0/fw_version
    Log To File And Console    ${version}
    [Teardown]    simple_ssh.Close Connection

Check LOG Folder
    [Documentation]  SDK_CHECKLIST_0014  LOG folder check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    ls -al /log/
    Log To File And Console    ${stdout}
    Should Contain    ${stdout}    bpu0
    Should Contain    ${stdout}    kdump
    Should Contain    ${stdout}    coredump
    Should Contain    ${stdout}    kernel
    Should Contain    ${stdout}    mcu
    Should Contain    ${stdout}    dsp0
    Should Contain    ${stdout}    mem
    Should Contain    ${stdout}    timestamp
    Should Contain    ${stdout}    optee
    Should Contain    ${stdout}    uboot
    Should Contain    ${stdout}    hsm
    [Teardown]    simple_ssh.Close Connection

Check NOR Flash
    [Documentation]  SDK_CHECKLIST_0015   NOR flash check.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Run Command    cat /sys/class/vspiflash/part
    Log To File And Console    ${stdout}
    ${ret}=    Get Lines Containing String    ${stdout}    mcu_a  ignore_case=True
    Log To File And Console   ${ret}
    ${mcu}=    Get Regexp Matches    ${ret}    mtd([0-9]+)   1
    Should Not Be Empty    ${mcu}
    ${mcu_value}=    Evaluate    int($mcu[0])    modules=math
    Log To File And Console   ${mcu_value}
    Run Command    echo 0 > /sys/class/vspiflash/secure
    ${dd}=    Run Command    /bin/dd if=/dev/mtd${mcu_value} of=/ota/test.bin bs=1M count=6
    Should Contain    ${dd}    copied
    Log To File And Console    ${dd}
    Run Command    rm /ota/test.bin
    [Teardown]    simple_ssh.Close Connection

Ethernet Ping Test
    [Documentation]  SDK_CHECKLIST_0016  Test MPU ethernet ping.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${dwceqos_0}=    Run Command    /system/sbin/ifconfig ${NETWORKD_ADAPTERS[0]}
    Log To File And Console    ${dwceqos_0}
    ${ret_0}=    Get Lines Containing String    ${dwceqos_0}    inet
    Log To File And Console    ${ret_0}
    ${IP_0}=    Get Regexp Matches    ${ret_0}    inet\\s*([0-9]+\\.[0-9]+\\.[0-9]+\\.[0-9]+)    1
    Should Not Be Empty    ${IP_0}
    Log To File And Console   ${NETWORKD_ADAPTERS[0]} IP address: ${IP_0[0]}
    ${ping_0}=    Run Command    /system/sbin/ping -c 4 -W 1 ${IP_0[0]}
    Log To File And Console    ${ping_0}
    Should Contain    ${ping_0}    0.0% packet loss
    ${dwceqos_1}=    Run Command    /system/sbin/ifconfig ${NETWORKD_ADAPTERS[1]}
    Log To File And Console    ${dwceqos_1}
    ${ret_1}=    Get Lines Containing String    ${dwceqos_1}    inet
    Log To File And Console    ${ret_1}
    ${IP_1}=    Get Regexp Matches    ${ret_1}    inet\\s*([0-9]+\\.[0-9]+\\.[0-9]+\\.[0-9]+)    1
    Should Not Be Empty    ${IP_1}
    Log To File And Console   ${NETWORKD_ADAPTERS[1]} IP address: ${IP_1[0]}
    ${ping_1}=    Run Command    /system/sbin/ping -c 4 -W 1 ${IP_1[0]}
    Log To File And Console    ${ping_1}
    Should Contain    ${ping_1}    0.0% packet loss
    [Teardown]    simple_ssh.Close Connection

Camera Sample Test
    [Documentation]  SDK_CHECKLIST_017  Test camera sample.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    ${stdout}=    Borad Type
    IF    "${stdout}" == "1B"
        Log To File And Console    1Box Front camera sample testing
        Run Command    sh /userdata/target_test_scripts/camera/1Box_front/Start_1box_front_camera_sample.sh > /dev/null 2>&1 &
        Sleep  20s   wait sample running
        Run Command   slay camera_sample
        ${log}=    Run Command   cat /userdata/target_test_scripts/camera/1Box_front/1b_front.log
        Log To Console  \nlog output:\n${log}\n
        Should Contain    ${log}    : fps
    ELSE
        Log To File And Console    2Box Front camera sample testing
        Run Command    sh /userdata/target_test_scripts/camera/2Box_front/Start_2box_front_camera_sample.sh > /dev/null 2>&1 &
        Sleep  20s   wait sample running
        Run Command   slay camera_sample
        ${log}=    Run Command   cat /userdata/target_test_scripts/camera/2Box_front/2b_front.log
        Log To Console  \nlog output:\n${log}\n
        Should Contain    ${log}    : fps
    END
    [Teardown]    simple_ssh.Close Connection

Timesync Sample Test
    [Documentation]  SDK_CHECKLIST_018  Test timesync sample.
    [Tags]    Verification
    [Setup]    Open Connection And Log In
    Run Command    sh /userdata/target_test_scripts/timesync/Start_timesync_sample.sh > /dev/null 2>&1 &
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
