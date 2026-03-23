/**
 * @file: hobot_dev_cim.c
 * @
 * @NO{S10E04C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright TIMEOUT_CNT19 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifdef __linux__
#include <linux/types.h>
#endif
#include "cim_hw_api.h"
#include "hobot_cim_ops.h"
#include "hobot_dev_cim.h"

/**
 * @def cim_dev
 * Global Structure
 * @NO{S10E04C01}
 */
static struct j6_cim_dev *g_cim_dev[CIM_MAX_HW_ID];

/* extern struct j6_vin_node_dev *vin_node_dev[VIN_NODE_MAX_DEVICE]; */

/**
 * @def MODULE_NAME
 * dirver name
 * @NO{S10E04C01}/
 */
#define MODULE_NAME "j6 CIM"

/**
 * Purpose: cim test pattern fps
 * Value: 1~30
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int g_tpn_fps = 30;
/**
 * Purpose: cim reset flag
 * Value: 0:disable reset when exiting; 1:enable reset when exiting.
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int g_cim_rst_en = 1;

static int g_phase_th_us = 5000;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int g_rgbir_order = -1;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int g_shift_bit = 0;
/**
 * Purpose: cim clk_freq for debug
 * Value: 0~
 * Range: hobot_cim_hw_reg.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
int g_clk_freq = 0;
#ifdef HOBOT_MCU_CAMSYS

#else
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_tpn_fps, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_clk_freq, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_cim_rst_en, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_phase_th_us, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_rgbir_order, int, 0644);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_shift_bit, int, 0644);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
osal_module_param_define(hobot_cim, MODULE_PARAM(g_tpn_fps), MODULE_PARAM(g_clk_freq),
						MODULE_PARAM(g_cim_rst_en),MODULE_PARAM(g_phase_th_us),
						MODULE_PARAM(g_rgbir_order),MODULE_PARAM(g_shift_bit));
#endif
/**
 * Purpose: config cim blank
 * Value: 0~N
 * Range: cim driver
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint32_t g_cim_tp_blank = 0;

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get cim device instance;
 * @retval cim device instance
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
struct j6_cim_dev *cim_get_dev(u32 hw_id)
{
	if (hw_id >= CIM_MAX_HW_ID)
		return NULL;

	return g_cim_dev[hw_id];
}
EXPORT_SYMBOL(cim_get_dev);

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get cim clk frequency;
 * @retval clk frequency
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 cim_get_clk_freq(void)
{
	return (u32) g_clk_freq;
}
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Set cim device;
 * @retval None
 * @param[in] cim_dev: cim device instance
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
void cim_set_dev(struct j6_cim_dev *cim_dev, u32 hw_id)
{
	g_cim_dev[hw_id] = cim_dev;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get phase threshold
 * @retval phase value
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u32 cim_get_phase_th(void)
{
	return (u32)g_phase_th_us;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: clk enable
 * @retval 0: success
 * @retval <0: fail
 * @param[in] enable: Enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 cim_set_clk_enable(struct j6_cim_dev *cim, u32 enable)
{
	int32_t ret;
	struct vpf_device *vdevice;
	struct j6_vin_node_dev *vin_node_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *)cim->vin_node_dev;
	if (vin_node_dev == NULL)
		return -EFAULT;

	vdevice = &vin_node_dev->vps_device[SRC_INDEX];
	if (enable != 0u) {
		ret = vio_hw_resource_get(vdevice->vresource);
		if (ret < 0) {
			vio_err("%s: cim vpf_hw_resource_get failed(%d)\n", __func__, ret);
			return ret;
		}
	} else {
		ret = vio_hw_resource_put(vdevice->vresource);
		if (ret < 0) {
			vio_err("%s: cim vpf_hw_resource_get failed(%d)\n", __func__, ret);
			return ret;
		}
	}

	return 0;
}
EXPORT_SYMBOL(cim_set_clk_enable);

/**
 * @NO{S10E04C01I}
 * @ASIL{B}:
 * @brief: Start cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_streamon(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = cim_subdev_start(vctx, (u32)g_tpn_fps);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id, vctx->ctx_id, __func__);
	}

	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Stop cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_streamoff(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = cim_subdev_stop(vctx);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id, vctx->ctx_id, __func__);
	}
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: prepare to stop cim from working
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_pre_stop(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = cim_subdev_pre_stop(vctx);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id, vctx->ctx_id, __func__);
	}
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim driver interrupt processing entry function
 * @retval irqreturn_t : handler pointer
 * @param[in] irq: interrupt number
 * @param[in] *data : Platform device driver private data
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
irqreturn_t cim_isr(int irq, void *data)
{
	struct j6_cim_dev *cim;
	struct cim_irq_src_s irq_src;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)data;
	(void)memset((void *)&irq_src, 0, sizeof(irq_src));
	cim_get_fifo_dma_status(cim, &irq_src);
	cim_get_irq_src(cim->base_reg, &irq_src);

	vio_dbg("%s hw id:%d dma_status:0x%x dma_0_1_cmn_status:0x%x 0x%x drop:0x%x drop_done:0x%x\n",
			__func__, cim->hw_id, irq_src.dma_status, irq_src.dma_intr[0].dma_cmn_status,
			irq_src.dma_intr[1].dma_cmn_status, irq_src.ipi_drop_status,
			irq_src.ipi_drop_done_status);

	cim_handle_interrupt(cim, &irq_src);

	return IRQ_HANDLED;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Open the calling function of the cim device node
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_open(struct vio_video_ctx *vctx)
{
	s32 ret = 0;

	ret = cim_open(vctx);

	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Close the calling function of the cims device node
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_close(struct vio_video_ctx *vctx)
{
	s32 ret = 0;

	ret = cim_close(vctx, (u32)g_cim_rst_en);
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Configuration function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_set_attr(struct vio_video_ctx *vctx, void *attr)
{
	s32 ret = 0;
	cim_attr_t *cim_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim_attr = (cim_attr_t *)attr;
	ret = cim_subdev_init(vctx, cim_attr);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id,
				vctx->ctx_id, __func__);
	}
	vio_info("[C%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Configuration function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *attr_ex: User configuration extend parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_set_attr_ex(struct vio_video_ctx *vctx, void *attr_ex)
{
	s32 ret = 0;
	vin_attr_ex_t *vin_attr_ex;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_attr_ex = (vin_attr_ex_t *)attr_ex;
	ret = cim_subdev_init_ex(vctx, vin_attr_ex);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id,
				vctx->ctx_id, __func__);
	}
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Set cim input channel attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *ichn_attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_set_ichn_attr(struct vio_video_ctx *vctx, void *ichn_attr)
{
	s32 ret = 0;
	vin_ichn_attr_t *cim_ichn_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim_ichn_attr = (vin_ichn_attr_t *)ichn_attr;
	ret = cim_set_ichn_attr(vctx, cim_ichn_attr);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id,
				vctx->ctx_id, __func__);
	}
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Set cim output channel attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *ochn_attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_set_ochn_attr(struct vio_video_ctx *vctx, void *ochn_attr)
{
	s32 ret = 0;
	vin_ochn_attr_t *cim_ochn_attr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim_ochn_attr = (vin_ochn_attr_t *)ochn_attr;
	ret = cim_set_ochn_attr(vctx, cim_ochn_attr);
	if (ret < 0) {
		vio_err("[S%d][V%d]%s error\n", vctx->vdev->vnode->flow_id,
				vctx->ctx_id, __func__);
	}
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Get Attibutes of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *cim_attr: cim extend parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_get_attr_ex(struct vio_video_ctx *vctx, void *cim_attr)
{
	s32 ret = 0;

	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief:  Get cim attributes
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *cim_attr: User configuration parameters
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_get_attr(struct vio_video_ctx *vctx, void *cim_attr)
{
	s32 ret = 0;
	struct vin_node_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct vin_node_subdev, vdev);

	(void)memcpy(cim_attr, (void*)&subdev->vin_attr.vin_node_attr.cim_attr, sizeof(cim_attr_t));

	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: cim reset
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_reset(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Error callback function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *error_info: error information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_error_callback(struct vio_video_ctx *vctx, void *error_info)
{
	s32 ret = 0;
	struct vio_event *vevent;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vevent = (struct vio_event *)error_info;
	ret = cim_wait_event(vctx, vevent);

	vio_dbg("[S%d]%s done\n", vevent->pipe_id, __func__);
	return ret;
}

/**
 * @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: Error callback function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] *error_info: error information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_video_set_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
	s32 ret = 0;
	struct vio_subdev *vdev;
	u32 pause_enable;
	u64 copy_ret;

	vdev = vctx->vdev;
	if (vdev->id != VNODE_ID_SRC)
		return 0;

	switch (cmd) {
		case (u32)CIM_PAUSE_CTRL:
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
			copy_ret = osal_copy_from_app((void *)&pause_enable, (void __user *)arg, sizeof(u32));
			if (copy_ret != 0u) {
				vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
				return -EFAULT;
			}
			ret = cim_pause_ctrl(vctx, (u8)pause_enable);
			break;
		default:
			vio_err("unsupport ctrl\n");
			break;
	}

	vio_info("[S%d]%s done\n", vctx->ctx_id, __func__);
	return ret;
}

/* @NO{S10E04C01I}
 * @ASIL{B}
 * @brief: get ctrl function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *vctx: vio_video_ctx
 * @param[in] cmd: command id
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 cim_video_get_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	u32 fps, status = 0;
	u32 pipeline_id = 0;
	struct vio_node *vnode;
	struct vio_subdev *vdev;

	if (vctx->id != VNODE_ID_SRC)
		return 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&pipeline_id, (void __user *)arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
		return -EFAULT;
	}

	switch (cmd) {
		case (u32)FPS_INFO:
			vnode = vio_get_vnode(pipeline_id, VIN_MODULE);
			if (vnode == NULL)
				return -EFAULT;
			vdev = vnode->ich_subdev[0];

			fps = cim_subdev_get_active_fps(vdev);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
			copy_ret = osal_copy_to_app((void __user *) arg, (void *)&fps, sizeof(u32));
			if (copy_ret != 0u) {
				vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
				return -EFAULT;
			}
			break;
		case (u32)WORK_STATUS:
			vnode = vio_get_vnode(pipeline_id, VIN_MODULE);
			if (vnode == NULL) {
				status = 0;
			} else {
				vdev = vnode->ich_subdev[0];
				if (osal_test_bit((u32)VIO_SUBDEV_INIT_ATTR, &vdev->state) ||
					osal_test_bit((u32)VIO_SUBDEV_CHN_ATTR, &vdev->state) ||
					osal_test_bit((u32)VIO_SUBDEV_REQBUF, &vdev->state))
					status = (u32)VIO_NODE_INIT;

				if (osal_test_bit((u32)VIO_SUBDEV_STREAM_ON, &vdev->state))
					status = (u32)VIO_NODE_START;
			}
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
			copy_ret = osal_copy_to_app((void __user *) arg, (void *)&status, sizeof(u32));
			if (copy_ret != 0u) {
				vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
				return -EFAULT;
			}
			break;
		default:
			vio_err("unsupport ctrl\n");
			break;
	}
	vio_dbg("[S%d] %s done\n", pipeline_id, __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Get frameid from cim
 * @retval None
 * @param[in] *vnode: Abstraction along the way
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_video_get_frameid(struct vio_node *vnode, struct frame_id_desc *frameid)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct vio_node *master_vnode;
#endif
	if (vnode != NULL && osal_test_bit((s32)VIO_NODE_INIT, &vnode->state)) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		master_vnode = cim_get_master_vnode(vnode->hw_id);
		if (master_vnode != NULL)
			vnode = master_vnode;
#endif
		cim_set_group_frameid(vnode);
		memcpy(frameid, &vnode->frameid, sizeof(struct frame_id_desc));
	}
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
struct cim_interface_ops cim_cops = {
	.get_frame_id = cim_video_get_frameid,
	.cim_isp_write_reg = cim_isp_write_reg,
	.cim_isp_read_reg = cim_isp_read_reg,
	.cim_isp_update_calib_param = cim_nisp_update_calib_param,
	.cim_get_lpwm_timestamps = cim_get_lpwm_timestamps,
	.cim_mipi_drop_notify = cim_mipi_drop_notify,
	.cim_mipi_reset_notify = cim_mipi_reset_notify,
	.cim_check_module_support = cim_check_module_support,
	.cim_sensor_pre_stop = cim_sensor_notify_pre_stop,
	.cim_sensor_pre_start = cim_sensor_notify_pre_start,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
DECLARE_VIO_CALLBACK_OPS(cim_interface, 0, &cim_cops);

#ifdef CIM_ISP_COPS
static void empty_ipi_lost_fe_state(struct vio_node *vnode)
{
	vio_info("empty_ipi_lost_fe_state\n");

}

static void empty_cim_trans_raw_frameid(struct vio_node *vnode)
{
	vio_info("empty_cim_trans_raw_frameid\n");

}

static int32_t empty_isp_switch_crossbar(struct vio_node *vnode, uint32_t switch_slot)
{
	vio_info("empty_isp_switch_crossbar\n");
	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
struct isp_interface_ops g_cim_isp_cops = {
	.ipi_lost_fe_state = empty_ipi_lost_fe_state,
	.cim_trans_raw_frameid = empty_cim_trans_raw_frameid,
	.isp_switch_crossbar = empty_isp_switch_crossbar,
};
#endif

#ifdef CIM_SENSOR_COPS
static int32_t empty_common_get_param(uint32_t chn, struct _setting_param_t *user_para)
{
	vio_info("%s\n", __func__);
	return 0;

}

static void empty_sensor_frame_event_2a(int32_t flow_id, enum _sensor_frame_event_e event)
{
	vio_info("%s\n", __func__);
	return;

}

static int32_t empty_sensor_get_ts_compen(int32_t flow_id)
{
	vio_info("%s\n", __func__);
	return 0;

}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
struct sensor_cim_ops_s g_cim_sensor_cops = {
	.sensor_get_para = empty_common_get_param,
	.sensor_frame_event = empty_sensor_frame_event_2a,
	.sensor_get_ts_compensate = empty_sensor_get_ts_compen,
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct vin_common_ops cim_vops = {
	.open = cim_video_open,
	.close = cim_video_close,
	.video_set_attr = cim_video_set_attr,
	.video_get_attr = cim_video_get_attr,
	.video_set_attr_ex = cim_video_set_attr_ex,
	.video_get_attr_ex = cim_video_get_attr_ex,
	.video_set_ichn_attr = cim_video_set_ichn_attr,
	.video_set_ochn_attr = cim_video_set_ochn_attr,
	.video_start = cim_video_streamon,
	.video_stop = cim_video_streamoff,
	.video_pre_stop = cim_video_pre_stop,
	.video_reset = cim_video_reset,
	.video_error_callback = cim_video_error_callback,
	.video_s_ctrl = cim_video_set_ctrl,
	.video_g_ctrl = cim_video_get_ctrl,
};

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim driver node registration function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *cim
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
s32 j6_cim_device_node_init(void)
{
	s32 ret = 0;

	vin_register_device_node(VIN_CIM, &cim_vops);
	//sensor_iq_register_calib_update_ops(cim_isp_video_update_calib_param);
	return ret;
}

#ifdef HOBOT_MCU_CAMSYS

#else
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: dump cim regs
 * @param[in] *dev
 * @param[in] *attr
 * @param[in] buf
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t cim_reg_dump(struct device *dev,
		struct device_attribute *attr, char* buf)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)dev_get_drvdata(dev);
	if (cim == NULL)
		return -EFAULT;

	if (cim_set_clk_enable(cim, 1u) < 0)
		return -EFAULT;
	cim_hw_dump(cim->base_reg);
	(void)cim_set_clk_enable(cim, 0u);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(regdump, 0444, cim_reg_dump, NULL);/*PRQA S 4501,0636*/

