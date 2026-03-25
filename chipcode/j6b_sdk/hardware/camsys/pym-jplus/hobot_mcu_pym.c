/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : CamSys
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
======================================================================================================================*/

#include "hobot_dev_pym.h"
#include "hobot_pym_ops.h"
#include "pym_hw_api.h"

#include "camsys_common_ops.h"


#include "osal.h"

static int g_rst_en = 0;

struct j6_pym_dev *g_pym_dev[PYM_MAX_HW_ID];

/* PYM STL use this internal interface to get g_pym_dev point (hw_id < PYM_MAX_HW_ID)*/
struct j6_pym_dev *pym_get_drvdata(u32 hw_id)
{
	if (hw_id >= PYM_MAX_HW_ID)
		return NULL;

	return g_pym_dev[hw_id];
}
EXPORT_SYMBOL(pym_get_drvdata);

static s32 pym_video_set_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret;
	u64 copy_ret;
	pym_cfg_t pym_cfg;

	copy_ret = osal_copy_from_app((void *)&pym_cfg, (void __user *) arg, sizeof(pym_cfg_t));
	if (copy_ret != 0u) {
		vio_err("[C%d][V%d] %s: failed to copy from user, ret(%lld)\n",
			vctx->ctx_id, vctx->id, __func__, copy_ret);
		return -EFAULT;
	}

	ret = pym_subdev_init(vctx, &pym_cfg);
	if (ret < 0)
		return ret;

	vio_info("[C%d][V%d] %s: done", vctx->ctx_id, vctx->id, __func__);
	return ret;
}

static s32 pym_video_get_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	struct vio_subdev *vdev;
	struct pym_subdev *subdev;

	vdev = vctx->vdev;
	subdev = container_of(vdev, struct pym_subdev, vdev);/*PRQA S 2810,0497*/

	copy_ret = osal_copy_to_app((void __user *) arg, (void *)&subdev->pym_cfg, sizeof(pym_cfg_t));
	if (copy_ret != 0u) {
		vio_err("[C%d][V%d] %s: failed to copy from user, ret(%lld)\n",
			vctx->ctx_id, vctx->id, __func__, copy_ret);
		return -EFAULT;
	}
	vio_info("[C%d][V%d] %s: done", vctx->ctx_id, vctx->id, __func__);

	return ret;
}

static s32 pym_video_streamoff(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_subdev_stop(vctx->vdev);
	if (ret < 0)
		return ret;

	vctx->event = (u32)VIO_FRAME_HUP;
	osal_wake_up(&vctx->done_wq);

	return ret;
}

static s32 pym_video_streamon(struct vio_video_ctx *vctx)
{
	s32 ret;

	vctx->event = 0;
	ret = pym_subdev_start(vctx->vdev);

	return ret;
}

static s32 pym_video_open(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_open(vctx);

	return ret;
}

static s32 pym_video_close(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = pym_close(vctx, g_rst_en);

	return ret;
}

/* isr TBD */
static void pym_isr(int irq, void *data)
{
	u32 status = 0;
	struct j6_pym_dev *pym;

	pym = (struct j6_pym_dev *)data;
	pym_get_intr_status(pym->base_reg, &status);

	pym_handle_interrupt(pym, status);
}

void Cpe0_PymIsr(void)
{
	struct j6_pym_dev *pym;
	camsys_dev_t *cpe_dev;

	cpe_dev = camsys_get_dev(DEV_ID_PYM0);
	pym = (struct j6_pym_dev *)cpe_dev->pvt_dev;
	pym_isr(0, pym);
}

void Cpe1_PymIsr(void)
{
	struct j6_pym_dev *pym;
	camsys_dev_t *cpe_dev;

	cpe_dev = camsys_get_dev(DEV_ID_PYM1);
	pym = (struct j6_pym_dev *)cpe_dev->pvt_dev;
	pym_isr(0, pym);
}

void CpeLite_PymIsr(void)
{
	struct j6_pym_dev *pym;
	camsys_dev_t *cpe_dev;

	cpe_dev = camsys_get_dev(DEV_ID_PYM4);
	pym = (struct j6_pym_dev *)cpe_dev->pvt_dev;
	pym_isr(0, pym);
}

struct vio_common_ops pym_vops = {
	.open = pym_video_open,
	.close = pym_video_close,
	.video_set_attr = pym_video_set_attr,
	.video_get_attr = pym_video_get_attr,
	.video_get_buf_attr = pym_subdev_reqbufs,
	.video_start = pym_video_streamon,
	.video_stop = pym_video_streamoff,
	.video_get_version = pym_get_version,
};

