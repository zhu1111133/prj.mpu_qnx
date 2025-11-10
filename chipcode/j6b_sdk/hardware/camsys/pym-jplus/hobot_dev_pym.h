/**
 * @file: hobot_dev_pym.h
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

#ifndef HOBOT_PYM_JPLUS_H
#define HOBOT_PYM_JPLUS_H

#ifdef __linux__
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/platform_device.h>
#include <uapi/linux/sched/types.h>
#include <linux/interrupt.h>
#include <linux/types.h>
#endif

#ifdef __QNX__
#include "osal.h"
#endif
#include "hbn_pym_cfg.h"
#include "vio_config.h"
#include "vio_node_api.h"

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "PYM"
#endif

#define PYM_CTX_MAXIMUM 24u
#define PYM_MAX_DEVICE  2u
#define PYM_SRC_DEV 0u
#define PYM_CAP_DEV 1u

#define PYM0_HW_ID  0u
#define PYM1_HW_ID  1u
#define PYM2_HW_ID  2u
#define PYM3_HW_ID  3u
#define PYM4_HW_ID  4u
#define PYM5_HW_ID  5u
#define PYM_MAX_HW_ID  6u
#define PYM_SIGIB_OUT_TYPE_SHIFT 6u
struct hobot_pym_dev_os {
	/**
	  * @var hobot_pym_dev_os::*pdev
	  * pointers to platform device drivers.
	  * range:N/A; default: N/A
	  */
	struct platform_device *pdev;

};

/**
 * @struct pym_subdev
 * @brief pym sub-device definition.
 * @NO{S09E02C01}
 */
struct pym_subdev {
	/**
	 * @var pym_subdev::vdev
	 * Vio sub-device abstraction.
	 * range:N/A; default: N/A
	 */
	struct vio_subdev vdev;
	/**
	 * @var pym_subdev::*pym
	 * pym device pointer.
	 * range:N/A; default: N/A
	 */
	struct j6_pym_dev *pym;
	/**
	 * @var pym_subdev::pym_cfg
	 * pym cfg parameters.
	 * range:N/A; default: N/A
	 */
	pym_cfg_t pym_cfg;
	/**
	 * @var pym_subdev::preint_mask
	 * water level interrupt mask.
	 * range:N/A; default: N/A
	 */
	u32 preint_mask;
	/**
	 * @var pym_subdev::shadow_index
	 * pym shadow register index.
	 * range:N/A; default: N/A
	 */
	u8 shadow_index;
	/**
	 * @var pym_subdev::dynamic_update
	 * dynamic update flag.
	 * range:N/A; default: N/A
	 */
	u8 dynamic_update;
	/**
	 * @var pym_subdev::*remote_vdev
	 * Point to remote struct vio_subdev instance.
	 * range:N/A; default: N/A
	 */
	struct vio_subdev *remote_vdev;
	struct vio_frame *prev_frames[VIO_MAX_FRAMES];
};

/**
 * @struct j6_pym_dev
 * @brief pym device definition.
 * @NO{S09E02C01}
 */
struct j6_pym_dev {
	/**
	 * @var j6_pym_dev::*vstl
	 * struct vio_stl pointer.
	 * range:N/A; default: N/A
	 */
	struct vio_stl *vstl; //STL use, don't change offset
	/**
	 * @var j6_pym_dev::hw_id
	 * hardware id.
	 * range:N/A; default: N/A
	 */
	u32 hw_id; //STL use, don't change offset
	/**
	 * @var j6_pym_dev::*base_reg
	 * pym register base address.
	 * range:N/A; default: N/A
	 */
	void __iomem *base_reg; //STL use, don't change offset
	/**
	 * @var j6_pym_dev::open_cnt
	 * The number of times pym was opened.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t open_cnt; //STL use, don't change offset
	/**
	 * @var j6_pym_dev::mlock
	 * mutex lock.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock; //STL use, don't change offset
	/**
	 * @var j6_pym_dev::state
	 * pym working status.
	 * range:N/A; default: N/A
	 */
	u64 state; //STL use, don't change offset

	u32 stl_drop_flag;
	/**
	 * @var j6_pym_dev::osdev
	 * os device abstraction.
	 * range:N/A; default: N/A
	 */
	struct hobot_pym_dev_os osdev;

	/**
	 * @var j6_pym_dev::irq
	 * The interrupt number of the pym.
	 * range:N/A; default: N/A
	 */
	s32 irq;
	/**
	 * @var j6_pym_dev::pre_irq
	 * The water level interrupt number of the pym.
	 * range:N/A; default: N/A
	 */
	s32 pre_irq;

