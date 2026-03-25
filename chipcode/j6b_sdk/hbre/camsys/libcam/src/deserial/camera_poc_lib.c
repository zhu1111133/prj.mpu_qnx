//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_poc_lib.c
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#define pr_mod	"poc_lib"

#include <stdlib.h>
#include <string.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_env.h"
#include "camera_gpio.h"
#include "camera_sys.h"

#include "cam_runtime.h"
#include "cam_poc_lib.h"
#include "cam_debug.h"
#include "cam_vpf.h"

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief check the poc ko_version valid by lib module
 *
 * @param[in] module: the module struct of poc lib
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
static int32_t camera_poc_ko_version_check(const camera_module_t *module_ptr)
{
	int32_t ret = 0;
	const char *so_ver;
	camera_ko_version_t *ko_ver;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	if (!CAMERA_MODULE_CHECK_VALID(module_ptr))
		return RET_OK;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	ko_ver = CAMERA_MODULE_GET_KO_VERSION(module_ptr);
	if (ko_ver == NULL)
		return RET_OK;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	so_ver = CAMERA_MODULE_GET_VERSION(module_ptr);
	if (so_ver == NULL)
		so_ver = "unknown";
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		/* ko(of lib) version is valid? */
		if ((ko_ver->major == 0U) && (ko_ver->minor == 0U)) {
			cam_dbg("poc %s v%s ko_ver skip check\n", module_ptr->name, so_ver);
			return RET_OK;
		}
		/* ko(of lib) version show only here */
		cam_dbg("poc %s v%s ko v%u.%u\n", module_ptr->name, so_ver,
			ko_ver->major, ko_ver->minor);
	}

	return ret;
}