static s32 j6_pym_device_node_init(struct j6_pym_dev *pym)
{
	u32 i;
	s32 ret = 0;
	char name[32];
	struct vio_node *vnode;

	if (pym->hw_id > PYM_MAX_HW_ID) {
		ret = -EFAULT;
		vio_err("%s: wrong hw_id = %d\n", __func__, pym->hw_id);
		goto err;
	}

	vnode = pym->vnode;
	pym->gtask.no_worker = 1;
	for (i = 0; i < PYM_CTX_MAXIMUM; i++) {
		vnode[i].id = PYM_MODULE;
		vnode[i].hw_id = pym->hw_id;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		vnode[i].ich_subdev[0] = &pym->subdev[i][PYM_SRC_DEV].vdev;
		vnode[i].active_ich = 1;
		vnode[i].och_subdev[0] = &pym->subdev[i][PYM_CAP_DEV].vdev;
		vnode[i].active_och = 1;
		vnode[i].gtask = &pym->gtask;
		vnode[i].allow_bind = pym_allow_bind;
		vnode[i].frame_work = pym_frame_work;
		pym->subdev[i][PYM_SRC_DEV].vdev.vnode = &vnode[i];
		pym->subdev[i][PYM_SRC_DEV].pym = pym;
		pym->subdev[i][PYM_CAP_DEV].vdev.vnode = &vnode[i];
		pym->subdev[i][PYM_CAP_DEV].pym = pym;
	}

	pym->vps_device[0].vps_ops = &pym_vops;
	pym->vps_device[0].ip_dev = pym;
	pym->vps_device[0].vid = VNODE_ID_SRC;
	pym->vps_device[0].vnode = vnode;
	pym->vps_device[0].max_ctx = PYM_CTX_MAXIMUM;


	(void)snprintf(name, sizeof(name), "pym%d_src", pym->hw_id);
	ret = vio_register_device_node(name, &pym->vps_device[0]);
	if (ret < 0)
		goto err;
	pym->vps_device[1].vps_ops = &pym_vops;
	pym->vps_device[1].ip_dev = pym;
	pym->vps_device[1].vid = VNODE_ID_CAP;
	pym->vps_device[1].vnode = vnode;
	pym->vps_device[1].max_ctx = PYM_CTX_MAXIMUM;
	(void)snprintf(name, sizeof(name), "pym%d_cap", pym->hw_id);
	ret = vio_register_device_node(name, &pym->vps_device[1]);
	if (ret < 0)
		goto err1;

	return ret;

err1:
	vio_unregister_device_node(&pym->vps_device[0]);
err:
	return ret;
}

static s32 j6_pym_probe(uint32_t dev_id)
{
	s32 ret;
	struct j6_pym_dev *pym;
	camsys_dev_t *pym_dev;

	pym = (struct j6_pym_dev *)osal_malloc(sizeof(struct j6_pym_dev));
	if (pym == NULL) {
		printf("pym is NULL \r\n");
		return -ENOMEM;
	}
	/* get pym dev & init pvt_dev */
	pym_dev = camsys_get_dev(dev_id);
	if (pym_dev == NULL) {
		printf("dev_id:%d, pym get dev failed \n", dev_id);
		return -ENOMEM;
	}
	pym_dev->pvt_dev = pym;

	/* init pym regs */
	pym->regs_start = pym_dev->base_reg; /*may no need*/
	pym->regs_end = pym_dev->base_reg; /*may no need*/
	pym->base_reg = (void *)(uintptr_t)pym_dev->base_reg;
	if (pym->base_reg == NULL) {
		printf("Failed to remap io region(%pK) \r\n", pym->base_reg);
		return -ENOMEM;
	}

	/* init irq */
	pym->irq = pym_dev->irq;

	/* init pym hw_id */
	pym->hw_id = pym_dev->id;

	ret = j6_pym_device_node_init(pym);
	if (ret < 0) {
		printf("init pym node fail \n");
		return ret;
	}

	osal_mutex_init(&pym->mlock);
	osal_atomic_set(&pym->gtask.refcount, 0);
	osal_atomic_set(&pym->rsccount, 0);
	osal_atomic_set(&pym->open_cnt, 0);

	printf("%s: done, ret(%d) \r\n", __func__, ret);

	return 0;
}
