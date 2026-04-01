/**
 * @file: hobot_ynr_dev.c
 * @
 * @NO{S09E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "hobot_ynr_ops.h"
#include "hobot_dev_ynr.h"
#include "vio_node_api.h"


/* YNR driver version number */
static int g_rst_en = 1;	/* switch of dynamic reset */
module_param(g_rst_en, int, 0644);

/* YNR driver version number */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct vio_version_info g_ynr_version = { .major = 1, .minor = 2 };

/* YNR device structure */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason  SYSSW_V_11.9_01
static struct hobot_ynr_dev *g_ynr_dev[YNR_MAX_HW_ID] = {NULL};

struct hobot_ynr_dev* get_ynr_private_dev(u32 hw_id) {
	if (hw_id >= YNR_MAX_HW_ID)
		return NULL;

	return g_ynr_dev[hw_id];
}
EXPORT_SYMBOL(get_ynr_private_dev);
/**
 * @NO{S09E04C01I}
 * @brief Get the driver version number
 * @param[in] version: Pointer to the version number object
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_ynr_get_version(struct vio_version_info *version)
{
	int32_t ret = 0;

	vio_info("The ynr driver version is v%d.%d", g_ynr_version.major, g_ynr_version.minor);
	memcpy(version, &g_ynr_version, sizeof(struct vio_version_info));

	return ret;
}

/**
 * @NO{S09E04C01I}
 * @brief YNR function is turned on
 * @param[in] vctx: vpf contex info
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ynr_video_open(struct vio_video_ctx *vctx)
{
	s32 ret;
	ret = ynr_open(vctx, (u32)g_rst_en);

	return ret;
}

 /**
 * @NO{S09E04C01I}
 * @brief close Callback interface of vpf framework
 * @param[in] vctx: vpf contex info
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_ynr_video_close(struct vio_video_ctx *vctx)
{
	s32 ret;
	ret = ynr_close(vctx, (u32)g_rst_en);

	return ret;
}

/**
 * @NO{S09E04C01I}
 * @brief Video buffer properties
 * @param[in] vctx: vpf contex info
 * @param[out] group_attr:
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static s32 hobot_ynr_video_get_buf_attr(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr)
{
	struct hobot_ynr_subdev *subdev = NULL;
	struct vio_subdev *vdev = NULL;
	struct ynr_init_attr *attr = NULL;
	struct hobot_ynr_dev *ynr = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)vctx->device;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason  SYSSW_V_20.7_01
	subdev = container_of(vdev, struct hobot_ynr_subdev, vdev);
	attr = &subdev->ynr_cfg->attr;
	if (vctx->id == (u32)VNODE_ID_SRC) {
		group_attr->bit_map = 1;
	} else {	//VNODE_ID_CAP or REF
		group_attr->bit_map = 3;
	}
	group_attr->is_contig = 1;
	group_attr->info[0].buf_attr.format = (s32)MEM_PIX_FMT_NV12;
	group_attr->info[0].buf_attr.planecount = 2;
	group_attr->info[0].buf_attr.width = attr->width;
	group_attr->info[0].buf_attr.height = attr->height;
	group_attr->info[0].buf_attr.wstride = attr->in_stride[0];
	group_attr->info[0].buf_attr.vstride = attr->height;

	group_attr->info[1].buf_attr.format = (s32)MEM_PIX_FMT_RAW8;
	group_attr->info[1].buf_attr.planecount = 1;
	group_attr->info[1].buf_attr.width = attr->width / 8u * 3u;
	group_attr->info[1].buf_attr.height = attr->height / 8u;

	group_attr->info[1].buf_attr.wstride = ALIGN(attr->width / 8u * 3u, 16); //ynr_cfg->blk_stride;
	group_attr->info[1].buf_attr.vstride = attr->height / 8u;

	ynr_info("[%s]  done", vctx->name);
	return 0;
}

/* A collection of functions that YNR registers with vio */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct vio_common_ops hobot_ynr_vops = {
	.open = hobot_ynr_video_open,
	.close = hobot_ynr_video_close,
	.video_set_attr = ynr_video_set_attr,
	.video_get_buf_attr = hobot_ynr_video_get_buf_attr,
	.video_start = ynr_start,
	.video_stop = ynr_stop,
	//.video_reset = hobot_ynr_video_reset,
	.video_s_ctrl = hobot_ynr_video_s_ctrl,
	//.video_g_ctrl = hobot_ynr_video_g_ctrl,
	//.video_error_callback = hobot_ynr_video_error_callback,
	.video_get_version = hobot_ynr_get_version,
};

