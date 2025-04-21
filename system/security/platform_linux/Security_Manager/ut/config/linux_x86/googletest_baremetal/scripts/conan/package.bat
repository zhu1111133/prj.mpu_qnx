@echo off
set PLATFORM_NAME=%1
if not defined PLATFORM_NAME (
    echo Platform name is not defined. Please provide it as a second argument.
    exit /b 1 
)

set CONAN_CHANNEL=%2
if not defined CONAN_CHANNEL (
    echo Conan channel is not defined. Please provide it as a first argument.
    exit /b 1 
)

set TEST_FOLDER=None
if ["%~3"] == ["--qualify"] (
    echo Package will be qualified.
    set TEST_FOLDER=test_package
) else (
    echo "--qualify" flag was not provided, will skip qualification.
)

echo Starting packaging for platform %PLATFORM_NAME%...
call %~dp0\platforms\%PLATFORM_NAME%.bat || exit /b 1

set PROJECT_ROOT=%~dp0\..\..
call conan create %PROJECT_ROOT% */%CONAN_CHANNEL% -pr:h=%PLATFORM_NAME% -pr:h=%PROJECT_ROOT%\requirments.conan.profile -pr:b=default -tf=%TEST_FOLDER% || exit /b 1
