/**
 * @file bpu_ctrl.c
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu: " fmt
#ifdef __linux__
#include <asm/delay.h>
#include <linux/clk.h>
#include <linux/reset.h>
#include <linux/clk-provider.h>
#include <linux/regulator/consumer.h>
#include <linux/hwspinlock.h>
#include <linux/delay.h>
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
#include <linux/devfreq_cooling.h>
#endif
#include <linux/pm_runtime.h>
#endif
#include "bpu_notify.h"
#include "bpu_ctrl.h"

/* Use for diagnose report payload code */
#define DIAG_ID	205


static int32_t bpu_core_set_clkrate(struct bpu_core *core, uint64_t rate);

/**
 * @brief Get the bpu core type
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return bpu core type
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t bpu_core_type(struct bpu_core *core)
{
	uint64_t flags;
	int32_t ret;

	if (core == NULL) {
		bpu_pr_err("BPU Core TYPE on invalid core!\n");
		return 0;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd!= NULL) {
			ret = core->hw_io->ops.cmd(&core->inst, (uint32_t)TYPE_STATE, 0);
			if (ret < 0) {
				bpu_dev_err(core, "Get Invalid Core Type!\n");
				ret = (int32_t)CORE_TYPE_UNKNOWN;
			}
		} else {
			ret = (int32_t)CORE_TYPE_ANY;
		}
	} else {
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		ret = (int32_t)CORE_TYPE_UNKNOWN;
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return (uint64_t)ret;
}

/**
 * @NO{S04E02C01I}
 * @brief Pending the bpu core to not process task
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_pend_on(struct bpu_core *core)
{
	if (core == NULL) {
		bpu_pr_err("BPU:Pend on invalid core!\n");
		return -EINVAL;
	}

	osal_atomic_set(&core->pend_flag, 1);

	return 0;
}
EXPORT_SYMBOL(bpu_core_pend_on);

/**
 * @NO{S04E02C01I}
 * @brief Not pend the bpu core which pend before to process task
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_pend_off(struct bpu_core *core)
{
	if (core == NULL) {
		bpu_pr_err("BPU:Pend off invalid core!\n");
		return -EINVAL;
	}

	osal_atomic_set(&core->pend_flag, 0);
	bpu_prio_trig_out(core->prio_sched);

	return 0;
}
EXPORT_SYMBOL(bpu_core_pend_off);

/**
 * @brief check if the bpu core is pending now
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return the pending status
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_is_pending(const struct bpu_core *core)
{
	if (core == NULL) {
		bpu_pr_err("BPU:Check invalid core!\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
	return osal_atomic_read((osal_atomic_t *)&core->pend_flag);
}

/**
 * @brief get bpu update state
 *
 * @param[in] core: bpu core struct pointer
 * @param[out] state: bpu state
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hw_io_update_state(struct bpu_core *core, int32_t *state)
{
	int32_t ret = -1;
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			*state = core->hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
			ret = 0;
		}
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return ret;
}

/**
 * @brief get bpu work state
 *
 * @param[in] core: bpu core struct pointer
 * @param[out] state: bpu state
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hw_io_work_state(struct bpu_core *core, int32_t *state)
{
	int32_t ret = -1;
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			(void)core->hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
			*state = core->hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0);
			ret = 0;
		}
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return ret;
}

/**
 * @brief use to wait bpu leisure (task in hwfifo done,
 * 		and pending new task to hwfifo, if can wait to
 * 		leisure, timeout is jiffes)
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] timeout: wait timeout jiffes
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_pend_to_leisure(struct bpu_core *core, int32_t timeout)
{
	int32_t pre_state = 0, state;
	int32_t ret;

	ret = bpu_core_pend_on(core);
	if (ret != 0) {
		bpu_dev_err(core, "Pend on to leisure fail!\n");
		return -EINVAL;
	}

	while (core->running_task_num > 0) {
		ret = hw_io_update_state(core, &pre_state);
		if ((ret == 0) && (pre_state == 0)) {
			break;
		}

		if (timeout > 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
			if (osal_complete_wait_uninterruptible_timeout(
					&core->no_task_comp, (uint64_t)timeout) == 0) {
				ret = hw_io_work_state(core, &state);
				if ((ret == 0) && (state == pre_state)) {
					/* if states between wait are same, break to not wait*/
					break;
				}
				core->running_task_num--;
			}
		} else {
			osal_complete_wait_interruptible(&core->no_task_comp);
		}
	}

	return ret;
}

