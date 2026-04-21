/**
 * @file: hobot_pym_ops.h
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

#ifndef HOBOT_PYM_JPLUS_OPS_API
#define HOBOT_PYM_JPLUS_OPS_API

#define PYM_AUTO_MODE 0u
#define PYM_MANUAL_MODE 1u
#define PYM_OTF_MODE 2u
#define PYM_M2M_MODE 3u
#define PYM_INVAL_MODE 4u

#define PROCESS_LIMIT_COUNT 2u
#define PYM_IRQ_MASK 0x3807u
#define PYM_PRE_INT_MASK 0xffffu
#define PYM_PRE_INT_UV_MASK 0xff00u

#define INVALID_SHADOW_ID 0xffu

#define DS0_INDEX 0u
#define DS5_INDEX 5u

#define TIMEOUT_CNT 10u
#define MSLEEP_TIME 10u
#define MAXIMUM_BLEN 0xfu

#define ROI_STATUS_INDEX 3
#define DS_Y_STATUS 0x3f0000u
#define SIZE_ERR_INDEX 4

#define NV12_PLANE_CNT 2u

#define MAX_CONFIG_NUM  8u

#define PYM_MAX_HEIGHT  4096u
#define PYM_MAX_WIDTH  4096u
#define PYM_MAX_FREQ  1200000000u

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define PYM_HW_TIMEOUT 0x5FD8220u /* 0x5FD8220u / 1320000000 = 75ms*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define PYM_HW_TIMEOUT 0x55D4A80u 	/* pym0 900M  100ms, PYM4 450M 200ms*/
#else
#define PYM_HW_TIMEOUT 0x10000000u /* 200ms */
#endif

#define IN_LINEBUF_WATERMARK 0xCu
#define IN_LINEBUF_WATERMARK_SIGIB_LITE 0x9u
#define PIXEL_NUM_BEFORE_SOL 2u

#define ONLINE_FROM_CIM 1u
#define ONLINE_FROM_ISP 0u

#define OFFLINE_MODE 0u
#define ONLINE_MODE 1u

#define YUV420_MODE 0u
#define YUV422_MODE 1u

#define AUTO_TRIG_MODE 0u
#define MANUAL_TRIG_MODE 1u

#define INTR_PYM_FRAME_START 1u
#define INTR_PYM_FRAME_DONE (1u << 1u)
#define INTR_PYM_FRAME_DROP (1u << 2u)
#define INTR_PYM_DMA_RESET_DONE (1u << 11u)
#define INTR_PYM_SIZE_ERROR (1u << 12u)
#define INTR_PYM_TIMEOUT (1u << 13u)

/**
 * @enum pym_interrupt_map
 * Describe pym water level interrup status
 * @NO{S09E02C01}
 */
enum pym_interrupt_map {
	INTR_PYM_FRAME_PRE0,
	INTR_PYM_FRAME_PRE1,
	INTR_PYM_FRAME_PRE2,
	INTR_PYM_FRAME_PRE3,
	INTR_PYM_FRAME_PRE4,
	INTR_PYM_FRAME_PRE5,
	INTR_PYM_FRAME_PRE6,
	INTR_PYM_FRAME_PRE7,
};

/**
 * @enum pym_status
 * Describe pym work status
 * @NO{S09E02C01}
 */
enum pym_status {
	PYM_OTF_INPUT,
	PYM_DMA_INPUT,
	PYM_HW_CONFIG,
	PYM_HW_RUN,
	PYM_COMMON_CFG,
	PYM_SHADOW_GROUP0,
	PYM_SHADOW_GROUP1,
	PYM_SHADOW_GROUP2,
	PYM_SHADOW_GROUP3,
	PYM_SHADOW_GROUP4,
	PYM_SHADOW_GROUP5,
	PYM_SHADOW_GROUP6,
	PYM_SHADOW_GROUP7,
	PYM_REUSE_SHADOW0,
	PYM_ONLINE_CIM,
	PYM_ONLINE_ISP,
	PYM_CRC_CHECK,
	PYM_NO_CRC_CHECK,
};

s32 pym_get_version(struct vio_version_info *version);
s32 pym_subdev_init(struct vio_video_ctx *vctx, pym_cfg_t *pym_cfg);
s32 pym_subdev_start(struct vio_subdev *vdev);
s32 pym_subdev_stop(struct vio_subdev *vdev);
s32 pym_open(struct vio_video_ctx *vctx, s32 rst_en);
s32 pym_close(struct vio_video_ctx *vctx, s32 rst_en);
void pym_handle_interrupt(struct j6_pym_dev *pym, u32 status);
void pym_handle_pre_interrupt(struct j6_pym_dev *pym, u32 status);
void pym_force_drop(u32 hw_id);
void pym_set_recovery(struct vio_node *vnode);
s32 pym_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type);
void pym_frame_work(struct vio_node *vnode);
s32 pym_subdev_reqbufs(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr);
#endif
