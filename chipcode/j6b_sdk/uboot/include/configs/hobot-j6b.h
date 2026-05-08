/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * (C) Copyright 2023 Horizone Co., Ltd
 */

#ifndef __HOBOT_J6PSOC_H
#define __HOBOT_J6PSOC_H

/* ---------------------------------------------------------------------
 * Board boot configuration
 */
/* Environment options */

#define FASTBOOT_USB_CMD "fastboot_usb_cmd=fastboot usb 0\0"
#define FASTBOOT_NET_CMD "fastboot_net_cmd=fastboot net\0"

#if CONFIG_IS_ENABLED(CMD_MMC)
# define BOOT_TARGET_MMC(func) func(MMC, mmc, 0)
# define BOOT_TARGET_MMC1(func) func(MMC, mmc, 1)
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
       BOOT_TARGET_MMC1(func) \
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

#define CONFIG_EXTRA_ENV_SETTINGS		\
		"stdout=serial\0" 				\
		"stdin=serial\0" 				\
		"stderr=serial\0"				\
		"silent=1\0"  \
		"scriptaddr=0xA8200000\0"     \
		"kernel_comp_addr_r=0x8a000000\0"  \
		"kernel_comp_size=0x6000000\0"   \
		"qnx_addr_r=0x89000000\0"  \
		"ethact=gmac0\0"  \
		"ipaddr=10.44.0.28\0"  \
		"gatewayip=10.44.0.1\0"  \
		"netmask=255.255.255.0\0"  \
		"qnx_fdt_addr_r=0xABA00000\0"		\
		ENV_FDT_ADDR_R "=0xAb000000\0"		\
		ENV_KERNEL_ADDR_R "=0x90000000\0"  \
		ENV_RAMDISK_ADDR_R "=0x98000000\0" \
		ENV_RAMDISK_MAX_SIZE "=0x4000000\0" \
		ENV_LANTIN_ADDR_R "=0x98000000\0"		\
		ENV_DOMU1_ADDR_R "=0x81000000\0"	\
		ENV_DOMU1_RAMDISK_ADDR_R "=0x88000000\0"	\
		ENV_DOMU1_RAMDISK_END_ADDR_R "=0x89FFFFFF\0"	\
		ENV_DOMU1_FDT_ADDR_R "=0x87000000\0"	\
		ENV_HB_DUMU1_FDT_CMD "=fdt addr $domu1_fdt_addr_r; fdt resize 32768; fdt chosen $domu1_ramdisk_addr_r $domu1_ramdisk_end_addr_r; fdt boa\0" \
		"tftp_path=cicd/j6b\0"   \
		"serverip=10.106.32.51\0" \
		"gatewayip=10.106.32.1\0"  \
		"netmask=255.255.252.0\0"  \
		"img_kernel=Image\0" \
		"img_ramfs=rootfs.cpio.gz\0" \
		"img_dtb=hobot-j6b-evm.dtb\0"	\
		"fastboot.interface=blk\0" \
		"fastboot.bootintf=mmc\0" \
		"fastboot_bootcmd=run hb_tftpboot\0"	\
		"bootintf=mmc\0" \
		"bootdev=0\0" \
		ENV_KEYMGT_VER "=2\0" \
		"hb_fdt_cmd=fdt addr $fdt_addr_r; fdt boa\0" \
		"hb_tftpboot=booti $kernel_addr_r $ramdisk_addr_r:$ramdisk_max_size $fdt_addr_r\0" \
		"ensure_ip=if test x${ipaddr} = x; then dhcp; fi\0"     \
		"tftpboot_kernel=tftpboot $kernel_addr_r ${tftp_path}/$img_kernel\0"	\
		"tftpboot_initramfs=tftpboot $ramdisk_addr_r ${tftp_path}/$img_ramfs\0"	\
		"tftpboot_dtb=tftpboot $fdt_addr_r ${tftp_path}/$img_dtb\0"	\
		"tftpboot_cmd=run ensure_ip; run tftpboot_kernel; run tftpboot_initramfs; run tftpboot_dtb; run hb_fdt_cmd; run hb_tftpboot\0"     \
		"bootdelay=0\0" \
		ENV_AB_SELECT_CMD "=" AB_SELECT "\0"   \
		ENV_AVB_VERIFY_BOOT_CMD "=hb_avb_helper $bootintf $bootdev ${slot_suffix} \0"                         \
		ENV_ENTER_SAFETY_CMD "=echo \"enter safety mode\"; btype reboot recovery;\0"		\
		ENV_BOOTINTF "=mmc\0"                    \
		ENV_BOOTDEV "=0\0"  \
		BOOTENV

#define ENV_KEYMGT_VER "keymgt_version"
#define ENV_AB_SELECT_CMD "ab_select_cmd"
#define ENV_AVB_VERIFY_BOOT_CMD "ab_boot"
#define ENV_DISTRO_BOOTCMD "distro_bootcmd"
#define ENV_ENTER_SAFETY_CMD "enter_safety_cmd"


