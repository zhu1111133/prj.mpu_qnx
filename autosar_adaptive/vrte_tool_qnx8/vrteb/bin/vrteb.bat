@setlocal
@echo off

rem #####################################################################################################
rem ##                                                                                                 ##
rem ##                                                                                                 ##
rem ##   ETAS GmbH                                                                                     ##
rem ##                                                                                                 ##
rem ##                                                                                                 ##
rem ##   Author     : ETAS-VOS/XPC Development Team                                                    ##
rem ##   Department : ETAS-VOS/XPC-TL                                                                  ##
rem ##   Version    : 1.0.0                                                                            ##
rem ##   Date       : 02.2023                                                                          ##
rem ##                                                                                                 ##
rem ##                                                                                                 ##
rem ##                        Copyright (c) 2023 ETAS GmbH. All rights reserved.                       ##
rem ## The reproduction, distribution and utilization of this document as well as the communication    ##
rem ## of its contents to others without explicit authorization is prohibited. Offenders will be held  ##
rem ## liable for the payment of damages. All rights reserved in the event of the grant of a patent,   ##
rem ## utility model or design.                                                                        ##
rem #####################################################################################################
rem #                                                                                                   #
rem # This is the central script used to invoke the VRTE SW Build processing.                           #
rem #                                                                                                   #
rem #####################################################################################################

goto :main

rem #####################################################################################################
rem #                                                                                                   #
rem # General setup                                                                                     #
rem #                                                                                                   #
rem #####################################################################################################
:setup
set RB_VRTE_BUILD_HOME=%~dp0

rem ## Remove the trailing backslash if present
IF %RB_VRTE_BUILD_HOME:~-1%==\ SET RB_VRTE_BUILD_HOME=%RB_VRTE_BUILD_HOME:~0,-1%

rem ## Set the default path to the QNX sdk.
if not defined RB_VRTE_6I_SDK_QNX_HOME (set RB_VRTE_6I_SDK_QNX_HOME=c:\users\%USERNAME%\qnx710)
if not defined RB_VRTE_6I_SDK_QNX_P2_HOME (set RB_VRTE_6I_SDK_QNX_P2_HOME=c:\toolbase\qnx_sdk\7.0.0_r19-07.2)
if not defined RB_VRTE_6I_SDK_QNX_P3_HOME (set RB_VRTE_6I_SDK_QNX_P3_HOME=c:\users\%USERNAME%\qnx700)

if not defined RB_VRTE_6I_SDK_QNX8_HOME (set RB_VRTE_6I_SDK_QNX8_HOME=c:\users\%USERNAME%\qnx800)

rem ## Set the java home if TB_JAVA_JRE_HOME is defined
if defined TB_JAVA_JRE_HOME (set RB_VRTEB_JAVA_JRE_HOME=%TB_JAVA_JRE_HOME%)


goto :end


rem #####################################################################################################
rem #                                                                                                   #
rem # Non Toolbase                                                                                      #
rem #                                                                                                   #
rem #####################################################################################################
:setup_non_tb

rem ## The following is usually done by toolbase / during tini
rem ## In the case of the 'package deployment' these environment variables needs to be set explicitely
set /p RB_VRTEB_VERSION=<%RB_VRTE_BUILD_HOME%\VERSION

rem ## Add VRTEB location to path.
set PATH=%~dp0;%PATH%

set RB_VRTE_TOOLS_HOME=%RB_VRTE_BUILD_HOME%\..\..

rem ## Make RB_VRTE_TOOLS_HOME an absolute path
FOR /F "delims=" %%I IN ("%RB_VRTE_TOOLS_HOME%") DO SET "RB_VRTE_TOOLS_HOME=%%~fI"

rem #######################################
rem #                                     #
rem # Tools setup                         #
rem #                                     #
rem #######################################

rem ## Set the java home for non tb and middleware, RB_VRTEB_JAVA_JRE_HOME is not defined
if not defined RB_VRTEB_JAVA_JRE_HOME (set RB_VRTEB_JAVA_JRE_HOME=%RB_VRTE_TOOLS_HOME%\java_jre)


