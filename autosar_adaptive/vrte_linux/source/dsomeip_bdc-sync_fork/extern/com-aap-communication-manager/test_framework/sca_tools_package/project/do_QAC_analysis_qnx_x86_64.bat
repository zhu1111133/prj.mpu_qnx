@echo off
echo ==================================================================
echo This Batch file is a wrapper to create and analyse a HelixQAC projet.
echo   CREATE  : will create the HelixQAC projet (i.a. the source files list) by monitoring a new/clean build for architecture x86_64 (only)
echo   ANALYSE : will performe the analysis for all source files, which were compiled by the monitored build
echo   GUI     : will open the HelixQAC GUI and load the output from the previous analysis
echo.
echo   HINT:   Ensure the do_checkout_dependencies.bat has been run before running this batch!
echo ==================================================================

:DEFAULT_PROJECT_CONFIG
REM Default is "1": ExM 18-10 MISRA config for monitoring a clean build process
IF "%1"=="" (set PR_CFG=1)
IF "%1"=="Standalone" (set PR_CFG=2)
IF "%1"=="Platform" (set PR_CFG=3)

:CREATE
echo.
echo ... create HelixQAC projet (config: %PR_CFG%)
REM CALL qac.bat 6 1 -force
CALL qac.bat %PR_CFG% 1 -force

:ANALYSE
echo.
echo ... analyse HelixQAC projet (config: %PR_CFG%)
REM CALL qac.bat 6 2 -force
CALL qac.bat %PR_CFG% 2 -force

:GUI
echo.
echo ... open HelixQAC projet within GUI (config: %PR_CFG%)
REM START qac.bat 6 4
START qac.bat %PR_CFG% 4

:DONE
echo.
if "%2"=="-force" goto EXIT
echo Finished, press any key to return
pause >nul

:EXIT
exit /B 0