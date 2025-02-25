@echo off
set SCRIPTLOCATION=%~dp0

set Path=%Path%;C:\\TCC\\itc2
call itc2.exe install %SCRIPTLOCATION%\..\..\requirments.tcc.xml -d %SCRIPTLOCATION% -t bat || exit /b