static ssize_t cim_tp_blank_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t len;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(buf, PAGE_SIZE, "cim tp blank 0x%x\n", g_cim_tp_blank);

	return (ssize_t)len;
}

static ssize_t cim_tp_blank_store(struct device *dev,
		struct device_attribute *attr, const char* buf, size_t count)
{
	int ret;

	ret = kstrtou32(buf, 16, &g_cim_tp_blank);
	if (ret)
		return ret;
	vio_info("set cim tp blank 0x%x\n", g_cim_tp_blank);

	return (ssize_t)count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(tp_blank, (S_IWUSR | S_IRUGO), cim_tp_blank_show, cim_tp_blank_store);/*PRQA S 4501,0636*/

static ssize_t cim_simu_size_err_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t len;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(buf, PAGE_SIZE, "not support currently\n");

	return len;
}

static ssize_t cim_simu_size_err_store(struct device *dev,
		struct device_attribute *attr, const char* buf, size_t count)
{
	int ret;
	uint32_t hw_id, temp, width, height, width_err;
	uint8_t ipi_channel;
	struct j6_cim_dev *cim;

	ret = kstrtou32(buf, 16, &temp);
	if (ret)
		return ret;

	hw_id = temp >> 24u;
	ipi_channel = (u8)((temp >> 16u) & 0x4u);
	width_err = temp & 0xffffu;
	cim = cim_get_dev(hw_id);
	if (cim == NULL) {
		vio_err("hw_id%d cim_dev is null\n", hw_id);
		return -ENODEV;
	}
	ret = cim_set_clk_enable(cim, 1u);
	if (ret < 0)
		return ret;
	cim_get_image_size(cim->base_reg, ipi_channel, &width, &height);

