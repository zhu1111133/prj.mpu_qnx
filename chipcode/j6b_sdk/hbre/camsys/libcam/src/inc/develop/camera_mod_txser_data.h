//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_mod_txser_data.h
 *
 * @NO{S10E02C06}
 * @ASIL{B}
 */

#ifndef __CAMERA_MOD_TXSER_DATA_H__
#define __CAMERA_MOD_TXSER_DATA_H__

#include <stdint.h>

#include "cam_config.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TXS_LINK_MAP_CSI_VALID(v, c)	(((((uint32_t)(v) >> (uint32_t)2) & (uint32_t)0x3) == (uint32_t)(c)) || ((((uint32_t)(v) >> (uint32_t)6) & (uint32_t)0x3) == (uint32_t)(c)) || \
					 ((((uint32_t)(v) >> (uint32_t)10) & (uint32_t)0x3) == (uint32_t)(c)) || ((((uint32_t)(v) >> (uint32_t)14) & (uint32_t)0x3) == (uint32_t)(c)))

#define TXS_LANE_MODE_DESKEW(v)	(((v) >> 6U) & 0x1U)
#define TXS_LANE_MODE_MODE(v)	(((v) >> 5U) & 0x1U)
#define TXS_LANE_MODE_CPHY(v)	(((v) >> 4U) & 0x1U)
#define TXS_LANE_MODE_LANEB(v)	(((v) >> 2U) & 0x3U)
#define TXS_LANE_MODE_LANEA(v)	(((v) >> 0U) & 0x3U)
/* get phy lane num to use by lane_mode */
#define TXS_LANE_MODE_LANE_NUMB(v) \
		((TXS_LANE_MODE_LANEB(v) != 0U) ? TXS_LANE_MODE_LANEB(v) : (TXS_LANE_MODE_CPHY(v) ? 3 : 4))
#define TXS_LANE_MODE_LANE_NUMA(v) \
		((TXS_LANE_MODE_LANEA(v) != 0U) ? TXS_LANE_MODE_LANEA(v) : (TXS_LANE_MODE_CPHY(v) ? 3 : 4))

#define TXS_GPIO_MAX		(2)
#define TXS_ERRB_GPIOARR_INDEX	(0)
#define TXS_LOCK_GPIOARR_INDEX	(1)

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
#define GPIO_NUMBER 6
#endif

/**
 * @struct txser_emode_type_s
 * txser extra mode struct
 * @NO{S10E02C05}
 */
typedef struct txser_emode_type_s {
	int32_t mode;
	const char *name;
	const char *version;
	void *data;
} txser_emode_type_t;

/**
 * @def TXSER_EMADD
 * add emode struct of txser module to emode struct array
 * m     - emode enum index named with flag string
 * v     - version string of this emode
 * d     - the private data for this emode
 */
 //coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10.01
#define TXSER_EMADD(m, v, d)	{ (int32_t)(m), #m, v, (void *)(d) }
/**
 * @def TXSER_EMEND
 * end of emode struct array
 */
#define TXSER_EMEND()				{ 0 }

/**
 * @struct txser_info_s
 * txser module data info struct
 * @NO{S10E02C05}
 */
typedef struct txser_info_s {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7.01
	uint32_t bus_type;
	uint32_t bus_num;
	uint32_t txser_addr;
	uint32_t bus_timeout;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t gpio_num;
	int32_t gpio_pin[GPIO_NUMBER];
	int32_t gpio_level[GPIO_NUMBER];
#endif
	int32_t gpio_enable;
	int32_t gpio_levels;
	uint32_t lane_mode; /* bit[1:0/3:2]-0:default,n:lane num; bit[4]-0:dphy,1:cphy; bit[5]-0:2*4mode,1:4*2mode; bit[6]-phy deskew */
	uint32_t reset_delay;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t extra_mode;
	uint32_t txser_attr;
	int32_t txser_gpio[TXS_GPIO_MAX];
	uint32_t reserved1[8];
	char *txser_name;
	void *txser_ops;
	uint32_t reserved2[16];
} txser_info_t;

#define TXS_ERRB_PIN(d)		(d->txser_gpio[TXS_ERRB_GPIOARR_INDEX])
#define TXS_LOCK_PIN(d)		(d->txser_gpio[TXS_LOCK_GPIOARR_INDEX])

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_MOD_TXSER_DATA_H__ */


