REM The batch files we invoke here call python scripts.
REM We set PYTHONUNBUFFERED to get the logs from these scripts in the right order.
set PYTHONUNBUFFERED=1


echo "Building app"
pushd autosar\VIP_Build
if /I "%CLEAN_BUILD%" == "TRUE" (
    cmd /c Build.bat -c %1
)
REM release mode need more params
set build_app_params=""
if /I %2 == "TRUE" (
    set build_app_params=-t RELEASE
)
cmd /c Build.bat -o app -b %1 %build_app_params%
if errorlevel 1 EXIT 1
popd

REM if /I "%AUTOSAR_BM%" == "TRUE" (
    echo "Building Boot Manager"
    pushd autosar\VIP_Build
    if /I "%CLEAN_BUILD%" == "TRUE" (
        cmd /c Build.bat -c bm
    )
    cmd /c build.bat -o bm
    if errorlevel 1 EXIT 1
    popd


    echo "Building Boot Loader"
    pushd autosar\VIP_Build
    if /I "%CLEAN_BUILD%" == "TRUE" (
        cmd /c Build.bat -c bl
    )
    cmd /c Build.bat -o bl
    if errorlevel 1 EXIT 1
    popd
REM )

echo "Building blu"
pushd autosar\VIP_Build
if /I "%CLEAN_BUILD%" == "TRUE" (
    cmd /c Build.bat -c blu
)
cmd /c Build.bat -o blu
if errorlevel 1 EXIT 1
popd


echo "Building HSM&HSM updater"
pushd autosar\VIP_Build
if /I "%CLEAN_BUILD%" == "TRUE" (
    cmd /c Build.bat -c hsmu
)
cmd /c Build.bat -o hsmu
if /I "%CLEAN_BUILD%" == "TRUE" (
    cmd /c Build.bat -c hsm
)
cmd /c Build.bat -o hsm
if errorlevel 1 EXIT 1
popd

REM echo "ReBuilding Boot Loader"
REM pushd autosar\VIP_Build
REM if /I "%CLEAN_BUILD%" == "TRUE" (
REM     cmd /c Build.bat -c bl
REM )
REM cmd /c Build.bat -o bl
REM if errorlevel 1 EXIT 1
REM popd


echo "Hex2cm"
pushd autosar\VIP_Build\Tool.GwmHeader_cfg
cmd /c buildGWMHeader.bat --app %1
cmd /c buildGWMHeader.bat --blu
if errorlevel 1 EXIT 1
popd

echo "GEN_DNL"
pushd autosar\VIP_Build\Tool.GEN_DNL
cmd /c gen_dnl.bat %1
if errorlevel 1 EXIT 1
popd


echo "Generate SDK lib used by 3rdparty only in RELEASE mode"
if /I %2 == "TRUE" (
    pushd autosar\VIP_Build
    cmd /c Build.bat -o app -b %1 -l use
    if errorlevel 1 EXIT 1
    popd
)
