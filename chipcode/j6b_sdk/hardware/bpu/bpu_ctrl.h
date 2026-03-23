/**
 * @file bpu_ctrl.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_CTRL_H__
#define __BPU_CTRL_H__
#include "bpu_core.h"

/**
 * @enum ctrl_cmd_t
 *
 * @var CTRL_START
 * start value
 * @var CORE_TYPE
 * bpu core type
 * @var SET_CLK
 * set clock freq value
 * @var GET_CLK
 * get working clock freq value
 * @var CTRL_END
 * end value
 */
typedef enum ctrl_cmd_t {
	CTRL_START = 0,
	CORE_TYPE,
	SET_CLK,
	GET_CLK,
	CTRL_END,
} ctrl_cmd_t;

typedef enum {
	TASK_L_RETRY = 0x10000, /**< Retry task process in lower layer */
	TASK_USER_DEFINE, /**< User defined status */
}hb_task_dbg_status_t;

int32_t bpu_core_pend_on(struct bpu_core *core);
int32_t bpu_core_pend_off(struct bpu_core *core);
int32_t bpu_core_is_pending(const struct bpu_core *core);
int32_t bpu_core_clk_on(struct bpu_core *core);
int32_t bpu_core_clk_off(const struct bpu_core *core);
int32_t bpu_core_power_on(struct bpu_core *core);
int32_t bpu_core_power_off(struct bpu_core *core);
int32_t bpu_core_enable(struct bpu_core *core);
int32_t bpu_core_disable(struct bpu_core *core);
int32_t bpu_core_reset(struct bpu_core *core);
void bpu_core_reset_run_task_fifo(struct bpu_core *core);
int32_t bpu_core_process_recover(struct bpu_core *core);
int32_t bpu_core_set_limit(struct bpu_core *core, int32_t limit);
int32_t bpu_core_ext_ctrl(struct bpu_core *core, ctrl_cmd_t cmd, uint64_t *data);
int32_t bpu_core_pm_ctrl(const struct bpu_core *core, uint16_t init, uint16_t ops);
int32_t bpu_core_load_fw(struct bpu_core *core);
void bpu_core_task_event_to_user(struct bpu_core *core, uint64_t task_id, hb_task_dbg_status_t event);

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
int32_t bpu_core_dvfs_register(struct bpu_core *core, const char *name);
void bpu_core_dvfs_unregister(struct bpu_core *core);
int32_t bpu_core_set_freq_level(struct bpu_core *core, int32_t level);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
int32_t bpu_core_raw_set_volt(struct bpu_core *core, int32_t volt);
#else
static inline int32_t bpu_core_dvfs_register(struct bpu_core *core,
		const char *name)
{
	return 0;
}

static inline void bpu_core_dvfs_unregister(struct bpu_core *core)
{
	return;
}

static inline int32_t bpu_core_set_freq_level(struct bpu_core *core,
		int32_t level)
{
	static uint32_t cnt;
	if (cnt++ % 10U == 0U)
		osal_pr_err("BPU:Not support change freq level\n");
	return 0;
}
#endif

#endif
