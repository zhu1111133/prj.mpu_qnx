/**
 * @file: vio_node_api.h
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

#ifndef VIO_NODE_API_H
#define VIO_NODE_API_H

#include "osal.h"
#include "vio_framemgr.h"
#include "vio_cops_api.h"
#include "vio_resource_api.h"
#include "vio_debug_api.h"
#include "vio_config.h"
#include "vio_metadata_api.h"
#include "vio_hw_common_api.h"
#include "vio_node_api_os.h"
#include "vio_mem_pixel_format.h"

#define CAMSYS_MODULE 32u

#define FRAME_PRE_INT0  0u
#define FRAME_PRE_INT1  1u
#define FRAME_PRE_INT2  2u
#define FRAME_PRE_INT3  3u
#define FRAME_PRE_INT4  4u
#define FRAME_PRE_INT5  5u
#define FRAME_PRE_INT6  6u
#define FRAME_PRE_INT7  7u
#define FRAME_DONE  8u
#define FRAME_DONE_MASK 0xffu

#define MAXIMUM_CHN 8u

#define MAX_SUB_DEVICE  8u
#define MAX_HW_ID 8u

#define	VNODE_ID_SRC 0u
#define	VNODE_ID_CAP MAXIMUM_CHN
#define	VNODE_ID_MAX 16u

#define AUTO_CTX_ID -1

#define FRAME_ID_MAXIMUM 65535u
#define FRAME_ID_SHIFT 65536u

#define MAX_DELAY_FRAMES 5u

#define GTASK_FIFO_SCHED 0u
#define GTASK_ROLL_SCHED 1u

#define PINGPONG_RES_NUM 2u

#define OTF_MODE 2u

#define INVALID_FRAME_ID 0xffffffffu

#define SELF_CHECK_TIMEOUT 100u

#define vio_e_barrier_irqs(this, flag)	osal_spin_lock_irqsave(&(this)->slock, &(flag))
#define vio_x_barrier_irqr(this, flag)	osal_spin_unlock_irqrestore(&(this)->slock, &(flag))

/**
 * @enum vio_version_info
 * Describe version
 */
struct vio_version_info {
	uint32_t major;/**< the major version number >*/
	uint32_t minor;/**< the minor version number >*/
};

/**
 * @enum vio_node_task_state
 * Describe state of vio group task thread
 */
enum vio_node_task_state {
	VIO_GTASK_START,
	VIO_GTASK_REQUEST_STOP,
	VIO_GTASK_SHOT,
	VIO_GTASK_SHOT_STOP,
};

/**
 * @enum vio_node_state
 * Describe state of vio node
 */
enum vio_node_state {
	VIO_NODE_OPEN,
	VIO_NODE_INIT,
	VIO_NODE_START,
	VIO_NODE_BIND_CTX,
	VIO_NODE_OTF_INPUT,
	VIO_NODE_OTF_OUTPUT,
	VIO_NODE_DMA_INPUT,
	VIO_NODE_DMA_OUTPUT,
	VIO_NODE_M2M_INPUT,
	VIO_NODE_M2M_OUTPUT,
	VIO_NODE_OTF_MODE,
	VIO_NODE_LEADER,
	VIO_NODE_SHOT,
};

/**
 * @enum vio_group_task_state
 * Describe binding state
 */
enum vio_bind_type {
	CHN_BIND_NONE,
	CHN_BIND_OTF,
	CHN_BIND_M2M,
};

/**
 * @enum vio_group_task_state
 * Describe state of vio chain
 */
enum vio_chain_state {
	VIO_CHAIN_OPEN,
	VIO_CHAIN_INIT,
};


/**
 * @struct vio_stl_ops
 * @brief Define the descriptor of vio stl ops.
 * @NO{S09E05C01}
 */
struct vio_stl_ops {
	void (*stl_enable)(void *dev);
	void (*stl_disable)(void *dev);
	void (*stl_rback)(void __iomem *base_addr, const struct vio_reg_def *reg, u32 val);
	void (*stl_enable_with_index)(void *dev, u32 index);
	void (*stl_disable_with_index)(void *dev, u32 index);
	void (*stl_irq_mismatch)(u32 id, u32 hw_id);
};

/**
 * @struct vio_stl_ops
 * @brief Define the descriptor of vio stl.
 * @NO{S09E05C01}
 */
struct vio_stl {
	osal_atomic_t stl_enable;
	u32 polling_value;
	osal_complete_t self_comp;
	u16 self_err_code;
	struct vio_stl_ops stl_ops;
};

#define NODE_NAME_SIZE 16u

#ifndef BIT
#define BIT(n) (1UL << (n))
#endif /*BIT*/


typedef enum VIO_MODULE_TYPE {
	HB_VIN_MODULE,
	HB_ISP_MODULE,
	HB_PYM_MODULE,
	HB_MODULE_MAX
} VIO_MODULE_TYPE_E;

