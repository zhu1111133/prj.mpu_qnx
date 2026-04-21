/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_vdsp.h
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */
#ifndef HOBOT_VDSP_H
#define HOBOT_VDSP_H

#if defined __QNX__
#include <hobot_vdsp_qnx.h>
#include <hobot_remoteproc.h>
#include <remoteproc/remoteproc.h>
#include <linux/kref.h>
#include <rbtree.h>
#include <ion_client.h>
#include <ion.h>
#if defined CONFIG_HOBOT_VDSP_STL
#include <hobot_diag.h>
#include <hobot_diag_id.h>
#endif
#include "hb_powman.h"
#else
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/poll.h>
#include <linux/kfifo.h>
#include <linux/interrupt.h>
#include <ion.h>
#include <hobot_ion_iommu.h>
#include <hobot_remoteproc.h>
#include <linux/remoteproc.h>
#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>
#endif
#include <osal.h>
#include <ipc_hal.h>
#include "hobot_vdsp_ioctl.h"

#if defined __QNX__
#define ipcf_handle int32_t
#else
#define ipcf_handle struct file*
#endif

#define VDSP_DRIVER_API_VERSION_MAJOR			(1)
#define VDSP_DRIVER_API_VERSION_MINOR			(0)
#define VDSP_DRIVER_API_VERSION_PATCH			(0)

#ifndef __STR
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define __STR(x)	#x
#endif
#ifndef STR
#define STR(x)		__STR(x)
#endif
#define GEN_VERSION_STR(x, y, z)			STR(x) "." STR(x) "." STR(z)

#define HB_VDSP_DRIVER_VERSION_STR			GEN_VERSION_STR(VDSP_DRIVER_API_VERSION_MAJOR, \
								VDSP_DRIVER_API_VERSION_MINOR, \
								VDSP_DRIVER_API_VERSION_PATCH)


#define VDSP_DEV_NAME					"vdsp"
#define VDSP0_DEV_NAME					"vdsp0"
#define VDSP1_DEV_NAME					"vdsp1"

#define VDSP_NAME_LEN				16

#define VDSP0_IDX					(0)
#define VDSP1_IDX					(1)
#define VDSPMAX_IDX					(2)

#define VDSP_BOOT_MODE_ASYNC				(0)

#define RPMSG_SIZE					(32U)

#define DSP_LOGLEVEL					"loglevel"
#define DSP_THREAD_ON					"thread_on"
#define DSP_THREAD_OFF					"thread_off"
#define DSP_WWDT_ON					"wdt_on"
#define DSP_WWDT_OFF					"wdt_off"
#define DSP_UART_SWITCH					"uartsw"
#define DSP_CORRECTECC_INJECT				"correctecc_injection"
#define DSP_ARITHMETIC_INJECT				"arithmetic_injection"

#define UART_COM1_NUM					"1"
#define UART_COM2_NUM					"2"
#define UART_COM3_NUM					"3"

#define ERR_TYPE_LEVEL					(0u)
#define WARN_TYPE_LEVEL					(1u)
#define INFO_TYPE_LEVEL					(2u)
#define DBG_TYPE_LEVEL					(3u)

#define DSP_STATUS_OFFLINE (0u)
#define DSP_STATUS_RUNNING (2u)

#define TRACE_SHM_SIZE (0x1000000)
#define TRACE_ELEM_SIZE (128u)
#define TRACE_CMD_SZIE (64)
#define VDSP_SYSFS_BUF_SIZE (0x10000)

#define VDSP_MSG_INVALID_CID (-1)

#define VDSP_MSG_CID_MAX_NUM	(64u)

/**
 * @struct hobot_vdsp_state
 * Define the descriptor of vdsp state.
 * @NO{S05E05C01I}
 */
struct hobot_vdsp_state
{
	uint32_t is_wwdt_enable;			/* wwdt state*/
	uint32_t loglevel;				/* log level*/
	uint32_t is_trace_on;				/* thread trace state*/
	uint32_t uart_switch;				/* switch uart*/
};

struct hobot_vdsp_msg_ctx {
	osal_mutex_t msg_ctx_lock;          /**< msg context lock */

	uint64_t cid_bitmap;                /**< cid allocator bitmap */

	int32_t ipcf_ctrl_msg_mode;         /**< use for ipcf msg mode config */
	ipcf_handle ipcf_hndl;              /**< ipcf handle */

	osal_atomic_t send_cnt_total;       /**< send total cnt of driver */
	osal_atomic_t recv_cnt_total;       /**< recv total cnt of driver */
	// cnt_cur will reset to 0 when connection cnt become 0
	osal_atomic_t send_cnt_cur;         /**< send cnt for current */
	osal_atomic_t recv_cnt_cur;         /**< recv cnt for current */
};

/**
 * @struct trace_frame_manager
 * @brief Define the descriptor of trace frame manager.
 * @NO{S05E05C01I}
 */
