@echo off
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

rem Set the path where the zips shall be stored
if ["%~1"]==[""] (
  set ZIP_PATH=_oss_zip
) else (
  set ZIP_PATH=%~1
)

echo Adding tools into path ...
call init_tools.bat

@echo off

echo Creating zips into folder "%ZIP_PATH%"
cmake -DOUT_PATH="%ZIP_PATH%" -P CMakeLists_OSS.txt