typedef enum VIO_EVENT_TYPE {
	HB_INFO_FRAME_START = 1u << 0u,
	HB_INFO_FRAME_DONE = 1u << 1u,
	HB_INFO_FRAME_DROP = 1u << 2u,
	HB_INFO_EVENT_ALL = 0xFFFFFFFF,
} VIO_EVENT_TYPE_E;

typedef struct vnode_event_fliter_s {
	uint32_t flow_id;
	uint32_t event_fliter;
} vnode_event_fliter_t;

struct vio_event {
	uint32_t pipe_id;//通路编号
	VIO_MODULE_TYPE_E module_type; //模块类型
	VIO_EVENT_TYPE_E event_type; //事件类型
	uint32_t hw_frame_id; //硬件帧号，记录SOC收到的帧数；
	uint32_t sw_frame_id; //软件帧号，通路中通用帧号，除基于时间戳跳帧场景外，都等于硬件帧号
	uint64_t hw_timestamps; //第一个pixel到SOC侧记录的RTC时间戳 （us）
	uint64_t fs_timestamps; //帧处理开始的时间（us）
	uint64_t fe_timestamps; //帧处理结束的时间（us）
	uint64_t event_timestamps; //事件触发的时间（us）
	uint32_t event_cnt; //事件触发的次数；
	uint32_t reserved[8];
};

typedef enum VIO_INFO_S {
	FPS_INFO,
	WORK_STATUS,
	MAX_INFO_ID,
} VIO_INFO_E;

#define VEVENT_FS 0u
#define VEVENT_FE 1u
#define VEVENT_FDROP 2u
#define VEVENT_TYPE_NUM 3u
struct vio_event_mgr {
	u8 event_en;
	u32 event_type;
	u32 cb_ctx_id;
	osal_waitqueue_t event_queue;
	struct vio_event vevent[VEVENT_TYPE_NUM];
};
/**
 * @struct vpf_device
 * @brief Define the descriptor of vpf device used to register device nodes.
 * @NO{S09E05C01}
 */
struct vpf_device {
	struct vpf_device_os osdev;
	struct vio_hw_resource *vresource;
	char name[NODE_NAME_SIZE];
	u32 vid;
	void *iommu_dev;
	u64 base_reg;
	struct vio_common_ops *vps_ops;
	struct vio_node *vnode;
	struct vio_group_task *gtask;
	void *ip_dev;
	osal_atomic_t rsccount;
	osal_mutex_t mlock;
	u32 max_ctx;
};

/**
 * @struct vio_video_ctx
 * @brief Define the descriptor of vio video context as the private data of fd handle.
 * @NO{S09E05C01}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
struct vio_video_ctx {
	s8 *name;
	u32 id;
	osal_waitqueue_t		done_wq;
	struct vio_framemgr 	*framemgr;
	struct vio_subdev 		*vdev;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	void *device;
	enum FrameEventType event;
	u64	state;
	u32 ctx_index;
	u32 flow_id;
	u32 ctx_id;
	u32 event_fliter;
	struct vpf_device *vdevice;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	void *file;// only for isp;
};

/**
 * @struct vio_subdev
 * @brief Describes bind paramters;
 * @NO{S09E05C01}
 */
struct vio_chn_attr {
	s32 format;
	u32 width;
	u32 height;
	u32 wstride;
	u32 vstride;
	u32 slot_id;
	u32 work_mode; //0: auto; 1: manual; 2: passthrough; 3: offline
};

/**
 * @struct vio_subdev
 * @brief Describes the input and output channels of IP driver and can be
 * used to bind.
 * @NO{S09E05C01}
 */
struct vio_subdev {
	char *name;
	u32 id;
	osal_spinlock_t slock;
	osal_mutex_t mlock;
	struct vio_framemgr	framemgr;
	struct vio_node *vnode;

	struct vio_video_ctx *vctx[VIO_MAX_SUB_PROCESS];
	u64 val_ctx_mask;
	osal_atomic_t refcount;
	u64 state;
	u8 leader;
	u8 reqbuf_flag;
	u8 pingpong_ring;

	u32 crc_value[VIO_BUFFER_MAX_PLANES];
	u64 dynamic_plane_size[HBN_LAYER_MAXIMUM][VIO_BUFFER_MAX_PLANES];
	u32 threshold_time;

	/* static property */
	u8 multi_process;

	struct vio_subdev *prev;
	struct vio_subdev *next;

	struct frame_info curinfo;
	struct vio_framemgr *cur_fmgr;
	void *iommu_dev;
	void (*vdev_work)(struct vio_subdev *vdev, struct vio_frame *frame);

	struct vio_chn_attr chn_attr;
	/* debug */
	struct frame_debug fdebug;
};

/**
 * @struct vio_group_task
 * @brief Define the descriptor of vio task thread.
 * @NO{S09E05C01}
 */
struct vio_group_task {
	s8 *name;
	u32 id;
	u64	state;
	osal_spinlock_t slock;
	osal_atomic_t refcount;

	u8 no_worker;
	u8 sched_mode;
	u8 hw_resource_en;
	u32 last_ctx_id;
	osal_list_head_t list;
	u32 rcount; /* request count */
};

