:: ----------------------------------------------------------------------------
:: Usage: Example script to use the coverity_helper.py
:: =============================================================================
::   C O P Y R I G H T
:: -----------------------------------------------------------------------------
::   Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
:: 
::   This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
::   distribution is an offensive act against international law and may be
::   prosecuted under federal law. Its content is company confidential.
:: =============================================================================
::  Filename: coverity_helper.bat
::  Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
:: # ----------------------------------------------------------------------------

@echo off
set SCRIPTLOCATION=%~dp0
    
SET PROJECT_ROOT=%SCRIPTLOCATION%..\..
pushd %PROJECT_ROOT%
SET PROJECT_ROOT=%CD%
popd

echo "COVERITY_HELPER BATCH"
echo PROJECT_ROOT: %PROJECT_ROOT%
:: Setup path to support run qt,qnx,cmake,cygwin and boost
SET PYTHON_PATH=C:\TCC\Tools\python3\3.6.5-14_WIN64
SET DATASTORE_TARGET=1
echo.
IF [%1]==[] (
    echo "No commandline for 1st arg given, please choose a target from the datastore (e.g. prqa_helper.json)"
    echo "Options:"
    echo "1: hafmap_exm Standalone (default)"
    echo "2: hafmap_exm Standalone"
    echo "3: hafmap_exm Platform"
    SET /P DATASTORE_TARGET="Choose: "
) ELSE (
    SET DATASTORE_TARGET=%1
)
echo "using datastore target: %DATASTORE_TARGET%"

IF "%DATASTORE_TARGET%"=="1" echo "%DATASTORE_TARGET% selected" & SET DATASTORE_TARGET="hafmap_exm_Standalone"
IF "%DATASTORE_TARGET%"=="2" echo "%DATASTORE_TARGET% selected" & SET DATASTORE_TARGET="hafmap_exm_Standalone"
IF "%DATASTORE_TARGET%"=="3" echo "%DATASTORE_TARGET% selected" & SET DATASTORE_TARGET="hafmap_exm_Platform"

SET HELPER_COMMAND="%PYTHON_PATH%\python.exe %SCRIPTLOCATION%coverity_helper-2.3.0\coverity_helper.py --datastore_path %SCRIPTLOCATION%coverity_helper.json --project_root %PROJECT_ROOT% --datastore_target %DATASTORE_TARGET% --helper_target"

SET OPTION=default
echo.
IF [%2]==[] (
    echo "No commandline for 2nd arg given, please choose a helper target:"
    echo "Options:"
    echo "1: create"
    echo "2: analyze"
    echo "3: export"
    echo "4: upload"
    echo "5: preview_report"
    echo "6: webapi_export"
    echo "7: check_buildlog"
    SET /P OPTION="Choose: "
) ELSE (
    SET OPTION=%2
)

IF "%OPTION%"=="1" echo "1 selected" & GOTO :create
IF "%OPTION%"=="2" echo "2 selected" & GOTO :analyze
IF "%OPTION%"=="3" echo "3 selected" & GOTO :export
IF "%OPTION%"=="4" echo "4 selected" & GOTO :upload
IF "%OPTION%"=="5" echo "5 selected" & GOTO :preview_report
IF "%OPTION%"=="6" echo "6 selected" & GOTO :webapi_export
IF "%OPTION%"=="7" echo "7 selected" & GOTO :check_buildlog
echo "Error: Unknown option. %OPTION%"
pause >nul
EXIT 1

:create
echo "create function"
echo "%HELPER_COMMAND%" create --build_shell True
"%HELPER_COMMAND%" create --build_shell True
GOTO :done

:check_buildlog
echo "create function"
echo "%HELPER_COMMAND%" check_buildlog
"%HELPER_COMMAND%" check_buildlog
GOTO :done

:analyze
echo "analyze function"
echo "%HELPER_COMMAND%" analyze
"%HELPER_COMMAND%" analyze
GOTO :done

:export
echo "export function"
echo "%HELPER_COMMAND%" export
"%HELPER_COMMAND%" export
GOTO :done

:upload
echo "upload function"
echo "%HELPER_COMMAND%" upload
"%HELPER_COMMAND%" upload
GOTO :done

:preview_report
echo "preview_report function"
echo "%HELPER_COMMAND%" preview_report
"%HELPER_COMMAND%" preview_report
GOTO :done

:webapi_export
echo "preview_report function"
echo "%HELPER_COMMAND%" webapi_export
"%HELPER_COMMAND%" webapi_export
GOTO :done

:done
echo "Finished, press any key to return"
pause >nul
EXIT /B 0