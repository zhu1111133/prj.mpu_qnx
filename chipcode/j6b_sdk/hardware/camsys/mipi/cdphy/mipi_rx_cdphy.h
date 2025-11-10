/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __MIPI_RX_CDPHY_H__
#define __MIPI_RX_CDPHY_H__

#ifndef osdev_pre
#define osdev_pre	"[PHY][CDPHY]"
#endif
#include "../hobot_mipi_osal.h"

#include "mipi_comm_cdphy.h"
#include "mipi_common.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#include "mipi_rx_cdphy_reg_v7.07b.h"
#else
#include "mipi_rx_cdphy_reg_v7.08a.h"  //j6p
#endif

#include "../hobot_mipi_phy_ops.h"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_rx_cdphy_dbg(id, format, ...) do { \
		if(rx_debug >= (uint32_t)2) { \
			os_dev_t __phy_dev = { 0 }; \
			__phy_dev.devno = (dev_t)mipi_phy_wrap_rxid_get(id); \
			mipi_debug(&__phy_dev, format "\n", ##__VA_ARGS__); \
		} \
	} while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_rx_cdphy_inf(id, format, ...) do { \
		if(rx_debug >= (uint32_t)1) { \
			os_dev_t __phy_dev = { 0 }; \
			__phy_dev.devno = (dev_t)mipi_phy_wrap_rxid_get(id); \
			mipi_info(&__phy_dev, format "\n", ##__VA_ARGS__); \
		} \
	} while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mipi_rx_cdphy_err(id, format, ...) do { \
		os_dev_t __phy_dev = { 0 }; \
		__phy_dev.devno = (dev_t)mipi_phy_wrap_rxid_get(id); \
		mipi_err(&__phy_dev, format "\n", ##__VA_ARGS__); \
	} while(0)

#define mipi_rx_cdphy_set_field_val(rv, f, fv) {\
	mipi_set_field_val((rv), (fv), (mipi_rx_cdphy_fields[f].offset), (mipi_rx_cdphy_fields[f].length));\
}

/*Set value depend on bitrate: 0x28(<1.5GHz) or 0x68(>1.5GHz)*/
#define DPHY_DDL_CAL_ADDR_MSB                         7
#define DPHY_DDL_CAL_ADDR_LSB                         0
#define DPHY_DDL_CAL_ADDR_G1500                       0x68
#define DPHY_DDL_CAL_ADDR_LE1500                      0x68 /*0x28, todo, need check*/

/*Set value depend on bitrate: 0x0(<1.5GHz) or 0x40(>1.5GHz)*/
#define DDLCAL_DISABLE_TIME_MSB                       15
#define DDLCAL_DISABLE_TIME_LSB                       8
#define DDLCAL_DISABLE_TIME_G1500                     0x19
#define DDLCAL_DISABLE_TIME_LE1500                    0x00

#define DDL_CAL_DONE                                  0x1

/**
 * @brief mipi_rx_cdphy_write_field, write field value
 * @param id MIPI ID
 * @param regbase The virtual address of phy base register address
 * @param reg The enum of field name
 * @param field_value The value of field
 */
void mipi_rx_cdphy_write_field(uint8_t id, void *regbase,
		enum mipi_rx_cdphy_field_name field, uint32_t field_value);

/**
 * @brief  Configures the MIPI receiver's CDPHY for partial good operation.
 * @param id MIPI controller ID
 * @return [rx_id] rx phy ID, [-EINVAL] fail to init
 */
int8_t mipi_rx_cdphy_partial_good_config(uint8_t id);

/**
 * @brief mipi_rx_cdphy_dphy_initialize, phy init function pointer, support DPHY, CDPHY-DPHY, CDPHY-CPHY
 * @param id MIPI ID
 * @param rx_id rx cdphy ID
 * @param regbase The virtual address of controller base register address
 * @param phy_regbase The virtual address of phy base register address
 * @param mipiclk bitrate of mipi speed
 * @param lane number of lanes or tiors
 * @param settle time parameter
 * @return [0] successfully init, [-EINVAL] fail to init
 */
int32_t mipi_rx_cdphy_dphy_initialize(uint8_t id, uint8_t rx_id, void *regbase, void *phy_regbase,
		uint16_t mipiclk, uint16_t lane, uint16_t settle);

/**
 * @brief  Initialize the rx  cdphy updata param mutex lock.
 */
void mipi_rx_cdphy_lock_init(void);

/**
 * @brief mipi_rx_cdphy_cphy_initialize, phy init function pointer, support DPHY, CDPHY-DPHY, CDPHY-CPHY
 * @param id MIPI ID
 * @param rx_id rx cdphy ID
 * @param regbase The virtual address of controller base register address
 * @param phy_regbase The virtual address of phy base register address
 * @param mipiclk bitrate of mipi speed
 * @param lane number of lanes or tiors
 * @param settle time parameter
 * @return [0] successfully init, [-EINVAL] fail to init
 */
int32_t mipi_rx_cdphy_cphy_initialize(uint8_t id, uint8_t rx_id, void *regbase, void *phy_regbase,
		uint16_t mipiclk, uint16_t lane, uint16_t settle);

/**
 * @brief mipi_rx_cdphy_update_bitrate_setting, according fomula to set rx cdphy bit rate
 * @param id mipi rx id
 * @param is_cphy cphy or dphy
 * @param phy_regbase The virtual address of phy base register address
 * @param tbl The table of default cdphy parameter.
 * @param tbl_zie size of tbl
 * @param bitrate target bitrate per lane/trio
 * @return [0] load successfully, [-EINVAL] load fail
 */
int32_t mipi_rx_cdphy_update_bitrate_setting(uint8_t id, uint32_t is_cphy, void *phy_regbase, struct cdphy_param_t *tbl,
	uint32_t tbl_size, uint32_t bitrate);

/**
 * @brief mipi_rx_cdphy_getstatus
 * @param id mipi rx id
 * @param regbase The virtual address of controller base register address
 * @param phy_regbase The virtual address of phy base register address
 */
void mipi_rx_cdphy_getstatus(uint8_t id, void *regbase, void *phy_regbase);

/**
 * @brief mipi_rx_cdphy_update_field_table
 * @param id mipi rx id
 * @param phy_regbase The virtual address of phy base register address
 * @param tbl The FIELD table of default cdphy parameter.
 * @param tbl_zie size of tbl
 * @param field The enum of field name
 * @param field_val The value of field
 */
int32_t mipi_rx_cdphy_update_field_table(uint8_t id, void *phy_regbase, struct cdphy_param_t *tbl, uint32_t tbl_size,
		enum mipi_rx_cdphy_field_name field, const uint32_t field_val);
/**
 * @brief mipi_rx_cdphy_wait_phy_ready
 * @param id mipi rx id
 * @param regbase The virtual address of controller base register address
 * @param phy_regbase The virtual address of phy base register address
 * @return [0] ready, [-1] not ready
 */

/**
 * @brief mipi_rx_cdphy_wait_phy_ready
 * @param id mipi rx id
 * @param regbase The virtual address of controller base register address
 * @param phy_regbase The virtual address of phy base register address
 * @return [0] ready, [-1] not ready
 */
int32_t mipi_rx_cdphy_wait_phy_ready(uint8_t id, void *regbase, void *phy_regbase);

/**
 * @brief mipi_rx_cdphy_set_hs_receivers
 * @param id mipi rx id
 * @param phy_regbase The virtual address of phy base register address
 * @param is_cphy cphy or dphy
 * @param bitrate the bitrate per lane/trio
 * @return [0] ready, [-1] not ready
 */
int32_t mipi_rx_cdphy_set_hs_receivers(uint8_t id, uint32_t is_cphy, void *phy_regbase, uint32_t bitrate);
#endif //_MIPI_RX_CDPHY_H__
