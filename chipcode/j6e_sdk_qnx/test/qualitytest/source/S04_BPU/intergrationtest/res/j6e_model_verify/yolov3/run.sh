#!/bin/bash
export LD_LIBRARY_PATH=../lib/:${LD_LIBRARY_PATH}
rm output/*
../bin/hbrt4-run-model -f yolov3_darknet53_416x416_featuremap.hbm -i input.bin -n yolov3_darknet53_416x416_featuremap -m Bpu30g -o output/ --log-level=Trace
