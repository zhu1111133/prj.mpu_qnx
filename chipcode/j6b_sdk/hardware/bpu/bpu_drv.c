/**
 * @file bpu_drv.c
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
#include <linux/uaccess.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <asm/cacheflush.h>
#include <linux/interrupt.h>
#include <linux/of_address.h>
#include <linux/dma-map-ops.h>
#include <linux/random.h>
#include "../ion/ion.h"
#else
#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#endif
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_core_hp.h"
#include "bpu_ctrl.h"
#include "bpu_notify.h"
#include "hw_io/bpu_hw_io_j6/bpu_hw_io.h"

/* Use for diagnose report payload code */
#define DIAG_ID	201
#ifdef __linux__
BLOCKING_NOTIFIER_HEAD(bpu_notifier_chain);
#endif

#define ION_ALLOC_ALIGN (0x20)
#define DFT_ID_INFO_MEM_SIZE (0x200000)

/**
 * bpu framework structure
 *
 * which store bpu framework information
 * the value should not be NULL, when bpu framework
 * module insmod.
 */
struct bpu *g_bpu;

/**
 * bpu framwork record hw io instance
 */
static bpu_hw_io_t *g_bpu_hw_io = NULL;


/**

 * @brief check hw io pointers
 *
 * @param[in] hw_io: bpu hw io struct pointer
 *
 * @retval <0: success
 * @retval =0: failure
 *
 * @data_read g_bpu_hw_io: bpu framework hw io record
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hw_io_check(bpu_hw_io_t *hw_io)
{
	if (hw_io == NULL) {
		bpu_pr_err("%s: Register invalid bpu hw io\n", __func__);
		return -EINVAL;
	}

	if ((hw_io->arch <= ARCH_UNKNOWN) || (hw_io->arch >= ARCH_MAX)) {
		bpu_pr_err("%s: Register invalid bpu hw io arch(%d)\n",
				__func__, hw_io->arch);
		return -EINVAL;
	}

	if ((hw_io->ops.write_task == NULL) || (hw_io->ops.read_task == NULL)) {
		bpu_pr_err("%s: Register invalid bpu hw io ops\n", __func__);
		return -EINVAL;
	}

	if (g_bpu_hw_io != NULL) {
		bpu_pr_err("%s: Old Register bpu hw io not unregister\n", __func__);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief for register bpu hw io instance
 *
 * @param[in] hw_io: bpu hw io struct pointer
 *
 * @retval <0: success
 * @retval =0: failure
 *
 * @data_read g_bpu_hw_io: bpu framework hw io record
 * @data_updated g_bpu_hw_io: bpu framework hw io record
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_hw_io_register(bpu_hw_io_t *hw_io)
{
	uint64_t flags;
	int32_t ret;
	uint32_t hw_io_ver;
	struct bpu_core *tmp_core;

	ret = hw_io_check(hw_io);
	if (ret != 0) {
		return ret;
	}

	osal_mutex_lock(&g_bpu->m_lock);
	g_bpu_hw_io = hw_io;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		osal_mutex_lock(&tmp_core->m_lock);
		osal_spin_lock_irqsave(&tmp_core->hw_io_spin_lock, &flags);
		hw_io_ver = tmp_core->inst.hw_io_ver;
		if (hw_io_ver == hw_io->version) {
			tmp_core->hw_io = g_bpu_hw_io;
		} else {
			bpu_pr_err("%s: Register invalid [0x%x] bpu hw io version(0x%x)\n",
					__func__, hw_io_ver, hw_io->version);
			ret = -EINVAL;
		}
		osal_spin_unlock_irqrestore(&tmp_core->hw_io_spin_lock, &flags);
		osal_mutex_unlock(&tmp_core->m_lock);

		if (ret != 0) {
			g_bpu_hw_io = NULL;
			break;
		}
	}
	osal_mutex_unlock(&g_bpu->m_lock);

	return ret;
}
EXPORT_SYMBOL(bpu_hw_io_register);

/**
 * @NO{S04E02C01I}
 * @brief for unregister bpu hw io instance
 *
 * @param[in] hw_io: bpu hw io struct pointer
 *
 * @retval <0: success
 * @retval =0: failure
 *
 * @data_read g_bpu_hw_io: bpu framework hw io record
 * @data_updated g_bpu_hw_io: bpu framework hw io record
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_hw_io_unregister(bpu_hw_io_t *hw_io)
{
	struct bpu_core *tmp_core = NULL;
	uint64_t flags;
	int32_t ret = 0;

	osal_mutex_lock(&g_bpu->m_lock);
	if (g_bpu_hw_io != hw_io) {
		bpu_pr_err("%s: Register invalid bpu hw io\n", __func__);
		osal_mutex_unlock(&g_bpu->m_lock);
		return -EINVAL;
	}

	g_bpu_hw_io = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		osal_mutex_lock(&tmp_core->m_lock);
		ret = bpu_core_disable(tmp_core);
		if (ret < 0){
			bpu_pr_err("%s: Bpu hw io unregister failed\n", __func__);
		}
		/* save bpu prio numbers as hw_io will be unregister */
		if (tmp_core->fifo_created > 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			tmp_core->fifo_created = BPU_CORE_PRIO_NUM(tmp_core);
		}
		osal_spin_lock_irqsave(&tmp_core->hw_io_spin_lock, &flags);
		tmp_core->hw_io = NULL;
		osal_spin_unlock_irqrestore(&tmp_core->hw_io_spin_lock, &flags);
		osal_mutex_unlock(&tmp_core->m_lock);
	}
	osal_mutex_unlock(&g_bpu->m_lock);

	return ret;
}
EXPORT_SYMBOL(bpu_hw_io_unregister);

/**
 * @NO{S04E02C01I}
 * @brief Clear bpu task resource which in bpu driver
 * 			task_data need release when bpu_task not use
 *
 * @param[in] task: bpu task pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_task_clear(struct bpu_task *task)
{
	if (task == NULL) {
		return;
	}

	if (task->task_data == NULL) {
		return;
	}

	osal_free(task->task_data);
	task->task_data = NULL;
	task->info.length = 0;
}
EXPORT_SYMBOL(bpu_task_clear);

/**
 * @NO{S04E02C01I}
 * @brief Clear bpu task and release resources
 *
 * @param[in] task: bpu task pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_task_bypass_clear(struct bpu_task *task)
{
	bpu_task_clear(task);
	osal_free(task);
}
EXPORT_SYMBOL(bpu_task_bypass_clear);

/**
 * @brief Bind bpu task with user
 *
 * @param[in] task: bpu task pointer
 * @param[in] user: bpu user pointer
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
static int32_t bpu_task_bind_user(struct bpu_task *task, struct bpu_user *buser)
{
	int32_t ret;

	if ((task == NULL) || (buser == NULL)) {
		bpu_pr_err("%s[%d]:bpu bind invalid task or user\n", __func__, __LINE__);
		ret = -EINVAL;
	} else {
		/*
		 * use the pointer's point to user for judging
		 * whether valid of user after file released
		 */
		task->user_id = buser->id;
		ret = 0;
	}

	return ret;
}

/**
 * @brief get bpu user from bpu user list
 *
 * @param[in] user_list: bpu user list
 * @param[in] task_user_id: bpu user id
 *
 * @return bpu user
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_user *list_find_user(const osal_list_head_t *user_list, uint64_t task_user_id)
{
	struct bpu_user *b_user;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(b_user, user_list, list) {
		if (b_user->id == task_user_id) {
			return b_user;
		}
	}

	return NULL;
}

/**
 * @NO{S04E02C01I}
 * @brief Get user from bpu task if user not release
 *
 * @param[in] task: bpu task pointer
 * @param[in] user_list: the user list to check
 *
 * @return bpu user pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct bpu_user *bpu_get_user(struct bpu_task *task,
		const osal_list_head_t *user_list)
{
	struct bpu_user *tmp_user;
	struct bpu_core *tmp_core;
	uint64_t task_user_id = task->user_id;

	if (task_user_id == 0u) {
		return NULL;
	}

	tmp_user = list_find_user(user_list, task_user_id);
	if (tmp_user != NULL) {
		return tmp_user;
	}

	/* for g_bpu user's task */
	tmp_user = list_find_user(&g_bpu->user_list, task_user_id);
	if (tmp_user != NULL) {
		return tmp_user;
	}

	/* for hotplug user's task */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (&tmp_core->user_list == user_list) {
			continue;
		}
		tmp_user = list_find_user(&tmp_core->user_list, task_user_id);
		if (tmp_user != NULL) {
			return tmp_user;
		}
	}

	return NULL;
}
EXPORT_SYMBOL(bpu_get_user);

/**
 * @brief get bpu group pointer from group id
 *
 * @param[in] group_id: group id
 *
 * @return bpu group pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_task_group *bpu_find_group(uint32_t group_id)
{
	struct bpu_task_group *tmp_group;
	struct bpu_task_group *group = NULL;
	uint64_t flags;

	osal_spin_lock_irqsave(&g_bpu->group_spin_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_group, &g_bpu->group_list, list) {
		if (tmp_group->id == group_id) {
			group = tmp_group;
			break;
		}
	}
	osal_spin_unlock_irqrestore(&g_bpu->group_spin_lock, &flags);

	return group;
}

/**
 * @brief create bpu group instance use group id
 *
 * @param[in] group_id: group id
 *
 * @return bpu group pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_task_group *bpu_create_group(uint32_t group_id)
{
	struct bpu_task_group *tmp_group;
	uint64_t flags;

	tmp_group = bpu_find_group(group_id);
	if (tmp_group == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		tmp_group = (struct bpu_task_group *)osal_kzalloc(sizeof(struct bpu_task_group), OSAL_KMALLOC_KERNEL);
		if (tmp_group == NULL) {
			bpu_pr_err("BPU create group[%d] failed\n", group_id);
			return NULL;
		}
		tmp_group->id = group_id;

		osal_spin_init(&tmp_group->spin_lock);
		osal_spin_lock_irqsave(&g_bpu->group_spin_lock, &flags);
		osal_list_add((osal_list_head_t *)tmp_group, &g_bpu->group_list);
		osal_spin_unlock_irqrestore(&g_bpu->group_spin_lock, &flags);
	} else {
		osal_pr_info("BPU already have group[%d]\n", group_id);
	}

	return tmp_group;
}

/**
 * @brief Delete bpu group by group id
 *
 * @param[in] group_id: group id
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_delete_group(uint32_t group_id)
{
	struct bpu_task_group *tmp_group;
	uint64_t flags;

	tmp_group = bpu_find_group(group_id);
	if (tmp_group != NULL) {
		osal_spin_lock_irqsave(&g_bpu->group_spin_lock, &flags);
		osal_list_del((osal_list_head_t *)tmp_group);
		osal_kfree((void *)tmp_group);
		osal_spin_unlock_irqrestore(&g_bpu->group_spin_lock, &flags);
	}
}

/**
 * @brief Bind bpu task with bpu group
 *
 * @param[in] task: bpu task pointer
 * @param[in] group_id: group id
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_task_bind_group(struct bpu_task *task, uint32_t group_id)
{
	struct bpu_task_group *group;

	if (g_bpu == NULL) {
		bpu_pr_err("%s[%d]:bpu not inited\n", __func__, __LINE__);
		return -ENODEV;
	}

	if (task == NULL) {
		bpu_pr_err("%s[%d]:bpu bind invalid task\n", __func__, __LINE__);
		return -EINVAL;
	}

	group = bpu_find_group(group_id);
	if (group != NULL) {
		task->g_id = group_id;
	} else {
		bpu_pr_err("bpu task find no correspond group(0x%x)\n", group_id);
		return -ENODEV;
	}

	return 0;
}

/**
 * @brief create bpu_task from user task info
 *
 * @param[in] task: bpu task pointer
 * @param[in] user_task: bpu user task which from user
 * @param[in] data: bpu task data wich need parse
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
static int32_t bpu_task_create_from_user(struct bpu_task *task,
		const struct user_bpu_task *user_task, const void __user *data)
{
	int32_t ret;

	task->info = *user_task;
	task->task_data = NULL;
	ret = bpu_task_bind_group(task, user_task->g_id);
	if (ret != 0) {
		bpu_pr_err("bpu task bind group failed\n");
		return ret;
	}

	/* to confirm task bind mode */
	if ((task->info.priority & (~USER_PRIO_MASK)) == 0u) {
		task->bind = false;
	} else {
		task->bind = true;
	}
	task->info.priority = task->info.priority & USER_PRIO_MASK;

	//coverity[misra_c_2012_rule_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
	task->task_data = osal_malloc(user_task->length);
	if (task->task_data == NULL) {
		bpu_pr_err("create bpu task mem failed\n");
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
	if (osal_copy_from_app(task->task_data, (void __user *)data,
				user_task->length) != 0u) {
		osal_free((void *)task->task_data);
		task->task_data = NULL;
		bpu_pr_err("%s: copy bpu task data failed from userspace\n", __func__);
		return -EFAULT;
	}

	return (int32_t)user_task->length;
}