/**
 * @brief enable bpu clock
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] clock: bpu clock
 * @param[in] clk_index: bpu clock index
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_clk_on(struct bpu_core *core, struct clk *clock, int32_t clk_index)
{
	int32_t ret;

	if (clock == NULL) {
		return 0;
	}

	if (__clk_is_enabled(clock)) {
		return 0;
	}

	ret = clk_prepare_enable(clock);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core[%d] clk[%d] enable failed\n",
					core->index, clk_index);
	}

	return ret;
}

/**
 * @brief enable bpu clock
 *
 * @param[in] clock: bpu clock
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_clk_off(struct clk *clock)
{
	if (clock == NULL) {
		return;
	}

	if (!__clk_is_enabled(clock)) {
		return;
	}

	clk_disable_unprepare(clock);
}

/**
 * @NO{S04E02C01I}
 * @brief enable the clock which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_clk_on(struct bpu_core *core)
{
	int32_t i;
	int32_t ret = 0;
	struct clk *clock;
	struct bpu_clocks *bpu_clks;

	if (core == NULL) {
		bpu_pr_err("To Clock on Invalid BPU Core\n");
		return -1;
	}

	bpu_clks = &core->clks;

	for (i = 0; i < 6; i++) {
		clock = bpu_clks->clks[i];
		ret = bpu_clk_on(core, clock, i);
		if (ret != 0) {
			return ret;
		}
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_clk_on);

/**
 * @NO{S04E02C01I}
 * @brief disable the clock which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_clk_off(const struct bpu_core *core)
{
	int32_t i;
	struct clk *clock;

	if (core == NULL) {
		bpu_pr_err("To Clock on Invalid BPU Core\n");
		return -1;
	}

	for (i = 0; i < 6; i++) {
		clock = core->clks.clks[i];
		bpu_clk_off(clock);
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_clk_off);

/**
 * @NO{S04E02C01I}
 * @brief enable the power which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_power_on(struct bpu_core *core)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("To power on Invalid BPU Core\n");
		return ret;
	}

#if defined(__linux__) || (defined(__QNX__) && defined(CONFIG_PM_READY))
	if (core->regu != NULL) {
		ret = regulator_enable(core->regu);
		if (ret != 0) {
			bpu_dev_err(core,
					"bpu core[%d] enable error\n", core->index);
		}
	}
#endif

	ret = bpu_core_pm_ctrl(core, 0, 1);
	if (ret < 0) {
		bpu_dev_err(core,
				"bpu core[%d] pm enable error\n", core->index);
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_power_on);

/**
 * @NO{S04E02C01I}
 * @brief disable the power which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_power_off(struct bpu_core *core)
{
	int32_t ret = 0;

	if (core == NULL) {
		return ret;
	}

	ret = bpu_core_pm_ctrl(core, 0, 0);
	if (ret < 0) {
		bpu_dev_err(core,
				"bpu core[%d] pm disable error\n", core->index);
	}

#if defined(__linux__) || (defined(__QNX__) && defined(CONFIG_PM_READY))
	if (core->regu != NULL) {
		ret = regulator_disable(core->regu);
		if (ret != 0) {
			bpu_dev_err(core,
					"bpu core[%d] regulator disable failed\n",
					core->index);
		}
	}
#endif

	return ret;
}
EXPORT_SYMBOL(bpu_core_power_off);

/**
 * @NO{S04E02C01I}
 * @brief enable and init bpu core hardware
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_enable(struct bpu_core *core)
{
	int32_t err, ret;
	struct bpu_hw_io_t *core_hw_io;

	if (core == NULL) {
		bpu_pr_err("BPU:Enable invalid core!\n");
		return -EINVAL;
	}
	core_hw_io = core->hw_io;

	if (core->hw_enabled > 0u) {
		return 0;
	}

#ifdef CONFIG_X3_BPU
	pm_qos_add_request(&core->pm_qos_req, PM_QOS_DEVFREQ, 10000);
#endif
	bpu_core_config_fw_range(core);

	if (core_hw_io != NULL) {
		if (core_hw_io->ops.enable != NULL) {
			ret = core_hw_io->ops.enable(&core->inst);
		} else {
			ret = bpu_core_power_on(core);
			ret += bpu_core_clk_on(core);
		}
	} else {
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		ret = -EINVAL;
	}

	if (ret < 0) {
		bpu_dev_err(core, "BPU Core HW IO enable failed!\n");
		return ret;
	}

	core->last_err_point = 0;
#ifdef __linux__
	enable_irq(core->irq);
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	InterruptUnmask(0, core->irq);
#endif
	core->hw_enabled = 1;

	bpu_core_resume_debug(core);

	err = bpu_core_pend_off(core);
	if (err != 0) {
		bpu_dev_err(core, "Pend off for Disable core failed!\n");
		return err;
	}

	bpu_prio_plug_in(core->prio_sched);
#ifdef __linux__
	(void)bpu_notifier_notify((uint64_t)POWER_ON, (void *)&core->index);
#endif

	return ret;
}
EXPORT_SYMBOL(bpu_core_enable);

/**
 * @brief plug out the bpu core for not process task
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_plug_out(struct bpu_core *core)
{
	int32_t tmp_work_state = 1;
	uint64_t flags;
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("BPU:Disable invalid core!\n");
		return -EINVAL;
	}

	if (core->hotplug > 0u) {
		/*
		 * if need support hotplug on/off, before real
		 * disable, need wait the prio task fifos empty
		 */
		do {
			ret = bpu_prio_wait_empty(core->prio_sched, HZ);
			osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
			if (core->hw_io != NULL) {
				if (core->hw_io->ops.cmd != NULL) {
					tmp_work_state = core->hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0);
				}
			} else {
				tmp_work_state = 0;
			}
			osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
		/* if core not work, can exit waiting */
		} while ((ret != 0) && (tmp_work_state > 0));
	}

	return ret;
}

/**
 * @brief disable bpu core instance
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t bpu_core_hw_io_disable(struct bpu_core *core)
{
	int32_t ret;

	if (core->hw_io == NULL) {
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		return -1;
	}

	if (core->hw_io->ops.disable != NULL) {
		ret = core->hw_io->ops.disable(&core->inst);
#ifdef __linux__
		if (in_atomic() == true) {
#endif
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			osal_mdelay((uint64_t)core->power_delay);
#ifdef __linux__
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			osal_msleep((uint64_t)core->power_delay);
		}
#endif
	} else {
		ret = bpu_core_clk_off(core);
		ret += bpu_core_power_off(core);
	}

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief disable and deinit bpu core hardware
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_disable(struct bpu_core *core)
{
	int32_t err, ret;

	if (core == NULL) {
		bpu_pr_err("BPU:Disable invalid core!\n");
		return -EINVAL;
	}
	if (core->hw_enabled == 0u) {
		return 0;
	}

#ifdef __linux__
	(void)bpu_notifier_notify((uint64_t)POWER_OFF, (void *)&core->index);
#endif

	bpu_prio_plug_out(core->prio_sched);
	ret = bpu_core_plug_out(core);
	if (ret != 0) {
		bpu_prio_plug_in(core->prio_sched);
		bpu_dev_err(core, "Try to pre Plugout core failed!\n");
		return ret;
	}

	core->hw_enabled = 0;
	/*
	 * need wait running task task done to prevent
	 * BPU or system problem
	 */
	ret = bpu_core_pend_to_leisure(core, HZ);
	if (ret != 0) {
		bpu_dev_err(core, "Pend for Disable core failed!\n");
		return ret;
	}
