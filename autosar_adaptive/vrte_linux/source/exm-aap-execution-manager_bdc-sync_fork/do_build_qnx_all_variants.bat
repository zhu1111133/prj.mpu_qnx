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

call do_build_qnx.bat -force -config HouseKeeping
if errorlevel 1 goto ERROR

call cfg\vrte_platform\HouseKeeping\do_checkout_dependencies.bat
if errorlevel 1 goto ERROR
call cfg\vrte_platform\HouseKeeping\do_build_qnx_platform.bat
if errorlevel 1 goto ERROR

call do_build_qnx.bat -force -config FlexibleSafety
if errorlevel 1 goto ERROR

call cfg\vrte_platform\FlexibleSafety\do_checkout_dependencies.bat
if errorlevel 1 goto ERROR
call cfg\vrte_platform\FlexibleSafety\do_build_qnx_platform.bat
if errorlevel 1 goto ERROR

goto END

:ERROR
echo error while executing batch, aborting 
cd /D %ROOT_DIR%
if "%1"=="-force" exit /B 2
pause
rem goto START

:END
cd ..
if "%1"=="-force" exit /B 0
pause

