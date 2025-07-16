@setlocal
@echo off

rem ## Init script might not required, e.g. linux target
if defined VRTEB_INIT_SCRIPT (
	echo call init script: %VRTEB_INIT_SCRIPT%
	@call %VRTEB_INIT_SCRIPT%
)

@echo call cmake:
@echo cmake: >> %VRTEB_CURRENT_LOG_VRTEB_DIR%\buildCommands.log
@echo %VRTE_CMAKE_HOME%\bin\cmake %* >> %VRTEB_CURRENT_LOG_VRTEB_DIR%\buildCommands.log
%VRTE_CMAKE_HOME%\bin\cmake %*

@exit /B %errorlevel%