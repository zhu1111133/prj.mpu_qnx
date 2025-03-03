#!/bin/sh

dispatch_unit=$1
sensor=$2
command=$3

if [[ $sensor == "ar0233_sunny" ]]; then
    vpm_cfg=./vpm_config_1920_1280_4_pipe_cim_dma_port0_isp1_rx3.json
    vpm_cfg_additional=./vpm_config_1920_1280_4_pipe_cim_dma_port4_isp0_rx2.json
    cam_cfg=./hb_j6dvb_ar0233_sunny_1920_1280_4_pipe_port0.json
    cam_cfg_additional=./hb_j6dvb_ar0233_sunny_1920_1280_4_pipe_port4.json
elif [[ $sensor == "ar0233_sensing" ]]; then
    vpm_cfg=./vpm_config_1920_1280_4_pipe_cim_dma_port0_isp1_rx3.json
    vpm_cfg_additional=./vpm_config_1920_1280_4_pipe_cim_dma_port4_isp0_rx2.json
    cam_cfg=./hb_j6dvb_ar0233_sensing_1920_1280_4_pipe_port0.json
    cam_cfg_additional=./hb_j6dvb_ar0233_sensing_1920_1280_4_pipe_port4.json
elif [[ $sensor == "ovx3c" ]]; then
    vpm_cfg=./vpm_config_1920_1280_4_pipe_cim0_ddr_isp0_manual.json
    vpm_cfg_additional=./vpm_config_1920_1280_4_pipe_cim4_ddr_isp1_manual.json
    cam_cfg=./hb_j6dev_4v_96712_4x_ovx3c_f60_lce.json
    cam_cfg_additional=./hb_j6dev_4v_96724_4x_ovx3c_f60_lce.json
fi

if [[ $dispatch_unit == "single_thread" ]]; then
    ./isp_api_test -v ${vpm_cfg} -c ${cam_cfg} -m 15 -n 15 -i 0 -T 1 --gtest_filter=${command}
elif [[ $dispatch_unit == "multi_thread" ]]; then
    ./isp_api_test -v ${vpm_cfg} -c ${cam_cfg} -m 15 -n 15 -i 0 -T 15 --gtest_filter=${command}
elif [[ $dispatch_unit == "multi_process" ]]; then
    ./isp_api_test -v ${vpm_cfg} -c ${cam_cfg} -m 15 -n 15 -i 0 -T 15 --gtest_filter=${command} &
    ./isp_api_test -v ${vpm_cfg_additional} -c ${cam_cfg_additional} -m 240 -n 240 -i 0 -T 240 --gtest_filter=${command}
fi
