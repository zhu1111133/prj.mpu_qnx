//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file hbn_camera_interface.c
 *
 * @NO{S10E02C01}
 * @ASIL{B}
 */

#define pr_mod	"camera_if"

#include <string.h>
#include <stdlib.h>

#include "hb_camera_error.h"
#include "camera_log.h"
#include "cam_config.h"
#include "cam_vpf.h"
#include "cam_debug.h"

#include "camsys_common_dev.h"
#include "mcu_camera_sensor.h"
#include "mcu_camera_deserial.h"
#include "mcu_camera_txser.h"
#include "mcu_camera_interface.h"

camera_global_data_t g_camera_data;

static void camera_cfg_malloc(camera_json_cfg_t *jcfg)
{
	int32_t i;

	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		jcfg->deserial[i] = osal_malloc(sizeof(deserial_config_t));
	}
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		jcfg->sensor[i] = osal_malloc(sizeof(camera_config_t));
	}
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		jcfg->txser[i] = osal_malloc(sizeof(txser_config_t));
	}
}

static void camera_global_data_malloc(camera_global_data_t *gdata)
{
	int32_t i;

	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		gdata->des[i] = osal_malloc(sizeof(deserial_info_t));
		gdata->poc[i] = osal_malloc(sizeof(poc_info_t));
	}
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		gdata->sen[i] = osal_malloc(sizeof(sensor_info_t));
		gdata->calib[i] = osal_malloc(sizeof(calib_info_t));
	}
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		gdata->txs[i] = osal_malloc(sizeof(txser_info_t));
	}
}

static int32_t camera_sensor_create(int32_t port, camera_config_t *cam_config, int32_t index, int32_t link)
{
	int32_t ret = 0;
	sensor_info_t *sen_if = NULL;
	calib_info_t *cal_if = NULL;
	deserial_info_t *des_if = NULL;
	vcon_attr_t *vcon = NULL;

	if ((port >= CAM_CONFIG_CAMERA_MAX) || (index >= CAM_CONFIG_DESERIAL_MAX) || (link >= DES_LINK_NUM_MAX)) {
		cam_err("camera create fail, port:%d, index:%d, link:%d\n", port, index, link);
		return -1;
	}

	sen_if = osal_malloc(sizeof(sensor_info_t));
	cal_if = osal_malloc(sizeof(calib_info_t));
	g_camera_data.sen[port] = sen_if;
	g_camera_data.calib[port] = cal_if;

	if (g_camera_data.des[index] != NULL) {
		des_if = g_camera_data.des[index];
		camera_sensor_ops_bind(sen_if, cal_if, des_if, link);
	}
	ret = camsys_get_vcon(index, vcon);
	if (ret < 0) {
		cam_err("get vcon fail, %d\n", ret);
		return ret;
	}
	ret = camera_sensor_config_parse(port, cam_config, vcon, sen_if);
	if (ret < 0) {
		cam_err("camera sensor cfg parse fail, %d\n", ret);
		return ret;
	}
	return ret;
}

static int32_t camera_sensor_destroy(int32_t port)
{
	if (port < CAM_CONFIG_CAMERA_MAX) {
		if (g_camera_data.sen[port] != NULL) {
			osal_free(g_camera_data.sen[port]);
		}
		if (g_camera_data.sen[port] != NULL) {
			osal_free(g_camera_data.calib[port]);
		}
	}
	return 0;
}

static int32_t camera_deserial_create(deserial_config_t *des_config, int32_t index)
{
	int32_t ret = 0;
	deserial_info_t *des_if = NULL;
	poc_info_t *poc_if = NULL;
	vcon_attr_t *vcon;

	if (index >= CAM_CONFIG_DESERIAL_MAX) {
		cam_err("camera deserial create fail index:%d\n", index);
		return -1;
	}
	des_if = osal_malloc(sizeof(deserial_info_t));
	poc_if = osal_malloc(sizeof(poc_info_t));
	g_camera_data.des[index] = des_if;
	g_camera_data.poc[index] = poc_if;

	ret = camera_deserial_ops_bind(des_if, poc_if);
	if (ret < 0) {
		cam_err("camera deserial bind fail\n");
		return ret;
	}
	ret = camsys_get_vcon(index, vcon);
	if (ret < 0) {
		cam_err("camera get vcon fail index:%d\n", index);
		return ret;
	}
	ret = camera_deserial_config_parse(des_config, vcon, des_if);
	if (ret < 0) {
		cam_err("camera deserial config parse fail index:%d\n", index);
		return ret;
	}

	return ret;
}

