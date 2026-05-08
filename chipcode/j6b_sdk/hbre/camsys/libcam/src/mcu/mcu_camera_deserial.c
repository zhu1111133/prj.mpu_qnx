//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdint.h>
#include "camera_log.h"
#include "hb_camera_error.h"

#include "mcu_camera_deserial.h"
#include "mcu_camera_list.h"

int32_t camera_deserial_dev_pre_result(int32_t deserial_index, int32_t type, int32_t result)
{
	return 0;
}

int32_t camera_deserial_dev_pre_req(int32_t deserial_index, int32_t type, int32_t timeout)
{
	return 0;
}

static int32_t camera_poc_ops_bind(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;

	if (poc_if == NULL)
		return -RET_ERROR;
	ret = camera_poc_get_ops(poc_if->poc_name, &poc_if->poc_ops);
	return ret;
}
static int32_t camera_poc_init(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL)) {
 		cam_err("camera_poc_init failed\n");
		return -RET_ERROR;
	}
	pindex = poc_if->index;
	pname = poc_if->poc_name;
	m = POC_MODULE_T(poc_if->poc_ops);
	if (m->init != NULL) {
		ret = m->init(poc_if);
		if (ret < 0) {
			cam_err("poc%d %s init error %d\n",
				pindex, pname, ret);
			return ret;
		}
	}

	return ret;
}

static int32_t camera_poc_deinit(poc_info_t *poc_if)
{
	int32_t ret = RET_OK;
	int32_t pindex;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL)) {
 		cam_err("camera_poc_deinit failed\n");
		return -RET_ERROR;
	}
	pindex = poc_if->index;
	pname = poc_if->poc_name;
	m = POC_MODULE_T(poc_if->poc_ops);
	cam_dbg("poc%d %s deinit doing\n", pindex, pname);
	if (m->deinit != NULL) {
		m->deinit(poc_if);
	}
	return ret;
}

static int32_t camera_poc_on(poc_info_t *poc_if, int32_t link)
{
	int32_t ret = RET_OK;
	int32_t pindex, port;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL)) {
 		cam_err("camera_poc_on failed\n");
		return -RET_ERROR;
	}
	pindex = poc_if->index;
	pname = poc_if->poc_name;
	m = POC_MODULE_T(poc_if->poc_ops);
	port = POC_LINK_TO_PORT(poc_if->poc_map, link);
	cam_dbg("poc%d %s on doing\n", pindex, pname);
	if (m->power_on != NULL) {
		ret = m->power_on(poc_if, port);
	}
	return ret;
}

static int32_t camera_poc_off(poc_info_t *poc_if, int32_t link)
{
	int32_t ret = RET_OK;
	int32_t pindex, port;
	char *pname;
	poc_module_t *m;

	if ((poc_if == NULL) || (poc_if->poc_ops == NULL)) {
		cam_err("camera_poc_on failed\n");
		return -RET_ERROR;
	}
	pindex = poc_if->index;
	pname = poc_if->poc_name;
	m = POC_MODULE_T(poc_if->poc_ops);
	port = POC_LINK_TO_PORT(poc_if->poc_map, link);
	cam_dbg("poc%d %s on doing\n", pindex, pname);
	if (m->power_off != NULL) {
		ret = m->power_off(poc_if, port);
	}
	return ret;
}

uint32_t camera_deserial_port_mask(deserial_info_t *des_if, int32_t link_mask)
{
	int32_t i;
	uint32_t mask = 0U, port_bit;

	for (i = 0; i < DES_LINK_NUM_MAX; i++) {
		if ((link_mask & (0x1 << i)) != 0) {
			port_bit = camera_sensor_port_mask(des_if->sensor_info[i]);
#ifdef CAM_DIAG
			/* set dummy link bit if sen_if invalid but port_desp valid */
			if ((port_bit == 0U ) && (des_if->port_desp[i] != NULL))
				port_bit = BIT(DIAG_SNR_PORT_BIT_DUMMY_LINK + i);
#endif
			mask |= port_bit;
		}
	}
	return mask;
}

