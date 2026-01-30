/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * (C) Copyright 2023 Horizone Co., Ltd
 */

#ifndef __HOBOT_J6ESOC_H
#define __HOBOT_J6ESOC_H

#define HOBOT_SIP_FUNC_ID	0x82000009

/* ---------------------------------------------------------------------
 * Board boot configuration
 */
/* Environment options */

#define FASTBOOT_USB_CMD "fastboot_usb_cmd=fastboot usb 0\0"
#define FASTBOOT_NET_CMD "fastboot_net_cmd=fastboot net\0"

#if CONFIG_IS_ENABLED(CMD_MMC)
# define BOOT_TARGET_MMC(func) func(MMC, mmc, 0)
#else
# define BOOT_TARGET_MMC(func)
# define BOOT_TARGET_MMC1(func)
#endif

#if CONFIG_IS_ENABLED(CMD_USB)
# define BOOT_TARGET_USB(func) func(USB, usb, 0)
#else
# define BOOT_TARGET_USB(func)
#endif

#if CONFIG_IS_ENABLED(CMD_SCSI)
# define BOOT_TARGET_SCSI(func) func(SCSI, scsi, 0)
#else
# define BOOT_TARGET_SCSI(func)
#endif

#if CONFIG_IS_ENABLED(CMD_VIRTIO)
# define BOOT_TARGET_VIRTIO(func) func(VIRTIO, virtio, 0)
#else
# define BOOT_TARGET_VIRTIO(func)
#endif

#if CONFIG_IS_ENABLED(CMD_NVME)
# define BOOT_TARGET_NVME(func) func(NVME, nvme, 0)
#else
# define BOOT_TARGET_NVME(func)
#endif

#if CONFIG_IS_ENABLED(CMD_DHCP)
# define BOOT_TARGET_DHCP(func) func(DHCP, dhcp, na)
#else
# define BOOT_TARGET_DHCP(func)
#endif

#define BOOT_TARGET_DEVICES(func) \
       BOOT_TARGET_MMC(func) \
       BOOT_TARGET_SCSI(func) \
       BOOT_TARGET_NVME(func) \
       BOOT_TARGET_VIRTIO(func) \
       BOOT_TARGET_DHCP(func) \
       BOOT_TARGET_USB(func)

#include <config_distro_bootcmd.h>

#if defined(CONFIG_CMD_AB_SELECT)
/**
 * When ab_select failed, it means all slot are invalid.
 * Reboot to recovery mode when this occured.
 */
#define AB_SELECT                               \
  "btype ab_select bootslot ||"         \
  "  run enter_safety_cmd;"                     \
  "  echo \"Using slot ${bootslot}\";"          \
  "  setenv slot_suffix _${bootslot};"
#else
#define AB_SELECT "setenv slot_suffix _a;"
#endif

#ifdef CONFIG_TARGET_EVM_J6E
#define SAFETY_CMD "echo \"enter safety mode\"; setenv avb_boot; setenv distro_bootcmd;"
#else
#define SAFETY_CMD "echo \"enter safety mode\"; btype reboot recovery;"
#endif


#define PCIE_ENV \
		"pcie_dtb_load_status=true\0"  \
		"bootpcie=booti $kernel_addr_r $ramdisk_addr_r:$ramdisk_max_size $fdt_addr_r\0" \
		"nvme_dev=0\0"  \
		"nvme_boot_part=0\0"  \
		"bootnvme=run ab_select_cmd;run avb_boot;pci e; nvme scan; nvme_boot ${nvme_dev}:${nvme_boot_part};"  \
		"run bootpcie\0"


