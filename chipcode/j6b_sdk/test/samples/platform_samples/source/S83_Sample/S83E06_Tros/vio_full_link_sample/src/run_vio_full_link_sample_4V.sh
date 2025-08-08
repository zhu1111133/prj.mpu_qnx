#!/bin/bash

export LD_LIBRARY_PATH=/app/sample/S83_Sample/S83E06_Tros/vio_full_link_sample/lib:$LD_LIBRARY_PATH
SAMPLE_DIR=/app/sample/S83_Sample/S83E06_Tros/vio_full_link_sample
first_arg=$1 #获取第一个参数

if [ -n "$(ls *.yuv 2>/dev/null)" ]; then
    rm *.yuv
elif [ -n "$(ls *.h265 2>/dev/null)" ]; then
    rm *.h265
fi

${SAMPLE_DIR}/bin/vio_full_link_sample \
-v ${SAMPLE_DIR}/cfg/Scenario_4V_cpe1_sen_cim1_isp1_pym1_mode1_sample/vpm_config.json \
-c ${SAMPLE_DIR}/cfg/Scenario_4V_cpe1_sen_cim1_isp1_pym1_mode1_sample/hb_j6dev.json \
-O ${SAMPLE_DIR}/res/fcos.hbm -m 15 -o 15 -j 15 -l 1000 -s 10 -f 10 -e 0
