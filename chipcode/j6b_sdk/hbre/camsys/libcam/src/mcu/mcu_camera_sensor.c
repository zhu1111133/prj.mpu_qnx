//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "camera_log.h"
#include "hb_camera_error.h"
#include "camera_mod_sensor.h"
#include "vpf_data_info.h"

#include "mcu_camera_list.h"
#include "mcu_camera_sensor.h"

int32_t camera_sensor_dev_tuning_init(sensor_info_t *sen_if, sensor_tuning_data_t *pdata)
{
	// TBD
	return 0;
}

int32_t camera_sensor_ops_bind(sensor_info_t *sen_if, calib_info_t *cal_if, deserial_info_t *des_if, int32_t link)
{
	int32_t ret = RET_OK;

	sen_if->calib_info = cal_if;
	if ((des_if != NULL) && (link < DES_LINK_NUM_MAX)) {
		sen_if->deserial_info = des_if;
		sen_if->deserial_port = link;
		des_if->sensor_info[sen_if->deserial_port] = sen_if;
	} else {
		sen_if->deserial_port = -1;
		sen_if->deserial_info = NULL;
	}
	return ret;
}

int32_t camera_sensor_config_parse(uint32_t port, camera_config_t *cfg, vcon_attr_t *vcon, sensor_info_t *sen_if)
{	
	int32_t i, ret;

	if ((cfg == NULL) || (sen_if == NULL) || (vcon == NULL)) {
		cam_err("camera sensor config parse fail\n");
		return -RET_ERROR;
	}

	sen_if->port = port;
	sen_if->bus_type = I2C_BUS;
	sen_if->bus_num = vcon->bus_main;
	if ((cfg->bus_select == 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_MAIN) != 0)) {
		sen_if->bus_num = vcon->bus_main;
	} else if ((cfg->bus_select != 0) && ((vcon->attr_valid & VCON_ATTR_V_BUS_SEC) != 0)) {
		sen_if->bus_num = vcon->bus_second;
	} else {
		cam_err("vcon no valid %s bus attr error\n",
			(cfg->bus_select) ? "second" : "main");
		return -RET_ERROR;
	}
	sen_if->isp_addr = cfg->isp_addr;
	sen_if->sensor_addr = cfg->addr;
	sen_if->sensor1_addr = 0;
	sen_if->serial_addr = cfg->serial_addr;
	sen_if->serial_addr1 = 0;
	sen_if->imu_addr = 0;
	sen_if->sensor_clk = cfg->sensor_clk;
	sen_if->eeprom_addr = cfg->eeprom_addr;
	sen_if->power_mode = 0;
	sen_if->sensor_mode = cfg->sensor_mode;
	sen_if->entry_num = vcon->rx_phy_index;
	// sen_if->reg_width useless;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	sen_if->gpio_num = 0;
	if ((cfg->gpio_enable != 0U) && ((cfg->gpio_enable & BIT(31)) != 0U)) {
		if ((vcon->attr_valid & VCON_ATTR_V_GPIO_OTH) == 0) {
			cam_err("vcon no valid oth 0x%x gpio attr error\n", cfg->gpio_enable);
			return -RET_ERROR;
		}
		for (i = VGPIO_OTH_BASE; i < (VGPIO_OTH_BASE + VGPIO_OTH_NUM); i++) {
			if ((cfg->gpio_enable & BIT(i - VGPIO_OTH_BASE)) == 0U)
				continue;
			if (vcon->gpios[i] != 0) {
				sen_if->gpio_pin[sen_if->gpio_num] = vcon->gpios[i];
				sen_if->gpio_level[sen_if->gpio_num] = (cfg->gpio_level & BIT(i - VGPIO_OTH_BASE)) ? 1 : 0;
				sen_if->gpio_num++;
			}
		}
		if (sen_if->gpio_num == 0) {
			cam_warn("vcon no such oth 0x%x gpio attr\n", cfg->gpio_enable);
		}
	}
#endif
	sen_if->fps = cfg->fps;
	sen_if->width = cfg->width;
	sen_if->height = cfg->height;
	sen_if->format = cfg->format;
	sen_if->resolution = cfg->height;
	sen_if->extra_mode = cfg->extra_mode;
	sen_if->power_delay = 0;
	sen_if->deserial_index = vcon->rx_phy_index;
	// sen_if->deserial_port set in bind
	sen_if->sensor_name = cfg->name;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	sen_if->config_path = NULL;
	sen_if->data_path_info = NULL;
#endif
	camera_sensor_get_ops(sen_if->sensor_name, &sen_if->sensor_ops);
	sen_if->sensor_fd = NULL;
	// sen_if->deserial_info set in bind
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	// sen_if->stream_control TBD
#endif
	sen_if->config_index = cfg->config_index;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	// sen_if->spi_info useless
