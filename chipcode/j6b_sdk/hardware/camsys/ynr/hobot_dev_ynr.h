/**
 * @file: hobot_ynr_dev.h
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

#ifndef HOBOT_DEV_YNR_H
#define HOBOT_DEV_YNR_H

#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#endif
#include "vio_node_api.h"
#include "hobot_ynr_hw_reg.h"


#undef IP_NAME
/**
 * The maximum number of device nodes that stitch can register
 */
#define IP_NAME "YNR print mark"
/**
 * io control magic namber
 */
#define YNR_IOC_MAGIC 'v'
/**
 * Get parameter command
 */
#define YNR_GET_PARAME _IOR(YNR_IOC_MAGIC, 1u, struct hobot_ynr_channel_config_data)
/**
 * Set parameter command
 */
#define YNR_SET_PARAME _IOW(YNR_IOC_MAGIC, 2u, struct hobot_ynr_channel_config_data)


#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define YNR_FRAME_CRC_ENABLE_CNT 8
#else
#define YNR_FRAME_CRC_ENABLE_CNT 1
#endif


#ifndef __FILENAME__
#define __FILENAME__ (__builtin_strrchr(__FILE__, '/')[1])
#endif

// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define ynr_err(fmt, ...)	(void)osal_pr_err("[E|YNR|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define ynr_warn(fmt, ...)	(void)osal_pr_warn("[W|YNR|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define ynr_info(fmt, ...)	(void)osal_pr_info("[I|YNR|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
// coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define ynr_dbg(fmt, ...)	osal_pr_debug("[D|YNR|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)

/**
 * Device driver name
 */
#define MODULE_NAME "J6 YNR"
/**
 * Device driver name string
 */
#define YNR_NAME "hobot-ynr"
/**
 * Timeout count
 */
#define YNR_MAX_HW_ID 4u
#define TIMEOUT_CNT 10
/**
 * Msleep time
 */
#define MSLEEP_TIME 5u
/**
 * YNR invlid data
 */
#define YNR_INVLID_DATA 0xFFFFFFFFu
/**
 * Timeout check default time
 */
#define YNR_HW_DEFAULT_TIMEOUT 0xE4E1C00  //200ms
/**
 * The default blank value
 */
#define YNR_HW_DEFAULT_BLANK 32u
/**
 * The default effective number of dropped frames
 */
#define YNR_REF_FRAME_DEVIATION_DEFAULT 3
/**
 * Shadow register invalid value
 */
#define YNR_SHADOW_INVALID_VALUE 0xff;
/**
 * Number of slots in the ISP
 */
#define MAX_ISP_SLOT_MUN 12u
/**
 * ynr Number of shadow register sets
 */
#define MAX_YNR_SHD_IDX 8u
/**
 * Maximum number of channels supported by ynr software
 */
#define YNR_MAX_STREAM 12u

/**
 * @enum ynr_input_mode
 * Input mode of ynr.
 * @NO{S09E01C01}
 */
enum ynr_input_mode {
	YNR_MODE_TDMF, /**< Input from ISP TDMF */
	YNR_MODE_MANUAL, /**< Input from ISP manual */
	YNR_MODE_PASSTHR, /**< Input from ISP TDMF */
	YNR_MODE_OFFLINE, /**< Input from DDR */
	INVALD_YNR_MODE,
};

/**
 * @struct ynr_base_config
 * @brief Basic configuration of ynr.
 * @NO{S09E01C01}
 */
struct ynr_base_config {
	/**< Working Mode of YNR.
	 * range:[0, ); default: 0
	 */
	u32 work_mode;
	/**< Horizontal Blanking Interval.
	 * range:[0, ); default: 0
	 */
	u32 hbnk_min;
	/**< Vertical Blanking Interval.
	 * range:[0, ); default: 0
	 */
	u32 vbnk_min;
	/**< Timeout check enable status.
	 * range:[0, 1]; default: 0
	 */
	u32 hw_time_out_en;
	/**< Timeout time.
	 * range:[0, ); default: 0
	 */
	u32 hw_time_out;
};

/**
 * @struct nr2d_config
 * @brief 2D Noise Reduction Configuration.
 * @NO{S09E01C01}
 */
struct nr2d_config {
	union {
		u32 data;
		struct {
			u32 enable:1;
		}bites;
	}en_ctrl;
	u32 lut_ctrl[36];
	union {
		u32 data;
		struct {
			u32 y_match_dist_thd:8;
			u32 uv_match_dist_thd:8;
		}bites;
	}dist_thd;
};

/**
 * @struct nr3d_config
 * @brief 3D Noise Reduction Configuration.
 * @NO{S09E01C01}
 */
struct nr3d_config {
	union {
		u32 data;
		struct {
			u32 enable:1;
			u32 pix_blk_en:1;
			u32 blk_uvd_en:1;
			u32 force_en:1;
			u32 debug_en:1;
			u32 debug_mode:3;
			u32 pix_out_dma_byps:1;
			u32 first_frame:1;
		}bites;
	}en_ctrl;
	union {
		u32 data;
		struct {
			u32 md_mode:2;
			u32 reserved1:6;
			u32 md_pix_strength:5;
			u32 reserved2:3;
			u32 md_blk_strength:7;
		}bites;
	}md_ctrl;
	union {
		u32 data;
		struct {
			u32 mr_thd_l:8;
			u32 mr_thd_h:8;
			u32 mr_blend_wgt:8;
		}bites;
	}mr_ctrl;
	u32 lut_ctrl[5];
};

