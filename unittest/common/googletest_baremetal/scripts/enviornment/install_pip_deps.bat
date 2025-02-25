@echo off
set SCRIPTLOCATION=%~dp0

call python -m pip install pip==22.3.1 --no-warn-script-location --quiet || exit /b
call python -m pip install --quiet -r %SCRIPTLOCATION%\..\..\requirments.pip.txt || exit /b
