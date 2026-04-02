/**
 * @file: hobot_dev_pym.c
 * @
 * @NO{S09E02C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifdef __linux__
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/poll.h>
#elif defined(__QNX__)
#include "osal.h"
#endif

#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"

#define MODULE_NAME "J6 PYM"

/**
 * Purpose: pym reset flag
 * Value: 0:disable reset when exiting; 1:enable reset when exiting.
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int g_rst_en = 1;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_rst_en, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
osal_module_param_define(hobot_pym_jplus, MODULE_PARAM(g_rst_en));

/**
 * Purpose: save struct j6_pym_dev piont;
 * Value: NULL: device not exist, != NULL: device exist
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static struct j6_pym_dev *g_pym_dev[PYM_MAX_HW_ID];

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief get pym device piont by hw id;
 * @param[in] hw_id: PYM hw id;
 * @retval NULL or piont to struct j6_pym_dev
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
/* PYM STL use this internal interface to get g_pym_dev pointer (hw_id < PYM_MAX_HW_ID)*/
struct j6_pym_dev *pym_get_drvdata(u32 hw_id)
{
	if (hw_id >= PYM_MAX_HW_ID)
		return NULL;

	return g_pym_dev[hw_id];
}
EXPORT_SYMBOL(pym_get_drvdata);

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief save pym device piont;
 * @param[in] *pym: piont to struct j6_pym_dev;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_drvdata(struct j6_pym_dev *pym)
{
	if (pym != NULL)
		g_pym_dev[pym->hw_id] = pym;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Enable/disable clock of pym hardware;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @param[in] enable: 1 means enable, 0 means disable;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void pym_set_clk_enable(const struct j6_pym_dev *pym, u32 enable)
{
	if (enable == 1u)
		vio_hw_resource_get(pym->vps_device[0].vresource);
	else
		vio_hw_resource_put(pym->vps_device[0].vresource);
}
EXPORT_SYMBOL(pym_set_clk_enable);
/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Initialize pym hardware;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_set_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret;
	u64 copy_ret;
	pym_cfg_t pym_cfg;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&pym_cfg, (void __user *) arg, sizeof(pym_cfg_t));
	if (copy_ret != 0u) {
		vio_err("[%s][C%d] %s: failed to copy from user, ret(%lld)\n",
			vctx->name, vctx->ctx_id, __func__, copy_ret);
		return -EFAULT;
	}

	ret = pym_subdev_init(vctx, &pym_cfg);
	if (ret < 0)
		return ret;

	vio_info("[%s][C%d] %s: done", vctx->name, vctx->ctx_id, __func__);
	return ret;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Get pym attr parameters;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_get_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	struct vio_subdev *vdev;
	struct pym_subdev *subdev;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg, (void *)&subdev->pym_cfg, sizeof(pym_cfg_t));
	if (copy_ret != 0u) {
		vio_err("[%s][C%d] %s: failed to copy from user, ret(%lld)\n",
			vctx->name, vctx->ctx_id, __func__, copy_ret);
		return -EFAULT;
	}
	vio_info("[%s][C%d] %s: done", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Update plane size;
 * @param[in] *subdev: point to struct pym_subdev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void pym_update_plane_size(struct pym_subdev *subdev)
{
	u32 i;
	struct vio_subdev *vdev;
	chn_ctrl_t *chn_ctrl;

	vdev = &subdev->vdev;
	chn_ctrl = &subdev->pym_cfg.chn_ctrl;
	if (vdev->id == VNODE_ID_SRC) {
		vdev->dynamic_plane_size[0][0] = (u64)chn_ctrl->src_in_stride_y * (u64)chn_ctrl->src_in_height;
		vdev->dynamic_plane_size[0][1] = (u64)chn_ctrl->src_in_stride_uv * (u64)chn_ctrl->src_in_height / NV12_PLANE_CNT;
		vio_dbg("%s: src plane0 0x%llx plane1 0x%llx\n", __func__, vdev->dynamic_plane_size[0][0], vdev->dynamic_plane_size[0][1]);
	} else {
		for (i = 0u; i < MAX_DS_NUM; i++) {
			if ((subdev->pym_cfg.chn_ctrl.ds_roi_en & (u32)1u << i) != 0u) {
				vdev->dynamic_plane_size[i][0] = (u64)chn_ctrl->ds_roi_info[i].wstride_y *
					(u64)chn_ctrl->ds_roi_info[i].out_height;
				vdev->dynamic_plane_size[i][1] =  (u64)chn_ctrl->ds_roi_info[i].wstride_uv *
												(u64)chn_ctrl->ds_roi_info[i].out_height / NV12_PLANE_CNT;
				vio_info("%s: ds[%d] plane0 0x%llx plane1 0x%llx\n", __func__, i, vdev->dynamic_plane_size[i][0], vdev->dynamic_plane_size[i][1]);
			}
		}
	}
	subdev->dynamic_update = 1u;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Set pym extra attr parameters;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_set_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	struct pym_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct pym_subdev, vdev);

	if (vctx->id == VNODE_ID_SRC && subdev->dynamic_update == 1u) {
		vio_err("[%s][C%d] %s: last config not update, can't set again, please check",
			vctx->name, vctx->ctx_id, __func__);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&subdev->pym_cfg, (void __user *) arg, sizeof(pym_cfg_t));
	if (copy_ret != 0u) {
		vio_err("[%s][C%d] %s: failed to copy from user, ret(%lld)\n",
			vctx->name, vctx->ctx_id, __func__, copy_ret);
		return -EFAULT;
	}

	pym_update_plane_size(subdev);
	vio_info("[%s][C%d] %s: done", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Make pym hardware in standby state;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_streamoff(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_subdev_stop(vctx->vdev);
	if (ret < 0)
		return ret;

	vctx->event = VIO_FRAME_HUP;
	osal_wake_up_poll(&vctx->done_wq);

	return ret;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Make pym hardware in ready state;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_streamon(struct vio_video_ctx *vctx)
{
	s32 ret;

	vctx->event = VIO_FRAME_NONE;
	ret = pym_subdev_start(vctx->vdev);

	return ret;
}

/**
 * @NO{S09E02C01I}
 * @ASIL{B}
 * @brief Open function of pym driver that initialize software parameters;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_open(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_open(vctx, g_rst_en);

	return ret;
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Close function of pym driver that release resource;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 pym_video_close(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_close(vctx, g_rst_en);

	return ret;
}

/**
 * Purpose: provide vio_common_ops callback
 * Value: NA
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct vio_common_ops pym_vops = {
	.open = pym_video_open,
	.close = pym_video_close,
	.video_set_attr = pym_video_set_attr,
	.video_get_attr = pym_video_get_attr,
	.video_set_attr_ex = pym_video_set_attr_ex,
	.video_get_buf_attr = pym_subdev_reqbufs,
	.video_start = pym_video_streamon,
	.video_stop = pym_video_streamoff,
	.video_get_version = pym_get_version,
};

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Initialize vpf device;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void pym_init_vdevice(struct j6_pym_dev *pym)
{
	u32 i;
	struct vpf_device *vdevice;

	for (i = 0u; i < PYM_MAX_DEVICE; i++) {
		vdevice = &pym->vps_device[i];
		vdevice->vps_ops = &pym_vops;
		vdevice->ip_dev = pym;
		vdevice->vnode = pym->vnode;
		vdevice->max_ctx = PYM_CTX_MAXIMUM;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
		vdevice->base_reg = (u64)pym->base_reg;
		vdevice->iommu_dev = &pym->osdev.pdev->dev;

		if (i == PYM_SRC_DEV)
			vdevice->vid = VNODE_ID_SRC;
		else
			vdevice->vid = VNODE_ID_CAP;
	}
}

/**
 * @NO{S09E02C01}
 * @ASIL{B}
 * @brief Initialize vpf device and register device node;
 * @param[in] *pym: point to struct j6_pym_dev instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
s32 j6_pym_device_node_init(struct j6_pym_dev *pym)
{
	u32 i;
	s32 ret = 0;
	char name[32];
	struct vio_node *vnode;
	struct pym_subdev *src_subdev, *dst_subdev;

	vnode = pym->vnode;
	pym->gtask.no_worker = 1;
	osal_atomic_set(&pym->gtask.refcount, 0);
	for (i = 0; i < PYM_CTX_MAXIMUM; i++) {
		src_subdev = &pym->subdev[i][PYM_SRC_DEV];
		dst_subdev = &pym->subdev[i][PYM_CAP_DEV];
		vnode[i].id = PYM_MODULE;
		vnode[i].hw_id = pym->hw_id;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		vnode[i].ich_subdev[0] = &src_subdev->vdev;
		vnode[i].active_ich = 1;
		vnode[i].och_subdev[0] = &dst_subdev->vdev;
		vnode[i].active_och = 1;
		vnode[i].gtask = &pym->gtask;
		vnode[i].allow_bind = pym_allow_bind;
		vnode[i].frame_work = pym_frame_work;
		vnode[i].set_recovery = pym_set_recovery;
		src_subdev->vdev.vnode = &vnode[i];
		src_subdev->pym = pym;
		src_subdev->shadow_index = INVALID_SHADOW_ID;
		src_subdev->preint_mask = PYM_PRE_INT_MASK;
		dst_subdev->vdev.vnode = &vnode[i];
		dst_subdev->pym = pym;
		dst_subdev->shadow_index = INVALID_SHADOW_ID;
		dst_subdev->preint_mask = PYM_PRE_INT_MASK;
	}

	pym_init_vdevice(pym);
#ifdef __linux__
	pym->vps_device[0].osdev.owner = THIS_MODULE;
#elif defined(__QNX__)
	pym->vps_device[0].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, sizeof(name), "pym%d_src", pym->hw_id);
	ret = vio_register_device_node(name, &pym->vps_device[0]);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err;
#ifdef __linux__
	pym->vps_device[1].osdev.owner = THIS_MODULE;
#elif defined(__QNX__)
	pym->vps_device[1].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, sizeof(name), "pym%d_cap", pym->hw_id);
	ret = vio_register_device_node(name, &pym->vps_device[1]);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err1;

	return ret;

err1:
	vio_unregister_device_node(&pym->vps_device[0]);
err:
	return ret;
}
