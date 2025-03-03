#!/bin/bash

CMD_DIR=/app/testcase/S12_Display/bin/
CFG_DIR=/app/testcase/S12_Display/testsuite/cfg/vnode/evm/
if [ $2 == "1" ];then
	hw_id=0
elif [ $2 == "2" ];then
	hw_id=1
elif [ $2 == "3" ];then
	hw_id=01
fi

if [ "$1" = "plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 1 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_csi${hw_id}_yuv422_max9295_max9296_rx${hw_id}_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_loopback_rx

elif [ "$1" = "plane1_nv12_csi_yuv422_max9295_max9296_rx_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 1 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_csi${hw_id}_yuv422_max9295_max9296_rx${hw_id}_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_loopback_rx

elif [ "$1" = "plane1_nv12_csi_yuv422_max9295_max9296_rx_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 1 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_csi${hw_id}_yuv422_max9295_max9296_rx${hw_id}_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_loopback_rx

elif [ "$1" = "stop_cfg_start_csi_yuv422_max9295_max9296_rx_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 1 \
	-V ${CFG_DIR}idu${hw_id}_stop_cfg_start_csi${hw_id}_yuv422_max9295_max9296_rx${hw_id}_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_start_cfg_stop_loopback_rx

elif [ "$1" = "stop_cfg_start_dsi_hdmi_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 0 \
	-V ${CFG_DIR}idu_stop_cfg_start_dsi_hdmi_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_start_cfg_stop_loopback_rx

elif [ "$1" = "plane1_nv12_csi_yuv422_max9295_hdmi_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_max9295_hdmi_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_max96793_hdmi_1080p_60fps_evm" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_max96793_hdmi_1080p_60fps_evm \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_rgb888_max96793_hdmi_1080p_60fps_evm" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_rgb888_max96793_hdmi_1080p_60fps_evm \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_max9295e_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_max9295e_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_hdmi_4k_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_hdmi_4k_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_hdmi_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_hdmi_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_dsi_rgb888_hdmi_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_dsi_rgb888_hdmi_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_dsi_ycbcr_hdmi_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_dsi_ycbcr_hdmi_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "csi_vpg_hdmi_yuv422_1080p_60fps" ]; then
	echo 22 > /sys/kernel/debug/mipi_csi_dev0/vpg_hs
	echo 74 > /sys/kernel/debug/mipi_csi_dev0/vpg_hbp
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}csi_vpg_hdmi_yuv422_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_dsi_ds981_yuv422_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_dsi_ds981_yuv422_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

fi