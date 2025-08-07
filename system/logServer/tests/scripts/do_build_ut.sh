#!/bin/bash
set -e
cd ../../../../unittest/
./do_build_unitest.sh -P ppj_fvg4 J6E 


 
cd ../system/logServer/tests/scripts

python3 execute.py
sleep 1
python3 utcoverage.py
