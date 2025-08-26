@echo off
echo *******************************************************************************************************************
echo *
echo * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
echo * The reproduction, distribution and utilization of this document as well as the communication of its contents to
echo * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
echo * All rights reserved in the event of the grant of a patent, utility model or design.
echo *
echo *******************************************************************************************************************
setlocal enabledelayedexpansion
echo   Script:    %0
echo   Date:      %DATE%  %TIME%
echo   Node:      %computername%
echo   User:      %username%
echo.

:SET_ARGS
set APP_NAME=googletest
set ROOT_DIR=%~dp0
set SRC_DIR=%ROOT_DIR%\%APP_NAME%

set argCount=0
for %%x in (%*) do (
   set /A argCount+=1
   set "argVec[!argCount!]=%%~x"
)
echo Number of processed arguments: %argCount%
set bin_dir=%1

:SET_GIT_PATH
set PATH_NQ=%PATH:"=%
if not "%PATH_NQ%"=="%PATH_NQ:C:\toolbase\git\1.7.11.v0\bin=%" goto git_already_in_path
set PATH=%PATH%;C:\toolbase\git\1.7.11.v0\bin;C:\toolbase\git\1.7.11.v0\libexec\git-core
set GIT_PATH=C:\toolbase\git\1.7.11.v0\bin
echo git path added: C:\toolbase\git\1.7.11.v0\bin
:git_already_in_path

:VERIONINFO
set GIT_CMD=%GIT_PATH%\git
set VERSION_FILE_PATH=%ROOT_DIR%%bin_dir%\usr\share\doc\versions\
set VERSION_FILE=%VERSION_FILE_PATH%%APP_NAME%.txt
md %VERSION_FILE_PATH%
echo Store git version info in %VERSION_FILE%
cd %SRC_DIR%
echo from: %cd%
%GIT_CMD% rev-parse --abbrev-ref HEAD > %VERSION_FILE%
%GIT_CMD% describe --tags >> %VERSION_FILE%
%GIT_CMD% rev-parse HEAD >> %VERSION_FILE%
cd %ROOT_DIR%%bin_dir%
tree /F /A >> %VERSION_FILE%
cd ..

echo Creating license info ...
cd /D %ROOT_DIR%
set LICENSE_DIR=%ROOT_DIR%\%bin_dir%\usr\share\doc\licenses\%APP_NAME%
md %LICENSE_DIR%
copy %SRC_DIR%\googletest\LICENSE %LICENSE_DIR%\googletest-LICENSE
copy %SRC_DIR%\googlemock\LICENSE %LICENSE_DIR%\googlemock-LICENSE
