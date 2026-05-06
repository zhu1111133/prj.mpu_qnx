/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_DEV_VIN_NODE_H
#define HOBOT_DEV_VIN_NODE_H

#ifdef HOBOT_MCU_CAMSYS

#else
#ifdef __linux__
#include <linux/cdev.h>
// #include <linux/hobot_diag.h>
#include <linux/interrupt.h>
#endif
#endif

#define VIN_CTX_MAXIMUM 24u

#include "vio_config.h"
#include "vio_framemgr.h"
#include "vio_node_api.h"
#include "hobot_vin_common.h"
#include "hbn_vin_cfg.h"
#include "hobot_dev_cim.h"

#ifdef IP_NAME
#undef IP_NAME
#define IP_NAME "VIN"
#endif
/**
 * @def SRC_INDEX
 * Index of src node
 * @NO{S10E01C01}
 */
#define SRC_INDEX 0u
/**
 * @def CAP_INDEX
 * Index of cap node
 * @NO{S10E01C01}
 */
#define CAP_INDEX 1u
/**
 * @def EMB_INDEX
 * Index of emb node
 * @NO{S10E01C01}
 */
#define EMB_INDEX 3u
/**
 * @def ROI_INDEX
 * Index of roi node
 * @NO{S10E01C01}
 */
#define ROI_INDEX 4u

#define MIN_VCON_BUS		0
#define MAX_VCON_BUS		15
#define MIN_VCON_GPIO		-1
#define MAX_VCON_GPIO		511
#define MIN_VCON_SENSOR_ERR	-1
#define MAX_VCON_SENSOR_ERR	15
#define MIN_LPWM_CHN		-1
#define MAX_LPWM_CHN		15
#define MIN_RX_PHY_MODE		0
#define MAX_RX_PHY_MODE		2
#define MIN_RX_PHY_INDEX	0
#define MAX_RX_PHY_INDEX	5
#define MIN_RX_PHY_LINK		0
#define MAX_RX_PHY_LINK		5
#define MIN_TX_PHY_MODE		0
#define MAX_TX_PHY_MODE		2
#define MIN_TX_PHY_INDEX	0
#define MAX_TX_PHY_INDEX	1
#define MIN_TX_PHY_LINK		0
#define MAX_TX_PHY_LINK		1
#define MIN_VCON_TYPE		0
#define MAX_VCON_TYPE		2
#define MIN_VCON_LINK		0
#define MAX_VCON_LINK		10
#define MAX_MIPI_RX_NUM		5u

#ifdef CONFIG_HOBOT_J5
#define MAX_VC_INDEX		7u
#else
#define MAX_VC_INDEX		3u
#endif
#define MAX_IPI_CHANNELS	2u

#define MAX_CIM_WIDTH		5696u
#define MAX_CIM_HEIGHT		5696u
#define MIN_CIM_WIDTH		32u
#define MIN_CIM_HEIGHT		32u
#define MIN_CROP_LINES		1u
#define MAX_HW_EXTRACT_FRAME	63u

#define CIM_STRIDE_ALIGN	16u
#define CIM_WIDTH_ALIGN		4u
#define CIM_HEIGHT_ALIGN	1u

#define CIM_PATTERN_WORK_MODE	4u

#define MAX_VIN_CTX_ID 0xffu

typedef struct fps_ctrl_s {
	dynamic_fps_t dynamic_fps;
	u32 curr_cnt;
	u64 ctrl_time;
	u8 curr_enable;
	u8 next_enable;
	u8 need_sync;
	osal_atomic_t lost_next_frame;
	osal_atomic_t lost_this_frame;
} fps_ctrl_t;

struct cim_updates_s {
	u8 pause_update;
	u8 pause_en;
	u8 cpd_update;
	cim_isp_cpd_param_t cpd_param;
	u8 dec_update;
	cim_isp_dec_param_t dec_param;
	u8 blc_update;
	cim_isp_blc_param_t blc_param;
	u8 dpc_update;
	cim_isp_dpc_param_t dpc_param;
	u8 rgbir_update;
	cim_isp_rgbir_param_t rgbir_param;
	u32 rgbir_cfg_index;
};