typedef struct trace_frame_manager {
	volatile uint32_t w_index;/**< frame write index*/
	volatile uint32_t r_index;/**< frame readindex*/
	volatile uint64_t w_num;/**< frame write number*/
	volatile uint64_t r_num;/**< frame read number*/
	volatile char	version[8];/**< trace version*/
} frame_manager_t;

/**
 * @struct trace_frame_elem
 * @brief Define the descriptor of trace frame element.
 * @NO{S05E05C01I}
 */
typedef struct trace_frame_elem {
	volatile uint64_t timestamp;/**< frame timestamp*/
	volatile uint64_t u_id;/**< unique task id*/
	volatile uint64_t model_id;/**< module id*/
	volatile uint64_t graph_id;/**< grapg id */
	volatile uint64_t frame_id;/**< frame index*/
	volatile char custom[32];/**< private info*/
	volatile uint32_t p_id;/**< pid*/
	volatile uint8_t prio;/**< priority*/
	volatile uint8_t type;/**< type*/
	volatile uint8_t core_id;/**< core id*/
	volatile char frame_name;/**< frame name*/
} frame_elem_t;

/**
 * @struct trace_context
 * @brief Define the descriptor of trace context.
 * @NO{S05E05C01I}
 */
typedef struct trace_context {
	uint32_t trace_enable;/**< trace enable status*/
	uint32_t elem_num;/**< shm element number*/
	bool is_ver_match;/**< trace version match status*/
	frame_manager_t *mngr;/**< shm frame manager*/
	frame_elem_t *elem;/**< shm frame element*/
	struct ion_handle *ion_hd;/**< ion handle*/
	struct ion_dma_buf_data ion_dma;/**< ion dma*/
} trace_cxt_t;

/**
 * @struct hobot_vdsp_dev_data
 * Define the descriptor of vdsp device info data.
 * @NO{S05E05C01I}
 */
struct hobot_vdsp_dev_data
{
	int32_t dsp_id;					/**< dsp id */
	char *vpathname;				/* vdsp firmware path & name */
	struct device *dev;				/**< device */
	struct miscdevice miscdev;			/**< miscdevice*/
	osal_waitqueue_t poll_wait;			/**< poll wait*/
	osal_mutex_t vdsp_smmu_lock;			/**< smmu mutex lock */
	struct rb_root vdsp_filp_root;			/**< filp rbtree.*/
	struct ion_client *vdsp_ion_client;		/**< ion client*/
	struct work_struct work_poll;			/**<poll work*/
	struct workqueue_struct *wq;			/**<vdsp singlethread workqueue*/
	struct hobot_vdsp_state vdsp_state;		/**<vdsp state*/
	struct list_head readers;			/**< poll reader list*/
	osal_mutex_t rpmsg_lock;			/**< rpmsg mutex lock */
	int32_t rpmsg_recv_timeout;			/**< timeout for rpmsg recv API using*/
	// delay unmap feature
	struct delayed_work dwork;			/**< delay work struct*/
	uint32_t unmap_delay;				/**< unmap mapped buffer delay time(unit:ms) */
	struct list_head unmap_delay_list;		/**< list to save vdsp_filp_info need to delay unmap */
	trace_cxt_t vdsp_trace_cxt;			/**< vdsp trace context*/
	// send/recv msg feature
	struct hobot_vdsp_msg_ctx msg_ctx;
#ifdef __QNX__
	struct hb_powman *powman;
#endif
};

/**
 * @struct vdsp_filp_info
 * Define the descriptor of vdsp filp info.
 * @NO{S05E05C01I}
 */
struct vdsp_filp_info {
	struct kref ref;				/**< the reference count.*/
	struct hobot_vdsp_dev_data *vdev;		/**< the device*/
	struct rb_node filpnode;				/**< vdsp filp rbtree node.*/
	struct file *filp;				/**< the filp*/
	struct rb_root vdsp_smmu_root;			/**< smmu rbtree.*/
};

/**
 * @struct vdsp_smmu_info
 * Define the descriptor of vdsp smmu info.
 * @NO{S05E05C01I}
 */
struct vdsp_smmu_info {
	struct kref ref;				/**< the reference count.*/
	struct vdsp_filp_info *filpinfo;		/**< the device*/
	struct rb_node smmunode;				/**< vdsp smmu rbtree node.*/
	int32_t mem_fd;					/**< fd of the mem.*/
	uint64_t mem_va;				/**< virtual address of the mem.*/
	uint64_t mem_size;				/**< map size of the mem.*/
	struct ion_dma_buf_data dmabuf;			/**< Mapped IO address of the mem.*/
};

int32_t vdsp_get_status_from_core(struct hobot_vdsp_dev_data *pdata, uint32_t *status);
int32_t vdsp_get_fw_msg_mode_from_core(struct hobot_vdsp_dev_data *pdata, uint32_t *msg_mode);

void vdsp_send_trace_shm(struct hobot_vdsp_dev_data *pdata);

int32_t vdsp_msg_recv_abort(int32_t vdsp_id, uint32_t cid);

#endif /*HOBOT_VDSP_H*/