#ifdef __QNX__
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	InterruptMask(0, core->irq);
#else
	disable_irq(core->irq);
#endif

	ret = bpu_core_hw_io_disable(core);
	if (ret != 0) {
		return ret;
	}

	err = bpu_core_pend_off(core);
	if (err != 0) {
		bpu_dev_err(core, "Pend off for Disable core failed!\n");
		return err;
	}
#ifdef CONFIG_X3_BPU
	pm_qos_remove_request(&core->pm_qos_req);
#endif

	return ret;
}
EXPORT_SYMBOL(bpu_core_disable);

/**
 * @NO{S04E02C01I}
 * @brief reset bpu bpu core running task fifo
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_reset_run_task_fifo(struct bpu_core *core)
{
	uint64_t flags;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	int32_t i;

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < BPU_MAX_ID_NUM; i++) {
		if (core->run_task_buf[i].info.id != 0u) {
			osal_list_del((osal_list_head_t *)(&core->run_task_buf[i]));
			core->run_task_buf[i].info.id = 0;
			osal_spin_unlock_irqrestore(core_spin_lock, &flags);
			bpu_task_clear(&core->run_task_buf[i]);
			osal_spin_lock_irqsave(core_spin_lock, &flags);
		}
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);
}
EXPORT_SYMBOL(bpu_core_reset_run_task_fifo);

/**
 * @brief reset bpu core instance
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_check_hw_io_reset(struct bpu_core *core)
{
	uint64_t flags;
	int32_t ret = -1;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;

	bpu_core_reset_run_task_fifo(core);
	osal_fifo_reset(&core->done_task_fifo);

	osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.reset != NULL) {
			osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
			ret = core->hw_io->ops.reset(&core->inst);
			osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
		}
	}
	osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);

	return ret;
}

/**
 * @brief hardware bpu core reset
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_ctrl_reset(struct bpu_core *core)
{
	int32_t ret;

	if (core->rst != NULL) {
		ret = reset_control_assert(core->rst);
		if (ret < 0) {
			bpu_dev_err(core, "bpu core reset assert failed\n");
			return ret;
		}
		osal_udelay(1);
		ret = reset_control_deassert(core->rst);
		if (ret < 0) {
			bpu_dev_err(core, "bpu core reset deassert failed\n");
			return ret;
		}
	}

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief reset bpu core hardware, Reset bpu core hardware dependence and
 * 			necessary software resources related to hardware
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_reset(struct bpu_core *core)
{
	int32_t ret;

	if (core == NULL) {
		bpu_pr_err("BPU:Reset invalid core!\n");
		return -EINVAL;
	}

	/* if hw io reset success, no need do normal reset */
	ret = bpu_core_check_hw_io_reset(core);
	if (ret == 0) {
		return ret;
	}

	ret = bpu_core_disable(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core %d disable failed\n", core->index);
	}

	ret = bpu_core_enable(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core %d enable failed\n", core->index);
	}

	return bpu_ctrl_reset(core);
}
EXPORT_SYMBOL(bpu_core_reset);

/**
 * @NO{S04E02C01I}
 * @brief Report bpu task event trigger to user
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task_id: task id
 * @param[in] event: report event
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_task_event_to_user(struct bpu_core *core, uint64_t task_id, hb_task_dbg_status_t event)
{
	osal_spinlock_t *user_spin_lock;
	struct bpu_user *tmp_user;
	struct bpu_task *tmp_task;
	struct user_bpu_task tmp_task_info;
	uint64_t flags;

	if ((core == NULL) || (task_id >= BPU_MAX_ID_NUM)) {
		return;
	}

	user_spin_lock = &core->host->user_spin_lock;

	tmp_task = &core->run_task_buf[task_id];

	if ((tmp_task->info.id != task_id) || (task_id == 0u)) {
		dev_info(core->dev, "task(%lld) may has been done when report event(0x%x)\n", task_id, (uint32_t)event);
		return;
	}

	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
	tmp_task_info = tmp_task->info;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
	tmp_task_info.run_c_mask = ((uint64_t)0x1 << (uint32_t)core->index);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
	tmp_task_info.status = (uint64_t)event;
	osal_spin_lock_irqsave(user_spin_lock, &flags);
	tmp_user = bpu_get_user(tmp_task, &core->user_list);
	if (tmp_user != NULL) {
		/* There is no space, drop one */
		if ((osal_fifo_avail(&tmp_user->done_task_fifo) >= (uint32_t)sizeof(tmp_task_info)) && (tmp_user->is_alive > 0u)) {
			(void)osal_fifo_in(&tmp_user->done_task_fifo, &tmp_task_info, (uint32_t)sizeof(tmp_task_info));
#ifdef __QNX__
			os_poll_wait_wake((os_poll_wait_t *)&tmp_user->notify);
#else
			osal_wake_up(&tmp_user->poll_wait);
#endif
		}
	}
	osal_spin_unlock_irqrestore(user_spin_lock, &flags);

}
EXPORT_SYMBOL(bpu_core_task_event_to_user);