/**
 * @struct vio_node
 * @brief Describes software context of IP driver and manager the input
 * and output channels of IP;
 * @NO{S09E05C01}
 */
struct vio_node {
	s8 name[NODE_NAME_SIZE];
	u32 id;
	u32 hw_id;
	u32 flow_id;
	u32 ctx_id;
	osal_spinlock_t slock;
	struct vio_subdev *ich_subdev[MAXIMUM_CHN];
	struct vio_subdev *och_subdev[MAXIMUM_CHN];
	u32 active_ich;
	u32 active_och;

	struct frame_id_desc frameid; /* transfer frame id */
	u32 last_frame_id;
	u64 state;
	osal_atomic_t rcount; /* request count */
	u32 frame_done_flag;
	u32 leader;
	struct vio_node		*next;
	struct vio_node		*prev;
	struct vio_node		*head;
	struct vio_chain	*vchain;
	struct vio_group_task *gtask;

	u8 no_online_support;
	osal_atomic_t start_cnt; /* resource count */
	void (*frame_work)(struct vio_node *vnode);
	void (*set_recovery)(struct vio_node *vnode);
	void (*enable_input)(struct vio_node *vnode);
	s32 (*allow_bind)(struct vio_subdev *vdev, struct vio_subdev *remote_vdev,
			enum vio_bind_type bind_type);

	struct vio_event_mgr vevent_mgr;
};

/**
 * @struct vio_common_ops
 * @brief Define the descriptor of common callback funtions.
 * @NO{S09E05C01}
 */
struct vio_common_ops {
	s32 (*open)(struct vio_video_ctx *vctx);
	s32 (*close)(struct vio_video_ctx *vctx);
	s32 (*video_set_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_get_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_set_attr_ex)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_get_attr_ex)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_get_buf_attr)(struct vio_video_ctx *vctx, struct vbuf_group_info *group_attr);
	s32 (*video_start)(struct vio_video_ctx *vctx);
	s32 (*video_stop)(struct vio_video_ctx *vctx);
	s32 (*video_reset)(struct vio_video_ctx *vctx);
	s32 (*video_s_ctrl)(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg);
	s32 (*video_g_ctrl)(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg);
	s32 (*video_error_callback)(struct vio_video_ctx *vctx, void *error_info);
	s32 (*video_get_version)(struct vio_version_info *version);
	s32 (*video_check_hw_status)(struct vio_video_ctx *vctx);

	s32 (*video_set_inter_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_set_ichn_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_set_ochn_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_get_ichn_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_get_ochn_attr)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_set_ichn_attr_ex)(struct vio_video_ctx *vctx, unsigned long arg);
	s32 (*video_set_ochn_attr_ex)(struct vio_video_ctx *vctx, unsigned long arg);
};

s32 vio_register_device_node(const char *node_name, struct vpf_device *vdevice);
s32 vio_unregister_device_node(struct vpf_device *vdevice);

void vio_vnode_init(struct vio_node *vnode);
s32 vio_group_task_start(struct vio_group_task *group_task);
s32 vio_group_task_stop(struct vio_group_task *group_task);
void vio_group_start_trigger(struct vio_node *vnode, struct vio_frame *frame);
void vio_group_cancel_work(struct vio_node *vnode, struct vio_frame *frame);

void vio_get_frame_id(struct vio_node *vnode);
void vio_get_frame_id_by_flowid(u32 flow_id, struct frame_id_desc *frameid);
void vio_get_head_frame_id(struct vio_node *vnode);
void vio_set_hw_free(struct vio_node *vnode);

s32 vio_subdev_qbuf(struct vio_subdev *vdev, const struct frame_info *frameinfo);
s32 vio_subdev_dqbuf(struct vio_subdev *vdev, struct frame_info *frameinfo);
s32 vio_push_buf_to_next(struct vio_subdev *vdev);
s32 vio_return_buf_to_prev(struct vio_subdev *vdev);

struct vio_chain *vio_get_chain(u32 flow_id);
struct vio_node *vio_get_vnode(u32 flow_id, u32 module_id);
u32 vio_check_drop_info(u32 flow_id, u32 frame_id);
void vio_set_drop_info(u32 flow_id, u32 frame_id);
void *vio_get_metadata(u32 flow_id, u32 frame_id);

void vio_frame_done(struct vio_subdev *vdev);
void vio_frame_ndone(struct vio_subdev *vdev);
void vio_frame_predone(struct vio_subdev *vdev, u32 pre);
s32 vio_hw_format_cov_hbmem_format(u32 hw_format);
s32 vio_debug_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg);

s32 vio_notify_recovery(struct vio_node *vnode, enum vio_err_type event);
void vio_recovery_done(struct vio_node *vnode);
void vio_selfcheck_init(struct vio_stl *vstl, u16 error_code);
s32 vio_selfcheck_wait(struct vio_stl *vstl, u16 error_code);
void vio_selfcheck_complete(struct vio_stl *vstl, u16 error_code);

#endif