typedef struct vin_cim_private_s{
	u8 initial_frameid;
	u32 set_init_frame_id;
	u8 yuv_format;
	u8 ddr_en;
	u8 embeded_en;
	u8 soft_embeded_en;
	u8 embeded_dependence;
	u8 embeded_start_cnt;
	u8 pack_mode[VIN_TYPE_INVALID];
	u8 roi_en[VIN_TYPE_INVALID];
	u8 rawds_en;
	u8 ipi_index;
	u8 tpg_en;
	u8 ddr_in_en;
	u8 reqbuf_flag;
	u8 start_flag;
	u32 cnt_shift;
	u32 irq_status;
	u32 cim_err;
	osal_atomic_t wait_drop_done;
	u32 sw_frameid;
	u32 last_hw_frameid;
	u32 water_level_mark;
	u8 mipi_en;
	u32 cim_isp_flyby;
	u32 cim_pym_flyby;
	u32 lpwm_sel;
	u32 shift_bit;
	u64 irq_time;
	u64 fs_time;
	u64 fe_time;
	u64 fs_interval;
	fps_ctrl_t fps_ctrl;
	osal_waitqueue_t cim_done_wq;
	cim_spinlock_t ipi_slock;
	struct cim_updates_s cim_updates;
	u32 sparate_frames_en;
	u32 sensor_frame_count;
	u32 is_odd_frame;
	u32 endian_mode;
	u8 drop_cur_frame;
} vin_cim_private_t;

/**
 * @struct vin_node_subdev
 * @brief VIN_NODE sub-device definition.
 * @NO{S10E01C01}
 */
struct vin_node_subdev {
	/**
	 * @var vin_node_subdev::vdev
	 * Vio's sub-device abstraction.
	 * range:N/A; default: N/A
	 */
	struct vio_subdev vdev;
	/**
	 * @var vin_node_subdev::*vin_node_dev
	 * pointer to vin_node_dev.
	 * range:N/A; default: N/A
	 */
	struct j6_vin_node_dev *vin_node_dev;
	/**
	 * @var vin_node_subdev::vin_attr
	 * Initialization parameters of the vin_node.
	 * range:N/A; default: N/A
	 */
	vin_attr_t  vin_attr;
	/**
	 * @var vin_node_subdev::cim_private_attr
	 * Initialization private parameters of the cim.
	 * range:N/A; default: N/A
	 */
	vin_cim_private_t  cim_private_attr;  //保存CIM一些私有配置
	/**
	 * @var vin_node_subdev::pre_int_mask
	 * Early interruption of the cim.
	 * range:N/A; default: N/A
	 */
	u32 pre_int_mask;
	/**
	 * @var vin_node_subdev::cfg_index
	 * Use this index for multi-process scenarioss
	 * range:N/A; default: N/A
	 */
	u8  cfg_index;
	/**
	 * @var vin_node_subdev::online_mode
	 * Online mode
	 * range:N/A; default: N/A
	 */
	u8  online_mode;
	/**
	 * @var vin_node_subdev::state
	 * record state of modules in vin_node
	 * range:N/A; default: N/A
	 */
	volatile uint64_t state;
	/**
	 * @var vin_node_subdev::ctx_id
	 * context id number
	 * range:N/A; default: N/A
	 */
	u8  ctx_id;
};

/**
 * @struct j6_vin_node_dev
 * @brief VIN_NODE device definition.
 * @NO{S10E01C01}
 */
