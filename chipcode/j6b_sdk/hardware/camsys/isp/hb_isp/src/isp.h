/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_H__
#define __ISP_H__ /*PRQA S 0603*/


#include "system_types.h"
#include "cim_dma.h"
#include "system_interrupts.h"
#include "acamera.h"
#include "isp_vpf_driver.h"
#include "vio_mem.h"
#include "vio_cops_api.h"
#include "vio_node_api.h"

#ifdef ISP_STL
#include "aid_mechanism_config.h"
#include "aid_wrapper_config.h"
#include "isp_stl_common.h"
#include "isp_stl_ecc.h"
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @NO{S08E01C01}
 * @def MAX_ISP_STAT_BUF_NUM
 * maximum statisics buffer count
 */
#define MAX_ISP_STAT_BUF_NUM (4u)

/**
 * @NO{S08E01C04}
 * @def MAX_ISP_IRQ_CNT
 * the isp irq cnt
 */
#define MAX_ISP_IRQ_CNT (2u)

/**
 * @NO{S08E01C01}
 * @struct isp_stat_node_s
 * @brief Define the descriptor of isp statisics node.
 */
typedef struct isp_stat_node_s {
	struct list_head list; /**< List. */
	isp_stat_info_t stStatInfo; /**< Struct isp_stat_info_t. */
	int32_t ion_share_id; /**< Share id of the buffer.. */
} isp_stat_node_t;

/**
 * @struct isp_stat_buf_s
 * @brief Define the descriptor of isp statisics node manager.
 * @NO{S08E01C01}
 */
typedef struct isp_stat_buf_s {
	isp_stat_node_t astNode[MAX_ISP_STAT_BUF_NUM]; /**< Struct isp_stat_node_t. */
	uint32_t u32UserNum; /**< Number of node in user list. */
	uint32_t u32BusyNum; /**< Number of node in busy list. */
	uint32_t u32FreeNum; /**< Number of node in free list. */
	struct list_head stUserList; /**< Statistic user list. */
	struct list_head stBusyList; /**< Statistic busy list. */
	struct list_head stFreeList; /**< Statistic free list. */

	osal_spinlock_t stat_list_spinlock;
	osal_waitqueue_t stat_wait; /**< Wait queue to get statistic. */
} isp_stat_buf_t;

/**
 * @NO{S08E01C01}
 * @def PER_ZONE_NODES
 * context node count per context
 */
#define PER_ZONE_NODES (12u)
/**
 * @NO{S08E01C01}
 * @def BUSY_RESERVED
 * reserved context busy node
 */
#define BUSY_RESERVED (10u)
/**
 * @NO{S08E01C01}
 * @def IRIDIX_SIZE
 * iridix statistic size
 */
#define IRIDIX_SIZE (0x4000u)
/**
 * @NO{S08E01C01}
 * @def CONTEXT_SIZE
 * cdma context size
 */
#define CONTEXT_SIZE (0x20000u)
/**
 * @NO{S08E01C01}
 * @def CONTEXT_OFFSET
 * context offset to discard useless partial cdma space
 */
#define CONTEXT_OFFSET (0xE000u)
/**
 * @NO{S08E01C01}
 * @def CONTEXT_ION_BUFFER_SIZE
 * context ion buffer size
 */
#define CONTEXT_ION_BUFFER_SIZE (CONTEXT_SIZE * PER_ZONE_NODES)
/**
 * @NO{S08E01C01}
 * @def CONTEXT_TIMEOUT
 * timeout(ms) for get context interface
 */
#define CONTEXT_TIMEOUT (3000u)
/**
 * @struct isp_context_buf_s
 * @brief Define the descriptor of isp context node manager.
 * @NO{S08E01C01}
 */
