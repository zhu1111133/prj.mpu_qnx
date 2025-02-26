@echo off
setlocal EnableDelayedExpansion
echo.
echo %~n0 Script v0.1 - (c) 2020 Robert Bosch GmbH - clemens.kutz@de.bosch.com
echo.

if "%TB_PERL_HOME%"=="" (
    echo Please initialize perl from toolbase before you run this script^!
    echo Note: older perl versions don't work, you might try your luck with a newer version.
    echo.
    echo Try: tini perl 5.30.0.1_64bit
    exit /b -1
)
rem ---- create ut_used_files.lst from CMakeLists.txt files ----
rem we want to find the "add_executable" line of CMakeLists.txt, but since there are
rem linebreaks we just search for "${PROJECT_SOURCE_DIR}" and ".cpp" in the same line.
rem Not very precise, but it should work for the UT CMakeLists.txt files.
findstr /s ${PROJECT_SOURCE_DIR}/ CMakeLists.txt | findstr .cpp > ut_used_files.lst

rem remove everything except the source file name itself and sort the file
perl -p -i -e "s/^.*SOURCE_DIR\}\///g" ut_used_files.lst
perl -p -i -e "s/\)?[ \t]*$//g" ut_used_files.lst
sort ut_used_files.lst > ut_used_files_sorted.lst

rem delete duplicate lines in sorted file
del ut_used_files.lst
set "prevLine="
for /F "delims=" %%a in (ut_used_files_sorted.lst) do (
   if "%%a" neq "!prevLine!" (
      echo %%a>> ut_used_files.lst
      set "prevLine=%%a"
   )
)
del ut_used_files_sorted.lst

rem ---- compile *.cpp file list in ut_all_files.lst ----
dir /s /b ..\..\daemon\*.cpp ..\..\source\*.cpp > ut_all_files.lst

rem align format with ut_used_files.lst to make direct comparison easy
perl -p -i -e "s/^.*saf-aap-platform-health-management\\//g" ut_all_files.lst
perl -p -i -e "s/\\/\//g" ut_all_files.lst
sort ut_all_files.lst > ut_all_files_sorted.lst
move /y ut_all_files_sorted.lst ut_all_files.lst

echo.
echo Now you can compare ut_all_files.lst with ut_used_files.lst^!