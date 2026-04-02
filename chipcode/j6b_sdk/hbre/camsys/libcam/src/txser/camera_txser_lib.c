//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_txser_lib.c
 *
 * @NO{S10E02C06}
 * @ASIL{B}
 */

#define pr_mod	"txser_lib"

#include <stdlib.h>
#include <string.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_env.h"
#include "camera_i2c.h"
#include "camera_gpio.h"
#include "camera_sys.h"

#include "cam_runtime.h"
#include "cam_module.h"
#include "cam_txser_lib.h"
#include "cam_vpf.h"
#include "cam_debug.h"

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief get txser extra_mode max config by lib module
 *
 * @param[in] module: the moudle struct of txser lib
 *
 * @return >=0:Success-the max of extra_mode, <0:Failure-not limit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7.01
static int32_t camera_txser_extra_mode_max(const camera_module_t *module)
{
	int32_t i = 0;
	txser_emode_type_t *emode;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	if (!CAMERA_MODULE_CHECK_VALID(module))
		return -HBN_STATUS_CAM_NOT_PERM;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	emode = (txser_emode_type_t *)TXSER_MODULE_GET_EMODE(module);
	if (emode == NULL)
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	while (emode[i].name != NULL) {
		i++;
	}

	return i;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief check the txser ko_version valid by lib module
 *
 * @param[in] module_ptr: the module struct of txser lib
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_txser_ko_version_check(const camera_module_t *module_ptr)
{
	int32_t ret = 0;
	const char *so_ver;
	camera_ko_version_t *ko_ver;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	if (!CAMERA_MODULE_CHECK_VALID(module_ptr))
		return RET_OK;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	ko_ver = CAMERA_MODULE_GET_KO_VERSION(module_ptr);
	if (ko_ver == NULL)
		return RET_OK;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	so_ver = CAMERA_MODULE_GET_VERSION(module_ptr);
	if (so_ver == NULL)
		so_ver = "unknown";
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		/* ko(of lib) version is valid? */
		if ((ko_ver->major == 0U) && (ko_ver->minor == 0U)) {
			cam_dbg("txser %s v%s ko_ver skip check\n", module_ptr->name, so_ver);
			return RET_OK;
		}
		/* ko(of lib) version show only here */
		cam_dbg("txser %s v%s ko v%u.%u\n", module_ptr->name, so_ver,
			ko_ver->major, ko_ver->minor);
	}

	return ret;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser config addr check is valid?
 *
 * @param[in] so_name: so name for error info show
 * @param[in] name: addr config name for error info show
 * @param[in] addr: addr config value to check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_txser_config_addr_check(char *so_name, const char *name, int32_t addr)
{
	if (!CAM_CONFIG_CHECK_RANGE(addr, CAM_TXSER_CHECK_ADDR_MIN, CAM_TXSER_CHECK_ADDR_MAX) &&
		(addr != CAM_TXSER_CHECK_ADDR_EXCEPT)) {
		cam_err("txser %s check config %s 0x%x not in range [0x%x, 0x%x]/0x%x error\n",
			so_name, name, addr, CAM_TXSER_CHECK_ADDR_MIN, CAM_TXSER_CHECK_ADDR_MAX,
			CAM_TXSER_CHECK_ADDR_EXCEPT);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser config value range check is valid?
 *
 * @param[in] so_name: so name for error info show
 * @param[in] name: config name for error info show
 * @param[in] val: config value to check
 * @param[in] min: config value min for check
 * @param[in] max: config value max for check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_txser_config_range_check(char *so_name, const char *name, int32_t value, int32_t min, int32_t max)
{
	if (!CAM_CONFIG_CHECK_RANGE(value, min, max)) {
		cam_err("txser %s check config %s 0x%x not in range [0x%x, 0x%x] error\n",
			so_name, name,  value, min, max);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser module check txs_config if valid?
 *
 * @param[in] lib: the txser module lib struct to used
 * @param[in] txs_config: the camera config stuct to check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_txser_config_check(camera_module_lib_t *lib, txser_config_t *txs_config)
{
	int32_t ret = RET_OK;
	int32_t cfg_error = 0, ver_error = 0;
	int32_t extra_mode_max;

	if ((lib == NULL) || (txs_config == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	/* no check? */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == TRUE)
		return RET_OK;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	cfg_error += camera_txser_config_addr_check(lib->so_name, "addr", txs_config->addr);
	cfg_error += camera_txser_config_range_check(lib->so_name, "reset_delay", txs_config->reset_delay,
				CAM_TXSER_CHECK_RESET_DELAY_MIN, CAM_TXSER_CHECK_RESET_DELAY_MAX);
	extra_mode_max = camera_txser_extra_mode_max(lib->module);
	if (extra_mode_max >= 0) {
		cfg_error += camera_txser_config_range_check(lib->so_name, "extra_mode", (int32_t)txs_config->extra_mode,
				0, extra_mode_max);
	}
	ver_error += camera_txser_ko_version_check(lib->module);

	if ((cfg_error + ver_error) != 0) {
		ret = (cfg_error != 0) ? (-HBN_STATUS_CAM_ILLEGAL_ATTR) : (-HBN_STATUS_CAM_MOD_VERSION_ERROR);
		cam_err("txser %s check%s%s error %d\n", txs_config->name,
			(cfg_error != 0) ? " confing" : "",
			(ver_error != 0) ? " version" : "", ret);
	}

	return ret;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief bind txs_if ops by txser module handle
 *
 * @param[in] htxs: the txser handle struct
 * @param[out] txs_if: the desrial_info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_txser_ops_bind(txser_handle_st *htxs, txser_info_t *txs_if)
{
	int32_t ret = RET_OK;
	camera_module_lib_t *lib;

	if ((htxs == NULL) || (txs_if == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	camera_debug_hcall_ri(htxs);
	cam_dbg("txser %s ops bind\n", htxs->txs_config.name);

	lib = &htxs->txser_lib;
	txs_if->txser_ops = lib->body;

	camera_debug_hcall_ro(htxs);
	return ret;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief parse txs_if by txser_config and vin_attr of txser handle
 *
 * @param[in] htxs: the txser handle struct
 * @param[out] txs_if: the desrial_info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t camera_txser_config_parse(txser_handle_st *htxs, txser_info_t *txs_if)
{
	int32_t ret = RET_OK;
	txser_config_t *cfg;
	camera_vin_attr_t *vin;
	vcon_attr_t *vcon;
	int32_t i;
	uint32_t diag_gpio_disable, vg_errb, vg_lock;

	if ((htxs == NULL) || (txs_if == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(htxs);
	cfg = &htxs->txs_config;
	vin = &htxs->vin_attr;
	vcon = &vin->vcon_attr;
	cam_dbg("txser %s 0x%02x config parse\n", cfg->name, cfg->addr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	txs_if->index = (uint32_t)VIN_ATTR_TO_TXSER_INDEX(vin, cfg->bus_select);
	txs_if->bus_type = I2C_BUS;
	if ((cfg->bus_select == 0U) && (((uint32_t)vcon->attr_valid & VCON_ATTR_V_BUS_MAIN) != 0U)) {
		txs_if->bus_num = (uint32_t)vcon->bus_main;
	} else if ((cfg->bus_select != 0U) && (((uint32_t)vcon->attr_valid & VCON_ATTR_V_BUS_SEC) != 0U)) {
		txs_if->bus_num = (uint32_t)vcon->bus_second;
	} else {
		cam_err("vcon no valid %s bus attr error\n",
			(cfg->bus_select != 0U) ? "second" : "main");
		return -HBN_STATUS_CAM_VCON_ATTR_ERROR;
	}
	txs_if->txser_addr = cfg->addr;
	txs_if->lane_mode = cfg->lane_mode;
	txs_if->extra_mode = cfg->extra_mode;
	if (cfg->link_map == 0U) {
		cfg->link_map = CAM_TXSER_LINK_MAP_DEFAULT;
		cam_dbg("txser%d %s link_map as default 0x%x\n", txs_if->index, cfg->name, cfg->link_map);
	}
	txs_if->gpio_enable = (int32_t)cfg->gpio_enable;
	txs_if->gpio_levels = (int32_t)cfg->gpio_level;
	if (txs_if->gpio_enable == 0) {
		if ((camera_gpio_power_auto_check(1) != 0) &&
			((((uint32_t)vcon->attr_valid & VCON_ATTR_V_GPIO_SER) != 0U) ||
			 ((cfg->bus_select > 1U) && (((uint32_t)vcon->attr_valid & VCON_ATTR_V_GPIO_OTH) != 0U)))) {
			if (cfg->bus_select > 1U) {
				/* use gpio_oth for the second txser if need */
				if (vcon->gpios[VGPIO_OTH_0] > 0)
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					txs_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_OTH_0 - (uint32_t)VGPIO_OTH_BASE));
				if (vcon->gpios[VGPIO_OTH_1] > 0)
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					txs_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_OTH_1 - (uint32_t)VGPIO_OTH_BASE));
			} else {
				/* use gpio_ser for the default txser */
				if (vcon->gpios[VGPIO_SER_PWREN] > 0)
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					txs_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_SER_PWREN - (uint32_t)VGPIO_SER_BASE));
				if (vcon->gpios[VGPIO_SER_PWREN2] > 0)
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					txs_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_SER_PWREN2 - (uint32_t)VGPIO_SER_BASE));
				if (vcon->gpios[VGPIO_SER_PWDN] > 0)
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					txs_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_SER_PWDN - (uint32_t)VGPIO_SER_BASE));
			}
			if (txs_if->gpio_enable != 0)
				cam_info("txser%d %s auto power set gpio_enable = %u\n",
					txs_if->index, cfg->name, txs_if->gpio_enable);
		}
	}
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	txs_if->gpio_num = 0;
	if ((cfg->gpio_enable != 0U) && ((cfg->gpio_enable & BIT(31)) != 0U)) {
		if (((uint32_t)vcon->attr_valid & VCON_ATTR_V_GPIO_SER) == 0U) {
			cam_err("vcon no valid ser 0x%x gpio attr error\n",
				cfg->gpio_enable);
			return -HBN_STATUS_CAM_VCON_ATTR_ERROR;
		}
		for (i = (int32_t)VGPIO_SER_BASE; i < ((int32_t)VGPIO_SER_BASE + (int32_t)VGPIO_SER_NUM); i++) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			if ((cfg->gpio_enable & BIT(i - (int32_t)VGPIO_SER_BASE)) == 0U)
				continue;
			if (vcon->gpios[i] != 0) {
				txs_if->gpio_pin[txs_if->gpio_num] = vcon->gpios[i];
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				txs_if->gpio_level[txs_if->gpio_num] =
				    ((cfg->gpio_level & BIT(i - (int32_t)VGPIO_SER_BASE)) != 0U) ? 1 : 0;
				txs_if->gpio_num++;
			}
		}
		if (txs_if->gpio_num == 0U) {
			cam_warn("vcon no such ser 0x%x gpio attr\n",
				cfg->gpio_enable);
		}
	}
#endif
	txs_if->txser_name = cfg->name;
	txs_if->bus_timeout = cfg->bus_timeout;
	if (cfg->reset_delay == 0U) {
		cfg->reset_delay = CAM_TXSER_RESET_DELAY_DEFAULT;
		cam_dbg("txser%d %s reset_delay as default %d\n", txs_if->index, cfg->name, cfg->reset_delay);
	}
	txs_if->reset_delay = cfg->reset_delay;
	txs_if->txser_attr = cfg->flags;
	/* default disable diag gpio: ser? */
	diag_gpio_disable = camera_env_get_ulong(CAMENV_DIAG_GPIO_DISABLE, 0U);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	vg_errb = (cfg->bus_select > 1U) ? VGPIO_OTH_3 : VGPIO_SER_ERRB;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	vg_lock = (cfg->bus_select > 1U) ? VGPIO_OTH_2 : VGPIO_SER_LOCK;
	for (i = 0; i < (int32_t)TXS_GPIO_MAX; i++) {
		if (cfg->gpio_mfp[i] < (uint8_t)CAMERA_TXS_MFPMAX)
			txs_if->txser_gpio[i] = (int32_t)cfg->gpio_mfp[i];
		else
			txs_if->txser_gpio[i] = -1;
	}
	/*parse errb/lock gpio*/
	if (txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] == 0)
		txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] = -1;
	else if ((txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] == -1) && (vcon->gpios[vg_errb] > 0))
		txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] = vcon->gpios[vg_errb];
	else
		cam_dbg("txser%d %s errb gpio = %d\n", txs_if->index, txs_if->txser_name, txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX]);
	if ((txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] >= 0) &&
		((diag_gpio_disable & (BIT(CAM_TXS) | BIT(0))) != 0U)) {
		cam_info("txser%d %s errb gpio %d disable\n", txs_if->index, txs_if->txser_name, txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX]);
		txs_if->txser_gpio[TXS_ERRB_GPIOARR_INDEX] = -2;
	}

	if (txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] == 0)
		txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] = -1;
	else if ((txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] == -1) && (vcon->gpios[vg_lock] > 0))
		txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] = vcon->gpios[vg_lock];
	else
		cam_dbg("txser%d %s lock gpio = %d\n", txs_if->index, txs_if->txser_name, txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX]);
	if ((txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] >= 0) &&
		((diag_gpio_disable & (BIT(CAM_TXS) | BIT(0))) != 0U)) {
		cam_info("txser%d %s lock gpio %d disable\n", txs_if->index, txs_if->txser_name, txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX]);
		txs_if->txser_gpio[TXS_LOCK_GPIOARR_INDEX] = -2;
	}

	// TODO: others cfg
	// cfg->txser_param;

	camera_debug_hcall_ro(htxs);
	return ret;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief parse the mipi csi attr by txser_config and txser lib runtime
 *
 * @param[in] htxs: the txser handle struct with mipi_config struct
 * @param[in] txs_if: the desrial_info struct
 * @param[out] mipi_to: the mipi config struct to store
 * @param[out] bypass_to: the mipi bypass struct to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_txser_csi_attr_parse(txser_handle_st *htxs, txser_info_t *txs_if, mipi_config_t *mipi_from_rx,
				mipi_config_t *mipi_to, mipi_bypass_t *bypass_to)
{
	int32_t ret, tindex;
	const char *tname;
	txser_config_t *cfg;

	if ((htxs == NULL) || (txs_if == NULL) || (mipi_to == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	cfg = &htxs->txs_config;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7.01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
	tindex = (int32_t)VIN_ATTR_TO_TXSER_INDEX(&htxs->vin_attr, cfg->bus_select);
	tname = cfg->name;

	/*	Tx Bypass tindex range [0, CAM_CONFIG_TX_MAX - 1]
	*	Des Bypass tindex range [CAM_CONFIG_TX_MAX, CAM_CONFIG_DESERIAL_MAX * 2 + CAM_CONFIG_TX_MAX -1]
	*	Only Tx Bypass need to parse mipi config
	*/
	if (tindex < CAM_CONFIG_TX_MAX && tindex >= 0) {
		ret = camera_vpf_mipi_config_parse_tx(mipi_to, bypass_to, cfg->mipi_cfg, mipi_from_rx, VIN_ATTR_TO_RX_INDEX(&htxs->vin_attr));
		if (ret < 0) {
			cam_err("txser%d %s csi attr parse error %d\n", tindex, tname, ret);
			return ret;
		}
	}

	if (mipi_to->rx_enable != 0)
		cam_dbg("txser%d %s csi attr rx parse: %ulane %uMbps 0x%02x\n",
			tindex, tname, mipi_to->rx_attr.lane, mipi_to->rx_attr.mipiclk,
			mipi_to->rx_attr.datatype);
	if (mipi_to->bypass != NULL)
		cam_dbg("txser%d %s csi attr tx%d parse: %ulane %uMbps 0x%02x\n",
			tindex, tname, mipi_to->bypass->tx_index, mipi_to->bypass->tx_attr.lane,
			mipi_to->bypass->tx_attr.mipiclk, mipi_to->bypass->tx_attr.datatype);
	if ((mipi_to->rx_enable == 0) && (mipi_to->bypass == NULL))
		cam_info("txser%d %s csi not enable\n", tindex, tname);

	return RET_OK;
}

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser power control for legacy
 *
 * @param[in] txs_if: the txser info struct
 * @param[in] work: go to working state at last?
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_txser_power_legacy(txser_info_t *txs_if, int32_t work)
{
	int32_t ret = 0, i;

	camera_debug_call_txsi(txs_if->index);
	for(i = 0; i < (int32_t)txs_if->gpio_num; i++) {
		if(txs_if->gpio_pin[i] >=0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			ret |= camera_gpio_power_ctrl_r((uint32_t)txs_if->gpio_pin[i],
				txs_if->gpio_level[i], txs_if->bus_num, txs_if->txser_addr);
		}
	}
	if (work != 0) {
		camera_sys_msleep(txs_if->reset_delay);
		for(i = 0; i < (int32_t)txs_if->gpio_num; i++) {
			if(txs_if->gpio_pin[i] >=0) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				ret |= camera_gpio_power_ctrl_r((uint32_t)txs_if->gpio_pin[i],
					1 - txs_if->gpio_level[i], txs_if->bus_num, txs_if->txser_addr);
			}
		}
	}
	if(ret < 0) {
		cam_err("txser power legacy error\n");
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}

	camera_debug_call_txso(txs_if->index);
	return ret;
}
#endif

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser module power operation
 *
 * @param[in] txs_if: txser info struct
 * @param[in] on: 1-power on, 0-power off
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t camera_txser_power(txser_info_t *txs_if, int32_t on)
{
	txser_handle_st *htxs = NULL;
	int32_t ret, pwren = 0, pwren_level = 0, pwren2 = 0, pwren2_level = 0, v, is_sec;

	ret = camera_run_txs_get((int32_t)txs_if->index, NULL, &htxs, NULL);
	if ((ret < 0) || (htxs == NULL))
		return ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	camera_debug_call_txsi(txs_if->index);

	is_sec = (htxs->txs_config.bus_select > 1U) ? 1 : 0;
	ret = camera_vpf_vin_get_gpio(&htxs->vin_attr, txs_if->gpio_enable, txs_if->gpio_levels,
			((is_sec != 0) ? VGPIO_OTH_0: VGPIO_SER_PWREN), &pwren, &pwren_level);
	if (ret < 0) {
		cam_err("power get PWREN gpio error %d\n", ret);
		return ret;
	}
	if (is_sec == 0) {
		ret = camera_vpf_vin_get_gpio(&htxs->vin_attr, txs_if->gpio_enable, txs_if->gpio_levels,
			VGPIO_SER_PWREN2, &pwren2, &pwren2_level);
		if (ret < 0) {
			cam_err("power get PWREN2 gpio error %d\n", ret);
			return ret;
		}
	}
	if ((pwren == 0) && (pwren2 == 0))
		return RET_OK;

	if (pwren > 0) {
		v = (on != 0) ? (1 - pwren_level) : pwren_level;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = camera_gpio_power_ctrl_r((uint32_t)pwren, v, txs_if->bus_num, txs_if->txser_addr);
		if (ret < 0) {
			cam_err("txser%d %s power %s PWREN gpio%d=%d error %d\n",
				txs_if->index, txs_if->txser_name, (on!= 0) ? "on" : "off",
				pwren, v, ret);
		}
		cam_info("txser%d %s power %s PWREN gpio%d=%d\n",
			 txs_if->index, txs_if->txser_name, (on!= 0) ? "on" : "off",
			 pwren, v);
	}
	if (pwren2 > 0) {
		v = (on!= 0) ? (1 - pwren2_level) : pwren2_level;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = camera_gpio_power_ctrl_r((uint32_t)pwren2, v, txs_if->bus_num, txs_if->txser_addr);
		if (ret < 0) {
			cam_err("txser%d %s power %s PWREN2 gpio%d=%d error %d\n",
				txs_if->index, txs_if->txser_name, (on!= 0) ? "on" : "off",
				pwren2, v, ret);
		}
		cam_info("txser%d %s power %s PWREN2 gpio%d=%d\n",
			 txs_if->index, txs_if->txser_name, (on!= 0) ? "on" : "off",
			 pwren2, v);
	}
	if (on != 0)
		camera_sys_msleep(txs_if->reset_delay * 5U);

	camera_debug_call_txso(txs_if->index);
	return ret;
}

/**
 * @NO{S10E02C06}
 * @ASIL{B}
 * @brief txser module reset operation
 *
 * @param[in] txs_if: txser info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_txser_reset(txser_info_t *txs_if)
{
	txser_handle_st *htxs = NULL;
	int32_t ret, pwdn = 0, level = 0, is_sec;

	ret = camera_run_txs_get((int32_t)txs_if->index, NULL, &htxs, NULL);
	if ((ret < 0) || (htxs == NULL))
		return ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	camera_debug_call_txsi(txs_if->index);

	is_sec = ((int32_t)htxs->txs_config.bus_select > 1) ? 1 : 0;
	ret = camera_vpf_vin_get_gpio(&htxs->vin_attr, txs_if->gpio_enable, txs_if->gpio_levels,
		((is_sec != 0) ? VGPIO_OTH_1: VGPIO_SER_PWDN), &pwdn, &level);
	if (ret < 0) {
		cam_err("reset get PWDN gpio error %d\n", ret);
		return ret;
	}
	if (pwdn == 0)
		return RET_OK;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = camera_gpio_power_ctrl_r((uint32_t)pwdn, level, txs_if->bus_num, txs_if->txser_addr);
	if (ret < 0) {
		cam_err("txser%d %s reset_ PWDN gpio%d=%d error %d\n",
			txs_if->index, txs_if->txser_name, pwdn, level, ret);
		return ret;
	}
	camera_sys_msleep(txs_if->reset_delay);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = camera_gpio_power_ctrl_r((uint32_t)pwdn, 1 - level, txs_if->bus_num, txs_if->txser_addr);
	if (ret < 0) {
		cam_err("txser%d %s reset- PWDN gpio%d=%d error %d\n",
			txs_if->index, txs_if->txser_name, pwdn, 1 - level, ret);
		return ret;
	}
	camera_sys_msleep(txs_if->reset_delay);

	camera_debug_call_txso(txs_if->index);
	return ret;
}

/**
 * @NO{S10E02C06I}
 * @ASIL{B}
 * @brief txser module init operation
 *
 * @param[in] txs_if: txser info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t camera_txser_init(txser_info_t *txs_if)
{
	int32_t ret;
	int32_t gpio_done = 0;
	int32_t tindex;
	char *tname;
	txser_module_t *m;

	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_txsi(txs_if->index);
	tindex = (int32_t)txs_if->index;
	tname = txs_if->txser_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	m = TXSER_MODULE_T(txs_if->txser_ops);
	if (m->init == NULL) {
		cam_err("txser%d %s module init call invalid error\n",
			tindex, tname);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	/* i2c init */
	ret = camera_i2c_init(txs_if->bus_num);
	if (ret < 0) {
		cam_err("txser%d %s i2c%d init error %d\n",
			tindex, tname, txs_if->bus_num, ret);
		return ret;
	}
	ret = camera_i2c_timeout_set(txs_if->bus_num, txs_if->bus_timeout);
	if (ret < 0) {
		cam_err("txser%d %s i2c%d set timeout %dms error %d\n",
			tindex, tname, txs_if->bus_num, txs_if->bus_timeout, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init_i2cdeinit;
	}

	cam_dbg("txser%d %s init doing\n", tindex, tname);
	/* self gpio init */
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	if (txs_if->gpio_num > 0U) {
		ret = camera_txser_power_legacy(txs_if, 1);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_i2cdeinit;
		gpio_done = 1;
	}
#endif
	if (gpio_done == 0) {
		ret = camera_txser_power(txs_if, 1);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_i2cdeinit;
		ret = camera_txser_reset(txs_if);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_poweroff;
	}

	/* do init */
	ret = m->init(txs_if);
	if (ret < 0) {
		cam_err("txser%d %s init error %d\n",
			tindex, tname, ret);
		ret = -HBN_STATUS_CAM_TXSER_OP_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init_poweroff;
	}

	/* do diag_init if need */
	if (((camera_g_cfg()->diag_disable & CAMERA_DIAG_DISABLE_TXSER) == 0U) &&
		(m->diag_nodes_init != NULL)) {
		ret = m->diag_nodes_init(txs_if);
		if (ret < 0) {
			cam_err("txser%d %s diag init error %d\n",
				tindex, tname, ret);
			ret = -HBN_STATUS_CAM_TXSER_OP_ERROR;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_deinit;
		}
	}

	cam_info("txser%d %s init done\n", tindex, tname);

	camera_debug_call_txso(txs_if->index);
	return ret;

err_init_deinit:
	if (m->deinit != NULL)
		m->deinit(txs_if);
err_init_poweroff:
	if (camera_gpio_power_auto_check(0) != 0) {
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
		if (gpio_done == 1)
			camera_txser_power_legacy(txs_if, 0);
#endif
		if (gpio_done == 0)
			camera_txser_power(txs_if, 0);
	}
err_init_i2cdeinit:
	camera_i2c_deinit(txs_if->bus_num);

	return ret;
}

/**
 * @NO{S10E02C06I}
 * @ASIL{B}
 * @brief txser module deinit operation
 *
 * @param[in] txs_if: txser info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_txser_deinit(txser_info_t *txs_if)
{
	int32_t ret = 0;
	int32_t gpio_done = 0;
	int32_t dindex;
	char *dname;
	txser_module_t *m;

	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_txsi(txs_if->index);
	dindex = (int32_t)txs_if->index;
	dname = txs_if->txser_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	m = TXSER_MODULE_T(txs_if->txser_ops);

	cam_dbg("txser%d %s deinit doing\n", dindex, dname);

	/* do deinit */
	if (m->deinit != NULL)
		m->deinit(txs_if);

	if (camera_gpio_power_auto_check(0) != 0) {
		/* self gpio deinit */
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
		if (txs_if->gpio_num > 0U) {
			camera_txser_power_legacy(txs_if, 0);
			gpio_done = 1;
		}
#endif
		if (gpio_done == 0)
			camera_txser_power(txs_if, 0);
	}

	/* i2c deinit */
	camera_i2c_deinit(txs_if->bus_num);

	/* deinit done */
	cam_info("txser%d %s deinit done\n", dindex, dname);

	camera_debug_call_txso(txs_if->index);
	return ret;
}

/**
 * @NO{S10E02C06I}
 * @ASIL{B}
 * @brief txser module get name and version string
 *
 * @param[in] txs_if: txser info struct
 * @param[in] name: name string to store
 * @param[in] version: versiong string to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_txser_get_version(txser_info_t *txs_if, char *name, char *version)
{
	int32_t ret = RET_OK;
	txser_handle_st *htxs = NULL;
	const char *ver;

	if (txs_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (name != NULL) {
		ret = camera_run_txs_get((int32_t)txs_if->index, NULL, &htxs, NULL);
		if ((ret == 0) && (htxs != NULL)) {
			strncpy(name, htxs->txser_lib.so_name, CAMERA_MODULE_NAME_LEN);
		} else {
			ret = -HBN_STATUS_CAM_NOT_INITIALIZED;
		}
	}
	if (version != NULL) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		ver = CAMERA_MODULE_GET_VERSION(TXSER_MODULE_M(txs_if));
		if (ver != NULL)
			strncpy(version, ver, CAMERA_VERSON_LEN_MAX);
		else
			ret = -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	return ret;
}

