@echo off
echo **********************************************************************************************************************
echo *
echo * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
echo * The reproduction, distribution and utilization of this document as well as the communication of its contents to
echo * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
echo * All rights reserved in the event of the grant of a patent, utility model or design.
echo *
echo **********************************************************************************************************************
setlocal enabledelayedexpansion
echo   Script:    %0
echo   Date:      %DATE%  %TIME%
echo   Node:      %computername%
echo   User:      %username%
echo.



cd /D %~dp0
set ROOT_DIR=%~dp0

echo generate proxy skeleton
dir /b %ROOT_DIR%\cfg\IT_ShortInterval_TransformationProps.arxml
if %ERRORLEVEL% == 0 (
    echo Transformation properties for event serialization found
    call ..\..\..\_tools\vrte_fs_processor_cli\vrte_fs.exe -b %ROOT_DIR%\ -fp **.arxml comapi -o %ROOT_DIR%\_gen_slzron
    if %ERRORLEVEL% == 0 (
        echo generated proxy skeleton
    ) else (
       echo cannot generate proxy skeleton
       exit /b 1
    )
) else (
    echo Serialization is not active!
    call ..\..\..\_tools\vrte_fs_processor_cli\vrte_fs.exe -b %ROOT_DIR%\ -fp **.arxml comapi -o %ROOT_DIR%\_gen
    if %ERRORLEVEL% == 0 (
        echo generated proxy skeleton
    ) else (
       echo cannot generate proxy skeleton
       exit /b 1
    )
)

echo generate dsomeip jsons
call ..\..\..\_tools\vrte_fs_processor_cli\vrte_fs.exe -b %ROOT_DIR%\ -fp **.arxml dSOMEIP -o %ROOT_DIR%\cfg
if %ERRORLEVEL% == 0 (
    echo generated dsomeip jsons
) else (
   echo cannot generate dsomeip jsons
   exit /b 1
)

exit /b 0

pause
