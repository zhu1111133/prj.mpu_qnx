#!/bin/bash
set -x

handle_error() {
    echo "Error occurred. Exit flashing."
    exit 1
}

trap 'handle_error' ERR

img_dir=$(pwd)

fastboot_flash_disk() {
	if [ x"${mode_disk}" == x"false" ];then
		return
	fi
	if [ ! -f "${img_dir}/disk/${disk_img}" ]; then
		echo "${img_dir}/disk/${disk_img} not found"
		exit 1
	fi

	echo "this will flash disk img to mtd device"
	#### flash nor ####
	fastboot oem interface:mtd

	fastboot flash hb_vspiflash "${img_dir}/disk/${disk_img}" || fastboot oem test:test 2> /dev/null || echo ""

}

fastboot_flash_recovery() {
	if [ x"${mode_recovery}" == x"false" ];then
		return
	fi

	if [ ! -f "${img_dir}/recovery_img/${flash_recovery_img}" ];then
		echo "recovery img check is not exist, just return"
		return
	fi

	if [ $lifecycle -ge 4 ]; then
		return
	fi

	echo "this will flash recovery img to target device"
	fastboot oem runcommand:setenv fastboot.recoverymode yes

	#### flash nor recovery ####
	if [ x"${mode_disk}" != x"true" ];then
		fastboot oem interface:mtd
		if [ -e ${img_dir}/recovery_img ];then
			fastboot flash recovery "${img_dir}/recovery_img/${flash_recovery_img}" || fastboot oem test:test 2> /dev/null || echo ""
		fi
	fi

	#### flash blk recovery ####
	fastboot oem interface:blk
	if [ -e ${img_dir}/recovery_img ];then
		fastboot flash gpt "${img_dir}/recovery_img/${gpt_recovery_img}"
		fastboot flash acore_cfg "${img_dir}/recovery_img/acore_cfg_r.img"
		fastboot flash bl31 "${img_dir}/recovery_img/bl31_r.img"
		fastboot flash optee "${img_dir}/recovery_img/optee_r.img"
		fastboot flash uboot "${img_dir}/recovery_img/uboot_r.img"
		fastboot flash vbmeta "${img_dir}/recovery_img/vbmeta_r.img"
		fastboot flash boot "${img_dir}/recovery_img/boot_r.img"
	fi

	fastboot oem runcommand:setenv fastboot.recoverymode off
}

