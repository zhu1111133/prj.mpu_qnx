#!/bin/bash
export LD_LIBRARY_PATH=../lib/:${LD_LIBRARY_PATH}
rm output/*
../bin/hbrt4-run-model -i 'input.bin:{"stride":672}' -f yolov5x_672x672_nv12.hbm -n yolov5x_672x672_nv12 -m Bpu30g -o output/ --log-level=Trace