#define CONFIG_EXTRA_ENV_SETTINGS		\
		"stdout=serial\0" 				\
		"stdin=serial\0" 				\
		"stderr=serial\0"				\
		"scriptaddr=0xA8200000\0"     \
		"fdt_addr_r=0xAb000000\0"		\
		"xen_addr_r=0x8a000000\0"		\
		"kernel_addr_r=0x90000000\0"  \
		"domu1_addr_r=0x8f000000\0"	\
		"ramdisk_addr_r=0x98000000\0" \
		"ramdisk_max_size=0x4000000\0" \
		ENV_QNX_ADDR_R "=0x89000000\0"  \
		ENV_QNX_FDT_ADDR_R "=0xABA00000\0"		\
		"dfu_load_kernel=setenv dfu_alt_info kernel ram $kernel_addr_r 0x2000000; dfu 0 ram 0\0"  \
		"dfu_load_rootfs=setenv dfu_alt_info rootfs ram $ramdisk_addr_r $ramdisk_max_size; dfu 0 ram 0\0"  \
		"dfu_load_fdt=setenv dfu_alt_info fdt ram $fdt_addr_r 0x2000000; dfu 0 ram 0\0"  \
		"img_kernel=vmlinuz-6.1.12-rt7\0" \
		"img_ramfs=initrd.img-6.1.12-rt7\0" \
		"img_dtb=hobot-j6e-evm.dtb\0" \
		"hb_fdt_cmd=fdt addr $fdt_addr_r; fdt boa\0" \
		"hb_tftpboot=booti $kernel_addr_r $ramdisk_addr_r:$ramdisk_max_size $fdt_addr_r\0"     \
		"ensure_ip=if test x${ipaddr} = x; then dhcp; fi\0"     \
		"tftpboot_kernel=tftpboot $kernel_addr_r $img_kernel\0"	\
		"tftpboot_initramfs=tftpboot $ramdisk_addr_r $img_ramfs\0"	\
		"tftpboot_dtb=tftpboot $fdt_addr_r $img_dtb\0"	\
		"tftpboot_cmd=run ensure_ip; run tftpboot_kernel; run tftpboot_initramfs; run tftpboot_dtb; run hb_fdt_cmd; run hb_tftpboot\0"     \
		"fastboot.interface=blk\0"	\
		"fastboot_bootcmd=run hb_tftpboot\0"	\
		"domu1_ramdisk_addr_r=0x98000000\0"	\
		"domu2_addr_r=0x9a000000\0"	\
		"domu2_ramdisk_addr_r=0x9c000000\0"	\
		"kernel_comp_addr_r=0x8C000000\0"  \
		"kernel_comp_size=0x4000000\0"   \
		"mtd_limit_size=0x200000\0"	\
		"bootdelay=0\0"	\
		"silent=1\0"	\
		ENV_MMC_RECOVERY_CMD "=" MMC_RECOVERY_BOOT "\0"   \
		ENV_SCSI_RECOVERY_CMD "=" SCSI_RECOVERY_BOOT "\0"   \
		ENV_AB_SELECT_CMD "=" AB_SELECT "\0"   \
		ENV_AVB_VERIFY_BOOT_CMD "=hb_avb_helper $bootintf $bootdev ${slot_suffix} \0"                         \
		ENV_ENTER_SAFETY_CMD "=" SAFETY_CMD "\0"		\
		ENV_BOOTINTF "=mmc\0"                    \
		ENV_BOOTDEV "=0\0"                       \
		PCIE_ENV \
		BOOTENV

#define ENV_MMC_RECOVERY_CMD "mmc_recovery_bootcmd"
#define ENV_SCSI_RECOVERY_CMD "ufs_recovery_bootcmd"
#define ENV_AB_SELECT_CMD "ab_select_cmd"
#define ENV_AVB_VERIFY_BOOT_CMD "avb_boot"
#define ENV_DISTRO_BOOTCMD "distro_bootcmd"
#define ENV_ENTER_SAFETY_CMD "enter_safety_cmd"

#define ENV_QNX_ADDR_R                 "qnx_addr_r"
#define ENV_QNX_FDT_ADDR_R              "qnx_fdt_addr_r"

#define ENV_BOOTINTF    "bootintf"
#define ENV_BOOTDEV     "bootdev"

#define MMC_RECOVERY_BOOT "setexpr bootslot a; devnum=0.1; if mmc dev 0 1; then devtype=mmc; run scan_dev_for_boot_part; fi"
#define SCSI_RECOVERY_BOOT "setexpr bootslot a; devnum=1; run scsi_init; if scsi dev 1; then devtype=scsi; run scan_dev_for_boot_part; fi"

#define CONFIG_SYS_NONCACHED_MEMORY (1 << 20)

#define PHY_ANEG_TIMEOUT                (400000)