	cim_set_image_size(cim->base_reg, ipi_channel, width_err, height);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
	osal_mdelay(50);
	cim_set_image_size(cim->base_reg, ipi_channel, width, height);
	cim_set_shd_rdy(cim->base_reg, ipi_channel, 1);
	(void)cim_set_clk_enable(cim, 0u);

	vio_info("cim%d ipi%d simu width mismatch%d\n", cim->hw_id, ipi_channel, width_err);

	return (ssize_t)count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(simu_size_err, (S_IWUSR | S_IRUGO), cim_simu_size_err_show, cim_simu_size_err_store);/*PRQA S 4501,0636*/


static ssize_t cim_isp_param_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
static ssize_t cim_isp_param_store(struct device *dev,
		struct device_attribute *attr, const char* buf, size_t count)
{
	int ret;
	uint32_t module_type;
	void *param;
	cim_isp_cpd_param_t cpd_param = {1, 4, 0, 4096,
				{0, 1024, 2048, 16384, 65536,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
				{0, 512, 768, 2560, 4096,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
				{8388608, 4194304, 2097152, 524288,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}};
	cim_isp_dec_param_t dec_param = {1, 4, 0, 65535,
				{0, 512, 768, 2560, 4096,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
				{0, 1024, 2048, 16384, 65536,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
				{738201600, 671092736, 805339136, 805437440,
				0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}};
	cim_isp_blc_param_t blc_param = {1, 0, 982016, 65536, 65536, 65536, 65536, 65536};
	cim_isp_dpc_param_t dpc_param = {1, 1, 330, 400, 235000, 94000, 20000, 50000,
					15000, 58080, 22000, 1600, 0, 18000, 2100,
					0, 2600, 700, 0, 2, 1048575, 12799, 12799,
					10000, 25600, 204800, 65536 };
	cim_isp_rgbir_param_t rgbir_param = {1, 0, 1, 8192, 1047552, 0, 0, 135, 192,
					256, 241, 248, 805253, 932915, 127662, 256,
					256, 0, 0, 0, 696320, 696320, 932915};

	ret = kstrtou32(buf, 16, &module_type);
	if (ret)
		return ret;

	switch (module_type) {
		case (u32)CIM_ISP_CPD:
			param = (void*)&cpd_param;
			break;
		case (u32)CIM_ISP_DEC:
			param = (void*)&dec_param;
			break;
		case (u32)CIM_ISP_BLC:
			param = (void*)&blc_param;
			break;
		case (u32)CIM_ISP_DPC:
			param = (void*)&dpc_param;
			break;
		case (u32)CIM_ISP_RGBIR:
			param = (void*)&rgbir_param;
			break;
		default:
			vio_err("%s invalide cim_isp type %d\n", __func__, module_type);
			return (ssize_t)count;
	}

	ret = cim_nisp_update_calib_param(0, module_type, param);
	if (ret)  {
		vio_err("cim update isp param type %d fail\n", module_type);
	}
	vio_info("update cim isp param type %d done\n", module_type);

	return (ssize_t)count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(isp_param, (S_IWUSR | S_IRUGO), cim_isp_param_show, cim_isp_param_store);/*PRQA S 4501,0636*/


/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: Debug interface that show cim pipeline information and buffer information;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval {*}
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static ssize_t cim_stat_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	ssize_t len;
	struct j6_cim_dev *cim;
	struct j6_vin_node_dev *vin_node_dev;
	vin_attr_t *vin_attr;
	cim_attr_t *cim_attr;
	vin_ichn_attr_t *vin_ichn_attr;
	vin_ochn_attr_t *main_ochn_attr;
	vin_ochn_attr_t *roi_ochn_attr;
	vin_ochn_attr_t *emb_ochn_attr;
	struct vin_node_subdev *src_subdev, *subdev;
	vin_cim_private_t *cim_priv_attr;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct cim_statistics *stat;
	struct vio_node *vnode;
	struct vio_framemgr *framemgr;
	struct vio_subdev *vdev;
	u8 i;
	u32 ctx_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)dev_get_drvdata(dev);

	for (i = 0; i < CIM_IPI_MAX_NUM; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		vin_node_dev = (struct j6_vin_node_dev *)(cim->vin_node_dev);
		if (vin_node_dev == NULL)
			continue;
		vnode = cim->vnode[i];
		if (vnode == NULL)
			continue;

		ctx_id = vnode->ctx_id;
		src_subdev = &vin_node_dev->src_subdev[ctx_id];
		vin_attr = &src_subdev->vin_attr;
		cim_attr = &vin_attr->vin_node_attr.cim_attr;
		cim_priv_attr = &src_subdev->cim_private_attr;
		vin_ichn_attr = &vin_attr->vin_ichn_attr;
		subdev = &vin_node_dev->cap_subdev[ctx_id];
		vin_attr = &subdev->vin_attr;
		main_ochn_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
		subdev = &vin_node_dev->emb_subdev[ctx_id];
		vin_attr = &subdev->vin_attr;
		emb_ochn_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
		subdev = &vin_node_dev->roi_subdev[ctx_id];
		vin_attr = &subdev->vin_attr;
		roi_ochn_attr = &vin_attr->vin_ochn_attr[VIN_ROI];
		stat = &cim->stat[i];

		if ((cim_priv_attr->mipi_en | cim_priv_attr->tpg_en |
				cim_priv_attr->ddr_in_en) == 0u)
			continue;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"-------------------CIM IPI%d INFO -------------------\n", i);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"source_input:\tmipi:%d test_pattern:%d ddr_in:%d \n",
			cim_priv_attr->mipi_en, cim_priv_attr->tpg_en, cim_priv_attr->ddr_in_en);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\t\tmipi_rx:%d vc_index:%d ipi_channels:%d\n",
			cim_attr->mipi_rx, cim_attr->vc_index, cim_attr->ipi_channels);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\t\tinput_size: %dx%d format 0x%x\n",
			vin_ichn_attr->width, vin_ichn_attr->height, vin_ichn_attr->format);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"online_output:\tisp_flyby:%d pym_flyby:%d\n\n",
			cim_attr->cim_isp_flyby, cim_attr->cim_pym_flyby);
		offset += len;
		/* main frame */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"main_channel:\tddr_en:%d rawds_en:%d format:0x%x pack_mode:%d bufnum:%d\n",
			main_ochn_attr->ddr_en, main_ochn_attr->rawds_en,
			main_ochn_attr->vin_basic_attr.format,
			main_ochn_attr->vin_basic_attr.pack_mode,
			vin_attr->vin_ochn_buff_attr[VIN_MAIN_FRAME].buffers_num);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\t\troi_en:%d x:%d y:%d width:%d height:%d\n\n",
			main_ochn_attr->roi_en,
			main_ochn_attr->roi_attr.roi_x,
			main_ochn_attr->roi_attr.roi_y,
			main_ochn_attr->roi_attr.roi_width,
			main_ochn_attr->roi_attr.roi_height);
		offset += len;

		/* roi channel */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"roi_channel:\troi_en:%d x:%d y:%d width:%d height:%d\n\n",
			roi_ochn_attr->roi_en,
			roi_ochn_attr->roi_attr.roi_x,
			roi_ochn_attr->roi_attr.roi_y,
			roi_ochn_attr->roi_attr.roi_width,
			roi_ochn_attr->roi_attr.roi_height);
		offset += len;
		/* emb channel */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"emb_channel:\temb_en:%d emb_dep%d emb_width%d emb_height%d\n",
			emb_ochn_attr->emb_en,
			emb_ochn_attr->emb_attr.embeded_dependence,
			emb_ochn_attr->emb_attr.embeded_width,
			emb_ochn_attr->emb_attr.embeded_height);
		offset += len;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\t\troi_en:%d x:%d y:%d width:%d height:%d\n",
			emb_ochn_attr->roi_en,
			emb_ochn_attr->roi_attr.roi_x,
			emb_ochn_attr->roi_attr.roi_y,
			emb_ochn_attr->roi_attr.roi_width,
			emb_ochn_attr->roi_attr.roi_height);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\nstatistics:\tfs_cnt:%lld fe_cnt:%lld ipi_drop_cnt:%lld drop_done_cnt:%lld\n",
			stat->fs_cnt, stat->fe_cnt, stat->ipi_drop_cnt, stat->ipi_drop_done_cnt);
		offset += len;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
			"\t\tw_err_cnt:%lld h_err_cnt:%lld emb_size_error_cnt:%lld\n",
			stat->w_err_cnt, stat->h_err_cnt, stat->emb_err_cnt);
		offset += len;

		if (cim_priv_attr->ddr_en) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\tmain:\tdma_done_cnt:%lld dma_drop_cnt:%lld dma_disable_cnt:%lld\n",
				stat->dma_done_cnt[MAIN_WR_CH],
				stat->dma_drop_cnt[MAIN_WR_CH],
				stat->dma_disable_cnt[MAIN_WR_CH]);
			offset += len;

			vdev = vnode->och_subdev[VIN_MAIN_FRAME];
			framemgr = vdev->cur_fmgr;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\t\tbuf queue: free%d request%d process%d done%d used%d\n",
				framemgr->queued_count[FS_FREE],
				framemgr->queued_count[FS_REQUEST],
				framemgr->queued_count[FS_PROCESS],
				framemgr->queued_count[FS_COMPLETE],
				framemgr->queued_count[FS_USED]);
			offset += len;
		}

		if (cim_priv_attr->roi_en[VIN_ROI]) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\troi :\tdma_done_cnt:%lld dma_drop_cnt:%lld dma_disable_cnt:%lld\n",
				stat->dma_done_cnt[ROI_WR_CH],
				stat->dma_drop_cnt[ROI_WR_CH],
				stat->dma_disable_cnt[ROI_WR_CH]);
			offset += len;

			vdev = vnode->och_subdev[VIN_ROI];
			framemgr = vdev->cur_fmgr;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\t\tbuf queue: free%d request%d process%d done%d used%d\n",
				framemgr->queued_count[FS_FREE],
				framemgr->queued_count[FS_REQUEST],
				framemgr->queued_count[FS_PROCESS],
				framemgr->queued_count[FS_COMPLETE],
				framemgr->queued_count[FS_USED]);
			offset += len;
		}

		if (cim_priv_attr->embeded_en) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\temb :\tdma_done_cnt:%lld dma_drop_cnt:%lld dma_disable_cnt:%lld\n",
				stat->dma_done_cnt[EMB_WR_CH],
				stat->dma_drop_cnt[EMB_WR_CH],
				stat->dma_disable_cnt[EMB_WR_CH]);
			offset += len;

			vdev = vnode->och_subdev[VIN_EMB];
			framemgr = vdev->cur_fmgr;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\t\tbuf queue: free%d request%d process%d done%d used%d\n",
				framemgr->queued_count[FS_FREE],
				framemgr->queued_count[FS_REQUEST],
				framemgr->queued_count[FS_PROCESS],
				framemgr->queued_count[FS_COMPLETE],
				framemgr->queued_count[FS_USED]);
			offset += len;
		}

		if (cim_priv_attr->ddr_in_en) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], PAGE_SIZE - (size_t)offset,
				"\t\trdma:\tdma_done_cnt:%lld\n",
				stat->rdma_done_cnt);
			offset += len;
		}
	}

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(cim_stat, 0444, cim_stat_show, NULL);/*PRQA S 4501,0636*/