/**
 * @struct ynr_shadow_cfg
 * @brief Save the value of the ynr shadow register set.
 * @NO{S09E01C01}
 */
struct ynr_shadow_cfg {
	/**< Reserved space.
	 * range:[0, ); default: 0
	 */
	u32 size_reserved;
	/**< 2D Noise Reduction Configuration.
	 * range:[0, ); default: 0
	 */
	struct nr2d_config nr2d_cfg;
	/**< 3D Noise Reduction Configuration.
	 * range:[0, ); default: 0
	 */
	struct nr3d_config nr3d_cfg;
};

/**
 * @struct ynr_shadow_cfg
 * @brief Save the value of the ynr shadow register set.
 * @NO{S09E01C01}
 */
struct ynr_init_attr {
	/**< work mode.
	 * range:[0, ); default: 0
	 */
	u32 work_mode;
	/**< slot id.
	 * range:[0, ); default: 0
	 */
	u32 slot_id;
	/**< image width.
	 * range:[0, ); default: 0
	 */
	u32 width;
	/**< image height.
	 * range:[0, ); default: 0
	 */
	u32 height;
	/**< static switch.
	 * range:[0, ); default: 0
	 */
	u32 nr_static_switch;
	/**< stride.
	 * range:[0, ); default: 0
	 */
	u32 in_stride[2];	//just for hbn y\uv
	/**< 2d enable.
	 * range:[0, ); default: 0
	 */
	u32 nr2d_en;		//主动设置bypass 覆盖tunning的开2d 3d操作
	/**< 3d enable.
	 * range:[0, ); default: 0
	 */
	u32 nr3d_en;
	/**< dma output.
	 * range:[0, ); default: 0
	 */
	u32 dma_output_en;
	/**< debug enable.
	 * range:[0, ); default: 0
	 */
	u32 debug_en;
};

/**
 * @struct ynr_config
 * @brief Ynr configuration.
 * @NO{S09E01C01}
 */
struct ynr_config {
	/**< Initializing Properties.
	 * range:[0, ); default: 0
	 */
	struct ynr_init_attr attr;
	/**< Shadow register configuration.
	 * range:[0, ); default: 0
	 */
	struct ynr_shadow_cfg shd_cfg;
};

/**
 * @enum ynr_status
 * YNR working status collection.
 * @NO{S09E01C01}
 */
enum ynr_status {
	YNR_SHADOW_GROUP0,
	YNR_SHADOW_GROUP1,
	YNR_SHADOW_GROUP2,
	YNR_SHADOW_GROUP3,
	YNR_SHADOW_GROUP4,
	YNR_SHADOW_GROUP5,
	YNR_SHADOW_GROUP6,
	YNR_SHADOW_GROUP7,
	YNR_REUSE_SHADOW0,
	YNR_HW_PASSTHRU_RUN,
	YNR_NR3D_EN,
	YNR_IRQ_STATUS_START,
	YNR_IRQ_STATUS_END,
};

/**
 * @struct hobot_ynr_subdev
 * @brief YNR sub-device definition.
 * @NO{S09E01C01}
 */
struct hobot_ynr_subdev {
	/**< Shadow register index.
	 * range:[0, ); default: 0
	 */
	u32 shd_idx;	//所关联的硬件寄存器组
	/**< Context ID.
	 * range:[0, ); default: 0
	 */
	u32 ctx_id;
	/**< Number of dropped frames.
	 * range:[0, ); default: 0
	 */
	u32 lost_ref_cnt;
	/**< Reference Frame.
	 * range:[0, ); default: 0
	 */
	u32 ref_deviation_num;
	/**< First frame marker.
	 * range:[0, ); default: 0
	 */
	u32 is_first_frame;
	/**< done interrupt mask.
	 * range:[0, ); default: 0
	 */
	u32 done_mask;
	/**< frame id.
	 * range:[0, ); default: 0
	 */
	u32 prev_frame_id;
	/**< Current 3D noise reduction enabled.
	 * range:[0, ); default: 0
	 */
	u32 cur_nr3d_en;
	/**< Next 3D noise reduction enabled.
	 * range:[0, ); default: 0
	 */
	u32 next_nr3d_en;
	/**< Shadow register update.
	 * range:[0, ); default: 0
	 */
	osal_atomic_t shd_updated;
	/**< ynr device.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_dev *ynr;
	/**< remote device.
	 * range:[0, ); default: //
	 */
	struct vio_subdev *remote_vdev;
	/**< ynr config.
	 * range:N/A; default: N/A
	 */
	struct ynr_config *ynr_cfg;
	/**< video device.
	 * range:N/A; default: N/A
	 */
	struct vio_subdev vdev;
	/**< spin slock.
	 * range:N/A; default: N/A
	 */
	osal_spinlock_t slock;
};