#define FRAME_STREAM_OUT_FRAME_COUNT (10u)
typedef struct isp_context_buf_s {
	uint32_t u32UserNum; /**< Number of node in user list. */
	uint32_t u32BusyNum; /**< Number of node in busy list. */
	uint32_t u32FreeNum; /**< Number of node in free list. */
	uint32_t u32TempNum; /**< Number of node in temp list. */
	uint32_t u32TotalNum; /**< Total number of node. */
	struct list_head stUserList; /**< Context user list. */
	struct list_head stBusyList; /**< Context busy list. */
	struct list_head stFreeList; /**< Context free list. */
	struct list_head stTempList; /**< Context temp list. */
	osal_waitqueue_t context_wait; /**< Wait queue to get context node. */
	osal_spinlock_t isp_context_spinlock;
} isp_context_buf_t;

/**
 * @struct isp_stat_buf_s
 * @brief Define the descriptor of isp context node.
 * @NO{S08E01C01}
 */
typedef struct isp_context_node_s {
	struct list_head list; /**< List. */
	void *virt_addr; /**< Virtual addr. */
	phys_addr_t phy_addr; /**< Physical addr. */
	uint32_t frame_id; /**< Frame id. */
	uint64_t timestamp; /**< Timestamp. */
	int32_t ion_share_id; /**< ion share id. */
	uint32_t offset; /**< Size of context node. */
	uint32_t index; /**< Index of context node. */
} isp_context_node_t;

/**
 * @NO{S08E01C01}
 * @def MAX_ISP_INTERRUPT_WORK
 * maximum interrupt work count
 */
#define MAX_ISP_INTERRUPT_WORK (512u)

/**
 * @NO{S08E01C01}
 * @struct isp_work_item_node_s
 * @brief Define the descriptor of isp interrupt work.
 */
typedef struct isp_work_item_node_s {
	struct list_head list; /**< List. */
	struct isp_work_s stWork; /**< Struct isp_work_t. */
} isp_work_item_node_t;

/**
 * @NO{S08E01C01}
 * @struct isp_work_item_s
 * @brief Define the descriptor of isp interrupt work manager.
 */
typedef struct isp_work_item_s {
	isp_work_item_node_t idNode[MAX_ISP_INTERRUPT_WORK]; /**< Struct isp_work_item_node_t. */
	uint32_t u32FreeNum; /**< Number of node in free list. */
	struct list_head stFreeList; /**< Interrupt busy list. */
} isp_work_item_t;

/**
 * @NO{S08E01C01}
 * @struct isp_context_work_item_s
 * @brief Define the descriptor of isp interrupt work manager per context.
 */
typedef struct isp_context_work_item_s {
	uint32_t u32InputNum; /**< Number of node in input list. */
	struct list_head stInputList; /**< Interrupt input list. */
} isp_context_work_item_t;

/**
 * @NO{S08E01C04}
 * @def ISP_NO_INTERLOCK_VALUE
 * interlock reg disable value
 */
#define ISP_NO_INTERLOCK_VALUE (0xFFFF)
/**
 * @NO{S08E01C04}
 * @def ISP_INTERLOCK_VALUE
 * interlock reg enable value
 */
#define ISP_INTERLOCK_VALUE (0)
/**
 * @NO{S08E01C04}
 * @def ISP_INTERLOCK_SLOT_BUF_NUM
 * interlock slot buffer count
 */
#define ISP_INTERLOCK_SLOT_BUF_NUM MODULE_MCFE_BUFSET_MAX_FRAMES //2 buffers for per slots
#define MAX_ISP_FRAME_COUNT_NUM (200u)
#define ISP_CHANNELS_NUM_USED_ONE (1)
#define ISP_CHANNELS_NUM_USED_TWO (2)
#define ISP_CHANNELS_NUM_USED_THREE (3)
#define ISP_CHANNELS_NUM_USED_FOUR (4)

#define SOFT_TIMER_PIT_10S ((uint64_t)10000000)
#define SOFT_SEM_TIMER_OUT_MS (3000u)
#ifdef __linux__
#define SOFT_OPEN_SEM_TIMER_OUT_MS  SOFT_SEM_TIMER_OUT_MS
#elif defined(__QNX__)
#define SOFT_OPEN_SEM_TIMER_OUT_MS  (10000u)
#endif