static int32_t camera_deserial_destroy(int32_t index)
{
	if (index < CAM_CONFIG_DESERIAL_MAX) {
		if (g_camera_data.des[index] != NULL) {
			osal_free(g_camera_data.des[index]);
		}
		if (g_camera_data.poc[index] != NULL) {
			osal_free(g_camera_data.poc[index]);
		}
	}
	return 0;
}

static int32_t camera_txser_create(txser_config_t *txs_config, int32_t index)
{
	int32_t ret = 0;
	txser_info_t *txs_if;
	vcon_attr_t *vcon;

	if (index >= CAM_CONFIG_TXSER_MAX) {
		cam_err("camera txser create fail index:%d\n", index);
		return -1;
	}
	txs_if = osal_malloc(sizeof(txser_info_t));
	g_camera_data.txs[index] = txs_if;
	ret = camera_txser_ops_bind(txs_if);
	if (ret  < 0) {
		cam_err("camera txser bind fail\n");
		return ret;
	}
	index = index + 6; // rx index[0 5] tx index [6, 7]
	ret = camsys_get_vcon(index, vcon);
	if (ret < 0) {
		cam_err("camera txser get vcon fail index:%d\n", index);
		return ret;
	}

	ret = camera_txser_config_parse(txs_config, vcon, txs_if);
	if (ret < 0) {
		cam_err("camera txser config parse fail index:%d\n", index);
		return ret;
	}
	return ret;
}

static int32_t camera_txser_destroy(int32_t index)
{
	if (index < CAM_CONFIG_TXSER_MAX) {
		if (g_camera_data.txs[index] != NULL) 
{
			osal_free(g_camera_data.txs[index]);
		}
	}
	return 0;
}

static int32_t camera_deserial_attach_index(camera_json_attach_t *att, int32_t deserial_index)
{
	int32_t index = 0;
	int32_t i;

	if (att == NULL) {
		cam_err("att is null, camera deserial attch index fail\n");
		return -1;
	}
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		if (att[i].deserial_index = deserial_index) {
			index = camsys_attach_index(i);
			break;
		}
	}
	return index;
}

static int32_t camera_config_init_seq(camera_json_cfg_t *jcfg)
{
	int32_t ret = RET_OK;
	int32_t i, j, ncam = 0, ndes = 0, ntxs = 0;
	deserial_config_t **cdes = jcfg->deserial;
	camera_config_t **csen = jcfg->sensor;
	txser_config_t **ctxs = jcfg->txser;
	camera_json_attach_t *att = jcfg->attach;
	camera_json_bypass_t *byp = jcfg->bypass;
	camera_global_config_t *gcfg = &jcfg->gconfig;
	int8_t acam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	int8_t ades[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	int8_t atxs[CAM_CONFIG_TXSER_MAX] = { 0 };

	// i = deserial index(sw)
	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		if (cdes[i] == NULL)
			continue;
		int32_t index = camera_deserial_attach_index(att, i);
		ret = camera_deserial_create(cdes[i], index);
		if (ret < 0) {
			cam_err("camera deserial create fail %d\n", i);
			camera_deserial_destroy(i);
		} else {
			ades[i] = 1;
		}
	}
	// i = tx index(sw)
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		if ((ctxs[i] == NULL) || (ctxs[i]->mipi_cfg == NULL) || (ctxs[i]->mipi_cfg->bypass == NULL))
			continue;
		ret = camera_txser_create(ctxs[i], ctxs[i]->mipi_cfg->bypass->tx_index);
		if (ret < 0) {
			cam_err("camera txser create fail %d\n", i);
			camera_txser_destroy(i);
		} else {
			atxs[i] = 1;
		}
	}
	// i = sensor port = pipe id = flow id
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		if (csen[i] == NULL)
			continue;
		int32_t index = camsys_attach_index(i);
		ret = camera_sensor_create(i, csen[i], index, att[i].deserial_link);
		if (ret < 0) {
			cam_err("camera sensor create fail %d\n", i);
			camera_sensor_destroy(i);
		} else {
			acam[i] = 1;
		}
	}

	// i = deserial index(sw)
	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		if (ades[i] == 1) {
			ret = camera_deserial_init(g_camera_data.des[i]);
			if (ret < 0) {
				cam_err("deserial %d init fail\n", i);
			}
		}
	}
	// i = tx index(sw)
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		if (atxs[i] == 1) {
			ret = camera_txser_init(g_camera_data.txs[i]);
			if (ret < 0) {
				ret = cam_err("tx %d init fail\n", i);
			}
		}
	}
	// i = sensor port = pipe id = flow id
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		if (acam[i] == 1) {
			ret = camera_sensor_init(g_camera_data.sen[i]);
			if (ret < 0) {
				cam_err("sensor %d init fail\n", i);
			}
		}
	}
	return ret;
}