/* Callback function provided by YNR driver */
static struct ynr_interface_ops ynr_cops = {
	.hobot_ynr_set_device_noise_reduction_parameter = ynr_set_device_noise_reduction_parameter,
	.hobot_ynr_set_reference_frame_deviation_range = ynr_set_ref_frame_deviation_range,
	.hobot_ynr_tool_read32_register = ynr_tool_read,
	.hobot_ynr_tool_write32_register = ynr_tool_write,
	.hobot_ynr_get_status = ynr_get_status,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
DECLARE_VIO_CALLBACK_OPS(ynr_interface, 0, &ynr_cops);

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver interrupt processing entry function
 * @param[in] irq: interrupt number
 * @param[in] *data : Platform device driver private data
 * @param[out] None
 * @retval irqreturn_t : handler pointer
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hobot_ynr_isr(int32_t irq, void *data)
{
	u32 int_status = 0;
	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)data;
	int_status = ynr_hw_get_irq_status(ynr->base_reg);
	ynr_hw_clear_irq_status(ynr->base_reg, int_status);
	ynr_handle_interrupt(ynr, int_status);
	ynr_dbg("int_status = %#x\n", int_status);
	return IRQ_HANDLED;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr horizontal blak configuration
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[in] count : Number of characters
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_hblank_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	uint32_t n_value = 0, o_value = 0;
	struct hobot_ynr_dev *ynr = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	if (kstrtouint(buf, 0, &n_value) != 0) {
		ynr_err("Could not recognize your input, value should be [1 - 255]");
		return (ssize_t)count;
	}

	if (n_value < 1u || n_value > 255u) {
		vio_info("Value should be [1 - 255], you entered %d", n_value);
		return (ssize_t)count;
	}
	ynr->base_cfg.hbnk_min = n_value;
	vio_info("YNR_HBNK_MIN: n_value[%d], o_value[%d]", n_value, o_value);
	return (ssize_t)count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr horizontal blak show
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_hblank_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	size_t count = 0;
	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);
	count = (size_t)sprintf(buf, "YNR_HBNK_MIN:%u\n", ynr->base_cfg.hbnk_min);
	return (ssize_t)count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr vertical blak configuration
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[in] count : Number of characters
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_vblank_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	uint32_t n_value = 0, o_value = 0;
	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	if (kstrtouint(buf, 0, &n_value) != 0) {
		ynr_err("Could not recognize your input, value should be [1 - 255]");
		return (ssize_t)count;
	}

	if (n_value < 1u || n_value > 255u) {
		ynr_err("Value should be [1 - 255], you entered %d", n_value);
		return (ssize_t)count;
	}
	ynr->base_cfg.vbnk_min = n_value;
	vio_info("YNR_VBNK_MIN: n_value[%d], o_value[%d]", n_value, o_value);
	return (ssize_t)count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief ynr vertical blak show
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_vblank_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	ssize_t count = 0;

	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	count = sprintf(buf, "YNR_VBNK_MIN:%u\n", ynr->base_cfg.vbnk_min);
	return count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief 2D3D switch
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[in] count : Number of characters
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_switch2d3d_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	uint32_t ctx_id, status;
	struct hobot_ynr_dev *ynr = NULL;
	struct ynr_init_attr *ynr_attr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d %d", &ctx_id, &status) != 2) {
		ynr_err("Could not recognize your input\n");
		return (ssize_t)count;
	}

	if (status > 3u || ctx_id >= YNR_MAX_STREAM) {
		ynr_err("invalid value, ctx_id = %d, status = %d", ctx_id, status);
		return (ssize_t)count;
	}

	ynr_attr = &ynr->ref_subdev[ctx_id].ynr_cfg->attr;
	ynr_attr->nr2d_en = status & (ynr_attr->nr_static_switch & (uint32_t)YNR_2D_CHOOSE);
	ynr->ref_subdev[ctx_id].next_nr3d_en = ((status & (ynr_attr->nr_static_switch & (uint32_t)YNR_3D_CHOOSE)) >> 1u);

	ynr_info("ctx_id = %d, status = %d, nr2d_en = %d, next_nr3d_en = %d\n", ctx_id, status, ynr_attr->nr2d_en,
				ynr->ref_subdev[ctx_id].next_nr3d_en);
	return (ssize_t)count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief 2D3D status display
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_switch2d3d_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	size_t count = 0;
	u32 i;

	struct hobot_ynr_dev *ynr = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	for(i=0; i< YNR_MAX_STREAM; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		count += (size_t)sprintf(buf + count, "[S%d][C%u][shd_idx %d] nr2d_en = %u, ne3d_en = %u\n",
								 ynr->vnode[i].flow_id, i, ynr->src_subdev[i].shd_idx,
								 ynr->ref_subdev[i].ynr_cfg->attr.nr2d_en,
								 ynr->ref_subdev[i].ynr_cfg->attr.nr3d_en);
	}
	return (ssize_t)count;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Register dump
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_ynr_reg_dump(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_ynr_dev *ynr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);
	vio_hw_resource_get(ynr->vps_device[0].vresource);
	ynr_hw_dump(ynr->base_reg);
	vio_hw_resource_put(ynr->vps_device[0].vresource);

	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Timeout display
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t ynr_hw_timeout_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	struct hobot_ynr_dev *ynr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	return snprintf(buf, PAGE_SIZE, "hw timeout: %#x\n", ynr->base_cfg.hw_time_out);
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Timeout setting
 * @param[in] *dev: Drive equipment
 * @param[in] *attr : Device properties
 * @param[in] *buf : buffer
 * @param[in] count : Number of characters
 * @param[out] None
 * @retval ssize_t : Number of characters written
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t ynr_hw_timeout_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t len)
{
	struct hobot_ynr_dev *ynr;
	u32 hw_time_out;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);
	if (sscanf(buf, "%x", &hw_time_out) != 1) {
		ynr_warn("invalid hw timeout, Please enter a positive integer [%#x-0xFFFFFFFF]\n", YNR_HW_DEFAULT_TIMEOUT);
		return -EINVAL;
	}
	if (hw_time_out < (u32)YNR_HW_DEFAULT_TIMEOUT) {
		ynr_warn("hw timeout exceeded limit [%#x-0xFFFFFFFF], hw timeout = %#x\n",
				YNR_HW_DEFAULT_TIMEOUT, hw_time_out);
		ynr->base_cfg.hw_time_out = YNR_HW_DEFAULT_TIMEOUT;
		return -EINVAL;
	}
	ynr->base_cfg.hw_time_out = hw_time_out;
	ynr_dbg("hw_timeout_ms = %#x\n", ynr->base_cfg.hw_time_out);
	return (ssize_t)len;
}

