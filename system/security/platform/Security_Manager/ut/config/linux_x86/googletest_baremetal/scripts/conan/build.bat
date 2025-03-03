@echo off
set PLATFORM_NAME=%1
if not defined PLATFORM_NAME (
    echo Platform name is not defined. Please provide it as a first argument.
    exit /b 1 
)

echo Starting building for platform %PLATFORM_NAME%...

echo Setting env vars using %~dp0\platforms\%PLATFORM_NAME%.bat...
call %~dp0\platforms\%PLATFORM_NAME%.bat || exit /b 1

set PROJECT_ROOT=%~dp0..\..
set BUILD_DIR=%PROJECT_ROOT%\build\%PLATFORM_NAME%
call conan install %PROJECT_ROOT% --install-folder %BUILD_DIR% -pr:h=%PLATFORM_NAME% -pr:h=requirments.conan.profile -pr:b=default || exit /b 1
call conan build %PROJECT_ROOT% --build-folder %BUILD_DIR% || exit /b 1