fastboot_flash_mtd() {
	if [ x"${mode_mtd}" == x"false" ];then
		return
	fi
	if [ ! -f "${img_dir}/${mcu_img}" ]; then
		echo "${img_dir}/${mcu_img} not found"
		exit 1
	fi

	echo "this will flash all img to mtd device"
	#### flash nor ####
	fastboot oem interface:mtd

	if [ x"${security_mode}" == x"true" ];then
        if [ $lifecycle -eq 0 ]; then
            fastboot flash fpt "${img_dir}/fpt_L0.img"
        else
            fastboot flash fpt "${img_dir}/fpt.img"
        fi
	else
		fastboot flash fpt "${img_dir}/fpt_nose.img"
	fi

	if [ $lifecycle -eq 0 ]; then
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash HSM_FW_a "${img_dir}/HSM_FW_L0.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash HSM_FW_b "${img_dir}/HSM_FW_L0.img"
		fi
	else
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash HSM_FW_a "${img_dir}/HSM_FW.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash HSM_FW_b "${img_dir}/HSM_FW.img"
		fi
    fi


	if [ $lifecycle -ge 4 ]; then
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash keyimage_a "${img_dir}/keyimage_ohp.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash keyimage_b "${img_dir}/keyimage_ohp.img"
		fi
	else
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash keyimage_a "${img_dir}/keyimage.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash keyimage_b "${img_dir}/keyimage.img"
		fi
	fi

	if [ x"${security_mode}" == x"true" ];then
        if [ $lifecycle -ge 4 ]; then
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash SBL_a "${img_dir}/SBL_ohp.img"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash SBL_b "${img_dir}/SBL_ohp.img"
			fi
        else
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash SBL_a "${img_dir}/SBL.img"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash SBL_b "${img_dir}/SBL.img"
			fi
        fi
	else
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash SBL_a "${img_dir}/SBL_nose.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash SBL_b "${img_dir}/SBL_nose.img"
		fi
	fi

	if [ x"${security_mode}" == x"true" ];then
        if [ $lifecycle -ge 4 ]; then
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash spl_a "${img_dir}/spl_ohp.img"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash spl_b "${img_dir}/spl_ohp.img"
			fi
        else
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash spl_a "${img_dir}/spl.img"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash spl_b "${img_dir}/spl.img"
			fi
        fi
	else
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash spl_a "${img_dir}/spl_nose.img"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash spl_b "${img_dir}/spl_nose.img"
		fi
	fi

	if [ x"${security_mode}" == x"true" ];then
        if [ $lifecycle -ge 4 ]; then
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash MCU_a "${img_dir}/${mcu_img_ohp}"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash MCU_b "${img_dir}/${mcu_img_ohp}"
			fi
        else
			if [ x"${slot_a}" == x"true" ];then
				fastboot flash MCU_a "${img_dir}/${mcu_img}"
			fi
			if [ x"${slot_b}" == x"true" ];then
				fastboot flash MCU_b "${img_dir}/${mcu_img}"
			fi
        fi
	else
		if [ x"${slot_a}" == x"true" ];then
			fastboot flash MCU_a "${img_dir}/${mcu_img}"
		fi
		if [ x"${slot_b}" == x"true" ];then
			fastboot flash MCU_b "${img_dir}/${mcu_img}"
		fi
	fi

	if [ x"${security_mode}" == x"true" ];then
		if [ $lifecycle -eq 0 ]; then
			fastboot flash IVF "${img_dir}/IVF_L0.img"
			fastboot flash IVF_bak "${img_dir}/IVF_L0.img"
		else
			fastboot flash IVF "${img_dir}/IVF.img"
			fastboot flash IVF_bak "${img_dir}/IVF.img"
		fi
	else
		fastboot flash IVF "${img_dir}/IVF_nose.img"
		fastboot flash IVF_bak "${img_dir}/IVF_nose.img"
	fi
}

fastboot_flash_blk() {
	if [ x"${mode_blk}" == x"false" ];then
		return
	fi
	echo "this will flash all img to blk device"
	#### flash blk ####
	fastboot oem interface:blk

	fastboot flash gpt "${img_dir}/${gpt_img}"
	if [ x"${slot_a}" == x"true" ];then
		fastboot flash acore_cfg_a "${img_dir}/acore_cfg.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash acore_cfg_b "${img_dir}/acore_cfg.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash bl31_a "${img_dir}/bl31.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash bl31_b "${img_dir}/bl31.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash optee_a "${img_dir}/optee.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash optee_b "${img_dir}/optee.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash uboot_a "${img_dir}/uboot.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash uboot_b "${img_dir}/uboot.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash vbmeta_a "${img_dir}/vbmeta.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash vbmeta_b "${img_dir}/vbmeta.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M boot_a "${img_dir}/boot.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M boot_b "${img_dir}/boot.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M system_a "${img_dir}/system.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M system_b "${img_dir}/system.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M basesystem_a "${img_dir}/basesystem.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M basesystem_b "${img_dir}/basesystem.img"
	fi
}

fastboot_flash_app() {
	if [ x"${mode_app}" == x"false" ];then
		return
	fi
	echo "this will flash images to asw, bsw, dataset"
	fastboot oem interface:blk

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M asw_a "${img_dir}/asw.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M asw_b "${img_dir}/asw.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M bsw_a "${img_dir}/bsw.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M bsw_b "${img_dir}/bsw.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M dataset_a "${img_dir}/dataset.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M dataset_b "${img_dir}/dataset.img"
	fi		
}

