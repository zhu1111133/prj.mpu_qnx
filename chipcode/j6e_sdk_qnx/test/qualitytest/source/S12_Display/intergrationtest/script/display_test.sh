#!/bin/bash

if [ -z "${LOGLEVEL}" ]; then
export LOGLEVEL=3
fi

LIB_DIR=/app/testcase/S12_Display/testsuite/script/
CFG_DIR=/app/testcase/S12_Display/testsuite/cfg/

loop=1
arch="vnode_soc"
time_ms=1000
idu_index=1
size="1080p"
fps="30"
check_md5=0
check_crc=0
dump=0
find_case=0
extra_str="?"
edit_case=0

while getopts ":a:xd:l:t:c:s:f:D:MCe:E" opt; do #不打印错误信息, -a -c需要参数 -b 不需要传参
	case $opt in
		a)
			arch=$OPTARG
			;;
		x)
			find_case=1
			;;
		d)
			idu_index=$OPTARG
			;;
		l)
			loop=$OPTARG
			;;
		c)
			test_case=$OPTARG
			;;
		t)
			time_ms=$OPTARG
			;;
		s)
			size=$OPTARG
			;;
		f)
			fps=$OPTARG
			;;
		D)
			dump=$OPTARG
			;;
		M)
			check_md5=1
			;;
		C)
			check_crc=1
			;;
		e)
			extra_str=$OPTARG
			;;
		E)
			edit_case=1
			;;
		:)
			echo "Option -$OPTARG requires an argument."
			exit 1
			;;
		?) #当有不认识的选项的时候arg为?
			echo "Invalid option: -$OPTARG"
			exit 1
			;;
	esac
done

if [ $find_case == 1 ]; then
	if [ "$arch" == "drm" ]; then
		grep \"\$1\" ${LIB_DIR}drm_test_case.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "vnode_soc" ]; then
		echo "#############################"
		echo "             CSI             "
		echo "#############################"
		grep \"\$1\" ${LIB_DIR}vnode_soc_test.sh | grep csi | awk -F '"' '{print $4}'
		echo "#############################"
		echo "           Writeback         "
		echo "#############################"
		grep \"\$1\" ${LIB_DIR}vnode_soc_test.sh | grep wb | awk -F '"' '{print $4}'
		echo "#############################"
		echo "             DSI             "
		echo "#############################"
		grep \"\$1\" ${LIB_DIR}vnode_soc_test.sh | grep dsi | awk -F '"' '{print $4}'
	elif [ "$arch" == "vnode_evm" ]; then
		echo "#############################"
		echo "             EVM            "
		echo "#############################"
		grep \"\$1\" ${LIB_DIR}vnode_evm_test.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "vnode_matrix" ]; then
		echo "#############################"
		echo "           Matrix            "
		echo "#############################"
		grep \"\$1\" ${LIB_DIR}vnode_matrix_test.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "idu_stl" ]; then
		grep \"\$2\" ${LIB_DIR}idu_stl_test.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "mipidev_stl" ]; then
		grep \"\$2\" ${LIB_DIR}mipi_dev_stl_test.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "mipidsi_stl" ]; then
		grep \"\$2\" ${LIB_DIR}mipi_dsi_stl_test.sh | awk -F '"' '{print $4}'
	elif [ "$arch" == "drv" ]; then
		grep \"\$1\" ${LIB_DIR}display_drv_test.sh | awk -F '"' '{print $4}'
	fi
	exit 0
fi

if [ $edit_case == 1 ]; then
	if [ "$arch" == "drm" ]; then
		echo "don't support edit drm case"
	elif [ "$arch" == "vnode_soc" ]; then
		find $CFG_DIR/vnode/soc/ | grep "$test_case"
		if [ $? == "1" ]; then
			echo "don't support edit $test_case"
			exit 1
		fi
		vi $CFG_DIR/vnode/soc/idu_$test_case/idu_config.json
	elif [ "$arch" == "vnode_evm" ]; then
		find $CFG_DIR/vnode/evm/ | grep "$test_case"
		if [ $? == "1" ]; then
			echo "don't support edit $test_case"
			exit 1
		fi
		vi $CFG_DIR/vnode/evm/idu_$test_case/idu_config.json
	elif [ "$arch" == "vnode_matrix" ]; then
		find $CFG_DIR/vnode/matrix/ | grep "$test_case"
		if [ $? == "1" ]; then
			echo "don't support edit $test_case"
			exit 1
		fi
		vi $CFG_DIR/vnode/matrix/idu_$test_case/idu_config.json
	fi
	exit 0
fi

if [ "$arch" == "drm" ]; then
	${LIB_DIR}drm_test_case.sh ${test_case}
elif [ "$arch" == "vnode_soc" ]; then
	${LIB_DIR}vnode_soc_test.sh ${test_case} ${idu_index} ${loop} ${time_ms} ${size} ${fps} ${dump} ${check_md5} ${check_crc} ${extra_str}
elif [ "$arch" == "vnode_evm" ]; then
	${LIB_DIR}vnode_evm_test.sh ${test_case} ${idu_index} ${loop} ${time_ms} ${size} ${fps} ${dump} ${check_md5} ${check_crc} ${extra_str}
elif [ "$arch" == "vnode_matrix" ]; then
	${LIB_DIR}vnode_matrix_test.sh ${test_case} ${idu_index} ${loop} ${time_ms} ${size} ${fps} ${dump} ${check_md5} ${check_crc} ${extra_str}
elif [ "$arch" == "idu_stl" ]; then
	${LIB_DIR}idu_stl_test.sh ${idu_index} ${test_case}
elif [ "$arch" == "mipidev_stl" ]; then
	${LIB_DIR}mipi_dev_stl_test.sh ${idu_index} ${test_case}
elif [ "$arch" == "mipidsi_stl" ]; then
	${LIB_DIR}mipi_dsi_stl_test.sh ${idu_index} ${test_case}
elif [ "$arch" == "drv" ]; then
	${LIB_DIR}display_drv_test.sh ${idu_index} ${test_case}
fi

