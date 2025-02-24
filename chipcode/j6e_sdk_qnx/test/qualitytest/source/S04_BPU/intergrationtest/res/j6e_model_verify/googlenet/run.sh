#!/bin/bash
export LD_LIBRARY_PATH=../lib/:${LD_LIBRARY_PATH}
rm output/*
../bin/hbrt4-run-model -f googlenet_224x224_featuremap.hbm -i input.bin -n googlenet_224x224_featuremap -m Bpu30g -o output/ --log-level=Trace