/**
 * @NO{S08E01C05}
 * @def LIST_EMPTY_TURE
 * buffer list empty
 */
#define LIST_EMPTY_TURE (1)
#define CIMDMA_BUFFER_SIZE (4u)
#define ISP_DEV_NAME_LEN (20u)
#define ISP_HBLANK_MAX (0x1fffu)
#define ISP_HBLANK_DEFAULT (0x100u)
#define ISP_HBLANK_MIN (0x20u)

#define ISP_AWB_MAX_R_GAIN (4095u)
#define ISP_AWB_MAX_B_GAIN (4095u)
#define ISP_AWB_MAX_CCT (65535u)

#define ISP_AE_AWB_ROI_MAX (0xffu)

#define ISP_BUFFER_VALILD (1u)

/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_EMPTY
 * buffer status empty
 */
#define ISP_BUFFER_STATUS_EMPTY (0u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_FILLED
 * buffer status filled
 */
#define ISP_BUFFER_STATUS_FILLED (1u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_WRITING
 * buffer status writing
 */
#define ISP_BUFFER_STATUS_WRITING (2u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_WRITE_CANCELING
 * buffer status canceling
 */
#define ISP_BUFFER_STATUS_WRITE_CANCELING (3u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_READING
 * buffer status reading
 */
#define ISP_BUFFER_STATUS_READING (4u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_READ_CANCELLING
 * buffer status read cancelling
 */
#define ISP_BUFFER_STATUS_READ_CANCELLING (5u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_READING_WRITTING
 * buffer status reading writting
 */
#define ISP_BUFFER_STATUS_READING_WRITTING (6u)
/**
 * @NO{S08E01C05}
 * @def ISP_BUFFER_STATUS_CANCELLED
 * buffer status cancelled
 */
#define ISP_BUFFER_STATUS_CANCELLED (7u)

#ifdef __QNX__
#define ISP_INTER_SCHED_PRIORITY (OSAL_THREAD_PRI_IRQ + 1)
#define ISP_INTER_BOTTON_HALF_SCHED_PRIORITY (OSAL_THREAD_PRI_IRQ)
#define ISP_PROCESS_SCHED_PRIORITY (OSAL_THREAD_PRI_IRQ - 1)
#elif defined(__linux__)
#define ISP_INTER_BOTTON_HALF_SCHED_PRIORITY (50u)
#define ISP_PROCESS_SCHED_PRIORITY (49u)
#endif

/**
 * @NO{S08E01C05}
 * @def ISP_HALF_WORD_MASK
 * buffer crc work mask
 */
#define ISP_HALF_WORD_MASK (0xffffu)

#define ISP_WORD_MASK (0xffffffffu)

/**
 * @NO{S08E01C05}
 * @def ISP_BUF_CRC_DEAD
 * buffer crc dead value
 */
#define ISP_BUF_CRC_DEAD (0xdeadu)
#define ISP_MAGIC_5000 (5000u)
#define ISP_MAGIC_1000 (1000u)
#define ISP_MAGIC_200 (200u)
#define ISP_MAGIC_32 (32u)
#define ISP_MAGIC_2 (2u)
#define ISP_MAGIC_6 (6u)
#define ISP_MAGIC_40 (40u)
#define ISP_EXPOSURE_WIDTH_12 (12u)
#define ISP_EXPOSURE_WIDTH_24 (24u)
#define ISP_1FFFF_MASK (0x1FFFFu)
/**
 * @NO{S08E01C05}
 * @def ISP_FRAME_TIMESTAMPS
 * one frame timestamps
 */
#define ISP_FRAME_TIMESTAMPS (1066u)
/**
 * @NO{S08E01C05}
 * @def ISP_2FRAME_TIMESTAMPS
 * two frame timestamps
 */
