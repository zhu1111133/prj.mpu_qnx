@echo off
set PROJECT_ROOT=%~dp0..\..\..\

@rem Qnx env vars
set QNX_HOME=%TCCPATH_qnx_build_tools%\qnx700\host\win64\x86_64\usr\bin
set QEMU_HOME=%TCCPATH_qemu%
set MAKEFLAGS=-I%TCCPATH_qnx_build_tools%\qnx700\target\qnx7\usr\include
call %TCCPATH_qnx_build_tools%\qnx700\qnxsdp-env.bat > NUL || exit /b 1

@rem Simulator
call %PROJECT_ROOT%\test_package\config\qemu\qnx_7.0.0_x86_64\qemu_x86_64.bat || exit /b 1
@rem Because Qnx script prepends their Python to the Path, we have to restore it
set Path=%TCCPATH_python3%;%Path%
set Path=%TCCPATH_python3%\Scripts;%Path%
set Path=%TCCPATH_python3%\bin\windows64;%Path%