#define MMC_QUICKBOOT_PARA_BLK 128
#define UFS_QUICKBOOT_PARA_BLK 16
#define DDR_PARAM_SRAM_ADDR        (0x08080000U) // ddr param in sram addr size 62k
#define DDR_QUICKBOOT_LEN          (0xF800U)     // 62k
#define AON_SRAM_DDR_RESUME_PARAM  (0x232105E0u)     /* size 0x6C00 */
#define AON_SRAM_DDR_RESUME_SIZE   (0x6C00U)     // 27k
#define DDRSYS_SYS_EN              (0x7U) /**<  ddr sys enable, for J6P*/


/*
 * Serial Port configuration
 * The following definitions let you select what serial you want to use
 * for your console driver.
 */

#define CONFIG_SYS_BAUDRATE_TABLE \
    { 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600 }


#define COUNTER_FREQUENCY        40000000    /* 40MHz */

#define IMAGE_BASE 0xa0000000

#ifdef CONFIG_SPL_BUILD
/**************************************** ******************/
/********************* SPL memory region  ******************/
/**************************************** ******************/
//      CONFIG_SPL_TEXT_BASE                    0x8000000       /* in spl defconfig */
#define CONFIG_SPL_MAX_SIZE                     0x30000         /* spl text size */
//      DTB size                                < 0x3000        /* attach with the spl image */
#define CONFIG_SPL_BSS_START_ADDR               0x08033000      /* spl bss start */
#define CONFIG_SPL_BSS_MAX_SIZE                 0x2000          /* spl bss size */
#define CONFIG_SPL_STACK                        0x08035000      /* spl stack_f start */
#define CONFIG_SPL_STACK_SIZE                   0x2000          /* spl stack_f size */
#define CONFIG_MALLOC_F_ADDR                    0x08037000      /* spl malloc_f start */
//      CONFIG_MALLOC_F_ADDR                    0x4000          /* spl malloc_f size <in spl defconfig> */
//#define SPL_TLB_ADDR                            0x08060000      /* spl tlb limit, after arm_reserve_mmu is 0x08040000 to 0x0805a000 , Address aligned to 64KB */
#define SPL_TLB_ADDR                            0xA1800000      /* spl tlb limit, after arm_reserve_mmu is 0x08040000 to 0x0805a000 , Address aligned to 64KB */
//      CONFIG_SPL_STACK_R_ADDR                 0x08080000      /* spl stack_r addr, grow downward */
#define CONFIG_SYS_SPL_MALLOC_START             0xA1100000      /* spl malloc_r start , reloc on ddr */
#define CONFIG_SYS_SPL_MALLOC_SIZE              0x200000        /* spl malloc_r size */
//#define CONFIG_SYS_SPL_MALLOC_START             0x0805a000      /* spl malloc_r start , reloc on ddr */
//#define CONFIG_SYS_SPL_MALLOC_SIZE              0x10000        /* spl malloc_r size */
#endif

#define SPL_HEADER_MAX_SIZE SZ_4K
#define BOOT_FLAGS_ADDR IMAGE_BASE
#define BL31_IMAGE_ADDR IMAGE_BASE + 0x100000
#define UBOOT_IMAGE_ADDR IMAGE_BASE + 0xb200000
#define OPTEE_IMAGE_ADDR IMAGE_BASE + 0x2000000
#define BL31_DTB_ADDR IMAGE_BASE + 0xb000000

/* BL31 Last Log */
#define BL31_LAST_LOG_MAGIC  0x1A45D9BEU
#define BL31_LAST_LOG_BASE   0x81210000U
#define BL31_LAST_LOG_SIZE   0x10000U

#ifdef CONFIG_HB_SEC_ENHANCE
#define HB_FIREWALL_REGION_COUNT   64U

#define DDR0_FW            0x3B070000U
#define DDR1_FW            0x3D070000U
#define DDR2_FW            0x3F070000U
#define UBOOT_CODE_BASE    0xAB200000U
#define UBOOT_CODE_SIZE    0x200000U

#define VDSP0_TCM_FW       0x35060000U
#define SPL_CODE_BASE      0x8000000U
#define SPL_CODE_SIZE      0x30000U
#endif

#endif