	/**
	 * @var j6_pym_dev::vps_device
	 * VPF device node.
	 * range:N/A; default: N/A
	 */
	struct vpf_device vps_device[PYM_MAX_DEVICE];

	/**
	 * @var j6_pym_dev::work_mode
	 * pym work mode.
	 * range:N/A; default: N/A
	 */
	u32 work_mode;

	/**
	 * @var j6_pym_dev::work_mode
	 * pym interrupt status.
	 * range:N/A; default: N/A
	 */
	u32 irq_status;

	/**
	 * @var j6_pym_dev::ctx_id_map
	 * pym context id and flow id map.
	 * range:N/A; default: N/A
	 */
	u32 ctx_id_map[PYM_CTX_MAXIMUM];

	/**
	 * @var j6_pym_dev::cur_output_flag
	 * Describe current frame output status.
	 * range:N/A; default: N/A
	 */
	u32 cur_output_flag;

	/**
	 * @var j6_pym_dev::last_frame_drop
	 * Describe last frame drop.
	 * range:N/A; default: N/A
	 */
	u32 last_frame_drop;

	/**
	 * @var j6_pym_dev::ctx_en_state
	 * Describe context config status.
	 * range:N/A; default: N/A
	 */
	u64 ctx_en_state;

	/**
	 * @var j6_pym_dev::stat_info_flag
	 * Describe context id information.
	 * range:N/A; default: N/A
	 */
	u32 stat_info_flag;

	/**
	 * @var j6_pym_dev::preint_mask
	 * pym water level interrupt mask.
	 * range:N/A; default: N/A
	 */
	u32 preint_mask;

	/**
	 * @var j6_pym_dev::last_preint_mask
	 * pym previous water level interrupt mask.
	 * range:N/A; default: N/A
	 */
	u32 last_preint_mask;

	/**
	 * @var j6_pym_dev::crc_value
	 * pym default crc value
	 * range:N/A; default: N/A
	 */
	u32 crc_value;

	/**
	 * @var j6_pym_dev::ctx_id
	 * current working context id.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t ctx_id;

	/**
	 * @var j6_pym_dev::rsccount
	 * start count.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t rsccount;

	/**
	 * @var j6_pym_dev::slock
	 * spin lock.
	 * range:N/A; default: N/A
	 */
	osal_spinlock_t slock;

	/**
	 * @var j6_pym_dev::subdev
	 * pym sub-device.
	 * range:N/A; default: N/A
	 */
	struct pym_subdev subdev[PYM_CTX_MAXIMUM][PYM_MAX_DEVICE];

	/**
	 * @var j6_pym_dev::gtask
	 * pym work schedule.
	 * range:N/A; default: N/A
	 */
	struct vio_group_task gtask;

	/**
	 * @var j6_pym_dev::vnode
	 * pym abstract virtual node.
	 * range:N/A; default: N/A
	 */
	struct vio_node vnode[PYM_CTX_MAXIMUM];

	/**
	 * @var j6_pym_dev::*priv_data
	 * pym private data pointer.
	 * range:N/A; default: N/A
	 */
	void *priv_data;

	/**
	 * @var j6_pym_dev::dev_num
	 * pac bus number.
	 * range:N/A; default: N/A
	 */
	u32 dev_num;

	/**
	 * @var j6_pym_dev::loading
	 * pym hardware loading description.
	 * range:N/A; default: N/A
	 */
	struct vio_hw_loading loading;

	/**
	 * @var j6_pym_dev::max_witdh
	 * pym hardware max width.
	 * range:N/A; default: N/A
	 */
	u32 max_witdh;

	/**
	 * @var j6_pym_dev::max_height
	 * pym hardware max height.
	 * range:N/A; default: N/A
	 */
	u32 max_height;

	/**
	 * @var j6_pym_dev::max_frequence
	 * pym hardware max frequence.
	 * range:N/A; default: N/A
	 */
	u32 max_frequency;
};

struct j6_pym_dev *pym_get_drvdata(u32 hw_id);
void pym_set_drvdata(struct j6_pym_dev *pym);
void pym_set_clk_enable(const struct j6_pym_dev *pym, u32 enable);
s32 j6_pym_device_node_init(struct j6_pym_dev *pym);

#endif/*__HOBOT_PYM_JPLUS_H__*/
