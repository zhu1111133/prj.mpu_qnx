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

#include "bpu_notify.h"
#include "bpu_ctrl.h"
#include "bpu_osdep.h"

/* Use for diagnose report payload code */
#define DIAG_ID	205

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
			if (osal_complete_wait_interruptible_timeout(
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
	// bpu_pr_err("core->osdev.irq_id %d \n", core->osdev.irq_id);
	InterruptUnmask(0, core->osdev.irq_id);
	core->hw_enabled = 1;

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
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		ret = core->hw_io->ops.disable(&core->inst);
		osal_mdelay((uint64_t)core->power_delay);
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
	InterruptMask(0, core->osdev.irq_id);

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

	dev_err(core->dev, "TO recovery bpu core%d\n", core->index);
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
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	struct bpu_hw_io_t *core_hw_io = core->hw_io;

	ret = bpu_core_pend_to_leisure(core, HZ);
	if (ret != 0) {
		bpu_dev_err(core, "Pend for core clk change failed!\n");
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
		bpu_dev_err(core, "BPU Core set clk to %lld failed!\n", rate);
	}

	err = bpu_core_pend_off(core);
	if (err != 0) {
		bpu_dev_err(core, "Pend off from core clk change failed!\n");
		return err;
	}

	return ret;
}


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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_bind_set_rate_volt(struct bpu_core *core,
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
	if (core->osdev.dvfs->rate == target_rate) {
		if (core->osdev.dvfs->volt != target_volt) {
			err = bpu_core_set_volt(core, (int32_t)target_volt);
			if (err != 0) {
				bpu_dev_err(core, "Cannot set voltage %llu uV\n",
						target_volt);
				return err;
			}
			core->osdev.dvfs->volt = target_volt;
			return err;
		}
	} else {
		/*
		 * To higher rate: need set volt first
		 * To lower rate: need set rate first
		 */
		if (core->osdev.dvfs->rate < target_rate) {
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
			err = bpu_core_set_volt(core, (int32_t)core->osdev.dvfs->volt);
			if (err != 0) {
				bpu_dev_err(core, "Recovery to old volt failed\n");
			}
			return err;
		}

		if (core->osdev.dvfs->rate > target_rate) {
			err = bpu_core_set_volt(core, (int32_t)target_volt);
			if (err != 0) {
				bpu_dev_err(core, "Cannot set vol %llu uV\n", target_volt);
				return err;
			}
		}

		core->osdev.dvfs->rate = target_rate;
		core->osdev.dvfs->volt = target_volt;
	}

#endif
	return err;
}

