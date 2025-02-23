/** 
 * @file: hobot_dev_stitch.h
 * @
 * @NO{S09E04C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_STITCH_DEV_H
#define HOBOT_STITCH_DEV_H
#ifdef __linux__
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <linux/kfifo.h>
#include <linux/timer.h>
#endif
#include "vio_node_api.h"
#include "vio_mem.h"
#include "vio_framemgr.h"
#include "vio_config.h"
#include "hobot_stitch_hw_reg.h"
#include "hbn_sth_cfg.h"

#ifndef __FILENAME__
#define __FILENAME__ (__builtin_strrchr(__FILE__, '/')[1])
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_err(fmt, ...)	(void)osal_pr_err("[E|STITCH|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_warn(fmt, ...)	(void)osal_pr_warn("[W|STITCH|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_info(fmt, ...)	(void)osal_pr_info("[I|STITCH|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define sth_dbg(fmt, ...)	osal_pr_debug("[D|STITCH|%s+%d]: [%s]"fmt, __FILENAME__, __LINE__, __func__, ##__VA_ARGS__)

#define MAX_CAM_STH_FREQ (600000000U)

#define HW_PROCESS_TIMEOUT_PAR (MAX_CAM_STH_FREQ / 1000u)
#define HW_PROCESS_DETAULT_TIMEOUT_MS 1000u	//1s

#define STH_NORMAL_DONE 0u
#define STH_SOFT_DROP 1u
#define STH_HW_DROP 2u
#define STH_LOST_DONE STH_NORMAL_DONE

/**
 * The maximum number of pipelines that stitch can handle
 */
#define MAX_STH_PROCESS_FLOW 5u

/**
 * The maximum number of device nodes that stitch can register
 */
#define STH_MAX_DEVICE 5u

/**
 * The number of input channels registered by stitch
 */
#define STH_ICH_NUM 4u

/**
 * The number of output channels registered by stitch
 */
#define STH_OCH_NUM 1


#define FIFO_SIZE 5u

#define MAX_SRC_FRAME_NUMS STH_ICH_NUM	/**< the max number of frame in stitch inch*/

struct stitch_cfg {
	struct stitch_base_attr base_attr;	//init_attr
	struct stitch_ch_attr inch_attr[MAX_SRC_FRAME_NUMS];	//in channal attr
	struct stitch_ch_attr och_attr;	//out channal attr
	u32 alpha_iommu_paddr;
	u32 beta_iommu_paddr;
	u32 src_addr[MAX_SRC_FRAME_NUMS][MAX_STH_FRAME_PLAN];
	u32 dst_addr[MAX_STH_FRAME_PLAN];
};

/**
 * @struct stitch_subdev
 * @brief stitch internal Channel Abstract Data Structure
 * @NO{S09E04C01}
 */
struct stitch_subdev {
	struct vio_subdev vdev;
	/**< VPF channel abstract data structure.
	 * range:[0, ); default: 0
	 */
	struct stitch_subnode *subnode;
	/**< Points to the stitch pipeline node which the current channel belongs.
	 * range:[NULL, ); default: NULL
	 */
	struct vio_node *vnode;
	/**< Points to the VPF pipeline node which the current channel belongs.
	 * range:[NULL, ); default: NULL
	*/
	// osal_spinlock_t raw_slock; // frame同步的锁
};

struct sth_synced_node {
	u64 frame_state;
	struct frame_id_desc frameid;
	struct vio_frame *frames[4];	//用来check，真正处理的时候，check下会不会存在
};
/**
 * @struct stitch_subnode
 * @brief stitch pipeline node related parameters
 * @NO{S09E04C01}
 */
struct stitch_subnode {
	osal_atomic_t work_status;

	u32 ctx_id;
	/**< current flow ID.
	 * range:[0, ); default: 0
	*/
	u64 cur_timestamp;
	u32 mode;
	struct vio_frame alpha_buf;
	struct vio_frame beta_buf;
	unsigned long synced_state;
	osal_fifo_t synced_fifo;
	/**< flow mode or feedback mode.
	 * range:[0, 1]; default: 0
	 */
	struct stitch_subdev subdev[STH_MAX_DEVICE];
	/**< Data channels, four input channels and one output channel.
	 * range:[0, ); default: 0
	 */
	struct hobot_stitch_dev *sth;
	/**< pointer to the stitch ip struct
	 * range:[NULL, ); default: NULL
	*/
	u64 frame_state;
	/**< Mark the current status of each data frame
	 * Multi-channel synchronization status, the lower four bits are valid
	 * range:[0, 15]; default: 0
	 */
	struct stitch_cfg sth_cfg;
	/**< The stitch configuration properties of the current pipeline
	 * range:[0, ); default: 0
	*/
	struct vio_frame *src_frames[MAX_SRC_FRAME_NUMS];
	struct vio_frame *synced_src_frames[MAX_SRC_FRAME_NUMS];
	/**< Point to the ready input frame data
	 * range:[NULL, ); default: NULL
	*/
	struct vio_frame *dst_frame;
	/**< Point to the ready output frame data
	 * range:[NULL, ); default: NULL
	*/
	u32 watchdog_timeout_us;
};

