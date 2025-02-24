#!/bin/bash

if [ -z "${LOGLEVEL}" ]; then
export LOGLEVEL=3
fi

loop=$(($RANDOM % 10 + 1))

if [ "$1" == "idu_vnode_hbn_open_close" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispVnodeTest.idu_vnode_hbn_open_close]"
	./displayTest -l $loop --gtest_filter=DispVnodeTest.idu_vnode_hbn_open_close
elif [ "$1" == "idu_vnode_hbn_init_deinit" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispVnodeTest.idu_vnode_hbn_init_deinit]"
	./displayTest -l $loop -V "/usr/share/idu/vnode_hbn_1l_ddr_idu0_csi0_1080p/vpf_config.json" --gtest_filter=DispDrmTest.idu_vnode_hbn_init_deinit
elif [ "$1" == "idu_drm_open_close_open_invalid_fd" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close_open_invalid_fd]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close_open_invalid_fd
elif [ "$1" == "idu_drm_open_close_close_invalid_fd" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close_close_invalid_fd]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close_close_invalid_fd
elif [ "$1" == "idu_drm_open_close" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_open_close
elif [ "$1" == "idu_drm_get_version" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_get_version]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_get_version
elif [ "$1" == "idu_drm_get_resources" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_get_resources]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.idu_drm_get_resources
elif [ "$1" == "alldrm_single" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmTest.*]"
	./displayTest -l $loop --gtest_filter=DispDrmTest.*
elif [ "$1" == "alldrm_combine" ]; then
	echo "RUN [displayTest -l $loop --gtest_filter=DispDrmDapiRange_C/DispDrmWHapiTest_C.*]"
	./displayTest -l $loop --gtest_filter=DispDrmDapiRange_C/DispDrmWHapiTest_C.*
fi