/**
 * @brief recover bpu task
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] tmp_bpu_task: bpu task struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_task_recover(struct bpu_core *core, struct bpu_task *tmp_bpu_task)
{
	int32_t ret;
	int32_t core_index;
	bpu_hw_ops_t *hw_io_ops;
	bpu_core_hw_inst_t *inst;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;

	core_index = core->index;

	bpu_core_task_event_to_user(core, tmp_bpu_task->info.id, TASK_L_RETRY);

	osal_spin_lock(hw_io_spin_lock);
	if (core->hw_io != NULL) {
		hw_io_ops = &core->hw_io->ops;
		inst = &core->inst;
		if ((hw_io_ops->write_task != NULL) && (tmp_bpu_task->task_data != NULL)) {
			ret = hw_io_ops->write_task(inst, tmp_bpu_task, 0);
			if (ret < 0) {
				osal_spin_unlock(hw_io_spin_lock);
				bpu_dev_err(core, "TO recovery bpu core%d failed\n", core_index);
				return ret;
			}
		}
	}
	osal_spin_unlock(hw_io_spin_lock);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief recover bpu running tasks, sometime bpu core hardware
 * 			need recovery task which runs before(hung or resume)
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_process_recover(struct bpu_core *core)
{
	struct bpu_task *tmp_task, *tmp_task_next;
	osal_spinlock_t *core_spin_lock;
	uint64_t flags;
	int32_t prio_num;
	int32_t ret;
	int32_t i;

	if (core == NULL) {
		bpu_pr_err("TO recovery no bpu core\n");
		return -ENODEV;
	}

	core_spin_lock = &core->spin_lock;

	dev_info(core->dev, "TO recovery bpu core%d\n", core->index);
	if (core->fifo_created == 0U) {
		return 0;
	}

	prio_num = BPU_CORE_PRIO_NUM(core);
	osal_spin_lock_irqsave(core_spin_lock, &flags);
	for (i = (int32_t)prio_num - 1; i >= 0; i--) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(tmp_task, tmp_task_next, &core->run_task_list[i], list) {
			ret = bpu_task_recover(core, tmp_task);
			if (ret != 0) {
				continue;
			}
		}
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	return 0;
}
EXPORT_SYMBOL(bpu_core_process_recover);

/**
 * @brief set bpu core clock rate, which will stop hardware task process
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] rate: target clock rate
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_set_clk(struct bpu_core *core, uint64_t rate)
{
	uint64_t flags;
	int32_t err, ret;
	struct device *dev = core->dev;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	struct bpu_hw_io_t *core_hw_io = core->hw_io;

	ret = bpu_core_pend_to_leisure(core, HZ);
	if (ret != 0) {
		dev_err(dev, "Pend for core clk change failed!\n");
		return ret;
	}

	/*
	 * set clock must use special timing and step
	 * or else some unknown exceptions will appear
	 */
	ret = bpu_core_pm_ctrl(core, 0, 1);
	if (ret >= 0) {
		osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
		if (core_hw_io != NULL) {
			if (core_hw_io->ops.set_clk != NULL) {
				ret = core_hw_io->ops.set_clk(&core->inst, rate);
			} else {
				osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
				ret = bpu_core_set_clkrate(core, rate);;
				osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
			}
		} else {
			osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
			ret = bpu_core_set_clkrate(core, rate);;
			osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
		}
		osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);

		bpu_core_pm_ctrl(core, 0, 0);
	}

	if (ret != 0) {
		dev_err(dev, "BPU Core set clk to %lld failed!\n", rate);
	}

	err = bpu_core_pend_off(core);
	if (err != 0) {
		dev_err(dev, "Pend off from core clk change failed!\n");
		return err;
	}

	return ret;
}