int32_t camera_deserial_ops_bind(deserial_info_t *des_if, poc_info_t *poc_if)
{
	int32_t ret = RET_OK;

	if ((poc_if == NULL) || (des_if == NULL))
		cam_err("deserial bind fail\n");
		return -RET_ERROR;
	/* poc and deserial ops bind */
	if (poc_if != NULL) {
		/* bind poc_info for poc lib call */
		ret = camera_poc_ops_bind(poc_if);
		if (ret < 0) {
			return ret;
		}
	}
	des_if->poc_info = poc_if;
	return ret;
}

int32_t camera_deserial_config_parse(deserial_config_t *cfg, vcon_attr_t *vcon, deserial_info_t *des_if)
{
	int32_t ret = RET_OK;
	camera_vin_attr_t *vin;
	poc_info_t *poc_if;
	int32_t i;
	const uint32_t link_map_array[] = CAM_DESERIAL_LINK_MAP_ARRAY_DEFAULT;
	uint32_t link_mask = 0U;

	if ((cfg == NULL) || (vcon == NULL) || (des_if == NULL))
		return -RET_ERROR;

	des_if->index = vcon->rx_phy_index;
	des_if->bus_type = I2C_BUS;
	if ((cfg->bus_select == 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_MAIN) != 0)) {
		des_if->bus_num = vcon->bus_main;
	} else if ((cfg->bus_select != 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_SEC) != 0)) {
		des_if->bus_num = vcon->bus_second;
	} else {
		cam_err("vcon no valid %s bus attr error\n",
			(cfg->bus_select) ? "second" : "main");
		return -RET_ERROR;
	}

	des_if->deserial_addr = cfg->addr;
	des_if->power_mode = 0;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	des_if->physical_entry = 0;
	des_if->mfp_index = 0;
#endif
	des_if->lane_mode = cfg->lane_mode;
	des_if->lane_speed = cfg->lane_speed;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	des_if->gpio_num = 0;
	if ((cfg->gpio_enable != 0U) && ((cfg->gpio_enable & BIT(31)) != 0U)) {
		if ((vcon->attr_valid & VCON_ATTR_V_GPIO_DES) == 0) {
			cam_err("vcon no valid des 0x%x gpio attr error\n",
				cfg->gpio_enable);
			return -RET_ERROR;
		}
		for (i = VGPIO_DES_BASE; i < (VGPIO_DES_BASE + VGPIO_DES_NUM); i++) {
			if ((cfg->gpio_enable & BIT(i - VGPIO_DES_BASE)) == 0U)
				continue;
			if (vcon->gpios[i] != 0) {
				des_if->gpio_pin[des_if->gpio_num] = vcon->gpios[i];
				des_if->gpio_level[des_if->gpio_num] =
				    (cfg->gpio_level & BIT(i - VGPIO_DES_BASE)) ? 1 : 0;
				des_if->gpio_num++;
			}
		}
		if (des_if->gpio_num == 0) {
			cam_warn("vcon no such des 0x%x gpio attr\n",
				cfg->gpio_enable);
		}
	}
#endif
	des_if->deserial_name = cfg->name;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	des_if->deserial_config_path = NULL;
