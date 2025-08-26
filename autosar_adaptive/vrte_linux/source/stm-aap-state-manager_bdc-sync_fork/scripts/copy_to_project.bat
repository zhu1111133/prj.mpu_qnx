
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

::
::Copy build artifacts from stm_generic to stm_project.
::
:: The purpose of this script is to copy build artifacts to a local stm_project directly without pushing it first and
:: letting stm_project receive the binaries via artifactory.
::
:: Usage scripts/copy_to_project.bat <my-stm_project-dir>
setlocal enabledelayedexpansion
set BASE_PATH=%cd%
echo BASE_PATH=%BASE_PATH%
if "%1" == "" (
set PROJECT_PATH=%cd%\..\stm_project
) else (
set PROJECT_PATH=%1
)

echo PROJECT_PATH= %PROJECT_PATH%

if not exist %PROJECT_PATH%\_dep_QNX_x86_64 (
    echo "Error: %PROJECT_PATH% is not an stm_project directory or ./do_checkout_dependencies.sh was not yet run in it."
    exit /B 0
    )


if not exist %PROJECT_PATH%\_dep_QNX_aarch64 (
    echo "Error: %PROJECT_PATH% is not an stm_project directory or ./do_checkout_dependencies.sh was not yet run in it."
    exit /B 0
    )


if not exist %BASE_PATH%\_bin_qnx_aarch64 (
    echo "Error: No build artifacts found. Please run do_build_qnx.bat first"
    exit /B 0
    )


if not exist %BASE_PATH%\_bin_qnx_x86_64 (
    echo "Error: No build artifacts found. Please run do_build_qnx.bat first"
    exit /B 0
    )

echo Copy library files...
call:FUNC_COPY stm-aap-state-manager\lib\* stm-aap-state-manager\lib

echo Copy header files...
call:FUNC_COPY include\stm-aap-state-manager\include\* include\stm-aap-state-manager\include

echo Copy package files...
call:FUNC_COPY lib\cmake\stm-aap-state-manager\* lib\cmake\stm-aap-state-manager

echo Copy mocks...
call:FUNC_COPY include\stm-aap-state-manager\mocks\* include\stm-aap-state-manager\mocks

exit /B 0

:: Arguments:
::  1 ... Source
::  2 ... Destination (will be removed first unless #3 is provided)
:FUNC_COPY

    :: Remove existing files.
    if exist %PROJECT_PATH%\_dep_QNX_x86_64\%~2 (
        echo "rd /s /q  %PROJECT_PATH%\_dep_QNX_x86_64\%~2"
        rd /s /q  %PROJECT_PATH%\_dep_QNX_x86_64\%2
    )
    if exist %PROJECT_PATH%\_dep_QNX_aarch64\%~2 (
    echo "rd /s /q  %PROJECT_PATH%\_dep_QNX_aarch64\%~2"
    rd /s /q  %PROJECT_PATH%\_dep_QNX_aarch64\%2
    )
    if exist %BASE_PATH%\_bin_qnx_aarch64 (
        echo "mkdir %PROJECT_PATH%\_dep_QNX_aarch64\%~2"
        mkdir %PROJECT_PATH%\_dep_QNX_aarch64\%~2
        xcopy /s /y %BASE_PATH%\_bin_qnx_aarch64\%~1 %PROJECT_PATH%\_dep_QNX_aarch64\%~2
    )
    if exist %BASE_PATH%\_bin_qnx_x86_64 (
        mkdir %PROJECT_PATH%\_dep_QNX_x86_64\%~2
        xcopy /s /y %BASE_PATH%\_bin_qnx_x86_64\%~1 %PROJECT_PATH%\_dep_QNX_x86_64\%~2
    )
exit /B 0

