@echo off
set SCRIPTLOCATION=%~dp0

SET TARGET=1
IF [%1]==[] (
    echo "No commandline for 1st arg given, please choose:"
    echo "Options:"
    echo "0: _TCC_ExM_Helix Tools"
    SET /P TARGET="Choose: "
) ELSE (
    SET TARGET=%1
)

IF "%TARGET%"=="0" SET INSTALL_VERSION="_TCC_ExM_Helix.xml"

set "TCC_COMMAND=%SystemRoot%\system32\WindowsPowerShell\v1.0\powershell.exe -file C:\TCC\Base\InstallToolCollection\InstallToolCollection.ps1"
echo #Running command: %TCC_COMMAND% %SCRIPTLOCATION%\%INSTALL_VERSION%
%TCC_COMMAND% %SCRIPTLOCATION%\%INSTALL_VERSION%
