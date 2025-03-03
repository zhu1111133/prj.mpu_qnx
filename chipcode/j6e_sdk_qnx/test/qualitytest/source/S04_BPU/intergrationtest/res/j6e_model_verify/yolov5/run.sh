#!/bin/bash
export LD_LIBRARY_PATH=../lib/:${LD_LIBRARY_PATH}
rm output/*
../bin/hbrt4-run-model -f yolov5x_672x672_featuremap.hbm -i input.bin -n yolov5x_672x672_featuremap -m Bpu30g -o output/ --log-level=Trace
