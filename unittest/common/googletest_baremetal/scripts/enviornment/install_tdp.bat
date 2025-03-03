@echo off

@rem Since it is not distributed via any package manager, install from network drive
if not exist C:\MTC10Tools\ (
    echo Installing TDM Toolchain...
    xcopy /S /E "\\abtv1000.de.bosch.com\ito\MTC10Tools\MinGW\comp_5.1.0_tdm32" "C:\MTC10Tools\MinGW\comp_5.1.0_tdm32\"
)