/**
 * @brief get the bpu core working rate
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return now bpu core working clock rate
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
static uint64_t bpu_core_get_clk(const struct bpu_core *core)
{
	long unsigned int rate;

	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core get clk!\n");
		return 0;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	int32_t ret;
	ret = core->dvfs->perf_ops->freq_get(core->dvfs->ph, core->dvfs->domain_id, &rate, false);
	if (ret != 0) {
		return 0;
	}
#else
	rate = clk_get_rate(core->clks.clks[0]); //mclk
#endif

	return (uint64_t)rate;
}
#endif

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
uint64_t bpu_core_get_clk(const struct bpu_core *core)
{
	long unsigned int rate = 0;
	FILE *fp;
	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core get clk!\n");
		return 0;
	}

#if SOC_J6 && defined(CONFIG_PM_DEVFREQ)
	ret = core->dvfs->perf_ops->freq_get(core->dvfs->ph,
			core->dvfs->domain_id, &rate, false);
	if (ret != 0) {
		return 0;
	}
#else
	fp = fopen("/sys/kernel/debug/scmi/perf_bpu0", "r");
	if (fp == NULL) {
		bpu_pr_err("Open BPU Get Unknown error4\n");
		return 0;
	}

	if (fscanf(fp, "%ld", &rate) != 1) {
		(void)fclose(fp);
		bpu_pr_err("Open BPU Get Unknown error5\n");
		return 0;
	}

	(void)fclose(fp);
	osal_pr_debug("bpu rate = %ld\n", rate);
#endif

	return (uint64_t)rate;
}
#endif

/**
 * @NO{S04E02C01I}
 * @brief bpu core extend control, interface for some extend bpu core control
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] cmd: control command
 * @param[in] data: data related to the command
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_ext_ctrl(struct bpu_core *core, ctrl_cmd_t cmd, uint64_t *data)
{
	int32_t ret;

	if ((core == NULL) || (data == NULL)) {
		bpu_pr_err("BPU:Invalid core/data!\n");
		return -EINVAL;
	}

	if (cmd == CORE_TYPE) {
		*data = bpu_core_type(core);
		return 0;
	}

	if (cmd == SET_CLK) {
		ret = bpu_core_set_clk(core, *data);
		if (ret != 0) {
			bpu_dev_err(core, "set core clk fail\n");
		}
		return ret;
	}

	if (cmd == GET_CLK) {
		if (core->hw_enabled == 0u) {
			*data = 0u;
		} else {
			*data = bpu_core_get_clk(core);
		}
		return 0;
	}

	bpu_dev_err(core, "Invalid core cmd!\n");

	return -EINVAL;
}
EXPORT_SYMBOL(bpu_core_ext_ctrl);

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
#ifndef SOC_J6
/**
 * @brief set bpu core power voltage
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] volt: target power voltage
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_raw_set_volt(struct bpu_core *core, int32_t volt)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("Set invalid bpu core voltage!\n");
		return -ENODEV;
	}

	if (volt <= 0) {
		bpu_dev_err(core, "Set invalid value bpu core voltage!\n");
		return -EINVAL;
	}

	if (core->regu != NULL) {
		ret = regulator_set_voltage(core->regu, volt, INT_MAX);
		if (ret != 0) {
			bpu_dev_err(core, "Cannot set voltage %u uV\n", volt);
		}
	}

	return ret;
}

/**
 * @brief set bpu core power voltage, which will stop hardware task process
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] volt: target power voltage
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_set_volt(struct bpu_core *core, int32_t volt)
{
	uint64_t flags;
	int32_t err, ret;

	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core set volt!\n");
		return -EINVAL;
	}

	if (volt == 0) {
		ret = bpu_core_disable(core);
		if (ret != 0) {
			bpu_dev_err(core, "Diable bpu core%d set volt!\n", core->index);
			return ret;
		}
	}

	ret = bpu_core_pend_to_leisure(core, HZ);
	if (ret != 0) {
		bpu_dev_err(core, "Pend for core volt change failed!\n");
		return ret;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.set_volt != NULL) {
			ret = core->hw_io->ops.set_volt(&core->inst, volt);
		} else {
			ret = bpu_core_raw_set_volt(core, volt);
		}
	} else {
		ret = bpu_core_raw_set_volt(core, volt);
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	err = bpu_core_pend_off(core);
	if (err != 0) {
		bpu_dev_err(core, "Pend off from core volt change failed!\n");
		return err;
	}

	return ret;
}
#endif

/**
 * @brief bind set power voltage and clock rate for bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] target_rate: clock rate
 * @param[in] target_volt: power voltage
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_bind_set_rate_volt(struct bpu_core *core,
		uint64_t target_rate, uint64_t target_volt)
{
	int32_t err = 0;

	err = bpu_core_set_clk(core, target_rate);
	if (err != 0) {
		bpu_dev_err(core, "Cannot set frequency %llu (%d)\n",
				target_rate, err);
		return err;
	}

#ifndef SOC_J6
	if (core->dvfs->rate == target_rate) {
		if (core->dvfs->volt != target_volt) {
			err = bpu_core_set_volt(core, (int32_t)target_volt);
			if (err != 0) {
				bpu_dev_err(core, "Cannot set voltage %llu uV\n",
						target_volt);
				return err;
			}
			core->dvfs->volt = target_volt;
			return err;
		}
	} else {
		/*
		 * To higher rate: need set volt first
		 * To lower rate: need set rate first
		 */
		if (core->dvfs->rate < target_rate) {
			err = bpu_core_set_volt(core, (int32_t)target_volt);
			if (err != 0) {
				bpu_dev_err(core, "Cannot set voltage %llu uV\n",
						target_volt);
				return err;
			}
		}

		err = bpu_core_set_clk(core, target_rate);
		if (err != 0) {
			bpu_dev_err(core, "Cannot set frequency %llu (%d)\n",
					target_rate, err);
			err = bpu_core_set_volt(core, (int32_t)core->dvfs->volt);
			if (err != 0) {
				bpu_dev_err(core, "Recovery to old volt failed\n");
			}
			return err;
		}

		if (core->dvfs->rate > target_rate) {
			err = bpu_core_set_volt(core, (int32_t)target_volt);
			if (err != 0) {
				bpu_dev_err(core, "Cannot set vol %llu uV\n", target_volt);
				return err;
			}
		}

		core->dvfs->rate = target_rate;
		core->dvfs->volt = target_volt;
	}
#else
		core->dvfs->rate = target_rate;
#endif
	return err;
}