/**
 * @NO{S10E02C01}
 * @ASIL{B}
 * @brief camera init with json config stuct in multi thread
 *
 * @param[in] jcfg: json file config struct to init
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
static int32_t camera_config_init_mul(camera_json_cfg_t *jcfg)
{
	// TODO: multi thread support.
	return camera_config_init_seq(jcfg);
}

int32_t hbn_camera_start(int32_t port)
{
	int32_t ret;
	sensor_info_t *sen_if = NULL;

	if (port >= CAM_CONFIG_CAMERA_MAX) {
		cam_err("cam start port:%d fail\n", port);
		return -1;
	}
	// get sen_if
	sen_if = g_camera_data.sen[port];
	ret = camera_sensor_start(sen_if);
	if (ret < 0)
		cam_err("camera%d start error %d\n", port, ret);

	return ret;
}

int32_t hbn_camera_stop(int32_t port)
{
	int32_t ret;
	sensor_info_t *sen_if = NULL;

	if (port >= CAM_CONFIG_CAMERA_MAX) {
		cam_err("cam stop port:%d fail\n", port);
		return -1;
	}
	// get sen_if
	sen_if = g_camera_data.sen[port];
	ret = camera_sensor_stop(sen_if);
	if (ret < 0)
		cam_err("camera%d stop error %d\n", port, ret);

	return ret;
}

int32_t hbn_camera_reset(int32_t port)
{
	int32_t ret;
	// TBD
	return ret;
}

int32_t hbn_camera_deinit(void)
{
	int32_t ret = 0;
	int32_t i;
	int8_t acam[CAM_CONFIG_CAMERA_MAX] = { 0 };
	int8_t ades[CAM_CONFIG_DESERIAL_MAX] = { 0 };
	int8_t atxs[CAM_CONFIG_TXSER_MAX] = { 0 };

	// camera deinit
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		if (g_camera_data.sen[i] != NULL) {
			camera_sensor_deinit(g_camera_data.sen[i]);
		}
	}
	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		if (g_camera_data.des[i] != NULL) {
			camera_deserial_deinit(g_camera_data.des[i]);
		}
	}
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		if (g_camera_data.txs[i] !=NULL) {
			camera_txser_deinit(g_camera_data.txs[i]);
		}
	}
	// camera destroy
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		if (g_camera_data.sen[i] != NULL) {
			camera_sensor_destroy(i);
		}
	}
	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		if (g_camera_data.des[i] != NULL) {
			camera_deserial_destroy(i);
		}
	}
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		if (g_camera_data.txs[i] !=NULL) {
			camera_txser_destroy(i);
		}
	}
	return 0;
}

int32_t hbn_camera_init(camera_json_cfg_t *jcfg)
{
	int32_t ret = 0;
	camera_global_config_t *gcfg = NULL;

	cam_info("camera init start\n");

	if (jcfg == NULL) {
		cam_err("camera cfg is null\n");
		return -1;
	}
	gcfg = &jcfg->gconfig;
	if (gcfg->init_in_seq != 0U)
		ret = camera_config_init_mul(jcfg);
	else
		ret = camera_config_init_seq(jcfg);
	if (ret < 0) {
		cam_err("camera init failed\n");
		return ret;
	}
	cam_info("camera init done\n");
	return ret;
}