/**
 * @brief parse bpu user task and init bpu driver task information
 *
 * @param[in] user: bpu user which data from
 * @param[in] header: bpu user task data header
 * @param[in] buf: bpu user task data
 * @param[in] len: bpu user task len
 * @param[out] bpu_task: to fill bpu driver task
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
static int32_t bpu_write_prepare(struct bpu_user *buser,
		const struct user_bpu_task *user_task,
		const char __user *buf, size_t len,
		struct bpu_task *task)
{
	int32_t tmp_raw_task_len;
	int32_t ret;

	if ((user_task->length == 0u) || (user_task->slice_num == 0u)
			|| ((user_task->slice_size == 0u) && (user_task->task_mem == 0u))) {
		bpu_pr_err("Write invalid task data, lenght = %d, slice_num = %d, slice_size = %d, task_mem = 0x%llx\n",
				user_task->length, user_task->slice_num, user_task->slice_size, user_task->task_mem);
		return -EINVAL;
	}

	tmp_raw_task_len = bpu_task_create_from_user(task,
		user_task, buf);
	if (tmp_raw_task_len <= 0) {
		bpu_pr_err("bpu task from user error\n");
		return -EINVAL;
	}

	task->start_point = (ktime_t)bpu_get_time_point();

	ret = bpu_task_bind_user(task, buser);
	if (ret < 0) {
		bpu_task_clear(task);
		bpu_pr_err("bpu buffer bind user error\n");
		return ret;
	}

	return tmp_raw_task_len + (int32_t)sizeof(struct user_bpu_task);
}

/**
 * @brief get bpu user of the bpu task
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] bpu_task: bpu task pointer
 *
 * @return bpu user pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_user *bpu_get_valid_user(
		struct bpu_core *core,
		struct bpu_task *task)
{
	struct bpu_user *tmp_user;

	tmp_user = bpu_get_user(task, &core->user_list);
	if (tmp_user == NULL) {
		/* no user, so report fake complete */
		return NULL;
	}

	if (tmp_user->is_alive == 0u) {
		osal_pr_info("bpu%d user now is not alive\n", core->index);
		return NULL;
	}

	return tmp_user;
}

/**
 * @brief confirm bpu task id which used for bpu hardware
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] bpu_task: bpu task pointer
 * @param[in] offpos: the task slice pos
 *
 * @return bpu task prio level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_task_confirm_hw_id(struct bpu_core *core,
		struct bpu_task *task, uint32_t offpos)
{
	uint32_t prio = 0;
	int32_t prio_num = BPU_CORE_PRIO_NUM(core);
#ifndef SOC_J6
	uint32_t task_id_max = BPU_CORE_TASK_ID_MAX(core);
#endif

	/*
	 * if hw ip has hardware prio, core->inst.hw_prio_en store hw_prio_en
	 * if hw_prio_en is 0; only use 0 hw id counter
	 */
#ifndef SOC_J6
	if (core->inst.hw_prio_en != 0) {
#endif
		prio = task->info.priority;
#ifndef SOC_J6
	}
#endif

	if ((prio >= (uint32_t)prio_num) && (prio_num > 0)) {
		prio = (uint32_t)prio_num - 1u;
	}

	/* olny task first set need set hw_id, the left set not need */
	if (offpos == 0u) {
		if (task->info.id != 0u) {
#ifdef SOC_J6
			task->hw_id = (uint32_t)task->info.id;
#else
			bpu_task->hw_id = (uint32_t)osal_atomic_read(&core->hw_id_counter[prio]);
			/* task_id_max for sched trig */
			if (bpu_task->hw_id >= BPU_CORE_TASK_ID(core, task_id_max - 1)) {
				osal_atomic_set(&core->hw_id_counter[prio], 1);
			} else {
				osal_atomic_inc(&core->hw_id_counter[prio]);
			}
#endif
			/* use the hw_id to tell soc id and priority */
			task->hw_id = BPU_CORE_TASK_PRIO_ID(core, prio, task->hw_id);
		} else {
			task->hw_id = 0;
		}
	}

	return prio;
}

/**
 * @NO{S04E02C01I}
 * @brief write task to bpu hardware
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] offpos: write offset
 *
 * @return write task number
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hw_io_write_task(struct bpu_core *core,
		struct bpu_task *task, uint32_t offpos)
{
	uint64_t flags;
	int32_t write_task_num = -1;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.write_task != NULL) {
#ifdef CONFIG_HOBOT_J5
			if (core->hwlock != NULL) {
				do {
					ret = hwspin_trylock(core->hwlock);
					if (ret != 0) {
						bpu_dev_err(core, "try lock hwlock failed, retry!!\n");
					}
				} while (ret < 0);
			}
#endif
			write_task_num = core->hw_io->ops.write_task(&core->inst, task, offpos);
#ifdef CONFIG_HOBOT_J5
			if (core->hwlock != NULL) {
				hwspin_unlock(core->hwlock);
			}
#endif
		}
	} else {
		bpu_task_clear(task);
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return write_task_num;
}

/**
 * @brief write task run task buffer
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] tmp_user: bpu uers
 * @param[in] prio: task priority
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
static int32_t task_into_fifo(struct bpu_core *core, struct bpu_task *task,
				struct bpu_user *tmp_user, uint32_t prio)
{
	tmp_user->running_task_num++;
	core->running_task_num++;
	core->run_task_buf[task->info.id] = *task;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (core->run_task_buf[task->info.id].done_comp_inited != 0u) {
		osal_complete_reinit(&core->run_task_buf[task->info.id].done_comp);
	} else {
		osal_complete_init(&core->run_task_buf[task->info.id].done_comp);
		core->run_task_buf[task->info.id].done_comp_inited = 1u;
	}
#endif
	osal_list_add_tail((osal_list_head_t *)(&core->run_task_buf[task->info.id]), &core->run_task_list[prio]);

	return 0;
}

/**
 * @brief write the user task buffer to real core and bind user
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] bpu_task: bpu task pointer
 * @param[in] offpos: the task slice pos
 *
 * @retval <0: failure
 * @retval =>0: write task number
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_write_task_to_core(struct bpu_core *core,
		struct bpu_task *task, uint32_t offpos)
{
	struct bpu_user *tmp_user;
	uint64_t flags;
	int32_t ret;
	int32_t write_task_num;
	uint32_t prio;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	osal_spinlock_t *g_bpu_user_spin_lock = &g_bpu->user_spin_lock;
	uint64_t task_id;
	struct bpu_task *run_task;

	if ((core == NULL) || (task == NULL)) {
		bpu_pr_err("Write bpu buffer error\n");
		return -EINVAL;
	}

	prio = bpu_task_confirm_hw_id(core, task, offpos);

	/* To Prevent already in list task rewrite */
	osal_spin_lock_irqsave(core_spin_lock, &flags);
	task_id = task->info.id;
	run_task = &core->run_task_buf[task_id];
	if (run_task->info.id != 0u) {
		osal_list_del(&run_task->list);
		run_task->info.id = 0;
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		bpu_task_clear(run_task);
		osal_spin_lock_irqsave(core_spin_lock, &flags);
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	if (bpu_core_is_pending(core) != 0) {
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		osal_pr_debug("bpu core now pending\n");
		return -EBUSY;
	}
	osal_spin_lock(g_bpu_user_spin_lock);
	tmp_user = bpu_get_valid_user(core, task);
	if (tmp_user == NULL) {
		osal_spin_unlock(g_bpu_user_spin_lock);
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		/* no user, so report fake complete */
		ret = (int32_t)task->info.slice_num - (int32_t)offpos;
		bpu_task_clear(task);
		bpu_prio_trig_out(core->prio_sched);
		return ret;
	}

	write_task_num = hw_io_write_task(core, task, offpos);
	if (write_task_num != ((int32_t)task->info.slice_num - (int32_t)offpos)) {
		/* write raw task to hw fifo not complete or error */
		osal_spin_unlock(g_bpu_user_spin_lock);
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		return write_task_num;
	}

	if (task->info.id != 0u) {
		ret = task_into_fifo(core, task, tmp_user, prio);
		if (ret == 0) {
			core->buffered_time[prio] += task->info.process_time;
			bpu_core_bufferd_time_notify(core, prio, core->buffered_time[prio]);
		} else {
			write_task_num = -1;
		}
	} else {
		bpu_task_clear(task);
	}

	osal_spin_unlock(g_bpu_user_spin_lock);
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	return write_task_num;
}