fastboot_flash_smoketest() {
	if [ x"${mode_smoketest}" == x"false" ];then
		return
	fi
	echo "this will flash images to boot, system, SBL_nose , bsw, dataset"
	fastboot oem interface:blk

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M bsw_a "${img_dir}/bsw.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M bsw_b "${img_dir}/bsw.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M system_a "${img_dir}/system.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M system_b "${img_dir}/system.img"
	fi

	if [ x"${slot_a}" == x"true" ];then
		fastboot flash -S 32M boot_a "${img_dir}/boot.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash -S 32M boot_b "${img_dir}/boot.img"
	fi
	
	echo "this will flash all img to mtd device"
	#### flash nor ####
	fastboot oem interface:mtd
	
	
	if [ x"${slot_a}" == x"true" ];then
		fastboot flash SBL_a "${img_dir}/SBL_nose.img"
	fi
	if [ x"${slot_b}" == x"true" ];then
		fastboot flash SBL_b "${img_dir}/SBL_nose.img"
	fi
}

fastboot_flash_calib() {
	if [ x"${mode_calib}" == x"false" ];then
		return
	fi
	echo "this will flash static configuration image"
	fastboot oem interface:blk

	fastboot flash -S 32M calib "${img_dir}/calib.img"
}

mode_disk=" "
mode_mtd=" "
mode_blk=" "
mode_app=" "
mode_calib=" "
slot_a=" "
slot_b=" "

disk_img=""
gpt_img=""
gpt_recovery_img=""
flash_recovery_img=""
bootintf=""
secflag=""
soc_name=""
hw_name=""
version=""

security_mode_force=""
mcu_img_force=""
lifecycle=""

while getopts ":m:s:b:f:r:l:" opt; do
  case $opt in
    m)
      flash_mode=$OPTARG
      ;;
    s)
      slot_mode=$OPTARG
      ;;
    b)
      blk_mode_force=$OPTARG
      ;;
    f)
      mcu_img_force=$OPTARG
      ;;
    r)
      security_mode_force=$OPTARG
      ;;
    \?)
      echo "Invalid option: -$OPTARG" >&2
      ;;
  esac
done

case $flash_mode in
	"all")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="false"
		mode_mtd="true"
		mode_blk="true"
		mode_app="true"
		mode_calib="false"
		mode_recovery="true"
		;;
	"mtd")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="false"
		mode_mtd="true"
		mode_blk="false"
		mode_app="false"
		mode_calib="false"		
		mode_recovery="false"
		;;
	"blk")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="false"
		mode_mtd="false"
		mode_blk="blk"
		mode_app="false"
		mode_calib="false"		
		mode_recovery="false"
		;;
	"app")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="false"
		mode_mtd="false"
		mode_blk="false"
		mode_app="true"
		mode_calib="false"		
		mode_recovery="false"
        ;;
	"disk")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="true"
		mode_mtd="false"
		mode_blk="true"
		mode_app="false"
		mode_calib="true"		
		mode_recovery="true"
        ;;
	"nball")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="true"
		mode_mtd="false"
		mode_blk="true"
		mode_app="true"
		mode_calib="true"		
		mode_recovery="true"
        ;;
	"Smoketest")
		echo "fastboot flash mode [$flash_mode]"
		mode_disk="false"
		mode_mtd="false"
		mode_blk="false"
		mode_app="false"
		mode_calib="false"
		mode_recovery="false"
		mode_smoketest="true"
        ;;
	*)
		echo "fastboot flash mode [default]"
		mode_disk="false"
		mode_mtd="true"
		mode_blk="true"
		mode_app="false"
		mode_calib="false"		
		mode_recovery="true"
        ;;
esac

case $slot_mode in
	"a")
		echo "fastboot slot mode [$slot_mode]"
		slot_a="true"
		slot_b="false"
        ;;
	"b")
		echo "fastboot slot mode [$slot_mode]"
		slot_a="false"
		slot_b="true"
        ;;
	*)
		echo "fastboot flash mode [default]"
		slot_a="true"
		slot_b="true"
        ;;
