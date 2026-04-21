/**
 * @file: hobot_dev_stitch.c
 * @brief       frame stitching driver
 * @details     provide device driver interface
 * @author      shiyao.zhang@horizon.ai
 * @date        2022-8-29
 * @version     v0.0.1
 * @copyright   Copyright (C) 2022 Horizon Robotics Inc.
 * @NO{S09E04C01}
 * @ASIL{B}
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/poll.h>

#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/interrupt.h>

#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/uaccess.h>

#include <linux/irq.h>
#include <linux/kfifo.h>

#include "hobot_dev_stitch.h"
#include "hobot_stitch_ops.h"
#include "vio_node_api.h"


#define MODULE_NAME "J6 STITCH"


static int g_rst_en = 0;	/* switch of dynamic reset */
module_param(g_rst_en, int, 0644);


static struct hobot_stitch_dev *g_sth = NULL;

static void sth_clk_enable(u32 enable)
{
	if (enable == 1u)
		vio_hw_resource_get(g_sth->vps_device[0].vresource);
	else
		vio_hw_resource_put(g_sth->vps_device[0].vresource);;
}

/**
 * @NO{S09E04C01}
 * @brief stl driver regist interface
 *
 * @param[in] *stl_ops: vpf contex info
 * @param[in] **sth: point to  the pointer of hobot_stitch_dev
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 hobot_stitch_stl_register(struct sth_stl_ops *stl_ops, struct hobot_stitch_dev **sth)
{
	if (g_sth == NULL) {
		sth_err("stitch func driver have not install\n");
		return -1;
	}
	osal_mutex_lock(&g_sth->mlock);
	g_sth->stl_ops = stl_ops;
	g_sth->stl_ops->sth_clk_enable = sth_clk_enable;
	*sth = g_sth;
	// todo regist clk enable interface
	osal_mutex_unlock(&g_sth->mlock);
	sth_info("stitch stl register success\n");

	return 0;
}
EXPORT_SYMBOL(hobot_stitch_stl_register);

/**
 * @NO{S09E04C01}
 * @brief stl driver unregist interface
 *
 * @param[in] *stl_ops: vpf contex info
 * @param[in] **sth_stl: point to  the pointer of hobot_stitch_stl_dev
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void hobot_stitch_stl_unregister(void **sth_stl)
{
	if (g_sth == NULL) {
		sth_err("stitch func driver have not install\n");
		return;
	}
	osal_mutex_lock(&g_sth->mlock);
	g_sth->stl_ops = NULL;
	*sth_stl = g_sth->stl_dev;
	osal_mutex_unlock(&g_sth->mlock);
	sth_info("stitch stl unregister success\n");
}
EXPORT_SYMBOL(hobot_stitch_stl_unregister);


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct vio_version_info g_sth_version = {	/*The version id of STH driver*/
	.major = 1,
	.minor = 3
};
static s32 sth_get_version(struct vio_version_info *version)
{
	s32 ret = 0;

	(void)memcpy(version, &g_sth_version, sizeof(struct vio_version_info));
	sth_info("model version, major = %d, minor = %d\n", g_sth_version.major, g_sth_version.minor);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @brief show hw timeout value
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] *buf: message buf;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t stitch_hw_timeout_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);

	return snprintf(buf, PAGE_SIZE, "hw timeout: %d ms\n", sth->hw_timeout_ms / HW_PROCESS_TIMEOUT_PAR);
}


