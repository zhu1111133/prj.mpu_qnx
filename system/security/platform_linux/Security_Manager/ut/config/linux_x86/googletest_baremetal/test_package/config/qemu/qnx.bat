@echo off
setlocal ENABLEDELAYEDEXPANSION

set path=%path%;C:\TCC\Tools\putty\0.7_WIN64

if not defined QNX_TARGET_IP    set QNX_TARGET_IP=localhost
if not defined QNX_TARGET_USER 	set QNX_TARGET_USER=qnxuser
if not defined QNX_TARGET_PASS 	set QNX_TARGET_PASS=qnxuser
if not defined QNX_TARGET_PORT  set QNX_TARGET_PORT=2222

plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% true >nul 2>&1
if not %errorlevel% equ 0 (
  set PROCESS_NAME="QNX_Simulation_In_QEMU-!RANDOM!"
  call %~dp0\qnx_7.0.0_x86_64\qemu_x86_64.bat -nographic
  if not !errorlevel! equ 0 exit /b 1 
  rem Waiting for complete start
  sleep 3
)

set REPORT_NAME=
if "%1"=="--qual-name" (
  shift & call set REPORT_NAME=%%1
  shift
)
set TEST_FILE=%~1
set TEST_NAME=%~n1
set TEST_DIR=%~dp1
set TEST_DIR=%TEST_DIR:~0,-1%
set TEST_ARGS=%*
call set TEST_ARGS=%%TEST_ARGS:*%1=%%
if not defined REPORT_NAME set "REPORT_NAME=%~n1.gtr"
set REPORT_FILE=%TEST_DIR%\%REPORT_NAME%


set TARGET_DIR=/tmp/gtest_qual
set TARGET_TEST_FILE=%TARGET_DIR%/%TEST_NAME%
set TARGET_REPORT_FILE=%TARGET_DIR%/%REPORT_NAME%

echo.
echo Execution info:
echo -- Executable file (Host):   %TEST_FILE%
echo -- Executable file (Target): %TARGET_TEST_FILE%
echo -- Report file (Host):       %REPORT_FILE%
echo -- Report file (Target):     %TARGET_REPORT_FILE%
echo.

if exist %REPORT_FILE% del %REPORT_FILE%

:: Copy test to taget
echo Send %TEST_FILE%
echo   to %TARGET_TEST_FILE%...
echo y | pscp -r -P %QNX_TARGET_PORT% -pw %QNX_TARGET_PASS% %TEST_FILE% %QNX_TARGET_USER%@%QNX_TARGET_IP%:%TARGET_TEST_FILE%

:: Change mode
plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% chmod 777 %TARGET_TEST_FILE%

:: Execute test
echo Execute %TARGET_TEST_FILE%...
if not "%TEST_NAME%"=="gtest_repeat" (
  if not "%TEST_NAME%"=="gtest_death_test_style" (
    plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% "cd %TARGET_DIR% && %TARGET_TEST_FILE% %TEST_ARGS% >%TARGET_REPORT_FILE% 2>&1" 
  ) else (
    plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% "%TARGET_TEST_FILE% %TEST_ARGS% >%TARGET_REPORT_FILE% 2>&1"
  )
) else (
  plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% "%TARGET_TEST_FILE% %TEST_ARGS% >%TARGET_REPORT_FILE% 2>&1" 
)

set TEST_RESULT=%errorlevel%

:: Get report
echo Get    %REPORT_FILE%
echo   from %TARGET_REPORT_FILE%...
pscp -P %QNX_TARGET_PORT% -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP%:%TARGET_DIR%/*.* %TEST_DIR%

:: Clean test
plink -P %QNX_TARGET_PORT% -ssh -pw %QNX_TARGET_PASS% %QNX_TARGET_USER%@%QNX_TARGET_IP% rm -r %TARGET_DIR%/*

@REM :: Ignore FAIL test cases
exit /b %TEST_RESULT%
