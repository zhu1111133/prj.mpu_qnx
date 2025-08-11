/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VPU_PRIO_H
#define HOBOT_VPU_PRIO_H

#include "osal.h"
#ifdef __linux__
#include <linux/types.h>
#else
#include "linux_compat/types.h"
#endif
#include "hobot_vpu_utils.h"

#define MAX_CMD_IN_PROCESS		2
#define MAX_CMDS_IN_TASK		(MAX_CMD_IN_PROCESS+1)
#define MAX_DISPLAY_CMDS_STORE		5
#define INVALID_INSTANCE_ID		(-1)
#define INVALID_CMD_SLOT_ID		(-1)
#define PROCESS_SLOTS_FULL		((1UL << (uint32_t)MAX_CMD_IN_PROCESS) - 1UL)
#define MAX_DEBOUNCE_OLD_COMMAND 	(5U)	// CommandQueue Depth + 1

typedef enum mc_video_cmd_prio {
	PRIO_0,
	PRIO_1,
	PRIO_2,
	PRIO_3,
	PRIO_4,
	PRIO_5,
	PRIO_6,
	PRIO_7,
	PRIO_8,
	PRIO_9,
	PRIO_10,
	PRIO_11,
	PRIO_12,
	PRIO_13,
	PRIO_14,
	PRIO_15,
	PRIO_16,
	PRIO_17,
	PRIO_18,
	PRIO_19,
	PRIO_20,
	PRIO_21,
	PRIO_22,
	PRIO_23,
	PRIO_24,
	PRIO_25,
	PRIO_26,
	PRIO_27,
	PRIO_28,
	PRIO_29,
	PRIO_30,
	PRIO_31,
	MAX_PRIO_32,
} mc_video_cmd_prio_t;

enum CMD_STATE {
	CMD_REQUEST, CMD_PROCESS, CMD_DONE, CMD_REPORT, CMD_STATE_MAX
};
struct cmd_info {
	int32_t inst;
	int32_t prio;
	int32_t seq_no;
	int32_t slot_id;
	uint64_t pts[CMD_STATE_MAX];
	uint64_t schedule_cost;
	uint64_t hw_process_cost;
	uint64_t report_cost;
};

struct cmd_handle {
	struct cmd_info info;
	osal_list_head_t list;
};

enum TASK_TYPE {
	TASK_TYPE_NORMAL, TASK_TYPE_REALTIME, TASK_TYPE_MAX
};
enum TASK_EVENT {
	TASK_EVENT_NONE, TASK_EVENT_PICK, TASK_EVENT_QUIT, TASK_EVENT_DEBOUNCE, TASK_EVENT_MAX
};

struct task_sched_context {
	int32_t inst_idx;
	int32_t static_prio;
	int32_t type;
	uint64_t expect_hw_process_cost;

	void *vpq;
	struct work_struct sched_work;
	enum TASK_EVENT event;
	osal_waitqueue_t event_wq;

	uint32_t debounce_old_cmd_cnt;
	uint32_t ignore_old_interrupt;
	struct cmd_handle cmds[MAX_CMDS_IN_TASK];
	osal_list_head_t cmd_pool;
	osal_list_head_t report_cmds_list;

	osal_spinlock_t task_lock;
	int32_t total_cmd[CMD_STATE_MAX];
	uint64_t avg_process_time;	/* cmd request-->reported */
	uint64_t total_process_time;
	struct cmd_handle display_cmds[MAX_DISPLAY_CMDS_STORE];
	osal_list_head_t display_cmds_list;
};

enum PRIO_QUEUE_STATE {
	PRIO_QUEUE_STATE_OFF,
	PRIO_QUEUE_STATE_RUNNING,
	PRIO_QUEUE_STATE_SWITCH_OFF,
};

typedef struct hb_vpu_prio_queue {
	osal_spinlock_t vpq_lock;
	uint64_t vpq_bitmap[TASK_TYPE_MAX];
	enum PRIO_QUEUE_STATE dyn_state;
	/* ignore the old cmd before switchon */
	uint64_t debounce_done_bitmap;
	struct workqueue_struct *sched_workq;
	struct task_sched_context task_ctx[MAX_NUM_VPU_INSTANCE];

	uint32_t runable_cmds_count;
	osal_list_head_t runable_cmds_list;
	osal_list_head_t rt_runable_cmds_list;

	uint64_t process_time_limit;
	uint64_t remain_process_time;
	uint64_t last_pick_rtcmd_pts;
	// update when pick cmd, and clear when fetech interrupt.
	uint64_t process_slots_bitmap;
	int32_t inst_in_process_slot[MAX_CMD_IN_PROCESS];
	osal_list_head_t process_cmds_list;
} hb_vpu_prio_queue_t;


int32_t vpu_prio_init(hb_vpu_dev_t *dev);
int32_t vpu_prio_register_instance(hb_vpu_dev_t *dev, int32_t inst, int32_t prio);
int32_t vpu_prio_update_expect_process(hb_vpu_dev_t *dev, int32_t inst, hb_vpu_status_info_t *status);
int32_t vpu_prio_unregister_instance(hb_vpu_dev_t *dev, int32_t inst);
int32_t vpu_prio_set_enc_dec_pic(struct file *filp, hb_vpu_dev_t *dev, u_long arg);
int32_t vpu_prio_finish_process_cmd(hb_vpu_dev_t *dev, int32_t inst, uint32_t intr_reason);
int32_t vpu_prio_free_process_slot(hb_vpu_dev_t *dev, int32_t inst, uint32_t intr_reason);
void vpu_prio_deinit(hb_vpu_dev_t *dev);
#endif
