@echo off
set SCRIPTLOCATION=%~dp0
cd %SCRIPTLOCATION%

:: Setup path to support run qt,qnx,cmake,cygwin and boost
SET PATH=C:\TCC\Tools\python3\3.6.5-6_WIN64;%PATH%	

powershell "python.exe %SCRIPTLOCATION%..\..\check_qaview.py --qaview_csv %SCRIPTLOCATION%..\testdata\expected\qacli-view.csv -f9 0 -f8 0 -i 2659 | tee output.txt"
REM powershell "python.exe ..\check_qaview.py --qaview_csv qacli-view.csv | tee output2.txt"