#define COLLECT_TIMES		120u
#define COLLECT_MS		2u

//coverity[HIS_metric_violation:SUPPRESS]
static ssize_t cim_sync_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	ssize_t len;
	u8 hw_id;
	struct j6_cim_dev *cim;
	struct vin_node_subdev *subdev;
	struct vin_cim_private_s *cim_priv_attr;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	uint32_t ipi;
	u64 standard_fs = 0u;

	struct cim_sync_pipe_info_s {
		u64 fs_time;
		u64 fe_time;
		u32 flow_id;
		u32 live;
	};
	struct cim_sync_ipi_info_s {
		struct cim_sync_pipe_info_s pipe_info[CIM_IPI_MAX_NUM];
	};
	struct cim_sync_info_s {
		struct cim_sync_ipi_info_s ipi_info[CIM_MAX_HW_ID];
	};

	struct cim_sync_info_s *sync_info = NULL;
	u32 ms;
	char sync_line[COLLECT_TIMES + 1];

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], (size_t)PAGE_SIZE - (size_t)offset, "CIM SYNC INFO:\n");
	offset += len;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	sync_info = (struct cim_sync_info_s *)osal_malloc(sizeof(struct cim_sync_info_s) * COLLECT_TIMES);
	if (sync_info == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	memset((void*)sync_info, 0, sizeof(struct cim_sync_info_s) * COLLECT_TIMES);

	for (ms = 0u; ms < COLLECT_TIMES; ms++) {
		for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
			cim = cim_get_dev(hw_id);
			if (cim == NULL)
				continue;
			for (ipi = 0; ipi < CIM_IPI_MAX_NUM; ipi++) {
				vnode = cim->vnode[ipi];
				if (vnode == NULL)
					continue;
				vdev = vnode->ich_subdev[0];
				if (vdev == NULL)
					continue;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				subdev = container_of(vdev, struct vin_node_subdev, vdev);
				if (subdev == NULL)
					continue;
				if (osal_test_bit((u8)CIM_START, &subdev->state) == false)
					continue;

				cim_priv_attr = &subdev->cim_private_attr;
				sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fs_time = cim_priv_attr->fs_time;
				if (standard_fs == 0u && cim_priv_attr->fs_time != 0u)
					standard_fs = cim_priv_attr->fs_time;
				sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fe_time = cim_priv_attr->fe_time;
				sync_info[ms].ipi_info[hw_id].pipe_info[ipi].live = 1u;
				sync_info[ms].ipi_info[hw_id].pipe_info[ipi].flow_id = vnode->flow_id;
			}
		}
		osal_mdelay(COLLECT_MS);
	}
	for (hw_id = 0u; hw_id < CIM_MAX_HW_ID; hw_id++) {
		for (ipi = 0; ipi < CIM_IPI_MAX_NUM; ipi++) {
			if (sync_info[0].ipi_info[hw_id].pipe_info[ipi].live != 1u)
				continue;
			memset(sync_line, (s8)'.', sizeof(sync_line));
			sync_line[COLLECT_TIMES] = '\0';
			for (ms = 0u; ms < COLLECT_TIMES; ms++) {
				if ((u64)sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fs_time >= standard_fs &&
						sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fs_time <
						(standard_fs + COLLECT_TIMES * COLLECT_MS * 1000000u)) {
					sync_line[(sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fs_time - standard_fs) / 1000000u / COLLECT_MS] = 'S';
				}
				if ((u64)sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fe_time >= standard_fs &&
						sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fe_time <
						(standard_fs + COLLECT_TIMES * COLLECT_MS * 1000000u)) {
					sync_line[(sync_info[ms].ipi_info[hw_id].pipe_info[ipi].fe_time - standard_fs) / 1000000u / COLLECT_MS] = 'E';
				}
			}
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)PAGE_SIZE - (size_t)offset,
				"S%02d cim%d ipi%d: %s\n", sync_info[0].ipi_info[hw_id].pipe_info[ipi].flow_id,
				hw_id, ipi, sync_line);
			offset += len;
		}
	}
	osal_free(sync_info);