esac

fastboot_get_board_env() {
	bootintf=$(fastboot getvar bootintf 2>&1 | grep bootintf | cut -d' ' -f2)
	secflag=$(fastboot getvar secflag 2>&1 | grep secflag | cut -d' ' -f2)
	soc_name=$(fastboot getvar soc_name 2>&1 | grep soc_name | cut -d' ' -f2)
	hw_name=$(fastboot getvar hw_name 2>&1 | grep hw_name | cut -d' ' -f2)
	version=$(fastboot getvar version 2>&1 | grep version | cut -d' ' -f2)
	lifecycle=$(fastboot getvar lifecycle 2>&1 | grep lifecycle | cut -d' ' -f2)
	echo "fastboot get board env..."
	echo "bootintf=[$bootintf], secflag=[$secflag], soc_name=[$soc_name], hw_name=[$hw_name], version=[$version], lifecycle=[$lifecycle]"
}

fastboot_set_mode() {
	##set security_mode ##
	if [[ -n $security_mode_force ]];then
		security_mode=$security_mode_force
	else
		if [[ -n $secflag ]];then
			if [ 1 -eq $secflag ];then
				security_mode="true"
			elif [ 0 -eq $secflag ];then
				security_mode="false"
			fi
		else
			echo "warning: could not detect board security_mode,use default security_mode[false]"
			security_mode="false"
		fi
	fi
	##set mcu_img##
	if [[ -n $mcu_img_force ]];then
		mcu_img=$mcu_img_force
	else
		if [[ -n $soc_name ]] && [[ -n $hw_name ]] && [[ -n $version ]];then
			if [ x"${security_mode}" == x"true" ];then
				mcu_img="MCU_${soc_name}_${hw_name}_SVC_${version}.img"
				mcu_img_ohp="MCU_${soc_name}_${hw_name}_SVC_${version}_ohp.img"
			else
				mcu_img="MCU_${soc_name}_${hw_name}_SVC_${version}_nose.img"
			fi
		else
			echo "warining: could not dectect board type!!!"
		fi
	fi
	echo "fastboot set mode..."
	echo "security_mode=[$security_mode], mcu_img=[$mcu_img]"

	##set gpt_img ##
	if [[ -n ${bootintf} ]];then
		if [ x"${bootintf}" == x"scsi" ];then
			gpt_img=gpt_main_ufs.img
			gpt_recovery_img=gpt_recovery_ufs.img
		elif [ x"${bootintf}" == x"mmc" ];then
			gpt_img=gpt_main.img
			gpt_recovery_img=gpt_recovery_emmc.img
		fi
	else
		echo "warning: could not detect board bootdevice_mode,use default bootdevice mode[scsi]"
		gpt_img=gpt_main_ufs.img
		gpt_recovery_img=gpt_recovery_ufs.img
	fi

	##set disk img ##
	if [[ -n $soc_name ]] && [[ -n $hw_name ]] && [[ -n $version ]];then
		if [ x"${security_mode}" == x"true" ];then
			disk_img="flash_disk_${soc_name}_${hw_name}_SVC_${version}.img"
			flash_recovery_img="flash_disk_recovery_${soc_name}_${hw_name}_SVC_${version}.img"
		else
			disk_img="flash_disk_${soc_name}_${hw_name}_SVC_${version}_nonsec.img"
			flash_recovery_img="flash_disk_recovery_${soc_name}_${hw_name}_SVC_${version}_nonsec.img"
		fi
	else
		echo "warining: could not dectect board type!!!"
	fi
	echo "flash disk img=[$disk_img]"
}

fastboot_get_board_env
fastboot_set_mode

fastboot_flash_disk
fastboot_flash_mtd
fastboot_flash_blk
fastboot_flash_app
fastboot_flash_calib
fastboot_flash_recovery
fastboot_flash_smoketest


#### set reboot action ####
fastboot reboot

echo "===================================="
echo "flash all all done"
exit 0