if not defined TB_CMAKE_HOME (set TB_CMAKE_HOME=%RB_VRTE_TOOLS_HOME%\cmake)
if not defined TB_VRTE_FS_PROCESSOR_CLI_HOME (set TB_VRTE_FS_PROCESSOR_CLI_HOME=%RB_VRTE_TOOLS_HOME%\vrte_fs_processor_cli)
if not defined TB_CODEGUIDE_VERSION (set TB_CODEGUIDE_VERSION=2020.2.0)
if not defined TB_CODEGUIDE_HOME (set TB_CODEGUIDE_HOME=%RB_VRTE_TOOLS_HOME%\codeguide)
if not defined TB_DOXYGEN_VERSION (set TB_DOXYGEN_VERSION=1.8.9.1)
if not defined TB_DOXYGEN_HOME (set TB_DOXYGEN_HOME=%RB_VRTE_TOOLS_HOME%\doxygen)



rem #######################################
rem #                                     #
rem # Target setup                        #
rem #                                     #
rem #######################################


rem ## Set target specific paths
set RB_VRTE_VERSION=R25-03
set RB_VRTE_6i_HOME=C:\VRTE\%RB_VRTE_VERSION%
set RB_VRTE_6i_SDKS=%RB_VRTE_6i_HOME%\SDKs

rem ## Default path for sdk for fs1 ##
if not defined RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1 (set RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS1=%RB_VRTE_6i_SDKS%\qnx_aarch64)
if not defined RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1 (set RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS1=%RB_VRTE_6i_SDKS%\qnx_x86_64)

if not defined RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1 (set RB_VRTE_6i_SDK_QNX8_AARCH64_TARGET_FS1=%RB_VRTE_6i_SDKS%\qnx8_aarch64)
if not defined RB_VRTE_6i_SDK_QNX8_X86_64_TARGET_FS1 (set RB_VRTE_6i_SDK_QNX8_X86_64_TARGET_FS1=%RB_VRTE_6i_SDKS%\qnx8_x86_64)


rem ## Define this variables to set a default sdk path for the domains ##
rem ## set RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_FS2=
rem ## set RB_VRTE_6i_SDK_QNX_X86_64_TARGET_FS2=
rem ## set RB_VRTE_6i_SDK_QNX_AARCH64_TARGET_HS=
rem ## set RB_VRTE_6i_SDK_QNX_X86_64_TARGET_HS=


goto :end
rem ## Non Toolbase setup end



rem #####################################################################################################
rem #                                                                                                   #
rem # Start VRTEB                                                                                       #
rem #                                                                                                   #
rem #####################################################################################################

:build

echo ################################################################################
echo VRTE AUTOSAR Adaptive Softwarebuild Version -- %RB_VRTEB_VERSION%
echo ################################################################################
echo.

if not exist %RB_VRTEB_JAVA_JRE_HOME% (echo.Path to jave jre '%RB_VRTEB_JAVA_JRE_HOME%' doesn't exist, set RB_VRTEB_JAVA_JRE_HOME do define one.)


rem # If no additional arguments are defined then set the heap min and max allocation memory
if not defined VRTEB_ADDITIONAL_JAVA_ARGS (set VRTEB_ADDITIONAL_JAVA_ARGS=-Xms128m -Xmx4096m)

%RB_VRTEB_JAVA_JRE_HOME%\bin\java.exe %VRTEB_ADDITIONAL_JAVA_ARGS% -Dcom.bosch.vrte.build.arch_config_path=%RB_VRTE_BUILD_HOME%\compiler_suites\win -Dcom.bosch.vrte.build.build_config_file=%RB_VRTE_BUILD_HOME%\vrteb_win.config -jar %RB_VRTE_BUILD_HOME%\_vrteb.jar %~1

goto :exit

rem #####################################################################################################
rem #                                                                                                   #
rem # Main                                                                                              #
rem #                                                                                                   #
rem #####################################################################################################

:main

rem ## The quotes are needed here to avoid that the args are interpreted. E.g. passing "/?" will otherwise print the call
rem ## command help.
call :setup "%*"
rem ## The variable RB_VRTEB_VERSION is used to check whether the build has been initialized by the toolbase environment
rem ## Outside the toolbase environment the applicable environment variables are set by this script.
if not defined RB_VRTEB_VERSION (call :setup_non_tb)
call :build "%*"

rem #####################################################################################################
rem #                                                                                                   #
rem # Exit                                                                                              #
rem #                                                                                                   #
rem #####################################################################################################


:exit
exit /b %errorlevel%

:end
exit /b 0