/**
 * @NO{S04E02C01I}
 * @brief check if bpu core online can use
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return bpu core online or not
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool bpu_core_is_online(const struct bpu_core *core)
{
	if (core == NULL) {
		return false;
	}

	if (core->hw_enabled == 0u) {
		return false;
	}

	return bpu_prio_is_plug_in(core->prio_sched);
}
EXPORT_SYMBOL(bpu_core_is_online);

/**
 * @brief to get the optimal bpu core by coremask from bpu framework
 *
 * @param[in] bpu: bpu framework struct pointer
 * @param[in] core_mask: bpu core mask bits
 *
 * @return the optimal bpu core pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_core *bpu_opt_core(const struct bpu *bpu_dev, uint64_t core_mask)
{
	struct bpu_core *tmp_core, *tmp_opt_core = NULL;
	int32_t tmp_val, tmp_last_val = -1;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &bpu_dev->core_list, list) {
		if (bpu_core_is_online(tmp_core)) {
			if ((core_mask & ((uint64_t)0x1u << (uint32_t)tmp_core->index)) != 0u) {
				osal_mutex_lock(&tmp_core->m_lock);

				if ((osal_atomic_read(&tmp_core->open_counter) != 0) &&
						(tmp_core->hw_enabled != 0u)) {
					tmp_val = (int32_t)tmp_core->running_task_num;
					if (tmp_val < tmp_last_val) {
						tmp_opt_core = tmp_core;
						tmp_last_val = tmp_val;
					}
				}
				osal_mutex_unlock(&tmp_core->m_lock);
			}
		}
	}

	return tmp_opt_core;
}

/**
 * @brief schedule bpu task to bpu prio buffer
 *
 * @param[in] core: bpu core pointer
 * @param[in] bpu_task: bpu task pointer
 * @param[in] core_mask: core bit mask
 * @param[in] run_c_mask: bpu task core run bit mask
 *
 * @retval <0: failure
 * @retval =>0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_task_to_prio_sched(struct bpu_core *core,
		struct bpu_task *task, uint64_t core_mask,
		uint64_t run_c_mask)
{
	struct bpu_core *tmp_core;
	uint64_t tmp_core_mask = core_mask;
	uint64_t tmp_run_c_mask = run_c_mask;
	int32_t ret = -1;

	if (core == NULL) {
		return ret;
	}

	osal_mutex_lock(&core->m_lock);
	if (!bpu_core_is_online(core)) {
		osal_mutex_unlock(&core->m_lock);
		/*
		 * choose optimal core according to core stauts
		 * FIXME: need find core according core_mask flag
		 */
		osal_mutex_lock(&g_bpu->m_lock);

		if (tmp_run_c_mask != 0u) {
			tmp_core_mask &= tmp_run_c_mask;
		}

		/* if core support hotplug choose other cores */
		if ((tmp_core_mask == ((uint64_t)0x1 << (uint32_t)core->index))
				&& (core->hotplug != 0u)) {
			tmp_core_mask = ALL_CORE_MASK;
		}
		tmp_core = bpu_opt_core(g_bpu, tmp_core_mask);
		if (tmp_core == NULL) {
			osal_mutex_unlock(&g_bpu->m_lock);
			bpu_pr_err("BPU has no suitable core, 0x%llx!", tmp_run_c_mask);
			return -ENODEV;
		}
		osal_mutex_unlock(&g_bpu->m_lock);
		ret = bpu_prio_in(tmp_core->prio_sched, task);
	} else {
		osal_mutex_unlock(&core->m_lock);
		task->info.core_mask = ((uint64_t)0x1u << (uint32_t)core->index);
		ret = bpu_prio_in(core->prio_sched, task);
	}

	return ret;
}

