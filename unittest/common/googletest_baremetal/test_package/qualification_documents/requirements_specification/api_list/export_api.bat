@echo off

set APILOCATION=%~dp0
echo %APILOCATION%
"PYTHON" "%APILOCATION%\get_api_list.py"

pause