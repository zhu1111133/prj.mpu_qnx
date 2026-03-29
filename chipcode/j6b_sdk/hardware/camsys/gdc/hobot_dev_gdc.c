/**
 * @file: hobot_dev_gdc.c
 * @brief       gdc driver
 * @details     provide device driver interface
 * @author      kaikai.sun@horizon.ai
 * @date        2023-3-31
 * @version     v0.0.1
 * @copyright   Copyright (C) 2023 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */
#include "hobot_dev_gdc.h"
#include "gdc_hw_api.h"
#include "hobot_gdc_ops.h"

/**
 * Purpose: save struct hobot_gdc_dev piont;
 * Value: NULL: device not exist 1: device exist
 * Range: hobot_dev_pym.c
 * Attention: NA
 */
static struct hobot_gdc_dev *g_gdc_dev[GDC_MAX_HW_ID];

/**
 * @NO{S09E03C01I}
 * @ASIL{B}
 * @brief get GDC device piont by hw id;
 * @param[in] hw_id: GDC hw id;
 * @retval NULL or piont to struct hobot_gdc_dev instance;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
/* GDC STL use this internal interface to get g_gdc_dev point (hw_id < GDC_MAX_HW_ID)*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
struct hobot_gdc_dev *gdc_get_drvdata(u32 hw_id)
{
	if (hw_id >= GDC_MAX_HW_ID)
		return NULL;

	return g_gdc_dev[hw_id];
}
EXPORT_SYMBOL(gdc_get_drvdata);

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief save gdc device piont;
 * @param[in] *gdc: piont to struct hobot_gdc_dev;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void gdc_set_drvdata(struct hobot_gdc_dev *gdc)
{
	if (gdc != NULL)
		g_gdc_dev[gdc->hw_id] = gdc;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Enable/disable clock of gdc hardware;
 * @param[in] *gdc: point to struct hobot_gdc_dev instance;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void gdc_set_clk_enable(struct hobot_gdc_dev *gdc, u32 enable)
{
	if (enable == 1u)
		vio_hw_resource_get(gdc->vps_device[0].vresource);
	else
		vio_hw_resource_put(gdc->vps_device[0].vresource);
}
EXPORT_SYMBOL(gdc_set_clk_enable);

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief Configuration initial parameters function of GDC
* @param[in] *vctx: vpf contex info
* @param[in] arg: User configuration parameters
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
static s32 gdc_video_set_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	struct gdc_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&subdev->gdc_setting,
		(void __user *) arg, sizeof(gdc_settings_t));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
		return -EFAULT;
	}

	if (vdev->id == VNODE_ID_SRC) {
		ret = gdc_iommu_map(subdev);
		if (ret < 0)
			return ret;

		vdev->leader = 1;
	}

	osal_set_bit((s32)VIO_SUBDEV_DMA_OUTPUT, &vdev->state);
	vio_info("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief Get Configuration initial parameters function of GDC
* @param[in] *vctx: vpf contex info
* @retval "= 0": success
* @retval "< 0": failure
* @param[out] arg: User configuration parameters
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
static s32 gdc_video_get_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	u64 copy_ret;
	struct gdc_subdev *subdev;
	struct vio_subdev *vdev;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *) arg,
		(void *)&subdev->gdc_setting, sizeof(gdc_settings_t));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy from user, ret = %lld\n", __func__, copy_ret);
		return -EFAULT;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief Configuration extra initial parameters function of GDC
* @param[in] *vctx: vpf context info
* @param[in] arg: User configuration extra initial parameters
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 gdc_video_set_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	size_t copy_ret;
	struct gdc_subdev *subdev;
	struct vio_subdev *vdev;
	gdc_settings_t gdc_setting;
	uint32_t uv_size_divisor = 2u;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app((void *)&gdc_setting,
		(void __user *) arg, sizeof(gdc_settings_t));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy from user, ret = %ld\n", __func__, copy_ret);
		return -EFAULT;
	}
	vio_dbg("vdev->id :%d", vdev->id);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (gdc_setting.gdc_config.sequential_mode == 1u || gdc_setting.gdc_config.sequential_mode == 2u) {
		uv_size_divisor = 4u;
	}
#endif

	if (vdev->id == VNODE_ID_SRC) {
		memcpy(&subdev->gdc_setting, &gdc_setting, sizeof(gdc_settings_t));
		ret = gdc_iommu_map(subdev);
		if (ret < 0)
			return ret;

		vdev->dynamic_plane_size[0][0] = (u64)gdc_setting.gdc_config.input_stride *
			(u64)gdc_setting.gdc_config.input_height;
		vdev->dynamic_plane_size[0][1] = vdev->dynamic_plane_size[0][0] / uv_size_divisor;
	} else {
		vdev->dynamic_plane_size[0][0] = (u64)gdc_setting.gdc_config.output_stride *
			(u64)gdc_setting.gdc_config.output_height;
		vdev->dynamic_plane_size[0][1] = vdev->dynamic_plane_size[0][0] / uv_size_divisor;
	}
	vio_dbg("[%s][C%d] %s: done\n", vctx->name, vctx->ctx_id, __func__);

	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief Get buffer attribute function of gdc
* @param[in] *vctx: vpf contex info
* @retval "= 0": success
* @retval "< 0": failure
* @param[out] *group_attr: buffer attribute parameters
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_metric_violation:SUPPRESS]
static s32 gdc_video_reqbufs(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr)
{
	s32 ret = 0;
	struct gdc_subdev *subdev;
	struct vio_subdev *vdev;
	gdc_settings_t *gdc_cfg;
	enum mem_pixel_format_t format = MEM_PIX_FMT_NV12;

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct gdc_subdev, vdev);
	gdc_cfg = &subdev->gdc_setting;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (gdc_cfg->gdc_config.sequential_mode == 1u) {
		format = MEM_PIX_FMT_NV12_10_8_8;
	} else if (gdc_cfg->gdc_config.sequential_mode == 2u) {
		format = MEM_PIX_FMT_NV12_12_8_8;
	} else {
		format = MEM_PIX_FMT_NV12;
	}
#endif

	if (vctx->id == VNODE_ID_SRC) {
		group_attr->bit_map = 1;
		group_attr->info[0].buf_attr.format = (s32)format;
		group_attr->info[0].buf_attr.planecount = 2u;
		group_attr->info[0].buf_attr.width = gdc_cfg->gdc_config.input_width;
		group_attr->info[0].buf_attr.height = gdc_cfg->gdc_config.input_height;
		group_attr->info[0].buf_attr.wstride = gdc_cfg->gdc_config.input_stride;
		group_attr->info[0].buf_attr.vstride = gdc_cfg->gdc_config.input_height;
		group_attr->vbuf_type_mask = GDC_FB_BUFFER_MASK;
	} else {
		group_attr->bit_map = 1;
		group_attr->info[0].buf_attr.format = (s32)format;
		group_attr->info[0].buf_attr.planecount = 2;
		group_attr->info[0].buf_attr.width = gdc_cfg->gdc_config.output_width;
		group_attr->info[0].buf_attr.height = gdc_cfg->gdc_config.output_height;
		group_attr->info[0].buf_attr.wstride = gdc_cfg->gdc_config.output_stride;
		group_attr->info[0].buf_attr.vstride = gdc_cfg->gdc_config.output_height;
		group_attr->is_contig = 1u;
		group_attr->vbuf_type_mask = GDC_OUT_BUFFER_MASK;
	}

	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief turn on frame stream callback interface of vpf framework
* @param[in] *vctx: vpf contex info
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
static s32 gdc_video_streamon(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	struct vio_node *vnode;
	struct vio_subdev *vdev;

	vctx->event = VIO_FRAME_NONE;
	vdev = vctx->vdev;
	vnode = vdev->vnode;
	vnode->leader = 1;
	vio_info("[%s][S%d][C%d] %s leader %d\n", vctx->name, vnode->flow_id,
		vnode->ctx_id, __func__, vdev->leader);

	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief turn off frame stream callback interface of vpf framework
* @param[in] *vctx: vpf contex info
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
static s32 gdc_video_streamoff(struct vio_video_ctx *vctx)
{
	s32 ret = 0;
	return ret;
}

/**
* @NO{S09E03C01I}
* @ASIL{B}
* @brief close callback interface of vpf framework
* @param[in] *vctx: Point to vio_video_ctx;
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
static s32 gdc_video_close(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = gdc_subdev_close(vctx, gdc_get_rst_en());

	return ret;
}

/**
 * @NO{S09E03C01I}
 * @ASIL{B}
 * @brief Open callback interface of vpf framework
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
static s32 gdc_video_open(struct vio_video_ctx *vctx)
{
	s32 ret;

	ret = gdc_subdev_open(vctx);

	return ret;
}

/**
 * @NO{S09E03C01}
 * @ASIL{B}
 * @brief Check gdc hw status when timeout;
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
static s32 gdc_video_check_hw_status(struct vio_video_ctx *vctx)
{
	s32 ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	ret = gdc_check_hw_status(vctx);

	return ret;
}

/**
 * Purpose: provide vio_common_ops callback
 * Value: NA
 * Range: hobot_dev_gdc.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct vio_common_ops gdc_vops = {
	.open = gdc_video_open,
	.close = gdc_video_close,
	.video_set_attr = gdc_video_set_attr,
	.video_get_attr = gdc_video_get_attr,
	.video_set_attr_ex = gdc_video_set_attr_ex,
	.video_get_buf_attr = gdc_video_reqbufs,
	.video_start = gdc_video_streamon,
	.video_stop = gdc_video_streamoff,
	.video_get_version = gdc_get_version,
	.video_check_hw_status = gdc_video_check_hw_status,
};

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief GDC rigister char device interface
* @param[in] *gdc: gdc ip device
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
s32 hobot_gdc_device_node_init(struct hobot_gdc_dev *gdc)
{
	s32 ret = 0;
	u32 i;
	char name[32];
	struct vio_node *vnode;

	vnode = gdc->vnode;
	gdc->gtask.no_worker = 1;
	for (i = 0; i < GDC_CTX_MAXIMUM; i++) {
		vnode[i].id = GDC_MODULE;
		vnode[i].hw_id = gdc->hw_id;
		vnode[i].flow_id = INVALID_FLOW_ID;
		vnode[i].ctx_id = i;
		vnode[i].ich_subdev[0] = &gdc->subdev[i][0].vdev;
		vnode[i].active_ich = 1;
		vnode[i].och_subdev[0] = &gdc->subdev[i][1].vdev;
		vnode[i].active_och = 1;
		gdc->subdev[i][0].vdev.vnode = &vnode[i];
		gdc->subdev[i][0].gdc = gdc;
		gdc->subdev[i][1].vdev.vnode = &vnode[i];
		gdc->subdev[i][1].gdc = gdc;
		vnode[i].gtask = &gdc->gtask;
		vnode[i].allow_bind = gdc_allow_bind;
		vnode[i].frame_work = gdc_frame_work;
	}

	gdc->vps_device[0].vps_ops = &gdc_vops;
	gdc->vps_device[0].ip_dev = gdc;
	gdc->vps_device[0].vid = VNODE_ID_SRC;
	gdc->vps_device[0].vnode = vnode;
	gdc->vps_device[0].max_ctx = GDC_CTX_MAXIMUM;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	gdc->vps_device[0].base_reg = (u64)gdc->base_reg;
	gdc_init_vps_osdev(&gdc->vps_device[0], gdc);
#ifdef __QNX__
	gdc->vps_device[0].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, sizeof(name), "gdc%d_src", gdc->hw_id);
	ret = vio_register_device_node(name, &gdc->vps_device[0]);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	gdc->vps_device[1].vps_ops = &gdc_vops;
	gdc->vps_device[1].ip_dev = gdc;
	gdc->vps_device[1].vid = VNODE_ID_CAP;
	gdc->vps_device[1].vnode = vnode;
	gdc->vps_device[1].max_ctx = GDC_CTX_MAXIMUM;
	gdc_init_vps_osdev(&gdc->vps_device[1], gdc);
#ifdef __QNX__
	gdc->vps_device[1].osdev.cdev.pool_attr.hi_water = 6U;
#endif
	(void)snprintf(name, sizeof(name), "gdc%d_cap", gdc->hw_id);
	ret = vio_register_device_node(name, &gdc->vps_device[1]);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err1;

	return ret;
err1:
	vio_unregister_device_node(&gdc->vps_device[0]);
err:
	return ret;
}
