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

#include "hbn_vpf_interface.h"
#include "vpf_error.h"
#include "vpf_log.h"
#include "gdc_cfg_gen.h"
#include "vpf_osal.h"

/**
 * @file gdc_cfg_gen.c
 *
 * @NO{S09E03C02U}
 * @ASIL{B}
 */

/**
 * @NO{S09E03C02}
 * @ASIL{B}
 * @brief check generate gdc config parameters
 *
 * @param[in] const param_t *gdc_param: gdc parameter
 * @param[in] const window_t *windows: gdc processing window
 * @param[in] uint32_t wnd_num: gdc window number
 * @param[in] void **cfg_buf: gdb config binary buffer
 * @param[in] uint64_t *cfg_size: gdb config binary buffer size
 * @param[out] None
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t gen_gdc_cfg_check(const param_t *gdc_param, const window_t *windows, uint32_t wnd_num, void **cfg_buf,
				 uint64_t *cfg_size)
{
	int32_t ret = 0;

	if ((gdc_param == NULL) || (windows == NULL) || (cfg_buf == NULL) || (cfg_size == NULL)) {
		/*! <explain> gdc input param is null*/
		vpf_err("gdc param is null.\n");
		if (gdc_param == NULL) {
			vpf_err("gdc param gdc_param is null.\n");
			return -HBN_STATUS_GDC_INVALID_PARAMETER;
		}
		if (windows == NULL) {
			vpf_err("gdc param windows is null.\n");
			return -HBN_STATUS_GDC_INVALID_PARAMETER;
		}
		if (cfg_buf == NULL) {
			vpf_err("gdc param cfg_buf is null.\n");
			return -HBN_STATUS_GDC_INVALID_PARAMETER;
		}
		return -HBN_STATUS_GDC_INVALID_PARAMETER;
	}

	if (wnd_num == 0u) {
		/*! <explain> windows number is 0*/
		vpf_err("no windows are specified. wnd_num %u\n", wnd_num);
		return -HBN_STATUS_GDC_INVALID_PARAMETER;
	}

	if ((gdc_param->format == FMT_UNKNOWN) || (gdc_param->format > FMT_SEMIPLANAR_420)) {
		/*! <explain> unknown frame format*/
		vpf_err("unknown frame format %d\n", (int32_t)gdc_param->format);
		return -HBN_STATUS_GDC_INVALID_PARAMETER;
	}

	//add check param_t & window_t
	if ((gdc_param->in.w == 0u) || (gdc_param->in.h == 0u) || (gdc_param->out.w == 0u) ||
	    (gdc_param->out.h == 0u)) {
		/*! <explain> gdc input or output is zero*/
		vpf_err("size err in: %u x %u out: %u x %u\n", gdc_param->in.w, gdc_param->in.h, gdc_param->out.w,
			gdc_param->out.h);
		return -HBN_STATUS_GDC_INVALID_PARAMETER;
	}

	if ((windows->transform == CUSTOM) && (windows->custom.points == NULL)) {
		/*! <explain> custom.points null in CUSTOM mode*/
		vpf_err("custom.points null in CUSTOM mode.\n");
		return -HBN_STATUS_GDC_INVALID_PARAMETER;
	}
	return ret;
}

/**
 * @NO{S09E03C02}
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_gen_gdc_cfg(const param_t *gdc_param, const window_t *windows, uint32_t wnd_num, void **cfg_buf,
			uint64_t *cfg_size)
{
	int32_t ret = 0;
	int32_t fill_tiles = 0;
	int32_t print_tiles = 0;
	uint16_t colours[3] = { 0 };
	uint64_t sequence_size;
	ecc_gen_t ecc_enable = ECC_DISABLED;
	gdc_t *gdc;

	ret = gen_gdc_cfg_check(gdc_param, windows, wnd_num, cfg_buf, cfg_size);
	if (ret < 0) {
		return ret;
	}
	gdc = osal_gdc_init();
	if (gdc == NULL) {
		/*! <explain> Failed to initialize GDC*/
		vpf_err("Failed to initialize GDC.\n");
		return -HBN_STATUS_GDC_GEN_CFG_FAIL;
	}

	sequence_size = osal_gdc_calculate(gdc, gdc_param, windows, wnd_num, (uint32_t **)cfg_buf, fill_tiles, colours,
				      ecc_enable, print_tiles); //Follow arm & api code
	if (0u == sequence_size) {
		vpf_dbg("Can't calculate transformation %lu\n", sequence_size);
		gdc_cleanup(gdc);
		return -HBN_STATUS_GDC_GEN_CFG_FAIL;
	}

	*cfg_size = sequence_size * sizeof(uint32_t);
	gdc_cleanup(gdc);

	return ret;
}

/**
 * @NO{S09E03C02}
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_free_gdc_cfg(uint32_t *cfg_buf)
{
	if (cfg_buf == NULL)
		return -HBN_STATUS_GDC_INVALID_NULL_PTR;

	gdc_release_buffer(NULL, cfg_buf);

	return 0;
}