/**
 * @brief check if bpu user valid
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
 *
 * @retval =0: valid
 * @retval <0: invalid
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t check_vaild_user(struct bpu_core *core,
		struct bpu_task *task)
{
	int32_t ret = 0;
	uint64_t flags;
	struct bpu_user *tmp_user;

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	osal_spin_lock(&g_bpu->user_spin_lock);
	tmp_user = bpu_get_valid_user(core, task);
	if (tmp_user == NULL) {
		ret = -1;
	}
	osal_spin_unlock(&g_bpu->user_spin_lock);
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);

	return ret;
}

/**
 * @brief write bpu task with bypass type
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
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
static int32_t bpu_task_to_bypass_sched(struct bpu_core *core,
		struct bpu_task *task)
{
	struct bpu_task *tmp_bpu_task;
	int32_t write_task_num;

	if ((core == NULL) || (task == NULL) || (task->info.id == 0u)) {
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	tmp_bpu_task = (struct bpu_task *)osal_malloc(sizeof(struct bpu_task));
	if (tmp_bpu_task == NULL) {
		return -ENOMEM;
	}
	memset(tmp_bpu_task, 0, sizeof(struct bpu_task));

	task->info.core_mask = ((uint64_t)0x1u << (uint32_t)core->index);
	*tmp_bpu_task = *task;

	osal_mutex_lock(&core->m_lock);

	(void)bpu_task_confirm_hw_id(core, task, 0);

	if (check_vaild_user(core, task) != 0) {
		bpu_task_bypass_clear(tmp_bpu_task);
		osal_mutex_unlock(&core->m_lock);
		return (int32_t)task->info.slice_num;
	}

	write_task_num = hw_io_write_task(core, task, 0);
	if (write_task_num != (int32_t)task->info.slice_num) {
		bpu_task_bypass_clear(tmp_bpu_task);
		osal_mutex_unlock(&core->m_lock);
		return -EBUSY;
	}
	osal_free(tmp_bpu_task);
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief write user data to bpu core with user
 *
 * @param[in] core: bpu core pointer
 * @param[in] user: bpu user pointer
 * @param[in] buf: userspace task data buffer
 * @param[in] len: userspace task data buffer len
 *
 * @retval <0: failure
 * @retval =>0: The actual length of the bpu core is written
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_write_with_user(struct bpu_core *core,
			struct bpu_user *buser,
			const char __user buf[], size_t len)
{
	uint64_t tmp_core_mask;
	uint64_t tmp_run_c_mask;
	struct bpu_task tmp_bpu_task;
	struct user_bpu_task user_task;
	uint32_t use_len = 0;
	int32_t prepare_len;
	int32_t ret;

	if ((buser == NULL) || (buf == NULL) || (len == 0u)) {
		bpu_pr_err("Write bpu buffer error\n");
		return -EINVAL;
	}

	if (len <= sizeof(struct user_bpu_task)) {
		bpu_pr_err("BPU: Write invalied data\n");
		return -EINVAL;
	}

	while (((uint32_t)len - use_len) > (uint32_t)sizeof(struct user_bpu_task)) {
		if (osal_copy_from_app(&user_task, &buf[use_len],
					sizeof(struct user_bpu_task)) != 0U) {
			bpu_pr_err("%s: copy data failed from userspace when bpu write\n", __func__);
			return -EFAULT;
		}

		tmp_core_mask = user_task.core_mask;
		tmp_run_c_mask = user_task.run_c_mask;

		if (user_task.length == 0u) {
			bpu_pr_err("%s: invaild user task\n", __func__);
			return -EFAULT;
		}

		memset(&tmp_bpu_task, 0, sizeof(struct bpu_task));

		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
		prepare_len = bpu_write_prepare(buser, &user_task,
				&buf[use_len + sizeof(struct user_bpu_task)],
				len - use_len, &tmp_bpu_task);
		if (prepare_len <= 0) {
			bpu_pr_err("BPU prepare user write data!");
			return -EINVAL;
		}

		if (tmp_bpu_task.info.type != (uint32_t)BYPASS_TASK_TYEP) {
			ret = bpu_task_to_prio_sched(core, &tmp_bpu_task,
					tmp_core_mask, tmp_run_c_mask);
		} else {
			ret = bpu_task_to_bypass_sched(core, &tmp_bpu_task);
		}
		if (ret < 0) {
			bpu_pr_err("write bpu task(type[0x%x]) to core failed(%d)\n",
					tmp_bpu_task.info.type, ret);
			return ret;
		}

		use_len += (uint32_t)prepare_len;
	}

	return (int32_t)use_len;
}
EXPORT_SYMBOL(bpu_write_with_user);

/**
 * @NO{S04E02C01I}
 * @brief read bpu process result data with user
 *
 * @param[in] core: bpu core pointer
 * @param[in] user: bpu user pointer
 * @param[out] buf: the buffer to put data
 * @param[in] len: max read buf len
 *
 * @retval <0: failure
 * @retval =>0: The actual length of get data
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_read_with_user(struct bpu_core *core,
			struct bpu_user *buser,
			const char __user *buf, size_t len)
{
	int32_t ret;
	uint32_t copied = 0;

	if ((buser == NULL) || (buf == NULL) || (len == 0u)) {
		return 0;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (osal_fifo_initialized(&buser->done_task_fifo) == 0u) {
		return -EINVAL;
	}

	osal_mutex_lock(&buser->m_lock);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
	ret = osal_fifo_copy_to_user(&buser->done_task_fifo, (void __user *)buf,
			(uint32_t)len, &copied);
	if (ret < 0) {
		osal_mutex_unlock(&buser->m_lock);
		return ret;
	}
	osal_mutex_unlock(&buser->m_lock);

	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
	return (int32_t)copied;
}
EXPORT_SYMBOL(bpu_read_with_user);

#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief register callback to notifier chain
 *
 * @param[in] nb: call back function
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_notifier_register(struct notifier_block *nb)
{
	return (int32_t)blocking_notifier_chain_register(&bpu_notifier_chain, nb);
}
EXPORT_SYMBOL(bpu_notifier_register);

/**
 * @NO{S04E02C01I}
 * @brief unregister callback from notifier chain
 *
 * @param[in] nb: call back function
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_notifier_unregister(struct notifier_block *nb)
{
	return (int32_t)blocking_notifier_chain_unregister(&bpu_notifier_chain, nb);
}
EXPORT_SYMBOL(bpu_notifier_unregister);

/**
 * @brief notifier functions in chain
 *
 * @param[in] val: params to callback function
 * @param[in] v: params to callback function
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
int32_t bpu_notifier_notify(uint64_t val, void *v)
{
	return (int32_t)blocking_notifier_call_chain(&bpu_notifier_chain,
			(unsigned long)val, v);
}
#endif

#define ION_MEM_TYPE_BPU	((uint32_t)0x11u << 16u)
/**
 * @NO{S04E02C01I}
 * @brief alloc memory for bpu
 *
 * @param[in] size: memory size
 * @param[in] paddr: physical address
 * @param[in] vaddr: virtual address
 * @param[in] handle: ion handle
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_memory_allocate(size_t size, uint64_t *paddr,
		void **vaddr, uint64_t *handle)
{
	struct ion_handle *tmp_handle;
	int32_t ret = 0;
	size_t mem_size;

	if (g_bpu->mem_client == NULL) {
		bpu_pr_err("%s: NO BPU ION client found for allocate!!\n", __func__);
		return -ENOMEM;
	}
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	tmp_handle = ion_alloc(g_bpu->mem_client, size, (size_t)ION_ALLOC_ALIGN,
			(uint32_t)ION_HEAP_CARVEOUT_MASK, ION_MEM_TYPE_BPU);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	tmp_handle = ion_alloc(g_bpu->mem_client, size, (size_t)ION_ALLOC_ALIGN,
			(uint32_t)ION_HEAP_TYPE_CARVEOUT, (uint32_t)12 << 16u);
#endif
	if (IS_ERR_OR_NULL((void *)tmp_handle)) {
		bpu_pr_err("%s: Create bpu ion alloc failed size[%lu]!!\n", __func__, size);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ret = ion_phys(g_bpu->mem_client, tmp_handle->id, paddr, &mem_size);
	if (ret != 0) {
		bpu_pr_err("%s: bpu ion get phys failed!!\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		ion_free(g_bpu->mem_client, tmp_handle);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	*vaddr = ion_map_kernel(g_bpu->mem_client, tmp_handle);
	if (IS_ERR((void *)vaddr)) {
		bpu_pr_err("%s: bpu ion map kernel failed!!\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		ion_free(g_bpu->mem_client, tmp_handle);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	*handle = (uint64_t)tmp_handle;

	return 0;
}
EXPORT_SYMBOL(bpu_memory_allocate);

/**
 * @NO{S04E02C01I}
 * @brief free memory alloced by bpu_memory_allocate
 *
 * @param[in] size: memory size
 * @param[in] paddr: physical address
 * @param[in] vaddr: virtual address
 * @param[in] handle: ion handle
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_memory_free(size_t size, uint64_t paddr,
		void *vaddr, uint64_t handle)
{
	struct ion_handle *tmp_handle;

	if (g_bpu->mem_client == NULL) {
		bpu_pr_err("%s: NO BPU ION client found for free!!\n", __func__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_handle = (struct ion_handle *)handle;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_unmap_kernel(g_bpu->mem_client, tmp_handle);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_free(g_bpu->mem_client, tmp_handle);
	return 0;
}
EXPORT_SYMBOL(bpu_memory_free);

/**
 * @NO{S04E02C01I}
 * @brief map ion fd
 *
 * @param[in] dev: struct device
 * @param[out] dma_data: dma buf data
 * @param[in] buf_fd: dma buf fd
 * @param[in] iommu_prot: map port
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_iommu_map_ion_fd(struct device *dev, struct ion_dma_buf_data *dma_data,
	int32_t buf_fd, int32_t iommu_prot)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	return ion_iommu_map_ion_fd(dev, dma_data, (struct ion_client*)g_bpu->mem_client, buf_fd, iommu_prot);
}
EXPORT_SYMBOL(bpu_iommu_map_ion_fd);

/**
 * @NO{S04E02C01I}
 * @brief unmap ion fd
 *
 * @param[in] dev: struct device
 * @param[in] dma_data: dma buf data
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_iommu_unmap_ion_fd(struct device *dev, struct ion_dma_buf_data *dma_data)
{
	ion_iommu_unmap_ion_fd(dev, dma_data);
}
EXPORT_SYMBOL(bpu_iommu_unmap_ion_fd);

/**
 * @NO{S04E02C01I}
 * @brief Get bpu core fifo available capacity
 *
 * @param[in] core: bpu core pointer
 *
 * @return available capacity number
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint16_t bpu_core_avl_cap(struct bpu_core *core)
{
	uint16_t cap = 0u;
	uint32_t prio_left;
	uint64_t flags;

	if (core == NULL) {
		return 0u;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		cap = core->hw_io->task_capacity - core->running_task_num;
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	prio_left = bpu_prio_left_task_num(core->prio_sched);

	if ((uint32_t)cap >= prio_left) {
		cap -= (uint16_t)prio_left;
	} else {
		cap = 0u;
	}

	return cap;
}
EXPORT_SYMBOL(bpu_core_avl_cap);


/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops ioctl implementation
 *
 * @param[in] tmp_user: bpu user to serve
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static long bpu_ioctl(struct file *filp,
		uint32_t cmd, unsigned long arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *tmp_user = (struct bpu_user *)filp->private_data;
	struct bpu_task_group *group;

	struct bpu_group tmp_group;
	uint64_t tmp_val;
	uint32_t tmp_err;
	uint32_t group_id;
	int32_t ret = 0;

	osal_mutex_t *g_bpu_m_lock = &g_bpu->m_lock;

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_GROUP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_group, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		group_id = tmp_group.group_id;

		osal_mutex_lock(g_bpu_m_lock);

		group = bpu_find_group(group_id);
		if (group != NULL) {
			if (tmp_group.prop <= 0u) {
				bpu_delete_group(group_id);
				osal_mutex_unlock(g_bpu_m_lock);
				break;
			}
			group->proportion = (int32_t)tmp_group.prop;
		} else {
			if (tmp_group.prop <= 0u) {
				osal_mutex_unlock(g_bpu_m_lock);
				break;
			}
			group = bpu_create_group(group_id);
			if (group != NULL) {
				group->proportion = (int32_t)tmp_group.prop;
				if (bpu_group_user(group_id) != 0u) {
					group->user_id = tmp_user->id;
				}
			} else {
				osal_mutex_unlock(g_bpu_m_lock);
				bpu_pr_err("BPU create group(%u)(%u) prop(%u) error\n",
						bpu_group_id(group_id),
						bpu_group_user(group_id),
						tmp_group.prop);
				return -EINVAL;
			}
		}
		osal_mutex_unlock(g_bpu_m_lock);
		osal_pr_debug("BPU set group(%u)(%u) prop [%u]\n",
				bpu_group_id(group_id),
				bpu_group_user(group_id),
				tmp_group.prop);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_GROUP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_group, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		group_id = tmp_group.group_id;

		osal_mutex_lock(g_bpu_m_lock);
		group = bpu_find_group(group_id);
		if (group != NULL) {
			tmp_group.prop = (uint32_t)group->proportion;
			tmp_group.ratio = bpu_task_group_ratio(group);
		}
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_group, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		break;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_ID:
		osal_mutex_lock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_val = find_next_zero_bit((void *)g_bpu->id_bitmap, BPU_MAX_ID_NUM - 1u, 1);
		if (tmp_val < 1u || tmp_val >= (u64)BPU_MAX_ID_NUM - 1u) {
			osal_mutex_unlock(g_bpu_m_lock);
			bpu_pr_err("BPU: Can't get bpu global id\n");
			return -EFAULT;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_set_bit((long)tmp_val, (void *)g_bpu->id_bitmap);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_set_bit((long)tmp_val, (void *)tmp_user->id_bitmap);
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_val, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_PUT_ID:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_val, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		if (tmp_val < 1u || tmp_val >= (u64)BPU_MAX_ID_NUM - 1u) {
			osal_mutex_unlock(g_bpu_m_lock);
			bpu_pr_err("BPU: To put invalid bpu global id(%lld)\n", tmp_val);
			return -EFAULT;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_clear_bit((long)tmp_val, (void *)tmp_user->id_bitmap);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_clear_bit((long)tmp_val, (void *)g_bpu->id_bitmap);
		osal_mutex_unlock(g_bpu_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_UPDATE:
		osal_mutex_lock(g_bpu_m_lock);
		tmp_user->update = 1;
#if defined(__linux__)
		osal_wake_up(&tmp_user->poll_wait);
#elif __QNX__
		os_poll_wait_wake((os_poll_wait_t *)&tmp_user->notify);
#endif

		osal_mutex_unlock(g_bpu_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_USER_VERSION:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_val, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		tmp_user->version = tmp_val;

		osal_pr_debug("tmp_user->version %llx\n",tmp_user->version);
		tmp_val = g_bpu->id_info_mem.size;
		osal_pr_debug("tmp_val %llx\n", tmp_val);
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_val, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		osal_pr_debug("BPU_USER_VERSION\n");
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_ERR_REPORT:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_err, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
		bpu_extra_ops_report(NULL, 0, tmp_err, 2);
		osal_mutex_unlock(g_bpu_m_lock);
		break;
	default:
		bpu_pr_err("%s: BPU invalid ioctl argument\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops poll callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] wait: linux vps poll table pointer
 *
 * @return the VFS poll callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	uint32_t mask = 0;

	poll_wait(filp, &buser->poll_wait, wait);
	osal_mutex_lock(&buser->m_lock);

	if (buser->update > 0) {
		mask |= (u32)POLLIN | (u32)POLLRDNORM;
		buser->update = 0;
	}

	osal_mutex_unlock(&buser->m_lock);

	return mask;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_read(struct file *filp,
		char __user *buf, size_t len, loff_t *f_pos)
{
	//struct bpu_user *user = (struct bpu_user *)filp->private_data;

	//return bpu_read_with_user(NULL, user, buf, len);
	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *f_pos)
{
	//struct bpu_user *user = (struct bpu_user *)filp->private_data;

	//return bpu_write_with_user(NULL, user, buf, len);
	return 0;
}

/**
 * @brief bpu framework id info memory map to user
 *
 * @param[in] bpu: bpu framework pointer
 * @param[in] vma: linux vm map vm area struct pointer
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
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
static int32_t bpu_ids_info_mmap(struct bpu *bpu, struct vm_area_struct *vma)
{
	int32_t ret;

	if (bpu == NULL) {
		bpu_pr_err("BPU invalid mmap bpu\n");
		return -EINVAL;
	}

	if ((bpu->id_info_mem.size == 0u) || (bpu->id_info_mem.phy_addr) == 0u) {
		return -ENXIO;
	}

	if (vma == NULL) {
		bpu_pr_err("BPU invalid mmap vma\n");
		return -EINVAL;
	}

	if (vma->vm_end - vma->vm_start != bpu->id_info_mem.size) {
		bpu_pr_err("BPU invalid mmap size\n");
		return -EINVAL;
	}

	vma->vm_flags |= (u64)VM_LOCKED;
	vma->vm_flags |= (u64)VM_DONTEXPAND;
	vma->vm_flags |= (u64)VM_PFNMAP;
	vma->vm_flags |= (u64)VM_WRITE;
	vma->vm_flags |= (u64)VM_DONTCOPY;

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);

	ret = remap_pfn_range(vma, vma->vm_start, bpu->id_info_mem.phy_addr >> PAGE_SHIFT,
			vma->vm_end - vma->vm_start, vma->vm_page_prot);
	if (ret != 0) {
		bpu_pr_err("BPU mmap pfn range failed\n");
		return ret;
	}

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief bpu framework deivce fops mmap callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] vma: linux vm map vm area struct pointer
 *
 * @return the VFS mmap callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_mmap(struct file *filp, struct vm_area_struct *vma)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;

	if (buser == NULL) {
		bpu_pr_err("BPU invalid mmap user\n");
		return -EINVAL;
	}

	if (buser->version != 0xabcdefau) {
		return -EPERM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	return bpu_ids_info_mmap((struct bpu *)buser->host, vma);
}
#endif
/**
 * @NO{S04E02C01I}
 * @brief bpu to set bpu core use fw mem information
 *
 * @param[in] core: the valid bpu core
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_config_fw_range(struct bpu_core *core)
{
	int16_t hyper_num = 0, hyper_idx = -1;
	struct bpu_core *tmp_core;
	size_t offset;
	struct bpu_core_mem *fw_mem;
	struct bpu_core_mem *fw_range = &g_bpu->fw_range;

	if (core == NULL) {
		return;
	}

	fw_mem = &core->inst.fw_mem;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (hyper_idx < tmp_core->hyper_idx) {
			hyper_idx = tmp_core->hyper_idx;
		}
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	hyper_num = 4;
#else
	hyper_num = hyper_idx + 1;
#endif

	if ((hyper_num > 0) && (core->hyper_idx >= 0)) {
		fw_mem->size = fw_range->size / ((uint16_t)hyper_num);
		offset = fw_mem->size * (uint32_t)core->hyper_idx;
		fw_mem->phy_addr = fw_range->phy_addr + offset;
	}

#ifdef __linux__
	uint64_t fw_boot_range[2];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	if (of_property_read_u64_array(((struct bpu_core_hp *)(core->hyper))->dev->of_node, "fw-boot-addr", fw_boot_range, 2u)) {
		fw_boot_range[0] = fw_mem->phy_addr;
		fw_boot_range[1] = fw_mem->size;
	}

	if (fw_boot_range[1] != fw_mem->size) {
		bpu_pr_err("BPU: Makesure core(%d) hp fw boot range size(0x%llx != 0x%llx) set correct!\n",
				fw_boot_range[1], fw_mem->size);
	}

	fw_mem->os_iova_addr = fw_boot_range[0];
#endif
}
EXPORT_SYMBOL(bpu_core_config_fw_range);


/**
 * @brief init locks in bpu_user struct
 *
 * @param[in] buser: bpu user struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_user_lock_init(struct bpu_user *buser)
{

#if __linux__
	osal_waitqueue_init(&buser->poll_wait);
#elif __QNX__
	os_poll_wait_init((os_poll_wait_t *)&buser->notify);
#endif
	osal_spin_init(&buser->spin_lock);
	osal_mutex_init(&buser->m_lock);
	osal_complete_init(&buser->no_task_comp);
}


/**
 * @brief init datas in bpu_user struct
 *
 * @param[in] bpu_dev: bpu struct pointer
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
#ifdef __linux__
struct bpu_user *bpu_user_data_init(struct bpu *bpu_dev)
#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct bpu_user *bpu_user_data_init(struct bpu *bpu_dev, resmgr_context_t *ctp)
#endif
{
	int32_t ret;
	uint32_t user_pid;
	struct bpu_user *buser;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	buser = (struct bpu_user *)osal_kzalloc(sizeof(struct bpu_user), OSAL_KMALLOC_KERNEL);
	if (buser == NULL) {

		bpu_pr_err("BPU: Can't alloc user mem");
		return NULL;
	}

	bpu_user_lock_init(buser);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	buser->id_bitmap = osal_kzalloc(BITS_TO_U64(BPU_MAX_ID_NUM) * sizeof(uint64_t),
						OSAL_KMALLOC_KERNEL);
	if (buser->id_bitmap == NULL) {
		osal_kfree(buser);
		bpu_pr_err("BPU: Can't alloc user record id bitmap\n");
		return NULL;
	}

	/* init fifo which report to userspace */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_fifo_alloc(&buser->done_task_fifo,
			(uint32_t)(BPU_CORE_RECORE_NUM * sizeof(struct user_bpu_task)), OSAL_KMALLOC_KERNEL);
	if (ret != 0) {
		osal_kfree((void *)buser);
		bpu_pr_err("BPU: Can't alloc user fifo dev mem");
		return NULL;
	}

