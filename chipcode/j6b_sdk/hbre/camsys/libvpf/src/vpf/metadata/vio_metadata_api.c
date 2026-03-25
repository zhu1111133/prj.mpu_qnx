//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vio_metadata_api.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "hbn_metadata_api.h"
#include "vpf_log.h"

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief: Init metadata buf header;
 * @param[in] flow_id: pipe id;
 * @param[in] metadata: metadata buf;
 * @param[in] tag: item module;
 * @param[in] idx: item id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
osal_static void *vpf_analysis_metadata(void *metadata, uint8_t tag, uint8_t idx)
{
	void *ret_buf = NULL;
	uint32_t temp_offset;
	struct item_header_s * item_header;
	struct metadata_header_s * meta_header;

	if (metadata == NULL) {
		vpf_err("%s: metadat buf is null\n", __func__);
		return NULL;
	}

	temp_offset = (uint32_t)sizeof(struct metadata_header_s);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	meta_header = (struct metadata_header_s *)metadata;
	if (temp_offset != meta_header->header_size) {
		vpf_err("%s: metadat buf is err.\n", __func__);
		return NULL;
	}
	while (temp_offset < (uint32_t)meta_header->offset) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		item_header = (struct item_header_s *)(metadata + temp_offset);
		if ((tag == item_header->tag) && (idx == item_header->idx) &&
				(METADATA_ITEM_MAGIC == item_header->magic)) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
			ret_buf = (void *)item_header + sizeof(struct item_header_s);
			break;
		}
		temp_offset += item_header->size;
	}

	return ret_buf;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hbn_isp_get_algo_ae_param(void *metadata, struct isp_item_ae_param_s *ae_param)
{
	int32_t ret = -1;
	void *param = vpf_analysis_metadata(metadata, 1u, ISP_ITEM_AE_PARAM_IDX);

	if (param != NULL) {
		memcpy((void *)ae_param, param, (uint32_t)sizeof(struct isp_item_ae_param_s));
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hbn_isp_get_algo_awb_param(void *metadata, struct isp_item_awb_param_s *awb_param)
{
	int32_t ret = -1;
	void *param = vpf_analysis_metadata(metadata, 1u, ISP_ITEM_AWB_PARAM_IDX);

	if (param != NULL) {
		memcpy((void *)awb_param, param, (uint32_t)sizeof(struct isp_item_awb_param_s));
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hbn_isp_get_algo_iridix_param(void *metadata, struct isp_item_iridix_param_s *iridix_param)
{
	int32_t ret = -1;
	void *param = vpf_analysis_metadata(metadata, 1u, ISP_ITEM_IRIDIX_PARAM_IDX);

	if (param != NULL) {
		memcpy((void *)iridix_param, param, (uint32_t)sizeof(struct isp_item_iridix_param_s));
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hbn_isp_get_algo_gamma_param(void *metadata, struct isp_item_gamma_param_s *gamma_param)
{
	int32_t ret = -1;
	void *param = vpf_analysis_metadata(metadata, 1u, ISP_ITEM_GAMMA_PARAM_IDX);

	if (param != NULL) {
		memcpy((void *)gamma_param, param, (uint32_t)sizeof(struct isp_item_gamma_param_s));
		ret = 0;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hbn_isp_get_sensor_param(void *metadata, struct isp_item_sensor_param_s *sensor_param)
{
	int32_t ret = -1;
	void *param = vpf_analysis_metadata(metadata, 1u, ISP_ITEM_SENSOR_PARAM_IDX);

	if (param != NULL) {
		memcpy((void *)sensor_param, param, (uint32_t)sizeof(struct isp_item_sensor_param_s));
		ret = 0;
	}

	return ret;
}
