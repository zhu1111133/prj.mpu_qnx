@echo off
setlocal enabledelayedexpansion

:: Configure transmission parameters
set "SOURCE_FILE=efuse_map.bin.enc"
set "REMOTE_USER=root"
set "REMOTE_IP=10.43.0.28"
set "REMOTE_PATH=/userdata"

echo check lifecycle...
ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    -q ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --get-lifecycle" > lifecycle_temp.txt

for /f "delims=" %%A in (lifecycle_temp.txt) do (
    set output=%%A
)
echo Raw output: "!output!"

for /f "tokens=1,* delims=:" %%a in (lifecycle_temp.txt) do (
    if "%%a"=="lifecycle" (
        for /f "tokens=*" %%c in ("%%b") do (
            set "lifecycle_number=%%c"
            for /f "tokens=1 delims= " %%d in ("!lifecycle_number!") do (
                set "lifecycle_number=%%d"
                del lifecycle_temp.txt
                goto :found
            )
        )
    )
)

:found
if defined lifecycle_number (
    echo Lifecycle number is: %lifecycle_number%
    if !lifecycle_number! leq 2 (
        echo lifecycle in lower than HIP, do fuse provision_tool
        goto :fuse_provision
    ) else if "!lifecycle_number!"=="3" (
        echo lifecycle in HIP, do hsm image re-encrypt
        goto :hsm_recrypt
    ) else if !lifecycle_number! geq 4 (
        echo lifecycle bigger than OHP, provision is done.
        exit /b 1
    )
) else (
    echo Lifecycle number not found.
     exit /b 1
)



:fuse_provision
:: Check if the file exists
if not exist "%SOURCE_FILE%" (
    echo error:file %SOURCE_FILE% not exist!
    exit /b 1
)

:: Perform SCP transmission
echo Transferring files to target ECU...
scp -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    -q ^
    "%SOURCE_FILE%" ^
    %REMOTE_USER%@%REMOTE_IP%:"%REMOTE_PATH%"

:: Check the execution results
if %errorlevel% equ 0 (
    echo File  %SOURCE_FILE% transfer successful!
) else (
    echo File  %SOURCE_FILE% transfer failed!
    exit /b 1
)

:: do fuse provision autosense
ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --prov-set-mode debug"

:: Check the execution results
if %errorlevel% equ 0 (
    echo set prov-set-mode debug success
) else (
    echo set prov-set-mode debug failed
    exit /b 1
)

ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --prov-efusemap "%REMOTE_PATH%"/efuse_map.bin.enc"

:: Check the execution results
if %errorlevel% equ 0 (
    echo efuse provision success
) else (
    echo efuse provision failed
)

echo check efuse log...
scp -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    -q ^
    %REMOTE_USER%@%REMOTE_IP%:/log/hsm/message hsm_log.txt
type hsm_log.txt
del hsm_log.txt

ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "rm /userdata/data/tee/*"

:: Check the execution results
if %errorlevel% equ 0 (
    echo rm /userdata/data/tee/* success
) else (
    echo rm /userdata/data/tee/* failed
)

ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "rm "%REMOTE_PATH%"/efuse_map.bin.enc"

:: Check the execution results
if %errorlevel% equ 0 (
    echo remove efuse_map.bin.enc success
) else (
    echo remove efuse_map.bin.enc failed
    exit /b 1
)

ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --keep-autosense-reset"

:: Check the execution results
if %errorlevel% equ 0 (
    echo keep-autosense-reset success
    exit /b 0
) else (
    echo keep-autosense-reset failed
    exit /b 1
)


:hsm_recrypt
ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --prov-set-mode debug"

:: Check the execution results
if %errorlevel% equ 0 (
    echo set prov-set-mode debug success
) else (
    echo set prov-set-mode debug failed
    exit /b 1
)

ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --prov-imgs"

:: Check the execution results
if %errorlevel% equ 0 (
    echo provision_tool --prov-imgs success
) else (
    echo provision_tool --prov-imgs failed
    exit /b 1
)

:: provision finish, update lifecycle to OHP
ssh -o StrictHostKeyChecking=no ^
    -o UserKnownHostsFile=NUL ^
    -o LogLevel=ERROR ^
    %REMOTE_USER%@%REMOTE_IP% "provision_tool --prov-finish"

:: Check the execution results
if %errorlevel% equ 0 (
    echo provision_tool --prov-finish success
) else (
    echo provision_tool --prov-finish failed
    exit /b 1
)




