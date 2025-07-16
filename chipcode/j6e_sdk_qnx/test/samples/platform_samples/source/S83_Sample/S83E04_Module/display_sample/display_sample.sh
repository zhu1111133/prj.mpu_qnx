
#!/bin/bash

if [ -d "/dev/dri" ]; then
	is_linux=1
	_gpio=""
        BIN_DIR=/app/sample/S83_Sample/S83E04_Module/display_sample/bin/
else
	is_linux=0
	_gpio="_withgpio"
        BIN_DIR=/system/bin/
fi



if [ "$1" = "display_writeback_sample" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5    \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu_plane1_nv12_wb_nv12_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "display_oneshot_sample" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5  \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu_plane1_nv12_wb_nv12_1080p_oneshot/ \
       -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "display_bind_sample" ]; then
	${BIN_DIR}display_sample  -d 1 -l 10000 -B 1 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/vnode_hbn_ddr_pym_idu_mipitx_1080p${_gpio}/

elif [ "$1" = "display_loopback_sample_tx0" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5 -L 1 -m 16384 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu0_plane1_nv12_csi0_yuv422_max9295_max9296_rx4_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "display_loopback_sample_tx1" ]; then
	${BIN_DIR}display_sample -d 2 -D 5 -l 5 -L 1 -m 32768 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu1_plane1_nv12_csi1_yuv422_max9295_max9296_rx4_2_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "display_loopback_sample_tx01" ]; then
	${BIN_DIR}display_sample -d 3 -D 5 -l 5 -L 1 -m 49152 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/idu01_plane1_nv12_csi01_yuv422_max9295_max9296_rx4_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "matrix_display_loopback_sample_tx0" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5 -L 1 -m 16384 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/matrix_idu0_plane1_nv12_csi0_yuv422_max9295_max96712_rx0_1080p_30fps${_gpio}/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "matrix_display_loopback_sample_tx1" ]; then
	${BIN_DIR}display_sample -d 2 -D 5 -l 5 -L 1 -m 32768 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/matrix_idu1_plane1_nv12_csi1_yuv422_max9295_max96712_rx0_1080p_30fps${_gpio}/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "matrix_display_loopback_sample_tx01" ]; then
	${BIN_DIR}display_sample -d 3 -D 5 -l 5 -L 1 -m 49152 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/matrix_idu01_plane1_nv12_csi01_yuv422_max9295_max96712_rx0_1080p_30fps${_gpio}/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv

elif [ "$1" = "1v_ovx8b_rx0_cpe0_idu0_tx0_max9295e" ]; then
	${BIN_DIR}display_sample -T 100 -m 1024 -B 1 -s 1 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/1v_ovx8b_rx0_cpe0_idu0_tx0_max9295e${_gpio}/

elif [ "$1" = "matrix_display_loopback_sample_tx0_withdiag" ]; then
	${BIN_DIR}display_sample -d 1 -l 1800 -L 1 -m 16384 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/matrix_idu0_plane1_nv12_csi0_yuv422_max9295_max96712_rx0_1080p_30fps_withdiag/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/nv16_1920x1080.yuv
elif [ "$1" = "1v_ovx8b_rx0_cpe0_idu0_tx0_max96717" ]; then
	display_sample -T 500 -m 1024 -B 1 -s 1 \
        -V  /system/tools/display_sample/1v_ovx8b_rx0_cpe0_idu0_tx0_max96717${_gpio}/
elif [ "$1" = "1v_ovx8b_rx0_cpe0_idu1_tx1_max96717" ]; then
	display_sample -T 500 -m 1024 -B 1 -s 1 \
        -V  /system/tools/display_sample/1v_ovx8b_rx0_cpe0_idu1_tx1_max96717${_gpio}/

elif [ "$1" = "1v_imx728_rx0_cpe0_idu0_tx0_max96717_zeekr" ]; then
        echo "1v_imx728_rx0_cpe0_idu0_tx0_max96717_zeekr${_gpio}"
	display_sample -T 500 -m 1024 -B 1 -s 1 \
        -V  /system/tools/display_sample/1v_imx728_rx0_cpe0_idu0_tx0_max96717_zeekr${_gpio}/
elif [ "$1" = "1v_imx728_rx0_cpe0_idu1_tx1_max96717_zeekr" ]; then
        echo "1v_imx728_rx0_cpe0_idu1_tx1_max96717_zeekr${_gpio}"
	display_sample -T 500 -m 1024 -B 1 -s 1 \
        -V  /system/tools/display_sample/1v_imx728_rx0_cpe0_idu1_tx1_max96717_zeekr${_gpio}/

else
        echo "Not support:$1"
fi