/**
 * @NO{S09E04C01}
 * @brief set hw timeout value
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[out] None
 * @retval "size": data size
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t stitch_hw_timeout_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t len)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);
	if (sscanf(buf, "%u", &sth->hw_timeout_ms) != 1) {
		sth->hw_timeout_ms = HW_PROCESS_DETAULT_TIMEOUT_MS;
		vio_err("invalid hw timeout, Please enter a positive integer (0-5000)ms\n");
		return -EINVAL;
	}
	if (sth->hw_timeout_ms > 5000u) {
		vio_err("hw timeout exceeded maximum(5 000ms) limit, hw timeout = %d\n",
				sth->hw_timeout_ms);
		sth->hw_timeout_ms = HW_PROCESS_DETAULT_TIMEOUT_MS;
		return -EINVAL;
	}
	sth->hw_timeout_ms = sth->hw_timeout_ms * HW_PROCESS_TIMEOUT_PAR;
	vio_dbg("loading->hw_timeout_ms = %d\n", sth->hw_timeout_ms);
	return (ssize_t)len;
}
static DEVICE_ATTR(hw_timeout, 0660, stitch_hw_timeout_show, stitch_hw_timeout_store);

/**
 * @NO{S09E04C01}
 * @brief dump hw reg value
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] *buf: message buf;
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t stitch_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);
	vio_set_clk_rate("cam_sth", MAX_CAM_STH_FREQ);
	vio_clk_enable("cam_sth");
	sth_hw_dump(sth->base_reg);
	vio_clk_disable("cam_sth");

	return 0;
}
static DEVICE_ATTR(regdump, 0444, stitch_reg_dump, NULL);/*PRQA S 4501,0636*/

static ssize_t stitch_debug_switch_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);

	return snprintf(buf, PAGE_SIZE, "debug: %d\n", sth->debug);
}

static ssize_t stitch_debug_switch_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t len)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);
	if (sscanf(buf, "%u", &sth->debug) != 1) {
		vio_err("invalid value, Please enter a positive integer (0/1)\n");
		return -EINVAL;
	}

	return (ssize_t)len;
}
static DEVICE_ATTR(debug_switch, 0660, stitch_debug_switch_show, stitch_debug_switch_store);


//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
VPF_LOADING_SHOW_MACRO(stitch, struct hobot_stitch_dev, loading);

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
VPF_LOADING_STORE_MACRO(stitch, struct hobot_stitch_dev, loading);

static DEVICE_ATTR(loading, 0660, stitch_loading_show, stitch_loading_store);/*PRQA S 4501,0636*/

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_dev_stitch.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
	&dev_attr_loading.attr,
	&dev_attr_regdump.attr,
	&dev_attr_debug_switch.attr,
	&dev_attr_hw_timeout.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: hobot_dev_stitch.c
 * Attention: NA
 */
static struct attribute_group sth_attr_group = {
	.attrs	= debug_attributes,
};
 /**
 * @NO{S09E04C01}
 * @brief sth isr handle interface
 *
 * @param[in] irq: irq number
 * @param[in] data: file to handle
 * @param[out] None
 *
 * @retval "= 1": hanled interrupt
 *
 * @data_read None
 * @data_updated None
 * @callergraph
 * @design
 */
