@echo off
echo ###
echo ### Copy of build batch "do_build_qnx.bat" to build only ARCH=x86_64 for HelixQAC Build Monitoring
echo ###
echo **********************************************************************************************************************
echo *
echo * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
echo * The reproduction, distribution and utilization of this document as well as the communication of its contents to
echo * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
echo * All rights reserved in the event of the grant of a patent, utility model or design.
echo *
echo **********************************************************************************************************************
setlocal enabledelayedexpansion
echo   Script:    %0
echo   Date:      %DATE%  %TIME%
echo   Node:      %computername%
echo   User:      %username%
echo.

set ROOT_DIR=%~dp0
echo ROOT_DIR=%ROOT_DIR%
cd /D %ROOT_DIR%

set APP_NAME=rb-ExM

set BUILD_TARGET=qnx_x86_64
set BUILD_OPTIONS=-sca2 -experimental
set BUILD_CMAKE_GENOPTIONS=-DDEBUG_LEVEL=DEBUG_LEVEL_NONE -DTESTING=0 -DCOVERAGE=0 -DTARGET=QNX -DCMAKE_EXPORT_COMPILE_COMMANDS=1 %ADD_BUILD_CMAKE_GENOPTIONS%


call init_tools.bat

call build_vrteb.bat

