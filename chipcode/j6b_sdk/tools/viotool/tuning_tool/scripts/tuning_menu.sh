#!/bin/sh

# menu for j5 tuning.
# sourced by run_tuning.sh.
# -- by lmg 20210521.

# common func.
# $1 - subdir of case, empty as drop
# $2 - camera index, empty as 0
boardid=`hrut_boardid`
soc_name=`cat /sys/class/boardinfo/soc_name`
folder=''

if [ $boardid == "0xE8" ]; then
	folder='starfish'
elif [ $boardid == "0xDB" ]; then
	folder='brandy'
elif [ $soc_name == "J6P" ]; then
	folder='j6p'
elif [ $soc_name == "J6B" ]; then
	folder='j6b'
else
	folder='j6e'
fi
if [ ! -z "$TUNING_BOARD" ]; then
	folder="$TUNING_BOARD"
fi
echo "Folder: $folder"
setup_case()
{
	if [ -z "$1" ]; then
		return
	fi
	if [ ! -d ${VPATH}/$1 ]; then
		echo "** ${VPATH} no case sub: $1"
		if [ -z "${notrun}" ]; then
			exit 1
		fi
	fi
	if [ ! -z "${exec_bysh}" ]; then
		ITEMS_EXEC="${exec_bysh} $1"
	else
		if [ -z "$2" ]; then
			# use cam json of subdir with config_0.
			CID=0
		else
			# use cjson of cam/cfg.
			CID=$2
		fi
		# use cam&vpm json of subdir.
		CJSON=$1/${CJSON}
		VJSON=$1/vpm_config.json
	fi
}

# $1 - width
# $2 - height
# $3 - format: data_width: 8,10,12,16,... (0 as 12)
# $4 - format: bayer_start: 0-R,1-GR,2-GB,3-B,4-IR,5-C,6-CY
# $5 - format: bayer_pattern: 0-RGGB,1-RCCB,2-RIRGB,3-RGIRB,4-RCCB,5-RYYCY
# $6 - format: max_bit_width: 12,16,20,24 (0 as 24)
# $7 - ynr: enable/disable
# $8 - rgbir: rgbir/NULL
setup_feedback()
{
	if [ "$8" == "rgbir" ]; then
		if [ "$7" == "disable" ]; then
			setup_case ${folder}/tuning_feedback_ddr_rgbir_isp_common
		elif [ "$7" == "enable" ]; then
			setup_case ${folder}/tuning_feedback_ddr_rgbir_isp_ynr_common
			YNR=1
		else
			echo "ynr setup error"
		fi
	else
		if [ "$7" == "disable" ]; then
			setup_case ${folder}/tuning_feedback_ddr_isp_common
		elif [ "$7" == "enable" ]; then
			setup_case ${folder}/tuning_feedback_ddr_isp_ynr_common
			YNR=1
		else
			echo "ynr setup error"
		fi
	fi

	if [ -f ${VPATH}/${VJSON} ]; then
		if [ ! -z "$1" ]; then
			json_setval ${VPATH}/${VJSON} width $1
			if [[ "$7" == "enable"  && "$8" != "rgbir" ]]; then
				json_setval ${VPATH}/${VJSON} src_in_width $1
				json_setval ${VPATH}/${VJSON} src_in_stride_y $1
				json_setval ${VPATH}/${VJSON} src_in_stride_uv $1
				json_setval ${VPATH}/${VJSON} ds_roi_region_width $1
				json_setval ${VPATH}/${VJSON} ds_roi_wstride_y $1
				json_setval ${VPATH}/${VJSON} ds_roi_wstride_uv $1
				json_setval ${VPATH}/${VJSON} ds_roi_out_width $1
			fi
		fi
		if [ ! -z "$2" ]; then
			json_setval ${VPATH}/${VJSON} height $2
			if [[ "$7" == "enable" && "$8" != "rgbir" ]]; then
				json_setval ${VPATH}/${VJSON} src_in_height $2
				json_setval ${VPATH}/${VJSON} ds_roi_region_height $2
				json_setval ${VPATH}/${VJSON} ds_roi_out_height $2
			fi
		fi

		if [ "$8" == "rgbir" ]; then
			if [ "$3" == "10" ]; then
				json_setval ${VPATH}/${VJSON} format 43
			elif [ "$3" == "12" ]; then
				json_setval ${VPATH}/${VJSON} format 44
			fi
		fi
	fi
	if [ -f ${CPATH}/${CJSON} ]; then
		fmt_do=
		fmt=0
		if [ ! -z "$3" ]; then
			fmt=$(($3))
			fmt_do=y
		fi
		if [ ! -z "$4" ]; then
			fmt=$((${fmt} + ($4 << 8)))
			fmt_do=y
		fi
		if [ ! -z "$5" ]; then
			fmt=$((${fmt} + ($5 << 12)))
			fmt_do=y
		fi
		if [ ! -z "$6" ]; then
			fmt=$((${fmt} + ($6 << 24)))
			fmt_do=y
		fi
		if [ ! -z "${fmt_do}" ]; then
			json_setval ${CPATH}/${CJSON} format ${fmt}
		fi
	fi
}
ITEM_Feedback_RGBIR="format:2592x1944_16bit_raw10_msb;bayer:BGGIR;ynr:disable,enable"
feedback_rgbir_10bit_rggb_common()
{
	WMODE=4
        IDESC="feedback rgbir 16bit ${2}x${3}"
        FFMT=3
        setup_feedback "$2" "$3" 10 "$4" 6  0 "$5" "rgbir"
}
#$1 BGGIR; $2 enable/disable
Feedback_RGBIR_2592x1944_16bit_raw10_msb_BGGIR()
{
        feedback_rgbir_10bit_rggb_common $1 2592 1944 3 "$2"
}