/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc config addr check is valid?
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
static int32_t camera_poc_config_addr_check(char *so_name, const char *name, int32_t addr)
{
	if (!CAM_CONFIG_CHECK_RANGE(addr, CAM_POC_CHECK_ADDR_MIN, CAM_POC_CHECK_ADDR_MAX) &&
		(addr != CAM_POC_CHECK_ADDR_EXCEPT)) {
		cam_err("poc %s check config %s 0x%x not in range [0x%x, 0x%x]/0x%x error\n",
			so_name, name, addr, CAM_POC_CHECK_ADDR_MIN, CAM_POC_CHECK_ADDR_MAX,
			CAM_POC_CHECK_ADDR_EXCEPT);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc config value range check is valid?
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
static int32_t camera_poc_config_range_check(char *so_name, const char *name, int32_t value, int32_t min, int32_t max)
{
	if (!CAM_CONFIG_CHECK_RANGE(value, min, max)) {
		cam_err("poc %s check config %s 0x%x not in range [0x%x, 0x%x] error\n",
			so_name, name,  value, min, max);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc config value mask range check is valid?
 *
 * @param[in] so_name: so name for error info show
 * @param[in] name: config name for error info show
 * @param[in] val: config value to check
 * @param[in] mask: config value mask to check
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
static int32_t camera_poc_config_mask_range_check(char *so_name, const char *name, int32_t value,
						int32_t mask, int32_t min, int32_t max)
{
	if (((uint32_t)value & ~((uint32_t)mask)) != 0U) {
		cam_err("poc %s check config %s 0x%x not in mask 0x%x error\n",
			so_name, name,  value, mask);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	if (!CAM_CONFIG_CHECK_RANGE(value, min, max)) {
		cam_err("poc %s check config %s 0x%x not in range [0x%x, 0x%x] error\n",
			so_name, name,  value, min, max);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc module check poc_config if valid?
 *
 * @param[in] lib: the poc module lib struct to used
 * @param[in] poc_config: the poc config stuct to check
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_poc_config_check(camera_module_lib_t *lib, poc_config_t *poc_config)
{
	int32_t ret = RET_OK;
	int32_t cfg_error = 0, ver_error = 0;
	const char *pname;

	if ((lib == NULL) || (poc_config == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	pname = (poc_config->name[0] != '\0') ? poc_config->name : CAM_POC_INSIDE_NAME;

	/* no check? */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_CONFIG_NOCHECK, FALSE) == TRUE)
		return RET_OK;
	cam_dbg("poc %s config check\n", pname);

	cfg_error += camera_poc_config_addr_check(lib->so_name, "addr", (int32_t)poc_config->addr);
	cfg_error += camera_poc_config_range_check(lib->so_name, "power_delay", (int32_t)poc_config->power_delay,
				CAM_POC_POWER_DELAY_MIN, CAM_POC_POWER_DELAY_MAX);
	cfg_error += camera_poc_config_mask_range_check(lib->so_name, "poc_map", (int32_t)poc_config->poc_map,
				CAM_POC_MAP_MASK_VAL, CAM_POC_MAP_MASK_MIN, CAM_POC_MAP_MASK_MAX);
	ver_error += camera_poc_ko_version_check(lib->module);

	if ((cfg_error + ver_error) != 0) {
		ret = (cfg_error != 0) ? (-HBN_STATUS_CAM_ILLEGAL_ATTR) : (-HBN_STATUS_CAM_MOD_VERSION_ERROR);
		cam_err("poc %s check%s%s error %d\n", pname,
			(cfg_error != 0) ? " confing" : "",
			(ver_error != 0) ? " version" : "", ret);
	}

	return ret;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief bind poc_if ops by deserial handle
 *
 * @param[in] hdes: the deserial handle struct
 * @param[out] poc_if: the poc_info struct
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
int32_t camera_poc_ops_bind(deserial_handle_st *hdes, poc_info_t *poc_if)
{
	camera_module_lib_t *lib;

	if ((hdes == NULL) || (poc_if == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hdes);
	cam_dbg("poc %s ops bind\n", hdes->poc_config.name);

	lib = &hdes->poc_lib;

	poc_if->poc_ops = lib->body;
	poc_if->poc_fd = lib->so_fd;

	camera_debug_hcall_ro(hdes);
	return RET_OK;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief parse poc_if by poc_config and vin_attr of deserial handle
 *
 * @param[in] hdes: the deserial handle struct
 * @param[out] poc_if: the poc_info struct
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
int32_t camera_poc_config_parse(deserial_handle_st *hdes, poc_info_t *poc_if)
{
	poc_config_t *cfg;
	camera_vin_attr_t *vin;
	vcon_attr_t *vcon;
	int32_t i;

	if ((hdes == NULL) || (poc_if == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_hcall_ri(hdes);

	cfg = &hdes->poc_config;
	vin = &hdes->vin_attr;
	vcon = &vin->vcon_attr;
	cam_dbg("poc %s 0x%02x config parse\n", cfg->name, cfg->addr);

	poc_if->index = (uint32_t)VIN_ATTR_TO_DESERIAL_INDEX(vin);
	poc_if->bus_type = I2C_BUS;
	if ((cfg->bus_select == 0U) && (((uint32_t)vcon->attr_valid & VCON_ATTR_V_BUS_MAIN) != 0U)) {
		poc_if->bus_num = (uint32_t)vcon->bus_main;
	} else if ((cfg->bus_select != 0U) &&
			(((uint32_t)vcon->attr_valid & VCON_ATTR_V_BUS_SEC) != 0U)) {
			poc_if->bus_num = (uint32_t)vcon->bus_second;
	} else {
		cam_err("vcon no valid %s bus attr error\n",
			(cfg->bus_select != 0U) ? "second" : "main");
		return -HBN_STATUS_CAM_VCON_ATTR_ERROR;
	}
	poc_if->poc_addr = cfg->addr;
	poc_if->gpio_enable = cfg->gpio_enable;
	poc_if->gpio_levels = cfg->gpio_level;
	if (poc_if->gpio_enable == 0U) {
		if ((camera_gpio_power_auto_check(1) != 0) &&
			(((uint32_t)vcon->attr_valid & VCON_ATTR_V_GPIO_POC) != 0U)) {
			if (vcon->gpios[VGPIO_POC_PWREN] > 0)
				poc_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_POC_PWREN - (uint32_t)VGPIO_POC_BASE));
			if (vcon->gpios[VGPIO_POC_EN] > 0)
				poc_if->gpio_enable |= (0x1U << ((uint32_t)VGPIO_POC_EN - (uint32_t)VGPIO_POC_BASE));
			if (poc_if->gpio_enable != 0U)
				cam_dbg("poc %s auto power set gpio_enable = %u\n",
					cfg->name, poc_if->gpio_enable);
		}
	}
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	poc_if->gpio_num = 0;
	if ((cfg->gpio_enable != 0U) && ((cfg->gpio_enable & BIT(31)) != 0U)) {
		if (((uint32_t)vcon->attr_valid & VCON_ATTR_V_GPIO_POC) == 0U) {
			cam_err("vcon no valid poc 0x%x gpio attr error\n",
				cfg->gpio_enable);
			return -HBN_STATUS_CAM_VCON_ATTR_ERROR;
		}
		for (i = (int32_t)VGPIO_POC_BASE; i < (int32_t)VGPIO_POC_NUM; i++) {
			if ((cfg->gpio_enable & BIT((uint32_t)i - (uint32_t)VGPIO_POC_BASE)) == 0U)
				continue;
			if (vcon->gpios[i] != 0) {
				poc_if->gpio_pin[poc_if->gpio_num] = vcon->gpios[i];
				poc_if->gpio_level[poc_if->gpio_num] =
				    (cfg->gpio_level & BIT((uint32_t)i - (uint32_t)VGPIO_POC_BASE)) != 0U ? 1 : 0;
				poc_if->gpio_num++;
			}
		}
		if (poc_if->gpio_num == 0U) {
			cam_warn("vcon no such poc 0x%x gpio attr\n",
				cfg->gpio_enable);
		}
	}
#endif
	poc_if->poc_name = cfg->name;
	poc_if->power_delay = cfg->power_delay;
	if (cfg->poc_map == 0U) {
		cfg->poc_map = CAM_POC_MAP_DEFAULT;
		cam_dbg("poc %s poc_map as default 0x%x\n", cfg->name, cfg->poc_map);
	}
	poc_if->poc_mode = cfg->poc_mode;

	camera_debug_hcall_ro(hdes);
	return RET_OK;
}

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc power control for legacy
 *
 * @param[in] poc_if: the poc info struct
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
static int32_t camera_poc_power_legacy(poc_info_t *poc_if, int32_t work)
{
	int32_t ret = 0, i;

	camera_debug_call_desi(poc_if->index);
	for(i = 0; (uint32_t)i < poc_if->gpio_num; i++) {
		if(poc_if->gpio_pin[i] >=0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret |= camera_gpio_power_ctrl_r((uint32_t)poc_if->gpio_pin[i],
				poc_if->gpio_level[i], (uint8_t)poc_if->bus_num, (uint8_t)poc_if->poc_addr);
		}
	}
	if (work != 0) {
		camera_sys_msleep(poc_if->power_delay);
		for(i = 0; (uint32_t)i < poc_if->gpio_num; i++) {
			if(poc_if->gpio_pin[i] >=0) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				ret |= camera_gpio_power_ctrl_r((uint32_t)poc_if->gpio_pin[i],
					1 - poc_if->gpio_level[i], (uint8_t)poc_if->bus_num, (uint8_t)poc_if->poc_addr);
			}
		}
	}
	if(ret < 0) {
		cam_err("poc power legacy error\n");
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;
	}
	camera_debug_call_deso(poc_if->index);
	return ret;
}
#endif

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief poc module power operation
 *
 * @param[in] poc_if: poc info struct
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
static int32_t camera_poc_power(poc_info_t *poc_if, int32_t on)
{
	deserial_handle_st *hdes = NULL;
	int32_t ret, pwren = 0, pwren_level = 0, en = 0, en_level = 0, v;

	ret = camera_run_des_get((int32_t)poc_if->index, NULL, &hdes, NULL, NULL);
	if ((ret < 0) || (hdes == NULL))
		return ret;

	ret = camera_vpf_vin_get_gpio(&hdes->vin_attr, (int32_t)poc_if->gpio_enable, (int32_t)poc_if->gpio_levels, VGPIO_POC_PWREN, &pwren, &pwren_level);
	if (ret < 0) {
		cam_err("power get PWREN gpio error %d\n", ret);
		return ret;
	}
	ret = camera_vpf_vin_get_gpio(&hdes->vin_attr, (int32_t)poc_if->gpio_enable, (int32_t)poc_if->gpio_levels, VGPIO_POC_EN, &en, &en_level);
	if (ret < 0) {
		cam_err("power get EN gpio error %d\n", ret);
		return ret;
	}
	if ((pwren == 0) && (en == 0))
		return RET_OK;
	camera_debug_call_desi(poc_if->index);

	if (pwren > 0) {
		v = (on != 0) ? (1 - pwren_level) : pwren_level;
		ret = camera_gpio_power_ctrl_r((uint32_t)pwren, v, (uint8_t)poc_if->bus_num, (uint8_t)poc_if->poc_addr);
		if (ret < 0) {
			cam_err("poc%d %s power %s PWREN gpio%d=%d error %d\n",
				poc_if->index, poc_if->poc_name, (on != 0) ? "on" : "off",
				pwren, v, ret);
			return ret;
		}
		cam_info("poc%d %s power %s PWREN gpio%d=%d\n",
			 poc_if->index, poc_if->poc_name, (on != 0) ? "on" : "off",
			 pwren, v);
	}
	if (en > 0) {
		v = (on != 0) ? (1 - en_level) : en_level;
		ret = camera_gpio_power_ctrl_r((uint32_t)en, v, (uint8_t)poc_if->bus_num, (uint8_t)poc_if->poc_addr);
		if (ret < 0) {
			cam_err("poc%d %s power %s EN gpio%d=%d error %d\n",
				poc_if->index, poc_if->poc_name, (on != 0) ? "on" : "off",
				en, v, ret);
			return ret;
		}
		cam_info("poc%d %s power %s EN gpio%d=%d\n",
			 poc_if->index, poc_if->poc_name, (on != 0) ? "on" : "off",
			 en, v);
	}
	if (on != 0)
		camera_sys_msleep(poc_if->power_delay);

	camera_debug_call_deso(poc_if->index);
	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module init common operation
 *
 * @param[in] poc_if: poc info struct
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
int32_t camera_poc_common_init(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;
	int32_t gpio_done = 0;

	if (poc_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	/* self gpio init */
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	if (poc_if->gpio_num > 0U) {
		ret = camera_poc_power_legacy(poc_if, 1);
		if (ret < 0)
			return ret;
		gpio_done = 1;
	}
#endif
	if (gpio_done == 0) {
		ret = camera_poc_power(poc_if, 1);
		if (ret < 0)
			return ret;
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module deinit common operation
 *
 * @param[in] poc_if: poc info struct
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
int32_t camera_poc_common_deinit(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;

	if (poc_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (camera_gpio_power_auto_check(0) != 0) {
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
		if (poc_if->gpio_num > 0U)
			ret = camera_poc_power_legacy(poc_if, 0);
		else
#endif
			ret = camera_poc_power(poc_if, 0);
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module init operation
 *
 * @param[in] poc_if: poc info struct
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
int32_t camera_poc_init(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;
	int32_t op_do = 0;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_desi(poc_if->index);
	pindex = (int32_t)poc_if->index;
	pname = poc_if->poc_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	m = POC_MODULE_T(poc_if->poc_ops);

	cam_dbg("poc%d %s init doing\n", pindex, pname);

	ret = camera_poc_common_init(poc_if);
	if (ret < 0) {
		cam_err("poc%d %s common init failed %d\n", pindex, pname, ret);
		return ret;
	}

	if (m->init != NULL) {
		ret = m->init(poc_if);
		if (ret < 0) {
			cam_err("poc%d %s init error %d\n",
				pindex, pname, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_poweroff;
		}
		op_do = 1;
	}

	/* do diag_init if need */
	if (((camera_g_cfg()->diag_disable & CAMERA_DIAG_DISABLE_SENSOR) == 0U) &&
		(m->diag_nodes_init != NULL)) {
		ret = m->diag_nodes_init(poc_if);
		if (ret < 0) {
			cam_err("poc%d %s diag init error %d\n",
				pindex, pname, ret);
			ret = -HBN_STATUS_CAM_POC_OP_ERROR;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_deinit;
		}
		op_do = 1;
	}

	if (op_do == 0)
		cam_dbg("poc %d %s module init call ignore\n",
			pindex, pname);
	else
		cam_info("poc%d %s init done\n", pindex, pname);

	camera_debug_call_deso(poc_if->index);
	return ret;

err_init_deinit:
	if ((op_do != 0) && (m->deinit != NULL))
		m->deinit(poc_if);
err_init_poweroff:
	camera_poc_common_deinit(poc_if);
	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module deinit operation
 *
 * @param[in] poc_if: poc info struct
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
int32_t camera_poc_deinit(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;
	int32_t op_do = 0;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_desi(poc_if->index);
	pindex = (int32_t)poc_if->index;
	pname = poc_if->poc_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	m = POC_MODULE_T(poc_if->poc_ops);

	cam_dbg("poc%d %s deinit doing\n", pindex, pname);
	if (m->deinit != NULL) {
		m->deinit(poc_if);
		op_do = 1;
	}
	camera_poc_common_deinit(poc_if);

	if (op_do == 0)
		cam_dbg("poc %d %s module deinit call ignore\n",
		pindex, pname);
	else
		cam_info("poc%d %s deinit done\n", pindex, pname);

	camera_debug_call_deso(poc_if->index);
	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module power on one link
 *
 * @param[in] poc_if: poc info struct
 * @param[in] link: link index to power on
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
 //coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
int32_t camera_poc_on(poc_info_t *poc_if, int32_t link)
{
	int32_t ret, good = 0, port;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_desi(poc_if->index);
	pindex = (int32_t)poc_if->index;
	pname = poc_if->poc_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	m = POC_MODULE_T(poc_if->poc_ops);

	if (m->power_on == NULL) {
		cam_err("poc%d %s no valid power_on call error\n",
			pindex, pname);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	ret = camera_run_des_get(pindex, &good, NULL, NULL, NULL);
	if ((ret < 0) || (good == 0)) {
		cam_err("poc%d %s not good for power on error %d\n",
			pindex, pname, ret);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	port = POC_LINK_TO_PORT(poc_if->poc_map, (uint32_t)link);
	ret = m->power_on(poc_if, port);
	if (ret < 0) {
		cam_err("poc%d %s power on error %d\n",
			pindex, pname, ret);
		ret = -HBN_STATUS_CAM_POC_OP_ERROR;
	}

	camera_debug_call_deso(poc_if->index);
	return ret;

}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module power off one link
 *
 * @param[in] poc_if: poc info struct
 * @param[in] link: link index to power off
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
 //coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
int32_t camera_poc_off(poc_info_t *poc_if, int32_t link)
{
	int32_t ret, good = 0, port;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	camera_debug_call_desi(poc_if->index);
	pindex = (int32_t)poc_if->index;
	pname = poc_if->poc_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	m = POC_MODULE_T(poc_if->poc_ops);

	if (m->power_off == NULL) {
		cam_err("poc%d %s no valid power_off call error\n",
			pindex, pname);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	ret = camera_run_des_get(pindex, &good, NULL, NULL, NULL);
	if ((ret < 0) || (good == 0)) {
		cam_err("poc%d %s not good for power off error %d\n",
			pindex, pname, ret);
		return -HBN_STATUS_CAM_NOT_INITIALIZED;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	port = POC_LINK_TO_PORT(poc_if->poc_map, (uint32_t)link);
	ret = m->power_off(poc_if, port);
	if (ret < 0) {
		cam_err("poc%d %s power off error %d\n",
			pindex, pname, ret);
		ret = -HBN_STATUS_CAM_POC_OP_ERROR;
	}

	camera_debug_call_deso(poc_if->index);
	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief poc module get name and version string
 *
 * @param[in] poc_if: poc info struct
 * @param[out] name: name string to store
 * @param[out] version: version string to store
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_poc_get_version(poc_info_t *poc_if, char *name, char *version)
{
	int32_t ret = RET_OK;
	deserial_handle_st *hdes = NULL;
	const char *ver;


	if (poc_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (name != NULL) {
		ret = camera_run_des_get((int32_t)poc_if->index, NULL, &hdes, NULL, NULL);
		if ((ret == 0) && (hdes != NULL)) {
			strncpy(name, hdes->poc_lib.so_name, CAMERA_MODULE_NAME_LEN);
		} else {
			ret = -HBN_STATUS_CAM_NOT_INITIALIZED;
		}
	}
	if (version != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		ver = CAMERA_MODULE_GET_VERSION(POC_MODULE_M(poc_if));
		if (ver != NULL)
			strncpy(version, ver, CAMERA_VERSON_LEN_MAX);
		else
			ret = -HBN_STATUS_CAM_NOT_SUPPORT;
	}


	return ret;
}

