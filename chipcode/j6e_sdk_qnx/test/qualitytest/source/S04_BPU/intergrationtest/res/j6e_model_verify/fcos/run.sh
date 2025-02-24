#!/bin/bash
export LD_LIBRARY_PATH=../lib/:${LD_LIBRARY_PATH}
rm output/*
../bin/hbrt4-run-model -i 'input.bin:{"stride":512}' -f fcos_efficientnetb0_mscoco.hbm -n fcos_efficientnetb0_mscoco -m Bpu30g -o output/ --log-level=Trace