# Feedback.
ITEM_Feedback="format:3840x2160_12bit_msb,3840x2160_16bit_msb,3840x2160_20bit_msb,1920x1080_12bit_msb,1920x1080_16bit_msb,2048x1280_16bit_msb,1920x1280_16bit_msb,3840x2000_16bit_msb;bayer:RGGB,GRBG,RBRG,BGGR;bits:12,16,20,@24;ynr:disable,enable"
Feedback()
{
	if [ "$WMODE" -eq 1 ]; then
		WMODE=2
	fi
}
feedback_12bit_rggb_common()
{
	IDESC="feedback 12bit/${5} ${2}x${3} $1 raw from ${FPATH}"
	FFMT=2
	setup_feedback "$2" "$3" 12 "$4" 0 "$5" "$6"
}
feedback_16bit_rggb_common()
{
	IDESC="feedback 16bit/${5} ${2}x${3} $1 raw from ${FPATH}"
	FFMT=3
	setup_feedback "$2" "$3" 16 "$4" 0 "$5" "$6"
}
feedback_20bit_rggb_common()
{
	IDESC="feedback 24bit/${5} ${2}x${3} $1 raw from ${FPATH}"
	FFMT=4
	setup_feedback "$2" "$3" 20 "$4" 0 "$5" "$6"
}
Feedback_3840x2160_12bit_msb_RGGB()
{
	feedback_12bit_rggb_common "$1" 3840 2160 0 "$2" "$3"
}
Feedback_3840x2160_12bit_msb_GRBG()
{
	feedback_12bit_rggb_common "$1" 3840 2160 1 "$2" "$3"
}
Feedback_3840x2160_12bit_msb_RBRG()
{
	feedback_12bit_rggb_common "$1" 3840 2160 2 "$2" "$3"
}
Feedback_3840x2160_12bit_msb_BGGR()
{
	feedback_12bit_rggb_common "$1" 3840 2160 3 "$2" "$3"
}
Feedback_3840x2160_16bit_msb_RGGB()
{
	feedback_16bit_rggb_common "$1" 3840 2160 0 "$2" "$3"
}
Feedback_3840x2160_16bit_msb_GRBG()
{
	feedback_16bit_rggb_common "$1" 3840 2160 1 "$2" "$3"
}
Feedback_3840x2160_16bit_msb_RBRG()
{
	feedback_16bit_rggb_common "$1" 3840 2160 2 "$2" "$3"
}
Feedback_3840x2160_16bit_msb_BGGR()
{
	feedback_16bit_rggb_common "$1" 3840 2160 3 "$2" "$3"
}
Feedback_3840x2160_20bit_msb_RGGB()
{
	feedback_20bit_rggb_common "$1" 3840 2160 0 "$2" "$3"
}
Feedback_3840x2160_20bit_msb_GRBG()
{
	feedback_20bit_rggb_common "$1" 3840 2160 1 "$2" "$3"
}
Feedback_3840x2160_20bit_msb_RBRG()
{
	feedback_20bit_rggb_common "$1" 3840 2160 2 "$2" "$3"
}
Feedback_3840x2160_20bit_msb_BGGR()
{
	feedback_20bit_rggb_common "$1" 3840 2160 3 "$2" "$3"
}
Feedback_1920x1080_12bit_msb_RGGB()
{
	feedback_12bit_rggb_common "$1" 1920 1080 0 "$2" "$3"
}
Feedback_1920x1080_12bit_msb_GRBG()
{
	feedback_12bit_rggb_common "$1" 1920 1080 1 "$2" "$3"
}
Feedback_1920x1080_12bit_msb_RBRG()
{
	feedback_12bit_rggb_common "$1" 1920 1080 2 "$2" "$3"
}
Feedback_1920x1080_12bit_msb_BGGR()
{
	feedback_12bit_rggb_common "$1" 1920 1080 3 "$2" "$3"
}
Feedback_1920x1080_16bit_msb_RGGB()
{
	feedback_16bit_rggb_common "$1" 1920 1080 0 "$2" "$3"
}
Feedback_1920x1080_16bit_msb_GRBG()
{
	feedback_16bit_rggb_common "$1" 1920 1080 1 "$2" "$3"
}
Feedback_1920x1080_16bit_msb_RBRG()
{
	feedback_16bit_rggb_common "$1" 1920 1080 2 "$2" "$3"
}
Feedback_1920x1080_16bit_msb_BGGR()
{
	feedback_16bit_rggb_common "$1" 1920 1080 3 "$2" "$3"
}
Feedback_2048x1280_16bit_msb_RGGB()
{
	feedback_16bit_rggb_common "$1" 2048 1280 0 "$2" "$3"
}
Feedback_2048x1280_16bit_msb_GRBG()
{
	feedback_16bit_rggb_common "$1" 2048 1280 1 "$2" "$3"
}
Feedback_2048x1280_16bit_msb_RBRG()
{
	feedback_16bit_rggb_common "$1" 2048 1280 2 "$2" "$3"
}
Feedback_2048x1280_16bit_msb_BGGR()
{
	feedback_16bit_rggb_common "$1" 2048 1280 3 "$2" "$3"
}

