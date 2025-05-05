@echo off

set CWD=%cd%
cd %~dp0
cd ..\..

@REM Check if all .py files are formatted
black . --check || exit /b 1

cd %CWD%