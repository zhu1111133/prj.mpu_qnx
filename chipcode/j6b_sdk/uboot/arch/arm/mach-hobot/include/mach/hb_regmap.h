/*
 *    COPYRIGHT NOTICE
 *   Copyright 2023 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef HB_REGMAP_H
#define HB_REGMAP_H

#include <common.h>
#include <linux/types.h>
#include <linux/const.h>

#define RELEASE_CODE_AFTER_BL31_REGMAP 1
/*
 * HB_REGMAP VERSION
 */
 #define REGMAP_VER_MAJOR 1
 #define REGMAP_VER_MINOR 0
 #define REGMAP_VER_PATCH 0

#define REGMAP_MAJOR_VERSION(ver) ((ver >> 24) & 0xff)
#define REGMAP_MINOR_VERSION(ver) ((ver >> 16) & 0xff)
#define REGMAP_PATCH_VERSION(ver) ((ver >> 0) & 0xff)

#define REGMAP_VERSION_MATCH(_major, _minor) \
    ((_major == REGMAP_VER_MAJOR) && (_minor >= REGMAP_VER_MINOR))

/* system control interface */
#define SCI_BOOT_FLAGS_MAGIC		(0xdead000000000000ULL)
#define SCI_BOOT_FLAGS_MASK			(0xffff000000000000ULL)
#define SCI_BOOT_FLAGS_MAGIC_LEN 	(SCI_BOOT_FLAGS_MAGIC | sizeof(struct sci_boot_flags))

#define SCI_BOOT_FLAGS "hb_sci@boot_flags"
#define SCI_ANO_BOOTCNT "hb_sci@acore_boot_count"

#define J6X_CFG_PARTITION_OFFSET        UL(0x8)
#define J6X_CFG_MAX_DDR_BANK            UL(16)

enum atf_partition_running_type {

	/*! Hypervisor running type. */
	HB_ATF_RUNNING_TYPE_HYPER = 0,
	/*! Partition running type. */
	HB_ATF_RUNNING_TYPE_PARTITION,
	/*! This type for J6E. */
	HB_ATF_RUNNING_TYPE_J6E,
	/*! Max terminator. */
	HB_ATF_RUNNING_TYPE_MAX,
};

struct j6_ddr_info {
	uint64_t start;            /**< ddr start address */
	uint64_t size;             /**< ddr size */
	uint32_t info;        /**< ddr infomation bit[0~7] ddr vendor bit[8~15] ddr type bit[16~31] ddr freq*/
	uint32_t other;
};

#define DDR_VENDER_SEL(x)   (x & 0xff)
#define DDR_TYPE_SEL(x)     (((x) >> 8) & 0xff)
#define DDR_FREQ_SEL(x)     (((x) >> 16) & 0xffff)

struct sci_boot_flags {

	union {
		struct {
			uint64_t magic; /**< boot flags magic */
			uint64_t partition_offset; /**< partition offset */
			enum atf_partition_running_type run_mode;
			uint64_t bl32_entry;
			uint64_t bl33_entry;
			uint64_t dtb_entry;
			uint64_t bl32_entry_alt;
			struct j6_ddr_info ddr_bank[J6X_CFG_MAX_DDR_BANK];
			uint32_t scmi_shm_base;
			uint32_t scmi_shm_size;
			uint32_t bl31_last_log_magic;
			uint32_t bl31_last_log_base;
			uint32_t bl31_last_log_size;
		};
		uint32_t reserved1[0x200 / 4];
	};
	union {
		struct {
			uint32_t strap_pin;           /**< strap pin information */
			uint32_t debug_mask;          /**< debug mask */
			uint32_t soc_version;         /**< soc version */
			uint32_t boot_reason;         /**< boot reason */
			uint32_t bootaction;          /**< boot action,for reboot recovery */
			uint32_t boardid_adc_ch0;     /**< board id channel 0 adc */
			uint32_t boardid_adc_ch1;     /**< board id channel 1 adc */
			uint32_t system_slot;         /**< system slot information */
			uint32_t code_boot;           /**< code boot */
			uint32_t lock_state;
			uint64_t antirollback_a;
			uint64_t antirollback_b;
			uint32_t chipid;
			uint32_t boarduid[4];
			uint32_t secboot_label;
			uint32_t bootinfo;
			// uint8_t  ipv4_hex[4];
			// uint8_t  serverip_hex[4];
			// uint8_t  gateway_hex[4];
			// uint8_t  netmask_hex[4];
			// uint8_t  mac_hex[6];
			uint32_t bootcount;
			uint32_t secure_lifecycle;
			char soc_name[8];
			char pcie_mode[8];
			char hw_name[16];
			char version[16];
			char bootsrc[16];
			char fdt_feat[32];
			char pxe_label[32];
			uint32_t pg_map;
		};
		uint32_t reserved2[0x100 / 4];
	};
} __attribute__((__aligned__(8)));

