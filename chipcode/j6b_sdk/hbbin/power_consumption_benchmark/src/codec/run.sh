#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
INPUT_DIR=$SCRIPT_DIR/
OUTPUT_DIR=$SCRIPT_DIR/output/

mkdir -p $INPUT_DIR $OUTPUT_DIR
PATH=$PATH:$SCRIPT_DIR

vpu_framerate=65

vpu_test_time=1000000

if [ ! -f "$SCRIPT_DIR/multimedia_test" ]; then
    echo "codec benchmark software not exist!"
    exit 1
fi

if [ ! -f "$SCRIPT_DIR/res/input_3840x2160_nv12.yuv" ]; then
    echo "codec benchmark resource input_3840x2160_nv12.yuv not exist!"
    exit 1
fi

if [ ! -f "$SCRIPT_DIR/res/input_3840x2160_yuv420p.yuv" ]; then
    echo "codec benchmark resource input_3840x2160_yuv420p.yuv not exist!"
    exit 1
fi

echo "$1" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
if ! [ $? -eq 0 ] || [ $1 -le 0 ]; then
	echo "Invalid vpu_test_time: $1, which should > 0"
	exit 1
fi

vpu_test_time=$1

chmod +x $SCRIPT_DIR/multimedia_test

bash $SCRIPT_DIR/../monitor/monitor_codec.sh -s &

LOGLEVEL=2
multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case \
		  --test_rcmode=5 \
		  --test_bufmode=1 \
		  --test_readonce=1 \
		  --pic_width=3840 \
		  --pic_height=2160 \
		  --test_time=$vpu_test_time \
		  --test_thread=1 \
		  --test_framerate=$vpu_framerate \
		  --input_dir=$INPUT_DIR/res \
		  --output_dir=$OUTPUT_DIR >> $OUTPUT_DIR/data &