#define ISP_2FRAME_TIMESTAMPS (2132u)

#define ISP_NAME_FORMAT "hb_isp%u"
#define ISP_NAME_LEN 16

#define ISP_FUSA_IRQ_NAME "hb_isp%u_fusa"
#define ISP_FUSA_IRQ_NAME_LEN 13

#define ISP_MAX_DEVICE 1u
#define ISP_3A_VER_LENGTH (100u)
#define DEFAULT_RAW_WIDTH RAW_WIDTH_12

#define ISP_MCFE_INPUT_MASK (0x0000000fu)


/**
 * @NO{S08E01C02}
 * @enum enum_isp_hobot_api_e
 * Describe Define the descriptor of isp some fsms.
 */
typedef enum enum_isp_hobot_api_e {
	ISP_HOBOT_API_PUB_ATTR = 0,
	ISP_HOBOT_API_OUTPUT_ATTR = 1,
	ISP_HOBOT_API_STOP = 2,
	ISP_HOBOT_API_DEINIT = 3,

	ISP_HOBOT_API_BUTT
} isp_hobot_api_e;

/**
 * @NO{S08E01C02}
 * @enum enum_isp_cmd_status_e
 * Describe Define the descriptor of isp fsm status.
 */
typedef enum enum_isp_cmd_status_e {
	ISP_CMD_INACTIVE = 0,
	ISP_CMD_DOING = 1,
	ISP_CMD_DONE = 2,

	ISP_CMD_STATUS_BUTT
} isp_cmd_status_e;

typedef enum enum_isp_tpg_mode_e {
	ISP_TPG_MODE_FLAT_FIELD = 0,
	ISP_TPG_MODE_H_GRADIENT = 1,
	ISP_TPG_MODE_V_GRADIENT = 2,
	ISP_TPG_MODE_V_BARS = 3,
	ISP_TPG_MODE_ARB_RECT = 4,
	ISP_TPG_MODE_RANDOM = 5,

	ISP_TPG_MODE_BUTT
} isp_tpg_mode_e;


/**
 * @NO{S08E01C05}
 * @struct isp_frameid_node_s
 * @brief Define the descriptor of frameid node.
 */
typedef struct isp_frameid_node_s {
	struct list_head list;

	struct frame_id_desc stframid;
} isp_frameid_node_t;

/**
 * @NO{S08E01C05}
 * @struct isp_frameid_s
 * @brief Define the descriptor of isp_frameid_t .
 */
typedef struct isp_frameid_s {
	isp_frameid_node_t idNode[MAX_ISP_FRAME_COUNT_NUM];
	uint32_t u32InputNum;
	uint32_t u32FreeNum;
	struct list_head stInputList;
	struct list_head stFreeList;
} isp_frameid_t;

/**
 * @NO{S08E01C05}
 * @struct isp_frameid_s
 * @brief Define the descriptor of isp_frameid_t .
 */
typedef struct frameid_set_s {
	isp_frameid_t isp_input_frameid;
	struct frame_id_desc fs_start_frameid;
	struct frame_id_desc fe_end_frameid;
	struct frame_id_desc be_start_frameid;
	struct frame_id_desc be_end_frameid;
	struct frame_id_desc be_start_list_frameid;
	struct frame_id_desc last_qbuf_frameid;
} frameid_set_t;

/**
 * @NO{S08E01C02}
 * @struct isp_ctx_s
 * @brief Define the descriptor of isp_ctx_s .
 */
