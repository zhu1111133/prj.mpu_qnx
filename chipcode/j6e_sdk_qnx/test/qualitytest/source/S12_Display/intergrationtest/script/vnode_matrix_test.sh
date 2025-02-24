#!/bin/bash

CMD_DIR=/app/testcase/S12_Display/bin/
CFG_DIR=/app/testcase/S12_Display/testsuite/cfg/vnode/matrix/
if [ $2 == "1" ];then
	hw_id=0
elif [ $2 == "2" ];then
	hw_id=1
elif [ $2 == "3" ];then
	hw_id=01
fi



if [ "$1" = "csi_vpg_rgb888_max96793_hdmi_1080p_60fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
	-V ${CFG_DIR}csi_vpg_rgb888_max96793_hdmi_1080p_60fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu

elif [ "$1" = "plane1_nv16_csi_max9295e_yuv422_1080p_30fps" ]; then

	if [ "$hw_id" == "01" ];then
		${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
		-V ${CFG_DIR}idu01_plane1_nv16_csi_max9295e_yuv422_1080p_30fps \
		--gtest_filter=DispVnodeFuncTest.feedback_idu
	else
		${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 \
		-V ${CFG_DIR}idu_plane1_nv16_csi_max9295e_yuv422_1080p_30fps \
		--gtest_filter=DispVnodeFuncTest.feedback_idu
	fi

elif [ "$1" = "plane1_nv16_csi_max9295e_max96712_rx0_1080p_30fps" ]; then
	${CMD_DIR}displayVnodeTest -d $2 -l $3 -D $7 -M $8 -C $9 -L 1 \
	-V ${CFG_DIR}idu_plane1_nv12_csi_yuv422_max9295_max96712_rx0_1080p_30fps \
	--gtest_filter=DispVnodeFuncTest.feedback_idu_loopback_rx

elif [ "$1" = "display_writeback_sample_test" ]; then
	rm -f idu0_sample_f*
	md5_value="ee329da86b0001b3cda9cce888220a41"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_writeback_sample
	if [ "$?" != "0" ];then
		exit 1
	fi
	md5_current=`md5sum idu0_sample_f* | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	if [[ $md5_current != $md5_value ]]
	then
		echo "md5_current:"$md5_current
		echo "md5_value:"$md5_value
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "display_oneshot_sample_test" ]; then
	rm -f idu0_sample_f*
	md5_value="ee329da86b0001b3cda9cce888220a41"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_oneshot_sample
	if [ "$?" != "0" ];then
		exit 1
	fi
	md5_current=`md5sum idu0_sample_f* | awk '{print $1}'| uniq | tail -n 1`
	if [[ $md5_current != $md5_value ]]
	then
		echo "md5_current:"$md5_current
		echo "md5_value:"$md5_value
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "display_bind_sample_test" ]; then
	rm -f p0_vin*.yuv
	md5_value="2dd4b5e055325604cdb466a331911f66"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh display_bind_sample &
	sleep 0.5
	/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh tr_1v_yuv_cim0_ddr_1080p_dummystd_idu config_TX0_VPG_LOOP_MAX9295E_MAX96712_CPHY R0 d5 r5
	md5_current=`md5sum p0_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	killall display_sample
	if [[ $md5_current != $md5_value ]]
	then
		echo "md5_current:"$md5_current
		echo "md5_value:"$md5_value
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "matrix_display_loopback_sample_tx0_test" ]; then
	rm -f p14_vin*.yuv
	md5_value="742f52e80e4dba0691ed8307b68c0a00"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx0
	if [ "$?" != "0" ];then
		exit 1
	fi
	md5_current=`md5sum p14_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	if [[ $md5_current != $md5_value ]]
	then
		echo "md5_current:"$md5_current
		echo "md5_value:"$md5_value
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "matrix_display_loopback_sample_tx1_test" ]; then
	rm -f p15_vin*.yuv
	md5_value="fbe0ae5e266852dcf18b91305ddca2c7"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx1
	if [ "$?" != "0" ];then
		exit 1
	fi
	md5_current=`md5sum p15_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	if [[ $md5_current != $md5_value ]]
	then
		echo "md5_current:"$md5_current
		echo "md5_value:"$md5_value
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "matrix_display_loopback_sample_tx01_test" ]; then
	rm -f p14_vin*.yuv
	rm -f p15_vin*.yuv
	md5_value1="742f52e80e4dba0691ed8307b68c0a00"
	md5_value2="4c66e6eb901bb984333cbca9c0068605"
	/app/sample/S83_Sample/S83E04_Module/display_sample/script/display_sample.sh matrix_display_loopback_sample_tx01
	if [ "$?" != "0" ];then
		exit 1
	fi
	md5_current1=`md5sum p14_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	md5_current2=`md5sum p15_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	if [[ $md5_current1 != $md5_value1 ]]
	then
		echo "md5_current1:"$md5_current1
		echo "md5_value1:"$md5_value1
		echo "TEST FAIL"
		exit 1
	fi
	if [[ $md5_current2 != $md5_value2 ]]
	then
		echo "md5_current1:"$md5_current2
		echo "md5_value1:"$md5_value2
		echo "TEST FAIL"
		exit 1
	fi
	exit 0

elif [ "$1" = "gpu_11v_sample_test" ]; then
	rm -f p0_vin*.yuv
	rm -f p1_vin*.yuv
	md5_value1="0f6eb6090cc01585df84a198b3ea4b2a,8785c9974336c1064b4a9254e609afc8"
	md5_value2="0c93e8b5d06931a8cd98758410cd016d,daced3cb18829811fa94dc8591460df6"
	/app/sample/S83_Sample/S83E04_Module/gpu_sample/gles/stitch_3v_8v_0_1_idu/stitch_3v_8v_0_1_idu --winsys_type=3 --benchmark=10 &
	sleep 0.5
	/app/testcase/S10_Camera/testsuite/scripts/hbn_camera_test.sh tr_2v_yuv_cim0_ddr_1080p_dummystd_idu config_TX01_VPG_LOOP_MAX9295E_MAX96712_CPHY R0 d5 r2
	md5_current1=`md5sum p0_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	md5_current2=`md5sum p1_vin*.yuv | awk '{print $1}'| sort | uniq| sed ':a;N;$!ba;s/\n/,/g'`
	killall stitch_3v_8v_0_1_idu
	if [[ $md5_current1 == "" ]]
	then
		echo "md5_current1:"$md5_current1
		echo "md5_value1:"$md5_value1
		echo "TEST FAIL"
		exit 1
	fi
	IFS=',' read -ra arr1 <<< "$md5_current1"

	for i in "${arr1[@]}"; do
		if echo "$md5_value1" | grep -q "$i"
		then
			:
		else
			echo "md5_current1:"$md5_current1
			echo "md5_value1:"$md5_value1
			echo "TEST FAIL"
			exit 1
		fi
	done

	if [[ $md5_current2 == "" ]]
	then
		echo "md5_current2:"$md5_current2
		echo "md5_value2:"$md5_value2
		echo "TEST FAIL"
		exit 1
	fi
	IFS=',' read -ra arr1 <<< "$md5_current2"

	for i in "${arr1[@]}"; do
		if echo "$md5_value1" | grep -q "$i"
		then
			:
		else
			echo "md5_current2:"$md5_current2
			echo "md5_value2:"$md5_value2
			echo "TEST FAIL"
			exit 1
		fi
	done
	exit 0
fi

