#!/bin/bash

export LD_LIBRARY_PATH=/app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/lib:$LD_LIBRARY_PATH
SAMPLE_DIR=/app/sample/S83_Sample/S83E06_Tros/vio_typical_sample
first_arg=$1 #获取第一个参数

if [ -n "$(ls *.yuv 2>/dev/null)" ]; then
    rm *.yuv
elif [ -n "$(ls *.h265 2>/dev/null)" ]; then
    rm *.h265
fi

${SAMPLE_DIR}/bin/vio_typical_sample \
-v /app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/cfg/4v_cpe4_031c_cim4_ddr_gdc0_stitch/vpm_config.json \
-c /app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/cfg/4v_cpe4_031c_cim4_ddr_gdc0_stitch/hb_j6dev.json \
-i /app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/cfg/4v_cpe4_031c_cim4_ddr_gdc0_stitch/idu_config.json \
-a /app/sample/S83_Sample/S83E06_Tros/vio_typical_sample/cfg/4v_cpe4_031c_cim4_ddr_gdc0_stitch/stitch_four_in_one_1080p.json \
-m 3840 -t 30000 -e 0