typedef struct isp_ctx_s {
	HB_BOOL slot_init;
	HB_BOOL slot_start;
	HB_BOOL isp_mcfe_start;
	HB_BOOL is_remote; /*HB_TRUE: remote sensor; HB_FALSE: local sensor.*/
	HB_BOOL is_sensor;
	isp_cmd_status_e pub_attr_dealing;
	isp_attr_t isp_attr;
	opt_mode_e run_algo;
	isp_module_ctrl_u unModCtrl;
	isp_module_level_t stModuleLevel;
	isp_cmd_status_e output_attr_dealing;
	isp_ochn_attr_t ochn_attr;
	uint32_t ochn_wstride;
	uint32_t ichn_wstride;
	int32_t ochn_format;
	int32_t ichn_format;
	uint32_t ichn_data_width;
	int32_t cim_format;
	uint32_t cim_wstride;
	uint32_t bind_cim;
	uint32_t cim_channel;
	HB_BOOL alloc_src_flag;
	uint32_t flow_id;

	isp_ichn_attr_t ichn_attr;
	isp_stat_buf_t isp_awb_stat; /** Struct isp_stat_buf_t of awb. */
	isp_stat_buf_t isp_ae_stat; /** Struct isp_stat_buf_t of ae. */
	isp_stat_buf_t isp_ae5bin_stat; /** Struct isp_stat_buf_t of ae5bin. */
	isp_context_buf_t isp_context_buf; /** Struct isp_context_buf_t. */
	isp_stat_buf_t pixel_consistency; /** Struct isp_stat_buf_t of pixel_consistency. */
	isp_cmd_status_e stop_dealing;
	isp_cmd_status_e deinit_dealing;
	void* slot_filp;
	uint32_t fsmgr_status;
	frameid_set_t frameid_sets;
	uint32_t cimdma_crc_value;
	HB_BOOL cimdma_crc_drop;
	uint32_t output_raw_width;
	HB_BOOL not_self_feedback;

	uint32_t loss_interrupt;
	uint32_t crc_dead_count;
	uint32_t fusa_drop_count;
	HB_BOOL mcfe_fusa_occured;
	HB_BOOL isp_cim_stop_state;

#ifdef ISP_DEBUG
	osal_time_t trigger_start_tv;
	osal_time_t be_end_tv;
	int64_t cur_ustime;
	int64_t max_ustime;
	int64_t min_ustime;
	int64_t total_ustime;
	int64_t cnt;
	int64_t avg_ustime;
#endif
	osal_raw_spinlock_t isp_frameid_spinlock;
	osal_mutex_t interrupt_ctx_mutex;
	osal_mutex_t interlock_mutex;

	struct vio_buffer ae_buffer[FIRMWARE_SENSOR_NUMBER][MAX_ISP_STAT_BUF_NUM];
	struct vio_buffer awb_buffer[FIRMWARE_SENSOR_NUMBER][MAX_ISP_STAT_BUF_NUM];
	struct vio_buffer ae5bin_buffer[FIRMWARE_SENSOR_NUMBER][MAX_ISP_STAT_BUF_NUM];
	struct vio_buffer ctx_buffer[FIRMWARE_SENSOR_NUMBER];
	struct vio_buffer pixel_consistency_viobuffer[FIRMWARE_SENSOR_NUMBER][MAX_ISP_STAT_BUF_NUM];

	osal_raw_spinlock_t isp_ctx_work_spinlock;
	isp_context_work_item_t isp_ctx_work_item;
	osal_sem_t interrupt_sem;
	osal_sem_t close_sem;
	osal_sem_t slot_sem;
	uint32_t local_qbuf_cnt;
	uint32_t frame_work_cnt;
	uint32_t interlock_before_cnt; 
	uint32_t interlock_after_cnt; 
} isp_ctx_t;

/**
 * @NO{S08E01C07}
 * @struct isp_attach_cfg_s
 * @brief Define the descriptor of all isp id attach relationship.
 */
typedef struct isp_attach_cfg_s {
	isp_attach_pipe_t logic_attach[ISP_SOC_SLOTS_MAX]; //pipeline_id convert to isp_pipe

	isp_attach_pipe_t pipe_attach[ISP_SOC_SLOTS_MAX]; //isp_pipe convert to pipeline_id

	isp_attach_pipe_t ctx_attach[ISP_IP_MAX][ISP_IP_SLOTS]; //save identity information from vpf
} isp_attach_cfg_t;

