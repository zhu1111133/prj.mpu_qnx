#!/bin/bash

CMD_DIR=/app/testcase/S12_Display/bin/
CFG_DIR=/app/testcase/S12_Display/testsuite/cfg/vnode/soc/
if [ $2 == "1" ];then
	hw_id=0
elif [ $2 == "2" ];then
	hw_id=1
elif [ $2 == "3" ];then
	hw_id=01
fi

#workaround for clk set 148.5M
# devmem 0x37000044 32 0x4714f
# devmem 0x37000048 32 0x4714f

#reset
#devmem 0x37010010 32 0xffff
#devmem 0x37010010 32 0x0

# export LD_LIBRARY_PATH=/tmp/system/lib/:$LD_LIBRARY_PATH
if [ "$1" = "plane1_nv12_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_dsi_yuv422_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_dsi_yuv422_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_720p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_720p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv16_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv16_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv61_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv61_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv21_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv21_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuv420p_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuv420p_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuv422p_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuv422p_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuyv_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuyv_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yvyu_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuyv_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_argb_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_argb_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb565_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgb565_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb888_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgb888_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_8bpp_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_8bpp_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_csi_yuv422_1080p_oneshot" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_1080p_oneshot \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_ver_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_bg_ver_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_hor_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_bg_hor_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_alphablend_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_alphablend_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_roi_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_roi_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_contrast_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_constrast_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_bright_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_bright_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_hue_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_hue_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_saturation_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_saturation_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_alpha_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_alpha_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_gamma_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_gamma_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_upscale_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_upscale_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_upscale_flipxy_csi_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_upscale_flipxy_csi_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane6_tiled_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane6_tiled_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_gamma_csi_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_gamma_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane12_nv12_dsi0_rgb888_ti981_superframe_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane12_nv12_dsi0_rgb888_ti981_superframe_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "csi_vpg_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}csi_vpg_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "csi_vpg_yuv422_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}csi_vpg_yuv422_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "diag_plane1_nv12_csi_yuv422_1080p_30fps" ]; then
	dmesg -C
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_diag_plane1_nv12_csi_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu
	sleep 1
	let index=${2}-1
	let module=733+$index
	dmesg | grep "$module-19-NCF-Fixed" | grep "$index 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag start: Successful";else echo "Diag start: Failed";exit 1;fi;

	dmesg | grep "$module-19-NCF-Occur" | grep "$index 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag data: Successful";else echo "Diag data: Failed";exit 1;fi;

	dmesg | grep "$module-19-NCF-Occur" | grep "$index 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag output: Successful";else echo "Diag output: Failed";exit 1;fi;

elif [ "$1" = "diag_7v_bind_idu" ]; then
	dmesg -C
	/app/testcase/S09_VPS/testsuite/scripts/j6x_idu_test_case.sh 7V_bind_idu -r=400000 &
	proc_pid=`jobs -p`
	sleep 5
	dmesg | grep "733-19-NCF-Fixed" | grep "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag start: Successful";else echo "Diag start: Failed";exit 1;killall vpm_gtest;fi;

	dmesg -C
	i2ctransfer -f -y 1 w2@0x28 0x1 0x1e
	sleep 1
	dmesg | grep "733-19-NCF-Occur" | grep "0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag input: Successful";else echo "Diag input: Failed";exit 1;killall vpm_gtest;fi;

	dmesg -C
	i2ctransfer -f -y 1 w2@0x28 0x1 0x1f
	sleep 1
	dmesg | grep "733-19-NCF-Fixed" | grep "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag input recov: Successful";else echo "Diag input recov: Failed";exit 1;killall vpm_gtest;fi;

	dmesg -C
	devmem 0x37e704bc 32 0x0
	sleep 1
	dmesg | grep "733-19-NCF-Occur" | grep "0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag output: Successful";else echo "Diag output: Failed";exit 1;killall vpm_gtest;fi;

	dmesg -C
	devmem 0x37e704bc 32 0x1
	sleep 1
	dmesg | grep "733-19-NCF-Fixed" | grep "0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
	if [ "$?" -eq "0" ];then echo "Diag output recov: Successful";else echo "Diag output recov: Failed";exit 1;killall vpm_gtest;fi;

	killall vpm_gtest
	wait $proc_pid
	exit 0
