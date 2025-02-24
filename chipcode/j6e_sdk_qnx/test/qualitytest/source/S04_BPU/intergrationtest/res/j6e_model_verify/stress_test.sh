#!/bin/bash
export LD_LIBRARY_PATH=lib/:${LD_LIBRARY_PATH}
/app/testcase/S04_BPU/feature_test/bin/bpu_os_test  -m resetnet50/resnet50_224x224_featuremap.hbm -d resetnet50/input.bin -a resnet50_224x224_featuremap -l 100000
