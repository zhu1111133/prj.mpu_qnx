#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
OUTPUT_DIR=$SCRIPT_DIR/output
PATH=$PATH:$SCRIPT_DIR

test_time=60
loading=100

mkdir -p $OUTPUT_DIR

if [ ! -f "$SCRIPT_DIR/hbvdspTest" ]; then
    echo "vdsp benchmark software not exist!"
    exit 1
fi

cp $SCRIPT_DIR/pym128.yuv /userdata
cp $SCRIPT_DIR/vdsp0 /userdata
chmod +x $SCRIPT_DIR/hbvdspTest

echo "$1" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
if ! [ $? -eq 0 ] || [ $1 -le 0 ]; then
	echo "Invalid test_time: $1, which should > 0"
	exit 1
fi

test_time=$1

echo "$2" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
if ! [ $? -eq 0 ] || [ $2 -lt 10 ] || [ $2 -gt 100 ]; then
	echo "Invalid loading: $2, which should in [10, 100]"
	exit 1
fi

loading=$2

hbvdspTest --gtest_filter=vdspStressTest.test_hb_vdsp_flip_thread_loading \
			 --dsp_id=0 \
			 --input_dir=/userdata/pym128.yuv \
			 --output_dir==/userdata/pym128flip.yuv \
			 --dsp_pathname=/userdata/vdsp0 \
			 --test_time=$test_time \
			 --loading=$loading >> $OUTPUT_DIR/data &

bash $SCRIPT_DIR/../monitor/monitor_vdsp.sh -s &
