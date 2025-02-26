:: ----------------------------------------------------------------------------
:: Usage: Example script to use the prqa_helper.py
:: =============================================================================
::   C O P Y R I G H T
:: -----------------------------------------------------------------------------
::   Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
:: 
::   This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
::   distribution is an offensive act against international law and may be
::   prosecuted under federal law. Its content is company confidential.
:: =============================================================================
::  Filename: helix.bat
::  Author(s): Ingo Jauch CC-AD/ESW3 (Maintainer)
:: # ----------------------------------------------------------------------------
@echo on
set SCRIPTLOCATION=%~dp0
set SCRIPT_DIR=%SCRIPTLOCATION:~0,-1%
pushd %SCRIPT_DIR%
git.exe rev-parse --show-toplevel > git_root.temp
set /p PROJECT_ROOT=<git_root.temp
echo "PROJECT ROOT = %PROJECT_ROOT%"
pushd %PROJECT_ROOT%
popd REM SCRIPT_DIR

:: Setup path to support run qt,qnx,cmake,cygwin and boost
set QAC_BIN_PATH="C:/TCC/Tools/helix_qac/2019.2_WIN64/common/bin"

python.exe %PROJECT_ROOT%\sca_tools\sca_tools.py -d qac create -dp %PROJECT_ROOT%\sca_tools\integration_test\testdata\json\test_monitor.json -qac C:/Perforce/Helix-QAC-2019.1/common/bin -pr %PROJECT_ROOT% -dt test_1_5 -coc yes --build_shell y 
