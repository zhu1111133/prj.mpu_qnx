//----------------------------------------------------------------------------
//   The confidential and proprietary information contained in this file may
//   only be used by a person authorised under and to the extent permitted
//   by a subsisting licensing agreement from ARM Limited or its affiliates.
//
//          (C) COPYRIGHT [2020] ARM Limited or its affiliates.
//              ALL RIGHTS RESERVED
//
//   This entire notice must be reproduced on all copies of this file
//   and copies of this file may only be made by a person if such person is
//   permitted to do so under the terms of a subsisting license agreement
//   from ARM Limited or its affiliates.
//----------------------------------------------------------------------------

#include "hb_vpm_interface.h"
#include "hb_utils.h"

/**
 * @file gdc_cfg_gen.c
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief generate gdc config
 *
 * @param[in] const param_t *gdc_param: gdc parameter
 * @param[in] const window_t *windows: gdc processing window
 * @param[in] uint32_t wnd_num: gdc window number
 * @param[out] void **cfg_buf: gdb config binary buffer
 * @param[out] uint64_t *cfg_size: gdb config binary buffer size
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_vpm_gen_gdc_cfg(const param_t *gdc_param, const window_t *windows, uint32_t wnd_num, void **cfg_buf,
			   uint64_t *cfg_size)
{
	int32_t ret;
	vio_log("hb_vpm_gen_gdc_cfg start.\n");
	ret = hbn_gen_gdc_cfg(gdc_param, windows, wnd_num, cfg_buf, cfg_size);
	if (ret < 0) {
		if (ret == -((int32_t)HBN_STATUS_GDC_INVALID_PARAMETER)) {
			ret = -HB_VIO_GDC_GEN_INVALID_PARAMETER;
		} else {
			ret = -HB_VIO_GDC_GEN_INIT_FAIL;
		}
	}
	vio_log("hb_vpm_gen_gdc_cfg end.\n");
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief free gdc config buffer
 *
 * @param[in] uint32_t* cfg_buf: gdc configure buffer to be free
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_vpm_free_gdc_cfg(uint32_t *cfg_buf)
{
	hbn_free_gdc_cfg(cfg_buf);
}