/**
 * @struct hobot_ynr_stl
 * @brief YNR sub-device definition.
 * @NO{S09E01C01}
 */
struct hobot_ynr_stl {
	u32 hw_id;
	/**< ynr device.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_dev *ynr;
	/**< base register.
	 * range:N/A; default: N/A
	 */
	void __iomem *base_reg;
	/**< enable count.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t enable_cnt;
	/**< fusa error.
	 * range:N/A; default: N/A
	 */
	u32 fusa_err;
	/**< ynr fusa enable.
	 * range:N/A; default: N/A
	 */
	void (*hobot_ynr_fusa_enable)(struct hobot_ynr_stl *stl, uint32_t enable);
	/**< ynr cdc enable.
	 * range:N/A; default: N/A
	 */
	void (*hobot_ynr_cdc_enable)(struct hobot_ynr_stl *stl, uint32_t enable);
	/**< time out enable.
	 * range:N/A; default: N/A
	 */
	void (*hobot_ynr_time_out_enable)(struct hobot_ynr_stl *stl, uint32_t enable);
	/**< frame crc enable.
	 * range:N/A; default: N/A
	 */
	void (*hobot_ynr_framecrc_enable)(struct hobot_ynr_stl *stl, uint32_t enable);
	void (*hobot_ynr_clk_enable)(struct hobot_ynr_stl *stl, uint32_t enable);
	struct vio_stl vstl;
};

/**
 * @struct hobot_ynr_stl
 * @brief YNR sub-device definition.
 * @NO{S09E01C01}
 */
struct hobot_ynr_dev {
	/**< stl object.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_stl *stl;
	/**< platfrom device.
	 * range:N/A; default: N/A
	 */
	struct platform_device *pdev;
	/**< base register.
	 * range:N/A; default: N/A
	 */
	void __iomem *base_reg;
	/**< Start Register.
	 * range:N/A; default: N/A
	 */
	resource_size_t regs_start;
	/**< End Register.
	 * range:N/A; default: N/A
	 */
	resource_size_t regs_end;
	/**< irq interrupt number.
	 * range:N/A; default: N/A
	 */
	s32 irq;
	/**< Hardware ID.
	 * range:N/A; default: N/A
	 */
	u32 hw_id;
	/**< Hardware ID.
	 * range:N/A; default: N/A
	 */
	u32 irq_status;
	/**< state.
	 * range:N/A; default: N/A
	 */
	u64 state;
	/**< spin lock.
	 * range:N/A; default: N/A
	 */
	osal_spinlock_t slock;
	/**< Shared spin lock.
	 * range:N/A; default: N/A
	 */
	osal_spinlock_t shared_slock;
	/**< Mute.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock;
	/**< mlock map.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock_map;
	/**< Context ID.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t ctx_id;
	/**< Number of open.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t open_cnt;
	/**< Number of open.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t nr3d_en_cnt;
	/**< Ynr task.
	 * range:N/A; default: N/A
	 */
	struct vio_group_task gtask;
	/**< vps device.
	 * range:N/A; default: N/A
	 */
	struct vpf_device vps_device[3];
	/**< Basic configuration of ynr.
	 * range:N/A; default: N/A
	 */
	struct ynr_base_config base_cfg;
	/**< Input sub-device.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_subdev src_subdev[YNR_MAX_STREAM];
	/**< Output sub-device.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_subdev dst_subdev[YNR_MAX_STREAM];
	/**< Reference frame subdevice.
	 * range:N/A; default: N/A
	 */
	struct hobot_ynr_subdev ref_subdev[YNR_MAX_STREAM];
	/**< vio device node.
	 * range:N/A; default: N/A
	 */
	struct vio_node vnode[YNR_MAX_STREAM];
	/**< Configuration of each channel of ynr.
	 * range:N/A; default: N/A
	 */
	struct ynr_config ynr_cfg[YNR_MAX_STREAM];
	/**< Backup context id.
	 * range:N/A; default: N/A
	 */
	u8 ctx_id_map[YNR_MAX_STREAM];
};


struct hobot_ynr_dev* get_ynr_private_dev(u32 hw_id);
int32_t hobot_ynr_video_s_ctrl(struct vio_video_ctx *vctx, uint32_t cmd, unsigned long arg);
uint32_t ynr_get_status(uint32_t flow_id, uint32_t slave_mode);
int32_t ynr_set_device_noise_reduction_parameter(u32 flow_id, u32 slave_mode, 
												struct hobot_ynr_channel_config_data *data, u32 m_choose);
int32_t ynr_set_ref_frame_deviation_range(u32 flow_id, u32 slave_mode, u32 value);
u32 ynr_tool_read(u32 flow_id, u32 slave_mode, u32 offset);
void ynr_tool_write(u32 flow_id, u32 slave_mode, u32 offset, u32 value);

int32_t hobot_ynr_stl_register(struct hobot_ynr_stl *stl);
void hobot_ynr_stl_unregister(struct hobot_ynr_stl *stl);
#endif /*HOBOT_YNR_DEV_H*/
