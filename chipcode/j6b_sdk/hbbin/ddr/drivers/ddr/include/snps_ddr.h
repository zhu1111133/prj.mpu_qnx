/**
 * @file        snps_ddr.h
 * @brief       provide ddr common define
 * @details     provide ddr common define, include register base address and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SNPS_DDR_H_
#define SNPS_DDR_H_
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <common/sys_common.h>
#include "snps_ctl_reg_offset.h"
#include "snps_ctl_reg_union.h"
#include "snps_phy_dmem_head.h"
#include "snps_phy_reg_offset.h"
#include "snps_phy_reg_union.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/* Support ddrsys control ch enum constant */
enum ddrctl_ch {
	DDRCTL_CH0,
	DDRCTL_CH1,
	DDRCTL_CH_MAX
};


#define BYTES_LANE       (4)
#define BITS_PER_BYTES   (9)

// Assuming no devices density below 1GB will be used, so just need this macro
#define BYTE_TO_GB(byte) ((byte)>>10>>10>>10)

// Determine mem size
#define BYTE(m)  (m)
#define KB(m) ((m) * 1024)
#define MB(m) ((m) * 1024 * 1024)
#define GB(m) ((m) * 1024 * 1024 * 1024)

#define CONFIG_J6E_BRINGUP
#define CONFIG_FUSA_ENABLE

/**
 * DDR type enumeration constant.
 * 3-bit significant bits:
 * The lower bits [0:1] indicate the sdram series: 0-LP4 1-LP5 2-DDR4 3-DDR5
 * The upper bit 2 indicate the sdram product: 0-LPDDR4/5 1-LPDDR4x/5x,... depends on bit[0:1]
 */
enum ddr_type_e {
	LPDDR4  = 0x0,
	LPDDR4x = 0x4,
	LPDDR5  = 0x1,
	LPDDR5x = 0x5,
	TYPE_RESERVED = 0x6,
};

/**
 * Determine if ddr_type is LPDDR4 cluster
 */
#define IS_LPDDR4(ddr_type)  (!((ddr_type) & 0x3))

/**
 * Determine if ddr_type is LPDDR5 cluster
 */
#define IS_LPDDR5(ddr_type)  (((ddr_type) & 0x3U) == 1U ? true : false)


/* Support ddrsys enum constant */
/* TODO: should adapt count */
enum ddrctl_sys {
	DDR_SYS0 = 0,
#if defined(CONFIG_SIGIP) || defined(CONFIG_SIGIE)
	DDR_SYS1,
	DDR_SYS2,
#endif
#ifdef CONFIG_SIGIP
	DDR_SYS3,
	DDR_SYS4,
	DDR_SYS5,
	DDR_SYS6,
	DDR_SYS7,
#endif
	DDR_SYS_MAX
};

/* Support port enum constant */
enum ddrctl_port {
	PORT0 = 0,
	PORT_MAX
};

/**
 * Support cs enum constant
 */
enum ddr_rank {
	RANK_0 = 0,
	RANK_1 = 1,
	SINGLE_RANK = 1,
	DUAL_RANK,
	SUPPORT_MAX_RANK_NUM = DUAL_RANK,
};

enum ddr_swap_type {
	SWAP_TYPE0 = 0,
	SWAP_TYPE1 = 1,
	MAX_SWAP_TYPE_CNT,
};

/**
 * IO width enum constant
 */
enum io_width {
	X16 = 0x0,
	X8
};

/**
 * DDR freq enum constant
 */
enum ddr_freq {
	FREQ_100 = 100,
	FREQ_667 = 667,
	FREQ_1600 = 1600,
	FREQ_3200 = 3200,
	FREQ_4266 = 4266,
	FREQ_5500 = 5500,
	FREQ_6000 = 6000,
	FREQ_6400 = 6400
};

enum phy_byte {
	BYTE0 = 0,
	BYTE1,
	BYTE2,
	BYTE3,
};

/**
 * sdram die denisty macro define
 * For LPDDR4, can be used to represent the capacity of device.
 * For LPDDR5, can be used to represent the capacity of device.
 */
#define DDR_1Gb    (0x08000000)
#define DDR_2Gb    (0x10000000)
#define DDR_3Gb    (0x18000000)
#define DDR_4Gb    (0x20000000)
#define DDR_6Gb    (0x30000000)
#define DDR_8Gb    (0x40000000)
#define DDR_12Gb   (0x60000000)
#define DDR_16Gb   (0x80000000)
#define DDR_24Gb   (0xC0000000)
#define DDR_32Gb   (0x100000000)
#define DDR_48Gb   (0x180000000)
#define DDR_64Gb   (0x200000000)
#define DDR_128Gb  (0x400000000)

#define CHIP_PG_MAP     (0x232105C4u)


/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/


/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
extern uint32_t g_inline_ecc_config;
extern uint8_t g_inline_ecc_enable;

static inline uint32_t sys_get_inline_ecc_cfg(void)
{
	return g_inline_ecc_config;
}

static inline uint8_t sys_get_inline_ecc_statue(void)
{
	return g_inline_ecc_enable;
}


#endif // SNPS_DDR_H_