Feedback_1920x1280_16bit_msb_RGGB()
{
	feedback_16bit_rggb_common "$1" 1920 1280 0 "$2" "$3"
}
Feedback_1920x1280_16bit_msb_GRBG()
{
	feedback_16bit_rggb_common "$1" 1920 1280 1 "$2" "$3"
}
Feedback_1920x1280_16bit_msb_RBRG()
{
	feedback_16bit_rggb_common "$1" 1920 1280 2 "$2" "$3"
}
Feedback_1920x1280_16bit_msb_BGGR()
{
	feedback_16bit_rggb_common "$1" 1920 1280 3 "$2" "$3"
}

Feedback_3840x2000_16bit_msb_RGGB()
{
	feedback_16bit_rggb_common "$1" 3840 2000 0 "$2" "$3"
}
Feedback_3840x2000_16bit_msb_GRBG()
{
	feedback_16bit_rggb_common "$1" 3840 2000 1 "$2" "$3"
}
Feedback_3840x2000_16bit_msb_RBRG()
{
	feedback_16bit_rggb_common "$1" 3840 2000 2 "$2" "$3"
}
Feedback_3840x2000_16bit_msb_BGGR()
{
	feedback_16bit_rggb_common "$1" 3840 2000 3 "$2" "$3"
}

