:: ----------------------------------------------------------------------------
:: Usage: Example script to use the sca_tools.py (qac | find_includes)
:: =============================================================================
::   C O P Y R I G H T
:: -----------------------------------------------------------------------------
::   Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
:: 
::   This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
::   distribution is an offensive act against international law and may be
::   prosecuted under federal law. Its content is company confidential.
:: =============================================================================
::  Filename: sca_tools.bat
::  Author(s): 
::    Ingo Jauch CC-AD/ESW4 (Maintainer)
::    André Silva CC-AD/ESW4 (Maintainer)
:: # ----------------------------------------------------------------------------
@echo off
set SCRIPTLOCATION=%~dp0

set PROJECT_ROOT=%SCRIPTLOCATION%..\..\..
pushd %PROJECT_ROOT%
set PROJECT_ROOT=%CD%
popd

set SCA_TOOLS_ROOT=%PROJECT_ROOT%\test_framework\sca_tools_package\

echo "sca_tools bat script"
echo PROJECT_ROOT: %PROJECT_ROOT%
:: Setup path to support run qt,qnx,cmake,cygwin and boost
SET PATH=C:\TCC\Tools\python3\3.6.5-3_WIN64;%PATH%
set QAC_DATASTORE_PATH=-dp %SCRIPTLOCATION%qac.json
set FIND_INCLUDES_DATASTORE_PATH=-dp %SCRIPTLOCATION%find_includes.json

goto checkPython

:checkPython
    where.exe python > NUL 2>&1
    if ERRORLEVEL 1 (
        echo "Python is not found in PATH, please run _install_TCC_Tools.bat"
        goto :done
    ) ELSE (
        goto qacStep
    )

:qacStep
    set DATASTORE_TARGET=default
    if [%1]==[] (
        echo "No commandline for 1st arg given, please choose a target from the datastore (e.g. qac.json)"
        echo "Options:"
        echo "1: Codingrules 1.6 (requires HELIX2020.1) - Standalone MISRA config for monitoring a clean build process (default)"
        echo "2: Codingrules 1.6 (requires HELIX2020.1) - Standalone MISRA config for monitoring a clean build process"
        echo "3: Codingrules 1.6 (requires HELIX2020.1) - Platform MISRA config for monitoring a clean build process"
        echo "4: Codingrules 1.6 (requires HELIX2020.1) - ExM MISRA config for parsing an existing build (faster)"
        set /P DATASTORE_TARGET="Choose: "
    ) ELSE (
        set DATASTORE_TARGET=%1
    )
    echo "using datastore target: %DATASTORE_TARGET%"

    :: overriding QAC_BIN_PATH for old release1.1 ruleset and always suppressing headers
    if "%DATASTORE_TARGET%"=="1" echo "1 selected" & set DATASTORE_TARGET=Helix20.1_Cr1.6_Standalone_Monitor
    if "%DATASTORE_TARGET%"=="2" echo "2 selected" & set DATASTORE_TARGET=Helix20.1_Cr1.6_Standalone_Monitor
    if "%DATASTORE_TARGET%"=="3" echo "3 selected" & set DATASTORE_TARGET=Helix20.1_Cr1.6_Platform_Monitor
    if "%DATASTORE_TARGET%"=="4" echo "4 selected" & set DATASTORE_TARGET=Helix20.1_Cr1.6_Json

    set QAC_COMMAND=python.exe %SCA_TOOLS_ROOT%\sca_tools\sca_tools.py qac
    set FIND_INCLUDES_COMMAND=python.exe %SCA_TOOLS_ROOT%\sca_tools\sca_tools.py find_includes %FIND_INCLUDES_DATASTORE_PATH% --datastore_target %DATASTORE_TARGET%
    set QAC_COMMON_ARGS=%QAC_DATASTORE_PATH% --datastore_target %DATASTORE_TARGET% --project_root %PROJECT_ROOT%

    set OPTION=default
    echo.
    if [%2]==[] (
        echo "No commandline for 2nd arg given, please choose a helper target:"
        echo "Options:"
        echo "0: state           (Creates analysis state)" 
        echo "1: create          (This option will create a new PRQA project for you (based on the aurix build))" 
        echo "2: analyze         (This option will analyse an existing project (with all files in it))" 
        echo "3: qaview          (This option will export an exsiting analysis to a spreadsheet)" 
        echo "4: gui             (This option will start the gui for you and load the selected ruleset/project)" 
        echo "5: list            (This option will require an existing PRQA project (from step 1.) and will analyse all files specified in the file dc_apl_test/tools/prqa_helper/configs/prqa_helper_file_list.txt)" 
        echo "6: pr              (This option will require an existing PRQA project (from step 1.) and will analyse filles acording to the diff with the merge-base of your current branch)" 
        echo "7: baseline_create (This option will require an existing PRQA project (from step 1.) and analyse (from step 2.) and creates a baseline)"  
        echo "9: qavupload       (This option will upload existing analysis results to QAVerify)" 
        set /P OPTION="Choose: "
    ) ELSE (
        set OPTION=%2
    )

    if "%OPTION%"=="1" echo "1 selected" & GOTO :create
    if "%OPTION%"=="2" echo "2 selected" & GOTO :analyze
    if "%OPTION%"=="3" echo "3 selected" & GOTO :qaview
    if "%OPTION%"=="4" echo "4 selected" & GOTO :gui
    if "%OPTION%"=="5" echo "5 selected" & GOTO :list
    if "%OPTION%"=="6" echo "6 selected" & GOTO :pr
    if "%OPTION%"=="7" echo "7 selected" & GOTO :baseline_create
    if "%OPTION%"=="9" echo "9 selected" & GOTO :qavupload
    if "%OPTION%"=="0" echo "0 selected" & GOTO :state
    echo "Error: Unknown option. %OPTION%"
    pause >nul
    exit /B 1

