@echo off
echo **********************************************************************************************************************
echo *
echo * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
echo * The reproduction, distribution and utilization of this document as well as the communication of its contents to
echo * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
echo * All rights reserved in the event of the grant of a patent, utility model or design.
echo *
echo **********************************************************************************************************************
setlocal enabledelayedexpansion
echo   Script:    %0 %1 %2
echo   Date:      %DATE%  %TIME%
echo   Node:      %computername%
echo   User:      %username%
echo.


set PROG=%~nx0
set ROOT_DIR=%~dp0
echo ROOT_DIR=%ROOT_DIR%
echo.
cd /D %ROOT_DIR%

if "%1" == "" (
    call :Usage
    exit /B 1
)

:PARSE_ARGUMENTS
if not "%1" == "" (
    if "%1" == "-p" (
        if "%2" == "" (
            echo Invalid call of %PROG%
            call :Usage
            exit /B 1
        ) else (
            set TARGET=%2
            set INIT_DOXYGEN=0
            echo !TARGET!
            if "!TARGET!" == "doxygen"  (
                set DOXYFILE=Doxyfile_detailed
                call :DOXYGEN_TARGET_DETAILED
            ) else if "!TARGET!" == "doxygen_fast" (
                set DOXYFILE=Doxyfile_fast
                call :DOXYGEN_TARGET_FAST
            ) else if "!TARGET!" == "sphinx" (
                call :SPHINX_TARGET
            ) else if "!TARGET!" == "ALL" (
                set DOXYFILE=Doxyfile_detailed
                call :DOXYGEN_TARGET
                call :SPHINX_TARGET
            )  else (
                echo Invalid call of %PROG%
                call :Usage
                exit /B 1
            )
            shift
        )
    ) else (
        echo Invalid call of %PROG%
        call :Usage
        exit /B 1
    )
    shift
    goto PARSE_ARGUMENTS
)


goto :END

:DOXYGEN_TARGET_DETAILED
echo ^-^-^> Apply Doxygen - option !TARGET!
call :DOXYGEN_1_8_9_1
call :GRAPHVIZ_2_38
call :HHC_4_74_8702_0
set PATH=%GRAPHVIZ_PATH%\bin;%PATH%
rd /q /s %ROOT_DIR%\_build_docs
mkdir %ROOT_DIR%\_build_docs
set HHC_LOCATION=%HHC_TOOLS_DIR%\hhc.exe
echo # HHC_LOCATION=%HHC_LOCATION%
%DOXYGEN_EXE% %DOXYFILE%
exit /b 0


:DOXYGEN_TARGET_FAST
echo ^-^-^> Apply Doxygen - option !TARGET!
call :DOXYGEN_1_8_9_1
rem set PATH=%GRAPHVIZ_PATH%\bin;%PATH%
rd /q /s %ROOT_DIR%\_build_docs
mkdir %ROOT_DIR%\_build_docs
%DOXYGEN_EXE% %DOXYFILE%
exit /b 0

:SPHINX_TARGET
echo ^-^-^> Apply sphinx
echo docker run --rm -it -v %cd%:/sphinxneeds sphinxneeds:latest sphinx-build -b html . build
echo ^-^-^> DOES NOT WORK !!!
exit /b 0

::------------------------------------------

:DOXYGEN_1_8_13
echo # Using 1.8.13 from local setup
SET DOXYGEN_PATH="c:\Program Files\doxygen_1.8.13"
SET DOXYGEN_EXE=%DOXYGEN_PATH%\bin\doxygen.exe
exit /b

:DOXYGEN_1_8_9_1
echo # Using doxygen 1.8.9.1 from toolbase
set DOXYGEN_VERSION=1.8.9.1
cmd /c tini doxygen=%DOXYGEN_VERSION%
SET DOXYGEN_PATH="c:\toolbase\doxygen\%DOXYGEN_VERSION%"
SET DOXYGEN_EXE=%DOXYGEN_PATH%\bin\doxygen.exe
exit /b

:GRAPHVIZ_2_38
echo # Using graphviz 2.38 from toolbase
set GRAPHVIZ_VERSION=2.38
cmd /c tini graphviz=%GRAPHVIZ_VERSION%
SET GRAPHVIZ_PATH=c:\toolbase\graphviz\%GRAPHVIZ_VERSION%
exit /b

:HHC_4_74_8702_0
set HHC_VERSION=4.74.8702.0
echo # Using htmlhelpws %HHC_VERSION% from toolbase
cmd /c tini htmlhelpws=%HHC_VERSION%
SET HHC_PATH=c:\toolbase\htmlhelpws\%HHC_VERSION%
set TOOLS_DIR=%ROOT_DIR%\_tools
set HHC_TOOLS_DIR1=%TOOLS_DIR%\htmlhelpws
set HHC_TOOLS_DIR=%HHC_TOOLS_DIR1%\%HHC_VERSION%
if not exist %HHC_TOOLS_DIR1% (
    echo # dir '%HHC_TOOLS_DIR1%' not exist
    mkdir %HHC_TOOLS_DIR1%
    echo # '%HHC_TOOLS_DIR1%' created
    xcopy c:\toolbase\htmlhelpws\%HHC_VERSION%  %HHC_TOOLS_DIR%\ /S /C /H /R /E /K /D /Y /V /I
)
exit /b


:Usage
echo Usage: %PROG% {options} {build_operation}
echo.
echo Options are:
echo     -h                   Display this help and exit.
echo     -p  doxygen          Apply doxygen generation (regular option)
echo     -p  doxygen_fast     Apply doxygen generation (fast option)
echo     -p  sphinx           Apply sphinx build
echo     -p  ALL              Apply both
echo.     
exit /B 0

:END
echo ^-^-^> DONE