typedef struct isp_frame_rate_monitor_s {
	uint64_t input_counter[16]; /* local sensor0~3 frame counter from hw0x00744~0x00750, remote sensor frame counter from sw .*/
	uint64_t slot_mcbe_counter[16]; /* every slot processed by isp pipeline*/
	uint64_t slot_mcfe_counter[16]; /* every slot processed by isp pipeline*/
	uint64_t frame_work_counter[16];

	uint64_t input_frame[16];
	uint64_t slot_mcbe_frame[16];

	uint32_t counter;
	uint32_t active_cnt;
	uint64_t last_slot_mcbe_counter[16];
	uint64_t last_input_counter[16];

	uint64_t stream_output_counter[ISP_MAX_IMAGE_OUTPUT_PLANE]; /*all stream output counter*/
	uint64_t axi_output_counter[ISP_MAX_IMAGE_OUTPUT_PLANE]; /*all axi output counter*/

	uint64_t safety_slot_mcbe_counter; /* 4 safety slots processed by isp hw*/
	uint64_t last_safety_slot_mcbe_counter;
	uint64_t safety_slot_mcbe_frame;
} isp_frame_rate_monitor_t;

typedef struct isp_irq_s {
	int irq_num[MAX_ISP_IRQ_CNT];
	int irq_flags; /**< Kernel IRQ flags. */
	void (*irq_app_handler)(void *ptr); /**< Pointer to user interrupt handler. */
	void *irq_app_param; /**< Param to be passed to #irq_app_handler. */
	irq_status_t irq_request_status; /**< Local to indicate module status. */
	char isp_fusa_irq_name[ISP_FUSA_IRQ_NAME_LEN];
} isp_irq_t;

typedef struct isp_addr_s {
	struct vio_buffer cdma_buffer;
	void *cdma_base_vir;
	u_int64_t cdma_base_phy_u64;
	uint32_t cdma_base_phy_iommu_u32;

	void *cdma_slot_start_vir;

	uint32_t regs_base_phy;
	uint32_t regs_end;
	void *reg_base_vir;

#ifdef ISP_STL
	uint32_t phy_addr_ipe;
	isp_stl_ecc *isp_ipe_vir;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint32_t phy_addr_top;
	isp_stl_ecc *isp_top_vir;
#endif
#endif
} isp_addr_t;

/**
 * @NO{S08E01C02}
 * @struct isp_hw_ctx_s
 * @brief Define the descriptor of  isp hw context param.
 */
typedef struct isp_hw_ctx_s {
	uint32_t hw_id;
	isp_attach_pipe_t *ctx_attach;

	isp_irq_t isp_irq;
	dev_t devno;

	struct isp_subdev src_subdev[ISP_IP_SENSOR_SLOTS];
	struct isp_subdev cap_subdev[ISP_IP_SENSOR_SLOTS];
	struct vio_group_task gtask;
	struct vio_node vnode[ISP_IP_SENSOR_SLOTS];
	struct vpf_device vps_device[2];

	osal_atomic_t isp_open_cnt;
	struct proc_dir_entry *entry;

	struct platform_device *pdev;
	char isp_hw_name[ISP_DEV_NAME_LEN];

	isp_addr_t isp_addr;

	semaphore_t isp_sync_semaphore;
	uint16_t module_id;
	uint16_t fchm_err_code;

#ifdef ISP_STL
	HB_BOOL isp_stl_repeat_frame_en;
	safety_status_e power_bist_status;
	safety_status_e runtime_bist_status;
	aid_mechanism_config_t aid_mec;
	aid_wrapper_config_t aid_wrapper;
	uint32_t handshake_loop;
	HB_BOOL inject_enable;
	osal_raw_spinlock_t spinlock_inject;
	osal_sem_t selftest_sem; /* selftest sem */
#endif

	osal_timer_t timer;

	uint32_t slot_actives;
	isp_frame_rate_monitor_t frame_monitor;
	isp_ctx_t isp_ctx[ISP_IP_SLOTS];
	sched_mode_e sched_mode;
	HB_BOOL sched_mode_inited;
	HB_BOOL isp_tpg_inited;

	osal_raw_spinlock_t isp_work_spinlock;
	isp_work_item_t isp_work_item;
	osal_thread_t isp_fw_interrupt_thread[FIRMWARE_CONTEXT_NUMBER];

	uint8_t last_isp_slot;
	uint32_t isp_blanking;
	osal_thread_t isp_fw_process_thread;

	// ISP global object
	acamera_isp_t acamera_isp;

	struct vio_hw_loading loading;

	osal_sem_t hw_sem;
	osal_sem_t hw_recovery;
	// 2 passthru
	uint32_t dual_passthru_flag;
	uint32_t passthru_main_flow;
	uint32_t passthru_checked_slot;
} isp_hw_ctx_t;

