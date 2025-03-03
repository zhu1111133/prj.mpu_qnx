@echo off
rem **********************************************************************************************************************
rem *
rem * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018-2021. All rights reserved.
rem * The reproduction, distribution and utilization of this document as well as the communication of its contents to
rem * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
rem * All rights reserved in the event of the grant of a patent, utility model or design.
rem *
rem **********************************************************************************************************************
echo "Run %0 (date: %DATE%  %TIME%), user: %username%, node: %computername%)"

echo **********************************************************************************************************************
echo *
echo *                      Script to download files to qemu-target
echo *
echo **********************************************************************************************************************

set USER=root
set BIN_FOLDER=_bin_qnx_x86_64
set REPONAME=stm-aap-state-manager-project

pscp -scp -P 2210 -pw root %BIN_FOLDER%/%REPONAME%/bin/* %USER%@localhost:/opt/vrte/%REPONAME%/bin/
pscp -scp -P 2210 -pw root %BIN_FOLDER%/%REPONAME%/lib/*.so %USER%@localhost:/opt/vrte/%REPONAME%/lib/

:QUIT