#ifdef __linux__
	user_pid = osal_get_pid();
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	user_pid = ctp->info.pid;
#endif

	buser->id = (uint64_t)(user_pid
				| ((uint64_t)osal_get_random_u32() << USER_RANDOM_SHIFT));

	buser->host = (void *)bpu_dev;
	buser->is_alive = 1;
	buser->version = 0;
	buser->update = 0;
	buser->running_task_num = 0;

	return buser;
}
#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_open(struct inode *ind, struct file *filp)
{
	struct bpu *bpu_dev = container_of(ind->i_cdev, struct bpu, c_dev);
	struct bpu_user *buser;
	uint64_t flags;
	int32_t ret;

	osal_mutex_lock(&bpu_dev->m_lock);
	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* first open init something files */
		ret = bpu_sched_start(bpu_dev);
		if (ret != 0) {
			osal_mutex_unlock(&bpu_dev->m_lock);
			bpu_pr_err("BPU sched start failed\n");
			return -EFAULT;
		}
	}

	buser = bpu_user_data_init(bpu_dev);
	if (buser == NULL) {
		osal_mutex_unlock(&bpu_dev->m_lock);
		return -ENOMEM;
	}

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	spin_lock(&bpu_dev->user_spin_lock);
	osal_list_add(&buser->list, &g_bpu->user_list);
	osal_spin_unlock(&bpu_dev->user_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);

	/* replace user the private to store user */
	filp->private_data = buser;

	osal_atomic_inc(&bpu_dev->open_counter);
	osal_mutex_unlock(&bpu_dev->m_lock);

	return 0;
}
#endif
/**
 * @brief release bpu resources
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void release_real_bpu(struct bpu *bpu_dev)
{
	uint64_t flags;
	struct bpu_task_group *tmp_group, *tmp_group_next;

	bpu_sched_stop(bpu_dev);

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	osal_spin_lock(&bpu_dev->group_spin_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry_safe(tmp_group, tmp_group_next, &g_bpu->group_list, list) {
		osal_list_del((osal_list_head_t *)tmp_group);
		osal_kfree((void *)tmp_group);
	}

	osal_spin_unlock(&bpu_dev->group_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);
}

/**
 * @brief release bpu user resources
 *
 * @param[in] bpu_dev: bpu struct pointer
 * @param[in] buser: bpu user struct pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void release_user_resource(struct bpu *bpu_dev, struct bpu_user *buser)
{
	uint64_t flags;
	struct bpu_task_group *tmp_group, *tmp_group_next;

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	osal_spin_lock(&bpu_dev->group_spin_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry_safe(tmp_group, tmp_group_next, &g_bpu->group_list, list) {
		if (tmp_group->user_id == buser->id) {
			osal_list_del((osal_list_head_t *)tmp_group);
			osal_kfree((void *)tmp_group);
		}
	}

	osal_spin_unlock(&bpu_dev->group_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);
}


/**
 * @brief release bpu user datas
 *
 * @param[in] bpu_dev: bpu struct pointer
 * @param[in] buser: bpu user struct pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_user_data_deinit(struct bpu *bpu_dev, struct bpu_user *buser)
{
	uint64_t k, nr;
	uint64_t flags;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	nr = BITS_TO_U64(BPU_MAX_ID_NUM);
	for (k = 0; k < nr; k++) {
		g_bpu->id_bitmap[k] ^= buser->id_bitmap[k];
	}

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);

	osal_spin_lock(&g_bpu->user_spin_lock);
	osal_list_del((osal_list_head_t *)buser);
	osal_spin_unlock(&g_bpu->user_spin_lock);

	osal_fifo_free(&buser->done_task_fifo);
	osal_kfree((void *)buser->id_bitmap);
	osal_kfree((void *)buser);

	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);
}
#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief bpu framework deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_release(struct inode *ind, struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu *bpu_dev = (struct bpu *)buser->host;

	osal_mutex_lock(&bpu_dev->m_lock);
	buser->is_alive = 0;

	osal_atomic_dec(&bpu_dev->open_counter);

	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* release the real bpu*/
		release_real_bpu(bpu_dev);
	} else {
		/* delete the user special group*/
		release_user_resource(bpu_dev, buser);
	}

	bpu_user_data_deinit(bpu_dev, buser);

	filp->private_data = NULL;

	osal_mutex_unlock(&bpu_dev->m_lock);

	return 0;
}
#endif
/**
 * @NO{S04E02C01I}
 * @brief register bpu core to bpu framework
 * 			all bpu core need register to bpu framework, bpu framework
 * 			can use record to access and control each bpu core
 *
 * @param[in] core: bpu core instance pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_register(struct bpu_core *core)
{
	uint64_t flags;

	if (g_bpu == NULL) {
		bpu_pr_err("bpu not inited!\n");
		return -ENODEV;
	}

	if (core == NULL) {
		bpu_pr_err("BPU: Register Invalid core!\n");
		return -EINVAL;
	}

	/*
	 * add to bpu core list
	 * only add/del when bpu core module insmod, so not use
	 * lock protect when list for each. (violate checklist B13)
	 */
	osal_mutex_lock(&g_bpu->m_lock);
	if (g_bpu_hw_io != NULL) {
		if (core->inst.hw_io_ver != g_bpu_hw_io->version) {
			bpu_pr_err("%s: Register invalid [0x%x] bpu core version(0x%x)\n",
					__func__, g_bpu_hw_io->version, core->inst.hw_io_ver);
			osal_mutex_unlock(&g_bpu->m_lock);
			return -EINVAL;
		}
	}
	osal_spin_lock_irqsave(&g_bpu->spin_lock, &flags);
	osal_list_add_tail((struct list_head *)core, &g_bpu->core_list);
	osal_spin_unlock_irqrestore(&g_bpu->spin_lock, &flags);
	core->host = g_bpu;
	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	core->hw_io = g_bpu_hw_io;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
	osal_mutex_unlock(&g_bpu->m_lock);

	return 0;
}
EXPORT_SYMBOL(bpu_core_register);

/**
 * @NO{S04E02C01I}
 * @brief unregister bpu core from bpu framework
 * 			when not use bpu core, need unregister from bpu framework
 *
 * @param[in] core: bpu core instance pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_unregister(struct bpu_core *core)
{
	uint64_t flags;

	if (g_bpu == NULL) {
		bpu_pr_err("bpu not inited!\n");
		return;
	}

	if (core == NULL) {
		bpu_pr_err("BPU: Unregister Invalid core!\n");
		return;
	}

	/* del to bpu core list */
	osal_mutex_lock(&g_bpu->m_lock);
	core->host = NULL;
	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	core->hw_io = g_bpu_hw_io;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
	osal_spin_lock_irqsave(&g_bpu->spin_lock, &flags);
	osal_list_del((osal_list_head_t *)core);
	osal_spin_unlock_irqrestore(&g_bpu->spin_lock, &flags);
	osal_mutex_unlock(&g_bpu->m_lock);
}
EXPORT_SYMBOL(bpu_core_unregister);
#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief register bpu core extend operation
 * 			registed operations will be used when bpu hw operations
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops)
{
	int32_t ret;

	if (g_bpu == NULL) {
		return -ENODEV;
	}

	if (g_bpu->extra_ops != NULL) {
		return -EBUSY;
	}

	if (ops->driver != NULL) {
		ret = platform_driver_register(ops->driver);
		if (ret != 0) {
			bpu_pr_err("bpu stl driver register failed: %d\n", ret);
			return ret;
		}
	}

	g_bpu->extra_ops = ops;

	return 0;
}
EXPORT_SYMBOL(bpu_extra_ops_register);