/**
* @NO{S08E01C02}
* Purpose: isp module ctx global parameters for moudle init or exit
* Value: NA
* Range: NA
* Attention: NA
*/
typedef struct isp_fw_ctx_s {
	isp_attach_cfg_t attach;
	isp_hw_ctx_t hw_ctx[ISP_IP_MAX];
	osal_thread_t isp_fw_connections_thread;
	struct vio_version_info isp_ko_version;
	char arm3a_version[ISP_3A_VER_LENGTH];
	osal_sem_t fw_sem;
} isp_fw_ctx_t;

struct application_command_impl_with_id_s {
	uint8_t command_type;
	uint8_t command;
	char *name;
};

struct application_command_impl_with_id_value_s {
	uint32_t value;
	uint8_t direction;
};

extern isp_fw_ctx_t g_isp_fw_ctx;

static inline uint32_t phy_addr_isp(uint32_t hw_id){
	return g_isp_fw_ctx.hw_ctx[hw_id].isp_addr.regs_base_phy;
}

#ifdef ISP_STL
static inline uint32_t isp_ipe_phy_base(uint32_t hw_id){
	return g_isp_fw_ctx.hw_ctx[hw_id].isp_addr.phy_addr_ipe;
}
#endif


static inline uint32_t phy_addr_to_hw_id(uint32_t addr)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint32_t i;

	for (i = 0; i < ISP_IP_MAX; i++) {
		p_hw_ctx = &g_isp_fw_ctx.hw_ctx[i];

		if ((addr >= p_hw_ctx->isp_addr.regs_base_phy)
		     && (addr < (p_hw_ctx->isp_addr.regs_base_phy + LEN_ADDR_ISP))) {
			return i;
		} else if ((addr >= p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32)
			     && (addr < (p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32 + LEN_ADDR_ISP + (FIRMWARE_CONTEXT_NUMBER) * (LEN_ADDR_ISP + LEN_ADDR_META)))) {
			return i;
		} else {
			continue;
		}
	}

	LOG(LOG_ERR, "phy_addr_to_hw_id %#x is wrong ", addr);

	return ISP_IP_MAX;
}


extern int32_t isp_set_cmd_status(uint32_t hw_id, uint32_t isp_pipe, isp_hobot_api_e hobot_api,
				  isp_cmd_status_e isp_cmd_status);
extern int32_t isp_get_cmd_status(uint32_t hw_id, uint32_t isp_pipe, isp_hobot_api_e hobot_api,
				  isp_cmd_status_e *isp_cmd_status);
extern int32_t isp_set_fsmgr_status(uint32_t hw_id, uint32_t isp_pipe, uint32_t event_id);
extern void isp_get_output_frame_id(acamera_isp_ctx_ptr_t p_ictx, struct frame_id_desc *frameid);

extern int32_t isp_all_ctx_init(uint32_t hw_id);
extern int32_t isp_all_ctx_deinit(uint32_t hw_id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
