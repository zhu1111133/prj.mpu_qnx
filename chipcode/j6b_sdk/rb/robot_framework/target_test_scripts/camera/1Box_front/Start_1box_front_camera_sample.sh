#!/bin/ksh

camera_sample="/userdata/target_test_scripts/camera/camera_sample"

# Run camera sample
if [ -f "$camera_sample" ]; then
	echo "Start 1box front camera sample"
	chmod 755 "$camera_sample"
	"$camera_sample" -c /userdata/target_test_scripts/camera/1Box_front/hb_j6dev.json -v /userdata/target_test_scripts/camera/1Box_front/vpm_config.json -r 10000 -t b11 -s 1 > /userdata/target_test_scripts/camera/1Box_front/1b_front.log &
else
	echo "Error: Failed to start 1box front camera sample!"
fi