:create
echo "create function"
echo %QAC_COMMAND% create %QAC_COMMON_ARGS% %SUPPRESS_C_HEADER%
%QAC_COMMAND% create %QAC_COMMON_ARGS% %SUPPRESS_C_HEADER%
GOTO :done

:analyze
echo "analyze function"
echo %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --skip_exit_on_analysis_return_codes 2 3 5
%QAC_COMMAND% analyze %QAC_COMMON_ARGS% --skip_exit_on_analysis_return_codes 2 3 5
GOTO :done

:qaview
echo "export qaview"
echo %QAC_COMMAND% qaview %QAC_COMMON_ARGS% -html
%QAC_COMMAND% qaview %QAC_COMMON_ARGS% -html
GOTO :done

:gui
echo "gui function"
echo %QAC_COMMAND% gui %QAC_COMMON_ARGS%
%QAC_COMMAND% gui %QAC_COMMON_ARGS%
exit /B 0

:: the purpose of this list function is to analyze all files coming from a file.
:list
echo "list function"
echo %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %SCRIPTLOCATION%configs/sca_tools_file_list.txt 
%QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %SCRIPTLOCATION%configs/sca_tools_file_list.txt
exit /B 0

:pr
if %DATASTORE_TARGET%==jenkins_pr (
    echo "pr function jenkins"
    echo "%FIND_INCLUDES_COMMAND% --output_file %FIND_CPP_OUTPUT% --from_list %FIND_CPP_INPUT_LIST%"
    %FIND_INCLUDES_COMMAND% --output_file %FIND_CPP_OUTPUT% --from_list %FIND_CPP_INPUT_LIST% 
    echo %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %FIND_CPP_OUTPUT%
    %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %FIND_CPP_OUTPUT%
) ELSE (
    echo "pr function"
    echo "%FIND_INCLUDES_COMMAND%"
    %FIND_INCLUDES_COMMAND% 
    echo %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %SCRIPTLOCATION%configs/PR_changes_list.txt
    %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --analyse_list %SCRIPTLOCATION%configs/PR_changes_list.txt
)
exit /B 0

:baseline_create
echo "baseline_create function"
echo %QAC_COMMAND% analyze %QAC_COMMON_ARGS% --helper_create_baseline yes
%QAC_COMMAND% analyze %QAC_COMMON_ARGS% --helper_create_baseline yes
GOTO :done

:qavupload
echo "qavupload function"
echo "environment variables needed:"
::set QAV_PROJECT_NAME=opencv_demo
::set QAV_PROJECT_SNAPSHOT=7cbe9c7346d5ea1cbb8772ee1422d5944dd5f4df
FOR /F "tokens=* USEBACKQ" %%F IN (`git.exe rev-parse HEAD`) DO (
set QAV_PROJECT_SNAPSHOT=%%F
)
set QAV_SERVER_URL=https://abt-cc-da-qaverify.de.bosch.com:8091
::set QAV_USERNAME=username
::set QAV_PASSWORD=password
set QAV_UPLOAD_SOURCE=ALL
echo %QAC_COMMAND% qavupload %QAC_COMMON_ARGS%
%QAC_COMMAND% qavupload %QAC_COMMON_ARGS%
GOTO :done

:state
echo "State"
echo %QAC_COMMAND% state %QAC_COMMON_ARGS%
%QAC_COMMAND% state %QAC_COMMON_ARGS%
GOTO :done

:done
if ERRORLEVEL 1 (
    echo "Helper command execution failed"
    exit /B 1
)
GOTO :end

:end
exit /B 0
