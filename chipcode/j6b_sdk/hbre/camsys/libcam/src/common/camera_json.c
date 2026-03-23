//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_json.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_json"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

#include "hb_camera_error.h"

#include "camera_json.h"
#include "camera_log.h"
#include "camera_env.h"
#include "camera_mod_sensor_emdata.h"

/**
 * @def cam_jshow
 * show the json value when parse
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define cam_jshow(fmt, ...)	cam_dbg(fmt, ##__VA_ARGS__)


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json filename get: support same path of parent
 *
 * @param[in] parent: the parent json node for path parse
 * @param[in] name: the origin file name to parse
 * @param[out] new_name: the new name pointer to store malloc name
 *
 * @return !NULL:the parsed name to used, NULL:only if name is NULL
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static const char *camera_json_filename(camera_json_t *parent, const char *name, char **new_name)
{
	size_t len, plen, nlen;
	const char *parent_name;
	const char *parent_pend;
	const char *env_name, *add_name;
	camera_json_t *up = parent;
	char *new;
	char env[CAMERA_JSON_ENV_NAME_LEN] = { 0 };

	if ((parent == NULL) || (name == NULL) || (name[0] == '/') || (new_name == NULL))
		return name;

	/* if use ENV replace ? */
	if (name[0] == '$') {
		if (name[1] == '/') {
			/* $/xxx.json: use default env CAMENV_CONFIG_PATH */
			env_name = CAMENV_CONFIG_PATH;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			name = name + 1;
		} else {
			/* $AAA/xxx.json: use env AAA */
			env_name = strchr(name, (int32_t)'/');
			if (env_name == NULL) {
				/* $AAA only */
				nlen = sizeof(env) - (uint64_t)1;
				add_name = "";
			} else {
				/* $AAA/xxx.json */
				int64_t tmp_len;
				tmp_len = env_name - name;
				nlen = (uint64_t)tmp_len - (uint64_t)2;
				add_name = env_name;
			}
			nlen = (nlen < sizeof(env)) ? nlen : (sizeof(env) - (uint64_t)1);
			strncpy(env, &name[1], nlen);
			env_name = (const char *)env;
			name = add_name;
		}
		parent_name = camera_env_get((const char *)env_name, CAMERA_JSON_SYSTEM_CFG_PATH);
		if (parent_name == NULL)
			return name;
		plen = strlen(parent_name);
	} else {
		/* find the nearest parent with filename */
		while ((up != NULL) && (up->buffer == NULL)) {
			up = up->parent;
		}
		if (up == NULL)
			return name;
		parent_name = up->name;
		parent_pend = strrchr(parent_name, (int32_t)'/');
		if (parent_pend == NULL)
			return name;
		int64_t tmp_len;
		tmp_len = parent_pend - parent_name;
		plen = (uint64_t)tmp_len + (uint64_t)1;
	}
	nlen = strlen(name) + (uint64_t)1;
	len = plen + nlen;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	new = malloc(len);
	if (new == NULL)
		return name;
	memcpy(new, parent_name, plen);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy(new + plen, name, nlen);
	*new_name = new;

	return (const char *)new;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief init a json node/file by parent and name, open and parse it if file
 *
 * @param[in/out] json: the camera json node struct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t camera_json_init(camera_json_t *json)
{
	int32_t ret, is_raw = 0;
	struct stat statbuf;
	const char *filename = NULL;
	char *new_name = NULL;
	char *buffer = NULL;
	uint32_t buffsize;
	cJSON *this;
	FILE *fp;

	if ((json == NULL) || (json->name == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (json->root != NULL)
		return RET_OK;

	if (json->parent != NULL) {
		/* has parent, this is a node */
		if (json->parent->root == NULL) {
			cam_err("json %s init parent %s invalid error\n",
				json->name, json->parent->name);
			return -HBN_STATUS_CAM_NOT_CONFIG;
		}
		this = cJSON_GetObjectItem(json->parent->root, json->name);
		if (this != NULL) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (this->type == cJSON_Object)
				json->root = this;
			else
				filename = this->valuestring;
		}
	} else {
		/* this is a raw string */
		filename = json->name;
	}
	if (json->root != NULL)
		return RET_OK;
	if (filename == NULL)
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	/* filename parse */
	if (strcasecmp(filename, CAMERA_JSON_RAW_DISABLE) == 0) {
		/* file_name is a string as disable */
		json->filename = filename;
		return RET_OK;
	} else if (strchr(filename, (int32_t)CAMERA_JSON_RAW_FLAG_CHAR) != NULL) {
		/* file_name is a raw json string */
		buffsize = (uint32_t)strlen(filename) + 1U;
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		buffer = (char *)malloc(buffsize);
		if(buffer == NULL) {
			cam_err("camera json %s malloc buffer %d error\n",
					json->name, buffsize);
			return -HBN_STATUS_CAM_NOMEM;
		}
		memcpy(buffer, filename, buffsize);
		is_raw = 1;
	} else {
		/* file_name is a json file name */
		filename = camera_json_filename(json->parent, filename, &new_name);
		if (filename == NULL) {
			ret = -HBN_STATUS_CAM_NOT_CONFIG;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_init;
		}

		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		ret = stat(filename, &statbuf);
		if((ret < 0) || (0 == statbuf.st_size)) {
			cam_err("camera json %s stat %d size %ld error\n", filename, ret, statbuf.st_size);
			ret = -HBN_STATUS_CAM_NOT_CONFIG;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_init;
		}
		buffsize = (uint32_t)statbuf.st_size + 1U;
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		buffer = (char *)malloc(buffsize);
		if(buffer == NULL) {
			cam_err("camera json %s malloc buffer %d error\n",
					filename, buffsize);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_init;
		}
		(void)memset(buffer, 0, buffsize);
		fp = fopen(filename,"r");
		if(fp == NULL) {
			cam_err("camera json %s open error\n", filename);
			ret = -HBN_STATUS_CAM_NOT_CONFIG;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_init_free;
		}
		ret = (int32_t)fread(buffer, (size_t)statbuf.st_size, (size_t)1, fp);
		fclose(fp);
		if (ret < 1) {
			cam_err("camera json %s read error %d\n", filename, ret);
			ret = -HBN_STATUS_CAM_NOT_CONFIG;
		}
	}
	this = cJSON_Parse((const char *)buffer);
	if(this == NULL) {
		cam_err("camera json %s parse error\n", filename);
		ret = -HBN_STATUS_CAM_JSON_PARSE_FAIL;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_json_init_free;
	}

	if (is_raw != 0) {
		cam_dbg("camera json %s raw %d parse\n", json->name, buffsize);
		json->buffer = buffer;
		json->buffsize = buffsize;
		json->root = this;
	} else {
		cam_dbg("camera json %s read %s %d parse\n", json->name, filename, buffsize);
		json->filename = filename;
		json->new_name = new_name;
		json->buffer = buffer;
		json->buffsize = buffsize;
		json->root = this;
	}

	return RET_OK;

err_json_init_free:
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(buffer);
err_json_init:
	if (new_name != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(new_name);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json node/file deinit and free to exit
 *
 * @param[in] json: the camera json node struct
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
static int32_t camera_json_deinit(camera_json_t *json)
{
	if (json == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (json->buffer != NULL) {
		cam_dbg("camera json %s parse exit\n", json->name);
		cJSON_Delete(json->root);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(json->buffer);
		if (json->new_name != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(json->new_name);
		}
	}
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file pre parse config file to json file struct
 *
 * @param[in] cfg_file: the config json file name
 * @param[out] jfile: the camera json file struct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t camera_json_file_pre(const char *cfg_file, camera_json_file_t *jfile)
{
	int32_t ret;
	int32_t done = 0;
	int32_t i;
	camera_json_t *json;
	camera_json_t *config;
	const char *config_sel;
/**
 * @var g_camera_json_deserial_names
 * the json node name string of deserial
 */
	static char g_camera_json_deserial_names[CAM_CONFIG_DESERIAL_MAX][CAMERA_JSON_NODE_NAME_LEN];
/**
 * @var g_camera_json_sensor_names
 * the json node name string of sensor(port)
 */
	static char g_camera_json_sensor_names[CAM_CONFIG_CAMERA_MAX][CAMERA_JSON_NODE_NAME_LEN];
/**
 * @var g_camera_json_attach_names
 * the json node name string of attach(port)
 */
	static char g_camera_json_attach_names[CAM_CONFIG_CAMERA_MAX][CAMERA_JSON_NODE_NAME_LEN];
/**
 * @var g_camera_json_txser_names
 * the json node name string of txser
 */
	static char g_camera_json_txser_names[CAM_CONFIG_TXSER_MAX][CAMERA_JSON_NODE_NAME_LEN];

	if ((cfg_file == NULL) || (jfile == NULL)) {
		cam_err("camera json file param invalid error\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	memset(jfile, 0, sizeof(camera_json_file_t));

	json = &jfile->root;
	json->name = cfg_file;
	ret = camera_json_init(json);
	if (ret < 0) {
		cam_err("camera json file %s root error %d\n", cfg_file, ret);
		return ret;
	}

	cam_dbg("camera json file %s parse\n", cfg_file);
	config_sel = camera_env_get(CAMENV_CONIFIG_SELECT, NULL);
	json = &jfile->config;
	json->parent = &jfile->root;
	json->name = (config_sel != NULL) ? config_sel : CAMERA_JSON_NAME_CONFIG_DEFAULT;
	ret = camera_json_init(json);
	if (ret < 0) {
		if (config_sel != NULL) {
			cam_err("camera json file %s %s=%s not found error\n",
				cfg_file, CAMENV_CONIFIG_SELECT, json->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_file_post;
		}
		config = &jfile->root;
	} else {
		if (config_sel != NULL)
			cam_info("camera json file %s %s select\n", cfg_file, json->name);
		else
			cam_dbg("camera json file %s %s select\n", cfg_file, json->name);
		config = &jfile->config;
	}

	json = &jfile->global;
	json->parent = config;
	json->name = CAMERA_JSON_NAME_GLOBAL;
	ret = camera_json_init(json);
	if (ret == RET_OK) {
		if (json->filename != NULL)
			cam_info("camera json use: %s %s\n", json->name, json->filename);
		else
			cam_dbg("camera json has: %s\n", json->name);
		json = &jfile->glo_env;
		json->parent = &jfile->global;
		json->name = CAMERA_JSON_NAME_ENV;
		ret = camera_json_init(json);
		if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_json_file_post;

		done++;
	}

	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		snprintf(g_camera_json_deserial_names[i], CAMERA_JSON_NODE_NAME_LEN, CAMERA_JSON_NAMEF_DESERIAL, i);
		json = &jfile->deserial[i];
		json->parent = config;
		json->name = (const char *)g_camera_json_deserial_names[i];
		ret = camera_json_init(json);
		if (ret == RET_OK) {
			if (json->filename != NULL)
				cam_info("camera json use: %s %s\n", json->name, json->filename);
			else
				cam_dbg("camera json has: %s\n", json->name);
			json = &jfile->des_poc[i];
			json->parent = &jfile->deserial[i];
			json->name = CAMERA_JSON_NAME_POC;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			json = &jfile->des_mipi[i];
			json->parent = &jfile->deserial[i];
			json->name = CAMERA_JSON_NAME_MIPI;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			json = &jfile->des_param[i];
			json->parent = &jfile->deserial[i];
			json->name = CAMERA_JSON_NAME_DES_PARAM;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			done++;
		}
	}

	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		snprintf(g_camera_json_sensor_names[i], CAMERA_JSON_NODE_NAME_LEN, CAMERA_JSON_NAMEF_SENSOR, i);
		json = &jfile->sensor[i];
		json->parent = config;
		json->name = (const char *)g_camera_json_sensor_names[i];
		ret = camera_json_init(json);
		if (ret == RET_OK) {
			if (json->filename != NULL)
				cam_info("camera json use: %s %s\n", json->name, json->filename);
			else
				cam_dbg("camera json has: %s\n", json->name);
			json = &jfile->sen_mipi[i];
			json->parent = &jfile->sensor[i];
			json->name = CAMERA_JSON_NAME_MIPI;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			json = &jfile->sen_param[i];
			json->parent = &jfile->sensor[i];
			json->name = CAMERA_JSON_NAME_SEN_PARAM;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			/* if attach independent? */
			snprintf(g_camera_json_attach_names[i], CAMERA_JSON_NODE_NAME_LEN, CAMERA_JSON_NAMEF_ATTACH, i);
			json = &jfile->attach[i];
			json->parent = &jfile->root;
			json->name = (const char *)g_camera_json_attach_names[i];
			ret = camera_json_init(json);
			if (ret < 0) {
				if (ret == -HBN_STATUS_CAM_INVALID_PARAMETER) {
					/* attach in sensor(port) */
					json->parent = jfile->sensor[i].parent;
					json->name = jfile->sensor[i].name;
					json->root = jfile->sensor[i].root;
				} else {
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto err_json_file_post;
				}
			}

			done++;
		}
	}

	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		snprintf(g_camera_json_txser_names[i], CAMERA_JSON_NODE_NAME_LEN, CAMERA_JSON_NAMEF_TXSER, i);
		json = &jfile->txser[i];
		json->parent = config;
		json->name = (const char *)g_camera_json_txser_names[i];
		ret = camera_json_init(json);
		if (ret == RET_OK) {
			if (json->filename != NULL)
				cam_info("camera json use: %s %s\n", json->name, json->filename);
			else
				cam_dbg("camera json has: %s\n", json->name);
			json = &jfile->txs_mipi[i];
			json->parent = &jfile->txser[i];
			json->name = CAMERA_JSON_NAME_MIPI;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			json = &jfile->txs_param[i];
			json->parent = &jfile->txser[i];
			json->name = CAMERA_JSON_NAME_TXS_PARAM;
			ret = camera_json_init(json);
			if ((ret < 0) && (ret != -HBN_STATUS_CAM_INVALID_PARAMETER))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_json_file_post;

			done++;
		}
	}

	if (done == 0) {
		cam_err("camera json file %s no valid config error\n", cfg_file);
		ret = -HBN_STATUS_CAM_NOT_CONFIG;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_json_file_post;
	}

	return RET_OK;

err_json_file_post:
	camera_json_file_post(jfile);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file post parse free all json node and exit
 *
 * @param[in] jfile: the json file struct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t camera_json_file_post(camera_json_file_t *jfile)
{
	int32_t i;
	if (jfile == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
		camera_json_deinit(&jfile->des_param[i]);
		camera_json_deinit(&jfile->des_mipi[i]);
		camera_json_deinit(&jfile->des_poc[i]);
		camera_json_deinit(&jfile->deserial[i]);
	}
	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		camera_json_deinit(&jfile->sen_param[i]);
		camera_json_deinit(&jfile->sen_mipi[i]);
		camera_json_deinit(&jfile->sensor[i]);
		camera_json_deinit(&jfile->attach[i]);
	}
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		camera_json_deinit(&jfile->txs_param[i]);
		camera_json_deinit(&jfile->txs_mipi[i]);
		camera_json_deinit(&jfile->txser[i]);
	}

	camera_json_deinit(&jfile->glo_env);
	camera_json_deinit(&jfile->global);
	camera_json_deinit(&jfile->config);
	camera_json_deinit(&jfile->root);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json parse a string node with name and default value
 *
 * @param[in] parent: the parent node
 * @param[in] name: the name of node to parse
 * @param[in] pvalue: the value string pointer to store
 * @param[in] vdef: the default value if not found
 *
 * @return 0:Success(found or not found as vdef), <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_json_parse_string(cJSON *parent, const char *name, char **pvalue, char *vdef)
{
	cJSON *this;

	if ((parent == NULL) || (name == NULL) || (pvalue == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	this = cJSON_GetObjectItem(parent, name);
	if (this == NULL) {
		*pvalue = (char *)vdef;
		return RET_OK;
	}
	if (this->valuestring == NULL) {
		cam_err("json %s value not string error\n", name);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}
	*pvalue = this->valuestring;
	// cam_dbg("%s: %s = %s\n", parent->string, name, *pvalue);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json parse a int node with name and default value, support hex string
 *
 * @param[in] parent: the parent node
 * @param[in] name: the name of node to parse
 * @param[out] pvalue: the value pointer to store
 * @param[in] vdef: the default value if not found
 *
 * @return 0:Success(found or not found as vdef), <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_json_parse_int(cJSON *parent, const char *name, int32_t *pvalue, int32_t vdef)
{
	cJSON *this;

	if ((parent == NULL) || (name == NULL) || (pvalue == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	this = cJSON_GetObjectItem(parent, name);
	if (this == NULL) {
		*pvalue = vdef;
		return RET_OK;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (this->type == cJSON_String) {
		if ((this->valuestring == NULL) || (this->valuestring[0] != '0')) {
			cam_err("json %s value not valid error\n", name);
			return -HBN_STATUS_CAM_ILLEGAL_ATTR;
		}
		errno = 0;
		*pvalue = (int32_t)strtol(this->valuestring, NULL, 0);
		if (errno != 0) {
			cam_err("strtol err, name = %s, valuestring = %s, errno=%d", name, this->valuestring, errno);
		}
	} else {
		*pvalue = this->valueint;
	}
	// cam_dbg("%s: %s = %d(0x%x)\n", parent->string, name, *pvalue, *pvalue);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json parse a int node with name and default value, support hex string and check valid
 *        the vdef will set to pvalue and return OK if not found, and vdef will not be check
 *
 * @param[in] parent: the parent node
 * @param[in] name: the name of node to parse
 * @param[out] pvalue: the value pointer to store
 * @param[in] vdef: the default value if not found
 * @param[in] min: the min valid value for check
 * @param[in] max: the max valid value for check
 *
 * @return 0:Success(found or not found as vdef and valid), <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_json_parse_int_check(cJSON *parent, const char *name, int32_t *pvalue,
			int32_t vdef, int32_t min, int32_t max)
{
	int32_t ret;
	int32_t value;

	ret = camera_json_parse_int(parent, name, &value, vdef);
	if (ret < 0)
		return ret;
	if ((value != vdef) && ((value < min) || (value > max))) {
		cam_err("%s: %s = %d out range [%d, %d] error\n",
			parent->string, name, value, min, max);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	*pvalue = value;
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json parse a int node with name and default value, support hex string and check valid if env not disable
 *        the vdef will set to pvalue and return OK if not found, and vdef will not be check
 *
 * @param[in] parent: the parent node
 * @param[in] name: the name of node to parse
 * @param[out] pvalue: the value pointer to store
 * @param[in] vdef: the default value if not found
 * @param[in] min: the min valid value for check
 * @param[in] max: the max valid value for check
 *
 * @return 0:Success(found or not found as vdef and valid), <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_json_parse_int_checkif(cJSON *parent, const char *name, int32_t *pvalue,
			int32_t vdef, int32_t min, int32_t max)
{
//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	if ((int32_t)camera_env_get_bool(CAMENV_CONFIG_NOCHECK, (int32_t)FALSE) == (int32_t)FALSE)
		return camera_json_parse_int_check(parent, name, pvalue, vdef, min, max);
	else
		return camera_json_parse_int(parent, name, pvalue, vdef);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to global env
 *
 * @param[in] jenv: the env json node struct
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
static int32_t camera_json_file_parse_global_env(camera_json_t *jenv)
{
	int32_t ret, i;
	const char *env_names[] = CAMENV_NAMES;
	char *env_value;

	if ((jenv == NULL) || (jenv->root == NULL))
		return RET_OK;

	for (i = 0; i < (int32_t)ARRAY_SIZE(env_names); i++) {
		env_value = NULL;
		ret = camera_json_parse_string(jenv->root, env_names[i], &env_value, NULL);
		if (ret < 0) {
			return ret;
		}
		if (env_value == NULL)
			continue;
		cam_jshow("%s: %s = %s\n", jenv->name, env_names[i], env_value);
		ret = camera_env_set(env_names[i], env_value);
		if (ret < 0) {
			cam_err("camera env set error, env_name = %s, env_value = %s\n", env_names[i], env_value);
			return ret;
		}
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to global config struct
 *
 * @param[in] jglo: the global json node struct
 * @param[out] gcfg: the global config sturct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t camera_json_file_parse_global_cfg(camera_json_t *jglo, camera_global_config_t *gcfg)
{
	int32_t ret, value = 0;

	if ((jglo == NULL) || (jglo->root == NULL))
		return RET_OK;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_global_parse(cname, min, max) do { \
		ret = camera_json_parse_int_checkif(jglo->root, #cname, &value, -2, (int32_t)min, (int32_t)max); \
		if (ret < 0) \
			return ret; \
		if (value >= -1) { \
			cam_jshow("%s: %s = %d(0x%x)\n", jglo->name, #cname, value, value); \
			gcfg->cname = (uint32_t)value; \
			gcfg->end_flag = GLOBAL_CONFIG_END_FLAG; \
		} \
	} while (0)

	camera_json_global_parse(init_in_seq, 0, 2);
	camera_json_global_parse(diag_disable, 0, 0x1F);
	camera_json_global_parse(diag_polling_ms, 50, CAMERA_JSON_INT_MAX);
	camera_json_global_parse(disable_link_timeout, 0, CAMERA_JSON_INT_MAX);
	camera_json_global_parse(partial_enable, 0, 1);
	camera_json_global_parse(recov_enable, 0, 1);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	camera_json_global_parse(recov_timeout, -1, CAMERA_JSON_INT_MAX);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	camera_json_global_parse(recov_retry, -1, CAMERA_JSON_INT_MAX);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file config res free
 *
 * @param[in] jcfg: the json file config struct
 * @param[in] sel: 0-all, 1-sensor, 2-deserial, 3-txser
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void camera_json_file_parse_config_free(camera_json_cfg_t *jcfg, int32_t sel)
{
	int32_t i;

	if (jcfg == NULL)
		return;

	if ((sel == 0) || (sel == 1)) {
		for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
			if (jcfg->sensor[i] != NULL) {
				if (jcfg->sensor[i]->sensor_param != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->sensor[i]->sensor_param);
					jcfg->sensor[i]->sensor_param = NULL;
				}
				if (jcfg->sensor[i]->mipi_cfg != NULL) {
					if (jcfg->sensor[i]->mipi_cfg->bypass != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
						free(jcfg->sensor[i]->mipi_cfg->bypass);
						jcfg->sensor[i]->mipi_cfg->bypass = NULL;
					}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->sensor[i]->mipi_cfg);
					jcfg->sensor[i]->mipi_cfg = NULL;
				}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(jcfg->sensor[i]);
				jcfg->sensor[i] = NULL;
			}
			jcfg->attach[i].deserial_index = -1;
			jcfg->attach[i].deserial_link = -1;
		}
	}
	if ((sel == 0) || (sel == 2)) {
		for (i = 0; i < CAM_CONFIG_DESERIAL_MAX; i++) {
			if (jcfg->deserial[i] != NULL) {
				if (jcfg->deserial[i]->deserial_param != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->deserial[i]->deserial_param);
					jcfg->deserial[i]->deserial_param = NULL;
				}
				if (jcfg->deserial[i]->poc_cfg != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->deserial[i]->poc_cfg);
					jcfg->deserial[i]->poc_cfg = NULL;
				}
				if (jcfg->deserial[i]->mipi_cfg != NULL) {
					if (jcfg->deserial[i]->mipi_cfg->bypass != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
						free(jcfg->deserial[i]->mipi_cfg->bypass);
						jcfg->deserial[i]->mipi_cfg->bypass = NULL;
					}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->deserial[i]->mipi_cfg);
					jcfg->deserial[i]->mipi_cfg = NULL;
				}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(jcfg->deserial[i]);
				jcfg->deserial[i] = NULL;
			}
		}
	}
	if ((sel == 0) || (sel == 3)) {
		for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
			if (jcfg->txser[i] != NULL) {
				if (jcfg->txser[i]->txser_param != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->txser[i]->txser_param);
					jcfg->txser[i]->txser_param = NULL;
				}
				if (jcfg->txser[i]->mipi_cfg != NULL) {
					if (jcfg->txser[i]->mipi_cfg->bypass != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
						free(jcfg->txser[i]->mipi_cfg->bypass);
						jcfg->txser[i]->mipi_cfg->bypass = NULL;
					}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(jcfg->txser[i]->mipi_cfg);
					jcfg->txser[i]->mipi_cfg = NULL;
				}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(jcfg->txser[i]);
				jcfg->txser[i] = NULL;
			}
		}
	}
	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get string index from string array
 *
 * @param[in] array: the string array to find from
 * @param[in] size: the array size
 * @param[in] find: the stirng to find
 *
 * @return >=0:Success-the index of array found, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_json_string_array_find(const char **array, int32_t size, const char *find)
{
	int32_t ret = -HBN_STATUS_CAM_NOT_SUPPORT;
	int32_t i;

	if ((array == NULL) || (size == 0) || (find == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	for (i = 0; i < size; i++) {
		if (strcmp(array[i], find) == 0) {
			ret = i;
			break;
		}
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse mipi param as uint32_t array
 *
 * @param[in] param: the param json node
 * @param[in] names: the param name string array
 * @param[in] size: the name string array size
 * @param[out] array: the param value array to store
 *
 * @return >0:the valid param bit mask, 0:no valid param
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t camera_json_file_parse_mipi_param(cJSON *param, const char **names, int32_t size, uint32_t *array)
{
	int32_t ret, value = -1;
	int32_t i, x, array_size;
	uint64_t ex_mask = 0UL;
	cJSON *pname, *pvalue, *pnode;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (param->type == cJSON_Array) {
		/* param as: { name: {...}, value:{...} } */
		pname = cJSON_GetObjectItem(param, "name");
		pvalue = cJSON_GetObjectItem(param, "value");
		if ((pname != NULL) && (pvalue != NULL)) {
			array_size = cJSON_GetArraySize(pname);
			for(i = 0; i < array_size; i++) {
				pnode = cJSON_GetArrayItem(pname, i);
				if (pnode == NULL)
					continue;
				x = camera_json_string_array_find(names, size, pnode->valuestring);
				if (x < 0) {
					cam_warn("%s: param %s not support ignore\n",
						param->string, pnode->valuestring);
					continue;
				}
				pnode = cJSON_GetArrayItem(pvalue, i);
				if (pnode == NULL) {
					cam_warn("%s: param %s no value ignore\n",
						param->string, names[x]);
					continue;
				}
				array[x] = (uint32_t)pnode->valueint;
				ex_mask |= ((0x1UL) << (uint32_t)x);
			}
		}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	} else if (param->type == cJSON_Object) {
		/* param as: { name: value, ... } */
		for (x = 0; x < size; x++) {
			ret = camera_json_parse_int_check(param, names[x], &value, -1, 0, (int32_t)CAMERA_JSON_INT_MAX);
			if (ret < 0)
				return (uint64_t)ret;
			if (value < 0)
				continue;
			array[x] = (uint32_t)value;
			ex_mask |= ((0x1UL) << (uint32_t)x);
		}
	} else {
		//No action required
	}

	return ex_mask;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse mipi dev bypass config
 *
 * @param[in] bdev: the dev base json node
 * @param[in] dev: the dev config json node
 * @param[in] pdev: the dev param json node
 * @param[out] bypass: the dev bypass config struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t camera_json_file_parse_mipi_bypass(cJSON *bdev, cJSON *dev, cJSON *pdev, mipi_bypass_t *bypass)
{
	int32_t ret, value = 0;
	mipi_dev_cfg_t *tcfg = &bypass->tx_attr;
	const char *dev_params[] = MIPI_DEV_PARAM_STRINGS;
	uint32_t *ex_array;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_tx_parse_do(r, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif(r, #cname, &value, -1, (int32_t)min, (int32_t)max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (r)->string, #cname, value, value); \
			(t)->sname = (uint16_t)value; \
		} \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_tx_parse_vc(r, t, cname, sname, i, min, max) do { \
		ret = camera_json_parse_int_checkif(r, #cname, &value, -1, (int32_t)(min), (int32_t)(max)); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (r)->string, #cname, value, value); \
			(t)->sname[i] = (uint16_t)value; \
		} \
	} while(0)

#define camera_json_txbase_parse_x(cname, sname, min, max) \
		camera_json_tx_parse_do(bdev, tcfg, cname, sname, min, max)
#define camera_json_txadd_parse_x(cname, sname, min, max) \
		camera_json_tx_parse_do(dev, tcfg, cname, sname, min, max)
#define camera_json_txadd_parse_vc(cname, sname, i, min, max) \
		camera_json_tx_parse_vc(dev, tcfg, cname, sname, i, min, max)
#define camera_json_txbase_parse(cname, min, max) \
		camera_json_tx_parse_do(bdev, tcfg, cname, cname, min, max)
#define camera_json_txadd_parse(cname, min, max) \
		camera_json_tx_parse_do(dev, tcfg, cname, cname, min, max)

	/* reset config */
	memset(bypass, 0, sizeof(mipi_bypass_t));
	/* get dev config */
	camera_json_txbase_parse(lane, 0, 4);
	camera_json_txbase_parse(datatype, 0, 0x13f);
	camera_json_txbase_parse(fps, 0, 120);
	camera_json_txbase_parse(mclk, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txbase_parse(mipiclk, 0, 10000);
	camera_json_txbase_parse(width, 0, 8192);
	camera_json_txbase_parse(height, 0, 4096);
	camera_json_txbase_parse(linelenth, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txbase_parse(framelenth, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txbase_parse(settle, 0, 127);
	camera_json_txadd_parse(vpg, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txadd_parse(ipi_lines, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txadd_parse_x(vc_num, channel_num, 0, 4);
	camera_json_txadd_parse_vc(vc0_index, channel_sel, 0, 0, 3);
	camera_json_txadd_parse_vc(vc1_index, channel_sel, 1, 0, 3);
	camera_json_txadd_parse_vc(vc2_index, channel_sel, 2, 0, 3);
	camera_json_txadd_parse_vc(vc3_index, channel_sel, 3, 0, 3);
	camera_json_txadd_parse(idi_enable, 0, 1);
	if ((value < 0) && (tcfg->vpg == 0U) && (tcfg->ipi_lines == 0U)) {
		tcfg->idi_enable = 1;
		cam_jshow("%s: %s = %d(auto)\n", dev->string, "idi_enable", tcfg->idi_enable); \
	}
	camera_json_txadd_parse(rx_select, 0, 5);
	if ((value < 0) && (tcfg->idi_enable != 0)) {
		tcfg->rx_select = CAMERA_JSON_SHORT_MAX;
	}
	camera_json_txadd_parse(vc_mask, 0, 0xF);
	camera_json_txadd_parse(frameid_enable, 0, 1);
	camera_json_txadd_parse_vc(frameid_vc0, frameid_vc, 0, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txadd_parse_vc(frameid_vc1, frameid_vc, 1, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txadd_parse_vc(frameid_vc2, frameid_vc, 2, 0, CAMERA_JSON_SHORT_MAX);
	camera_json_txadd_parse_vc(frameid_vc3, frameid_vc, 3, 0, CAMERA_JSON_SHORT_MAX);

	/* get dev param */
	if (pdev != NULL) {
		ex_array = (uint32_t *)&bypass->tx_attr_ex;
		bypass->tx_ex_mask = camera_json_file_parse_mipi_param(pdev, dev_params, (int32_t)ARRAY_SIZE(dev_params), ex_array);
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file paras mipi config
 *
 * @param[in] jmipi: the mipi json node struct to parse
 * @param[in] mipi_cfg: the mipi config struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t camera_json_file_parse_mipi_cfg(camera_json_t *jmipi, mipi_config_t *mipi_cfg)
{
	int32_t ret, value = 0;
	mipi_host_cfg_t *rcfg = &mipi_cfg->rx_attr;
	mipi_bypass_t *bypass;
	cJSON *root, *base, *bhost = NULL, *bdev = NULL, *host, *dev;
	cJSON *param, *phost = NULL, *pdev = NULL;
	int32_t rx_done = 0, tx_done = 0;
	const char *host_params[] = MIPI_HOST_PARAM_STRINGS;
	uint32_t *ex_array;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_rx_parse_do(r, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif(r, #cname, &value, -1, (int32_t)min, (int32_t)max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (r)->string, #cname, value, value); \
			(t)->sname = (uint16_t)value; \
		} \
	} while(0)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_rx_parse_vc(r, t, cname, sname, i, min, max) do { \
		ret = camera_json_parse_int_checkif(r, #cname, &value, -1, min, max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (r)->string, #cname, value, value); \
			(t)->sname[value] = (uint16_t)i; \
		} \
	} while(0)

#define camera_json_rxbase_parse_x(cname, sname, min, max) \
		camera_json_rx_parse_do(bhost, rcfg, cname, sname, min, max)
#define camera_json_rxadd_parse_x(cname, sname, min, max) \
		camera_json_rx_parse_do(host, rcfg, cname, sname, min, max)
#define camera_json_rxadd_parse_vc(cname, sname, i, min, max) \
		camera_json_rx_parse_vc(host, rcfg, cname, sname, i, min, max)
#define camera_json_rxbase_parse(cname, min, max) \
		camera_json_rx_parse_do(bhost, rcfg, cname, cname, min, max)

	/* reset config */
	memset(mipi_cfg, 0, sizeof(mipi_config_t));
	if (jmipi->root == NULL) {
		/* mipi set as disable */
		cam_jshow("%s: %s\n", jmipi->name, (jmipi->filename != NULL) ? jmipi->filename : CAMERA_JSON_RAW_DISABLE);
		mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;
		return RET_OK;
	}
	/* get root */
	root = cJSON_GetObjectItem(jmipi->root, "mipi");
	if (root == NULL) {
		/* support { mipi: {} } */
		root = jmipi->root;
	}
	/* get nodes */
	base = cJSON_GetObjectItem(root, "base");
	host = cJSON_GetObjectItem(root, "host");
	if (base == NULL) {
		if (host != NULL) {
			/* support { host: { host_base: { base_configs} } } */
			bhost = cJSON_GetObjectItem(host, "host_base");
			/* support { host: { base_configs } } */
			if (bhost == NULL)
				bhost = host;
		}
	} else {
		/* support { base: { base_configs } } */
		bhost = base;
	}
	dev = cJSON_GetObjectItem(root, "dev");
	if (dev != NULL) {
		/* support { dev: { dev_base: { base_configs } } } */
		bdev = cJSON_GetObjectItem(dev, "dev_base");
		if (bdev == NULL) {
			/* support { base: { base_configs } } */
			if (base == NULL)
				bdev = dev;
			/* support { dev: { base_configs } } */
			else
				bdev = base;
		}
	} else {
		/* support { base: { base_configs } } */
		bdev = base;
	}
	param = cJSON_GetObjectItem(root, "param");
	if (param != NULL) {
		/* support { param: { host: { parms_configs } } } */
		phost = cJSON_GetObjectItem(param, "host");
		/* support { param: { dev: { parms_configs } } } */
		pdev = cJSON_GetObjectItem(param, "dev");
	} else {
		/* support { host: { param: { parms_configs } } } */
		if (host != NULL)
			phost = cJSON_GetObjectItem(host, "param");
		/* support { dev: { param: { parms_configs } } } */
		if (dev != NULL)
			pdev = cJSON_GetObjectItem(dev, "param");
	}
	/* get host config */
	if ((bhost != NULL) && (host != NULL)) {
		/* if enable ? */
		ret = camera_json_parse_int_checkif(host, "enable", &value, -1, 0, 1);
		if (ret < 0)
			return ret;
		cam_jshow("%s: %s = %d(0x%x)\n", host->string, "enable", value, value); \
		mipi_cfg->rx_enable = value;
		if (value > 0) {
			camera_json_rxbase_parse(phy, 0, 1);
			if (value < 0)
				rcfg->phy = CAMERA_JSON_SHORT_MAX;
			camera_json_rxbase_parse(lane, 0, ((rcfg->phy == 1U) ? 3 : 4));
			camera_json_rxbase_parse(datatype, 0, 0x13f);
			camera_json_rxbase_parse(fps, 0, 120);
			camera_json_rxbase_parse(mclk, 0, CAMERA_JSON_INT_MAX);
			/* mclk fix default value for leagcy */
			if (value < 0)
				rcfg->mclk = 24;
			camera_json_rxbase_parse(mipiclk, 0, ((rcfg->phy == 1U) ? 23940 : 18000));
			camera_json_rxbase_parse(width, 0, 8192);
			camera_json_rxbase_parse(height, 0, 4096);
			camera_json_rxbase_parse(linelenth, 0, CAMERA_JSON_SHORT_MAX);
			camera_json_rxbase_parse(framelenth, 0, CAMERA_JSON_SHORT_MAX);
			camera_json_rxbase_parse(settle, 0, 127);
			camera_json_rxbase_parse(ppi_pg, 0, CAMERA_JSON_SHORT_MAX);
			camera_json_rxadd_parse_x(hsa, hsaTime, 0, 4095);
			camera_json_rxadd_parse_x(hbp, hbpTime, 0, 4095);
			camera_json_rxadd_parse_x(hsd, hsdTime, 0, 4095);
			camera_json_rxadd_parse_x(vc_num, channel_num, 0, 4);
			camera_json_rxadd_parse_vc(vc0_index, channel_sel, 0, 0, 3);
			camera_json_rxadd_parse_vc(vc1_index, channel_sel, 1, 0, 3);
			camera_json_rxadd_parse_vc(vc2_index, channel_sel, 2, 0, 3);
			camera_json_rxadd_parse_vc(vc3_index, channel_sel, 3, 0, 3);

			/* get host param */
			if (phost != NULL) {
				ex_array = (uint32_t *)&mipi_cfg->rx_attr_ex;
				mipi_cfg->rx_ex_mask = camera_json_file_parse_mipi_param(phost, host_params, (int32_t)ARRAY_SIZE(host_params), ex_array);
			}
			rx_done = 1;
		}
	}
	/* get dev(bypass) config */
	if ((bdev != NULL) && (dev != NULL)) {
		/* if enable ? */
		ret = camera_json_parse_int_checkif(dev, "enable", &value, -1, 0, CAM_CONFIG_TX_MAX + 1);
		if (ret < 0)
			return ret;
		cam_jshow("%s: %s = %d(0x%x)\n", dev->string, "enable", value, value); \
		if (value > 0) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			bypass = malloc(sizeof(mipi_bypass_t));
			if (bypass == NULL) {
				cam_err("%s: bypass %d config malloc error\n", dev->string, value - 1);
				return -HBN_STATUS_CAM_NOMEM;
			}
			ret = camera_json_file_parse_mipi_bypass(bdev, dev, pdev, bypass);
			if (ret < 0) {
				cam_err("%s: bypass %d parse error %d\n", dev->string, value - 1, ret);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(bypass);
				return ret;
			}
			bypass->tx_index = value - 1;
			bypass->end_flag = MIPI_BYPASS_END_FLAG;
			mipi_cfg->bypass = bypass;

			tx_done = 1;
		}
	}
	mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;

	cam_info("%s: parse %s rx %s tx done\n", jmipi->name, (rx_done != 0) ? "with" : "no",
		(tx_done != 0) ? "bypass" : "no");
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse sensor config
 *
 * @param[in] jsen: the sensor json node struct
 * @param[in] jmipi: the mipi json node struct
 * @param[in] jparam: the sensor param json node struct
 * @param[in] jattach: the sensor attach json node struct
 * @param[out] cam_cfg: the camera config struct to store
 * @param[out] attach: the camera attach config struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t camera_json_file_parse_sensor_cfg(camera_json_t *jsen, camera_json_t *jmipi, camera_json_t *jparam,
			camera_json_t *jattach, camera_config_t *cam_cfg, camera_json_attach_t *attach)
{
	int32_t ret, value = 0;
	char *svalue = NULL;
	void *sensor_param = NULL;
	char *param_buff, *psep;
	uint32_t param_size = 0U;
	int32_t param_buff_needfree = 0;
	mipi_config_t *mipi_cfg = NULL;
	camera_json_t *up = jsen->parent;
	cJSON *pnode, *parray;
	uint32_t cindex = 0U;
	const char *config_name[B_CONFIG_INDEX_MAX] = CONFIG_INDEX_BNAME;
	int32_t i, j, array_size;
	int64_t n = 0;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_sensor_parse_def_do(p, t, cname, sname, def, min, max) do { \
		ret = camera_json_parse_int_checkif((p)->root, #cname, &value, def, (int32_t)min, (int32_t)max); \
		if (ret < 0) \
			return ret; \
		if (value >= ((def) + 1)) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (p)->name, #cname, value, value); \
			(t)->sname = (uint32_t)value; \
		} \
	} while(0)
#define camera_json_sensor_parse_do(p, t, cname, sname, min, max) \
		camera_json_sensor_parse_def_do(p, t, cname, sname, -1, min, max)
#define camera_json_sensor_parse_x(cname, sname, min, max) \
		camera_json_sensor_parse_do(jsen, cam_cfg, cname, sname, min, max)
#define camera_json_sensor_parse(cname, min, max) \
		camera_json_sensor_parse_do(jsen, cam_cfg, cname, cname, min, max)
#define camera_json_sensor_parse_s(cname, min, max) \
		camera_json_sensor_parse_def_do(jsen, cam_cfg, cname, cname, (min-1), min, max)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_sensor_parse_attach_do(p, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif((p)->root, #cname, &value, -1, min, max); \
		if (ret < 0) \
			goto err_parse_sensor_attach; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (p)->name, #cname, value, value); \
			(t)->sname = value; \
		} \
	} while(0)

	/* reset config */
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* sensor base config */
	ret = camera_json_parse_string(jsen->root, "sensor_name", &svalue, NULL);
	if (ret < 0)
		return ret;
	if (svalue == NULL) {
		cam_err("%s: sensor_name not found error\n", jsen->name);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}
	cam_jshow("%s: %s = %s\n", jsen->name, "sensor_name", svalue);
	strncpy(cam_cfg->name, svalue, sizeof(cam_cfg->name) - (uint64_t)1);
	/* sensor add config */
	camera_json_sensor_parse_x(sensor_addr, addr, 0, 0xFF);
	camera_json_sensor_parse(isp_addr, 0, 0xFF);
	camera_json_sensor_parse(eeprom_addr, 0, 0xFF);
	camera_json_sensor_parse(serial_addr, 0, 0xFF);
	camera_json_sensor_parse(sensor_mode, 1, 5);
	camera_json_sensor_parse(sensor_clk, 0, CAMERA_JSON_INT_MAX);
	camera_json_sensor_parse(gpio_enable, 0, 0x1F);
	camera_json_sensor_parse(gpio_level, 0, 0xF);
	camera_json_sensor_parse(bus_select, 0, 1);
	camera_json_sensor_parse(bus_timeout, 0, 10000);
	camera_json_sensor_parse(fps, 0, 120);
	camera_json_sensor_parse(width, 0, 8192);
	camera_json_sensor_parse(height, 0, 4096);
	camera_json_sensor_parse(format, 0, CAMERA_JSON_INT_MAX);
	camera_json_sensor_parse(flags, 0, CAMERA_JSON_INT_MAX);
	camera_json_sensor_parse(extra_mode, 0, CAMERA_JSON_INT_MAX);
	pnode = cJSON_GetObjectItem(jsen->root, "config_index");
	if (pnode != NULL) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (pnode->type == cJSON_Object) {
			/* "config_index": { "bit_name": 0/1, ... } */
			for (i = 0; i < (int32_t)B_CONFIG_INDEX_MAX; i++) {
				ret = camera_json_parse_int_checkif(pnode, config_name[i], &value, 0, 0, 1);
				if (ret < 0)
					return ret;
				if (value > 0) {
					cam_jshow("%s: %s[%d:%s] = %d\n", jsen->name,
						pnode->string, i, config_name[i], value);
					cindex |= BIT(i);
				}
			}
			cam_jshow("%s: %s = %d(0x%x)\n", jsen->name,
				pnode->string, cindex, cindex);
			cam_cfg->config_index = cindex;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		} else if (pnode->type == cJSON_Array) {
			parray = pnode;
			array_size = cJSON_GetArraySize(parray);
			array_size = (array_size < (int32_t)B_CONFIG_INDEX_MAX) ? array_size : (int32_t)B_CONFIG_INDEX_MAX;
			for (i = 0; i < array_size; i++) {
				pnode = cJSON_GetArrayItem(parray, i);
				if (pnode != NULL) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					if (pnode->type == cJSON_String) {
						/* "config_index": [ "bit_name","bit_name", ... ] */
						for (j = 0; j < (int32_t)B_CONFIG_INDEX_MAX; j++) {
							if (strcasecmp(config_name[j], pnode->valuestring) == 0) {
								cam_jshow("%s: %s[%d:%s] = b%d\n", jsen->name,
									parray->string, i, config_name[j], j);
								cindex |= BIT(j);
								break;
							}
						}
						if (j == (int32_t)B_CONFIG_INDEX_MAX) {
							cam_warn("%s: %s[%d:%s] = invalid\n", jsen->name,
								parray->string, i, pnode->valuestring);
						}
					} else
						/* "config_index": [ bit_num,bit_num, ... ] */
						if ((pnode->valueint >= 0) && (pnode->valueint < (int32_t)B_CONFIG_INDEX_MAX)) {
							cam_jshow("%s: %s[%d:%s] = b%d\n", jsen->name,
								parray->string, i, config_name[pnode->valueint], pnode->valueint);
							cindex |= BIT(pnode->valueint);
						} else {
							cam_warn("%s: %s[%d:%d] = invalid\n", jsen->name,
								parray->string, i, pnode->valueint);
						}
					}
			}
			cam_jshow("%s: %s = %d(0x%x)\n", jsen->name,
				parray->string, cindex, cindex);
			cam_cfg->config_index = cindex;
		} else {
			/* "config_index": value */
			camera_json_sensor_parse(config_index, 0, CAMERA_JSON_INT_MAX);
		}
	}
	camera_json_sensor_parse(iparam_mode, 0, 1);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	camera_json_sensor_parse_s(ts_compensate, -1000000, 1000000);
	/* sensor calib config */
	ret = camera_json_parse_string(jsen->root, "calib_lname", &svalue, NULL);
	if (ret < 0)
		return ret;
	if (svalue != NULL) {
		if (svalue[0] == '.') {
			/* support . as relative path of json */
			while ((up != NULL) && (up->buffer == NULL)) {
				up = up->parent;
			}
			if (up != NULL) {
				psep = strrchr(up->name, (int32_t)'/');
				if (psep != NULL) {
					n = psep - up->name + 1;
					memcpy(cam_cfg->calib_lname, up->name, (uint64_t)n);
				}
			}
		}
		strncpy(&cam_cfg->calib_lname[n], svalue, sizeof(cam_cfg->calib_lname) - (uint64_t)n - (uint64_t)1);
		if (n > 0)
			cam_jshow("%s: %s = %s (%s)\n", jsen->name, "calib_lname", svalue, cam_cfg->calib_lname);
		else
			cam_jshow("%s: %s = %s\n", jsen->name, "calib_lname", svalue);
	}
	/* sensor mipi config */
	if ((jmipi->root != NULL) || (jmipi->filename != NULL)) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		mipi_cfg = malloc(sizeof(mipi_config_t));
		if (mipi_cfg == NULL) {
			cam_err("%s: mipi config malloc error\n", jsen->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_sensor_out;
		}
		ret = camera_json_file_parse_mipi_cfg(jmipi, mipi_cfg);
		if (ret < 0) {
			cam_err("%s: mipi config parse error\n", jsen->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_sensor_cfg;
		}
	}
	/* sensor param config */
	if (jparam->root != NULL) {
		if ((jparam->buffer != NULL) && (jparam->buffsize > 0U)) {
			param_buff = jparam->buffer;
			param_size = jparam->buffsize;
		} else {
			param_buff = cJSON_Print(jparam->root);
			if (param_buff != NULL) {
				param_buff_needfree = 1;
				param_size = (uint32_t)strlen(param_buff) + 1U;
			}
		}
		if (param_size != 0U)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			sensor_param = malloc(param_size);
		if (sensor_param == NULL) {
			cam_err("%s: sensor_param malloc %d error\n", jsen->name, param_size);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_sensor_cfg;
		}
		cam_jshow("%s: %s = %d chars\n", jsen->name, jparam->root->string, param_size);
		memcpy(sensor_param, (void*)param_buff, param_size);
		if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(param_buff);
	}
	/* sensor attach config */
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	camera_json_sensor_parse_attach_do(jattach, attach, deserial_index, deserial_index, 0, CAM_CONFIG_DESERIAL_MAX - 1);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	camera_json_sensor_parse_attach_do(jattach, attach, deserial_port, deserial_link, 0, (int32_t)CAMERA_DES_LINKMAX - 1);
	/* done */
	cam_cfg->mipi_cfg = mipi_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	cam_cfg->sensor_param = sensor_param;
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;

	cam_info("%s: parse %s 0x%02x done\n", jsen->name, cam_cfg->name, cam_cfg->addr);
	return ret;

err_parse_sensor_attach:
	if (sensor_param != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(sensor_param);
err_parse_sensor_cfg:
	if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(param_buff);
	if (mipi_cfg != NULL) {
		if (mipi_cfg->bypass != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(mipi_cfg->bypass);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(mipi_cfg);
	}
err_parse_sensor_out:
	attach->deserial_index = -1;
	attach->deserial_link = -1;

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to sensor config structs
 *
 * @param[in] jfile: the json file struct
 * @param[out] jcfg: the json config sturct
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
static int32_t camera_json_file_parse_sensor(camera_json_file_t *jfile, camera_json_cfg_t *jcfg)
{
	int32_t i, ret = 0;
	camera_json_t *jsen;
	camera_json_t *jmipi;
	camera_json_t *jparam;
	camera_json_t *jattach;
	camera_config_t *cam_cfg = NULL;
       	camera_json_attach_t *attach;
	int32_t des_attach[CAM_CONFIG_DESERIAL_MAX][CAMERA_DES_LINKMAX] = { 0 };

	if ((jfile == NULL) || (jcfg == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	for (i = 0; i < CAM_CONFIG_CAMERA_MAX; i++) {
		jsen = &jfile->sensor[i];
		/* init attach as invalid */
		attach = &jcfg->attach[i];
		attach->deserial_index = -1;
		attach->deserial_link = -1;
		/* sensor node is exist ? */
		if (jsen->root == NULL)
			continue;
		/* config struct malloc */
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		cam_cfg = malloc(sizeof(camera_config_t));
		if (cam_cfg == NULL) {
			cam_err("%s malloc config struct error\n", jsen->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_sensor;
		}
		/* do config parse */
		jmipi = &jfile->sen_mipi[i];
		jparam = &jfile->sen_param[i];
		jattach = &jfile->attach[i];
		ret = camera_json_file_parse_sensor_cfg(jsen, jmipi, jparam, jattach, cam_cfg, attach);
		if (ret < 0) {
			cam_err("%s parse error\n", jsen->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_sensor;
		}
		/* check attach valid? */
		if ((attach->deserial_index >= 0) && (attach->deserial_link >= 0)) {
			if ((attach->deserial_index >= (int32_t)CAM_CONFIG_DESERIAL_MAX) ||
				(attach->deserial_link >= (int32_t)CAMERA_DES_LINKMAX)) {
				cam_err("%s parse deserial_index %d deserial_link %d error\n",
					jsen->name, attach->deserial_index, attach->deserial_link);
				ret = -HBN_STATUS_CAM_ILLEGAL_ATTR;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_parse_sensor;
			}
			if (des_attach[attach->deserial_index][attach->deserial_link] != 0) {
				cam_err("%s parse deserial_index %d deserial_link %d conflict with " CAMERA_JSON_NAMEF_SENSOR "\n",
					jsen->name, attach->deserial_index, attach->deserial_link,
					des_attach[attach->deserial_index][attach->deserial_link] - 1);
				ret = -HBN_STATUS_CAM_ILLEGAL_ATTR;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_parse_sensor;
			}
			des_attach[attach->deserial_index][attach->deserial_link] = (i + 1);
		}
		jcfg->sensor[i] = cam_cfg;
	}

	return ret;

err_parse_sensor:
	if (cam_cfg != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(cam_cfg);
	camera_json_file_parse_config_free(jcfg, 1);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file paras poc config
 *
 * @param[in] jpoc: the poc json node struct to parse
 * @param[in] poc_cfg: the poc config struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t camera_json_file_parse_poc_cfg(camera_json_t *jpoc, poc_config_t *poc_cfg)
{
	int32_t ret, value = 0;
	char *svalue;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_poc_parse_do(p, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif((p)->root, #cname, &value, -1, min, max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (p)->name, #cname, value, value); \
			(t)->sname = (uint16_t)value; \
		} \
	} while(0)

#define camera_json_poc_parse_x(cname, sname, min, max) \
		camera_json_poc_parse_do(jpoc, poc_cfg, cname, sname, min, max)
#define camera_json_poc_parse(cname, min, max) \
		camera_json_poc_parse_do(jpoc, poc_cfg, cname, cname, min, max)

	/* reset config */
	memset(poc_cfg, 0, sizeof(poc_config_t));
	/* poc base config */
	ret = camera_json_parse_string(jpoc->root, "poc_name", &svalue, NULL);
	if (ret < 0)
		return ret;
	if (svalue == NULL) {
		/* poc_name allow not set with config set only for inside */
		cam_dbg("%s: poc_name not set as inside\n", jpoc->name);
	} else {
		cam_jshow("%s: %s = %s\n", jpoc->name, "poc_name", svalue);
		strncpy(poc_cfg->name, svalue, sizeof(poc_cfg->name) - (uint64_t)1);
	}
	/* poc add config */
	camera_json_poc_parse_x(poc_addr, addr, 0, 0xFF);
	camera_json_poc_parse(gpio_enable, 0, 0x1FF);
	camera_json_poc_parse(gpio_level, 0, 0xFF);
	camera_json_poc_parse(poc_map, 0, 0x3333);
	camera_json_poc_parse(power_delay, 0, 10000);
	camera_json_poc_parse(bus_select, 0, 1);
	camera_json_poc_parse(poc_mode, 0, CAMERA_JSON_INT_MAX);
	/* done */
	poc_cfg->end_flag = POC_CONFIG_END_FLAG;
	cam_info("%s: parse %s bus_select %d 0x%02x done\n", jpoc->name, poc_cfg->name, poc_cfg->bus_select, poc_cfg->addr);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse deserial config
 *
 * @param[in] jdes: the deserial json node struct
 * @param[in] jpoc: the poc json node struct
 * @param[in] jmipi: the mipi json node struct
 * @param[in] jparam: the deserial param json node struct
 * @param[out] des_cfg: the deserial config struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t camera_json_file_parse_deserial_cfg(camera_json_t *jdes, camera_json_t *jpoc, camera_json_t *jmipi,
			camera_json_t *jparam, deserial_config_t *des_cfg)
{
	int32_t ret, value = 0;
	char *svalue = NULL;
	void *deserial_param = NULL;
	char *param_buff;
	uint32_t param_size = 0U;
	int32_t param_buff_needfree = 0;
	mipi_config_t *mipi_cfg = NULL;
	poc_config_t *poc_cfg = NULL;
	int32_t i, array_size;
	cJSON *parray, *pnode, *pfun;
	const char* des_mfp_names[] = {
		"trig0", "trig1", "trig2", "trig3",
		"camerr0", "camerr1", "camerr2", "camerr3",
		"errb", "lock" };

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_deserial_parse_do(p, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif((p)->root, #cname, &value, -1, (int32_t)min, (int32_t)max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (p)->name, #cname, value, value); \
			(t)->sname = (uint32_t)value; \
		} \
	} while(0)
#define camera_json_deserial_parse_x(cname, sname, min, max) \
		camera_json_deserial_parse_do(jdes, des_cfg, cname, sname, min, max)
#define camera_json_deserial_parse(cname, min, max) \
		camera_json_deserial_parse_do(jdes, des_cfg, cname, cname, min, max)
#define camera_json_deserial_mfp_parse_do(p, j, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif(j, cname, &value, -1, min, max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: mfp[%d:%s] = %d(0x%x)\n", p->name, sname, cname, value, value); \
			t->gpio_mfp[sname] = (uint8_t)value; \
		} \
	} while(0)
#define camera_json_deserial_mfp_parse(j, sname) \
		camera_json_deserial_mfp_parse_do(jdes, j, des_cfg, des_mfp_names[sname], sname, 0, (int32_t)CAMERA_DES_MFPMAX - 1)

	/* reset config */
	memset(des_cfg, 0, sizeof(deserial_config_t));
	/* deserial base config */
	ret = camera_json_parse_string(jdes->root, "deserial_name", &svalue, NULL);
	if (ret < 0)
		return ret;
	if (svalue == NULL) {
		cam_err("%s: deserial_name not found error\n", jdes->name);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}
	cam_jshow("%s: %s = %s\n", jdes->name, "deserial_name", svalue);
	strncpy(des_cfg->name, svalue, sizeof(des_cfg->name) - (uint64_t)1);
	/* deserial add config */
	camera_json_deserial_parse_x(deserial_addr, addr, 0, 0xFF);
	camera_json_deserial_parse(gpio_enable, 0, 0x1FFF);
	camera_json_deserial_parse(gpio_level, 0, 0xFFF);
	pfun = cJSON_GetObjectItem(jdes->root, "gpio_mfp");
	for (i = 0; i < (int32_t)CAMERA_DES_GPIO_MAX; i++)
		des_cfg->gpio_mfp[i] = (uint8_t)CAMERA_DES_MFPMAX;
	if (pfun != NULL) {
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_TRIG0);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_TRIG1);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_TRIG2);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_TRIG3);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_CAMERR0);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_CAMERR1);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_CAMERR2);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_CAMERR3);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_ERRB);
		camera_json_deserial_mfp_parse(pfun, (uint32_t)CAMERA_DES_GPIO_LOCK);
	} else {
		pfun = cJSON_GetObjectItem(jdes->root, "deserial_gpio");
		if (pfun != NULL) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (pfun->type == cJSON_Array) {
				parray = pfun;
				array_size = cJSON_GetArraySize(parray);
				array_size = (array_size < (int32_t)CAMERA_DES_GPIO_LOCK) ? array_size : (int32_t)CAMERA_DES_GPIO_LOCK;
				for (i = 0; i < array_size; i++) {
					pnode = cJSON_GetArrayItem(parray, i);
					if (pnode != NULL) {
						des_cfg->gpio_mfp[i] = (uint8_t)pnode->valueint;
						cam_jshow("%s: %s[%d:%s] = %d\n", jdes->name,
							parray->string, i, des_mfp_names[i], des_cfg->gpio_mfp[i]);
					}
				}
			} else {
				parray = cJSON_GetObjectItem(pfun, "trig_pin");
				if (parray != NULL) {
					array_size = cJSON_GetArraySize(parray);
					array_size = (array_size < 4) ? array_size : 4;
					for (i = 0; i < array_size; i++) {
						pnode = cJSON_GetArrayItem(parray, i);
						if (pnode != NULL) {
							des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_TRIG0 + i] = (uint8_t)pnode->valueint;
							cam_jshow("%s: %s[%d:%s] = %d\n", jdes->name,
								parray->string, i, des_mfp_names[(int32_t)CAMERA_DES_GPIO_TRIG0 + i],
								des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_TRIG0 + i]);
						}
					}
				}
				parray = cJSON_GetObjectItem(pfun, "camerr_pin");
				if (parray != NULL) {
					array_size = cJSON_GetArraySize(parray);
					array_size = (array_size < 4) ? array_size : 4;
					for (i = 0; i < array_size; i++) {
						pnode = cJSON_GetArrayItem(parray, i);
						if (pnode != NULL) {
							des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_CAMERR0 + i] = (uint8_t)pnode->valueint;
							cam_jshow("%s: %s[%d:%s] = %d\n", jdes->name,
								parray->string, i, des_mfp_names[(int32_t)CAMERA_DES_GPIO_CAMERR0 + i],
								des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_CAMERR0 + i]);
						}
					}
				}
				pnode = cJSON_GetObjectItem(pfun, "errb_pin");
				if (pnode != NULL) {
					des_cfg->gpio_mfp[(uint32_t)CAMERA_DES_GPIO_ERRB] = (uint8_t)pnode->valueint;
					cam_jshow("%s: %s = %d\n", jdes->name,
						pnode->string, des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_ERRB]);
				}
				pnode = cJSON_GetObjectItem(pfun, "lock_pin");
				if (pnode != NULL) {
					des_cfg->gpio_mfp[(uint32_t)CAMERA_DES_GPIO_LOCK] = (uint8_t)pnode->valueint;
					cam_jshow("%s: %s = %d\n", jdes->name,
						pnode->string, des_cfg->gpio_mfp[(int32_t)CAMERA_DES_GPIO_LOCK]);
				}
			}
		}
	}
	camera_json_deserial_parse(bus_select, 0, 1);
	camera_json_deserial_parse(bus_timeout, 0, 10000);
	camera_json_deserial_parse(lane_mode, 0, CAMERA_JSON_INT_MAX);
	camera_json_deserial_parse(lane_speed, 0, 4500);
	camera_json_deserial_parse(link_map, 0, 0xFFFF);
	parray = cJSON_GetObjectItem(jdes->root, "link_desp");
	if (parray != NULL) {
		array_size = cJSON_GetArraySize(parray);
		array_size = (array_size < (int32_t)CAMERA_DES_LINKMAX) ? array_size : (int32_t)CAMERA_DES_LINKMAX;
		for (i = 0; i < array_size; i++) {
			pnode = cJSON_GetArrayItem(parray, i);
			if ((pnode != NULL) && (pnode->valuestring != NULL) &&
				pnode->valuestring[0] != '\0' &&
				strcmp(pnode->valuestring, CAMERA_JSON_STRING_NULL) != 0) {
				strncpy(des_cfg->link_desp[i], pnode->valuestring, CAMERA_DES_PORTDESP_LEN - 1);
				cam_jshow("%s: %s[%d] = %s\n", jdes->name, parray->string, i, des_cfg->link_desp[i]);
			}
		}
	}
	camera_json_deserial_parse(reset_delay, 0, 10000);
	camera_json_deserial_parse(flags, 0, CAMERA_JSON_INT_MAX);
	/* deserial poc config */
	if (jpoc->root != NULL) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		poc_cfg = malloc(sizeof(poc_config_t));
		if (poc_cfg == NULL) {
			cam_err("%s: poc config malloc error\n", jdes->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial_cfg;
		}
		ret = camera_json_file_parse_poc_cfg(jpoc, poc_cfg);
		if (ret < 0) {
			cam_err("%s: poc config parse error\n", jdes->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial_cfg;
		}
	}
	/* deserial mipi config */
	if ((jmipi->root != NULL) || (jmipi->filename != NULL)) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		mipi_cfg = malloc(sizeof(mipi_config_t));
		if (mipi_cfg == NULL) {
			cam_err("%s: mipi config malloc error\n", jdes->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial_cfg;
		}
		ret = camera_json_file_parse_mipi_cfg(jmipi, mipi_cfg);
		if (ret < 0) {
			cam_err("%s: mipi config parse error\n", jdes->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial_cfg;
		}
	}
	/* deserial param config */
	if (jparam->root != NULL) {
		if ((jparam->buffer != NULL) && (jparam->buffsize > (uint32_t)0)) {
			param_buff = jparam->buffer;
			param_size = jparam->buffsize;
		} else {
			param_buff = cJSON_Print(jparam->root);
			if (param_buff != NULL) {
				param_buff_needfree = 1;
				param_size = (uint32_t)strlen(param_buff) + 1U;
			}
		}
		if (param_size != 0U)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			deserial_param = malloc(param_size);
		if (deserial_param == NULL) {
			cam_err("%s: deserial_param malloc %d error\n", jdes->name, param_size);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial_cfg;
		}
		cam_jshow("%s: %s = %d chars\n", jdes->name, jparam->root->string, param_size);
		memcpy(deserial_param, (void*)param_buff, param_size);
		if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(param_buff);
	}
	/* done */
	des_cfg->poc_cfg = poc_cfg;
	des_cfg->mipi_cfg = mipi_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	des_cfg->deserial_param = deserial_param;
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;

	cam_info("%s: parse %s 0x%02x done\n", jdes->name, des_cfg->name, des_cfg->addr);
	return ret;

err_parse_deserial_cfg:
	if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(param_buff);
	if (poc_cfg != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(poc_cfg);
	if (mipi_cfg != NULL) {
		if (mipi_cfg->bypass != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(mipi_cfg->bypass);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(mipi_cfg);
	}

	return ret;
}



/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to deserial config structs
 *
 * @param[in] jfile: the json file struct
 * @param[out] jcfg: the json config sturct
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
static int32_t camera_json_file_parse_deserial(camera_json_file_t *jfile, camera_json_cfg_t *jcfg)
{
	uint32_t i;
	int32_t ret = RET_OK;
	camera_json_t *jdes;
	camera_json_t *jpoc;
	camera_json_t *jmipi;
	camera_json_t *jparam;
	deserial_config_t *des_cfg;
       	camera_json_attach_t *attach;
	uint32_t des_attach_mask = 0U;
	uint32_t des_attach_port[CAM_CONFIG_DESERIAL_MAX] = { 0 };

	if ((jfile == NULL) || (jcfg == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	/* get the deserial attach mask from sensor attach config */
	for (i = 0; i < (uint32_t)CAM_CONFIG_CAMERA_MAX; i++) {
		attach = &jcfg->attach[i];
		if (attach->deserial_index < 0)
			continue;
		des_attach_mask |= ((uint32_t)(0x1) << (uint32_t)attach->deserial_index);
		if ((attach->deserial_index < CAM_CONFIG_DESERIAL_MAX) &&
			(des_attach_port[attach->deserial_index] == (uint32_t)0))
			des_attach_port[attach->deserial_index] = (i + (uint32_t)1);
	}
	/* parse deserial config */
	for (i = 0; i < (uint32_t)CAM_CONFIG_DESERIAL_MAX; i++) {
		jdes = &jfile->deserial[i];
		if ((des_attach_mask & ((uint32_t)0x1 << i)) == 0U) {
			/* deserial node is exist but not used? */
			if (jdes->root != NULL)
				cam_warn("%s: %s not attach\n", jfile->root.name, jdes->name);
			continue;
		}
		/* deserial node is not exist? */
		if (jdes->root == NULL) {
			cam_err("%s: no %s for " CAMERA_JSON_NAMEF_SENSOR " error\n",
				jfile->root.name, jdes->name, des_attach_port[i] - (uint32_t)1);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			ret = RET_OK;
#else
			ret = -HBN_STATUS_CAM_NOT_CONFIG;
#endif
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial;
		}
		/* config struct malloc */
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		des_cfg = malloc(sizeof(deserial_config_t));
		if (des_cfg == NULL) {
			cam_err("%s malloc config struct error\n", jdes->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial;
		}
		/* do config parse */
		jpoc = &jfile->des_poc[i];
		jmipi = &jfile->des_mipi[i];
		jparam = &jfile->des_param[i];
		ret = camera_json_file_parse_deserial_cfg(jdes, jpoc, jmipi, jparam, des_cfg);
		if (ret < 0) {
			cam_err("%s parse error\n", jdes->name);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(des_cfg);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_deserial;
		}
		jcfg->deserial[i] = des_cfg;
	}

	return ret;

err_parse_deserial:
	camera_json_file_parse_config_free(jcfg, 2);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse txser config
 *
 * @param[in] jtxs: the txser json node struct
 * @param[in] jmipi: the mipi json node struct
 * @param[in] jparam: the txser param json node struct
 * @param[out] txs_cfg: the txser config struct to store
 * @param[out] bypass: the txser bypass struct to store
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t camera_json_file_parse_txser_cfg(camera_json_t *jtxs, camera_json_t *jmipi,
			camera_json_t *jparam, txser_config_t *txs_cfg, camera_json_bypass_t *bypass)
{
	int32_t ret, value = 0;
	char *svalue = NULL;
	void *txser_param = NULL;
	char *param_buff;
	uint32_t param_size = 0U;
	int32_t param_buff_needfree = 0;
	mipi_config_t *mipi_cfg = NULL;
	int32_t i, array_size;
	cJSON *parray, *pnode;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define camera_json_txser_parse_do(p, t, cname, sname, min, max) do { \
		ret = camera_json_parse_int_checkif((p)->root, #cname, &value, -1, min, max); \
		if (ret < 0) \
			return ret; \
		if (value >= 0) { \
			cam_jshow("%s: %s = %d(0x%x)\n", (p)->name, #cname, value, value); \
			(t)->sname = (uint32_t)value; \
		} \
	} while(0)
#define camera_json_txser_parse_x(cname, sname, min, max) \
		camera_json_txser_parse_do(jtxs, txs_cfg, cname, sname, min, max)
#define camera_json_txser_parse(cname, min, max) \
		camera_json_txser_parse_do(jtxs, txs_cfg, cname, cname, (int32_t)min, (int32_t)max)

	/* reset config */
	memset(txs_cfg, 0, sizeof(txser_config_t));
	/* txser base config */
	ret = camera_json_parse_string(jtxs->root, "txser_name", &svalue, NULL);
	if (ret < 0)
		return ret;
	if (svalue == NULL) {
		cam_err("%s: txser_name not found error\n", jtxs->name);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}
	cam_jshow("%s: %s = %s\n", jtxs->name, "txser_name", svalue);
	strncpy(txs_cfg->name, svalue, sizeof(txs_cfg->name) - (uint64_t)1);
	/* txser add config */
	camera_json_txser_parse_x(txser_addr, addr, 0, 0xFF);
	camera_json_txser_parse(gpio_enable, 0, 0x1FF);
	camera_json_txser_parse(gpio_level, 0, 0xFF);
	parray = cJSON_GetObjectItem(jtxs->root, "txser_gpio");
	for (i = 0; i < (int32_t)CAMERA_DES_GPIO_MAX; i++)
		txs_cfg->gpio_mfp[i] = (int8_t)CAMERA_TXS_MFPMAX;
	if (parray != NULL) {
		array_size = cJSON_GetArraySize(parray);
		array_size = (array_size < (int32_t)CAMERA_DES_MFPMAX) ? array_size : (int32_t)CAMERA_DES_MFPMAX;
		for (i = 0; i < array_size; i++) {
			pnode = cJSON_GetArrayItem(parray, i);
			if (pnode != NULL) {
				txs_cfg->gpio_mfp[i] = (uint8_t)pnode->valueint;
				cam_jshow("%s: %s[%d] = %d\n", jtxs->name,
					parray->string, i, txs_cfg->gpio_mfp[i]);
			}
		}
	}
	camera_json_txser_parse(bus_select, 0, 2);
	camera_json_txser_parse(bus_timeout, 0, 10000);
	camera_json_txser_parse(lane_mode, 0, CAMERA_JSON_INT_MAX);
	camera_json_txser_parse(link_map, 0, 0xFFFF);
	camera_json_txser_parse(reset_delay, 0, 10000);
	camera_json_txser_parse(extra_mode, 0, CAMERA_JSON_INT_MAX);
	camera_json_txser_parse(flags, 0, CAMERA_JSON_INT_MAX);
	/* txser bypass config */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	camera_json_txser_parse_do(jtxs, bypass, csi0_from, csi_from[0], 0, CAM_CONFIG_CAMERA_MAX - 1);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	camera_json_txser_parse_do(jtxs, bypass, csi1_from, csi_from[1], 0, CAM_CONFIG_CAMERA_MAX - 1);
	if (value < 0)
		bypass->csi_from[1] = -1;
	/* txser mipi config */
	if ((jmipi->root != NULL) || (jmipi->filename != NULL)) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		mipi_cfg = malloc(sizeof(mipi_config_t));
		if (mipi_cfg == NULL) {
			cam_err("%s: mipi config malloc error\n", jtxs->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_txser_cfg;
		}
		ret = camera_json_file_parse_mipi_cfg(jmipi, mipi_cfg);
		if (ret < 0) {
			cam_err("%s: mipi config parse error\n", jtxs->name);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_txser_cfg;
		}
	}
	/* txser param config */
	if (jparam->root != NULL) {
		if ((jparam->buffer != NULL) && (jparam->buffsize > (uint32_t)0)) {
			param_buff = jparam->buffer;
			param_size = jparam->buffsize;
		} else {
			param_buff = cJSON_Print(jparam->root);
			if (param_buff != NULL) {
				param_buff_needfree = 1;
				param_size = (uint32_t)strlen(param_buff) + 1U;
			}
		}
		if (param_size != 0U)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			txser_param = malloc(param_size);
		if (txser_param == NULL) {
			cam_err("%s: txser_param malloc %d error\n", jtxs->name, param_size);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_txser_cfg;
		}
		cam_jshow("%s: %s = %d chars\n", jtxs->name, jparam->root->string, param_size);
		memcpy(txser_param, (void*)param_buff, param_size);
		if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(param_buff);
	}
	/* done */
	txs_cfg->mipi_cfg = mipi_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	txs_cfg->txser_param = txser_param;
	txs_cfg->end_flag = TXSER_CONFIG_END_FLAG;

	cam_info("%s: parse %s 0x%02x done\n", jtxs->name, txs_cfg->name, txs_cfg->addr);
	return ret;

err_parse_txser_cfg:
	if (param_buff_needfree != 0)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(param_buff);
	if (mipi_cfg != NULL) {
		if (mipi_cfg->bypass != NULL)
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(mipi_cfg->bypass);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(mipi_cfg);
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to txser config structs
 *
 * @param[in] jfile: the json file struct
 * @param[out] jcfg: the json config sturct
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
static int32_t camera_json_file_parse_txser(camera_json_file_t *jfile, camera_json_cfg_t *jcfg)
{
	int32_t i, ret = RET_OK;
	camera_json_t *jtxs;
	camera_json_t *jmipi;
	camera_json_t *jparam;
	camera_json_bypass_t *bypass;
	txser_config_t *txs_cfg;

	if ((jfile == NULL) || (jcfg == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	/* parse txser config */
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		jtxs = &jfile->txser[i];
		/* txser node is exist ? */
		if (jtxs->root == NULL)
			continue;
		/* config struct malloc */
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		txs_cfg = malloc(sizeof(txser_config_t));
		if (txs_cfg == NULL) {
			cam_err("%s malloc config struct error\n", jtxs->name);
			ret = -HBN_STATUS_CAM_NOMEM;
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_txser;
		}
		/* do config parse */
		jmipi = &jfile->txs_mipi[i];
		jparam = &jfile->txs_param[i];
		bypass = &jcfg->bypass[i];
		ret = camera_json_file_parse_txser_cfg(jtxs, jmipi, jparam, txs_cfg, bypass);
		if (ret < 0) {
			cam_err("%s parse error\n", jtxs->name);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(txs_cfg);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_parse_txser;
		}
		jcfg->txser[i] = txs_cfg;
	}

	return ret;

err_parse_txser:
	camera_json_file_parse_config_free(jcfg, 3);

	return ret;
}

#if 0
/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to txser config fix for bypass form sensor
 *
 * @param[in] jfile: the json file struct
 * @param[out] jcfg: the json config sturct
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
static int32_t camera_json_file_parse_txser_bypass_fix(camera_json_cfg_t *jcfg)
{
	int32_t i, ret = RET_OK;
	int32_t bypass_from;
	camera_config_t *sen_cfg;
	deserial_config_t *des_cfg;
	txser_config_t *txs_cfg;
	camera_json_bypass_t *bypass;
	camera_json_attach_t *attach;
	mipi_config_t *mipi_cfg;
	mipi_bypass_t *bypass_src, *bypass_cfg;
	char name_src[CAMERA_JSON_NODE_NAME_LEN];

	if (jcfg == NULL)
		return ret;

	/* loop txser config */
	for (i = 0; i < CAM_CONFIG_TXSER_MAX; i++) {
		/* txs config valid and its mipi config NULL ? */
		txs_cfg = jcfg->txser[i];
		if ((txs_cfg == NULL) || (txs_cfg->mipi_cfg != NULL))
			continue;
		bypass = &jcfg->bypass[i];
		bypass_from = (bypass->csi_from[0] >= 0) ? bypass->csi_from[0] : bypass->csi_from[1];
		if ((bypass_from < 0) || (bypass_from >= CAM_CONFIG_CAMERA_MAX))
			continue;
		bypass_src = NULL;
		sen_cfg = jcfg->sensor[bypass_from];
		if ((sen_cfg !=  NULL) && (sen_cfg->mipi_cfg != NULL) && (sen_cfg->mipi_cfg->bypass != NULL)) {
			bypass_src = sen_cfg->mipi_cfg->bypass;
			snprintf(name_src, sizeof(name_src), CAMERA_JSON_NAMEF_SENSOR, bypass_from);
		} else {
			attach = &jcfg->attach[bypass_from];
			bypass_from = attach->deserial_index;
			if ((bypass_from < 0) || (bypass_from >= CAM_CONFIG_DESERIAL_MAX))
				continue;
			des_cfg = jcfg->deserial[bypass_from];
			if ((des_cfg != NULL) && (des_cfg->mipi_cfg != NULL) && (des_cfg->mipi_cfg->bypass != NULL)) {
				bypass_src = des_cfg->mipi_cfg->bypass;
				snprintf(name_src, sizeof(name_src), CAMERA_JSON_NAMEF_DESERIAL, bypass_from);
			}
		}
		if (bypass_src == NULL)
			continue;
		/* do copy mipi_cfg bypass from sensor */
		mipi_cfg = malloc(sizeof(mipi_config_t));
		if (mipi_cfg == NULL) {
			cam_err(CAMERA_JSON_NAMEF_TXSER ": fix mipi config malloc error\n", i);
			ret = -HBN_STATUS_CAM_NOMEM;
			goto err_parse_txser_fix;
		}
		bypass_cfg = malloc(sizeof(mipi_bypass_t));
		if (bypass_cfg == NULL) {
			cam_err(CAMERA_JSON_NAMEF_TXSER ": fix mipi bypass config malloc error\n", i);
			free(mipi_cfg);
			ret = -HBN_STATUS_CAM_NOMEM;
			goto err_parse_txser_fix;
		}
		memcpy(bypass_cfg, bypass_src, sizeof(mipi_bypass_t));
		memset(mipi_cfg, 0, sizeof(mipi_config_t));
		mipi_cfg->bypass = bypass_cfg;
		mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;

		/* fix done */
		txs_cfg->mipi_cfg = mipi_cfg;
		cam_info(CAMERA_JSON_NAMEF_TXSER ": fix bypass form %s\n", i, name_src);
	}

	return ret;

err_parse_txser_fix:
	camera_json_file_parse_config_free(jcfg, 3);

	return ret;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parse to config stucts
 *
 * @param[in] jfile: the json file struct
 * @param[out] jcfg: the json config sturct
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
int32_t camera_json_file_parse(camera_json_file_t *jfile, camera_json_cfg_t *jcfg)
{
	int32_t ret;

	if ((jfile == NULL) || (jcfg == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	memset(jcfg, 0, sizeof(camera_json_cfg_t));
	/* parse global env */
	ret = camera_json_file_parse_global_env(&jfile->glo_env);
	if (ret < 0)
		return ret;
	/* parse global config */
	ret = camera_json_file_parse_global_cfg(&jfile->global, &jcfg->gconfig);
	if (ret < 0)
		return ret;
	/* parse sensor */
	ret = camera_json_file_parse_sensor(jfile, jcfg);
	if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_parse;
	/* parse deserial */
	ret = camera_json_file_parse_deserial(jfile, jcfg);
	if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_parse;
	/* parse txser */
	ret = camera_json_file_parse_txser(jfile, jcfg);
	if (ret < 0)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_parse;
#if 0
	/* fix txser */
	ret = camera_json_file_parse_txser_bypass_fix(jcfg);
	if (ret < 0)
		goto err_parse;
#endif

	return ret;

err_parse:
	camera_json_file_parse_config_free(jcfg, 0);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json file parsed config structs free
 *
 * @param[in] jcfg: the json config struct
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
void camera_json_file_pfree(camera_json_cfg_t *jcfg)
{
	camera_json_file_parse_config_free(jcfg, 0);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera json string parse to value
 *
 * @param[in] string: the json string buffer to parse
 * @param[in] field_name: the field name string, '/' as sep char
 * @param[in] datatype: the field name string, '/' as sep char
 * @param[in] datatype: 0-int,1-double,2-string
 * @param[out] data: the data to store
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_json_string_parse(const char *string,
		char *field_name, int32_t datatype, void *data)
{
	char *tmp = NULL, *strtok_tmp = NULL;
	char node_name[CAMERA_JSON_STRING_FIELD_LEN];
	cJSON *this, *node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	int32_t *value_int = (int32_t *)data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	double *value_double = (double *)data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	char *value_str = (char *)data;

	if ((string == NULL) || (field_name == NULL) || (data == NULL)) {
		cam_err("camera json string param %p %p %p error\n",
			string, field_name, data);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	if (strlen(field_name) >= (size_t)CAMERA_JSON_STRING_FIELD_LEN) {
		cam_err("camera json string filed_name %s over length %d\n",
			field_name, CAMERA_JSON_STRING_FIELD_LEN);
		return -HBN_STATUS_CAM_ILLEGAL_ATTR;
	}

	this = cJSON_Parse((const char *)string);
	if(this == NULL) {
		cam_err("camera json string parse %s error\n", field_name);
		return -HBN_STATUS_CAM_JSON_PARSE_FAIL;
	}
	node = this;

	strncpy(node_name, field_name, CAMERA_JSON_STRING_FIELD_LEN - 1);
	tmp = strtok_r(node_name, "/", &strtok_tmp);
	while (tmp != NULL) {
		node = cJSON_GetObjectItem(node, tmp);
		if (NULL == node) {
			cam_warn("camera json string %s not exit\n", tmp);
			cJSON_Delete(this);
			return -HBN_STATUS_CAM_NOT_CONFIG;
		}
		tmp = strtok_r(NULL, "/", &strtok_tmp);
	}
	if (datatype == (int32_t)CAMER_JSON_ISINT) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (node->type != cJSON_Number) {
			cam_err("camera json string %s not int num error\n", field_name);
			cJSON_Delete(this);
			return -HBN_STATUS_CAM_NOT_PERM;
		}
		*value_int = node->valueint;
		cam_dbg("camera json string %s = %d\n", field_name, *value_int);
	} else if (datatype == (int32_t)CAMER_JSON_ISDOUBLE) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (node->type != cJSON_Number) {
			cam_err("camera json string %s not double num error\n", field_name);
			cJSON_Delete(this);
			return -HBN_STATUS_CAM_NOT_PERM;
		}
		*value_double = node->valuedouble;
		cam_dbg("camera json string %s = %.2f\n", field_name, *value_double);
	} else if (datatype == (int32_t)CAMER_JSON_ISSTRING) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (node->type != cJSON_String) {
			cam_err("camera json string %s not sting error\n", field_name);
			cJSON_Delete(this);
			return -HBN_STATUS_CAM_NOT_PERM;
		}
		strcpy(value_str, node->valuestring);
		cam_dbg("camera json string %s = %s\n", field_name, value_str);
	} else {
		cam_err("camera json string type %d not support\n", datatype);
		cJSON_Delete(this);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	cJSON_Delete(this);

	return RET_OK;
}

