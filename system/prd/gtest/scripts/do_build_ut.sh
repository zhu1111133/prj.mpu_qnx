#!/bin/bash
set -e

cp -r ../scripts ../../../vrte/unitest/

cd ../../../vrte
./do_build_unitest.sh -a x86_64

cd ./unitest/scripts
python ./execute.py
python ./utcoverage.py
