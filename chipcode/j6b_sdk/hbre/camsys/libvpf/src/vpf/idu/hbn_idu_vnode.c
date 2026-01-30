/*
 * hbre/camsys/libvpf/src/vpf/idu/idu_vnode.c
 *
 * Copyright (C) 2020 horizon
 *
 *
 */

#include <stdio.h>
#include <string.h>
#ifndef HOBOT_MCU_CAMSYS
#ifdef __linux__
#include <bits/stdint-intn.h>
#endif
#include <sys/ioctl.h>
#endif
#include <sys/stat.h>
#include <unistd.h>
#include <hbn_vpf_interface.h>
#include <vpf_ioctl.h>
#include <vpf_log.h>
#include "hbn_idu_cfg.h"
#include "hbn_idu_vnode.h"
#include "vpf_inter_data_info.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static hbn_version_t g_idu_vnode_version = { 1, 0 };
static hbn_vnode_handle_t g_idu_vnode_handle[MAX_DISP_NUM] = {0};
static disp_cfg_t g_disp_cfg[MAX_DISP_NUM] = {0};
static uint32_t g_hbmem_opened = 0; //ion open control
static int32_t g_hbmem_status = -1; //ion open control

hobot_status idu_vnode_start(vnode_entity_t *vnode);
hobot_status idu_vnode_stop(vnode_entity_t *vnode);
#define MAX_DISP_CAPTURE_FRAME 6U

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_vnode_open(vnode_entity_t *vnode)
{
	char name[50];
	int32_t ret;
	int32_t i;
	vpf_log("open idu vnode\n");
	snprintf(vnode->name, sizeof(vnode->name), "idu%d", vnode->hw_id);
	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
		snprintf(name, sizeof(name), "/dev/idu%d_ich%d", vnode->hw_id, i);
		vnode->ichn_fd[i] = vpf_node_open(name);
		if (vnode->ichn_fd[i] > 0) {
			vnode->ichn_active |= 1U << (uint8_t)i;
		} else {
			vpf_err("Open input channel %s failed\n", name);
			ret = -HB_DISP_OPEN_DEVICE_FAIL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_open_ichn;
		}
	}

	for (i = 0; i < (int32_t)OCHN_NUM; i++) {
		snprintf(name, sizeof(name), "/dev/idu%d_och%d", vnode->hw_id, i);
		vnode->ochn_fd[i] = vpf_node_open(name);
		if (vnode->ochn_fd[i] > 0) {
			vnode->ochn_active |= 1U << (uint8_t)i;
		} else {
			vpf_err("Open output channel %s failed\n", name);
			ret = -HB_DISP_OPEN_DEVICE_FAIL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_open_ochn;
		}
	}

	ret = hbn_check_version(vnode->ichn_fd[0], &g_idu_vnode_version);
	if (ret < 0) {
		vpf_err("idu vnode check version failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_open_ochn;
	}

	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
		ret = vpf_ioc_bind_ctx(vnode->ichn_fd[i], &vnode->ctx_id);
		if (ret < 0) {
			vpf_err("Input channel %d bind ctx %d filed\n", i, vnode->ctx_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_open_ochn;
		}
	}

	for (i = 0; i < (int32_t)OCHN_NUM; i++) {
		ret = vpf_ioc_bind_ctx(vnode->ochn_fd[i], &vnode->ctx_id);
		if (ret < 0) {
			vpf_err("Onput channel %d bind ctx %d filed\n", i, vnode->ctx_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_open_ochn;
		}
	}
	vnode->start_status = 0;
	vnode->vnode_start = idu_vnode_start;
	vnode->vnode_stop = idu_vnode_stop;

	if (g_hbmem_opened == 0U) {
		g_hbmem_status = hb_mem_module_open();
		if (g_hbmem_status) {
			vpf_err("hb_mem_module_open failed ret %d\n", g_hbmem_status);
			return g_hbmem_status;
		}
		g_hbmem_opened = 1;
	} else {
		g_hbmem_opened++;
	}

	vpf_log("open ichn %x ochn%x\n", vnode->ichn_active, vnode->ochn_active);

	return 0;

err_open_ochn:
	for (i = 0; i < (int32_t)OCHN_NUM; i++) {
		if (vnode->ochn_fd[i] > 0) {
			close(vnode->ochn_fd[i]);
		}
	}

err_open_ichn:
	for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
		if (vnode->ichn_fd[i] > 0) {
			close(vnode->ichn_fd[i]);
		}
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_vnode_close(vnode_entity_t *vnode)
{
	int32_t ret = 0;
	disp_cfg_t *disp_cfg = NULL;

	vpf_log("%s\n",__func__);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	disp_cfg = vnode->priv_data;
	if (disp_cfg == NULL) {
		vpf_err("disp cfg is NULL\n");
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (g_hbmem_opened > 0U) {
		g_hbmem_opened--;
	}

	if (g_hbmem_opened == 0U && g_hbmem_status == 0) {
		ret = hb_mem_module_close();
		if (ret) {
			vpf_err("hb_mem_module_close failed ret %d\n", ret);
			return ret;
		}
		g_hbmem_status = -1;
	}
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (disp_cfg->board_info.type == SERDES) {
		ret = hbn_disp_board_deinit(&disp_cfg->board_info);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("[idu%d] Failed to deinit board (ret = %d)\n", vnode->hw_id, ret);
			return -HB_DISP_FAILED;
		}
	} else if (disp_cfg->board_info.type == TXSER) {
		ret = hbn_disp_txser_deinit(disp_cfg);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("[idu%d] Failed to deinit txser (ret = %d)\n", disp_cfg->disp_id, ret);
			return -HB_DISP_FAILED;
		}
	} else {
		/* Nothing need to do */
	}

	g_idu_vnode_handle[vnode->hw_id] = 0;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_get_dpi_clk_rate(hbn_vnode_handle_t vnode_fd, uint64_t *dpiclk_rate)
{
	int32_t ret = 0;
	vpf_ext_ctrl_t ext_ctrl;

	ext_ctrl.id = (uint32_t)DISPLAY_EXT_GET_DPICLK;
	ext_ctrl.arg = (void *)dpiclk_rate;
#ifdef __QNX__
	ext_ctrl.data_size = (int32_t)sizeof(uint64_t);
#endif

	ret = hbn_vnode_get_ctrl(vnode_fd, &ext_ctrl);
	if (0 != ret) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Failed to get dpi clk rate(ret = %d)\n", ret);
		return -HB_DISP_GET_DISP_DONE_FAIL;
	}

	vpf_dbg("get dpi clk rate(ret = %lld)\n", *dpiclk_rate);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t idu_vnode_init(void *idu)
{
	int32_t ret = 0;
	uint32_t i;
	disp_cfg_t *disp_cfg;
	uint32_t disp_node_id;
	hbn_vnode_handle_t vnode_magic_id;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	hbn_buf_alloc_attr_t alloc_attr;
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	uint64_t dpi_clk = 0;
#endif
	vnode_entity_t *vnode = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	disp_cfg = (disp_cfg_t *)idu;
	disp_node_id = disp_cfg->ctx_id;
	if (disp_node_id != 0U) {
		vpf_err("Invalid idu vnode id[%d]\n", disp_node_id);
		return -HB_DISP_INVALID_DISP_ID;
	}

	if (disp_cfg->disp_id >= MAX_DISP_NUM) {
		vpf_err("Invalid display id\n");
		return -HB_DISP_INVALID_DISP_ID;
	}

	if (g_idu_vnode_handle[disp_cfg->disp_id] != 0) {
		vpf_log("idu%d node[%d] allready init\n", disp_cfg->disp_id, disp_node_id);
		return g_idu_vnode_handle[disp_cfg->disp_id];
	}

	ret = hbn_vnode_open(HB_IDU, disp_cfg->disp_id, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		vpf_err("idu%d open fail\n", disp_cfg->disp_id);
		return ret;
	}


	vnode = magic_fd_trans_vnode(vnode_magic_id);
	if (vnode == NULL) {
		vpf_err("Failed to get vnode (magic_id = %lld)\n", vnode_magic_id);
		hbn_vnode_close(vnode_magic_id);
		return -HB_DISP_INPUT_POINTER_NULL;
	}
	memcpy(&g_disp_cfg[disp_cfg->disp_id], disp_cfg, sizeof(disp_cfg_t));
	board_info_binding(&g_disp_cfg[disp_cfg->disp_id].board_info, &disp_cfg->output_cfg.dsi_cfg);
	vnode->priv_data = &g_disp_cfg[disp_cfg->disp_id];

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	idu_get_dpi_clk_rate(vnode_magic_id, &dpi_clk);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (dpi_clk == MAX_PLUS_IDU_PCLK) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		disp_cfg->output_cfg.timing.pix_rate = MAX_PLUS_IDU_PCLK / 1000U;
		ret = idu_cal_timing_param(disp_cfg->output_cfg.width,
					disp_cfg->output_cfg.height,
					disp_cfg->output_cfg.csi_tx_cfg.fps,
					&disp_cfg->output_cfg.timing.pix_rate,
					&disp_cfg->output_cfg.timing.hbp,
					&disp_cfg->output_cfg.timing.hfp,
					&disp_cfg->output_cfg.timing.hs,
					&disp_cfg->output_cfg.timing.vbp,
					&disp_cfg->output_cfg.timing.vfp,
					&disp_cfg->output_cfg.timing.vs);
		if (ret) {
			vpf_err("Calculation %dx%d@%d timing param failed\n", disp_cfg->output_cfg.width,
						disp_cfg->output_cfg.height,
						disp_cfg->output_cfg.csi_tx_cfg.fps);
			return ret;
		}
	}
#endif

	ret = hbn_vnode_set_attr(vnode_magic_id, disp_cfg);
	if (ret < 0) {
		vpf_err("idu%d set attr fail\n", disp_cfg->disp_id);
		hbn_vnode_close(vnode_magic_id);
		return ret;
	}


	for (i = 0; i < (uint32_t)IDU_ICHN_NUM; i++) {
		ret = hbn_vnode_set_ichn_attr(vnode_magic_id, i, &disp_cfg->channel_base_cfg[i]);
		if (ret < 0) {
			vpf_err("Set ichn%d attr failed.\n", i);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
	}

	ret = hbn_vnode_set_ochn_attr( vnode_magic_id, disp_cfg->output_cfg.out_sel, &disp_cfg->output_cfg);
	if (0 != ret) {
		vpf_err("Failed to set idu%d output%d attribute[%d]\n",
			 disp_cfg->disp_id,
			 disp_cfg->output_cfg.out_sel,
			 ret);
		hbn_vnode_close(vnode_magic_id);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (disp_cfg->board_info.type == SERDES) {
		ret = hbn_disp_board_init(&g_disp_cfg[disp_cfg->disp_id].board_info);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("[idu%d] Failed to init serdes (ret = %d)\n", disp_cfg->disp_id, ret);
			hbn_vnode_close(vnode_magic_id);
			return -HB_DISP_FAILED;
		}
	} else if (disp_cfg->board_info.type == TXSER) {
		ret = hbn_disp_txser_init(&g_disp_cfg[disp_cfg->disp_id]);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("[idu%d] Failed to init serdes (ret = %d)\n", disp_cfg->disp_id, ret);
			hbn_vnode_close(vnode_magic_id);
			return -HB_DISP_FAILED;
		}
	} else {
		/* Nothing need to do */
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	ret = hbn_vnode_set_ochn_attr( vnode_magic_id, (uint32_t)OCHN_WRITEBACK, &disp_cfg->output_cfg);
	if (HBN_STATUS_SUCESS != ret) {
		vpf_err("Failed to set idu%d output%d attribute[%d]\n",
			disp_cfg->disp_id,
			OCHN_WRITEBACK,
			ret);
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if (disp_cfg->board_info.type == SERDES) {
			hbn_disp_board_deinit(&g_disp_cfg[disp_cfg->disp_id].board_info);
		} else if (disp_cfg->board_info.type == TXSER) {
			hbn_disp_txser_deinit(&g_disp_cfg[disp_cfg->disp_id]);
		} else {
			/* Nothing need to do */
		}
		hbn_vnode_close(vnode_magic_id);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}

	memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
	alloc_attr.buffers_num = MAX_DISP_CAPTURE_FRAME;
	alloc_attr.is_contig = 1;
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED
			 | (uint64_t)HB_MEM_USAGE_HW_DISPLAY | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF);
	ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, (uint32_t)OCHN_WRITEBACK, &alloc_attr);
	if (ret < 0) {
		vpf_err("Failed to set idu%d ochn%d buffer[%d]\n",
			disp_cfg->disp_id,
			OCHN_WRITEBACK,
			ret);
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if (disp_cfg->board_info.type == SERDES) {
			hbn_disp_board_deinit(&g_disp_cfg[disp_cfg->disp_id].board_info);
		} else if (disp_cfg->board_info.type == TXSER) {
			hbn_disp_txser_deinit(&g_disp_cfg[disp_cfg->disp_id]);
		} else {
			/* Nothing need to do */
		}
		hbn_vnode_close(vnode_magic_id);
		return -HB_DISP_SET_OUT_CFG_FAIL;
	}
#endif
	g_idu_vnode_handle[disp_cfg->disp_id] = vnode_magic_id;

	return vnode_magic_id;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t idu_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	disp_cfg_t disp_cfg;

	ret = idu_node_parser_config(root, &disp_cfg);
	if (ret < 0)
		return ret;

	return idu_vnode_init(&disp_cfg);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status idu_vnode_start(vnode_entity_t *vnode)
{
	int32_t ret = 0;
	int32_t i;
	disp_cfg_t *disp_cfg = NULL;

	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ERR_UNKNOW;
	}
	(void)pthread_mutex_lock(&vnode->lock);
	vpf_log("%s idu_vnode_start\n", vnode->name);
	if (vnode->start_status == 0) {

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		disp_cfg = vnode->priv_data;
		if (disp_cfg == NULL) {
			vpf_err("disp cfg is NULL\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		if (disp_cfg->board_info.type != NONE_BOARD) {
			ret = hbn_disp_board_start(&disp_cfg->board_info);
			if (ret) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("[P%d]Failed to start board %s\n", vnode->hw_id, g_disp_cfg[vnode->hw_id].board_info.serial_info.serial_name);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if ((vnode->ichn_active & 1U << (uint8_t)OCHN_WRITEBACK) != 0U && (vnode->ochn_init_state & 1U << (uint8_t)OCHN_WRITEBACK) != 0U) {
			ret = vpf_ioc_start(vnode->ochn_fd[OCHN_WRITEBACK]);
			if (ret < 0) {
				vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
				ret = -HBN_STATUS_ERR_UNKNOW;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto err;
			}
		}

		for (i = 0; i < (int32_t)OCHN_WRITEBACK; i++) {
			if ((vnode->ochn_active & 1U << (uint8_t)i) != 0U && (vnode->ochn_init_state & 1U << (uint8_t)i) != 0U) {
				ret = vpf_ioc_start(vnode->ochn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
#else
		if ((vnode->ochn_active & 1U << (uint8_t)OCHN_MIPI_CSI_DEV) != 0U && (vnode->ochn_init_state & 1U << (uint8_t)OCHN_MIPI_CSI_DEV) != 0U) {
				ret = vpf_ioc_start(vnode->ochn_fd[OCHN_MIPI_CSI_DEV]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
#endif

		for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
			if ((vnode->ichn_active & 1U << (uint8_t)i) != 0U && (vnode->ichn_init_state & 1U << (uint8_t)i) != 0U) {
				ret = vpf_ioc_start(vnode->ichn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_start failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		vpf_log("%s start done\n", vnode->name);
	}
	vnode->start_status += 1;
	if (vnode->start_status > (int32_t)IDU_ICHN_NUM) {
		vnode->start_status = (int32_t)IDU_ICHN_NUM;
		vpf_err("%s: status cnt error\n", vnode->name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
err:
	(void)pthread_mutex_unlock(&vnode->lock);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hobot_status idu_vnode_stop(vnode_entity_t *vnode)
{
	int32_t ret = 0;
	int32_t i;
	disp_cfg_t *disp_cfg = NULL;

	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ERR_UNKNOW;
	}
	(void)pthread_mutex_lock(&vnode->lock);
	vpf_log("%s idu_vnode_stop\n", vnode->name);
	if (vnode->start_status == 1) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		disp_cfg = vnode->priv_data;
		if (disp_cfg == NULL) {
			vpf_err("disp cfg is NULL\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

		if (disp_cfg->board_info.type != NONE_BOARD) {
			ret = hbn_disp_board_stop(&disp_cfg->board_info);
			if (ret) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("Failed to stop board\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
		}

		for (i = 0; i < (int32_t)IDU_ICHN_NUM; i++) {
			if ((vnode->ichn_active & 1U << (uint8_t)i) != 0U && (vnode->ichn_init_state & 1U << (uint8_t)i) != 0U) {
				ret = vpf_ioc_stop(vnode->ichn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_stop failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		for (i = 0; i < (int32_t)OCHN_NUM; i++) {
			if ((vnode->ochn_active & 1U << (uint8_t)i) != 0U && (vnode->ochn_init_state & 1U << (uint8_t)i) != 0U) {
				ret = vpf_ioc_stop(vnode->ochn_fd[i]);
				if (ret < 0) {
					vpf_err("%s: vpf_ioc_stop failed\n", vnode->name);
					ret = -HBN_STATUS_ERR_UNKNOW;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err;
				}
			}
		}
		vpf_log("%s stop done\n", vnode->name);
	}
	vnode->start_status -= 1;
	if (vnode->start_status < 0) {
		vnode->start_status = 0;
		vpf_err("%s: status cnt error\n", vnode->name);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
err:
	(void)pthread_mutex_unlock(&vnode->lock);
	return ret;
}