static irqreturn_t stitch_isr(int irq, void *data)
{
	u32 status = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_stitch_dev *sth = (struct hobot_stitch_dev *)data;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	u64 flag = 0;

	vio_e_barrier_irqs(sth, flag);
	osal_timer_stop(&sth->watchdog_timer);
	vio_x_barrier_irqr(sth, flag);
#endif

	status = sth_hw_get_irq_state(sth->base_reg);	//read isr state and clear

	sth_handle_interrupt(sth, status);
	sth_dbg("irg status = 0x%x\n", status);

	return IRQ_HANDLED;
}

 /**
 * @NO{S09E04C01I}
 * @brief open Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 stitch_vpf_open(struct vio_video_ctx *vctx)
{
	s32 ret;
	ret = sth_open(vctx, (u32)g_rst_en);

	return ret;
}

 /**
 * @NO{S09E04C01I}
 * @brief close Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 stitch_vpf_close(struct vio_video_ctx *vctx)
{
	s32 ret;
	ret = sth_close(vctx, (u32)g_rst_en);

	return ret;
}


 /**
 * @NO{S09E04C01I}
 * @brief close Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] group_attr: buffer attribute of current pieline
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 stitch_get_buf_attr(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr)
{
	s32 ret = 0;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	struct vio_subdev *vdev;
	struct stitch_cfg *sth_cfg;
	struct vbuf_attr *buf_attr;
	struct stitch_ch_attr* ch_attr;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct stitch_subdev, vdev);/*PRQA S 2810,0497*/
	subnode = subdev->subnode;
	sth_cfg = &subnode->sth_cfg;
	buf_attr = &group_attr->info[0].buf_attr;

	group_attr->bit_map = 1;
	buf_attr->planecount = 2;
	buf_attr->format = (s32)MEM_PIX_FMT_NV12;
	group_attr->vbuf_type_mask = STH_DATA_BUFFER_MASK;

	if (vctx->id < MAX_SRC_FRAME_NUMS) {	//modify  VNODE_ID_CAP -> MAX_SRC_FRAME_NUMS for converity
		ch_attr = &sth_cfg->inch_attr[vctx->id];
	} else {
		ch_attr = &sth_cfg->och_attr;
	}

	buf_attr->width = ch_attr->width;
	buf_attr->height = ch_attr->height;
	buf_attr->wstride = ch_attr->width;
	buf_attr->vstride = ch_attr->height;

	sth_info("[C%d][%s] wstride = %d, vstride = %d\n",
			subnode->ctx_id, vctx->name, buf_attr->wstride, buf_attr->vstride);
	return ret;
}

 /**
 * @NO{S09E04C01I}
 * @brief turn on frame stream Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 sth_vpf_start(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;

	vctx->event = VIO_FRAME_NONE;
	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;

	// 	vnode->leader = 1;
	osal_set_bit((u32)VIO_NODE_START, &vnode->state);
	// sth_generate_cfg_word(subnode);	//J6在start的时候确定配置字
	sth_info("[C%d][%s] leader %d\n", vnode->ctx_id, vctx->name, vdev->leader);
	return ret;
}

/**
 * @NO{S09E04C01}
 * @brief check stop state of stitch vnode
 *
 * @param[in] *subnode: point to stitch_subnode instance
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
#define TIMEOUT_CNT 10
static s32 sth_check_stop_state(struct stitch_subnode *subnode)
{
	u32 cnt = TIMEOUT_CNT;

	while (cnt > 0u) {
		if (osal_atomic_read(&subnode->work_status) != 1)
		       break;
		cnt--;
		osal_msleep(5);
	}
	if (cnt == 0u && osal_atomic_read(&subnode->work_status) == 1) {
		sth_err("[C%d] stop timeout, cnt= %d\n", subnode->ctx_id, cnt);
		return -1;
	}
	return 0;
}
/**
 * @NO{S09E04C01}
 * @brief turn off the vdev channel
 *
 * @param[in] vdev: point to vio_subdev instance
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 sth_streamoff(struct vio_subdev *vdev)
{
	u32 i;
	s32 ret = 0;
	struct stitch_subdev *subdev;
	struct stitch_subnode *subnode;
	struct vio_node *vnode;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct stitch_subdev, vdev);
	subnode = subdev->subnode;
	vnode = vdev->vnode;
	if (osal_atomic_read(&vnode->start_cnt) != 0) {
		sth_info("[C%d][%s] streamoff, vonode start_cnt = %d\n",
				vnode->ctx_id, vdev->name, osal_atomic_read(&vnode->start_cnt));
		return 0;
	}
	ret = sth_check_stop_state(subnode);
	if (ret < 0)
		return ret;
	subnode->cur_timestamp = 0;
	subnode->frame_state = 0;
	osal_atomic_set(&subnode->work_status, 0);
	subnode->dst_frame = NULL;
	for (i = 0; i < MAX_SRC_FRAME_NUMS; i++)
		subnode->src_frames[i] = NULL;

	osal_fifo_reset(&subnode->synced_fifo); //请缓冲队列
	return ret;
}
/**
 * @NO{S09E04C01I}
 * @brief turn off frame stream Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 sth_vpf_stop(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct vio_subdev *vdev;

	vctx->event = VIO_FRAME_NONE;
	vdev = vctx->vdev;
	ret = sth_streamoff(vdev);
	if (ret < 0)
		return ret;
	vctx->event = VIO_FRAME_HUP;
	osal_wake_up(&vctx->done_wq);
	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct vio_common_ops sth_vops = {
	.open = stitch_vpf_open,
	.close = stitch_vpf_close,
	.video_set_attr = sth_set_init_attr,
	.video_get_buf_attr = stitch_get_buf_attr,
	.video_set_attr_ex = sth_set_init_attr,
	.video_get_attr = sth_get_init_attr,
	.video_set_ichn_attr = sth_set_ichn_attr,
	.video_set_ichn_attr_ex = sth_set_ichn_attr,
	.video_set_ochn_attr = sth_set_ochn_attr,
	.video_set_ochn_attr_ex = sth_set_ochn_attr,
	.video_start = sth_vpf_start,
	.video_stop = sth_vpf_stop,
	.video_get_version = sth_get_version,
};

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief: suspend function of PM;
 * @param[in] *dev: point to struct device instance;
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
static int32_t stitch_suspend(struct device *dev)
{
	struct hobot_stitch_dev *sth;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)dev_get_drvdata(dev);

	if (osal_atomic_read(&sth->open_cnt) != 0) {
		sth_err("faild, device node cnt = %d\n", osal_atomic_read(&sth->open_cnt));
		return -1;
	}

	return 0;
}
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief: resume function of PM;
 * @param[in] *dev: point to struct device instance;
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
static int32_t stitch_resume(struct device *dev)
{
	return 0;
}

static int32_t stitch_runtime_suspend(struct device *dev)
{
	return 0;
}

static int32_t stitch_runtime_resume(struct device *dev)
{
	return 0;
}

static const struct dev_pm_ops stitch_pm_ops = {
	.suspend = stitch_suspend,
	.resume = stitch_resume,
	.runtime_suspend = stitch_runtime_suspend,
	.runtime_resume = stitch_runtime_resume,
};

/**
 * @NO{S09E04C01}
 * @brief stitch rigister char device interface
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static s32 stitch_device_node_init(struct hobot_stitch_dev *sth)
{
	u32 i, j;
	s32 ret = 0;
	char name[32];
	struct vio_node *vnode;
	//软件数据初始化
	vnode = sth->vnode;
	sth->gtask.no_worker = 1;
	for (i = 0; i < MAX_STH_PROCESS_FLOW; i++) {	//绑定vnode 与 vdev，节点与其通道绑定（静态的）
		vnode[i].id = STH_MODULE;
		vnode[i].hw_id = 0;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		for (j = 0; j < STH_ICH_NUM; j++) {
			vnode[i].ich_subdev[j] = &sth->subnode[i].subdev[j].vdev;
			vnode[i].ich_subdev[j]->vdev_work = sth_judge_triger_worker;
			vnode[i].ich_subdev[j]->id = j;	//channal id
			vnode[i].active_ich |= (u32)1u << j;
			vnode[i].allow_bind = sth_allow_bind;
		}
		vnode[i].och_subdev[0] = &sth->subnode[i].subdev[STH_MAX_DEVICE - 1u].vdev;
		vnode[i].och_subdev[0]->id = VNODE_ID_CAP;
		vnode[i].active_och = 1;

		for (j = 0; j < STH_MAX_DEVICE; j++) {
			sth->subnode[i].subdev[j].subnode = &sth->subnode[i];
			sth->subnode[i].subdev[j].vnode = &vnode[i];
			sth->subnode[i].subdev[j].vdev.vnode = &vnode[i];
		}
		vnode[i].gtask = &sth->gtask;
		sth->subnode[i].ctx_id = i;
		sth->subnode[i].sth = sth;
		ret = osal_fifo_alloc(&sth->subnode[i].synced_fifo, (u32)sizeof(struct sth_synced_node)*FIFO_SIZE, GFP_KERNEL);
		if (ret) {
			sth_err("vnode[%d] failed to allocate memory for synced_fifo, ret = %d\n", i, ret);
			for (j = 0; j < i; ++j) {
				osal_fifo_free(&sth->subnode[j].synced_fifo);
			}
			return ret;
		}
	}

	//注册设备节点
	//输入通道节点注册
	for (j = 0; j < STH_ICH_NUM; j++) {
		sth->vps_device[j].vps_ops = &sth_vops;
		sth->vps_device[j].ip_dev = sth;
		sth->vps_device[j].vid = VNODE_ID_SRC + j;
		sth->vps_device[j].vnode = vnode;
		sth->vps_device[j].max_ctx = (s32)MAX_STH_PROCESS_FLOW;
		sth->vps_device[j].iommu_dev = &sth->pdev->dev;
		(void)sprintf(name, "stitch%d_ich%d", vnode->hw_id, j);
#ifdef __linux__
		sth->vps_device[j].osdev.owner = THIS_MODULE;
#endif
		ret = vio_register_device_node(name, &sth->vps_device[j]);
		if (ret < 0) {
			sth_err("register src[%d] device node fail, ret = %d", j, ret);
			for (i = 0; i < j; i++)
				vio_unregister_device_node(&sth->vps_device[i]);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	//输出通道节点注册
	sth->vps_device[STH_MAX_DEVICE - 1u].vps_ops = &sth_vops;
	sth->vps_device[STH_MAX_DEVICE - 1u].ip_dev = sth;
	sth->vps_device[STH_MAX_DEVICE - 1u].vid = VNODE_ID_CAP;
	sth->vps_device[STH_MAX_DEVICE - 1u].vnode = vnode;
	sth->vps_device[STH_MAX_DEVICE - 1u].max_ctx = (s32)MAX_STH_PROCESS_FLOW;
	sth->vps_device[STH_MAX_DEVICE - 1u].iommu_dev = &sth->pdev->dev;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason  SYSSW_V_11.6_02
	sth->vps_device[STH_MAX_DEVICE - 1u].base_reg = (u64)sth->base_reg;
#ifdef __linux__
	sth->vps_device[STH_MAX_DEVICE - 1u].osdev.owner = THIS_MODULE;
#endif
	(void)sprintf(name, "stitch%d_och", vnode->hw_id);
	ret = vio_register_device_node(name, &sth->vps_device[STH_MAX_DEVICE - 1u]);
	if (ret < 0) {
		sth_err("register cap device node fail, ret = %d", ret);
		for (i = 0; i < STH_ICH_NUM; i++)
			vio_unregister_device_node(&sth->vps_device[i]);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	sth_info("ichn_active = 0x%x, ochn_active = 0x%x\n", vnode[0].active_ich, vnode[0].active_och);

	//预分配的ION  buffer
	ret = sth_cfg_buffer_alloc(sth, &sth->cfg_buff);
	if (ret != 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	ret = sth_backup_frame_alloc(sth, &sth->bkframe);
	if (ret != 0) {
		sth_cfg_buffer_free(sth, &sth->cfg_buff);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}
	return ret;
err2:
	for (i = 0; i < STH_MAX_DEVICE; i++)
		vio_unregister_device_node(&sth->vps_device[i]);
err:
	for (i = 0; i < MAX_STH_PROCESS_FLOW; i++) {
		osal_fifo_free(&sth->subnode[i].synced_fifo);
	}
	return ret;
}



/**
 * @NO{S09E04C01}
 * @brief stitch platform driver probe interface
 *
 * @param[in] pdev: platform device struct
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_stitch_probe(struct platform_device *pdev)
{
	s32 ret;
	struct hobot_stitch_dev *sth;
	struct resource *mem_res;
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)devm_kzalloc(dev, sizeof(struct hobot_stitch_dev), GFP_KERNEL);
	if (sth == NULL) {
		dev_err(dev, "stitch is NULL");
		ret = -ENOMEM;
		return ret;
	}

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		dev_err(dev, "Failed to get io memory region");
		ret = -EBUSY;
		return ret;
	}
	sth->regs_start = mem_res->start;
	sth->regs_end = mem_res->end;
	dev_info(dev, "stitch regs start=%llx, regs_end=%llx\n", sth->regs_start,
		 sth->regs_end);
	sth->base_reg = devm_ioremap(dev, mem_res->start, resource_size(mem_res));
	if (sth->base_reg == NULL) {
		dev_err(dev, "Failed to remap io region");
		ret = -ENOMEM;
		return ret;
	}

	/* Get func IRQ  number */
	sth->irq = platform_get_irq(pdev, 0);
	if (sth->irq < 0) {
		dev_err(dev, "Failed to get stitch_irq(%d)", sth->irq);
		ret = -EBUSY;
		return ret;
	}
	ret = devm_request_irq(dev, (u32)sth->irq, stitch_isr, IRQF_TRIGGER_HIGH, "stitch", (void *)sth);
	if (ret != 0) {
		dev_err(dev, "request_irq(IRQ_STITCH %d) is fail, ret = %d", sth->irq, ret);
		return ret;
	}
	sth->pdev = pdev;
	ret = stitch_device_node_init(sth);
	if (ret < 0) {
		dev_err(dev, "stitch device node init is fail, ret = %d", ret);
		ret = -EBUSY;
		return ret;
	}
	ret = sysfs_create_group(&sth->vps_device[0].osdev.dev.kobj, &sth_attr_group);
	if (ret < 0) {
		dev_err(dev, "%s: create debugfs failed (%d)\n", __func__, ret);
		return ret;
	}
	osal_disable_irq((u32)sth->irq);
	osal_spin_init(&sth->slock);
	osal_mutex_init(&sth->mlock);/* PRQA S 3334 */
	osal_atomic_set(&sth->open_cnt, 0);
	platform_set_drvdata(pdev, (void *)sth);
	g_sth = sth;
	sth->hw_timeout_ms = HW_PROCESS_DETAULT_TIMEOUT_MS * HW_PROCESS_TIMEOUT_PAR;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	osal_timer_init(&sth->watchdog_timer, watchdog_timer_callback, sth);