#endif
	des_if->deserial_fd = NULL;
	ret = camera_deserial_get_ops(des_if->deserial_name, &des_if->deserial_ops);
	if (ret < 0) {
		cam_err("get deserial %s ops fail\n", des_if->deserial_name);
	}
	des_if->bus_timeout = cfg->bus_timeout;
	for (i = 0; i < DES_LINK_NUM_MAX; i++) {
		des_if->port_desp[i] = NULL;
	}
	if (cfg->link_map == 0U) {
		cfg->link_map = link_map_array[link_mask];
		cam_dbg("deserial %s link_map 0x%x as default 0x%x\n",
			cfg->name, link_mask, cfg->link_map);
	}
	for (i = 0; i < DES_CSI_NUM_MAX; i++) {
		des_if->deserial_csi[i] = DES_LINK_MAP_CSI(cfg->link_map, i);
	}
	if (cfg->reset_delay == 0U) {
		cfg->reset_delay = CAM_DESERIAL_RESET_DELAY_DEFAULT;
		cam_dbg("deserial %s reset_delay as default %d\n", cfg->name, cfg->reset_delay);
	}
	des_if->reset_delay = cfg->reset_delay;
	des_if->deserial_attr = cfg->flags;
	des_if->gpio_enable = cfg->gpio_enable;
	des_if->gpio_levels = cfg->gpio_level;
	for (i = 0; i < CAMERA_DES_GPIO_MAX; i++) {
		if (cfg->gpio_mfp[i] < CAMERA_DES_MFPMAX)
			des_if->deserial_gpio[i] = (int32_t)cfg->gpio_mfp[i];
		else
			des_if->deserial_gpio[i] = -1;
	}
	// TODO: others cfg
	// cfg->deserial_param;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	if (cfg->poc_cfg != NULL) {
		des_if->poc_addr = cfg->poc_cfg->addr;
		if (cfg->poc_cfg->poc_map == 0U) {
			cfg->poc_cfg->poc_map = 0x3210;
			cam_dbg("deserial%d %s poc_map as default 0x%x\n",
				des_if->index, cfg->name, cfg->poc_cfg->poc_map);
		}
		des_if->poc_map = cfg->poc_cfg->poc_map;
	}
#endif
	return ret;
}

int32_t camera_deserial_init(deserial_info_t *des_if)
{
	int32_t ret = 0;
	int32_t dindex;
	char *dname;
	deserial_module_t *m;
	poc_info_t *poc_if;

	if ((des_if == NULL) || (des_if->deserial_ops == NULL))
		return -RET_ERROR;

	dindex = des_if->index;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);
	dname = des_if->deserial_name;
	poc_if = (poc_info_t *)des_if->poc_info;
	if (m->init == NULL) {
		cam_err("deserial%d %s module init call invalid error\n", dindex, dname);
		return -RET_ERROR;
	}

	// TBD set gpio

	// TBD set poc

	ret = m->init(des_if);
	if (ret < 0) {
		cam_err("deserial%d %s init error %d\n", dindex, dname, ret);
		return -RET_ERROR;
	}

	return ret;
}

int32_t camera_deserial_deinit(deserial_info_t *des_if)
{
	int32_t ret = 0;
	int32_t dindex;
	char *dname;
	deserial_module_t *m;
	poc_info_t *poc_if;

	if ((des_if == NULL) || (des_if->deserial_ops == NULL))
		return -RET_ERROR;
	dindex = des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);
	poc_if = (poc_info_t *)des_if->poc_info;

	if (m->deinit != NULL)
		ret = m->deinit(des_if);

	// TBD poc off

	//TBD gpio off

	return ret;
}

int32_t camera_deserial_stream_on(deserial_info_t *des_if, int32_t link)
{
	int32_t ret = 0;
	int32_t dindex;
	char *dname;
	deserial_module_t *m;

	if ((des_if == NULL) || (des_if->deserial_ops == NULL))
		return -RET_ERROR;
	dindex = des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if (m->stream_on != NULL)
		ret = m->stream_on(des_if, link);
	if (ret < 0)
		cam_err("deserial%d %s %s stream on error %d\n",
			dindex, dname, (m->stream_on != NULL) ? "lib" : "drv", ret);
	return ret;
}

int32_t camera_deserial_stream_off(deserial_info_t *des_if, int32_t link)
{
	int32_t ret = 0;
	int32_t dindex;
	char *dname;
	deserial_module_t *m;

	if ((des_if == NULL) || (des_if->deserial_ops == NULL))
		return -RET_ERROR;
	dindex = des_if->index;
	dname = des_if->deserial_name;
	m = DESERIAL_MODULE_T(des_if->deserial_ops);

	if (m->stream_off != NULL)
		ret = m->stream_off(des_if, link);
	if (ret < 0)
		cam_err("deserial%d %s %s stream off error %d\n",
			dindex, dname, (m->stream_off != NULL) ? "lib" : "drv", ret);

	return ret;
}
