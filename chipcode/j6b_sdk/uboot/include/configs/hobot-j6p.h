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
		"scriptaddr=0xA8200000\0"     \
		"kernel_comp_addr_r=0x88000000\0"  \
		"kernel_comp_size=0x8000000\0"   \
		ENV_FDT_ADDR_R "=0xAb000000\0"		\
		ENV_KERNEL_ADDR_R "=0x90000000\0"  \
		ENV_RAMDISK_ADDR_R "=0x98000000\0" \
		ENV_RAMDISK_MAX_SIZE "=0x4000000\0" \
		ENV_LANTIN_ADDR_R "=0x98000000\0"		\
		ENV_DOMU1_ADDR_R "=0x90000000\0"	\
		ENV_DOMU1_RAMDISK_ADDR_R "=0x86000000\0"	\
		ENV_DOMU1_RAMDISK_END_ADDR_R "=0x87FFFFFF\0"	\
		ENV_DOMU1_FDT_ADDR_R "=0x9A000000\0"	\
		ENV_HB_DUMU1_FDT_CMD "=fdt addr $domu1_fdt_addr_r; fdt resize 32768; fdt chosen $domu1_ramdisk_addr_r $domu1_ramdisk_end_addr_r; fdt boa\0" \
		"tftp_path=cicd/j6p\0"   \
		"serverip=10.106.32.51\0" \
		"gatewayip=10.106.32.1\0"  \
		"netmask=255.255.252.0\0"  \
		"img_kernel=Image\0" \
		"img_ramfs=rootfs.cpio.gz\0" \
		"img_dtb=hobot-j6p-matrix.dtb\0"	\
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
		"bootdelay=0\0"	\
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
#define DDRSYS_SYS_PG              (0x3FU) /**<  ddr sys partial good*/

/*
 * Serial Port configuration
 * The following definitions let you select what serial you want to use
 * for your console driver.
 */

#define CONFIG_SYS_BAUDRATE_TABLE \
    { 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600 }

#define COUNTER_FREQUENCY        40000000    /* 40MHz */

#ifdef CONFIG_SPL_BUILD
/**************************************** ******************/
/********************* SPL memory region  ******************/
/**************************************** ******************/
 //     CONFIG_SPL_TEXT_BASE                    0x05600000       /* in spl defconfig */
#define CONFIG_SPL_MAX_SIZE                     0x40000         /* spl text size */
//      DTB size                                < 0x3000        /* attach with the spl image */
#define CONFIG_SPL_BSS_START_ADDR               0x05700000      /* spl bss start */
#define CONFIG_SPL_BSS_MAX_SIZE                 0x2000          /* spl bss size */
#define CONFIG_SPL_STACK                        0x05710000      /* spl stack_f start */
#define CONFIG_SPL_STACK_SIZE                   0x4000          /* spl stack_f size */
#define CONFIG_MALLOC_F_ADDR                    0x05720000      /* spl malloc_f start */
//      CONFIG_MALLOC_F_ADDR                    0x4000          /* spl malloc_f size <in spl defconfig> */
//#define SPL_TLB_ADDR                            0x0C980000      /* spl tlb limit, after arm_reserve_mmu is 0x08040000 to 0x0805a000 , Address aligned to 64KB */
//      CONFIG_SPL_STACK_R_ADDR                 0x0D400000      /* spl stack_r addr, grow downward */
#define CONFIG_SYS_SPL_MALLOC_START             0x05780000      /* spl malloc_r start , reloc on ddr */
#define CONFIG_SYS_SPL_MALLOC_SIZE              0x20000        /* spl malloc_r size */
#endif

#define SPL_HEADER_MAX_SIZE SZ_4K

#define IMAGE_BASE 0xa0000000
#define BOOT_FLAGS_ADDR IMAGE_BASE
#define BL31_IMAGE_ADDR IMAGE_BASE + 0x100000
#define UBOOT_IMAGE_ADDR IMAGE_BASE + 0xb200000
#define OPTEE_IMAGE_ADDR IMAGE_BASE + 0x2000000
#define BL31_DTB_ADDR IMAGE_BASE + 0xb000000

/* BL31 Last Log */
#define BL31_LAST_LOG_MAGIC  0x1A45D9BEU
#define BL31_LAST_LOG_BASE   0x81210000U
#define BL31_LAST_LOG_SIZE   0x10000U

#define MMAP_MCU_SRAM_BASE	0xC800000UL
#define MMAP_DEVICE_BASE	0x20000000UL
#define MMAP_LOW_DDR_BASE1	0x80000000UL
#define MMAP_LOW_DDR_SIZE1	0x20100000UL
#define MMAP_LOW_DDR_BASE2	0xA0280000UL
#define MMAP_LOW_DDR_SIZE2	0x1D80000UL
#define MMAP_LOW_DDR_BASE3	0xA5E00000UL
#define MMAP_LOW_DDR_SIZE3	0x4000000UL
#define MMAP_LOW_DDR_BASE4	0xAA000000UL
#define MMAP_LOW_DDR_SIZE4	0x56000000UL

#define MMAP_HIGH_DDR_BASE	0x4080000000UL

#ifdef CONFIG_HOBOT_J6E
#define MMAP_HIGH_PCIE_BASE	0x8000000000UL
#define HIGH_PCIE_SIZE		0x8000000000
#elif CONFIG_HOBOT_J6P
#define MMAP_HIGH_PCIE_BASE	0xc000000000UL
#define HIGH_PCIE_SIZE		0x4000000000
#endif

/** Partial Good Map **/
#define PGMAP_STATUS                   28
#define PGMAP_RECONFIG_DIS             27
#define PGMAP_DDR                      26
#define PGMAP_CPE2                     25
#define PGMAP_CPE1                     24
#define PGMAP_CPE0                     23
#define PGMAP_MIPI_CPHY5               22
#define PGMAP_MIPI_CPHY2               21
#define PGMAP_MP4_3                    19
#define PGMAP_MP4_2                    18
#define PGMAP_MP4_1                    17
#define PGMAP_MP4_0                    16
#define PGMAP_BPU3                     3
#define PGMAP_BPU2                     2
#define PGMAP_BPU1                     1
#define PGMAP_BPU0                     0


/** lantinhv sys info **/
#define SYS_MEM_INFO_VERSION           0x00000001ULL
#define CPU_CLUSTER_BITMAPS_VERSION    0x00000001ULL
#define SYS_REGION_MAX_NUM             10
#define CLUSTER_MAX_NUM                8
#define SYS_MEM_INFO_MAGIC             0x4D454D5F494E464FULL
#define CPU_CLUSTER_BITMAPS_MAGIC      0x434C5354424D4147ULL
#define SYS_MAP_KSAFETY_OFFSET         0x400

#define MP4_CLUSTER_COUNT              4
#define MP4_CLUSTER_DISABLE            0x0
#define MP4_CLUSTER_ENABLE             0xf
#define MP4_CLUSTER_LOCKSTEP           0x3
#define MP2_CLUSTER_ENABLE             0x3
#define PGMAP_FIRST_MP4_BIT            PGMAP_MP4_0

/* The base address will be replaced by hardware_gen.py with the actual address from device tree */
#define PADDR_SYSMEM_REGIONS_INFO_BASE (0xff401000UL + SYS_MAP_KSAFETY_OFFSET)

#endif
