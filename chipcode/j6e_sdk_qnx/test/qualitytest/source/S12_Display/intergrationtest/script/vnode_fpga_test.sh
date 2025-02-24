#!/bin/bash

CMD_DIR=/app/testcase/S12_Display/bin/
CFG_DIR=/app/testcase/S12_Display/testsuite/cfg/vnode/fpga/
if [ $2 == "1" ];then
	hw_id=0
elif [ $2 == "2" ];then
	hw_id=1
elif [ $2 == "3" ];then
	hw_id=01
fi

if [ "$1" = "plane1_nv12_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv21_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv21_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv16_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv16_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv61_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv61_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuv420p_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_yuv420p_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuyv_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_yuyv_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yvyu_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_yvyu_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_uyvy_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_uyvy_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_vyuy_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_vyuy_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_argb_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_argb_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb888_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_rgb888_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_bright_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_bright_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_contrast_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_contrast_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_hue_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_hue_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_saturation_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_saturation_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_alpha_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_alpha_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_wb_nv12_640x480_oneshot" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_wb_nv12_640x480_oneshot \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane6_tile_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane6_tile_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_ver_wb_nv12_1280x720_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_bg_ver_wb_nv12_1280x720_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "flipx_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_flipx_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "flipy_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_flipy_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "flipxy_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_flipxy_wb_nv12_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "csi_vpg_nv16_1280x720_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}csi${hw_id}_vpg_nv16_1280x720_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_ver_nv16_csi_nv16_1280x720_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_bg_ver_nv16_csi${hw_id}_nv16_1280x720_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_ver_nv16_csi_nv16_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_bg_ver_nv16_csi${hw_id}_nv16_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_nv16_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_csi${hw_id}_nv16_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_dsi_ycc422_ti981_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane1_nv12_dsi${hw_id}_ycc422_ti981_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

#no pass
elif [ "$1" = "plane6_tile_csi_nv16_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane6_tile_csi${hw_id}_nv16_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

#no pass
elif [ "$1" = "plane6_roi_ex_csi_nv16_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane6_tile_csi${hw_id}_nv16_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

#no pass
elif [ "$1" = "plane6_roi_ex_wb_nv12_640x480_1fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 \
	-V ${CFG_DIR}idu${hw_id}_plane6_tile_csi${hw_id}_nv16_640x480_1fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

fi
