:: =============================================================================
::  C O P Y R I G H T
:: -----------------------------------------------------------------------------
::  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
::
::  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
::  distribution is an offensive act against international law and may be
::  prosecuted under federal law. Its content is company confidential.
:: =============================================================================
:: Filename: 	qac_vscode.bat
:: Author(s): 	Andre Silva (CC-AD/ESW4)
:: ----------------------------------------------------------------------------
@echo on
set SCRIPTLOCATION=%~dp0

set PROJECT_ROOT=%SCRIPTLOCATION%..\..\..
pushd %PROJECT_ROOT%
set PROJECT_ROOT=%CD%
popd

set SCA_TOOLS_ROOT=%PROJECT_ROOT%\test_framework\sca_tools_package\
:: Setup path to support run qt,qnx,cmake,cygwin and boost
SET PATH=C:\TCC\Tools\python3\3.6.5-3_WIN64;%PATH%

set QAC_DATASTORE_PATH=%SCRIPTLOCATION%qac.json
set QAC_DATASTORE_TARGET=Helix20.1_Cr1.6_R1810_Monitor
set QAC_COMMAND= python.exe %SCA_TOOLS_ROOT%\sca_tools\sca_tools.py qac

%QAC_COMMAND% analyze -dp %QAC_DATASTORE_PATH% -dt %QAC_DATASTORE_TARGET% -pr %PROJECT_ROOT% -vsc yes %1 %2 