#endif
	// sen_if->sen_devfd useless
	sen_if->dev_port = -1;
	sen_if->init_cnt = 0;
	sen_if->start_cnt = 0;
	sen_if->bus_timeout = cfg->bus_timeout;
	sen_if->ts_compensate = cfg->ts_compensate;
	/* param as json string */
	sen_if->sensor_param_root = (void *)cfg->sensor_param;

	return RET_OK;
}

int32_t camera_sensor_get_csi_attr(sensor_info_t *sen_if, csi_attr_t *csi_attr)
{
	int32_t ret = RET_OK;
	int32_t emode_sen_dt;
	sensor_module_t *m;

	if ((sen_if == NULL) || (sen_if->sensor_ops == NULL) || (csi_attr == NULL))
		return -RET_ERROR;

	m = SENSOR_MODULE_T(sen_if->sensor_ops);

	emode_sen_dt = camera_sensor_emode_datatype_parse(sen_if);
	/* pre set for common default attr */
	csi_attr->phy = CSI_ATTR_PHY_DPHY;
	if (emode_sen_dt > 0)
		csi_attr->datatype[0] = emode_sen_dt;
	csi_attr->fps = sen_if->fps;
	csi_attr->width = sen_if->width;
	csi_attr->height = sen_if->height;

	/* shold fill: lane, mipiclk, settle */
	if (m->get_csi_attr != NULL) {
		ret = m->get_csi_attr(sen_if, csi_attr);
		if (ret < 0) {
			cam_err("camera%d %s get csi attr error %d\n",
				sen_if->port, sen_if->sensor_name, ret);
			return ret;
		}
	}
	return ret;
}

int32_t camera_sensor_init(sensor_info_t *sen_if)
{
	int32_t ret = 0;
	int32_t sindex;
	char *sname;
	sensor_module_t *m;
	calib_info_t *cal_if;

	if ((sen_if == NULL) || (sen_if->sensor_ops == NULL))
		return -RET_ERROR;
	sindex = sen_if->port;
	sname = sen_if->sensor_name;
	cal_if = (calib_info_t *)sen_if->calib_info;
	m = SENSOR_MODULE_T(sen_if->sensor_ops);
	if (m->init == NULL) {
		cam_err("sensor%d %s module init call invalid error\n", sindex, sname);
		return -RET_ERROR;
	}

	ret = m->init(sen_if);
	if (ret < 0) {
		cam_err("sensor%d %s init error %d\n", sindex, sname, ret);
	}
	sen_if->init_state = CAM_INIT;

	return ret;
}

int32_t camera_sensor_deinit(sensor_info_t *sen_if)
{
	int32_t ret;
	int32_t sindex;
	char *sname;
	sensor_module_t *m;
	calib_info_t *cal_if;

	if ((sen_if == NULL) || (sen_if->sensor_ops == NULL))
		return -RET_ERROR;
	sindex = sen_if->port;
	sname = sen_if->sensor_name;
	cal_if = (calib_info_t *)sen_if->calib_info;
	m = SENSOR_MODULE_T(sen_if->sensor_ops);

	if (m->deinit != NULL)
		m->deinit(sen_if);

	sen_if->init_state = CAM_DEINIT;
	return ret;
}

int32_t camera_sensor_start(sensor_info_t *sen_if)
{
	int32_t ret = 0;
	int32_t sindex;
	char *sname;
	sensor_module_t *m;

	if ((sen_if == NULL) || (sen_if->sensor_ops == NULL))
		return -RET_ERROR;
	sindex = sen_if->port;
	sname = sen_if->sensor_name;
	m = SENSOR_MODULE_T(sen_if->sensor_ops);

	if (sen_if->start_state == CAM_START) {
		cam_info("sensor%d %s has started ignore\n", sindex, sname);
		return RET_OK;
	}
	if (m->start != NULL)
		ret = m->start(sen_if);
	if (ret < 0) {
		cam_err("sensor%d %s start error %d\n", sindex, sname, ret);
		return ret;
	}

	sen_if->start_state = CAM_START;
	return ret;
}

int32_t camera_sensor_stop(sensor_info_t *sen_if)
{
	int32_t ret = 0;
	int32_t sindex;
	char *sname;
	sensor_module_t *m;

	if ((sen_if == NULL) || (sen_if->sensor_ops == NULL))
		return -RET_ERROR;
	sindex = sen_if->port;
	sname = sen_if->sensor_name;
	m = SENSOR_MODULE_T(sen_if->sensor_ops);

	if (sen_if->start_state == CAM_STOP) {
		cam_info("sensor%d %s has stoped ignore\n", sindex, sname);
		return RET_OK;
	}
	if (m->stop != NULL)
		ret = m->stop(sen_if);
	sen_if->start_state = CAM_STOP;
	return ret;
}