#endif
	dev_info(dev, "%s: success, ret = %d\n", __func__, ret);

	return 0;
}

/**
 * @NO{S09E04C01}
 * @brief stitch platform driver remove interface
 *
 * @param[in] pdev: platform device struct
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_stitch_remove(struct platform_device *pdev)/*PRQA S 3673*/
{
	u32 i;
	s32 ret = 0;
	struct hobot_stitch_dev *sth;

	if (pdev == NULL) {
		sth_err("pdev is NULL\n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	sth = (struct hobot_stitch_dev *)platform_get_drvdata(pdev);
	sysfs_remove_group(&sth->vps_device[0].osdev.dev.kobj, &sth_attr_group);
	sth_cfg_buffer_free(sth, &sth->cfg_buff);
	sth_backup_frame_free(sth, &sth->bkframe);
	for (i = 0; i < STH_MAX_DEVICE; i++) {
		vio_unregister_device_node(&sth->vps_device[i]);
	}

	for (i = 0; i < MAX_STH_PROCESS_FLOW; i++) {
		osal_fifo_free(&sth->subnode[i].synced_fifo);
	}
	devm_kfree(&pdev->dev, (void *)sth);
	dev_info(&pdev->dev, "%s sucess\n", __func__);

	return ret;
}


static const struct of_device_id stitch_match[] = {
	{
	 .compatible = "hobot,videostitch",
	 },
	{/* sentinel */}/* PRQA S 1041 */
};

MODULE_DEVICE_TABLE(of, stitch_match);/* PRQA S 0605 */

static struct platform_driver stitch_driver = {
	.probe = hobot_stitch_probe,
	.remove = hobot_stitch_remove,
	.driver = {
			.name = MODULE_NAME,
			.owner = THIS_MODULE,
			.pm = &stitch_pm_ops,
			.of_match_table = stitch_match,
			}
};

/**
 * @NO{S09E04C01}
 * @brief stitch platform driver register interface
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 __init hobot_stitch_init(void)
{
	s32 ret;

	ret = platform_driver_register(&stitch_driver);/*PRQA S 3469*/
	if (ret != 0) {
		pr_err("platform_driver_register failed: ret = %d\n", ret);
	}
	return ret;
}

/**
 * @NO{S09E04C01}
 * @brief stitch platform driver unregister interface
 *
 * @param[in] None
 * @param[out] None
 *
 *
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_stitch_exit(void)
{
	platform_driver_unregister(&stitch_driver);
}

late_initcall(hobot_stitch_init);/*PRQA S 0605,3219*/
module_exit(hobot_stitch_exit);/*PRQA S 0605,3219*/

MODULE_AUTHOR("Zhang Shiyao<shiyao.zhang@horizon.com>");/*PRQA S 0633*/
MODULE_DESCRIPTION("stitch driver");/*PRQA S 0633*/
MODULE_AUTHOR("Horizon Inc.");/*PRQA S 0633,0629*/
MODULE_LICENSE("GPL");/*PRQA S 0633,0629*/
