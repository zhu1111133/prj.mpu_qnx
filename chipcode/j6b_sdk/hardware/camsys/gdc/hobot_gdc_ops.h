/**
 * @file: hobot_gdc_ops.h
 * @
 * @NO{S09E03C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef HOBOT_GDC_J6_OPS_API
#define HOBOT_GDC_J6_OPS_API

#define INTR_GDC_BUSY  ((u32)1 << 0)
#define	INTR_GDC_ERROR ((u32)1 << 1)
#define	INTR_GDC_CONF_ERROR ((u32)1 << 8)
#define	INTR_GDC_USER_ABORT ((u32)1 << 9)
#define	INTR_GDC_AXI_READER_ERROR ((u32)1 << 10)
#define	INTR_GDC_AXI_WRITER_ERROR ((u32)1 << 11)
#define	INTR_GDC_UNALIGNED_ACCESS ((u32)1 << 12)
#define	INTR_GDC_INCOMPATIBLE_CONF ((u32)1 << 13)

#define CONFIG_SIZE_OFFSET 4u
#define YUV_PLANE_0 0u
#define YUV_PLANE_1 1u
#define YUV_PLANE_2 2u
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define Y_BIT_DEPTH_8_VAL  0x00000u
#define Y_BIT_DEPTH_10_VAL 0x10000u
#define Y_BIT_DEPTH_12_VAL 0x20000u
#endif
#define WAIT_TIMEOUT 5u

#define GDC_MIN_WIDTH  96u
#define GDC_MIN_HEIGHT 96u
#define GDC_MAX_WIDTH  3840u
#define GDC_MAX_HEIGHT 2160u

#define GDC_STRIDE_16 16u

s32 gdc_get_version(struct vio_version_info *version);
s32 gdc_subdev_open(struct vio_video_ctx *vctx);
s32 gdc_subdev_close(struct vio_video_ctx *vctx, s32 rst_en);
s32 gdc_check_hw_status(struct vio_video_ctx *vctx);
void gdc_handle_interrupt(struct hobot_gdc_dev *gdc, u32 gdc_status);
void gdc_frame_work(struct vio_node *vnode);
s32 gdc_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type);
s32 gdc_iommu_map(struct gdc_subdev *subdev);

#endif
