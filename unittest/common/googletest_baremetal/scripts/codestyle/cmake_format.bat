@echo off

set CWD=%cd%
cd %~dp0
cd ..\..

@REM Format cmake file(s) in root googletest_baremetal directory
for %%f in (*.cmake *CMakeLists.txt*) do (
	call cmake-format -i %%~ff
	call cmake-lint %%~ff
)

@REM Format cmake file(s) in cmake directory
cd cmake
for %%f in (*.cmake *CMakeLists.txt*) do (
	call cmake-format -i %%~ff
	call cmake-lint %%~ff
)
cd ..

@REM Format cmake file(s) in qualification directory
cd test_package
for %%f in (*.cmake *CMakeLists.txt*) do (
	call cmake-format -i %%~ff
	call cmake-lint %%~ff
)
cd cmake
for /r %%f in (*.cmake *CMakeLists.txt*) do (
	call cmake-format -i %%~ff
	call cmake-lint %%~ff
)

cd %CWD%