/**
 * @brief linux dvfs set freq callback
 *
 * @param[in] dev: linux device pointer
 * @param[in] freq: to set clock freq
 * @param[in] flags: dvfs flags
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_set_freq(struct device *dev, unsigned long *freq, u32 flags)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct dev_pm_opp *opp;
	uint64_t rate, target_rate;
	uint64_t target_volt;
	int32_t err;

	opp = devfreq_recommended_opp(dev, freq, flags);
	if (IS_ERR(opp)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
		err = (int32_t)PTR_ERR(opp);
		return err;
	}
	rate = dev_pm_opp_get_freq(opp);
	target_volt = dev_pm_opp_get_voltage(opp);

	target_rate = (uint64_t)clk_round_rate(core->clks.clks[0], rate);
	if (target_rate <= 0u) {
		target_rate = rate;
	}

	err = bpu_core_bind_set_rate_volt(core, target_rate, target_volt);
	if (err != 0) {
		bpu_dev_err(core, "Cannot set freq\n");
	}
	dev_pm_opp_put(opp);

	return err;
}

/**
 * @brief linux dvfs get freq callback
 *
 * @param[in] dev: linux device pointer
 * @param[out] freq: to store clock freq
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_get_freq(struct device *dev, unsigned long *freq)
{
	int32_t ret;
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

	if (core != NULL) {
		if (core->dvfs != NULL) {
			ret = pm_runtime_resume_and_get(dev);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
				bpu_dev_err(core, "pm runtime resume and get sync failed\n");
				return ret;
			}
			core->dvfs->rate = bpu_core_get_clk(core);
			*freq = core->dvfs->rate;
			pm_runtime_put_sync(dev);
		}
	}

	return 0;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/**
 * @brief init bpu core scmi device
 *
 * @param[in] dev: scmi device
 * @param[in] data: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_init_sdev(struct device *dev, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core_dvfs *dvfs = (struct bpu_core_dvfs *)data;
	struct scmi_device *ch_sdev =
		container_of(dev, struct scmi_device, dev);
	const struct scmi_handle *handle;
	struct device *dvfs_dev = dvfs->dev;
	int32_t domain_id;

	if (ch_sdev->protocol_id != (uint8_t)SCMI_PROTOCOL_PERF) {
		return 0;
	}

	dvfs->sdev = ch_sdev;
	handle = dvfs->sdev->handle;
	if (handle == NULL) {
		dev_err(dvfs_dev, "failed to get scmi devfreq handle\n");
		return -ENODEV;
	}
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	dvfs->perf_ops = handle->devm_protocol_get(
			dvfs->sdev, SCMI_PROTOCOL_PERF, &dvfs->ph);
	if (IS_ERR(dvfs->perf_ops)) {
		dev_err(dvfs_dev, "failed to get scmi devfreq ops\n");
		return (int32_t)PTR_ERR(dvfs->perf_ops);
	}

	domain_id = dvfs->perf_ops->device_domain_id(dvfs_dev);
	dvfs->domain_id = domain_id;
	if (domain_id < 0) {
		dev_err(dvfs_dev, "Cannot get domain id with %d\n", domain_id);
		return domain_id;
	}

	return 0;
}

/**
 * @brief init bpu core scmi device for each child
 *
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_init_scmidev(struct bpu_core_dvfs *dvfs)
{
	struct device_node *scmi_node;
	struct platform_device *scmi_pdev;

	scmi_node = of_find_node_by_name(NULL, "scmi");
	if (scmi_node == NULL) {
		pr_err("No scmi description\n");
		return -ENODEV;
	}

	scmi_pdev = of_find_device_by_node(scmi_node);
	if (scmi_pdev == NULL) {
		pr_err("failed to find %s pdev\n", scmi_node->name);
		return -ENODEV;
	}

	device_for_each_child(&scmi_pdev->dev, (void *)dvfs, bpu_core_dvfs_init_sdev);

	return 0;
}

/**
 * @brief init bpu core dvfs operating performance points
 *
 * @param[in] dev: scmi device
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_opp_init(struct device *dev,
		struct bpu_core_dvfs *dvfs)
{
	int32_t ret;
	int32_t nr_opp;

	nr_opp = dev_pm_opp_get_opp_count(dev);
	if (nr_opp > 0) {
		return 0;
	}

	ret = dvfs->perf_ops->device_opps_add(dvfs->ph, dev);
	if (ret) {
		dev_err(dev,
				"failed to add opps to the device with %d\n",
				ret);
		return ret;
	}

	nr_opp = dev_pm_opp_get_opp_count(dev);
	if (nr_opp <= 0) {
		dev_err(dev, "%s: No OPPs for this device: %d\n",
				__func__, nr_opp);
		return -ENODEV;
	}

	return 0;
}
#endif

/**
 * @NO{S04E02C01I}
 * @brief for register bpu core frequency to linux dvfs framework
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] name: governor name
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_dvfs_register(struct bpu_core *core, const char *name)
{
	int32_t ret;
	struct dev_pm_opp *opp;
	const char *gov_name;
	uint32_t tmp_state;
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq_dev_profile *dvfs_profile;
	struct devfreq *freq;

	if (core == NULL) {
		bpu_pr_err("NO BPU Core!!\n");
		return -EINVAL;
	}

	dvfs = (struct bpu_core_dvfs *)devm_kzalloc(core->dev,
			sizeof(struct bpu_core_dvfs), GFP_KERNEL);
	if (dvfs == NULL) {
		core->dvfs = NULL;
		bpu_dev_err(core, "Can't alloc BPU dvfs.\n");
		return -ENOMEM;
	}
	dev = core->dev;
	dvfs->dev = dev;
	core->dvfs = dvfs;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	ret = bpu_core_dvfs_init_scmidev(dvfs);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core scmi dmcfreq init failed: %d\n", ret);
		return ret;
	}

	ret = bpu_core_dvfs_opp_init(dev, dvfs);
	if (ret != 0) {
		dev_err(dev, "scmi dmcfreq opp init failed!\n");
		return ret;
	}
#else
	if (dev_pm_opp_of_add_table(dev) != 0) {
		devm_kfree(dev, (void *)dvfs);
		core->dvfs = NULL;
		bpu_dev_err(core, "Invalid operating-points in devicetree.\n");
		return -EINVAL;
	}
#endif

	dvfs_profile = &dvfs->profile;
	dvfs_profile->polling_ms = 0;
	dvfs_profile->target = bpu_core_set_freq;
	dvfs_profile->get_cur_freq = bpu_core_get_freq;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	dvfs_profile->initial_freq = bpu_core_get_clk(core);
#else
	if (core->clks.clks[0] != NULL) {
		dvfs_profile->initial_freq = bpu_core_get_clk(core);
	} else {
		devm_kfree(dev, (void *)dvfs);
		core->dvfs = NULL;
		bpu_dev_err(core, "No adjustable clock for dvfs.\n");
		return -EINVAL;
	}
#endif

	dvfs->rate = dvfs_profile->initial_freq;
	if (core->regu != NULL) {
		dvfs->volt = (uint32_t)regulator_get_voltage(core->regu);
	} else {
		dev_info(dev, "No adjustable regulator for dvfs, use fake value.\n");
		opp = devfreq_recommended_opp(dev, &dvfs_profile->initial_freq,
				DEVFREQ_FLAG_LEAST_UPPER_BOUND);
		if (IS_ERR(opp)) {
			devm_kfree(dev, (void *)dvfs);
			core->dvfs = NULL;
			bpu_dev_err(core, "Can't find opp\n");
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
			return (int32_t)PTR_ERR(opp);
		}
		dvfs->volt = dev_pm_opp_get_voltage(opp);
		dev_pm_opp_put(opp);
	}

	if (of_property_read_string(dev->of_node, "governor", &gov_name) != 0) {
		if (name != NULL) {
			gov_name = name;
		} else {
			gov_name = "performance";
		}
	}

	freq = devm_devfreq_add_device(dev, dvfs_profile, gov_name, NULL);
	if (IS_ERR(freq)) {
		dvfs->freq = NULL;
		bpu_dev_err(core, "Can't add dvfs to BPU core.\n");
		return (int32_t)PTR_ERR(freq);
	}
	dvfs->freq = freq;

	if (freq->max_state > 0u) {
		tmp_state = freq->max_state - 1u;
	} else {
		tmp_state = 0;
	}

	freq->scaling_min_freq = freq->freq_table[0];
	freq->scaling_max_freq = freq->freq_table[tmp_state];
	dvfs->level_num = freq->max_state;

	ret = devm_devfreq_register_opp_notifier(dev, freq);

	dvfs->cooling = of_devfreq_cooling_register(dev->of_node, freq);
	if (IS_ERR(dvfs->cooling)) {
		dvfs->cooling = NULL;
	}

	core->power_level = 1;

	return ret;
}
EXPORT_SYMBOL(bpu_core_dvfs_register);

/**
 * @brief unregister bpu core dvfs cooling from linux dvfs framework
 *
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_dvfs_cooling_unregister(struct bpu_core_dvfs *dvfs)
{
	struct thermal_cooling_device *cooling;

	cooling = dvfs->cooling;
	if (cooling != NULL) {
		devfreq_cooling_unregister(cooling);
		dvfs->cooling = NULL;
	}
}

/**
 * @NO{S04E02C01I}
 * @brief Unregister the bpu core frequency from linux dvfs, which registed
 * 			before
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_dvfs_unregister(struct bpu_core *core)
{
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq *freq;
	uint32_t i;

	if (core == NULL) {
		return;
	}
	dev = core->dev;
	dvfs = core->dvfs;

	if (dvfs == NULL) {
		return;
	}

	bpu_core_dvfs_cooling_unregister(dvfs);

	freq = dvfs->freq;
	if (freq != NULL) {
		for (i = 0; i < freq->max_state; i++) {
			(void)dev_pm_opp_enable(dev, freq->freq_table[i]);
		}
		devm_devfreq_unregister_opp_notifier(dev, freq);
		devm_devfreq_remove_device(dev, freq);
		dvfs->freq = NULL;
	}
	dev_pm_opp_of_remove_table(dev);

	devm_kfree(dev, (void *)dvfs);
	core->dvfs = NULL;
}
EXPORT_SYMBOL(bpu_core_dvfs_unregister);

/**
 * @NO{S04E02C01I}
 * @brief set bpu core work frequency level,  bpu core bpu core work frequency
 * 			level is 0/-n, if level > 0, choose the set dvfs governor.
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: clock freq level
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_set_freq_level(struct bpu_core *core, int32_t level)
{
	uint64_t wanted = 0u;
	int32_t tmp_state, tmp_level, freq_level;
	int32_t ret = 0;
	uint32_t i;
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq *freq;

	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core set freq level!\n");
		return -EINVAL;
	}
	dev = core->dev;

	dvfs = core->dvfs;
	if (dvfs == NULL) {
		bpu_dev_err(core, "No Adjustable clock to support set freq level!\n");
		return -EINVAL;
	}
	freq = dvfs->freq;

	/* enable all freqs to change level */
	for (i = 0; i < freq->max_state; i++) {
		ret = dev_pm_opp_enable(dev, freq->freq_table[i]);
	}
	tmp_level = level;
	if (level > 0) {
		/* if level > 0, make the governor to default gover*/
		if (dvfs->cooling == NULL) {
			dvfs->cooling = of_devfreq_cooling_register(dev->of_node, freq);
			if (IS_ERR(dvfs->cooling)) {
				ret = -EINVAL;
				dvfs->cooling = NULL;
			}
		}
		core->power_level = 1;
	} else {
		/* if level <= 0, user freq set*/
		if (dvfs->cooling != NULL) {
			devfreq_cooling_unregister(dvfs->cooling);
			dvfs->cooling = NULL;
		}

		freq_level = (int32_t)dvfs->level_num;
		if ((level <= (-1 * freq_level)) && (level != 0)) {
			bpu_dev_err(core,
					"Set BPU core%d freq level(%d) lower then lowest(%d)\n",
					core->index, level, (-1 * freq_level) + 1);
			tmp_level = (-1 * freq_level) + 1;
		}

		if (((int32_t)freq->max_state + tmp_level) > 0) {
			tmp_state = ((int32_t)freq->max_state + tmp_level) - 1;
		} else {
			tmp_state = 0;
		}
		for (i = 0; i < freq->max_state; i++) {
			if (i == (uint32_t)tmp_state) {
				wanted = freq->freq_table[tmp_state];

				ret = dev_pm_opp_enable(dev, wanted);
				if (ret != 0) {
					bpu_dev_err(core, "Set BPU core pm opp enable failed\n");
				}
				continue;
			}
			ret = dev_pm_opp_disable(dev, freq->freq_table[i]);
			if (ret != 0) {
				bpu_dev_err(core, "Set BPU core pm opp disable failed\n");
			}
		}

		mutex_lock(&freq->lock);
		if (wanted < dvfs->rate) {
			ret = bpu_core_set_freq(dev, (unsigned long *)&wanted, 0);
		} else {
			ret = bpu_core_set_freq(dev,
					(unsigned long *)&wanted,
					DEVFREQ_FLAG_LEAST_UPPER_BOUND);
		}
		if (ret != 0) {
			mutex_unlock(&freq->lock);
			bpu_dev_err(core,
					"Set BPU core%d set freq level(%d) failed\n",
					core->index, tmp_level);
			return ret;
		}
		mutex_unlock(&freq->lock);
		core->power_level = tmp_level;
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_set_freq_level);
#endif