# writeback case
elif [ "$1" = "plane1_nv12_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv21_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv21_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv61_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv61_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv16_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv16_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuv420p_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuv420p_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuv422p_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuv422p_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yuyv_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yuyv_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_yvyu_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_yvyu_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_uyvy_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_uyvy_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_vyuy_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_vyuy_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb565_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgb565_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb888_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgb888_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_argb_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_argb_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgba_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgba_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_8bpp_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_8bpp_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_contrast_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_contrast_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_bright_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_bright_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_saturation_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_saturation_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_hue_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_hue_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_alpha_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_alpha_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_scale_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_scale_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipx_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipx_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipy_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipy_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipxy_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipxy_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_alphablend_wb_nv12_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane4_alphablend_wb_nv12_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane4_ex_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e ${10} \
	-V ${CFG_DIR}idu_plane4_ex_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_enable_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e enable \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_enable_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_crop_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e crop \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_crop_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_crop-x_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e crop-x \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_crop-x_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_crop-y_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e crop-y \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_crop-y_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_xpos_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e xpos \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_xpos_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_ypos_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e ypos \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_ypos_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_alpha_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e alpha \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_alpha_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_ov-mode_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e ov-mode \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_ov-mode_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_global-alpha_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e global-alpha \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_global-alpha_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_rotation-x_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e rotation-x \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_rotation-x_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_rotation-y_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e rotation-y \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_rotation-y_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_rotation-xy_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e rotation-xy \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_rotation-xy_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_up-scaling_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e up-scaling \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_up-scaling_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_argb-endian_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e argb-endian \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_argb-endian_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_rgb565-convert_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e rgb565-convert \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_rgb565-convert_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_channel_base_cfg_bt601-709_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e bt601-709 \
	-V ${CFG_DIR}idu_plane4_channel_base_cfg_bt601-709_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_contrast_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e contrast \
	-V ${CFG_DIR}idu_plane4_output_cfg_contrast_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_bright_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e bright \
	-V ${CFG_DIR}idu_plane4_output_cfg_bright_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_sat_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e sat \
	-V ${CFG_DIR}idu_plane4_output_cfg_sat_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_hue_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e hue \
	-V ${CFG_DIR}idu_plane4_output_cfg_hue_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_dithering_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e dithering \
	-V ${CFG_DIR}idu_plane4_output_cfg_dithering_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_output_cfg_gamma_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e gamma \
	-V ${CFG_DIR}idu_plane4_output_cfg_gamma_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_layer_on_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e layer_on \
	-V ${CFG_DIR}idu_plane4_compat_api_layer_on_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_layer_off_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e layer_off \
	-V ${CFG_DIR}idu_plane4_compat_api_layer_off_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_set_layer_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e set_layer \
	-V ${CFG_DIR}idu_plane4_compat_api_set_layer_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_set_timing_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e set_timing \
	-V ${CFG_DIR}idu_plane4_compat_api_set_timing_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_get_gamma_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e get_gamma \
	-V ${CFG_DIR}idu_plane4_compat_api_get_gamma_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_set_gamma_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e set_gamma \
	-V ${CFG_DIR}idu_plane4_compat_api_set_gamma_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_get_upscaling_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e get_upscaling \
	-V ${CFG_DIR}idu_plane4_compat_api_get_upscaling_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_out_upscale_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e out_upscale \
	-V ${CFG_DIR}idu_plane4_compat_api_out_upscale_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane4_compat_api_set_upscaling_wb_yuv422_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e set_upscaling \
	-V ${CFG_DIR}idu_plane4_compat_api_out_upscale_wb_yuv422_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.plane_cfg_ex

elif [ "$1" = "plane1_nv12_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_rgb888_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_rgb888_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_bright_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_bright_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_hue_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_hue_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_contrast_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_contrast_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_saturation_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_saturation_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_ver_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_bg_ver_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "bg_hor_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_bg_hor_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipx_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipx_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipy_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipy_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_flipxy_wb_nv12_8x8_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_flipxy_wb_nv12_8x8_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv12_wb_nv12_1080p_oneshot" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_nv12_wb_nv12_1080p_oneshot \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "idu_func_all_api_wb" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e ${10} \
	-V ${CFG_DIR}idu_func_all_api_wb \
	--gtest_filter=DispVnodeFuncTest.idu_func_all_api

elif [ "$1" = "idu_func_all_api_loopback" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -e ${10} \
	-V ${CFG_DIR}idu_func_all_api_loopback \
	--gtest_filter=DispVnodeFuncTest.idu_func_all_api

elif [ "$1" = "layer_ctrl_wb_nv12_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_layer_ctrl_wb_nv12_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_layer_ctrl_loopback_rx

elif [ "$1" = "plane1_4k_nv12_wb_nv12_4k_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}idu_plane1_4k_nv12_wb_nv12_4k_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

else
	echo "[ERROR]no match case command"
	exit 1
fi
