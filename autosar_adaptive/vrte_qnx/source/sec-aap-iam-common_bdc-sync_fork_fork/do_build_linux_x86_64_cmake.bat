@echo off
echo **********************************************************************************************************************
echo *
echo * COPYRIGHT RESERVED, Robert Bosch GmbH, 2017. All rights reserved.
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


set VRTE_VERSION=0.3.1
rem set VRTE_VERSION=R18-09-plf
call %RB_VRTE_ROOT%\%VRTE_VERSION%\vrte_env.bat
if errorlevel 1 goto ERROR
call %RB_VRTE_6i_SDK_linux_x86_64_env%
if errorlevel 1 goto ERROR

set VARIANT=aim_impl_rel
mkdir _build_linux_x86_64
cd _build_linux_x86_64
call cmake -G "Eclipse CDT4 - Unix Makefiles" -DCMAKE_TOOLCHAIN_FILE=%RB_VRTE_6i_SDK_linux_x86_64_cmake_toolchain% -DTARGET=linux_x86_64 -DPRECOMPILE_VARIANT=%VARIANT% .. -DRB_VRTE_6i_TOOLS=%RB_VRTE_6i_TOOLS%
if errorlevel 1 goto ERROR
call make -j%NUMBER_OF_PROCESSORS%
if errorlevel 1 goto ERROR
call make install DESTDIR=../_bin_linux_x86_64/
if errorlevel 1 goto ERROR

cd /D %ROOT_DIR%

goto QUIT


:ERROR
echo error while executing batch, aborting 
cd /D %ROOT_DIR%
if "%1"=="-force" exit /B 2
pause
cls

:QUIT
cd ..
if "%1"=="-force" exit /B 0
pause