# OVX3C.
ITEM_OVX3C_RGGB="module:Pwl12_LCE_Fov60,Pwl12_LCE_Fov60_YNR,Pwl12_LCE_Fov100,Pwl12_LCE_Fov100_YNR,Pwl12_GA_Fov100,Pwl12_BR_Fov100,Pwl12_BR_Fov60"
OVX3C_RGGB_Pwl12_LCE_Fov100()
{
	IDESC="ovx3c rggb lce 1920x1280 pwl raw12 Fov100"
	setup_case ${folder}/tuning_ovx3clceFov100_cim_isp_1280p
}

OVX3C_RGGB_Pwl12_LCE_Fov60()
{
	IDESC="ovx3c rggb lce 1920x1280 pwl raw12 Fov60"
	setup_case ${folder}/tuning_ovx3clceFov60_cim_isp_1280p
}
OVX3C_RGGB_Pwl12_LCE_Fov100_YNR()
{
	IDESC="ovx3c rggb lce 1920x1280 pwl raw12 Fov100 YNR"
	YNR=1
	setup_case ${folder}/tuning_ovx3clceFov100_cim_isp_ynr_1280p
}
OVX3C_RGGB_Pwl12_LCE_Fov60_YNR()
{
	IDESC="ovx3c rggb lce 1920x1280 pwl raw12 Fov60 YNR"
	YNR=1
	setup_case ${folder}/tuning_ovx3clceFov60_cim_isp_ynr_1280p
}
OVX3C_RGGB_Pwl12_GA_Fov100()
{
	IDESC="ovx3c rggb GA(GALAXY) 1920x1280 pwl raw12 Fov100"
	setup_case ${folder}/tuning_ovx3cgaFov100_cim_isp_1280p
}
OVX3C_RGGB_Pwl12_BR_Fov100()
{
	IDESC="ovx3c rggb BR(BRANDY) 1920x1200 pwl raw12 Fov100"
	setup_case ${folder}/tuning_ovx3cbrFov100_cim_isp_1200p
}
OVX3C_RGGB_Pwl12_BR_Fov60()
{
	IDESC="ovx3c rggb BR(BRANDY) 1920x1200 pwl raw12 Fov60"
	setup_case ${folder}/tuning_ovx3cbrFov60_cim_isp_1200p
}
# OVX8B.
ITEM_OVX8B_RGGB="module:Pwl12_PH_Fov120,Pwl12_SN_Fov120,Pwl12_SN_Fov30,Pwl12_LCE_Fov30,Pwl12_LCE_Fov120,Pwl12_HK_Fov120,Pwl12_HK_Fov30,Pwl12_BR_Fov121,Pwl12_BR_Fov121_DUAL,Pwl12_BR_Fov30"
OVX8B_RGGB_Pwl12_PH_Fov120()
{
	IDESC="ovx8b rggb PH 3840x2160 pwl raw12 Fov120"
	setup_case ${folder}/tuning_ovx8bphFov120_cim_isp_4k
}
OVX8B_RGGB_Pwl12_SN_Fov120()
{
	IDESC="ovx8b rggb SN 3840x2160 pwl raw12 Fov120"
	setup_case ${folder}/tuning_ovx8bsnFov120_cim_isp_4k
}
OVX8B_RGGB_Pwl12_SN_Fov30()
{
	IDESC="ovx8b rggb SN 3840x2160 pwl raw12 Fov30"
	setup_case ${folder}/tuning_ovx8bsnFov30_cim_isp_4k
}
OVX8B_RGGB_Pwl12_LCE_Fov30()
{
        IDESC="ovx8b rggb lce 3840x2160 pwl raw12 Fov30"
        setup_case ${folder}/tuning_ovx8blceFov30_cim_isp_4k
}
OVX8B_RGGB_Pwl12_LCE_Fov120()
{
        IDESC="ovx8b rggb lce 3840x2160 pwl raw12 Fov120"
        setup_case ${folder}/tuning_ovx8blceFov120_cim_isp_4k
}
OVX8B_RGGB_Pwl12_HK_Fov120()
{
	IDESC="ovx8b rggb HK 3840x2160 pwl raw12 Fov120"
	setup_case ${folder}/tuning_ovx8bhkFov120_cim_isp_4k
}
OVX8B_RGGB_Pwl12_HK_Fov30()
{
	IDESC="ovx8b rggb HK 3840x2160 pwl raw12 Fov30"
	setup_case ${folder}/tuning_ovx8bhkFov30_cim_isp_4k
}
OVX8B_RGGB_Pwl12_BR_Fov121()
{
	IDESC="ovx8b rggb BR(BRANDY) 3840x2160 pwl raw12 Fov121"
	setup_case ${folder}/tuning_ovx8bbrFov121_cim_isp_4k
}
OVX8B_RGGB_Pwl12_BR_Fov121_DUAL()
{
	IDESC="ovx8b rggb BR(BRANDY) 3840x2160 pwl raw12 Fov121 dual"
	DUAL_SENSOR=1
	setup_case ${folder}/tuning_ovx8bbrFov121_cim_isp_4k_dual
}
OVX8B_RGGB_Pwl12_BR_Fov30()
{
	IDESC="ovx8b rggb BR(BRANDY) 3840x2160 pwl raw12 Fov30"
	setup_case ${folder}/tuning_ovx8bbrFov30_cim_isp_4k
}
# AR0820.
ITEM_AR0820_RGGB="module:Pwl12_WS_Fov120,Pwl12_SY_Fov30,Pwl12_GA_Fov120,Pwl12_GA_Fov30;res:4K,1080P_BINNING_DIG,1080P_BINNING_ANA,1080P_SCALING"
AR0820_RGGB_Pwl12_WS_Fov120_4K()
{
	IDESC="ar0820 rggb WS(SUNNY) 4k pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820snFov120_cim_isp_4k
}
AR0820_RGGB_Pwl12_WS_Fov120_1080P_BINNING_DIG()
{
	IDESC="ar0820 rggb WS(SUNNY) 1080p(binning_dig) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820snFov120_cim_isp_1080p_binning_dig
}
AR0820_RGGB_Pwl12_WS_Fov120_1080P_BINNING_ANA()
{
	IDESC="ar0820 rggb WS(SUNNY) 1080p(binning_ana) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820snFov120_cim_isp_1080p_binning_ana
}
AR0820_RGGB_Pwl12_WS_Fov120_1080P_SCALING()
{
	IDESC="ar0820 rggb WS(SUNNY) 1080p(scaling) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820snFov120_cim_isp_1080p_scaling
}
AR0820_RGGB_Pwl12_SY_Fov30_4K()
{
	IDESC="ar0820 rggb SY 4k pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0820syFov30_cim_isp_4k
}
AR0820_RGGB_Pwl12_SY_Fov30_1080P_BINNING_DIG()
{
	IDESC="ar0820 rggb SY 1080p(binning_dig) pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0820syFov30_cim_isp_1080p_binning_dig
}
AR0820_RGGB_Pwl12_SY_Fov30_1080P_BINNING_ANA()
{
	IDESC="ar0820 rggb SY 1080p(binning_ana) pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0820syFov30_cim_isp_1080p_binning_ana
}
AR0820_RGGB_Pwl12_SY_Fov30_1080P_SCALING()
{
	IDESC="ar0820 rggb SY 1080p(scaling) pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0820syFov30_cim_isp_1080p_scaling
}
AR0820_RGGB_Pwl12_GA_Fov120_4K()
{
	IDESC="ar0820 rggb GA(GALAXY) 4k pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820gaFov120_cim_isp_4k
}
AR0820_RGGB_Pwl12_GA_Fov120_1080P_BINNING_DIG()
{
	IDESC="ar0820 rggb GA(GALAXY) 1080p(binning_dig) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820gaFov120_cim_isp_1080p_binning_dig
}
AR0820_RGGB_Pwl12_GA_Fov120_1080P_BINNING_ANA()
{
	IDESC="ar0820 rggb GA(GALAXY) 1080p(binning_ana) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820gaFov120_cim_isp_1080p_binning_ana
}
AR0820_RGGB_Pwl12_GA_Fov120_1080P_SCALING()
{
	IDESC="ar0820 rggb GA(GALAXY) 1080p(scaling) pwl raw12 Fov120"
	setup_case ${folder}/tuning_ar0820gaFov120_cim_isp_1080p_scaling
}
AR0820_RGGB_Pwl12_GA_Fov30_4K()
{
	IDESC="ar0820 rggb GA(GALAXY) 4k hdr4 24bit pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0820gaFov30_cim_isp_4k
}
ITEM_AR0233_RGGB="module:Pwl12_GA_Fov123"
AR0233_RGGB_Pwl12_GA_Fov123()
{
	IDESC="ar0820 rggb GA(GALAXY) 1280p pwl raw12 Fov30"
	setup_case ${folder}/tuning_ar0233gaFov123_cim_isp_1280p
}
ITEM_OV2311_RGGB="module:Linear10_ZH_Fov54,Linear10_ZH_Fov54_YNR"
OV2311_RGGB_Linear10_ZH_Fov54()
{
	IDESC="ov2311 rggb LH linear raw10 Fov54"
	setup_case ${folder}/tuning_ov2311lhFov54
}
OV2311_RGGB_Linear10_ZH_Fov54_YNR()
{
	IDESC="ov2311 rggb LH linear raw10 Fov54 ynr"
	YNR=1
	setup_case ${folder}/tuning_ov2311lhFov54_ynr
}
ITEM_OVX8D_RGGB="module:Pwl12_SY_Fov121,Pwl12_SY_Fov121_DUAL,Pwl12_LCE_Fov121,Pwl12_BR_Fov121,Pwl12_BR_Fov121_DUAL,Pwl12_BR_Fov30,Pwl12_OF_Fov121,Pwl12_OF_Fov121_ODD"
OVX8D_RGGB_Pwl12_SY_Fov121()
{
	IDESC="ovx8d rggb SY pwl raw12 Fov121"
	setup_case ${folder}/tuning_ovx8dsyFov121_cim_isp_4k
}
OVX8D_RGGB_Pwl12_SY_Fov121_DUAL()
{
	IDESC="ovx8d rggb SY pwl raw12 Fov121 dual"
	DUAL_SENSOR=1
	setup_case ${folder}/tuning_ovx8dsyFov121_cim_isp_4k_dual
}
OVX8D_RGGB_Pwl12_LCE_Fov121()
{
	IDESC="ovx8d rggb LCE pwl raw12 Fov121"
	setup_case ${folder}/tuning_ovx8dlceFov121_cim_isp_4k
}
OVX8D_RGGB_Pwl12_BR_Fov121()
{
	IDESC="ovx8d rggb BRANDY pwl raw12 Fov121"
	setup_case ${folder}/tuning_ovx8dbrFov121_cim_isp_4k
}
OVX8D_RGGB_Pwl12_BR_Fov121_DUAL()
{
	IDESC="ovx8d rggb BRANDY pwl raw12 Fov121 dual"
	DUAL_SENSOR=1
	setup_case ${folder}/tuning_ovx8dbrFov121_cim_isp_4k_dual
}
OVX8D_RGGB_Pwl12_BR_Fov30()
{
	IDESC="ovx8d rggb BRANDY pwl raw12 Fov30"
	setup_case ${folder}/tuning_ovx8dbrFov30_cim_isp_4k
}
OVX8D_RGGB_Pwl12_OF_Fov121()
{
	IDESC="ovx8d rggb OF pwl raw12 Fov121"
	setup_case ${folder}/tuning_ovx8dofFov121_cim_isp_4k
}
OVX8D_RGGB_Pwl12_OF_Fov121_ODD()
{
	IDESC="ovx8d rggb OF pwl raw12 Fov121 odd"
	DUAL_SENSOR=1
	setup_case ${folder}/tuning_ovx8dofFov121_cim_isp_4k_odd
}
ITEM_IMX728_RCCG="module:Pwl12_SY_Fov120,Pwl12_LCE_Fov120"
IMX728_RCCG_Pwl12_SY_Fov120()
{
	IDESC="imx728 rccg SY pwl raw12 Fov120"
	setup_case ${folder}/tuning_imx728syFov120_cim_isp_4k
}
IMX728_RCCG_Pwl12_LCE_Fov120()
{
        IDESC="imx728 rccg LCE pwl raw12 Fov120"
        setup_case ${folder}/tuning_imx728lceFov120_cim_isp_4k
}
ITEM_IMX728_RGGB="module:Pwl12_SF_Fov121,Pwl12_LCE_Fov121,Pwl12_LCE_Fov121_SV,Pwl12_LCE_Fov30_SV"
IMX728_RGGB_Pwl12_LCE_Fov121_SV()
{
        IDESC="imx728 rggb LCE pwl raw12 Fov121 saturn V"
        setup_case ${folder}/tuning_imx728lceFov121Sv_cim_isp_4k
}
IMX728_RGGB_Pwl12_LCE_Fov30_SV()
{
        IDESC="imx728 rggb LCE pwl raw12 Fov30 saturn V"
        setup_case ${folder}/tuning_imx728lceFov30Sv_cim_isp_4k
}
IMX728_RGGB_Pwl12_SF_Fov121()
{
        IDESC="imx728 rggb Starfish pwl raw12 Fov121"
        setup_case ${folder}/tuning_imx728sfFov121_cim_isp_4k
}
IMX728_RGGB_Pwl12_LCE_Fov121()
{
        IDESC="imx728 rggb LCE pwl raw12 Fov121"
        setup_case ${folder}/tuning_imx728lceFov121_cim_isp_4k
}
ITEM_IMX623_RGGB="module:Pwl12_LCE_Fov60,Pwl12_LCE_Fov100,Pwl12_LCE_Fov60SV,Pwl12_LCE_Fov100SV"
IMX623_RGGB_Pwl12_LCE_Fov60()
{
        IDESC="imx623 rggb LCE pwl raw12 Fov60"
        setup_case ${folder}/tuning_imx623lceFov60_cim_isp_1536p
}
IMX623_RGGB_Pwl12_LCE_Fov100()
{
        IDESC="imx623 rggb LCE pwl raw12 Fov100"
        setup_case ${folder}/tuning_imx623lceFov100_cim_isp_1536p
}
IMX623_RGGB_Pwl12_LCE_Fov60SV()
{
        IDESC="imx623 rggb LCE pwl raw12 Fov60 saturn V"
        setup_case ${folder}/tuning_imx623lceFov60Sv_cim_isp_1536p
}
IMX623_RGGB_Pwl12_LCE_Fov100SV()
{
        IDESC="imx623 rggb LCE pwl raw12 Fov100 saturn V"
        setup_case ${folder}/tuning_imx623lceFov100Sv_cim_isp_1536p
}
ITEM_OVX5B_RGBIR="module:Linear10_SY_Fov140,Linear10_SY_Fov140_YNR"
OVX5B_RGBIR_Linear10_SY_Fov140()
{
        IDESC="ovx5b rggb SY linear raw10 Fov140"
        setup_case ${folder}/tuning_ovx5bsyFov140_cim_isp_1944p
}
OVX5B_RGBIR_Linear10_SY_Fov140_YNR()
{
        IDESC="ovx5b rggb SY linear raw10 Fov140 ynr"
	YNR=1
        setup_case ${folder}/tuning_ovx5bsyFov140_cim_isp_1944p_ynr
}

