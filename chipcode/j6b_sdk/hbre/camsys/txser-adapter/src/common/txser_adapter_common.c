//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <dlfcn.h>
#include <string.h>

#include "cam_handle.h"
#include "cam_txser_lib.h"
#include "camera_i2c.h"
#include "camera_log.h"
#include "camera_gpio.h"
#include "cam_runtime.h"

#include "txser_adapter_common.h"


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STRCPY_JSON_STR2VAL(n, f, out) \
	out = ((tmp_node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : (int32_t)strtol(tmp_node->valuestring, NULL, 0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STRCPY_JSON_STRING(node, field, out_buf) \
		do { \
				cJSON *___tmp = cJSON_GetObjectItem((node), #field); \
				if (___tmp == NULL || !cJSON_IsString(___tmp) || ___tmp->valuestring == NULL) { \
						(out_buf)[0] = '\0'; \
				} else { \
						const char *___src = ___tmp->valuestring; \
						size_t ___len = strlen(___src); \
						size_t ___n = sizeof(out_buf) - 1u; \
						if (___len > ___n) ___len = ___n; \
						(void)memcpy((out_buf), ___src, ___len); \
						(out_buf)[___len] = '\0'; \
				} \
		} while(0)

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
txser_adapter_global_t *txser_adapter_global(void)
{
	static txser_adapter_global_t g_txser;

	return &g_txser;
}


static int32_t txser_adapter_parse_global_cfg(const cJSON *node, camera_global_config_t *gcfg)
{
	cJSON *gnode = NULL;
	int32_t ret = 0;

	gnode = cJSON_GetObjectItem(node, "global");
	if (node == NULL) {
		cam_info("no global config\n");
		return 0;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->init_in_seq = vpf_get_json_value(gnode, "init_in_seq");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->diag_disable = vpf_get_json_value(gnode, "diag_disable");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->diag_polling_ms = vpf_get_json_value(gnode, "diag_polling_ms");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->disable_link_timeout = vpf_get_json_value(gnode, "disable_link_timeout");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->partial_enable = vpf_get_json_value(gnode, "partial_enable");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->recov_enable = vpf_get_json_value(gnode, "recov_enable");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->recov_timeout = vpf_get_json_value(gnode, "recov_timeout");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	gcfg->recov_retry = vpf_get_json_value(gnode, "recov_retry");
	gcfg->end_flag = GLOBAL_CONFIG_END_FLAG;

	ret = camera_global_config_init(gcfg);
	if (ret) {
		cam_err("global config init failed\n");
		return ret;
	}

	return RET_OK;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t txser_adapter_parse_txser_cfg(const cJSON *node, uint32_t port)
{
	char txser_port[16] = {0};
	cJSON *tmp_node = NULL;
	cJSON *arrayitem = NULL, *pnode = NULL;
	uint32_t array_size;
	txser_info_t *txser_if = NULL;
	txser_config_t *txs_cfg = NULL;
	int32_t i;

	txser_if = txs_adapter_g_info(port);
	txs_cfg = txs_adapter_g_cfg(port);

	(void)snprintf(txser_port, sizeof(txser_port), "txser_%d", port);
	node = cJSON_GetObjectItem(node, txser_port);
	if (node == NULL) {
		cam_warn("can't get port config for txser\n");
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	STRCPY_JSON_STRING(node, txser_name, txs_cfg->name);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[cert_err33_c_violation:SUPPRESS]
	STRCPY_JSON_STR2VAL(node, txser_addr, txs_cfg->addr);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->gpio_enable = vpf_get_json_value(node, "gpio_enable");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->gpio_level = vpf_get_json_value(node, "gpio_level");
	arrayitem = cJSON_GetObjectItem(node, "txser_gpio");
	for (i = 0; i < (int32_t)CAMERA_DES_GPIO_MAX; i++)
		txs_cfg->gpio_mfp[i] = (int8_t)CAMERA_TXS_MFPMAX;
	if (arrayitem != NULL) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		array_size = cJSON_GetArraySize(arrayitem);
		array_size = (array_size < (int32_t)TXS_GPIO_MAX) ? array_size : (int32_t)TXS_GPIO_MAX;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < array_size; i++) {
			pnode = cJSON_GetArrayItem(arrayitem, i);
			if (pnode != NULL) {
				if (pnode->valueint > UINT8_MAX) {
					txser_if->txser_gpio[i] = pnode->valueint;
				} else {
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					txs_cfg->gpio_mfp[i] = pnode->valueint;
				}
			}
		}
	}

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	txser_if->gpio_num = 0;
	arrayitem = cJSON_GetObjectItem(node, "gpio_pin");
	if (arrayitem != NULL) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		array_size = cJSON_GetArraySize(arrayitem);
		array_size = (array_size < (int32_t)GPIO_NUMBER) ? array_size : (int32_t)GPIO_NUMBER;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		for (i = 0; i < array_size; i++) {
			pnode = cJSON_GetArrayItem(arrayitem, i);
			if (pnode != NULL) {
				txser_if->gpio_pin[i] = pnode->valueint;
			}
		}
		txser_if->gpio_num = array_size;
	}
#endif

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->bus_select = vpf_get_json_value(node, "bus_select");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->bus_timeout = vpf_get_json_value(node, "bus_timeout");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->lane_mode = vpf_get_json_value(node, "lane_mode");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->link_map = vpf_get_json_value(node, "link_map");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->reset_delay = vpf_get_json_value(node, "reset_delay");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->extra_mode = vpf_get_json_value(node, "extra_mode");
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txs_cfg->flags = vpf_get_json_value(node, "flags");

	return RET_OK;
}

static int32_t txser_adapter_run_txs_good(int32_t txser_index)
{
	txser_runtime_t *txs = camera_g_txs();

	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TX_MAX)) {
		cam_err("txser in as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	if ((txs->good_mask & BIT(txser_index)) != 0U) {
		cam_warn("txser%d good again by %s\n", txser_index,
			(txs->handles[txser_index] != NULL) ?
			txs->handles[txser_index]->txs_config.name : "unknown");
		camera_mutex_unlock(&txs->handle_mutex);
		return RET_OK;
	}
	txs->good_mask |= BIT(txser_index);
	camera_mutex_unlock(&txs->handle_mutex);

	return RET_OK;
}

static int32_t txser_adapter_run_txs_out(int32_t txser_index)
{
	txser_runtime_t *txs = camera_g_txs();

	if ((txser_index < 0) || (txser_index >= CAM_CONFIG_TX_MAX)) {
		cam_err("txser in as %d over %d error\n",
			txser_index, CAM_CONFIG_TXSER_MAX);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	camera_mutex_lock(&txs->handle_mutex);
	if ((txs->good_mask & BIT(txser_index)) == 0U) {
		cam_warn("txser%d has run out and again\n", txser_index);
		camera_mutex_unlock(&txs->handle_mutex);
		return RET_OK;
	}
	txs->good_mask &= ~BIT(txser_index);
	camera_mutex_unlock(&txs->handle_mutex);

	return RET_OK;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t txser_adapter_cfg_init(uint32_t port, const cJSON *board_node)
{
	txser_info_t *txser_if = NULL;
	txser_config_t *txs_cfg = NULL;
	camera_module_lib_t *txs_mod = NULL;
	camera_global_config_t *gcfg = NULL;
	char so_name[CAM_MODULE_SOLIB_LEN];
	txser_module_t *m;
	void *tfd;
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port >= CAM_CONFIG_TX_MAX) {
		cam_err("txser port number > 2\n");
		return -1;
	}

	txser_if = txs_adapter_g_info(port);
	txs_cfg = txs_adapter_g_cfg(port);
	txs_mod = txs_adapter_g_mod(port);
	gcfg = txs_adapter_g_gcfg();

	txser_adapter_parse_global_cfg(board_node, gcfg);

	ret = txser_adapter_parse_txser_cfg(board_node, port);
	if (ret) {
		cam_err("txser config parse failed\n");
		return ret;
	}

	txser_if->txser_name = txs_cfg->name;
	txser_if->txser_addr = txs_cfg->addr;
	txser_if->lane_mode = txs_cfg->lane_mode;
	txser_if->extra_mode = txs_cfg->extra_mode;
	txser_if->txser_attr = txs_cfg->flags;
	txser_if->index = port;
	txser_if->bus_num = txs_cfg->bus_select;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txser_if->gpio_enable = txs_cfg->gpio_enable;
	if (txs_cfg->reset_delay == 0U) {
		txs_cfg->reset_delay = TXSER_RESET_DELAY_DEFAULT;
	}
	txser_if->reset_delay = txs_cfg->reset_delay;

	(void)snprintf(so_name, sizeof(so_name), "lib%s.so", txser_if->txser_name);
	tfd = dlopen(so_name, RTLD_LAZY);
	if (tfd == NULL) {
		cam_err("can't open %s\n", txser_if->txser_name);
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	m = dlsym(tfd, txser_if->txser_name);
	if (m == NULL) {
		cam_err("can't sym %s\n", txser_if->txser_name);
		dlclose(tfd);
		return -1;
	}

	memset(txs_mod, 0, sizeof(camera_module_lib_t));
	strncpy(txs_mod->so_name, so_name, sizeof(txs_mod->so_name));
	txs_mod->so_fd = tfd;
	txs_mod->module = m->module_st;
	txs_mod->body = m;
	txser_if->txser_ops = txs_mod->body;

	return ret;
}

static void txser_adapter_reset(txser_info_t *txs_if)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	camera_gpio_power_ctrl(txs_if->gpio_enable, 0);
	usleep(txs_if->reset_delay * 1000u);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	camera_gpio_power_ctrl(txs_if->gpio_enable, 1);
	usleep(txs_if->reset_delay * 1000u);
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t txser_adapter_init(uint32_t port)
{
	int32_t ret;
	int32_t tindex, i;
	char *tname;
	txser_info_t *txs_if = NULL;
	txser_module_t *m;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port >= CAM_CONFIG_TX_MAX) {
		cam_err("txser port number > 2\n");
		return -1;
	}

	txs_if = txs_adapter_g_info(port);

	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	tindex = (int32_t)txs_if->index;
	tname = txs_if->txser_name;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	m = TXSER_MODULE_T(txs_if->txser_ops);
	if (m == NULL || m->init == NULL) {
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

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	if (txs_if->gpio_num != 0U) {
		for (i = 0; i < (int32_t)txs_if->gpio_num; i++) {
			camera_gpio_power_ctrl((uint32_t)txs_if->gpio_pin[i], 1);
			usleep(100u);
		}
	}
#endif

	if (txs_if->gpio_enable != -1) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		camera_gpio_power_ctrl(txs_if->gpio_enable, 1);
		txser_adapter_reset(txs_if);
	}

	/* do init */
	ret = m->init(txs_if);
	if (ret < 0) {
		cam_err("txser%d %s init error %d\n",
			tindex, tname, ret);
		ret = -HBN_STATUS_CAM_TXSER_OP_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init_i2cdeinit;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txser_adapter_run_txs_good(txs_if->index);

	ret = txs_adapter_diag_create();
	if (ret < 0) {
		cam_err("txs_adapter_diag_create error %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init_deinit;
	}

	ret = txs_adapter_diag_init();
	if (ret < 0) {
		cam_err("txs_adapter_diag_init error %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init_deinit;
	}

	if (((camera_g_cfg()->diag_disable & CAMERA_DIAG_DISABLE_TXSER) == 0U) &&
		(m->diag_nodes_init != NULL)) {

		ret = m->diag_nodes_init(txs_if);
		if (ret < 0) {
			cam_err("diag_nodes_init error %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init_deinit;
		}
	}

	return ret;

err_init_deinit:
	if (m->deinit != NULL)
		m->deinit(txs_if);
err_init_i2cdeinit:
	camera_i2c_deinit(txs_if->bus_num);

	return ret;
}

int32_t txser_adapter_deinit(uint32_t port)
{
	int32_t ret;
	txser_info_t *txs_if = NULL;
	camera_module_lib_t *txs_mod = NULL;
	int32_t tindex;
	char *tname;
	txser_module_t *m;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port >= CAM_CONFIG_TX_MAX) {
		cam_err("txser port number > 2\n");
		return -1;
	}

	txs_mod = txs_adapter_g_mod(port);
	txs_if = txs_adapter_g_info(port);
	if ((txs_if == NULL) || (txs_if->txser_ops == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	tindex = (int32_t)txs_if->index;
	tname = txs_if->txser_name;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	m = TXSER_MODULE_T(txs_if->txser_ops);
	if (m == NULL || m->deinit == NULL) {
		cam_err("txser%d %s module init call invalid error\n",
			tindex, tname);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	/* do deinit */
	if (m->deinit != NULL)
		m->deinit(txs_if);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = cam_diag_txsnode_unregister_with_busnum(port, txs_if->bus_num);
	if (ret) {
		cam_err("txser%d %s diag node unregister error\n",
			tindex, tname);
		return ret;
	}

	camera_i2c_deinit(txs_if->bus_num);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	txser_adapter_run_txs_out(txs_if->index);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_03
	if (camera_run_txs_get_good_mask() == 0) {
		txs_adapter_diag_deinit();
		txs_adapter_diag_destroy();
	}

	if (txs_mod->so_fd != NULL) {
		dlclose(txs_mod->so_fd);
		txs_if->txser_ops = NULL;
	}


	return 0;
}