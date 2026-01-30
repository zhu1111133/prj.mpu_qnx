
#!/bin/bash

BIN_DIR=/app/sample/S83_Sample/S83E04_Module/display_sample/bin/

if [ "$1" = "display_oneshot_sample" ]; then
	${BIN_DIR}display_sample -d 1 -l 500  \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/evm_plus_idu_plane1_nv12_oneshot_csi_1080p_30fps_tmax96717/ \
       -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/1080p.yuv

elif [ "$1" = "evm_plus_loopback_sample_tx0" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5 -L 1 -m 3 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/evm_plus_idu_plane1_nv12_csi_tmax96717_max96724_rx4_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/1080p.yuv

elif [ "$1" = "evm_plus_1v_ovx8d_rx0_cpe0_idu0_tx0_tmax96717" ]; then
	${BIN_DIR}display_sample -T 100 -m 3 -B 1 -s 1 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/ovx8d_1v_4k_rx0_cim_isp_pym_idu_tx_tmax96717/

elif [ "$1" = "onebox_loopback_sample_tx0" ]; then
	${BIN_DIR}display_sample -d 1 -D 5 -l 5 -L 1 -m 1 \
        -V /app/sample/S83_Sample/S83E04_Module/display_sample/cfg/onebox_idu_plane1_nv12_csi_tmax96717_max96714_rx4_1080p_30fps/ \
        -p /app/sample/S83_Sample/S83E04_Module/display_sample/res/1080p.yuv

fi