#define HB_SCI_BOOTFLAG_MEM(mem) (offsetof(struct sci_boot_flags, mem))

#define HOBOT_SCI_MAGIC                HB_SCI_BOOTFLAG_MEM(magic)
#define HOBOT_SCI_PART_UART_BASE_ADDR  HB_SCI_BOOTFLAG_MEM(uart_base_addr)
#define HOBOT_SCI_DTB_ADDR             HB_SCI_BOOTFLAG_MEM(dtb_addr)
#define HOBOT_SCI_DRAM_START           HB_SCI_BOOTFLAG_MEM(ddr_bank[0].start)
#define HOBOT_SCI_DRAM_SIZE            HB_SCI_BOOTFLAG_MEM(ddr_bank[0].size)
#define HOBOT_SCI_DRAM_INFO            HB_SCI_BOOTFLAG_MEM(ddr_bank[0].info)
#define HOBOT_SCI_SCMI_SHM_BASE        HB_SCI_BOOTFLAG_MEM(scmi_shm_base)
#define HOBOT_SCI_SCMI_SHM_SIZE        HB_SCI_BOOTFLAG_MEM(scmi_shm_size)
#define HOBOT_SCI_BL31_LAST_LOG_MAGIC  HB_SCI_BOOTFLAG_MEM(bl31_last_log_magic)
#define HOBOT_SCI_BL31_LAST_LOG_BASE   HB_SCI_BOOTFLAG_MEM(bl31_last_log_base)
#define HOBOT_SCI_BL31_LAST_LOG_SIZE   HB_SCI_BOOTFLAG_MEM(bl31_last_log_size)

#define HOBOT_SCI_STRIP_PIN            HB_SCI_BOOTFLAG_MEM(strap_pin)
#define HOBOT_SCI_DEBUG_MASK           HB_SCI_BOOTFLAG_MEM(debug_mask)
#define HOBOT_SCI_SOC_VER              HB_SCI_BOOTFLAG_MEM(soc_version)
#define HOBOT_SCI_BOOTREASON           HB_SCI_BOOTFLAG_MEM(boot_reason)
#define HOBOT_SCI_BOOTACTION           HB_SCI_BOOTFLAG_MEM(boot_action)
#define HOBOT_SCI_BOARDID_CH0          HB_SCI_BOOTFLAG_MEM(boardid_adc_ch0)
#define HOBOT_SCI_BOARDID_CH1          HB_SCI_BOOTFLAG_MEM(boardid_adc_ch1)
#define HOBOT_SCI_SYSTEM_SLOT          HB_SCI_BOOTFLAG_MEM(system_slot)
#define HOBOT_SCI_CODE_BOOT            HB_SCI_BOOTFLAG_MEM(code_boot)
#define HOBOT_SCI_ANTIROLLBACK_A       HB_SCI_BOOTFLAG_MEM(antirollback_a)
#define HOBOT_SCI_ANTIROLLBACK_B       HB_SCI_BOOTFLAG_MEM(antirollback_b)
#define HOBOT_SCI_LOCK_STATE           HB_SCI_BOOTFLAG_MEM(lock_state)
#define HOBOT_SCI_CHIPID               HB_SCI_BOOTFLAG_MEM(chipid)
#define HOBOT_SCI_BOARDUID             HB_SCI_BOOTFLAG_MEM(boarduid)
#define HOBOT_SCI_SECBOOT_LABEL        HB_SCI_BOOTFLAG_MEM(secboot_label)
#define HOBOT_SCI_BOOTINFO             HB_SCI_BOOTFLAG_MEM(bootinfo)
// #define HOBOT_SCI_IPV4_HEX             HB_SCI_BOOTFLAG_MEM(ipv4_hex)
// #define HOBOT_SCI_SERVERIP_HEX         HB_SCI_BOOTFLAG_MEM(serverip_hex)
// #define HOBOT_SCI_GETWAY_HEX           HB_SCI_BOOTFLAG_MEM(gateway_hex)
// #define HOBOT_SCI_NETMASK_HEX          HB_SCI_BOOTFLAG_MEM(netmask_hex)
// #define HOBOT_SCI_MAC_HEX              HB_SCI_BOOTFLAG_MEM(mac_hex)
#define HOBOT_SCI_BOOTCOUNT            HB_SCI_BOOTFLAG_MEM(bootcount)
#define HOBOT_SCI_LIFECYCLE            HB_SCI_BOOTFLAG_MEM(secure_lifecycle)
#define HOBOT_SCI_SOC_NAME             HB_SCI_BOOTFLAG_MEM(soc_name)
#define HOBOT_SCI_HW_NAME              HB_SCI_BOOTFLAG_MEM(hw_name)
#define HOBOT_SCI_VERSION              HB_SCI_BOOTFLAG_MEM(version)
#define HOBOT_SCI_PCIEMODE             HB_SCI_BOOTFLAG_MEM(pcie_mode)
#define HOBOT_SCI_BOOTSRC              HB_SCI_BOOTFLAG_MEM(bootsrc)
#define HOBOT_SCI_FDT_FEAT             HB_SCI_BOOTFLAG_MEM(fdt_feat)
#define HOBOT_SCI_PXE_LABEL            HB_SCI_BOOTFLAG_MEM(pxe_label)
#define HOBOT_SCI_CHIP_PGMAP           HB_SCI_BOOTFLAG_MEM(pg_map)