err:
	/* return PAGE_SIZE; */
	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(cim_sync, 0444, cim_sync_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Debug interface that show cim capability;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[out] buf: store output nformation string;
 * @retval "> 0": success
 * @retval "<= 0": failure
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_metric_violation:SUPPRESS]
static ssize_t cim_caps_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i, j;
	s32 len;
	size_t offset = 0;
	struct j6_cim_dev *cim;
	struct cim_capacity *cim_cap;

	for (i = 0; i < CIM_MAX_HW_ID; i++) {
		cim = cim_get_dev(i);
		if (cim == NULL)
			continue;
		cim_cap = &cim->cim_cap;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
			"=========== CIM%d %dMhz==========\n", i, cim_cap->max_frequency / 1000000u);
		offset += (size_t)len;
		for (j = 0; j < CIM_IPI_MAX_NUM; j++) {
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)PAGE_SIZE - offset,
			"IPI%d: %d x %d\n", j, cim_cap->max_width[j], cim_cap->max_width[j]);
			offset += (size_t)len;
		}
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(cim_capability, 0444, cim_caps_show, NULL);

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
 static struct attribute *debug_attributes[] = {
	&dev_attr_regdump.attr,
	&dev_attr_cim_stat.attr,
	&dev_attr_cim_sync.attr,
	&dev_attr_tp_blank.attr,
	&dev_attr_isp_param.attr,
	&dev_attr_simu_size_err.attr,
	&dev_attr_cim_capability.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_04
struct attribute_group cim_attr_group = {
	.attrs	= debug_attributes,
};
#ifdef __linux__
/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cimdriver detection registration function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 j6_cim_probe(struct platform_device *pdev)
{
	s32 ret = 0;
	u32 i;
	struct j6_cim_dev *cim;
	struct resource *mem_res;
	struct device *dev;
	struct j6_vin_node_dev *vin_node_dev;
	struct device_node *dnode;
	struct cim_capacity *cim_cap;

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)devm_kzalloc(&pdev->dev, sizeof(struct j6_cim_dev), GFP_KERNEL);
	if (cim == NULL) {
		dev_err(dev, "cim is NULL");
		return -ENOMEM;
	}
	cim->pdev = pdev;
	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		dev_err(dev, "Failed to get io memory region(%pK)", mem_res);
		return -EBUSY;
	}

	cim->regs_start = mem_res->start;
	cim->regs_end = mem_res->end;
	cim->base_reg = devm_ioremap(&pdev->dev,
			mem_res->start,
			resource_size(mem_res));
	if (cim->base_reg == NULL) {
		dev_err(dev, "Failed to remap io region(%pK)", cim->base_reg);
		return -ENOMEM;
	}

	/* Get IRQ SPI number */
	cim->irq = platform_get_irq(pdev, 0);
	if (cim->irq < 0) {
		dev_err(dev, "Failed to get cim_irq(%d)", cim->irq);
		return -EBUSY;
	}
	ret = devm_request_irq(&pdev->dev, (u32)cim->irq, cim_isr, IRQF_TRIGGER_HIGH, "cim", cim);
	if (ret < 0) {
		dev_err(dev, "request_irq(IRQ_CIM %d) is fail(%d)", cim->irq, ret);
		return ret;
	}
	disable_irq((u32)cim->irq);

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &cim->hw_id);
	if (ret < 0)
		dev_err(dev, "id read is fail(%d)", ret);
	cim->hw_id = vio_get_alias_id(cim->hw_id);

	cim_cap = &cim->cim_cap;
	ret = of_property_read_u32_array(dnode, "max-width", cim_cap->max_width, CIM_IPI_MAX_NUM);
	if (ret < 0) {
		dev_info(dev, "max_width not define, use default 4096\n");
		for (u8 ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++)
			cim_cap->max_width[ipi_index] = WIDTH_MAX;
	}

	ret = of_property_read_u32(dnode, "max-frequency", &cim_cap->max_frequency);
	if (ret < 0) {
		cim_cap->max_frequency = CIM_DEFALUT_CLK;
	}

	of_property_read_u32_array(dnode, "rdma-support", cim_cap->rdma_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "rgbir-support", cim_cap->rgbir_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dpc-support", cim_cap->dpc_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "cpd-support", cim_cap->cpd_support, CIM_IPI_MAX_NUM);
	of_property_read_u32_array(dnode, "dec-support", cim_cap->dec_support, CIM_IPI_MAX_NUM);

	if (g_clk_freq != 0 && g_clk_freq != (s32)cim_cap->max_frequency)
		vio_warn("mismatch max_frequency %d\n", cim_cap->max_frequency);

	g_clk_freq = (s32)cim_cap->max_frequency;

	ret = vin_device_node_init(cim->hw_id, (void *)cim);
	if (ret < 0) {
		vio_err("vin_device_node_init fail\n");
		return ret;
	}

	ret = vin_node_device_node_init((u8)cim->hw_id);
	if (ret < 0) {
		vio_err("vin_node_device_node_init fail\n");
		vin_device_node_deinit(cim->hw_id);
		return ret;
	}

	ret = sysfs_create_group(&dev->kobj, &cim_attr_group);
	if (ret < 0) {
		vin_node_device_node_deinit((u8)cim->hw_id);
		vin_device_node_deinit(cim->hw_id);
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *) cim->vin_node_dev;
	ret = sysfs_create_group(&vin_node_dev->vps_device[0].osdev.dev.kobj, &cim_attr_group);
	if (ret < 0) {
		vin_node_device_node_deinit((u8)cim->hw_id);
		vin_device_node_deinit(cim->hw_id);
		sysfs_remove_group(&dev->kobj, &cim_attr_group);
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}
	dev_set_drvdata(&vin_node_dev->vps_device[0].osdev.dev, (void *)cim);

	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_0);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_1);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_8);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_9);
	vio_register_callback_ops(&cb_cim_interface, VIN_MODULE, COPS_10);
