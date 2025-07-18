#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
INPUT_DIR=$SCRIPT_DIR/
OUTPUT_DIR=$SCRIPT_DIR/output/

mkdir -p $INPUT_DIR $OUTPUT_DIR
PATH=$PATH:$SCRIPT_DIR

vpu_framerate=100
jpu_framerate=150

jpu_test_time=1000000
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
	echo "Invalid jpu_test_time: $1, which should > 0"
	exit 1
fi

jpu_test_time=$1

echo "$2" | [ -n "`sed -n '/^[0-9][0-9]*$/p'`" ]
if ! [ $? -eq 0 ] || [ $2 -le 0 ]; then
	echo "Invalid vpu_test_time: $2, which should > 0"
	exit 1
fi

vpu_test_time=$2

chmod +x $SCRIPT_DIR/multimedia_test

bash $SCRIPT_DIR/../monitor/monitor_codec.sh -s &

LOGLEVEL=2
multimedia_test --gtest_filter=MediaCodecTest.test_stability_multi_encoding_case \
		  --test_rcmode=5 \
		  --test_bufmode=1 \
		  --pic_width=3840 \
		  --pic_height=2160 \
		  --test_time=$vpu_test_time \
		  --test_thread=2 \
		  --test_framerate=$vpu_framerate \
		  --input_dir=$INPUT_DIR/res \
		  --output_dir=$OUTPUT_DIR >> $OUTPUT_DIR/data &

multimedia_test --gtest_filter=MediaCodecJpegTest.test_poll_encoding_case_multi_thread \
		  --pic_width=3840 \
		  --pic_height=2160 \
		  --test_codec=8 \
		  --test_time=$jpu_test_time \
		  --test_pf=1 \
		  --test_md5=0 \
		  --test_thread=2 \
		  --test_pixfmt=1 \
		  --test_bufmode=1 \
		  --test_readonce=1 \
		  --test_framerate=$jpu_framerate \
		  --input_dir=$INPUT_DIR/res \
		  --output_dir=$OUTPUT_DIR >> $OUTPUT_DIR/data &
