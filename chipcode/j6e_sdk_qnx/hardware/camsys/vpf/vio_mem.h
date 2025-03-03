/**
 * @file: vio_mem.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_MEM_API_H
#define VIO_MEM_API_H

#ifdef HOBOT_MCU_CAMSYS
#include <camsys_common.h>
#endif //HOBOT_MCU_CAMSYS

#ifdef __linux__
#ifdef CONFIG_HOBOT_J5
#include <linux/ion.h>
#else
#ifdef CONFIG_PCIE_HOBOT_EP_DEV_AI
#include "hobot-dev-ai-hbmem.h"
#include "vio_mem_pac.h"
#else
#include <ion.h>
#include <hobot_ion_iommu.h>
#endif //CONFIG_PCIE_HOBOT_EP_AI
#endif //CONFIG_HOBOT_J5
#endif //__linux__

#include "vio_config.h"

#define ISP_RAW_BUFFER 1
#define ISP_OUT_BUFFER 2
#define ISP_STAT_BUFFER 3
#define ISP_RAW_BUFFER_MASK 26
#define ISP_STAT_BUFFER_MASK 27
#define ISP_YUV_BUFFER_MASK 11
#define CIM_DMA_BUFFER_MASK 25u
#define PYM_FB_BUFFER_MASK 6u
#define GDC_FB_BUFFER_MASK 14u
#define GDC_OUT_BUFFER_MASK 12u
#define PYM_DATA_BUFFER_MASK 7u
#define STH_DATA_BUFFER_MASK 28u
#define YNR_DATA_BUFFER_MASK 34u

#define HBN_LAYER_MAXIMUM 6u

#define VIO_ION_MEM_TYPE_MASK 0xFFFu
#define VIO_ION_MEM_TYPE_BIT_SHIFT 16u

#define VIO_BUFFER_MAX_PLANES 4u
#define VIO_META_PLANE 3u

#define BUF_NO_ALLOC 0u
#define BUF_ALLOC_AND_MAP 1u
#define BUF_ONLY_ALLOC 2u

#ifdef ENABLE_QNX_SMMU
#define J6E_CIM0_BASE            0x37430000
#define J6E_CIM1_BASE            0x37630000
#define J6E_CIM4_BASE            0x37C30000
#define J6E_CIM_SIZE			 0x10000

#define J6E_ISP0_BASE			0x37440000
#define J6E_ISP1_BASE			0x37640000
#define J6E_ISP_SIZE			0x20000

#define J6E_PYM0_BASE			0x37470000
#define J6E_PYM1_BASE			0x37670000
#define J6E_PYM2_BASE			0x37C90000
#define J6E_PYM_SIZE			0x10000

#define J6E_YNR_BASE			0x37660000
#define J6E_YNR_SIZE			0x10000

#define J6E_STITCH_BASE			0x37c50000
#define J6E_STITCH_SIZE			0x10000

#define J6E_GDC_BASE			0x37C80000
#define J6E_GDC_SIZE			0x10000

#define J6E_IDU0_BASE			0X37e70000
#define J6E_IDU1_BASE			0X37e80000
#define J6E_IDU_BASE			0x10000
#endif
/**
 * @struct vbuf_attr
 * @brief Define the descriptor of buffer attribute for user setting.
 * @NO{S09E05C01}
 */
struct hbn_buf_alloc_attr {
    s64 flags;
    u32 buffers_num;
	u32 is_contig;
};

/**
 * @struct vbuf_attr
 * @brief Define the descriptor of vio buffer attribute.
 * @NO{S09E05C01}
 */
struct vbuf_attr {
    s32 format;
	u32 planecount;
	u32 width;
	u32 height;
	u32 wstride;
	u32 vstride;
};

/**
 * @struct vbuf_info
 * @brief Define the descriptor of vio buffer information.
 * @NO{S09E05C01}
 */
struct vbuf_info {
	struct vbuf_attr buf_attr;
	s32 share_id[VIO_BUFFER_MAX_PLANES];
	u64 planeSize[VIO_BUFFER_MAX_PLANES];
	u64 paddr[VIO_BUFFER_MAX_PLANES];
	char *addr[VIO_BUFFER_MAX_PLANES];
};

/**
 * @struct vbuf_group_info
 * @brief Define the descriptor of vio buffer group information.
 * @NO{S09E05C01}
 */
struct vbuf_group_info {
	u32 index;
	struct vbuf_info info[HBN_LAYER_MAXIMUM];
	u32 bit_map;
	u32 is_alloc;
	u32 vbuf_type_mask;
	s64 flags;
	u32 is_contig;
	u32 buffers_num;
	u32 metadata_en;
	u32 dev_num;
	u32 mmap;
	u32 reserved[4];
};

/**
 * @struct vio_buffer
 * @brief Define the descriptor of vio buffer.
 * @NO{S09E05C01}
 */
struct vio_buffer {
	u8 ion_alloced;
	u8 ion_cached;
	u8 ion_cachesync;
	u8 ion_mmap;
	u8 ion_iommu_map;
	struct vbuf_group_info vgroup_info;
	u32 iommu_paddr[HBN_LAYER_MAXIMUM][VIO_BUFFER_MAX_PLANES];
	void *metadata;
	void *ion_priv;
};

s32 vio_ion_create(void);
void vio_ion_destroy(void);
s32 vio_ion_alloc(struct vio_buffer *vbuf);
void vio_ion_free(struct vio_buffer *vbuf);
void vio_ion_sync_for_device(const struct vio_buffer *vbuf);
void vio_ion_sync_for_cpu(const struct vio_buffer *vbuf);
s32 vio_iommu_map(void *iommu_dev, struct vio_buffer *vbuf);
void vio_iommu_unmap(void *iommu_dev, struct vio_buffer *vbuf);
s32 vio_handle_ext_buffer(struct vio_buffer *vbuf);
#ifndef CONFIG_PCIE_HOBOT_EP_DEV_AI
struct ion_client *vio_get_ion_client(u32 dev_num);
#endif
#endif