#define ENV_FDT_ADDR_R                 "fdt_addr_r"
#define ENV_KERNEL_ADDR_R              "kernel_addr_r"
#define ENV_RAMDISK_ADDR_R             "ramdisk_addr_r"
#define ENV_RAMDISK_MAX_SIZE           "ramdisk_max_size"
#define ENV_LANTIN_ADDR_R              "lantin_addr_r"
#define ENV_DOMU1_ADDR_R               "domu1_addr_r"
#define ENV_DOMU1_RAMDISK_ADDR_R       "domu1_ramdisk_addr_r"
#define ENV_DOMU1_RAMDISK_END_ADDR_R   "domu1_ramdisk_end_addr_r"
#define ENV_DOMU1_FDT_ADDR_R           "domu1_fdt_addr_r"
#define ENV_HB_DUMU1_FDT_CMD           "hb_domu1_fdt_cmd"

#define ENV_BOOTINTF    "bootintf"
#define ENV_BOOTDEV     "bootdev"

#define MMC_RECOVERY_BOOT "setexpr bootslot a; devnum=0.1; if mmc dev 0 1; then devtype=mmc; run scan_dev_for_boot_part; fi"
#define SCSI_RECOVERY_BOOT "setexpr bootslot a; devnum=1; run scsi_init; if scsi dev 1; then devtype=scsi; run scan_dev_for_boot_part; fi"

#define CONFIG_SYS_NONCACHED_MEMORY (1 << 20)

#define PHY_ANEG_TIMEOUT                (400000)

#define MMC_QUICKBOOT_PARA_BLK 512
#define UFS_QUICKBOOT_PARA_BLK 64
#define DDR_PARAM_SRAM_ADDR        (0x056C0000U) // ddr param in sram addr size 140k
#define DDR_QUICKBOOT_LEN          (0x23000U)     // 140k
#define AON_SRAM_DDR_RESUME_PARAM  (0x2321E000U)
#define AON_SRAM_DDR_RESUME_SIZE   (0x12000U)
#define DDRSYS_SYS_EN              (0xFFU) /**<  ddr sys enable*/

/*
 * Serial Port configuration
 * The following definitions let you select what serial you want to use
 * for your console driver.
 */

#define CONFIG_SYS_BAUDRATE_TABLE \
    { 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600 }

#define COUNTER_FREQUENCY        1000000000    /* 25MHz for fpga */ /* 25M*40 in soc */

#ifdef CONFIG_SPL_BUILD
/**************************************** ******************/
/********************* SPL memory region  ******************/
/**************************************** ******************/
 //     CONFIG_SPL_TEXT_BASE                    0x43E01000       /* in spl defconfig */   0x61100000 ~old
#define CONFIG_SPL_MAX_SIZE                     0x40000         /* spl text size */
//      DTB size                                < 0x3000        /* attach with the spl image */
#define CONFIG_SPL_BSS_START_ADDR               0x43F01000      /* spl bss start */
#define CONFIG_SPL_BSS_MAX_SIZE                 0x2000          /* spl bss size */
#define CONFIG_SPL_STACK                        0x43F11000      /* spl stack_f start */
#define CONFIG_SPL_STACK_SIZE                   0x4000          /* spl stack_f size */
#define CONFIG_MALLOC_F_ADDR                    0x43F21000      /* spl malloc_f start */
//      CONFIG_MALLOC_F_ADDR                    0x4000          /* spl malloc_f size <in spl defconfig> */
#define CONFIG_SPL_TLB_ADDR                     0x43F41000      /* spl tlb limit,Address aligned to 64KB */
//      CONFIG_SPL_STACK_R_ADDR                 0x0D400000      /* spl stack_r addr, grow downward */
#define CONFIG_SYS_SPL_MALLOC_START             0x43F61000      /* spl malloc_r start , reloc on ddr */
#define CONFIG_SYS_SPL_MALLOC_SIZE              0x20000        /* spl malloc_r size */
#endif

#define SPL_HEADER_MAX_SIZE SZ_4K

#define IMAGE_BASE 0xa0000000
#define BOOT_FLAGS_ADDR IMAGE_BASE
#define BL31_IMAGE_ADDR IMAGE_BASE + 0x100000
#define UBOOT_IMAGE_ADDR IMAGE_BASE + 0xb200000
#define OPTEE_IMAGE_ADDR 0x42A00000
#define BL31_DTB_ADDR IMAGE_BASE + 0xb000000

#define MAIN_IMG_TRANSIST_ADDR     0xb0000000                 /* the transist addr for can download mode */
#define MAIN_IMG_MAX_SIZE          SZ_2M                      /* the img max size for transist */

#ifdef CONFIG_SPL_BUILD
#define BOOTFLAG_BASE 0x43E00000
#define MMAP_DDR_BANK_ATTR (PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) | PTE_BLOCK_INNER_SHARE)
#else
#define BOOTFLAG_BASE BOOT_FLAGS_ADDR
#define MMAP_DDR_BANK_ATTR (PTE_BLOCK_MEMTYPE(MT_NORMAL) | PTE_BLOCK_INNER_SHARE)
#endif

#endif
