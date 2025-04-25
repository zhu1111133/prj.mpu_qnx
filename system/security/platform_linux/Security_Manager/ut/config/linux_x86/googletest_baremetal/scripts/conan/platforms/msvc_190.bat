@echo off
set PROJECT_ROOT=%~dp0..\..\..

set Path=%Path%;C:\Windows\System32
set Path=%Path%;C:\Program Files (x86)\Windows Kits\8.1\bin\x64
set MSVS_HOME="C:\Program Files (x86)\Microsoft Visual Studio 14.0"
call %MSVS_HOME%\VC\vcvarsall.bat amd64 || exit /b
