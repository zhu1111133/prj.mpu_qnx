/**
 * @file        ddr_engine.h
 * @brief       header file for ddr engine
 * @details     include ddr core driver and resource info
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef DDR_ENGINE_H_
#define DDR_ENGINE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <common/sys_common.h>
#include <hb_ddr.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * @def DDR_SW_VERSION
 * DDR software version string format
 */
#define DDR_SW_VERSION \
	("ddrp_sw_v:" __stringify(CONFIG_MAJRO_VERSION) "." __stringify(CONFIG_MINOR_VERSION) "." \
		     __stringify(CONFIG_PATCH_VERSION))


/**
 * @def DDR_SW_VERSION
 * DDR software version hex format
 */
#define DDR_SW_VERSION_HEX ((CONFIG_MAJRO_VERSION << 24) | (CONFIG_MINOR_VERSION << 16) | CONFIG_PATCH_VERSION)

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
// Ops register
void hobot_ddr_register_ops(const struct ddr_ops *ops);

#endif  // DDR_ENGINE_H_
