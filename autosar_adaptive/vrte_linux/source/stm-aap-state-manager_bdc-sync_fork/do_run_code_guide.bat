@ECHO OFF
rem **********************************************************************************************************************
rem *
rem * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018-2021. All rights reserved.
rem * The reproduction, distribution and utilization of this document as well as the communication of its contents to
rem * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
rem * All rights reserved in the event of the grant of a patent, utility model or design.
rem *
rem **********************************************************************************************************************
echo "Run %0 (date: %DATE%  %TIME%), user: %username%, node: %computername%)"

set BUILD_ROOT_DIR=%~dp0%
set CODEGUIDE_PATH=C:\toolbase\codeguide
set CODEGUIDE_VER=2020.1.0
set CODEGUIDE_INI_FILE_PATH=%~dp0%

echo ###################################################################################################
echo ####  The configuration when running Code Guide
echo ####  CODEGUIDE PATH          = %CODEGUIDE_PATH%
echo ####  CODEGUIDE VERSION       = %CODEGUIDE_VER%
echo ####  CODEGUIDE INI FILE PATH = %CODEGUIDE_INI_FILE_PATH%
echo ####  Please change the configuration in the script if it is not correct in your environment.
echo ###################################################################################################

cd /D %CODEGUIDE_PATH%\%CODEGUIDE_VER%

call CodeGuide.bat %CODEGUIDE_INI_FILE_PATH%\CodeGuide.ini

cd /D %BUILD_ROOT_DIR%