/**
 * @struct sth_cfg_buf
 * @brief Configuration word memory resource management data structure
 * @NO{S09E04C01}
 */
struct sth_cfg_buf {
	struct vio_buffer vbuf;
	/**< vio_buffer pointer
	 * range:[NULL, ); default: NULL
	*/
	size_t size;
	/**< Memory block size
	 * range:[0, ); default: 0
	*/
	u64 paddr[MAX_STH_PROCESS_FLOW];
	/**< Physical base address of each configuration word
	 * range:[0, ); default: 0
	*/  //Memory address
	u32 iommu_addr[MAX_STH_PROCESS_FLOW];
	/**< IOMMU-mapped base address of each configuration word
	 * range:[0, ); default: 0
	 */ //iommu map
	char* vaddr[MAX_STH_PROCESS_FLOW];
	/**< Base address of each configuration word mapped to the kernel
	 * range:[0, ); default: 0
	*/ //map kernel address
};

/**
 * @struct sth_stl_ops
 * @brief stitch stl driver call back func
 * @NO{S09E04C04}
 */
struct sth_stl_ops
{
	void (*fusa_enable)(void *stl, u32 enable);
	u32 (*fusa_status_check)(void *stl);
	void (*fusa_status_clear)(void *stl);
	void (*sth_clk_enable)(u32 enable);
};

/**
 * @struct hobot_stitch_dev
 * @brief Stich IP attribute abstract data structure
 * @NO{S09E04C01}
 */
struct hobot_stitch_dev {
	struct sth_stl_ops *stl_ops;
	void *stl_dev;
	struct platform_device *pdev;
	/**< Linux platform device data structure pointer
	 * range:[0, ); default: 0
	*/
	void __iomem *base_reg;
	/**< Base address of IP register mapping
	 * range:[NULL, ); default: NULL
	*/
	resource_size_t regs_start;
	/**< Base address of IP register mapping
	 * range:[0, ); default: 0
	 */
	resource_size_t regs_end;
	/**< Base address of IP register mapping
	 * range:[0, ); default: 0
	*/
	s32 irq;
	/**< Interrupt number in request func
	 * range:[0, ); default: 0
	 */
	struct vpf_device vps_device[STH_MAX_DEVICE];
	/**< Character device data structure encapsulated by VPF
	 * range:[0, ); default: 0
	*/

	osal_atomic_t open_cnt;
	/**< stitch IP open conuter
	 * range:[0, ); default: 0
	 */
	u32 state;
	u32 cur_ctx_id;
	struct vio_group_task gtask;

	struct vio_buffer bkframe;
	struct sth_cfg_buf cfg_buff;
	/**< Configuration word memory resource management data structure
	 * range:[0, ); default: 0
	 */
	struct stitch_subnode subnode[MAX_STH_PROCESS_FLOW];
	/**< Stitch channel node abstract data structure
	 * range:[0, ); default: 0
	 */
	struct vio_node vnode[MAX_STH_PROCESS_FLOW];
	/**< VPF channel node abstract data structure
	 * range:[0, ); default: 0
	 */
	osal_mutex_t mlock;
	/**< Mutex lock for attribute access of stitch IP
	 * range:[0, ); default: 0
	 */
	struct vio_hw_loading loading;
	/**< stitch IP loading object
	 * range:[0, ); default: 0
	 */
	u32 hw_timeout_ms;
	/**< stitch IP hw timout setting value
	 * range:[0, ); default: 0
	 */
	osal_timer_t watchdog_timer;
	/**< hrtimer for blending task
	 * range:[0, ); default: 0
	 */
	u32 watchdog_timeout_cnt;
	/**< task process unormal cnt
	 * range:[0, ); default: 0
	 */
	u32 unnormal_cnt;
	/**< task process unormal cnt
	 * range:[0, ); default: 0
	 */
	u32 frame_cnt;
	/**< task process unormal cnt
	 * range:[0, ); default: 0
	 */
	u32 debug;
	osal_spinlock_t slock;
};

s32 hobot_stitch_stl_register(struct sth_stl_ops *stl_ops, struct hobot_stitch_dev **g_sth);
void hobot_stitch_stl_unregister(void **sth_stl);

#endif