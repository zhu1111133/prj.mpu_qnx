echo off

@REM set python version
set PYTHON_VERSION=3.8.1.0.5

@REM enable python version
cmd /c tini -useEnv:cdg.de Python=%PYTHON_VERSION%
if 0 == %errorlevel% goto executeCommand
echo python version not available, trying to download

cmd /c tbexcmd /useEnv:cdg.de -command EnableTool python/%PYTHON_VERSION%

if not 0 == %errorlevel% goto earlyExit
echo updating toolbase

cmd /c tbupdate -exec

@REM tbupdate returns one of the four exit codes:
@REM 0 - success (all except exec/preview mode)
@REM 1 - failed
@REM 100 - No update required. Toolbase is up-to-date (exec/preview mode only)
@REM 101 - Update required/Update completed successfully (exec/preview mode only) 
if 1 == %errorlevel% goto earlyExit

@REM  execute python file
:executeCommand
echo executeCommand
cd /d "%~dp0" & tini -useEnv:cdg.de Python=%PYTHON_VERSION% & python.exe "vrte_sec_resource_gen.py" & pause
pause
exit

:earlyExit
echo error: earlyExit
pause