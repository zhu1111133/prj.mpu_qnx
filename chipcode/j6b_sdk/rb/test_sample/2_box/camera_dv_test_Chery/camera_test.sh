#!/bin/sh
# set pin for serializer
gpio_debug -g 456 0 1

/system/sbin/pfctl -d

export LD_LIBRARY_PATH=/opt/camera_dv_test/case_svc_isx031_B1B2_sample/:$LD_LIBRARY_PATH

i2ctransfer -y -f 2 w3@0x40 0x03 0x31 0x10
i2ctransfer -y -f 2 w3@0x42 0x03 0x31 0x10

i2ctransfer -y -f 2 w3@0x42 0x00 0x02 0x03
sleep 1
i2ctransfer -y -f 2 w3@0x42 0x00 0x02 0x43

i2ctransfer -y -f 2 w3@0x40 0x00 0x02 0x03
sleep 1
i2ctransfer -y -f 2 w3@0x40 0x00 0x02 0x43

# start SVC
/opt/camera_dv_test/camera_sample -c /opt/camera_dv_test/case_svc_isx031_B1B2_sample/hb_j6dev.json -v /opt/camera_dv_test/case_svc_isx031_B1B2_sample/vpm_config.json -r 0 -t b25 -s 1 &
sleep 1

# start FVC
/opt/camera_dv_test/camera_sample -c /opt/camera_dv_test/case_fvc_isp_online_x8d/hb_j6dev.json -v /opt/camera_dv_test/case_fvc_isp_online_x8d/vpm_config.json -r 0 -t b11 -s 1 -S 10085 



#sleep 1
#
## then start TX
#/opt/camera_dv_test/display_sample -V /opt/camera_dv_test/idu_plane1_nv12_csi_1080p_30fps_tmax96717_tunnel/ -p /opt/camera_dv_test/res/1080p.yuv -d 1 -l 100000