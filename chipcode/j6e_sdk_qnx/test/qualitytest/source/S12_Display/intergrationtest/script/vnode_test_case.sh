#!/bin/bash
CMD_DIR=/app/bin/display/

if [ "$1" = "vapi_api_test" ]; then
	echo "RUN [displayTest -l $3 --gtest_filter=DispVnodeVapiRange_*]"
	displayTest -l $3 --gtest_filter=DispVnodeVapiRange_*
elif [ "$1" = "vapi_1l_hbmem_pattern" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	fi
elif [ "$1" = "vapi_4l_hbmem_pattern" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu1_csi1_1080p/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	fi
elif [ "$1" = "vapi_4l_roi_cfg_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_4l_roi_cfg_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_4l_roi_cfg_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_4l_roi_cfg_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_4l_roi_cfg_ex
	fi
elif [ "$1" = "vapi_4l_roi_cfg" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_roi_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_roi_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_roi_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_roi_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_pattern
	fi
elif [ "$1" = "vapi_1l_hbmem_nv16" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv16_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv16_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv16_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv16_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_nv61" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv61_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv61_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv61_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv61_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_nv12" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv12_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv12_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv12_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv12_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_nv21" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv21_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv21_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv21_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_nv21_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_yuv420p" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv420p_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv420p_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv420p_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv420p_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_yuv422p" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv422p_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv422p_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv422p_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuv422p_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_yuyv422" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuyv422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuyv422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuyv422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yuyv422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_yvyu422" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yvyu422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yvyu422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yvyu422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_yvyu422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_uyvy422" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_uyvy422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_uyvy422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_uyvy422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_uyvy422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_vyuy422" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_vyuy422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_vyuy422_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_vyuy422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_vyuy422_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_rgb565" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb565_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb565_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb565_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb565_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_rgb888" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb888_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb888_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb888_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_rgb888_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_ar24" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_ra24" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ra24_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ra24_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ra24_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ra24_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_8bpp" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_1l_hbmem_writeback_rgb888" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_wb_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_writeback]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_wb_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_writeback
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_alpha" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_alpha_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_alpha_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_contrast" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_contrast_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_contrast_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_bright" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_bright_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_bright_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_saturation" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_saturation_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_saturation_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_hue" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_hue_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_hue_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_contrast_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_contrast_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_contrast_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_bright_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_bright_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_bright_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_bright_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_saturation_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_saturation_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_saturation_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_bright_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_hue_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_hue_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_hue_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_bright_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_4l_hbmem_alpha_ex" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_alpha_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_alpha_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_4l_alpha_ddr_idu0_csi0_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_alpha_ex
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_alpha_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
elif [ "$1" = "vapi_hbmem_wb" ]; then
	if [ $2 = "1" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_wb_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_writeback]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_ar24_ddr_idu0_wb_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_writeback
	elif [ $2 = "2" ]; then
		echo "RUN [displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_alpha_ex]"
		displayTest -d $2 -l $3 -t $4 -V /usr/share/idu/vnode_vapi_1l_8bpp_ddr_idu1_csi1_${5}_${6}fps/idu_config.json --gtest_filter=DispVnodeFuncTest.vapi_hbmem_importdata
	fi
fi