#ifdef CIM_ISP_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim->isp_cops = vio_get_callback_ops(&g_cim_isp_cops, ISP_MODULE, COPS_0);
#endif
#ifdef CIM_SENSOR_COPS
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim->sensor_cops = vio_get_callback_ops(&g_cim_sensor_cops, VIN_MODULE, COPS_5);
#endif

	platform_set_drvdata(pdev, (void *)cim);
	osal_spin_init(&cim->slock);
	osal_mutex_init(&cim->mlock);/*PRQA S 3334*/
	osal_sema_init(&cim->sem, 0);
	osal_atomic_set(&cim->rsccount, 0);
	osal_atomic_set(&cim->open_cnt, 0);

	for (i = 0; i < CIM_IPI_MAX_NUM; i++)
		osal_spin_init(&cim->ipi_slock[i]);

	cim_set_dev(cim, cim->hw_id);

	vio_info("%s hw_id %d done\n", __func__, cim->hw_id);
	return ret;
}


/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief: cim driver removal function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;
	struct device *dev;
	struct j6_vin_node_dev *vin_node_dev;

	if (pdev == NULL) {
		vio_err("%s failed\n", __func__);
		return -EFAULT;
	}

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)platform_get_drvdata(pdev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node_dev = (struct j6_vin_node_dev *) cim->vin_node_dev;

	sysfs_remove_group(&vin_node_dev->vps_device[0].osdev.dev.kobj, &cim_attr_group);
	sysfs_remove_group(&dev->kobj, &cim_attr_group);

	devm_free_irq(dev, (u32)cim->irq, cim);
	vio_unregister_callback_ops(VIN_MODULE, COPS_0);
	vio_unregister_callback_ops(VIN_MODULE, COPS_1);
	vio_unregister_callback_ops(VIN_MODULE, COPS_8);
	vio_unregister_callback_ops(VIN_MODULE, COPS_9);
	vio_unregister_callback_ops(VIN_MODULE, COPS_10);
	vin_node_device_node_deinit((u8)cim->hw_id);
	vin_device_node_deinit(cim->hw_id);
	cim_set_dev(NULL, cim->hw_id);
	devm_kfree(dev, (void *)cim);
	dev_info(dev, "%s\n", __func__);
	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim sleep processing function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_suspend(struct device *dev)
{
	s32 ret = 0;
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	cim = (struct j6_cim_dev *)dev_get_drvdata(dev);
	if (osal_atomic_read(&cim->open_cnt) > 0) {
		dev_err(dev, "%s open cnt %d\n", __func__, osal_atomic_read(&cim->open_cnt));
		ret = -EBUSY;
	}

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Wake-up function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief cim's runtime sleep processing function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_runtime_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C01}
 * @ASIL{B}
 * @brief Wake-up runtime function of cim
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 j6_cim_runtime_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static const struct dev_pm_ops j6_cim_pm_ops = {
	.suspend = j6_cim_suspend,
	.resume = j6_cim_resume,
	.runtime_suspend = j6_cim_runtime_suspend,
	.runtime_resume = j6_cim_runtime_resume,
};

#ifdef CONFIG_OF
static const struct of_device_id j6_cim_match[] = {
	{
		.compatible = "hobot,j6-cim",
	},
	{},
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, j6_cim_match);

static struct platform_driver j6_cim_driver = {
	.probe = j6_cim_probe,
	.remove = j6_cim_remove,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
		.pm = &j6_cim_pm_ops,
		.of_match_table = j6_cim_match,
#if defined(CONFIG_FAULT_INJECTION_ATTR) && defined(CONFIG_HOBOT_CAMSYS_STL)
		.fault_injection_store = j6_cim_fault_injection_store,
		.fault_injection_show = j6_cim_fault_injection_show,
#endif
	}
};

#else
static struct platform_device_id j6_cim_driver_ids[] = {
	{
		.name = MODULE_NAME,
		.driver_data = 0,
	},
	{},
};

MODULE_DEVICE_TABLE(platform, j6_cim_driver_ids);

static struct platform_driver j6_cim_driver = {
	.probe = j6_cim_probe,
	.remove = __devexit_p(j6_cim_remove),
	.id_table = j6_cim_driver_ids,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
		.pm = &j6_cim_pm_ops,
	}
};
#endif

static s32 __init j6_cim_init(void)
{
	s32 ret = platform_driver_register(&j6_cim_driver);
	if (ret != 0)
		vio_err("platform_driver_register failed: %d\n", ret);

	ret = j6_cim_device_node_init();
	if (ret < 0) {
		vio_err("j6_cim_device_node_init fail\n");
	}
	return ret;
}

late_initcall(j6_cim_init);/*PRQA S 0605*/

static void __exit j6_cim_exit(void)
{
	platform_driver_unregister(&j6_cim_driver);
}

module_exit(j6_cim_exit);/*PRQA S 0605*/
MODULE_AUTHOR("Wang Fenfen<fenfen.wang@horizon.com>");
MODULE_DESCRIPTION("j6 CIM DMA driver");
MODULE_LICENSE("GPL");

#endif /* __linux__ */

#endif

