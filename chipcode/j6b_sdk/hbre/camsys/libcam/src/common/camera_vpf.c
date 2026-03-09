//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_vpf.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_vpf"

#include <stdint.h>
#include <string.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_env.h"

#include "cam_config.h"
#include "cam_data_info.h"
#include "cam_vpf.h"

#ifdef CAM_CONFIG_LIBVPF_EN
#include "hbn_vpf_interface.h"
#include "vpf_inter_interface.h"
#endif


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get vpf vin fd by vflow_id
 *
 * @param[in] vflow_id: the flow id to match
 *
 * @return !0:Success-vin fd, 0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
vpf_handle_t camera_vpf_get_vin_fd(int32_t vflow_id)
{
#ifdef CAM_CONFIG_LIBVPF_EN
	int32_t ret;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0L;

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0L)) {
		cam_err("get vflow %d fd error %d\n", vflow_id, ret);
		return 0L;
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0)
		cam_err("get vflow %d vin fd error\n", vflow_id);

	return vin_fd;
#else
	return 1L;
#endif
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get mipi ex attr valid bit mask
 *
 * @param[in] ex: the ex attr value array
 * @param[in] size: the ex attr array size
 *
 * @return 0:none valid attr, >0:the valid bit mask which value!=0
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t camera_vpf_mipi_get_ex_mask(uint32_t *ex, int32_t size)
{
	int32_t i;
	uint64_t mask = 0UL;

	if (ex != NULL) {
		for (i = 0; i < size; i++) {
			if (ex[i] != 0U)
				mask |= (0x1UL << (uint64_t)i);
		}
	}

	return mask;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get data bit number by datatype
 *
 * @param[in] datatype: the mipi datatype
 *
 * @return >0:Success-bit number, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t camera_vpf_mipi_get_datebit(uint16_t datatype)
{
	int32_t databit;

	switch (datatype & 0x3FU) {
		case 0x28: /* RAW6 */
			databit = 6;
			break;
		case 0x29: /* RAW7 */
			databit = 7;
			break;
		case 0x2A: /* RAW8 */
			databit = 8;
			break;
		case 0x2B: /* RAW10 */
			databit = 10;
			break;
		case 0x2C: /* RAW12 */
			databit = 12;
			break;
		case 0x2D: /* RAW14 */
			databit = 14;
			break;
		case 0x1E: /* YUV422 8bit */
		case 0x2E: /* RAW16 */
			databit = 16;
			break;
		case 0x2F: /* RAW20 */
			databit = 20;
			break;
		default:
			databit = 8;
			break;
	}

	return databit;
}


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief check the mipi config if valid to used?
 *
 * @param[in] mipi_config: the mipi config struct to check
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
static int32_t camera_vpf_mipi_config_check(mipi_config_t *mipi_config)
{
	int32_t rx_invalid = 0, tx_invalid = 0;
	mipi_host_cfg_t *rcfg;
	mipi_dev_cfg_t *tcfg;

	if (mipi_config == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	rcfg = &mipi_config->rx_attr;

	if (mipi_config->rx_enable != 0) {
		if ((rcfg->lane == 0U) || (rcfg->mipiclk == 0U) || (rcfg->datatype == 0U))
			rx_invalid = 1;
	}

	if (mipi_config->bypass != NULL) {
		tcfg = &mipi_config->bypass->tx_attr;
		if ((tcfg->lane <= (uint16_t)0) || (tcfg->mipiclk == (uint16_t)0) || (tcfg->datatype == (uint16_t)0))
			tx_invalid = 1;
	} else {
		tx_invalid = 1;
	}

	if ((rx_invalid != 0) && (tx_invalid != 0)) {
		cam_err("mipi config %dlane %dMbps 0x%02x error\n",
			rcfg->lane, rcfg->mipiclk, rcfg->datatype);
		return -HBN_STATUS_CAM_CSI_ATTR_ERROR;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief parse mipi config fix bypass attr struct with rx attr if need
 *
 * @param[out] mipi_to: the mipi tx config struct to store
 * @param[in] mipi_from: the mipi rx config struct from
 * @param[in] mipi_rx_index: the mipi rx index to bypass as default
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void camera_vpf_mipi_config_bypass_fix(mipi_config_t *mipi_to, mipi_config_t *mipi_from, int32_t mipi_rx_index)
{
	int32_t i;
	uint16_t fps;
	double vratio;
	double double_value;
	mipi_host_cfg_t *rx_attr;
	mipi_dev_cfg_t *tx_attr;

	if ((mipi_to == NULL) || (mipi_to->bypass == NULL))
		return;
	if (mipi_from == NULL) {
		/* for rx bypass fix */
		rx_attr = &mipi_to->rx_attr;
	} else {
		/* for tx fix */
		rx_attr = &mipi_from->rx_attr;
	}
	tx_attr = &mipi_to->bypass->tx_attr;
	if (mipi_to->rx_enable == 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto tx_attr_idi_fix;
	vratio = camera_env_get_double(CAMENV_VPF_MIPI_VRATIO, CAMERA_VPF_MIPI_VRATIO_DEFAULT);

	/* tx basa config if not set: copy from rx */
	/* lane: copy if rx dphy, set 4 if rx cphy */
	if (tx_attr->lane == 0U)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		tx_attr->lane = (rx_attr->phy == 0) ? rx_attr->lane : CAMERA_VPF_MIPI_TX_LANE_DFT;
	if (tx_attr->datatype == 0U)
		tx_attr->datatype = rx_attr->datatype;
	if (tx_attr->fps == 0U) {
		fps = (rx_attr->fps > 0U) ? rx_attr->fps : CAMERA_VPF_MIPI_FPS_DEFAULT;
		tx_attr->fps = fps;
	} else {
		fps = tx_attr->fps;
	}
	/* mipiclk: *1.1 if rx dphy, cal if rx cphy */
	if (tx_attr->mipiclk == 0U) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		tx_attr->mipiclk = (uint16_t)(((rx_attr->phy == 0) ? rx_attr->mipiclk : (rx_attr->mipiclk * 2.28)) * 1.1);
		if (tx_attr->mipiclk > (CAMERA_VPF_MIPI_TX_MIPICLK_DFT_MAX * tx_attr->lane))
			tx_attr->mipiclk = CAMERA_VPF_MIPI_TX_MIPICLK_DFT_MAX * tx_attr->lane;
	}
	if (tx_attr->width == 0U)
		tx_attr->width = rx_attr->width;
	if (tx_attr->height == 0U)
		tx_attr->height = rx_attr->height;
	if (tx_attr->framelenth == 0U) {
		double_value = (double)tx_attr->height * vratio;
		tx_attr->framelenth = (uint16_t)(double_value);
	}
	if (tx_attr->linelenth == 0U)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		tx_attr->linelenth = (tx_attr->mipiclk * CAMERA_VPF_MIPI_CLK_MBPS) / fps / tx_attr->framelenth /
				camera_vpf_mipi_get_datebit(tx_attr->datatype);
	if (tx_attr->settle == 0U)
		tx_attr->settle = rx_attr->settle;
	if (tx_attr->channel_num == 0U) {
		tx_attr->channel_num = rx_attr->channel_num;
		for (i = 0; i < (int32_t)tx_attr->channel_num; i++) {
			tx_attr->channel_sel[i] = rx_attr->channel_sel[i];
		}
	}

tx_attr_idi_fix:
	/* idi bypass rx select fix */
	if (tx_attr->idi_enable != 0U) {
		/* default: 4 lane */
		if (tx_attr->lane == 0U)
			tx_attr->lane = CAMERA_VPF_MIPI_TX_LANE_DFT;
		/* default: min(1500M) if vc_mask, max(2500M) all nVC */
		if (tx_attr->mipiclk == 0U)
			tx_attr->mipiclk = ((tx_attr->vc_mask == 0x0u) ?
				CAMERA_VPF_MIPI_TX_MIPICLK_DFT_MAX : CAMERA_VPF_MIPI_TX_MIPICLK_DFT_MIX) * tx_attr->lane;
		/* default: from rx index */
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if ((int16_t)tx_attr->rx_select < 0) {
			cam_dbg("mipi bypass from rx%d\n", mipi_rx_index);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			tx_attr->rx_select = mipi_rx_index;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if (tx_attr->rx_select != mipi_rx_index) {
			cam_warn("mipi bypass from rx%d config set rx%d\n", mipi_rx_index, tx_attr->rx_select);
		}
	}

	return;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief parse mipi config from camera csi attr struct
 *
 * @param[out] mipi_to: the mipi config struct to store
 * @param[in] csi_from: the camera csi attr from
 * @param[in] ipi_vc: the map of ipi of vc(offset-vc, value-ipi), 0 as default
 * @param[in] mipi_rx_index: the mipi rx index to parse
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
static int32_t camera_vpf_mipi_config_parse_from_csi(mipi_config_t *mipi_to, csi_attr_t *csi_from, uint32_t ipi_vc, int32_t mipi_rx_index)
{
	int32_t ret, i, ex_en = 0;
	uint16_t ipi;
	uint16_t fps;
	double vratio;
	mipi_host_cfg_t *rx_attr;
	mipi_host_param_t *rx_ex;

	if ((mipi_to == NULL) || (csi_from == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	rx_attr = &mipi_to->rx_attr;
	rx_ex = &mipi_to->rx_attr_ex;
	vratio = camera_env_get_double(CAMENV_VPF_MIPI_VRATIO, CAMERA_VPF_MIPI_VRATIO_DEFAULT);
	mipi_to->rx_enable = 1;

	rx_attr->phy = csi_from->phy;
	rx_attr->lane = csi_from->lane;
	for (i = 0; i < CSI_ATTR_VC_MAX; i++) {
		if (csi_from->datatype[i] == 0U)
			continue;
		rx_attr->datatype = csi_from->datatype[i];
		break;
	}
	fps = (csi_from->fps > 0U) ? csi_from->fps : CAMERA_VPF_MIPI_FPS_DEFAULT;
	rx_attr->fps = fps;
	rx_attr->mclk = 24; /* default leagcy */
	rx_attr->mipiclk = csi_from->mipiclk;
	rx_attr->width = csi_from->width;
	rx_attr->height = csi_from->height;
	double double_value = (double)csi_from->height * vratio;
	rx_attr->framelenth = (uint16_t)double_value;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	rx_attr->linelenth = (rx_attr->mipiclk * CAMERA_VPF_MIPI_CLK_MBPS) / fps / rx_attr->framelenth /
				camera_vpf_mipi_get_datebit(rx_attr->datatype);
	rx_attr->settle = csi_from->settle;
	rx_attr->hsaTime = 0U;
	rx_attr->hbpTime = 0U;
	rx_attr->hsdTime = 0U;
	rx_attr->channel_num = 0U;
	for (i = 0; i < CSI_ATTR_VC_MAX; i++) {
		if (csi_from->datatype[i] == (uint16_t)0)
			continue;
		if (ipi_vc == 0U) {
			ipi = rx_attr->channel_num;
			rx_attr->channel_num++;
		} else {
			ipi = ((uint16_t)ipi_vc >> ((uint16_t)i * (uint16_t)4)) & (uint16_t)0x3;
			if (rx_attr->channel_num < (ipi + (uint16_t)1))
				rx_attr->channel_num = ipi + 1u;
		}
		rx_attr->channel_sel[ipi] = (uint16_t)i;
		if (csi_from->datatype[i] != rx_attr->datatype) {
			/* multi datatype for different vc */
			switch (ipi) {
			case MIPIHOST_CHANNEL_3:
				rx_ex->ipi4_dt = csi_from->datatype[i];
				break;
			case MIPIHOST_CHANNEL_2:
				rx_ex->ipi3_dt = csi_from->datatype[i];
				break;
			case MIPIHOST_CHANNEL_1:
				rx_ex->ipi2_dt = csi_from->datatype[i];
				break;
			case MIPIHOST_CHANNEL_0:
			default:
				rx_ex->ipi1_dt = csi_from->datatype[i];
				break;
			}
			ex_en = 1;
		}
	}
	if (ex_en != 0)
		mipi_to->rx_ex_mask = camera_vpf_mipi_get_ex_mask((uint32_t *)rx_ex, MIPI_HOST_PARAMS_NUM);

	camera_vpf_mipi_config_bypass_fix(mipi_to, NULL, mipi_rx_index);
	ret = camera_vpf_mipi_config_check(mipi_to);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief parse mipi config to add from csi attr struct
 *
 * @param[in] mipi_to: the mipi config struct to store
 * @param[in] csi_from: the csi attr struct from
 * @param[in] ipi_vc: the map of ipi of vc(offset-vc, value-ipi), 0 as default
 * @param[in] mipi_rx_index: the mipi rx index to parse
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t camera_vpf_mipi_config_parse_add_csi(mipi_config_t *mipi_to, csi_attr_t *csi_from, uint32_t ipi_vc, int32_t mipi_rx_index)
{
	int32_t ret, i, ex_en = 0, dt_parsed = 0;
	uint32_t ipi;
	uint16_t fps;
	double vratio;
	mipi_host_cfg_t *rx_attr;
	mipi_host_param_t *rx_ex;

	if (mipi_to == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (mipi_to->rx_enable == 0)
		return RET_OK;
	if (csi_from == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	rx_attr = &mipi_to->rx_attr;
	rx_ex = &mipi_to->rx_attr_ex;
	vratio = camera_env_get_double(CAMENV_VPF_MIPI_VRATIO, CAMERA_VPF_MIPI_VRATIO_DEFAULT);

	if ((int16_t)rx_attr->phy < 0)
		rx_attr->phy = csi_from->phy;
	if (rx_attr->lane == 0U)
		rx_attr->lane = csi_from->lane;
	if (rx_attr->datatype == 0U) {
		for (i = 0; i < CSI_ATTR_VC_MAX; i++) {
			if (csi_from->datatype[i] == 0U)
				continue;
			rx_attr->datatype = csi_from->datatype[i];
			break;
		}
	} else {
		dt_parsed = 1;
	}
	if (rx_attr->fps == 0U) {
		fps = (csi_from->fps > 0U) ? csi_from->fps : CAMERA_VPF_MIPI_FPS_DEFAULT;
		rx_attr->fps = fps;
	} else {
		fps = rx_attr->fps;
	}
	if (rx_attr->mipiclk == 0U)
		rx_attr->mipiclk = csi_from->mipiclk;
	if (rx_attr->width == 0U)
		rx_attr->width = csi_from->width;
	if (rx_attr->height == 0U)
		rx_attr->height = csi_from->height;
	if (rx_attr->framelenth == 0U) {
		double double_value = (double)csi_from->height * vratio;
		rx_attr->framelenth = (uint16_t)double_value;
	}
	if (rx_attr->linelenth == 0U)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		rx_attr->linelenth = (rx_attr->mipiclk * CAMERA_VPF_MIPI_CLK_MBPS) / fps / rx_attr->framelenth /
				camera_vpf_mipi_get_datebit(rx_attr->datatype);
	if (rx_attr->settle == 0U)
		rx_attr->settle = csi_from->settle;
	if (rx_attr->channel_num == 0U) {
		for (i = 0; i < CSI_ATTR_VC_MAX; i++) {
			if (csi_from->datatype[i] == (uint16_t)0)
				continue;
			if (ipi_vc == 0U) {
				ipi = rx_attr->channel_num;
				rx_attr->channel_num++;
			} else {
				ipi = (ipi_vc >> ((uint32_t)i * (uint32_t)4)) & (uint32_t)0x3;
				if (rx_attr->channel_num < ((uint16_t)ipi + (uint16_t)1))
					rx_attr->channel_num = (uint16_t)ipi + (uint16_t)1;
			}
			rx_attr->channel_sel[ipi] = (uint16_t)i;
			if ((dt_parsed == 0) && (csi_from->datatype[i] != rx_attr->datatype)) {
				/* multi datatype for different vc: only if dt not parsed */
				switch (ipi) {
				case MIPIHOST_CHANNEL_3:
					rx_ex->ipi4_dt = csi_from->datatype[i];
					break;
				case MIPIHOST_CHANNEL_2:
					rx_ex->ipi3_dt = csi_from->datatype[i];
					break;
				case MIPIHOST_CHANNEL_1:
					rx_ex->ipi2_dt = csi_from->datatype[i];
					break;
				case MIPIHOST_CHANNEL_0:
				default:
					rx_ex->ipi1_dt = csi_from->datatype[i];
					break;
				}
				ex_en = 1;
			}
		}
	}
	if (ex_en != 0)
		mipi_to->rx_ex_mask = camera_vpf_mipi_get_ex_mask((uint32_t *)rx_ex, (int32_t)MIPI_HOST_PARAMS_NUM);

	camera_vpf_mipi_config_bypass_fix(mipi_to, NULL, mipi_rx_index);
	ret = camera_vpf_mipi_config_check(mipi_to);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief show the mipi config to be used
 *
 * @param[in] mipi_config: the mipi config struct to show
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static void camera_vpf_mipi_config_show(mipi_config_t *mipi_config)
{
	int32_t i;
	uint16_t *p_cfg;
	uint32_t *p_param;
	const char *mipi_host_cfg_names[] = MIPI_HOST_CFG_STRINGS;
	const char *mipi_host_param_names[] = MIPI_HOST_PARAM_STRINGS;
	const char *mipi_dev_cfg_names[] = MIPI_DEV_CFG_STRINGS;
	const char *mipi_dev_param_names[] = MIPI_DEV_PARAM_STRINGS;

	if (mipi_config == NULL)
		return;

	if (mipi_config->rx_enable != 0) {
		cam_dbg("rx cfg:\n");
		p_cfg = (uint16_t *)(&mipi_config->rx_attr);
		for (i = 0; (uint32_t)i < MIPI_HOST_CFG_NUM; i++) {
			if (p_cfg[i] == 0U)
				continue;
			cam_dbg(" %12s: %u\n", mipi_host_cfg_names[i], p_cfg[i]);
		}
		if (mipi_config->rx_ex_mask) {
			cam_dbg("rx param: 0x%llx\n", mipi_config->rx_ex_mask);
			p_param = (uint32_t *)(&mipi_config->rx_attr_ex);
			for (i = 0; i < MIPI_HOST_PARAMS_NUM; i++) {
				if ((mipi_config->rx_ex_mask & (0x1UL << (uint64_t)i)) == 0U)
					continue;
				cam_dbg(" %12s: %u\n", mipi_host_param_names[i], p_param[i]);
			}
		}
	}

	if (mipi_config->bypass != NULL) {
		cam_dbg("tx%d cfg:\n", mipi_config->bypass->tx_index);
		p_cfg = (uint16_t *)(&mipi_config->bypass->tx_attr);
		for (i = 0; (uint32_t)i < MIPI_DEV_CFG_NUM; i++) {
			if (p_cfg[i] == 0U)
				continue;
			cam_dbg(" %12s: %u\n", mipi_dev_cfg_names[i], p_cfg[i]);
		}
		if (mipi_config->bypass->tx_ex_mask != 0UL) {
			cam_dbg("tx%d param: 0x%llx\n", mipi_config->bypass->tx_index,
				mipi_config->bypass->tx_ex_mask);
			p_param = (uint32_t *)(&mipi_config->bypass->tx_attr_ex);
			for (i = 0; (uint32_t)i < MIPI_DEV_PARAMS_NUM; i++) {
				if ((mipi_config->bypass->tx_ex_mask & (0x1UL << (uint64_t)i)) == 0U)
					continue;
				cam_dbg(" %12s: %u\n", mipi_dev_param_names[i], p_param[i]);
			}
		}
	}
	if ((mipi_config->rx_enable == 0) && (mipi_config->bypass == NULL))
		cam_dbg("mipi cfg: disable\n");
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief parse mipi config from the org config and runtime csi attr struct
 *
 * @param[out] mipi_to: the mipi config struct to store
 * @param[out] bypass_to: the mipi bypass config struct to store
 * @param[in] mipi_from: the mipi config struct org from
 * @param[in] csi_from: the runtime csi attr struct from
 * @param[in] ipi_vc: the map of ipi to vc
 * @param[in] mipi_rx_index: the mipi rx index to parse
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
int32_t camera_vpf_mipi_config_parse(mipi_config_t *mipi_to, mipi_bypass_t *bypass_to,
		mipi_config_t *mipi_from, csi_attr_t *csi_from, uint32_t ipi_vc, int32_t mipi_rx_index)
{
	int32_t ret;

	if ((mipi_to == NULL) || ((mipi_from == NULL) && (csi_from == NULL))) {
		cam_err("param mipi_to=%p mipi_from=%p csi_from=%p error\n",
			mipi_to, mipi_from, csi_from);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	cam_dbg("parse mipi rx%d config form %s%s%s\n", mipi_rx_index, (mipi_from != NULL) ? "user config" : "",
		(mipi_from != NULL && csi_from != NULL) ? " add " : "", (csi_from != NULL) ? "csi runtime" : "");
	memset(mipi_to, 0, sizeof(mipi_config_t));

	if (mipi_from == NULL) {
		/* parse config from csi runtime */
		ret = camera_vpf_mipi_config_parse_from_csi(mipi_to, csi_from, ipi_vc, mipi_rx_index);
		if (ret == 0) {
			cam_dbg("mipi rx%d config parse from csi runtime done:\n", mipi_rx_index);
			camera_vpf_mipi_config_show(mipi_to);
		}
		return ret;
	}

	/* copy from config struct */
	if (mipi_from->bypass != NULL) {
		if (bypass_to == NULL) {
			cam_err("no valid bypass_to error\n");
			return -HBN_STATUS_CAM_INVALID_NULL_PTR;
		}
		memcpy(mipi_to, mipi_from, sizeof(mipi_config_t));
		memcpy(bypass_to, mipi_from->bypass, sizeof(mipi_bypass_t));
		mipi_to->bypass = bypass_to;
	} else {
		memcpy(mipi_to, mipi_from, sizeof(mipi_config_t));
	}

	if (csi_from == NULL) {
		camera_vpf_mipi_config_bypass_fix(mipi_to, NULL, mipi_rx_index);
		ret = camera_vpf_mipi_config_check(mipi_to);
		if (ret < 0)
			return ret;
		cam_dbg("mipi rx%d config parse from user struct done:\n", mipi_rx_index);
		camera_vpf_mipi_config_show(mipi_to);
		return ret;
	}

	/* base from config, maybe some attr from runtime */
	ret = camera_vpf_mipi_config_parse_add_csi(mipi_to, csi_from, ipi_vc, mipi_rx_index);
	if (ret == 0) {
		cam_dbg("mipi rx%d config parse from user add csi runtime done:\n", mipi_rx_index);
		camera_vpf_mipi_config_show(mipi_to);
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief parse mipi config from the org config and runtime csi attr struct
 *
 * @param[out] mipi_to: the mipi config struct to store
 * @param[out] bypass_to: the mipi bypass config struct to store
 * @param[in] mipi_from: the mipi config struct org from
 * @param[in] mipi_from_rx: the mipi config struct from rx
 * @param[in] mipi_rx_index: the mipi rx index to bypass as default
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
int32_t camera_vpf_mipi_config_parse_tx(mipi_config_t *mipi_to, mipi_bypass_t *bypass_to,
		mipi_config_t *mipi_from, mipi_config_t *mipi_from_rx, int32_t mipi_rx_index)
{
	int32_t ret;
	mipi_config_t *base, *add;

	if ((mipi_to == NULL) || ((mipi_from == NULL) && (mipi_from_rx == NULL))) {
		cam_err("param mipi_to=%p mipi_from=%p mipi_from_rx=%p error\n",
			mipi_to, mipi_from, mipi_from_rx);
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	cam_dbg("parse mipi tx config rx%d form %s%s%s\n", mipi_rx_index, (mipi_from != NULL) ? "user config" : "",
		(mipi_from != NULL && mipi_from_rx != NULL) ? " add " : "", (mipi_from_rx != NULL) ? "rx runtime" : "");
	memset(mipi_to, 0, sizeof(mipi_config_t));

	base = (mipi_from != NULL) ? mipi_from : mipi_from_rx;
	add = (mipi_from != NULL) ? mipi_from_rx : base;

	memcpy(mipi_to, base, sizeof(mipi_config_t));
	if (base->bypass != NULL) {
		if (bypass_to == NULL) {
			cam_err("no valid bypass_to error\n");
			return -HBN_STATUS_CAM_INVALID_NULL_PTR;
		}
		memcpy(bypass_to, base->bypass, sizeof(mipi_bypass_t));
		mipi_to->bypass = bypass_to;
	}
	camera_vpf_mipi_config_bypass_fix(mipi_to, add, mipi_rx_index);
	/* disable rx for tx only */
	mipi_to->rx_enable = 0;
	ret = camera_vpf_mipi_config_check(mipi_to);
	if (ret < 0)
		return ret;
	cam_dbg("mipi config parse for tx done:\n");
	camera_vpf_mipi_config_show(mipi_to);
	return ret;
}

#ifndef CAM_CONFIG_LIBVPF_EN
/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get dummy vin attr for test without vpf
 *
 * @param[out] vin_attr: the vin attr struct to store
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
static int32_t camera_vpf_dummy_vin_attr(camera_vin_attr_t *vin_attr)
{
	static int32_t flow_id = -1;
	static int32_t rx = -1;
	static int32_t vc = -1;
	static int32_t bus = -1;

	if (vin_attr == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	flow_id = camera_env_get_long(CAMENV_VPF_DUMMY_FLOW, flow_id + 1);
	vc = camera_env_get_long(CAMENV_VPF_DUMMY_VC, (vc + 1) % 4);
	rx = camera_env_get_long(CAMENV_VPF_DUMMY_RX, (vc == 0) ? (rx + 1) : rx);
	bus = camera_env_get_long(CAMENV_VPF_DUMMY_BUS, (vc == 0) ? (bus + 1) : bus);

	vin_attr->flow_id = (uint32_t)flow_id;
	vin_attr->mipi_en = 1U;
	vin_attr->mipi_rx = (uint32_t)rx;
	vin_attr->vc_index = (uint32_t)vc;
	vin_attr->ipi_channels = 1U;

	vin_attr->vcon_attr.attr_valid = VCON_ATTR_V_BUS_MAIN | VCON_ATTR_V_MIPI_RX;
	vin_attr->vcon_attr.bus_main = bus;
	vin_attr->vcon_attr.rx_phy_mode = 1;
	vin_attr->vcon_attr.rx_phy_index = rx;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get dummy vin attr tx for test without vpf
 *
 * @param[out] vin_attr: the vin attr struct to store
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
static int32_t camera_vpf_dummy_vin_attr_tx(camera_vin_attr_t *vin_attr)
{
	static int32_t flow_id = -1;
	static int32_t tx = -1;
	static int32_t vc = -1;
	static int32_t bus = -1;

	if (vin_attr == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	flow_id = camera_env_get_long(CAMENV_VPF_DUMMY_FLOW, flow_id + 1);
	vc = camera_env_get_long(CAMENV_VPF_DUMMY_VC, (vc + 1) % 4);
	rx = camera_env_get_long(CAMENV_VPF_DUMMY_RX, (vc == 0) ? (rx + 1) : rx);
	bus = camera_env_get_long(CAMENV_VPF_DUMMY_BUS, (vc == 0) ? (bus + 1) : bus);

	vin_attr->flow_id = (uint32_t)flow_id;
	vin_attr->mipi_en = 1U;
	vin_attr->mipi_rx = (uint32_t)rx;
	vin_attr->vc_index = (uint32_t)vc;
	vin_attr->ipi_channels = 1U;

	vin_attr->vcon_attr.attr_valid = VCON_ATTR_V_BUS_MAIN | VCON_ATTR_V_MIPI_TX;
	vin_attr->vcon_attr.bus_main = bus;
	vin_attr->vcon_attr.tx_phy_mode = 1;
	vin_attr->vcon_attr.tx_phy_index = tx;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set dummy vin inter attr for test without vpf
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] vint_attr: the vin inter attr struct to set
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
static int32_t camera_vpf_dummy_set_vin_inter(vpf_handle_t vin_fd, vin_inter_attr_t *vint_attr)
{
	vcon_inter_attr_t *vcon_inter;
	mipi_attr_t *mipi_inter;

	if (vint_attr == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	vcon_inter = &vint_attr->vcon_inter_attr;
	mipi_inter = &vint_attr->mipi_inter_attr;

	if (mipi_inter->attr_valid) {
		if (mipi_inter->attach) {
			cam_info("attach mipi%s%s%d: %dlane %dMbps 0x%02x %dvc\n",
				 (mipi_inter->rx_enable) ? " rx" : "",
				 (mipi_inter->tx_enable) ? " tx" : " no tx",
				 mipi_inter->tx_index,
				 mipi_inter->rx_attr.lane, mipi_inter->rx_attr.mipiclk,
				 mipi_inter->rx_attr.datatype, mipi_inter->rx_attr.channel_num);
		} else {
			cam_info("detach mipi%s%s%d\n",
				 (mipi_inter->rx_enable) ? " rx" : "",
				 (mipi_inter->tx_enable) ? " tx" : " no tx",
				 mipi_inter->tx_index);
		}
	}

	if (vcon_inter->attr_valid) {
		if (vcon_inter->attach) {
			if (vcon_inter->deserial_attach)
				cam_info("attach vin 0x%llx deserial%d:%d sensor%d\n",
					 vin_fd, vcon_inter->deserial_index,
					 vcon_inter->deserial_link, vcon_inter->sensor_index);
			else
				cam_info("attach vin 0x%llx sensor%d\n",
					 vin_fd, vcon_inter->sensor_index);
		} else {
			if (vcon_inter->deserial_attach)
				cam_info("detach vin 0x%llx deserial%d:%d sensor%d\n",
					 vin_fd, vcon_inter->deserial_index,
					 vcon_inter->deserial_link, vcon_inter->sensor_index);
			else
				cam_info("detach vin 0x%llx sensor%d\n",
					 vin_fd, vcon_inter->sensor_index);
		}
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set dummy vin ex attr for test without vpf
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] vin_attr_ex: the vin attr_ex struct to set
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
static int32_t camera_vpf_dummy_set_vin_attr_ex(vpf_handle_t vin_fd, vin_attr_ex_t *vin_attr_ex)
{
	mipi_attr_ex_t *mipi_ex_attr;

	if (vin_attr_ex == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	mipi_ex_attr = &vin_attr_ex->mipi_ex_attr;

	if (mipi_ex_attr->attr_valid) {
		if (mipi_ex_attr->rx_ex_mask) {
			cam_info("set mipi rx ex_attr: 0x%x\n", mipi_ex_attr->rx_ex_mask);
		}
		if (mipi_ex_attr->tx_ex_mask) {
			cam_info("set mipi tx ex_attr: 0x%x\n", mipi_ex_attr->tx_ex_mask);
		}
	}

	return RET_OK;
}
#endif

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get the gpio index and level by mask from vin attr
 *
 * @param[in] vin_attr: the vin attr struct
 * @param[in] m_enable: the enable mask of this type, all start as bit0
 * @param[in] m_level: the level mask of enable, all start as bit0
 * @param[in] name: the gpio name as vcon_gpio_e enum
 * @param[out] gpio: the gpio index get from vin attr
 * @param[out] level: the gpio level get from m_level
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
int32_t camera_vpf_vin_get_gpio(camera_vin_attr_t *vin_attr, int32_t m_enable, int32_t m_level,
				enum vcon_gpio_e name, int32_t *gpio, int32_t *level)
{
	vcon_attr_t *vcon_attr;
	int32_t base, lev;
	uint32_t valid;
	static const char *g_vcon_gnames[] = { VCON_GPIO_NAMES_POC, VCON_GPIO_NAMES_DES, \
						VCON_GPIO_NAMES_SER, VCON_GPIO_NAMES_OTH };

	if ((vin_attr == NULL) || (gpio == NULL) || (name >= VGPIO_NUM))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	vcon_attr = &vin_attr->vcon_attr;

//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	if ((name >= VGPIO_POC_BASE) && ((int32_t)name < (VGPIO_POC_BASE + VGPIO_POC_NUM))) {
		base = (int32_t)VGPIO_POC_BASE;
		valid = VCON_ATTR_V_GPIO_POC;
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	} else if ((name >= VGPIO_DES_BASE) && ((int32_t)name < (VGPIO_DES_BASE + VGPIO_DES_NUM))) {
		base = (int32_t)VGPIO_DES_BASE;
		valid = VCON_ATTR_V_GPIO_DES;
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	} else if ((name >= VGPIO_SER_BASE) && ((int32_t)name < (VGPIO_SER_BASE + VGPIO_SER_NUM))) {
		base = (int32_t)VGPIO_SER_BASE;
		valid = VCON_ATTR_V_GPIO_SER;
	} else {
		base = (int32_t)VGPIO_OTH_BASE;
		valid = VCON_ATTR_V_GPIO_OTH;
	}

	if (((uint32_t)m_enable & BIT((uint32_t)name - (uint32_t)base)) == (uint32_t)0) {
		*gpio = 0;
		return RET_OK;
	}
	if (((uint32_t)vcon_attr->attr_valid & valid) == 0U) {
		cam_err("gpio %s enable but no valid attr error\n", g_vcon_gnames[name]);
		return -HBN_STATUS_CAM_VCON_ATTR_ERROR;
	}
	*gpio = vcon_attr->gpios[name];
	lev = (((uint32_t)m_level & BIT((uint32_t)name -(uint32_t)base)) != (uint32_t)0) ? 1 : 0;
	if (level != NULL)
		*level = lev;

	cam_dbg("gpio %s get as gpio%d level %d\n", g_vcon_gnames[name], *gpio, lev);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief show vin_attr struct as debug info
 *
 * @param[in] vin_attr: the vin attr struct to show
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void camera_vpf_vin_attr_show(const camera_vin_attr_t *vin_attr)
{
	const vcon_attr_t *vcon_attr;
	const int32_t *p_attr;
	int32_t i, j, n = 0;
	static const char *g_vcon_anames[] = VCON_ATTR_NAMES;
	static const int32_t g_vcon_vnum[] = VCON_ATTR_V_NUMS;

	if (vin_attr == NULL) {
		cam_err("vin_attr invalid error\n");
		return;
	}

	vcon_attr = &vin_attr->vcon_attr;
	p_attr = &vcon_attr->bus_main;
	cam_dbg("vin_attr : flow%d %s rx %s vcon\n", vin_attr->flow_id,
		(vin_attr->mipi_en != 0U) ? "enable" : "disable",
		(vcon_attr->attr_valid != 0) ? "with" : "without");
	if ((vin_attr->mipi_en != 0U) &&
		(((uint32_t)vcon_attr->attr_valid & VCON_ATTR_V_MIPI_RX) != 0u &&
		 ((uint32_t)vcon_attr->rx_phy_index == vin_attr->mipi_rx)))
		cam_dbg("    mipi : rx%d %d ipi%d\n", vin_attr->mipi_rx,
			vin_attr->ipi_channels, vin_attr->vc_index);
	else if ((vin_attr->mipi_en != (uint32_t)0) && (vcon_attr->rx_phy_index >=0))
		cam_warn("    mipi : rx%d %d ipi%d not match vcon rx%d\n", vin_attr->mipi_rx,
			vin_attr->ipi_channels, vin_attr->vc_index, vcon_attr->rx_phy_index);
	else if ((vin_attr->mipi_en != (uint32_t)0) && (vcon_attr->tx_phy_index >=0))
		cam_dbg("    mipi : rx%d %d ipi%d bypass tx%d\n", vin_attr->mipi_rx,
			vin_attr->ipi_channels, vin_attr->vc_index, vcon_attr->tx_phy_index);
	else
		cam_warn("    mipi : rx%d %d ipi%d not enable\n", vin_attr->mipi_rx,
			vin_attr->ipi_channels, vin_attr->vc_index);
	if (vcon_attr->attr_valid) {
		cam_info("flow%d vcon 0x%x: %s%u i2c%u\n", vin_attr->flow_id, vcon_attr->attr_valid,
			 ((vcon_attr->rx_phy_mode != 0) && (vcon_attr->rx_phy_index >= 0)) ? "rx" : ((vcon_attr->tx_phy_mode != 0) ? "tx" : "no"),
			 ((vcon_attr->rx_phy_mode != 0) && (vcon_attr->rx_phy_index >= 0)) ? vcon_attr->rx_phy_index : ((vcon_attr->tx_phy_mode != 0) ? vcon_attr->tx_phy_index : 0),
			 vcon_attr->bus_main);
		cam_dbg("    vcon : valid 0x%x\n", vcon_attr->attr_valid);
		for (i = 0; (uint64_t)i < ARRAY_SIZE(g_vcon_vnum); i++) {
			if (((uint32_t)vcon_attr->attr_valid & BIT(i)) == (uint32_t)0) {
				n += g_vcon_vnum[i];
				continue;
			}
			for (j = 0; j < g_vcon_vnum[i]; j++) {
				//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS], ## violation reason SYSSW_V_18.1_01
				if ((p_attr[n+j] == VCON_ATTR_INVALID) ||
					(((VCON_ATTR_V_GPIO & BIT(i)) != (uint32_t)0) && (p_attr[n+j] == VCON_ATTR_INVGPIO)))
					continue;
				cam_dbg("%12s : %d\n", g_vcon_anames[n+j], p_attr[n+j]);
			}
			n += g_vcon_vnum[i];
		}
	} else {
		cam_warn("flow%d vcon 0x%x: invalid\n", vin_attr->flow_id, vcon_attr->attr_valid);
	}
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get camera vin attr struct by vin handle from vpf
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[out] vin_attr: the vin attr struct to store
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
int32_t camera_vpf_get_vin_attr(vpf_handle_t vin_fd, camera_vin_attr_t *vin_attr)
{
	int32_t ret;

#ifdef CAM_CONFIG_LIBVPF_EN
	vin_node_attr_t vnode_attr = { 0 };

	if (vin_attr == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	ret = hbn_vnode_get_attr(vin_fd, &vnode_attr);
	if (ret < 0) {
		cam_err("get vin_node 0x%llx attr error %d\n", vin_fd, ret);
		return ret;
	}

	vin_attr->flow_id = vnode_attr.flow_id;
	vin_attr->mipi_en = vnode_attr.cim_attr.mipi_en;
	vin_attr->mipi_rx = vnode_attr.cim_attr.mipi_rx;
	vin_attr->vc_index = vnode_attr.cim_attr.vc_index;
	vin_attr->ipi_channels = vnode_attr.cim_attr.ipi_channels;

	memcpy(&vin_attr->vcon_attr, &vnode_attr.vcon_attr, sizeof(vcon_attr_t));
#else
	ret = camera_vpf_dummy_vin_attr(vin_attr);
#endif
	if (ret == 0)
		camera_vpf_vin_attr_show(vin_attr);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get camera vin attr struct for tx by vin handle from vpf
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] tx_index: tx index if >= 0
 * @param[out] vin_attr: the vin attr struct to store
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
int32_t camera_vpf_get_vin_attr_tx(vpf_handle_t vin_fd, int32_t tx_index, camera_vin_attr_t *vin_attr)
{
	int32_t ret;

#ifdef CAM_CONFIG_LIBVPF_EN
	vin_node_attr_t vnode_attr = {
		.vcon_attr = {
			.rx_phy_mode = 0,
			.tx_phy_mode = 1,
		},
	};

	if (vin_attr == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	vnode_attr.vcon_attr.tx_phy_index = tx_index;
	ret = hbn_vnode_get_attr(vin_fd, &vnode_attr);
	if (ret < 0) {
		cam_err("get vin_node 0x%llx attr error %d\n", vin_fd, ret);
		return ret;
	}

	vin_attr->flow_id = vnode_attr.flow_id;
	vin_attr->mipi_en = vnode_attr.cim_attr.mipi_en;
	vin_attr->mipi_rx = vnode_attr.cim_attr.mipi_rx;
	vin_attr->vc_index = vnode_attr.cim_attr.vc_index;
	vin_attr->vc_index = vnode_attr.cim_attr.vc_index;
	vin_attr->ipi_channels = vnode_attr.cim_attr.ipi_channels;

	memcpy(&vin_attr->vcon_attr, &vnode_attr.vcon_attr, sizeof(vcon_attr_t));
#else
	ret = camera_vpf_dummy_vin_attr_tx(vin_attr);
#endif
	if (ret == 0)
		camera_vpf_vin_attr_show(vin_attr);
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief attach/detach vin by inter_attr
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] vint_attr: the vin inter attr to attach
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
static int32_t camera_vpf_set_vin_inter(vpf_handle_t vin_fd, vin_inter_attr_t *vint_attr)
{
	int32_t ret;

	if ((vin_fd == 0L) || (vint_attr == NULL)) {
		cam_err("param vin %llx inter_attr %p error\n", vin_fd, vint_attr);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

#ifdef CAM_CONFIG_LIBVPF_EN
	ret = hbn_vnode_set_inter_attr(vin_fd, vint_attr);
#else
	ret = camera_vpf_dummy_set_vin_inter(vin_fd, vint_attr);
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief ex_attr set for mipi param
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] vin_attr_ex: the vin ex attr to set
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
static int32_t camera_vpf_set_vin_attr_ex(vpf_handle_t vin_fd, vin_attr_ex_t *vin_attr_ex)
{
	int32_t ret;

	if ((vin_fd == 0L) || (vin_attr_ex == NULL)) {
		cam_err("param vin 0x%llx attr_ex %p error\n", vin_fd, vin_attr_ex);
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

#ifdef CAM_CONFIG_LIBVPF_EN
	ret = hbn_vnode_set_attr_ex(vin_fd, vin_attr_ex);
#else
	ret = camera_vpf_dummy_set_vin_attr_ex(vin_fd, vin_attr_ex);
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief mipi inter attr get by mipi config struct
 *
 * @param[out] mipi_inter: the mipi inter attr struct
 * @param[out] vcon_inter: the vcon inter attr struct
 * @param[in] mipi_config: the mipi config struct
 * @param[in] for_tx: this mipi config is set fo tx?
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
static int32_t camera_vpf_mipi_inter_by_config(mipi_attr_t *mipi_inter, vcon_inter_attr_t *vcon_inter,
			mipi_config_t *mipi_config, int32_t attach, int32_t for_tx)
{
	if ((mipi_inter == NULL) || (mipi_config == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	mipi_inter->rx_enable = mipi_config->rx_enable;
	if (mipi_inter->rx_enable != 0)
		memcpy(&mipi_inter->rx_attr, &mipi_config->rx_attr, sizeof(mipi_host_cfg_t));

	if (mipi_config->bypass != NULL) {
		/* only for tx or tx_with_rx: enable tx */
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		if ((for_tx != 0) || (camera_env_get_bool(CAMENV_MIPI_TX_WITH_RX, FALSE) == TRUE)) {
			mipi_inter->tx_enable = (mipi_config->bypass->tx_index / (int32_t)CAM_CONFIG_TX_MAX) + 1;
			mipi_inter->tx_index = mipi_config->bypass->tx_index % (int32_t)CAM_CONFIG_TX_MAX;
			memcpy(&mipi_inter->tx_attr, &mipi_config->bypass->tx_attr, sizeof(mipi_dev_cfg_t));
		}
		if (vcon_inter != NULL) {
			vcon_inter->tx_attach = 1;
			vcon_inter->tx_index = mipi_config->bypass->tx_index % (int32_t)CAM_CONFIG_TX_MAX;
		}
	}

	if ((mipi_inter->rx_enable != 0) || (mipi_inter->tx_enable != 0)) {
		mipi_inter->attr_valid = 1;
		mipi_inter->attach = attach;
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief mipi ex attr get by mipi config struct
 *
 * @param[out] mipi_ex: the mipi ex attr struct
 * @param[in] mipi_config: the mipi config struct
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
static int32_t camera_vpf_mipi_ex_by_config(mipi_attr_ex_t *mipi_ex, mipi_config_t *mipi_config)
{
	if ((mipi_ex == NULL) || (mipi_config == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (mipi_config->rx_enable) {
		mipi_ex->rx_ex_mask = mipi_config->rx_ex_mask;
		if (mipi_ex->rx_ex_mask != 0UL)
			memcpy(&mipi_ex->rx_attr_ex, &mipi_config->rx_attr_ex, sizeof(mipi_host_param_t));
	}

	if (mipi_config->bypass != NULL) {
		mipi_ex->tx_ex_mask = mipi_config->bypass->tx_ex_mask;
		if (mipi_ex->tx_ex_mask != 0UL)
			memcpy(&mipi_ex->tx_attr_ex, &mipi_config->bypass->tx_attr_ex, sizeof(mipi_dev_param_t));
	}

	if ((mipi_ex->rx_ex_mask != 0UL) || (mipi_ex->tx_ex_mask != 0UL))
		mipi_ex->attr_valid = 1;

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera sensor from vin with txser
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] ipi_index: the ipi index to reset
 * @param[in] ipi_enable: the mipi config struct to detach set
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
int32_t camera_vpf_mipi_ipi_reset(vpf_handle_t vin_fd, uint32_t ipi_index, uint32_t ipi_enable)
{
	int32_t ret;
	vin_attr_ex_t vin_attr_ex = { 0 };

	vin_attr_ex.ex_attr_type = VIN_DYNAMIC_IPI_RESET;
	vin_attr_ex.ipi_reset = (0x10000U << ipi_index) | (ipi_enable & 0xFFFFU);

	ret = camera_vpf_set_vin_attr_ex(vin_fd, &vin_attr_ex);
	if (ret < 0) {
		cam_err("ipi %u reset as %u-%s error %d\n", ipi_index, ipi_enable,
			(ipi_enable != 0U) ? "enable" : "disable", ret);
		return ret;
	} else {
		cam_info("ipi %u reset as %u-%s\n", ipi_index, ipi_enable,
			(ipi_enable != 0U) ? "enable" : "disable");
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief attach camera sensor to vin without deserial
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] camera_index: the camera sensor index to attach
 * @param[in] mipi_config: the mipi config struct to attach set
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t camera_vpf_vin_attach_camera(vpf_handle_t vin_fd, int32_t camera_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	vin_attr_ex_t vin_attr_ex = { 0 };
	vcon_inter_attr_t *vcon_inter = &vint_attr.vcon_inter_attr;
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;
	mipi_attr_ex_t *mipi_ex = &vin_attr_ex.mipi_ex_attr;

	vcon_inter->attr_valid = 1;
	vcon_inter->attach = 1;
	vcon_inter->sensor_attach = 1;
	vcon_inter->sensor_index = camera_index;

	if (mipi_config != NULL) {
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, vcon_inter, mipi_config, 1, 0);

		(void)camera_vpf_mipi_ex_by_config(mipi_ex, mipi_config);
		if (mipi_ex->attr_valid != 0) {
			vin_attr_ex.ex_attr_type = VIN_STATIC_MIPI_ATTR;
			ret = camera_vpf_set_vin_attr_ex(vin_fd, &vin_attr_ex);
			if (ret < 0) {
				cam_err("attach camera%d set vin 0x%llx mipi ex_attr error %d\n",
					camera_index, vin_fd, ret);
				return ret;
			} else {
				cam_dbg("attach camera%d set vin 0x%llx mipi ex_attr done\n",
					camera_index, vin_fd);
			}
		}
	}

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("attach camera%d to vin 0x%llx error %d\n", camera_index, vin_fd, ret);
	else
		cam_info("attach camera%d to vin 0x%llx done\n", camera_index, vin_fd);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera sensor from vin without deserial
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] camera_index: the camera sensor index to detach
 * @param[in] mipi_config: the mipi config struct to detach set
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
int32_t camera_vpf_vin_detach_camera(vpf_handle_t vin_fd, int32_t camera_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	vcon_inter_attr_t *vcon_inter = &vint_attr.vcon_inter_attr;
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;

	vcon_inter->attr_valid = 1;
	vcon_inter->attach = 0;
	vcon_inter->sensor_attach = 1;
	vcon_inter->sensor_index = camera_index;

	if (mipi_config != NULL)
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, vcon_inter, mipi_config, 0, 0);

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("detach camera%d from vin 0x%llx error %d\n", camera_index, vin_fd, ret);
	else
		cam_info("detach camera%d to vin 0x%llx done\n", camera_index, vin_fd);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief attach camera sensor to vin with deserial
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] deserial_index: the deserial index to attach
 * @param[in] deserial_link: the deserial link to attach
 * @param[in] camera_index: the camera sensor index to attach
 * @param[in] mipi_config: the mipi config struct to attach set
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t camera_vpf_vin_attach_deserial(vpf_handle_t vin_fd, int32_t deserial_index, int32_t deserial_link,
				int32_t camera_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	vin_attr_ex_t vin_attr_ex = { 0 };
	vcon_inter_attr_t *vcon_inter = &vint_attr.vcon_inter_attr;
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;
	mipi_attr_ex_t *mipi_ex = &vin_attr_ex.mipi_ex_attr;

	vcon_inter->attr_valid = 1;
	vcon_inter->attach = 1;
	vcon_inter->deserial_attach = 1;
	vcon_inter->deserial_index = deserial_index;
	vcon_inter->deserial_link = deserial_link;
	vcon_inter->sensor_attach = 1;
	vcon_inter->sensor_index = camera_index;

	if (mipi_config != NULL) {
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, vcon_inter, mipi_config, 1, 0);

		(void)camera_vpf_mipi_ex_by_config(mipi_ex, mipi_config);
		if (mipi_ex->attr_valid != 0) {
			vin_attr_ex.ex_attr_type = VIN_STATIC_MIPI_ATTR;
			ret = camera_vpf_set_vin_attr_ex(vin_fd, &vin_attr_ex);
			if (ret < 0) {
				cam_err("attach deserial%d:%d set vin 0x%llx mipi ex_attr error %d\n",
					deserial_index, deserial_link, vin_fd, ret);
				return ret;
			} else {
				cam_dbg("attach deserial%d:%d set vin 0x%llx mipi ex_attr done\n",
					deserial_index, deserial_link, vin_fd);
			}
		}
	}

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("attach deserial%d:%d camera%d to vin 0x%llx error %d\n",
			deserial_index, deserial_link, camera_index, vin_fd, ret);
	else
		cam_info("attach deserial%d:%d camera%d to vin 0x%llx done\n",
			deserial_index, deserial_link, camera_index, vin_fd);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera sensor from vin with deserial
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] deserial_index: the deserial index to detach
 * @param[in] deserial_link: the deserial link to detach
 * @param[in] camera_index: the camera sensor index to detach
 * @param[in] mipi_config: the mipi config struct to detach set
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
int32_t camera_vpf_vin_detach_deserial(vpf_handle_t vin_fd, int32_t deserial_index, int32_t deserial_link,
				int32_t camera_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	vcon_inter_attr_t *vcon_inter = &vint_attr.vcon_inter_attr;
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;

	vcon_inter->attr_valid = 1;
	vcon_inter->attach = 0;
	vcon_inter->deserial_attach = 1;
	vcon_inter->deserial_index = deserial_index;
	vcon_inter->deserial_link = deserial_link;
	vcon_inter->sensor_attach = 1;
	vcon_inter->sensor_index = camera_index;

	if (mipi_config != NULL)
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, vcon_inter, mipi_config, 0, 0);

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("detach deserial%d:%d camera%d from vin 0x%llx error %d\n",
			deserial_index, deserial_link, camera_index, vin_fd, ret);
	else
		cam_info("detach deserial%d:%d camera%d from vin 0x%llx done\n",
			deserial_index, deserial_link, camera_index, vin_fd);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief attach camera sensor to vin with txser
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] txser_index: the txser index to attach
 * @param[in] mipi_config: the mipi config struct to attach set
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t camera_vpf_vin_attach_txser(vpf_handle_t vin_fd, int32_t txser_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	vin_attr_ex_t vin_attr_ex = { 0 };
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;
	mipi_attr_ex_t *mipi_ex = &vin_attr_ex.mipi_ex_attr;

	if (mipi_config != NULL) {
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, NULL, mipi_config, 1, 1);

		(void)camera_vpf_mipi_ex_by_config(mipi_ex, mipi_config);
		if (mipi_ex->attr_valid != 0) {
			vin_attr_ex.ex_attr_type = VIN_STATIC_MIPI_ATTR;
			ret = camera_vpf_set_vin_attr_ex(vin_fd, &vin_attr_ex);
			if (ret < 0) {
				cam_err("attach txser%d set vin 0x%llx mipi ex_attr error %d\n",
					txser_index, vin_fd, ret);
				return ret;
			} else {
				cam_dbg("attach txser%d set vin 0x%llx mipi ex_attr done\n",
					txser_index, vin_fd);
			}
		}
	}

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("attach txser%d to vin 0x%llx error %d\n", txser_index, vin_fd, ret);
	else
		cam_info("attach txser%d to vin 0x%llx done\n", txser_index, vin_fd);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief detach camera sensor from vin with txser
 *
 * @param[in] vin_fd: the vin handle fd
 * @param[in] txser_index: the txser index to detach
 * @param[in] mipi_config: the mipi config struct to detach set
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
int32_t camera_vpf_vin_detach_txser(vpf_handle_t vin_fd, int32_t txser_index, mipi_config_t *mipi_config)
{
	int32_t ret = 0;
	vin_inter_attr_t vint_attr = { 0 };
	mipi_attr_t *mipi_inter = &vint_attr.mipi_inter_attr;

	if (mipi_config != NULL)
		(void)camera_vpf_mipi_inter_by_config(mipi_inter, NULL, mipi_config, 0, 1);

	ret = camera_vpf_set_vin_inter(vin_fd, &vint_attr);
	if (ret < 0)
		cam_err("detach txser%d from vin 0x%llx error %d\n", txser_index, vin_fd, ret);
	else
		cam_info("detach txser%d from vin 0x%llx done\n", txser_index, vin_fd);

	return ret;
}