struct j6_vin_node_dev {
	/**
	 * @var j6_vin_node_dev::state
	 * vin_node's working status.
	 * range:N/A; default: N/A
	 */
	unsigned long state;
	struct platform_device *pdev;
	/**
	 * @var j6_vin_node_dev::hw_id
	 * vin_node's hardware id, not used.
	 * range:N/A; default: N/A
	 */
	u32 hw_id;
	u32 flow_id;
	/**
	 * @var j6_vin_node_dev::vps_device
	 * VPF device node.
	 * range:N/A; default: N/A
	 */
	struct vpf_device vps_device[VIN_NODE_MAX_DEVICE];
	/**
	 * @var j6_vin_node_dev::open_cnt
	 * The number of times vin_node was opened.
	 * range:N/A; default: N/A
	 */
	osal_atomic_t open_cnt;
	/**
	 * @var j6_vin_node_dev::vin_ops
	 * vin_node's registration function for other moduless
	 * range:N/A; default: N/A
	 */
	struct vin_common_ops *vin_ops[VIN_MAX_DEVICES];
	/**
	 * @var j6_vin_node_dev::mlock
	 * mutex lock.
	 * range:N/A; default: N/A
	 */
	osal_mutex_t mlock;
	/**
	 * @var j6_vin_node_dev::src_subdev
	 * Abstraction of src nodes
	 * range:N/A; default: N/A
	 */
	struct vin_node_subdev src_subdev[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_vin_node_dev::cap_subdev
	 * Abstraction of cap nodes
	 * range:N/A; default: N/A
	 */
	struct vin_node_subdev cap_subdev[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_vin_node_dev::otf_subdev
	 * Abstraction of online nodes
	 * range:N/A; default: N/A
	 */
	struct vin_node_subdev otf_subdev[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_vin_node_dev::emb_subdev
	 * Abstraction of emb nodes
	 * range:N/A; default: N/A
	 */
	struct vin_node_subdev emb_subdev[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_vin_node_dev::roi_subdev
	 * Abstraction of roi nodes
	 * range:N/A; default: N/A
	 */
	struct vin_node_subdev roi_subdev[VIN_CTX_MAXIMUM];
	/**
	 * @var j6_vin_node_dev::ich_vdev
	 * Abstraction of input channels
	 * range:N/A; default: N/A
	 */
	struct vio_subdev ich_vdev[MAX_CHN_DEVICE];   //输入chn
	/**
	 * @var j6_vin_node_dev::och_vdev
	 * Abstraction of output channels
	 * range:N/A; default: N/A
	 */
	struct vio_subdev och_vdev[MAX_CHN_DEVICE];  // 输出chn
	/**
	 * @var j6_vin_node_dev::vnode
	 * One vnode along the way
	 * range:N/A; default: N/A
	 */
	struct vio_node  vnode[VIN_CTX_MAXIMUM];   // 一路对应一个vnode
	/**
	 * @var j6_vin_node_dev::gtask
	 * vin_node worker thread.
	 * range:N/A; default: N/A
	 */
	struct vio_group_task gtask;
	/**
	 * @var j6_vin_node_dev::flag
	 * Save some global variables
	 * range:N/A; default: N/A
	 */
	u32 flag[VIN_CTX_MAXIMUM];  //ctx_id 全局变量，输入和输出chn都需要的一些配置
	struct j6_cim_dev *cim_dev;
	osal_mutex_t attch_mlock;

};

typedef void (*vin_get_frame_info_callback)(struct vio_node *vnode);
void vin_register_device_node(vin_type_e type, struct vin_common_ops *ops);
#if 0 // for bugfix j5 vpf
void vin_register_device_node_hwid(vin_type_e type, u8 hw_id, struct vin_common_ops *ops);
#endif
s32 vin_node_device_node_init(u8 hw_id);
void vin_node_device_node_deinit(u8 hw_id);
s32 vin_device_node_init(u32 hw_id, void *cim);
s32 vin_device_node_deinit(u32 hw_id);
void vin_unregister_device_node(vin_type_e type);
struct class* vin_node_get_class(void);
u32 vin_get_perline_size(u32 width, u32 pack_mode, u32 format);
#ifdef __QNX__
extern struct vin_common_ops g_vin_ops[MAX_VIN_HW_ID][VIN_MAX_DEVICES];
extern struct j6_vin_node_dev *g_vin_node_dev[VIN_NODE_MAX_DEVICE];
#endif
#endif /*HOBOT_DEV_VIN_NODE_H*/
