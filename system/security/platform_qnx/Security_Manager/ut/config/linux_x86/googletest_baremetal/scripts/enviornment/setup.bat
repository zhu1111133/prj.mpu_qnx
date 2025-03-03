@echo off
@rem Primary use-case for this is to avoid races on a CI
set SKIP_DEPS_INSTALL=0
if ["%~1"] == ["--skip-deps-install"] (
    set SKIP_DEPS_INSTALL=1
)

@rem Rest to avoid using wrong tools
set Path=C:\\Windows\\system32;C:\\Windows;C:\\Windows\\System32\\Wbem

set SCRIPTLOCATION=%~dp0
if [%SKIP_DEPS_INSTALL%] == [1] (
    call %SCRIPTLOCATION%\install_tcc_tools_path.bat || exit /b 1
    call %SCRIPTLOCATION%\install_conan_configs.bat || exit /b 1
) else (
    call %SCRIPTLOCATION%\install_tcc_deps.bat || exit /b 1
    call %SCRIPTLOCATION%\install_tcc_tools_path.bat || exit /b 1
    call %SCRIPTLOCATION%\install_pip_deps.bat || exit /b 1
    call %SCRIPTLOCATION%\install_tdp.bat || exit /b 1
    call %SCRIPTLOCATION%\install_conan_configs.bat || exit /b 1
)
