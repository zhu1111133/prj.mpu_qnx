//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: gdc_cfg.c
 * @
 * @NO{S09E03C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "gdc_cfg.h"
#include "vpf_cfg_parse.h"
#include "vpf_log.h"

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the input resolution paramters are valid or not;
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *cfg: point to gdc_cfg_t instance
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static uint32_t gdc_input_resolution_check(const gdc_cfg_t *cfg)
{
	uint32_t err_count = 0;

	if (cfg->input_width < GDC_MIN_WIDTH) {
		vpf_err("error,gdc input width less then 96, is %d ", cfg->input_width);
		err_count++;
	}
	if (cfg->input_height < GDC_MIN_HEIGHT) {
		vpf_err("error,gdc input height less then 96, is %d ", cfg->input_height);
		err_count++;
	}

	if (cfg->input_width >= cfg->input_height) {
		if (cfg->input_width > GDC_MAX_WIDTH || cfg->input_height > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc input res (%d * %d), beyond (%d * %d) ",
				cfg->input_width, cfg->input_height, GDC_MAX_WIDTH, GDC_MAX_HEIGHT);
			err_count++;
		}
	} else {
		if (cfg->input_height > GDC_MAX_WIDTH || cfg->input_width > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc input res (%d * %d), beyond (%d * %d) ",
				cfg->input_width, cfg->input_height, GDC_MAX_HEIGHT, GDC_MAX_WIDTH);
			err_count++;
		}
	}

	if (cfg->input_width % GDC_DIVIDE_2 != 0u || cfg->input_height % GDC_DIVIDE_2 != 0u) {
		vpf_err("error,gdc input res (%d * %d) should be 2 align ",
			cfg->input_width, cfg->input_height);
		err_count++;
	}

	if (err_count > 0u)
		vpf_err("gdc config parameters have some error(%d)\n", err_count);

	return err_count;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the output resolution paramters are valid or not;
 * @retval < 0: failure
 * @retval = 0: success
 * @param[in] *cfg: point to gdc_cfg_t instance
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static uint32_t gdc_output_resolution_check(const gdc_cfg_t *cfg)
{
	uint32_t err_count = 0;

	if (cfg->output_width < GDC_MIN_WIDTH) {
		vpf_err("error,gdc output_width less then 96, is %d ", cfg->output_width);
		err_count++;
	}
	if (cfg->output_height < GDC_MIN_HEIGHT) {
		vpf_err("error,gdc output_height less then 96, is %d ", cfg->output_height);
		err_count++;
	}

	if (cfg->output_width >= cfg->output_height) {
		if (cfg->output_width > GDC_MAX_WIDTH || cfg->output_height > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc output res (%d * %d), beyond (%d * %d) ",
				cfg->output_width, cfg->output_height, GDC_MAX_WIDTH, GDC_MAX_HEIGHT);
			err_count++;
		}
	} else {
		if (cfg->output_height > GDC_MAX_WIDTH || cfg->output_width > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc output res (%d * %d), beyond (%d * %d) ",
				cfg->output_width, cfg->output_height, GDC_MAX_HEIGHT, GDC_MAX_WIDTH);
			err_count++;
		}
	}

	if (cfg->output_width % GDC_DIVIDE_2 != 0u || cfg->output_height % GDC_DIVIDE_2 != 0u) {
		vpf_err("error,gdc output res (%d * %d) should be 2 align ",
			cfg->output_width, cfg->output_height);
		err_count++;
	}

	if (err_count > 0u)
		vpf_err("gdc config parameters have some error(%d)\n", err_count);

	return err_count;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the configuration paramters are valid or not;
 * @param[in] *cfg: point to gdc_cfg_t instance;
 * @param[out] None
 * @retval < 0: failure
 * @retval = 0: success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t gdc_cfg_check(gdc_cfg_t *cfg)
{
	int32_t ret = 0;
	uint32_t err_count = 0;

	err_count = gdc_input_resolution_check(cfg);
	err_count += gdc_output_resolution_check(cfg);

	if (cfg->buf_num > GDC_MAX_BUF) {
		vpf_err("error,gdc buf_num %d should be [0, 32]", cfg->buf_num);
		err_count++;
	}

	if (cfg->fb_buf_num > GDC_MAX_BUF) {
		vpf_err("error,gdc fb_buf_num %d should be [0, 32]", cfg->fb_buf_num);
		err_count++;
	}

	if (cfg->hw_id > GDC_MAX_HW_ID) {
		vpf_err("gdc cfg wrong, hw_id %d beyond %d.\n", cfg->hw_id, GDC_MAX_HW_ID);
		err_count++;
	}

	if (cfg->time_out < 50u) {
		vpf_warn("gdc cfg time_out is %d, less than 50ms, "
			 "set to 50ms to prevent unexpected situations.\n", cfg->time_out);
		cfg->time_out = 50u;
	} else if ((int32_t)(cfg->time_out) > HBN_GETFRAME_TIMEOUT) {
		vpf_warn("gdc cfg time_out is %d, bigger than %dms, set to %dms.\n",
			 cfg->time_out, HBN_GETFRAME_TIMEOUT, HBN_GETFRAME_TIMEOUT);
		cfg->time_out = HBN_GETFRAME_TIMEOUT;
	} else {
		vpf_log("gdc cfg time_out is set to %d.\n", cfg->time_out);
	}

	if (err_count > 0u) {
		ret = -HBN_STATUS_GDC_INVALID_PARAMETER;
		vpf_err("gdc config parameters have some error(%d)\n", err_count);
	}

	return ret;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Parse the configuration information of gdc
 * @param[in] *root: json root node;
 * @param[in] cfg: point to gdc_cfg_t instance;
 * @retval < 0: failure
 * @retval = 0: success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t gdc_node_parser_config(const void *root, gdc_cfg_t *cfg)
{
	int32_t ret = 0;

	if ((NULL == root) || (NULL == cfg)) {
		vpf_err("root %p, cfg %p.\n", root, cfg);
		return -HBN_STATUS_GDC_INVALID_NULL_PTR;
	}

	vpf_dbg("--- gdc info  in --- \n");
	memset(cfg, 0, sizeof(gdc_cfg_t));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->input_width = (uint32_t)vpf_get_json_value(root, "input_width");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->input_height = (uint32_t)vpf_get_json_value(root, "input_height");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->output_width = (uint32_t)vpf_get_json_value(root, "output_width");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->output_height = (uint32_t)vpf_get_json_value(root, "output_height");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->buf_num = (uint32_t)vpf_get_json_value(root, "buf_num");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->fb_buf_num = (uint32_t)vpf_get_json_value(root, "fb_buf_num");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->time_out = (uint32_t)vpf_get_json_value_default(root, "time_out", HBN_GETFRAME_TIMEOUT);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->in_buf_noclean = (uint32_t)vpf_get_json_value_default(root, "in_buf_noclean", 1);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->in_buf_noncached = (uint32_t)vpf_get_json_value(root, "in_buf_noncached");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->out_buf_noinvalid = (uint32_t)vpf_get_json_value_default(root, "out_buf_noinvalid", 1);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->out_buf_noncached = (uint32_t)vpf_get_json_value(root, "out_buf_noncached");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg->hw_id = (uint32_t)vpf_get_json_value_default(root, "hw_id", 0);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	cfg->format = (uint32_t)vpf_get_json_value_default(root, "format", (int32_t)GDC_SIGIB_Y8_UV88_FORMAT);
#endif

	ret = gdc_cfg_check(cfg);

	return ret;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the input paramters are valid or not;
 *
 * @param[in] gdc_setting: point to gdc_settings_t instance;
 * @param[out] None
 *
 * @retval "< 0": failure
 * @retval "= 0": success

 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static uint32_t gdc_setting_input_check(const gdc_settings_t *gdc_setting)
{
	uint32_t err_count = 0;
	const gdc_config_t *gdc_cfg;

	gdc_cfg = &gdc_setting->gdc_config;
	if (gdc_cfg->input_width < GDC_MIN_WIDTH) {
		vpf_err("error,gdc input width less then 96, is %d ", gdc_cfg->input_width);
		err_count++;
	}

	if (gdc_cfg->input_height < GDC_MIN_HEIGHT) {
		vpf_err("error,gdc input height less then 96, is %d ", gdc_cfg->input_height);
		err_count++;
	}

	if (gdc_cfg->input_width % GDC_DIVIDE_2 != 0u || gdc_cfg->input_height % GDC_DIVIDE_2 != 0u) {
		vpf_err("error,gdc input res (%d * %d) should be 2 align ",
			gdc_cfg->input_width, gdc_cfg->input_height);
		err_count++;
	}

	if (gdc_cfg->input_width >= gdc_cfg->input_height) {
		if (gdc_cfg->input_width > GDC_MAX_WIDTH || gdc_cfg->input_height > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc input res (%d * %d), beyond (%d * %d) ",
				gdc_cfg->input_width, gdc_cfg->input_height, GDC_MAX_WIDTH, GDC_MAX_HEIGHT);
			err_count++;
		}
	} else {
		if (gdc_cfg->input_height > GDC_MAX_WIDTH || gdc_cfg->input_width > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc input res (%d * %d), beyond (%d * %d) ",
				gdc_cfg->input_width, gdc_cfg->input_height, GDC_MAX_HEIGHT, GDC_MAX_WIDTH);
			err_count++;
		}
	}

	if (gdc_cfg->input_stride % GDC_ALIGN_16 != 0u) {
		vpf_err("error,gdc input stride(%d) should be 16 align\n", gdc_cfg->input_stride);
		err_count++;
	}

	if (gdc_cfg->input_stride < gdc_cfg->input_width) {
		vpf_err("error,gdc input stride(%d) should >= input width (%d)\n",
			gdc_cfg->input_stride, gdc_cfg->input_width);
		err_count++;
	}

	if (err_count > 0u)
		vpf_err("gdc input parameters have some error(%d)\n", err_count);

	return err_count;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the output paramters are valid or not;
 *
 * @param[in] gdc_setting: point to gdc_settings_t instance;
 * @param[out] None
 *
 * @retval "< 0": failure
 * @retval "= 0": success

 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static uint32_t gdc_setting_output_check(const gdc_settings_t *gdc_setting)
{
	uint32_t err_count = 0;
	const gdc_config_t *gdc_cfg;

	gdc_cfg = &gdc_setting->gdc_config;
	if (gdc_cfg->output_width < GDC_MIN_WIDTH) {
		vpf_err("error,gdc output_width less then 96, is %d ", gdc_cfg->output_width);
		err_count++;
	}
	if (gdc_cfg->output_height < GDC_MIN_HEIGHT) {
		vpf_err("error,gdc output height less then 96, is %d ", gdc_cfg->output_height);
		err_count++;
	}

	if (gdc_cfg->output_width % GDC_DIVIDE_2 != 0u || gdc_cfg->output_height % GDC_DIVIDE_2 != 0u) {
		vpf_err("error,gdc output res (%d * %d) should be 2 align ",
			gdc_cfg->output_width, gdc_cfg->output_height);
		err_count++;
	}

	if (gdc_cfg->output_width >= gdc_cfg->output_height) {
		if (gdc_cfg->output_width > GDC_MAX_WIDTH || gdc_cfg->output_height > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc output res (%d * %d), beyond (%d * %d) ",
				gdc_cfg->output_width, gdc_cfg->output_height, GDC_MAX_WIDTH, GDC_MAX_HEIGHT);
			err_count++;
		}
	} else {
		if (gdc_cfg->output_height > GDC_MAX_WIDTH || gdc_cfg->output_width > GDC_MAX_HEIGHT) {
			vpf_err("error,gdc output res (%d * %d), beyond (%d * %d) ",
				gdc_cfg->output_width, gdc_cfg->output_height, GDC_MAX_HEIGHT, GDC_MAX_WIDTH);
			err_count++;
		}
	}

	if (gdc_cfg->output_stride % GDC_ALIGN_16 != 0u) {
		vpf_err("error,gdc output stride(%d) should be 16 align\n", gdc_cfg->output_stride);
		err_count++;
	}

	if (gdc_cfg->output_stride < gdc_cfg->output_width) {
		vpf_err("error,gdc output stride(%d) should >= output width(%d)\n",
			gdc_cfg->output_stride, gdc_cfg->output_width);
		err_count++;
	}

	if (err_count > 0u)
		vpf_err("gdc output parameters have some error(%d)\n", err_count);

	return err_count;
}

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief Check whether the configuration parameters are valid or not;
 *
 * @param[in] *attr: point to attribute parameters;
 * @param[in] attr_type: attribute type;
 * @param[out] None
 *
 * @retval "= 0": Success
 * @retval "< 0": Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t gdc_attr_check(void *attr, vpf_attr_type attr_type)
{
	int32_t ret = 0;
	uint32_t err_count = 0;
	gdc_settings_t *gdc_setting;
	//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4.01
	switch (attr_type) {
		case SET_ATTR:
		case SET_ATTR_EX:
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
			gdc_setting = (gdc_settings_t *) attr;
			err_count = gdc_setting_input_check(gdc_setting);
			err_count += gdc_setting_output_check(gdc_setting);
			gdc_setting->magicNumber = MAGIC_NUMBER;
			break;
		case SET_ICHN_ATTR:
		case SET_ICHN_ATTR_EX:
		case SET_OCHN_ATTR:
		case SET_OCHN_ATTR_EX:
			break;
	}

	if (err_count > 0u)
		ret = -HBN_STATUS_GDC_INVALID_PARAMETER;

	vpf_dbg("attr type %d check done", attr_type);

	return ret;
}
