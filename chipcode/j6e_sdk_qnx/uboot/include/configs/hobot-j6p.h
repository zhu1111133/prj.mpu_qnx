/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * (C) Copyright 2023 Horizone Co., Ltd
 */

#ifndef __HOBOT_J6SOC_H
#define __HOBOT_J6SOC_H

#define HOBOT_SIP_FUNC_ID	0x82000009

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
		"scriptaddr=0x3081000000\0"     \
		"fdt_addr_r=0x3081800000\0"		\
		"xen_addr_r=0x3082000000\0"		\
		"lantin_addr_r=0x300c000000\0"		\
		"kernel_addr_r=0x3085000000\0"  \
		"domu1_addr_r=0x3087000000\0"	\
		"ramdisk_addr_r=0x3089000000\0" \
		"domu1_ramdisk_addr_r=0x3090000000\0"	\
		"domu2_addr_r=0x3092000000\0"	\
		"domu2_ramdisk_addr_r=0x3094000000\0"	\
		"kernel_comp_addr_r=0x3094000000\0"  \
		"kernel_comp_size=0x4000000\0"   \
		ENV_AB_SELECT_CMD "=" AB_SELECT "\0"   \
		ENV_AVB_VERIFY_BOOT_CMD "=hb_avb_helper $bootintf $bootdev ${slot_suffix} \0"                         \
		ENV_ENTER_SAFETY_CMD "=echo \"enter safety mode\"; btype reboot recovery;\0"		\
		ENV_BOOTINTF "=mmc\0"                    \
		ENV_BOOTDEV "=0\0"  \
		BOOTENV

#define ENV_AB_SELECT_CMD "ab_select_cmd"
#define ENV_AVB_VERIFY_BOOT_CMD "ab_boot"
#define ENV_DISTRO_BOOTCMD "distro_bootcmd"
#define ENV_ENTER_SAFETY_CMD "enter_safety_cmd"

#define ENV_BOOTINTF    "bootintf"
#define ENV_BOOTDEV     "bootdev"
#endif
