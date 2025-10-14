#!/bin/sh

SCRIPT_PATH=$(dirname $(realpath -s $0))
SENSOR_DIR=$(realpath ${SCRIPT_PATH}/../hbre/camsys/libcam/src/sensor/)
TARGET_HOST=j6b-b0

echo $SENSOR_DIR

ssh $TARGET_HOST "mount -u -o rw /usr/hobot"

scp $SENSOR_DIR/sc121at/aarch64/so.le/libsc121at.so $TARGET_HOST:/usr/hobot/lib/sensor/
scp -r ./test_sample/2_box/case_svc_sc121at $TARGET_HOST:/asw/

ssh $TARGET_HOST "sync"