/**
 * @NO{S04E02C01I}
 * @brief set bpu core priority buffer limit num
 * 			bpu core priority buffer limit determine the granularity of
 * 			software priority scheduling
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] limit: clock freq level
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_set_limit(struct bpu_core *core, int32_t limit)
{
	int32_t tmp_limit;
	uint32_t task_cap;
	uint64_t flags;

	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core set freq level!\n");
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		task_cap = core->hw_io->task_capacity;
	} else {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		return -ENODEV;
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	if ((limit < 0) || (limit > (int32_t)task_cap)) {
		tmp_limit = 0;
	} else {
		tmp_limit = limit;
	}

	core->inst.task_buf_limit = tmp_limit;

	return 0;
}
EXPORT_SYMBOL(bpu_core_set_limit);

/**
 * @brief set the bpu core clock rate
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] rate: the rate value
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_set_clkrate(struct bpu_core *core, uint64_t rate)
{
	int32_t ret = 0;

#ifdef __QNX__
	return ret;
#else
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	ret = core->dvfs->perf_ops->freq_set(core->dvfs->ph, core->dvfs->domain_id, rate, false);
	if (ret != 0) {
		dev_err(core->dev, "Clock set rate(%lld) failed(%d)\n", rate, ret);
		return ret;
	}
#else
	uint64_t last_rate;
	struct clk *set_clk;

	set_clk = core->clks.clks[0];

	if (set_clk == NULL) {
		return 0;
	}

	last_rate = clk_get_rate(set_clk);

	if (last_rate == rate) {
		return 0;
	}

	ret = clk_set_rate(set_clk, rate);
	if (ret != 0) {
		bpu_dev_err(core, "Cannot set frequency %llu (%d)\n",
				rate, ret);
		return ret;
	}

	/* check if rate set success, when not, user need recover volt */
	if (clk_get_rate(set_clk) != rate) {
		bpu_dev_err(core,
				"Get wrong frequency, Request %llu, Current %llu\n",
				rate, clk_get_rate(set_clk));
		return -EINVAL;
	}
