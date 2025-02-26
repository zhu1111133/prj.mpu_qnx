@echo off
rem **********************************************************************************************************************
rem *
rem * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018-2021. All rights reserved.
rem * The reproduction, distribution and utilization of this document as well as the communication of its contents to
rem * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
rem * All rights reserved in the event of the grant of a patent, utility model or design.
rem *
rem **********************************************************************************************************************
echo "Run %0 (date: %DATE%  %TIME%), user: %username%, node: %computername%)"

rem ***********************************************************************************************************************
rem This script strips all symbols from the binaries.
rem Usage: Run the script from project root and pass architecture (x86_64 or aarch64) as parameter
rem Example : C:\stm_project>scripts\do_strip_debug.bat x86_64
rem ***********************************************************************************************************************

setlocal enabledelayedexpansion

call %cd%\init_tools.bat

echo %1
set VRTE_ARCH=%1
set VALID_OPTION=0

if %VRTE_ARCH% == x86_64 set VALID_OPTION=1
if %VRTE_ARCH% == aarch64 set VALID_OPTION=1
if %VALID_OPTION% EQU 1 (
    set STRIP_BIN=nto%VRTE_ARCH%-strip
    set STRIP_OPTION="--strip-all"
    set STRIP_DIR=%cd%\_bin_qnx_%VRTE_ARCH%\stm-aap-state-manager-project\
    echo !STRIP_DIR!
    echo Stripping symbols from !STRIP_DIR!bin
    for %%F in (!STRIP_DIR!bin\*) do (
        echo strip file %%F
        !STRIP_BIN!.exe !STRIP_OPTION! %%F
    )
    echo Stripping symbols from !STRIP_DIR!lib
    for  %%F in (!STRIP_DIR!lib\*) do (
        echo strip file %%F
        !STRIP_BIN!.exe !STRIP_OPTION! %%F
    )
)
if %VALID_OPTION% NEQ 1 (
    echo Invalid parameters passed. Pass x86_64 to strip symbols from x86_64 binaries ^
or pass aarch64 to strip symbols from aarch64 binaries
)