/**
 * @NO{S04E02C01I}
 * @brief report bpu error to extra callback
 *
 * @param[in] hw_core: bpu core hardware instances
 * @param[in] info: error info
 * @param[in] data: error data
 * @param[in] error: error number
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t error)
{
	int32_t ret;
	struct bpu_core *core;

	if (hw_core == NULL) {
		return;
	}

	if (g_bpu == NULL) {
		return;
	}

	if (g_bpu->extra_ops == NULL) {
		return;
	}

	if (g_bpu->extra_ops->report == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core = (struct bpu_core *)hw_core->host;
	if (core == NULL) {
		return;
	}
	ret = g_bpu->extra_ops->report(core->stl_dev, info, data, error);
	if (ret < 0) {
		bpu_pr_err("bpu report extra info failed\n");
	}
}
EXPORT_SYMBOL(bpu_extra_ops_report);

/**
 * @NO{S04E02C01I}
 * @brief unregister bpu core extend operation
 * 			unregisted operations which not need by bpu hw operations.
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointerd
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_extra_ops_unregister(const struct bpu_extra_ops *ops)
{
	if (g_bpu != NULL) {
		if (g_bpu->extra_ops == ops) {
			if (g_bpu->extra_ops->driver != NULL) {
				platform_driver_unregister(g_bpu->extra_ops->driver);
			}
			g_bpu->extra_ops = NULL;
		}
	}
}
EXPORT_SYMBOL(bpu_extra_ops_unregister);

struct class bpu_class = {
	.name = "bpu",
	.owner = THIS_MODULE,
};
EXPORT_SYMBOL(bpu_class);

/**
 * @NO{S04E02C01I}
 * @brief register bpu misc dev to kernel
 *
 * @param[in] bpu_dev: bpu struct pointer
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
static int32_t bpu_misc_dev_init(struct bpu *bpu_dev)
{
	int32_t ret;
	static const struct file_operations bpu_fops = {
		.owner		= THIS_MODULE,
		.open		= bpu_open,
		.release	= bpu_release,
		.read		= bpu_read,
		.write		= bpu_write,
		.poll		= bpu_poll,
		.unlocked_ioctl = bpu_ioctl,
		.compat_ioctl = bpu_ioctl,
		.mmap		= bpu_mmap,
	};
	struct device *devf = NULL;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	bpu_dev->name = kasprintf(GFP_KERNEL, "bpu");
	if (bpu_dev->name == NULL) {
		bpu_pr_err("failed to alloc bpu framework name\n");
		return -1;
	}

	ret = class_register(&bpu_class);
	if (ret < 0) {
		bpu_pr_err("bpu class init failed\n");
		kfree(bpu_dev->name);
		return ret;
	}

	ret = alloc_chrdev_region(&bpu_dev->devt, 0, 1, bpu_dev->name);
	if (ret) {
		bpu_pr_err("bpu alloc chrdev region err with ret %d!\n", ret);
		class_unregister(&bpu_class);
		kfree(bpu_dev->name);
		return ret;
	}

	cdev_init(&bpu_dev->c_dev, &bpu_fops);
	bpu_dev->c_dev.owner = THIS_MODULE;

	ret = cdev_add(&bpu_dev->c_dev, bpu_dev->devt, 1);
	if (ret) {
		unregister_chrdev_region(bpu_dev->devt, 1);
		class_unregister(&bpu_class);
		kfree(bpu_dev->name);
		bpu_pr_err("bpu add cdev failed %d\n",ret);
		return ret;
	}

	devf = device_create(&bpu_class, NULL, bpu_dev->devt, NULL, bpu_dev->name);
	if (IS_ERR(devf)) {
		bpu_pr_err("create bpu device fail!\n");
		cdev_del(&bpu_dev->c_dev);
		unregister_chrdev_region(bpu_dev->devt, 1);
		class_unregister(&bpu_class);
		kfree(bpu_dev->name);
		return ret;
	}
	bpu_dev->dev = devf;

	return 0;
}

static void bpu_misc_dev_deinit(struct bpu *bpu_dev)
{
	device_destroy(&bpu_class, bpu_dev->devt);
	unregister_chrdev_region(bpu_dev->devt, 1);
	cdev_del(&bpu_dev->c_dev);
	class_unregister(&bpu_class);
	kfree(bpu_dev->name);
}
#endif
/**
 * @brief init bpu firmware range
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_fw_range_init(struct bpu *bpu_dev)
{
	struct device_node *cnode, *rnode;
	struct resource reserved_mem;

	rnode = of_find_node_by_path("/reserved-memory");
	if (rnode == NULL) {
		return;
	}

	cnode = of_find_node_by_name(rnode, "bpu_region");
	if (cnode != NULL) {
		if (of_address_to_resource(cnode, 0, &reserved_mem) == 0) {
			bpu_dev->fw_range.phy_addr = reserved_mem.start;
			bpu_dev->fw_range.size = resource_size(&reserved_mem);
		}
	}
}
#ifdef __linux__
/**
 * @brief init bpu shared iova range
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_iova_init(struct bpu *bpu_dev)
{
	int32_t ret;
	struct device_node *iova_node;
	const char *status;
	uint64_t shared_iova[2];

	iova_node = of_find_node_by_name(NULL, "bpu_shared_iova");
	if (iova_node == NULL) {
		osal_pr_info("No shared iova node found, use default iova\n");
		return 0;
	}

	ret = of_property_read_u64_array(iova_node, "region", shared_iova, 2);
	if (ret != 0) {
		bpu_pr_err("get bpu shared region failed\n");
		return -EINVAL;
	}

	ret = of_property_read_string(iova_node, "status", &status);
	if (ret != 0) {
		bpu_pr_err("get bpu shared region status failed\n");
		return -EINVAL;
	}

	/* shared iova disabled */
	if (strcmp(status, "okay")) {
		bpu_dev->domain = NULL;
		return 0;
	}

	ret = bpu_iova_domain_create(bpu_dev, shared_iova[0], shared_iova[1]);
	if (ret != 0) {
		bpu_pr_err("bpu iova domain create failed\n");
		return -EINVAL;
	}

	return 0;
}
#endif
/**
 * @brief init locks in bpu struct
 *
 * @param[in] bpu_dev: bpu struct pointer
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
static void bpu_dev_data_lock_init(struct bpu *bpu_dev)
{
	osal_atomic_set(&bpu_dev->open_counter, 0);
	osal_mutex_init(&bpu_dev->m_lock);
	osal_spin_init(&bpu_dev->spin_lock);
	osal_spin_init(&bpu_dev->user_spin_lock);
	osal_spin_init(&bpu_dev->group_spin_lock);
	osal_spin_init(&bpu_dev->sched_spin_lock);
}

/**
 * @brief init lists in bpu struct
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_dev_data_list_init(struct bpu *bpu_dev)
{
	osal_list_head_init(&bpu_dev->core_list);
	osal_list_head_init(&bpu_dev->user_list);
	osal_list_head_init(&bpu_dev->group_list);
}

/**
 * @brief init datas in bpu struct
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_dev_data_init(struct bpu *bpu_dev)
{
	bpu_dev_data_lock_init(bpu_dev);
	bpu_dev_data_list_init(bpu_dev);
	bpu_fw_range_init(bpu_dev);
}

/**
 * @brief alloc bpu struct
 *
 * @return bpu struct pointer
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu *bpu_dev_alloc(void)
{
	struct bpu *bpu_dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_dev = (struct bpu *)osal_kzalloc(sizeof(struct bpu), OSAL_KMALLOC_KERNEL);
	if (bpu_dev == NULL) {
		bpu_pr_err("BPU: Can't alloc bpu mem\n");
		return NULL;
	}
	g_bpu = bpu_dev;

	bpu_dev_data_init(bpu_dev);

	return bpu_dev;
}
#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief Linux module init function
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init bpu_init(void)
{
	int32_t ret;
	struct bpu *bpu_dev;
	struct bpu_core_mem *id_info_mem;
	struct ion_device *hb_ion_dev;

	bpu_dev = bpu_dev_alloc();
	if (bpu_dev == NULL) {
		return -1;
	}

	bpu_dev->id_bitmap = kmalloc_array(BITS_TO_U64(BPU_MAX_ID_NUM),
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			sizeof(unsigned long), GFP_KERNEL | __GFP_ZERO);
	if (bpu_dev->id_bitmap == NULL) {
		bpu_pr_err("BPU: Can't alloc bpu id bitmap\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_dev;
	}

	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev != NULL) {
		bpu_dev->mem_client = ion_client_create(hb_ion_dev, "bpu");
		if (IS_ERR((void *)bpu_dev->mem_client)) {
			bpu_pr_err("%s: Create bpu ion client failed!!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
	}

	id_info_mem = &bpu_dev->id_info_mem;
	id_info_mem->size = DFT_ID_INFO_MEM_SIZE;
	ret = bpu_memory_allocate(id_info_mem->size, &id_info_mem->phy_addr,
			&id_info_mem->addr, &id_info_mem->reserved);
	if (ret < 0) {
		bpu_pr_err("%s: Get bpu id info memory failed!!\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_destroy_ion;
	}

	ret = bpu_misc_dev_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu device failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_mem;
	}

	ret = bpu_sys_system_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu sub system failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_misc_dev;
	}

	ret = bpu_iova_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Create bpu iova failed, shared iova not supported\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_sys_system;
	}

	return 0;

err_free_bpu_sys_system:
	bpu_sys_system_exit(bpu_dev);
err_free_bpu_misc_dev:
	bpu_misc_dev_deinit(bpu_dev);
err_free_bpu_mem:
	(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
			id_info_mem->addr, id_info_mem->reserved);
	g_bpu = NULL;
err_destroy_ion:
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_client_destroy(bpu_dev->mem_client);
err_free_bpu_bitmap:
	kfree((void *)bpu_dev->id_bitmap);
err_free_bpu_dev:
	kfree((void *)bpu_dev);

	return -1;
}

/**
 * @NO{S04E02C01I}
 * @brief Linux module exit function
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit bpu_exit(void)
{
	struct bpu *bpu_dev = g_bpu;
	struct bpu_core_mem *id_info_mem = &bpu_dev->id_info_mem;

	if (bpu_dev != NULL) {
		bpu_sys_system_exit(bpu_dev);
		bpu_misc_dev_deinit(bpu_dev);
		(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
				id_info_mem->addr, id_info_mem->reserved);
		if (bpu_dev->mem_client != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			ion_client_destroy(bpu_dev->mem_client);
		}
		if (bpu_dev->domain != NULL) {
			bpu_iova_domain_destory(bpu_dev);
		}
		kfree((void *)bpu_dev->id_bitmap);
		kfree((void *)bpu_dev);

		g_bpu = NULL;
	}
}

module_init(bpu_init);
module_exit(bpu_exit);

MODULE_DESCRIPTION("Driver for Horizon BPU");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");
#endif

#ifdef __QNX__
/**
 * @NO{S04E02C01I}
 * @brief report bpu error to extra callback
 *
 * @param[in] hw_core: bpu core hardware instances
 * @param[in] info: error info
 * @param[in] data: error data
 * @param[in] error: error number
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01

void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t bpu_error)
{

	int32_t ret;
	struct bpu_core *core;

	if (hw_core == NULL) {
		return;
	}

	if (g_bpu == NULL) {
		return;
	}

	if (g_bpu->extra_ops == NULL) {
		return;
	}

	if (g_bpu->extra_ops->report == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core = (struct bpu_core *)hw_core->host;
	if (core == NULL) {
		return;
	}

	ret = g_bpu->extra_ops->report(core->stl_dev, info, data, bpu_error);
	if (ret < 0) {
		bpu_pr_err("bpu report extra info failed\n");
	}

}
EXPORT_SYMBOL(bpu_extra_ops_report);

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops ioctl implementation
 *
 * @param[in] tmp_user: bpu user to serve
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_ioctl_impl(struct bpu_user *tmp_user, uint32_t cmd, uint64_t arg)
{
	struct bpu_task_group *group;

	struct bpu_group tmp_group;
	uint64_t tmp_val;
	uint32_t tmp_err;
	uint32_t group_id;
	int32_t ret = 0;

	osal_mutex_t *g_bpu_m_lock = &g_bpu->m_lock;

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_GROUP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_group, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		group_id = tmp_group.group_id;

		osal_mutex_lock(g_bpu_m_lock);

		group = bpu_find_group(group_id);
		if (group != NULL) {
			if (tmp_group.prop <= 0u) {
				bpu_delete_group(group_id);
				osal_mutex_unlock(g_bpu_m_lock);
				break;
			}
			group->proportion = (int32_t)tmp_group.prop;
		} else {
			if (tmp_group.prop <= 0u) {
				osal_mutex_unlock(g_bpu_m_lock);
				break;
			}
			group = bpu_create_group(group_id);
			if (group != NULL) {
				group->proportion = (int32_t)tmp_group.prop;
				if (bpu_group_user(group_id) != 0u) {
					group->user_id = tmp_user->id;
				}
			} else {
				osal_mutex_unlock(g_bpu_m_lock);
				bpu_pr_err("BPU create group(%u)(%u) prop(%u) error\n",
						bpu_group_id(group_id),
						bpu_group_user(group_id),
						tmp_group.prop);
				return -EINVAL;
			}
		}
		osal_mutex_unlock(g_bpu_m_lock);
		osal_pr_debug("BPU set group(%u)(%u) prop [%u]\n",
				bpu_group_id(group_id),
				bpu_group_user(group_id),
				tmp_group.prop);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_GROUP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_group, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		group_id = tmp_group.group_id;

		osal_mutex_lock(g_bpu_m_lock);
		group = bpu_find_group(group_id);
		if (group != NULL) {
			tmp_group.prop = (uint32_t)group->proportion;
			tmp_group.ratio = bpu_task_group_ratio(group);
		}
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_group, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		break;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_ID:
		osal_mutex_lock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_val = find_next_zero_bit((void *)g_bpu->id_bitmap, BPU_MAX_ID_NUM - 1u, 1);
		if (tmp_val < 1u || tmp_val >= (u64)BPU_MAX_ID_NUM - 1u) {
			osal_mutex_unlock(g_bpu_m_lock);
			bpu_pr_err("BPU: Can't get bpu global id\n");
			return -EFAULT;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_set_bit((long)tmp_val, (void *)g_bpu->id_bitmap);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_set_bit((long)tmp_val, (void *)tmp_user->id_bitmap);
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_val, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_PUT_ID:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_val, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		if (tmp_val < 1u || tmp_val >= (u64)BPU_MAX_ID_NUM - 1u) {
			osal_mutex_unlock(g_bpu_m_lock);
			bpu_pr_err("BPU: To put invalid bpu global id(%lu)\n", tmp_val);
			return -EFAULT;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_clear_bit((long)tmp_val, (void *)tmp_user->id_bitmap);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_clear_bit((long)tmp_val, (void *)g_bpu->id_bitmap);
		osal_mutex_unlock(g_bpu_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_UPDATE:
		osal_mutex_lock(g_bpu_m_lock);
		tmp_user->update = 1;
#if defined(__linux__)
		osal_wake_up(&tmp_user->poll_wait);
#elif __QNX__
		os_poll_wait_wake((os_poll_wait_t *)&tmp_user->notify);
#endif

		osal_mutex_unlock(g_bpu_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_USER_VERSION:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_val, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		tmp_user->version = tmp_val;

		osal_pr_debug("tmp_user->version %lx\n",tmp_user->version);
		tmp_val = g_bpu->id_info_mem.size;
		osal_pr_debug("tmp_val %lx\n", tmp_val);
		osal_mutex_unlock(g_bpu_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_val, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("BPU: copy data to userspace failed\n");
			return -EFAULT;
		}
		osal_pr_debug("BPU_USER_VERSION\n");
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_ERR_REPORT:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_err, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: BPU: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(g_bpu_m_lock);
		//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
		bpu_extra_ops_report(NULL, 0, tmp_err, 2);
		osal_mutex_unlock(g_bpu_m_lock);
		break;
	default:
		bpu_pr_err("%s: BPU invalid ioctl argument\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @return the VFS ioctl callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int bpu_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *tmp_user = (struct bpu_user *)ocb->reserved;
	uint16_t d_size = 0;
	int ret;

	ret = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (ret != _RESMGR_DEFAULT) {
		bpu_pr_err("iofunc devctrl failed\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((uint32_t)IOCGROUP(msg->i.dcmd) != BPU_IOC_MAGIC)
		return -ENOTTY;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = bpu_ioctl_impl(tmp_user, (uint32_t)msg->i.dcmd, (uint64_t)_DEVCTL_DATA(msg->i));
	// if (ret == 0) {
	// 	bpu_pr_err("bpu iofunc devctrl failed, cmd %x\n", msg->i.dcmd);
	// 	return ret;
	// }
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	d_size = msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops poll callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] wait: linux vps poll table pointer
 *
 * @return the VFS poll callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_poll(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint32_t mask = 0;
	if(ocb->reserved == NULL)
		return 0;
	osal_pr_debug("bpu_poll \n");
	osal_mutex_lock(&buser->m_lock);

	if (buser->update > 0) {
		mask |= (uint32_t)_NOTIFY_COND_INPUT;
		buser->update = 0;
	}

	osal_mutex_unlock(&buser->m_lock);
	osal_pr_debug("bpu_poll mask %d\n",mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return iofunc_notify(ctp, msg, buser->notify, mask, NULL, NULL);
;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *user = (struct bpu_user *)ocb->reserved;/*PRQA S ALL*/
	// struct bpu *bpu = (struct bpu *)user->host;/*PRQA S ALL*/
	int32_t ret;
	char *buf;
	int nbytes = 0;

	osal_pr_debug("bpu_read\n");
	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		bpu_pr_err("iofunc_read_verify failed\n");
		return ret;
	}

	// if (msg->i.nbytes < sizeof(struct user_bpu_fc)) {
	// 	bpu_pr_err("Read buf too small (%d). Read buf need at least %d bytes!",
	// 			msg->i.nbytes, sizeof(struct user_bpu_fc));
	// 			return ERANGE;
	// }

	/* check if message buffer is too short */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	nbytes = msg->i.nbytes;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if ((uint32_t)nbytes > ctp->msg_max_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		nbytes = ctp->msg_max_size;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	buf = (char *)(&msg->i + 1);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_read_with_user(NULL, user, buf, nbytes);
	if (ret < 0) {
		bpu_pr_err("bpu core read %d bytes failed\n", nbytes);
		return -EIO;
	} else {
		_IO_SET_READ_NBYTES(ctp, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		return _RESMGR_PTR(ctp, buf, ret);
	}

}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *user = (struct bpu_user *)ocb->reserved;
	int32_t ret;
	char *buf, *tmp_buf = NULL;
	int32_t nbytes;

	ret = iofunc_write_verify(ctp, msg, (iofunc_ocb_t*)ocb, NULL);
	if (ret != EOK) {
		return ret;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((msg->i.xtype & (uint32_t)_IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		return ENOSYS;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	nbytes = msg->i.nbytes;
	if (nbytes <= 0) {
		_IO_SET_WRITE_NBYTES(ctp, 0);
		return _RESMGR_NPARTS(0);
	}
	/* check if message buffer is too short */
	if ((sizeof(msg->i) + (uint32_t)nbytes) > ctp->msg_max_size) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_buf = (char *)osal_malloc(nbytes);
		if (tmp_buf == NULL) {
				return ENOMEM;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		ret = resmgr_msgread(ctp, tmp_buf, nbytes, sizeof(msg->i));
		if (ret < 0) {
			osal_free(tmp_buf);
			return ret;
		}

		buf = tmp_buf;
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		buf = ((char *)msg) + sizeof(msg->i);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_write_with_user(NULL, user, buf, nbytes);
	if (tmp_buf != NULL) {
		osal_free(tmp_buf);
	}

	if (ret == 0) {
		return EAGAIN;
	}

	if (ret > 0) {
		_IO_SET_WRITE_NBYTES(ctp, ret);
		return _RESMGR_NPARTS(0);
	}

	return EIO;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct qnx_osdev *qnx_osdevp = container_of(handle, struct qnx_osdev, iofunc_attr);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct bpu *bpu_dev = container_of(qnx_osdevp, struct bpu, osdev);
	struct bpu_user *buser;
	iofunc_ocb_t *ocb;
	uint64_t flags;
	int32_t ret;

	ThreadCtl(_NTO_TCTL_IO_PRIV, NULL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		bpu_pr_err("%s:alloc ocb mem failed\n", __func__);
		return -ENOMEM;
	}
	iofunc_attr_lock(&bpu_dev->osdev.iofunc_attr);
	ret = iofunc_ocb_attach(ctp, msg, ocb, &bpu_dev->osdev.iofunc_attr, NULL);
	iofunc_attr_unlock(&bpu_dev->osdev.iofunc_attr);
	if (ret != 0) {
		osal_free(ocb);
		bpu_pr_err("attach ocb failed\n");
		return ret;
	}

	osal_mutex_lock(&bpu_dev->m_lock);
	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* first open init something files */
		ret = bpu_sched_start(bpu_dev);
		if (ret != 0) {
			osal_mutex_unlock(&bpu_dev->m_lock);
			bpu_pr_err("BPU sched start failed\n");
			return -EFAULT;
		}
	}

	buser = bpu_user_data_init(bpu_dev, ctp);
	if (buser == NULL) {
		osal_mutex_unlock(&bpu_dev->m_lock);
		return -ENOMEM;
	}

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	osal_spin_lock(&bpu_dev->user_spin_lock);
	osal_list_add(&buser->list, &g_bpu->user_list);
	osal_spin_unlock(&bpu_dev->user_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);

	/* replace user the private to store user */
	ocb->reserved = buser;

	osal_atomic_inc(&bpu_dev->open_counter);
	osal_mutex_unlock(&bpu_dev->m_lock);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief bpu framework deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu *bpu_dev;

	if (buser == NULL) {
		bpu_pr_err("buser is null \n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	bpu_dev = (struct bpu *)buser->host;

	osal_mutex_lock(&bpu_dev->m_lock);
	buser->is_alive = 0;

	osal_atomic_dec(&bpu_dev->open_counter);

	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* release the real bpu*/
		release_real_bpu(bpu_dev);
	} else {
		/* delete the user special group*/
		release_user_resource(bpu_dev, buser);
	}

	bpu_user_data_deinit(bpu_dev, buser);

	ocb->reserved = NULL;

	osal_mutex_unlock(&bpu_dev->m_lock);
	iofunc_attr_lock(&bpu_dev->osdev.iofunc_attr);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&bpu_dev->osdev.iofunc_attr);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ocb);
	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief register bpu core extend operation
 * 			registed operations will be used when bpu hw operations
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02

int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops, int (*probe)(struct platform_device *pdev))
{
	struct platform_device *pdev = NULL;

	if (g_bpu == NULL) {
		return -ENODEV;
	}

	if (g_bpu->extra_ops != NULL) {
		return -EBUSY;
	}

	if (ops->init != NULL) {
		pdev = qnx_drv_register_device("bpu-stl", "hobot,hobot-bpu-stl", probe);
		if (pdev == NULL) {
			bpu_pr_err("bpu stl driver register failed\n");
			return -EFAULT;
		}
	}

	g_bpu->extra_ops = ops;
	ops->device = pdev;

	return 0;
}
EXPORT_SYMBOL(bpu_extra_ops_register);

/**
 * @NO{S04E02C01I}
 * @brief unregister bpu core extend operation
 * 			unregisted operations which not need by bpu hw operations.
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointerd
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_extra_ops_unregister(const struct bpu_extra_ops *ops)
{

	if (g_bpu != NULL) {
		if (g_bpu->extra_ops == ops) {
			// if (g_bpu->extra_ops->driver != NULL) {
			// 	platform_driver_unregister(g_bpu->extra_ops->driver);
			// }
			g_bpu->extra_ops = NULL;
		}
	}

}
EXPORT_SYMBOL(bpu_extra_ops_unregister);

/**
 * @NO{S04E02C01I}
 * @brief register bpu misc dev to kernel
 *
 * @param[in] bpu_dev: bpu struct pointer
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t bpu_create_resmgr(struct bpu *bpu_dev)
{
	static pthread_attr_t pthread_default_attr;
	thread_pool_attr_t pool_attr;
	// static const struct file_operations bpu_fops = {
	// 	.owner		= THIS_MODULE,
	// 	.open		= bpu_open,
	// 	.release	= bpu_release,
	// 	.read		= bpu_read,
	// 	.write		= bpu_write,
	// 	.poll		= bpu_poll,
	// 	.unlocked_ioctl = bpu_ioctl,
	// 	.compat_ioctl = bpu_ioctl,
	// 	.mmap		= bpu_mmap,
	// };

	// bpu_dev->osdev.miscdev.minor = MISC_DYNAMIC_MINOR;
	// bpu_dev->osdev.miscdev.name = "bpu";
	// bpu_dev->osdev.miscdev.fops = &bpu_fops;

	// ret = misc_register(&bpu_dev->osdev.miscdev);
	// if (ret != 0) {
	// 	bpu_pr_err("Register bpu device failed\n");
	// 	return ret;
	// }
	ThreadCtl(_NTO_TCTL_IO, NULL);
	bpu_dev->osdev.dpp = dispatch_create();
	if (bpu_dev->osdev.dpp == NULL) {
		bpu_pr_err("Unable to allocate dispatch handle.\n");
		return -EFAULT;
	}
	memset(&bpu_dev->osdev.resmgr_attr, 0, sizeof(bpu_dev->osdev.resmgr_attr));
	bpu_dev->osdev.resmgr_attr.nparts_max = 1;
	bpu_dev->osdev.resmgr_attr.msg_max_size = 2048;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &bpu_dev->osdev.connect_funcs,
					_RESMGR_IO_NFUNCS, &bpu_dev->osdev.io_funcs);
	bpu_dev->osdev.connect_funcs.open = bpu_open;
	bpu_dev->osdev.io_funcs.devctl = bpu_ioctl;
	bpu_dev->osdev.io_funcs.notify = bpu_poll;
	bpu_dev->osdev.io_funcs.read = bpu_read;
	bpu_dev->osdev.io_funcs.write = bpu_write;
	bpu_dev->osdev.io_funcs.mmap = iofunc_mmap_default;
	bpu_dev->osdev.io_funcs.close_ocb = bpu_release;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	iofunc_attr_init(&bpu_dev->osdev.iofunc_attr, S_IFNAM | 0666, NULL, NULL);
	bpu_dev->osdev.iofunc_attr.nbytes = 2048;

	bpu_dev->osdev.link_id = resmgr_attach(bpu_dev->osdev.dpp, &bpu_dev->osdev.resmgr_attr, "/dev/bpu", _FTYPE_ANY, 0,
				&bpu_dev->osdev.connect_funcs, &bpu_dev->osdev.io_funcs, &bpu_dev->osdev.iofunc_attr);
	if (bpu_dev->osdev.link_id < 0) {
		dispatch_destroy(bpu_dev->osdev.dpp);
		bpu_pr_err("Unable to attach name.\n");
		return -EFAULT;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = bpu_dev->osdev.dpp;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (resmgr_context_t *(*)(dispatch_t *))dispatch_context_alloc;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (resmgr_context_t *(*)(resmgr_context_t *))dispatch_block;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func =  (void (*)(resmgr_context_t *))dispatch_unblock;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (int (*)(resmgr_context_t *))dispatch_handler;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_free =  (void (*)(resmgr_context_t *))dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 10;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "bpu_drv_pool";
	if(pool_attr.attr == NULL) {
		init_default_attr(&pthread_default_attr);
		pool_attr.attr = &pthread_default_attr;
	}

	bpu_dev->osdev.tpp = (thread_pool_create(&pool_attr,
								POOL_FLAG_USE_SELF));
	if(bpu_dev->osdev.tpp == NULL) {
		bpu_pr_err("Unable to initialize thread pool.\n");
		dispatch_destroy(bpu_dev->osdev.dpp);
		return -EIO;
	}

	// /* start the threads, will not return */
	//thread_pool_start(tpp);

	return 0;
}

static int32_t bpu_creat_shm_object(struct bpu_core_mem *id_info_mem)
{
	char shm_name[32];
	int32_t fd;
	int32_t ret;

	snprintf(shm_name, sizeof(shm_name), "bpu_ion_shm_%d", id_info_mem->share_id);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	shm_unlink(shm_name);
	fd = shm_open(shm_name, O_RDWR | O_CREAT, 0666);
	if (fd == -1) {
		osal_pr_err("Open failed:%s\n", shm_name);
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	id_info_mem->fd = fd;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = shm_ctl(fd, SHMCTL_PHYS, (uint64_t)id_info_mem->phy_addr, (uint64_t)id_info_mem->size);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		close(fd);
		osal_pr_err("<%s:%d> Fail to do shm_ctl.\n", __func__, __LINE__);
		return ret;
	}
	osal_pr_debug("--ion_create_shm_object green green shm_ctl for share_id:%d, size:0x%lx\n", id_info_mem->share_id, id_info_mem->size);
	return 0;

}

static int32_t bpu_destory_shm_object(struct bpu_core_mem *id_info_mem)
{
	char shm_name[32];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	close(id_info_mem->fd);
	snprintf(shm_name, sizeof(shm_name), "bpu_ion_shm_%d", id_info_mem->share_id);
	shm_unlink(shm_name);
	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief Linux module init function
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu *bpu_init(void)
{
	int32_t ret;
	struct bpu *bpu_dev;
	struct bpu_core_mem *id_info_mem;
	struct ion_device *hb_ion_dev;

#ifdef ENABLE_QNX_SMMU
	struct ion_client *mem_ion_client;
#endif
	bpu_dev = bpu_dev_alloc();
	if (bpu_dev == NULL) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_dev->id_bitmap = (uint64_t *)osal_kmalloc(BITS_TO_U64(BPU_MAX_ID_NUM)*sizeof(unsigned long),
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			OSAL_KMALLOC_KERNEL);
	if (bpu_dev->id_bitmap == NULL) {
		bpu_pr_err("BPU: Can't alloc bpu id bitmap\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_dev;
	}
	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev != NULL) {
		bpu_dev->mem_client = ion_client_create(hb_ion_dev, "bpu");
		if (IS_ERR((void *)bpu_dev->mem_client)) {
			bpu_pr_err("%s: Create bpu ion client failed!!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
#ifdef ENABLE_QNX_SMMU
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		mem_ion_client = (struct ion_client *)bpu_dev->mem_client;
		mem_ion_client->smmu = bpu_get_smmu_handle();
		if (mem_ion_client->smmu == NULL) {
			bpu_pr_err("%s: No bpu ion smmu handle found!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
#endif
	}

	id_info_mem = &bpu_dev->id_info_mem;
	id_info_mem->size = DFT_ID_INFO_MEM_SIZE;
	ret = bpu_memory_allocate(id_info_mem->size, &id_info_mem->phy_addr,
			&id_info_mem->addr, &id_info_mem->reserved);
	if (ret < 0) {
		bpu_pr_err("%s: Get bpu id info memory failed!!\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_destroy_ion;
	}

	id_info_mem->share_id = 1;
	ret = bpu_creat_shm_object(id_info_mem);
	if (ret < 0) {
		bpu_pr_err("%s: creat shm object failed!!\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_destroy_ion;
	}
	ret = bpu_create_resmgr(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("bpu create resmger failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_mem;
	}

	ret = bpu_sys_system_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu sub system failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_misc_dev;
	}

	return bpu_dev;

err_free_bpu_misc_dev:
	g_bpu = NULL;
err_free_bpu_mem:
	bpu_destory_shm_object(id_info_mem);
	(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
			id_info_mem->addr, id_info_mem->reserved);
err_destroy_ion:
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_client_destroy(bpu_dev->mem_client);
err_free_bpu_bitmap:
	osal_kfree((void *)bpu_dev->id_bitmap);
err_free_bpu_dev:
	osal_kfree((void *)bpu_dev);

	return NULL;
}

/**
 * @NO{S04E02C01I}
 * @brief Linux module exit function
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_exit(void)
{
	struct bpu *bpu_dev = g_bpu;
	struct bpu_core_mem *id_info_mem = &bpu_dev->id_info_mem;

	if (bpu_dev != NULL) {
		bpu_sys_system_exit(bpu_dev);
		bpu_destory_shm_object(id_info_mem);
		(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
				id_info_mem->addr, id_info_mem->reserved);
		if (bpu_dev->mem_client != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			ion_client_destroy(bpu_dev->mem_client);
		}
		osal_kfree((void *)bpu_dev->id_bitmap);
		osal_kfree((void *)bpu_dev);

		g_bpu = NULL;
	}
}

void *bpu_drv_thread(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	sem_t *sem = (sem_t *)arg;
	struct bpu *bpu_ptr;

	bpu_ptr = bpu_init();
	if (bpu_ptr == NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		bpu_pr_err("bpu core Init Failed, ret %llx\n", (uint64_t)bpu_ptr);
		return NULL;
	}
	sem_post(sem);
	thread_pool_start(bpu_ptr->osdev.tpp);

	osal_pr_debug("bpu_drv_thread destory\n");
	thread_pool_destroy(bpu_ptr->osdev.tpp);
	sem_destroy(sem);
	bpu_exit();
	return NULL;
}

#endif
