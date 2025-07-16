/*
 * hobot-drivers/camsys/idu/hobot_idu_vnode_dev.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <osal.h>
#include <vio_config.h>
#include <hobot_vpf_manager.h>
#include "vio_framemgr.h"
#include "vio_node_api.h"
#include <idu_cfg.h>

#include <hb_idu_common.h>
#include <hb_idu_hw.h>
#include <hb_mipi_dsi_host.h>

#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_debug.h"

#define MODULE_NAME "IDU_VNODE"
#define DRV_VERSION "1.0.0"

static int32_t hbmem_format_to_planecnt(uint32_t format)
{
	int32_t plane_num = 0;

	// RGB format
	switch (format) {
		case (int32_t)MEM_PIX_FMT_RGB565:
		case (int32_t)MEM_PIX_FMT_RGB24:
		case (int32_t)MEM_PIX_FMT_ARGB:
		case (int32_t)MEM_PIX_FMT_RGBA:
		case (int32_t)MEM_PIX_FMT_RAW8:
		case (int32_t)MEM_PIX_FMT_UYVY422:
		case (int32_t)MEM_PIX_FMT_VYUY422:
		case (int32_t)MEM_PIX_FMT_YUYV422:
		case (int32_t)MEM_PIX_FMT_YVYU422:
			plane_num = 1;
			break;
		case (int32_t)MEM_PIX_FMT_NV16:
		case (int32_t)MEM_PIX_FMT_NV61:
		case (int32_t)MEM_PIX_FMT_NV12:
		case (int32_t)MEM_PIX_FMT_NV21:
			plane_num = 2;
			break;
		case (int32_t)MEM_PIX_FMT_YUV422P:
		case (int32_t)MEM_PIX_FMT_YUV420P:
			plane_num = 3;
			break;
		default:
			plane_num = -EINVAL;
			break;
	}

	return plane_num;
}

static int32_t hbmem_format_to_bpp(uint32_t format)
{
	int32_t bpp = 0;

	// RGB format
	switch (format) {
		case (int32_t)MEM_PIX_FMT_RGB565:
		case (int32_t)MEM_PIX_FMT_UYVY422:
		case (int32_t)MEM_PIX_FMT_VYUY422:
		case (int32_t)MEM_PIX_FMT_YUYV422:
		case (int32_t)MEM_PIX_FMT_YVYU422:
		case (int32_t)MEM_PIX_FMT_NV16:
		case (int32_t)MEM_PIX_FMT_NV61:
		case (int32_t)MEM_PIX_FMT_YUV422P:
			bpp = 16;
			break;
		case (int32_t)MEM_PIX_FMT_RGB24:
			bpp = 24;
			break;
		case (int32_t)MEM_PIX_FMT_ARGB:
		case (int32_t)MEM_PIX_FMT_RGBA:
			bpp = 32;
			break;
		case (int32_t)MEM_PIX_FMT_RAW8:
			bpp = 8;
			break;
		case (int32_t)MEM_PIX_FMT_NV12:
		case (int32_t)MEM_PIX_FMT_NV21:
		case (int32_t)MEM_PIX_FMT_YUV420P:
			bpp = 12;
			break;
		default:
			bpp = -EINVAL;
			break;
	}

	return bpp;
}

/**
 * @NO{S12E01C11}
 * @brief idu isr handle interface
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
void idu_vnode_isr_inter(int this_irq, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)data;
	uint32_t	      irq_status = 0;
	struct vio_framemgr *framemgr;
	struct vio_subdev *mipi_vdev = NULL;
	struct vio_frame *frame;
	uint64_t flags;
	uint32_t i;

	if (!IS_ERR_OR_NULL((void *)idu->hw)) {
		// read and clear interrupt
		irq_status = dc_hw_get_irq_status(idu->port);
		if (irq_status == 0u) {
			vio_send_irq_missmatch_error(DPU_MODULE, idu->port);
		}
		dc_hw_clear_irq_status(idu->port, irq_status);
#ifdef CONFIG_HOBOT_CHIP_J6X
		if (irq_status & BIT(IDU_ST_CBUF_FRAME_END)) {
			if (idu->hw->capture.base.enable) {
				vio_set_hw_free(&idu->vnode);
				vio_frame_done(&idu->subnode.idu_ochn_sdev[OCHN_WRITEBACK].vdev);
				idu->subnode.cap_end = 1;
				osal_wake_up(&idu->subnode.cap_done);
			}
		}

		if (irq_status & BIT(IDU_ST_CBUF_FIFOFULL)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			IDU_VNODE_ERR("[S%d][P%d]Capture fifo overflow - %d\n", idu->vnode.flow_id, idu->port, irq_status);
		}

#endif
		if (irq_status & BIT(IDU_ST_FRAME_END)) {
			for (i = 0; i < (uint32_t)IDU_ICH_MAX; i++) {
				framemgr = &idu->vnode.ich_subdev[i]->framemgr;
				if (idu->vnode.ich_subdev[i]->prev == NULL &&
					framemgr->queued_count[FS_PROCESS] != 0U) {
						vio_frame_done(idu->vnode.ich_subdev[i]);
						vio_e_barrier_irqs(framemgr, flags);
						frame = peek_frame(framemgr, FS_COMPLETE);
						if (frame != NULL)
							trans_frame(framemgr, frame, FS_USED);
						vio_x_barrier_irqr(framemgr, flags);
				}
			}
			idu->subnode.frame_end = 1;
			osal_wake_up(&idu->subnode.done);
			//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
			if (idu->csi_priv != NULL && idu->dsi_priv != NULL) {
				if (BIT(MIPI_CSI_DEV_START) == idu->csi_priv->status) {
					mipi_vdev = &idu->subnode.idu_ochn_sdev[OCHN_MIPI_CSI_DEV].vdev;
				} else if (BIT(MIPI_DSI_HOST_START) == idu->dsi_priv->status) {
					mipi_vdev = &idu->subnode.idu_ochn_sdev[OCHN_MIPI_DSI].vdev;
				}

				if (mipi_vdev != NULL) {
					vio_fps_calculate(&mipi_vdev->fdebug, &mipi_vdev->vnode->frameid);
				}
			}

		}

		if (irq_status & BIT(IDU_ST_VSYNC)) {
			idu->subnode.frame_end = 0;
			idu_handle_vsync(&idu->subnode.vsync);
			if (idu->hw->fusa_ops.output_status_report != NULL) {
				idu->hw->fusa_ops.output_status_report(idu->port);
			}
		}

#ifdef CONFIG_HOBOT_CHIP_J6X
		if (irq_status & (BIT(IDU_ST_RD1_EMPTY) | BIT(IDU_ST_RD2_EMPTY)
				 | BIT(IDU_ST_RD3_EMPTY) | BIT(IDU_ST_RD4_EMPTY)
				 | BIT(IDU_ST_RD5_EMPTY) | BIT(IDU_ST_RD6_EMPTY))) {

#elif CONFIG_HOBOT_CHIP_J5
		if (irq_status & (BIT(IDU_ST_RD1_EMPTY) | BIT(IDU_ST_RD2_EMPTY)
				 | BIT(IDU_ST_RD3_EMPTY) | BIT(IDU_ST_RD4_EMPTY))) {
#endif
			IDU_VNODE_ERR("[S%d][P%d]Layer buffer underflow - %d\n", idu->vnode.flow_id, idu->port, irq_status);
		}

	}

	return ;
}

/**
 * @NO{S12E01C11}
 * @ASIL{B}
 * @brief open callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t idu_vpf_open(struct vio_video_ctx *vctx)
{
	int32_t ret;

	ret = idu_open(vctx, idu_get_rst_en_os());

	return ret;
}

/**
 * @NO{S12E01C11}
 * @ASIL{B}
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
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t idu_vpf_close(struct vio_video_ctx *vctx)
{
	int32_t ret;

	ret = idu_close(vctx, idu_get_rst_en_os());

	return ret;
}

/**
 * @NO{S12E01C11}
 * @ASIL{B}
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
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_get_buf_attr(struct vio_video_ctx	  *vctx,
				struct vbuf_group_info *group_attr)
{
	int32_t		    ret = 0;
	struct idu_subdev  *subdev;
	struct idu_subnode *subnode;
	struct vio_subdev  *vdev;
	struct hobot_idu_dev *idu;
	int32_t format = 0;

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	vdev = vctx->vdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	idu = subnode->idu;

	if (vctx->id < VNODE_ID_SRC + (uint32_t)IDU_ICHN_NUM) {
		group_attr->info[0].buf_attr.width = idu->hw->plane[vdev->id].chan_base.img_width;
		group_attr->info[0].buf_attr.height = idu->hw->plane[vdev->id].chan_base.img_height;
		group_attr->bit_map = 1;
		if (vctx->id == (uint32_t)IDU_ICHN3 || vctx->id == (uint32_t)IDU_ICHN4) {
			format = idu_rgbformat_to_hbmem(idu->hw->plane[vdev->id].chan_base.format);
		} else {
			format = idu_yuvformat_to_hbmem(idu->hw->plane[vdev->id].chan_base.format);
		}
		group_attr->info[0].buf_attr.format = format;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		group_attr->info[0].buf_attr.planecount = (uint32_t)hbmem_format_to_planecnt(format);
		if (group_attr->info[0].buf_attr.planecount == 1U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			group_attr->info[0].buf_attr.wstride =
				(uint32_t)hbmem_format_to_bpp(group_attr->info[0].buf_attr.format) * group_attr->info[0].buf_attr.width / 8U;
		} else {
			group_attr->info[0].buf_attr.wstride = group_attr->info[0].buf_attr.width;
		}
		group_attr->info[0].buf_attr.vstride = group_attr->info[0].buf_attr.height;
		group_attr->is_alloc = 0;
	}  else if (vctx->id == VNODE_ID_CAP + (uint32_t)OCHN_WRITEBACK) {
		group_attr->info[0].buf_attr.format = idu_capture_to_hbmem(idu->hw->capture.base.format);
		group_attr->info[0].buf_attr.width = idu->hw->display.h_active;
		group_attr->info[0].buf_attr.height = idu->hw->display.v_active;
		group_attr->info[0].buf_attr.vstride = group_attr->info[0].buf_attr.height;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		group_attr->info[0].buf_attr.planecount = (uint32_t)hbmem_format_to_planecnt((uint32_t)group_attr->info[0].buf_attr.format);
		if (group_attr->info[0].buf_attr.planecount == 1U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			group_attr->info[0].buf_attr.wstride =
				(uint32_t)hbmem_format_to_bpp(group_attr->info[0].buf_attr.format) * group_attr->info[0].buf_attr.width / 8U;
		} else {
			group_attr->info[0].buf_attr.wstride = group_attr->info[0].buf_attr.width;
		}
		group_attr->bit_map = 1;
		group_attr->is_alloc = 0;
	} else {
		IDU_VNODE_DBG("[S%d][P%d][V%d]\n", idu->vnode.flow_id, idu->port, vctx->id);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_VNODE_DBG("[S%d][P%d][V%d]: format %d plane_cnt %d\n",
		 idu->vnode.flow_id, idu->port, vctx->id,
		 group_attr->info[0].buf_attr.format,
		 group_attr->info[0].buf_attr.planecount);

	return ret;
}

static int32_t idu_vpf_wait_vsync_ioctl(struct hobot_idu_dev *idu, unsigned long arg)
{
	uint64_t req_seq;
	int32_t ret;
#ifdef __linux__
	ulong copy_ret;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&req_seq, (void __user *)arg, sizeof(req_seq));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d]failed to copy from user, ret = %ld\n", idu->vnode.flow_id, idu->port, copy_ret);
		return -EFAULT;
	}
#else
	req_seq = 1;
#endif

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_VNODE_DBG("[S%d][P%d]Request %lld vsync\n", idu->vnode.flow_id, idu->port, req_seq);
	ret = idu_wait_vsync(&idu->subnode.vsync, req_seq);
	if (ret != 0) {
		IDU_VNODE_INFO("[S%d][P%d] wait %lld vsync signal has some issue, ret = %d\n",
					idu->vnode.flow_id, idu->port, req_seq, ret);
		return -EFAULT;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_vpf_get_done_flag_ioctl(struct hobot_idu_dev *idu , unsigned long arg)
{
	ulong copy_ret;

	if (!osal_test_bit((uint32_t)VIO_NODE_START, &idu->vnode.state)) {
		vio_err("%s: idu is not start\n", __func__);
		return -EFAULT;
	}
	if (osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode)) {
		if (idu->subnode.frame_end == 1) {
			copy_ret = osal_copy_to_app((void __user *)arg, &idu->subnode.frame_end, sizeof(uint32_t));
			if (copy_ret != 0u) {
				vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
				return -EFAULT;
			}

			return copy_ret;
		}
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason 10_4_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_wait_event_interruptible_timeout(idu->subnode.done, idu->subnode.frame_end, IDU_VNODE_WAIT_FE_TIME);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, &idu->subnode.frame_end, sizeof(uint32_t));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
		return -EFAULT;
	}

	return (int32_t)copy_ret;
}

static int32_t idu_vpf_get_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
	int32_t ret = 0;
	ulong copy_ret;
	uint32_t wb_crc = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;
	switch (cmd) {
		case (int32_t)IDU_EXT_GET_WAIT_VSYNC:
			ret = idu_vpf_wait_vsync_ioctl(idu, arg);
			if (ret)
				return ret;
			break;
		case (int32_t)IDU_EXT_GET_DONE_FLAG:
			ret = idu_vpf_get_done_flag_ioctl(idu, arg);
			if (ret)
				return ret;
			break;
		case (int32_t)IDU_EXT_GET_CAPTURE_CRC:
			ret = dc_hw_get_capture_crc(idu->hw, &wb_crc);
			if (ret)
				return -EFAULT;
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			copy_ret = osal_copy_to_app((void __user *)arg, (void *)&wb_crc, sizeof(uint32_t));
			if (copy_ret != 0u) {
				vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
				return -EFAULT;
			}
			break;
		default:
			vio_err("Unkown command\n");
	}

	return ret;
}

static int32_t idu_vpf_set_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	switch (cmd) {
		case (int32_t)IDU_EXT_SET_ONESHOT_TRIG:
			if (osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode)) {
				idu->subnode.frame_end = 0;
				ret = dc_hw_trigger_oneshot(idu->hw);
			} else {
				vio_err("[P%d] Current is not oneshot mode\n", idu->port);
				ret = -EINVAL;
			}
			break;
		case (int32_t)IDU_EXT_SET_OUTPUT_CFG:
			ret = idu_set_attr_output(vctx, arg);
			break;
		case (int32_t)IDU_EXT_SET_TIMING_CFG:
			ret = idu_set_attr_timing(vctx, arg);
			break;
		case (int32_t)IDU_EXT_SET_GAMMA_CFG:
			ret = idu_set_attr_gamma(vctx, arg);
			break;
		case (int32_t)IDU_EXT_SET_OUTPUT_DYNAMIC_CFG:
			ret = idu_set_attr_output_dynamic(vctx, arg);
			break;
		default:
			vio_err("Unkown command: %x\n", cmd);
			ret = -EINVAL;
			break;
	}

	return ret;
}

static int32_t idu_vpf_err_callback(struct vio_video_ctx *vctx, void *error_info)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	IDU_VNODE_DBG("VPF err callback\n");

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct vio_version_info g_idu_vnode_version = {
	.major = 1,
	.minor = 0
};

static int32_t idu_vnode_get_version(struct vio_version_info * version)
{
	memcpy(version, &g_idu_vnode_version, sizeof(struct vio_version_info));

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct vio_common_ops idu_vops = {
	.open = idu_vpf_open,
	.close = idu_vpf_close,
	.video_set_attr = idu_set_init_attr,
	.video_get_buf_attr = idu_get_buf_attr,
	.video_set_attr_ex = idu_set_attr_ex,
	.video_get_attr_ex = idu_get_attr_ex,
	.video_set_ichn_attr = idu_set_ichn_attr,
	.video_set_ichn_attr_ex = idu_set_ichn_attr_ex,
	.video_set_ochn_attr = idu_set_ochn_attr,
	.video_set_ochn_attr_ex = idu_set_ochn_attr_ex,
	.video_start = idu_vpf_streamon,
	.video_stop = idu_vpf_streamoff,
	.video_g_ctrl = idu_vpf_get_ctrl,
	.video_s_ctrl = idu_vpf_set_ctrl,
	.video_get_version = idu_vnode_get_version,
	.video_error_callback = idu_vpf_err_callback,
};

/**
 * @NO{S12E01C11}
 * @brief idu rigister char device interface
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
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t idu_device_node_init(struct hobot_idu_dev *idu)
{
	int32_t		 ret = 0;
	uint32_t	 j, k ,i;
	char		 name[32];
	struct vio_node *vnode;

	vnode = &idu->vnode;
	vnode->id = DPU_MODULE;
	vnode->hw_id = (uint32_t)idu->port;
	vnode->flow_id = INVALID_FLOW_ID;
	for (j = 0; j < (uint32_t)IDU_ICHN_NUM; j++) {
		vnode->ich_subdev[j] =
			&idu->subnode.idu_ichn_sdev[j].vdev;
		vnode->ich_subdev[j]->id = j; //channal id
		vnode->ich_subdev[j]->vdev_work = idu_channel_frame_handle;
		vnode->active_ich |= (uint32_t)1U << j;
		idu->subnode.idu_ichn_sdev[j].subnode =
			&idu->subnode;
		idu->subnode.idu_ichn_sdev[j].vnode = vnode;
		idu->subnode.idu_ichn_sdev[j].vdev.vnode = vnode;
	}

	for (k = 0; k < (uint32_t)OCHN_NUM; k++) {
		vnode->och_subdev[k] =
			&idu->subnode.idu_ochn_sdev[k].vdev;
		vnode->och_subdev[k]->id = k + VNODE_ID_CAP;
		vnode->active_och |= (uint32_t)1U << k;
		idu->subnode.idu_ochn_sdev[k].subnode =
			&idu->subnode;
		idu->subnode.idu_ochn_sdev[k].vnode = vnode;
		idu->subnode.idu_ochn_sdev[k].vdev.vnode = vnode;
	}

	vnode->gtask = &idu->gtask;
	vnode->gtask->no_worker = 1;
	vnode->frame_work = idu_frame_work;
	vnode->allow_bind = idu_allow_bind;
	idu->subnode.flow_id = 0;
	idu->subnode.idu = idu;

	for (j = 0; j < (uint32_t)IDU_ICHN_NUM; j++) {
		idu->vps_device[j].vps_ops = &idu_vops;
		idu->vps_device[j].ip_dev = idu;
		idu->vps_device[j].vid = VNODE_ID_SRC + j;
		idu->vps_device[j].vnode = vnode;
		idu->vps_device[j].max_ctx = MAX_IDU_PROCESS_PIPELINE;
		idu_init_vps_osdev_os(&idu->vps_device[j], idu);
#ifdef __QNX__
		idu->vps_device[j].osdev.cdev.pool_attr.hi_water = 1U;
#endif
		sprintf(name, "idu%d_ich%d", idu->port, j);
		ret = vio_register_device_node(name, &idu->vps_device[j]);
		if (ret != 0) {
			IDU_VNODE_ERR("[P%d]failed to register ichn%d\n", idu->port, j);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_unregister_ichn;
		}

	}

	for (k = 0; k < (uint32_t)OCHN_NUM; k++) {
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].vps_ops = &idu_vops;
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].ip_dev = idu;
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].vid = VNODE_ID_CAP + k;
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].vnode = vnode;
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].max_ctx =
			MAX_IDU_PROCESS_PIPELINE;
		idu_init_vps_osdev_os(&idu->vps_device[(uint32_t)IDU_ICHN_NUM + k], idu);
#ifdef __QNX__
		idu->vps_device[(uint32_t)IDU_ICHN_NUM + k].osdev.cdev.pool_attr.hi_water = 1U;
#endif
		sprintf(name, "idu%d_och%d", idu->port, k);
		ret = vio_register_device_node(name,
					 &idu->vps_device[(uint32_t)IDU_ICHN_NUM + k]);
		if (ret != 0) {
			IDU_VNODE_ERR("[P%d]failed to register ochn%d\n", idu->port, j);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_unregister_ochn;
		}
	}

	IDU_VNODE_INFO("[S%d][P%d]ichn_active 0x%x, ochn_active 0x%x\n", idu->vnode.flow_id, idu->port,
				 vnode[0].active_ich, vnode[0].active_och);

	return ret;

err_unregister_ochn:
	for (i = 0; i < k; i++) {
		vio_unregister_device_node(&idu->vps_device[(uint32_t)IDU_ICHN_NUM + i]);
	}

err_unregister_ichn:
	for (i = 0; i < j; i++) {
		vio_unregister_device_node(&idu->vps_device[i]);
	}

	return -EFAULT;
}


/**
 * @NO{S12E01C11}
 * @brief idu platform driver probe interface
 *
 * @param[in] pdata: transparent pointer for platform device struct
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
int32_t hobot_idu_probe_inter(void *pdata)
{
	int32_t		ret;
	struct hobot_idu_dev *idu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	idu = osal_kzalloc(sizeof(struct hobot_idu_dev), OSAL_KMALLOC_KERNEL);
	if (idu == NULL) {
		IDU_VNODE_ERR("alloc idu is NULL");
		ret = -ENOMEM;

		return ret;
	}

	ret = idu_irq_init_os(idu, pdata);
	if (ret < 0)
		return ret;

	idu_dev_init_os(idu, pdata);

	ret = idu_device_node_init(idu);
	if (ret < 0) {
		IDU_VNODE_ERR("[P%d]idu device node init is fail(%d)", idu->port, ret);
		ret = -EBUSY;
		return ret;
	}
	idu->subnode.frame_end = 0;
	osal_waitqueue_init(&idu->subnode.done);
	idu->subnode.cap_end = 0;
	osal_waitqueue_init(&idu->subnode.cap_done);
	osal_mutex_init(&idu->mlock);
	idu_vsync_init(&idu->subnode.vsync);

	ret = idu_debug_init_os(idu, pdata);
	return ret;
}


