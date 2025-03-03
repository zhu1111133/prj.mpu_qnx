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

set MAKE_OPTS= -Wall -Wextra VERBOSE=1 -j 1

set ROOT_DIR=%~dp0
echo ROOT_DIR=%ROOT_DIR%
cd /D %ROOT_DIR%

set SRC_DIR=%ROOT_DIR%

set OS=linux
set ARCH=x86_64


set TARGET=%OS%_%ARCH%
set bin_dir=_bin_%TARGET%
set build_dir=_build_%TARGET%

echo bin_dir=%bin_dir%
echo build_dir=%build_dir%

set VRTE_VERSION=0.3.1
call %RB_VRTE_ROOT%\%VRTE_VERSION%\vrte_env.bat
if errorlevel 1 goto ERROR
call %RB_VRTE_6i_SDK_linux_x86_64_env%
if errorlevel 1 goto ERROR


echo Setting variable for toolchain file (%bin_dir%) ...
if not exist %bin_dir% (
 mkdir %bin_dir%
)

echo If not exist "build" mkdir "build" (%build_dir%) ...
if not exist %build_dir% (
 mkdir %build_dir%
)

cd %build_dir%
set VARIANT=vrte_demo_linux_client

echo Call cmake for Linux (output in build.log) ...
rem call cmake -G "Eclipse CDT4 - Unix Makefiles" -DCMAKE_TOOLCHAIN_FILE=%RB_VRTE_6i_SDK_linux_x86_64_cmake_toolchain% -DTARGET=%TARGET% -Dvsomeipara=ON -D6i_com=ON -DRB_VRTE_6i_TOOLS=%RB_VRTE_6i_TOOLS% %SRC_DIR% > build.log 2>&1
rem call cmake -G "Eclipse CDT4 - Unix Makefiles" -DCMAKE_TOOLCHAIN_FILE=%RB_VRTE_6i_SDK_linux_x86_64_cmake_toolchain% -DTARGET=%TARGET% -Dvsomeipara=ON -D6i_com=ON -DPRECOMPILE_VARIANT=%VARIANT% %SRC_DIR% -DRB_VRTE_6i_TOOLS=%RB_VRTE_6i_TOOLS% > build.log 2>&1
call cmake -G "Eclipse CDT4 - MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=%RB_VRTE_6i_SDK_linux_x86_64_cmake_toolchain% -DTARGET=%TARGET% -Dvsomeipara=ON -D6i_com=ON -DRB_VRTE_6i_TOOLS=%RB_VRTE_6i_TOOLS% -DCMAKE_MAKE_PROGRAM=%SDKROOT%\sysroots\x86_64-pokysdk-mingw32\usr\bin\make.exe %SRC_DIR%

if errorlevel 1 goto ERROR
echo Build (output in build.log) ...
call make %MAKE_OPTS% >> build.log 2>>&1
if errorlevel 1 goto ERROR
echo Install (output in build.log) ...
call make install DESTDIR=../%bin_dir%/usr >> build.log 2>>&1
if errorlevel 1 goto ERROR

cd /D %ROOT_DIR%

goto QUIT


:ERROR
echo error while executing batch, aborting 
cd /D %ROOT_DIR%
if "%1"=="-force" exit /B 2
pause
cls
goto START

:QUIT
cd ..
if "%1"=="-force" exit /B 0
pause