#endif

	return 0;
#endif
}

/**
 * @NO{S04E02C01I}
 * @brief to contrl reset control
 *
 * @param[in] rstc: linux reset control pointer
 * @param[in] val: reset value
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_reset_ctrl(struct reset_control *rstc, uint16_t val)
{
	if (val > 0u) {
		return reset_control_assert(rstc);
	}

	return reset_control_deassert(rstc);
}
EXPORT_SYMBOL(bpu_reset_ctrl);

/**
 * @NO{S04E02C01I}
 * @brief to control power related of the bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] init: if init flow
 * @param[in] ops: pm ops, >0: on; =0: off
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_pm_ctrl(const struct bpu_core *core, uint16_t init, uint16_t ops)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("To pm ctrl invalid BPU Core!\n");
		return -EINVAL;
	}

	if (ops > 0u) {
		if (init > 0u) {
			pm_runtime_use_autosuspend(core->dev);
			pm_runtime_set_autosuspend_delay(core->dev, 0);
			pm_runtime_set_active(core->dev);
			pm_runtime_enable(core->dev);
		}
		ret = pm_runtime_get_sync(core->dev);
		if (ret < 0) {
			pm_runtime_put_noidle(core->dev);
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
			bpu_dev_err((struct bpu_core *)core, "pm runtime get sync failed\n");
			return ret;
		}
	} else {
		ret = pm_runtime_put_sync(core->dev);
		if (init > 0u) {
			pm_runtime_disable(core->dev);
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	osal_udelay(100);

	return 0;
}
EXPORT_SYMBOL(bpu_core_pm_ctrl);

/**
 * @brief load bpu firmware to core
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_load_fw(struct bpu_core *core)
{
	int32_t ret = -1;

	if (core->hw_io->ops.cmd != NULL) {
		ret = core->hw_io->ops.cmd(&core->inst, (uint32_t)BPU_LOAD_FW, 0);
		if (ret < 0) {
			bpu_dev_err(core, "Get Invalid Core Type!\n");
		}
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_load_fw);