static DEVICE_ATTR(hw_timeout, 0660, ynr_hw_timeout_show, ynr_hw_timeout_store);
static DEVICE_ATTR(regdump, (S_IRUGO), (hobot_ynr_reg_dump), (NULL));
static DEVICE_ATTR(ynr_hblank, S_IWUSR | S_IRUGO, (hobot_ynr_hblank_show), (hobot_ynr_hblank_store));
static DEVICE_ATTR(ynr_vblank, S_IWUSR | S_IRUGO, (hobot_ynr_vblank_show), (hobot_ynr_vblank_store));
static DEVICE_ATTR(switch2d3d, S_IWUSR | S_IRUGO, (hobot_ynr_switch2d3d_show), (hobot_ynr_switch2d3d_store));

static struct attribute *debug_attributes[] = {
	&dev_attr_hw_timeout.attr,
	&dev_attr_regdump.attr,
	&dev_attr_ynr_hblank.attr,
	&dev_attr_ynr_vblank.attr,
	&dev_attr_switch2d3d.attr,
	NULL,
};

static struct attribute_group ynr_attr_group = {
	.attrs = debug_attributes,
};

static void hobot_ynr_clk_enable(struct hobot_ynr_stl *stl, u32 enable)
{
	if (enable == 1u)
		vio_hw_resource_get(stl->ynr->vps_device[0].vresource);
	else
		vio_hw_resource_put(stl->ynr->vps_device[0].vresource);;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR stl register
 * @param[in] *stl
 * @retval "= 0": success
 * @retval "< 0": fail
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
int32_t hobot_ynr_stl_register(struct hobot_ynr_stl *stl)
{
	struct hobot_ynr_dev* ynr;
	if (stl == NULL) {
		ynr_err("stl pointer is null\n");
		return -1;
	}
	ynr = get_ynr_private_dev(stl->hw_id);
	if (ynr == NULL) {
		ynr_err("ynr[%d] pointer is null\n", stl->hw_id);
		return -1;
	}
	ynr->stl = stl;
	stl->base_reg = ynr->base_reg;
	stl->hobot_ynr_clk_enable = hobot_ynr_clk_enable;
	stl->ynr = ynr;
	return 0;
}
EXPORT_SYMBOL(hobot_ynr_stl_register);

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR stl unregister
 * @param[in] *stl
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void hobot_ynr_stl_unregister(struct hobot_ynr_stl *stl)
{
	struct hobot_ynr_dev* ynr;
	if (stl == NULL) {
		ynr_err("stl pointer is null");
		return;
	}
	ynr = get_ynr_private_dev(stl->hw_id);
	if (ynr == NULL) {
		ynr_err("ynr[%d] pointer is null\n", stl->hw_id);
		return;
	}
	ynr->stl = NULL;
	stl->base_reg = NULL;
	stl->ynr = NULL;
	return;
}
EXPORT_SYMBOL(hobot_ynr_stl_unregister);

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Sub-device initialization
 * @param[in] *subdev: sub-device
 * @param[in] *ynr: ynr device
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void ynr_subdev_init(struct hobot_ynr_subdev *subdev, struct hobot_ynr_dev *ynr, u32 ctx_id)
{
	subdev->ynr = ynr;
	subdev->ctx_id = ctx_id;
	subdev->ynr_cfg = &ynr->ynr_cfg[ctx_id];
	subdev->ref_deviation_num = YNR_REF_FRAME_DEVIATION_DEFAULT;
	subdev->lost_ref_cnt = YNR_REF_FRAME_DEVIATION_DEFAULT;
	subdev->shd_idx = YNR_SHADOW_INVALID_VALUE;
	subdev->remote_vdev = NULL;
	osal_spin_init(&subdev->slock);
	memset(subdev->ynr_cfg, 0, sizeof(struct ynr_config));
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver node registration function
 * @param[in] *ynr: ynr device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_ynr_device_node_init(struct hobot_ynr_dev *ynr)
{
	int32_t ret = 0;
	uint32_t i;
	char name[32] = { 0 };
	struct vio_node *vnode = NULL;

	vnode = ynr->vnode;
	for (i = 0; i < YNR_MAX_STREAM; i++) {
		vnode[i].id = YNR_MODULE;
		vnode[i].hw_id = ynr->hw_id;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		vnode[i].allow_bind = ynr_allow_bind;
		vnode[i].ich_subdev[0] = &ynr->src_subdev[i].vdev;
		vnode[i].ich_subdev[1] = &ynr->ref_subdev[i].vdev;
		vnode[i].ich_subdev[1]->vdev_work = ynr_reference_worker;
		vnode[i].set_recovery = ynr_set_recovery;
		vnode[i].active_ich = 3;
		vnode[i].och_subdev[0] = &ynr->dst_subdev[i].vdev;
		//vnode[i].och_subdev[0]->vdev_work = ynr_reference_worker;
		vnode[i].active_och = 1;
		vnode[i].frame_work = ynr_frame_work;
		vnode[i].gtask = &ynr->gtask;
		ynr->src_subdev[i].vdev.vnode = &vnode[i];
		ynr->ref_subdev[i].vdev.vnode = &vnode[i];
		ynr->dst_subdev[i].vdev.vnode = &vnode[i];

		ynr_subdev_init(&ynr->src_subdev[i], ynr, i);
		ynr_subdev_init(&ynr->ref_subdev[i], ynr, i);
		ynr_subdev_init(&ynr->dst_subdev[i], ynr, i);
	}

	ynr->vps_device[0].vps_ops = &hobot_ynr_vops;
	ynr->vps_device[0].ip_dev = ynr;
	ynr->vps_device[0].vid = VNODE_ID_SRC;
	ynr->vps_device[0].vnode = vnode;
	/* For software-defined stream paths, this value needs to be determined after scene analysis.
	 * The software stream time-division multiplexes the channel, and the channel multiplexes the ip.
	 */
	ynr->vps_device[0].max_ctx = YNR_MAX_STREAM;
#ifdef __linux__
	ynr->vps_device[0].osdev.owner = THIS_MODULE;
#endif
	ynr->vps_device[0].iommu_dev = &ynr->pdev->dev;

	(void)snprintf(name, sizeof(name), "ynr%d_src", ynr->hw_id);
	ret = vio_register_device_node(name, &ynr->vps_device[0]);
	if (ret < 0) {
		ynr_err("%s ynr%d_src register failed\n", __func__, ynr->hw_id);
		return ret;
	}

	ynr->vps_device[1].vps_ops = &hobot_ynr_vops;
	ynr->vps_device[1].ip_dev = ynr;
	ynr->vps_device[1].vid = VNODE_ID_SRC + 1u;
	ynr->vps_device[1].vnode = vnode;
	/* For software-defined stream paths, this value needs to be determined after scene analysis.
	 * The software stream time-division multiplexes the channel, and the channel multiplexes the ip.
	 */
	ynr->vps_device[1].max_ctx = YNR_MAX_STREAM;
#ifdef __linux__
	ynr->vps_device[1].osdev.owner = THIS_MODULE;
#endif

	ynr->vps_device[1].iommu_dev = &ynr->pdev->dev;

	(void)snprintf(name, sizeof(name), "ynr%d_ref", ynr->hw_id);
	ret = vio_register_device_node(name, &ynr->vps_device[1]);
	if (ret < 0) {
		vio_unregister_device_node(&ynr->vps_device[0]);
		ynr_err("%s ynr%d_ref register failed\n", __func__, ynr->hw_id);
		return ret;
	}

	ynr->vps_device[2].vps_ops = &hobot_ynr_vops;
	ynr->vps_device[2].ip_dev = ynr;
	ynr->vps_device[2].vid = VNODE_ID_CAP;
	ynr->vps_device[2].vnode = vnode;
	/* For software-defined stream paths, this value needs to be determined after scene analysis.
	 * The software stream time-division multiplexes the channel, and the channel multiplexes the ip.
	 */
	ynr->vps_device[2].max_ctx = YNR_MAX_STREAM;
#ifdef __linux__
	ynr->vps_device[2].osdev.owner = THIS_MODULE;
#endif
	ynr->vps_device[2].iommu_dev = &ynr->pdev->dev;

	(void)snprintf(name, sizeof(name), "ynr%d_cap", ynr->hw_id);
	ret = vio_register_device_node(name, &ynr->vps_device[2]);
	if (ret < 0) {
		vio_unregister_device_node(&ynr->vps_device[1]);
		vio_unregister_device_node(&ynr->vps_device[0]);
		ynr_err("%s ynr%d_cap register failed\n", __func__, ynr->hw_id);
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver detection registration function
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_ynr_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct hobot_ynr_dev *ynr = NULL;
	struct resource *mem_res = NULL;
	struct device_node *dnode = NULL;
	struct device *dev = NULL;

	dev = &pdev->dev;
	dnode = dev->of_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)devm_kzalloc(dev, sizeof(struct hobot_ynr_dev), GFP_KERNEL);
	if (ynr == NULL) {
		ynr_err("%s allocate memory for ynr failed\n", __func__);
		return -ENOMEM;
	}
	ynr->pdev = pdev;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		ynr_err("%s Failed to get io memory region(%pK)", __func__, mem_res);
		return -EBUSY;
	}

	ynr->regs_start = mem_res->start;
	ynr->regs_end = mem_res->end;
	ynr->base_reg = devm_ioremap(&pdev->dev, mem_res->start, resource_size(mem_res));
	if (ynr->base_reg == NULL) {
		ynr_err("%s Failed to remap io region(%pK)", __func__, ynr->base_reg);
		return -ENOMEM;
	}

	/* Get IRQ SPI number */
	ynr->irq = platform_get_irq(pdev, 0);
	if (ynr->irq < 0) {
		ynr_err("%s Failed to get ynr_irq(%d)", __func__, ynr->irq);
		return -EBUSY;
	}

	ret = devm_request_irq(dev, (u32)ynr->irq, hobot_ynr_isr, IRQF_TRIGGER_HIGH, "ynr", (void *)ynr);
	if (ret != 0) {
		ynr_err("%s request_irq(IRQ_ynr %d) is fail(%d)", __func__, ynr->irq, ret);
		return ret;
	}
	osal_disable_irq((uint32_t)ynr->irq);

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &ynr->hw_id);
	if (ret < 0 || ynr->hw_id >= YNR_MAX_HW_ID) {
		dev_err(dev, "id read is fail(%d), hw_id = %d", ret, ynr->hw_id);
		return ret;
	}
	ynr->hw_id = vio_get_alias_id(ynr->hw_id);

	ret = hobot_ynr_device_node_init(ynr);
	if (ret < 0) {
		ynr_err("%s Failed to init ynr node", __func__);
		return ret;
	}
	ret = sysfs_create_group(&ynr->vps_device[0].osdev.dev.kobj, &ynr_attr_group);
	if (ret < 0) {
		ynr_err("%s: create debugfs failed (%d)\n", __func__, ret);
		vio_unregister_device_node(&ynr->vps_device[0]);
		vio_unregister_device_node(&ynr->vps_device[1]);
		vio_unregister_device_node(&ynr->vps_device[2]);
		return ret;
	}
	platform_set_drvdata(pdev, (void *)ynr);
	osal_spin_init(&ynr->shared_slock);
	osal_spin_init(&ynr->slock);
	osal_mutex_init(&ynr->mlock);
	osal_mutex_init(&ynr->mlock_map);
	osal_atomic_set(&ynr->open_cnt, 0);
	vio_register_callback_ops(&cb_ynr_interface, YNR_MODULE, COPS_0);
	g_ynr_dev[ynr->hw_id] = ynr;
	vio_info("%s ynr probe successfully", __func__);

	return ret;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver removal function
 * @param[in] *pdev: platform device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_ynr_remove(struct platform_device *pdev)
{
	struct hobot_ynr_dev *ynr = NULL;
	struct device *dev = NULL;

	if (pdev == NULL) {
		ynr_err("%s pdev = NULL", __func__);
		return -EFAULT;
	}
	dev = &pdev->dev;
	vio_unregister_callback_ops(YNR_MODULE, COPS_0);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)platform_get_drvdata(pdev);
	if (NULL != ynr) {
		sysfs_remove_group(&dev->kobj, &ynr_attr_group);
		vio_unregister_device_node(&ynr->vps_device[0]);
		vio_unregister_device_node(&ynr->vps_device[1]);
		vio_unregister_device_node(&ynr->vps_device[2]);
		devm_free_irq(dev, (u32)ynr->irq, (void *)ynr);
		platform_set_drvdata(pdev, NULL);
		g_ynr_dev[ynr->hw_id] = NULL;
		vio_info("%s ynr removed successfully", __func__);
		return 0;
	}

	ynr_err("%s ynr is null, cannot be removed", __func__);
	return -EFAULT;
}
/* Compatibility identifier of the YNR driver */
static const struct of_device_id hobot_ynr_match[] = {
	{
		.compatible = "hobot,j6-ynr",
	},
	{},
};

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief suspend
 * @param[in] *pdev: platform device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ynr_suspend(struct device *dev)
{
	struct hobot_ynr_dev *ynr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	ynr = (struct hobot_ynr_dev *)dev_get_drvdata(dev);

	if (osal_atomic_read(&ynr->open_cnt) != 0) {
		ynr_err("faild, device node cnt = %d\n", osal_atomic_read(&ynr->open_cnt));
		return -1;
	}
	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief resume
 * @param[in] *pdev: platform device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ynr_resume(struct device *dev)
{
	ynr_info("done\n");
	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Runtime mode suspend
 * @param[in] *pdev: platform device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ynr_runtime_suspend(struct device *dev)
{
	return 0;
}

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief Runtime mode resume
 * @param[in] *pdev: platform device
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ynr_runtime_resume(struct device *dev)
{
	return 0;
}


/* Collection of callback functions for YNR sleep wake up */
static const struct dev_pm_ops hobot_ynr_pm_ops = {
	.suspend = ynr_suspend,
	.resume = ynr_resume,
	.runtime_suspend = ynr_runtime_suspend,
	.runtime_resume = ynr_runtime_resume,
};

MODULE_DEVICE_TABLE(of, hobot_ynr_match);
/* Platform device driver registration collection */
static struct platform_driver hobot_ynr_driver = { .probe = hobot_ynr_probe,
						   .remove = hobot_ynr_remove,
						   .driver = {
							   .name = MODULE_NAME,
							   .owner = THIS_MODULE,
							   .pm = &hobot_ynr_pm_ops,
							   .of_match_table = hobot_ynr_match,
						   } };

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver initialization function
 * @param[in] None
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": fail
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_ynr_init(void)
{
	int32_t ret = platform_driver_register(&hobot_ynr_driver);
	if (ret != 0)
		ynr_err("%s J6 ynr register failed: %d", __func__, ret);

	return ret;
}

late_initcall(hobot_ynr_init);

/**
 * @NO{S09E01C01}
 * @ASIL{B}
 * @brief YNR driver exit function
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_ynr_exit(void)
{
	platform_driver_unregister(&hobot_ynr_driver);
}

module_exit(hobot_ynr_exit);

MODULE_AUTHOR("Zhang Shiyao<shiyao.zhang@horizon.com>");
MODULE_DESCRIPTION("J6 YNR driver");
MODULE_LICENSE("GPL");