/**
 * these flags will be set on fpga platform, so must be at fixed position
 */
check_member(sci_boot_flags, magic, 0x0);
check_member(sci_boot_flags, ddr_bank[0].start, 0x38);
check_member(sci_boot_flags, ddr_bank[1].start, 0x50);
check_member(sci_boot_flags, ddr_bank[2].start, 0x68);
check_member(sci_boot_flags, bl31_last_log_magic, 0x1C0);
check_member(sci_boot_flags, bl31_last_log_base, 0x1C4);
check_member(sci_boot_flags, bl31_last_log_size, 0x1C8);

check_member(sci_boot_flags, strap_pin, 0x200);
check_member(sci_boot_flags, debug_mask, 0x204);
check_member(sci_boot_flags, soc_version, 0x208);
check_member(sci_boot_flags, boot_reason, 0x20c);
check_member(sci_boot_flags, bootaction, 0x210);
check_member(sci_boot_flags, boardid_adc_ch0, 0x214);
check_member(sci_boot_flags, boardid_adc_ch1, 0x218);
check_member(sci_boot_flags, system_slot, 0x21c);
check_member(sci_boot_flags, code_boot, 0x220);
check_member(sci_boot_flags, lock_state, 0x224);
check_member(sci_boot_flags, antirollback_a, 0x228);
check_member(sci_boot_flags, antirollback_b, 0x230);
check_member(sci_boot_flags, chipid, 0x238);
check_member(sci_boot_flags, boarduid, 0x23c);
check_member(sci_boot_flags, secboot_label, 0x24c);
check_member(sci_boot_flags, bootinfo, 0x250);
// check_member(sci_boot_flags, ipv4_hex, 0x254);
// check_member(sci_boot_flags, serverip_hex, 0x258);
// check_member(sci_boot_flags, gateway_hex, 0x25c);
// check_member(sci_boot_flags, netmask_hex, 0x260);
// check_member(sci_boot_flags, mac_hex, 0x264);
check_member(sci_boot_flags, bootcount, 0x254);
check_member(sci_boot_flags, secure_lifecycle, 0x258);
check_member(sci_boot_flags, soc_name, 0x25c);
check_member(sci_boot_flags, pcie_mode, 0x264);
check_member(sci_boot_flags, hw_name, 0x26c);
check_member(sci_boot_flags, version, 0x27c);
check_member(sci_boot_flags, bootsrc, 0x28c);
check_member(sci_boot_flags, fdt_feat, 0x29c);
check_member(sci_boot_flags, pxe_label, 0x2bc);
check_member(sci_boot_flags, pg_map, 0x2dc);

#define SCI_BOOT_FLAGS_BASE 0xa0000000
#define SCI_BOOT_FLAGS_SIZE 0x300
/* 0x500-0x700 is ddr DDRC_VERSION_INFO */

_Static_assert(sizeof(struct sci_boot_flags) <= SCI_BOOT_FLAGS_SIZE,
	"struct sci_boot_flags exceed max size");
_Static_assert(sizeof(struct sci_boot_flags) % 4 == 0,
	"struct sci_boot_flags must be 4bype aligned");

#define J6X_FIELD_EXISTS(magic, offset)					    \
        ((((magic) & 0xffff000000000000ULL) == 0xdead000000000000ULL) &&    \
		(offset < ((magic) & (~0xffff000000000000ULL))))


struct regmap *hobot_sci_regmap(char *name);
uint64_t hb_regmap_read_u64(uint32_t offset);
#endif
