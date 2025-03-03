/**
 * @file bpu_debug_qnx.c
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

#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "bpu_core.h"
#include <sysfs_api.h>
#include "bpu_ctrl.h"
#include "bpu_osdep.h"



/* Use for diagnose report payload code */
#define DIAG_ID	206

#define TRACE_MEM_SIZE	(0x100000)
#define BPU_MAX_SYSFS_SIZE  2048

#define SYSFS_BUF_ASSERT(max_len, len) \
	if ((len) >= (max_len)) {			\
		osal_pr_err("%s sysfs read buffer overlow, max_len:%d, len:%d",	\
			__func__, (max_len), (len));	\
		return -ENOMEM;	\
	}

/**
 * @brief linux sys show callback for bpu core ratio
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_ratio_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd!= NULL) {
			(void)core->hw_io->ops.cmd(&core->inst, (uint32_t)CORE_FW_RATIO, 0);
		}
	}

	return sprintf(buf, "%d\n", bpu_core_ratio(core));
}

/**
 * @brief linux sys show bpu core firmware version
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_fw_version_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t ret = 0;
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			ret = core->hw_io->ops.cmd(&core->inst, (uint32_t)BPU_FW_VERSION, 0);
		}
	}

	if (ret > 0)  {
		return sprintf(buf, "%d.%d.%d\n",
				((uint32_t)ret >> 16u) & 0xffu,
				((uint32_t)ret >> 8u) & 0xffu,
				(uint32_t)ret & 0xffu);
	} else {
		return sprintf(buf, "0.0.0\n");
	}
}

/**
 * @brief linux sys show callback for bpu core queue task number
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_queue_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	uint32_t cap = 0;
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		cap = core->hw_io->task_capacity - ((uint32_t)core->running_task_num);
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return sprintf(buf, "%d\n", cap);
}

/**
 * @brief linux sys show callback for bpu core processing tasks
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_task_running_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	struct bpu_task *tmp_task;
	osal_mutex_t *core_m_lock = &core->m_lock;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	uint64_t now_point;
	int32_t prio_num;
	uint64_t flags;
	int32_t i;
	int32_t ret;

	osal_mutex_lock(core_m_lock);
	if (core->hw_enabled == 0u) {
		osal_mutex_unlock(core_m_lock);
		return 0;
	}
	ret = sprintf(buf, "BPU Core[%d] limit(%d), prio buffer tasks[0x%x]\n",
			core->index, core->inst.task_buf_limit,
			bpu_prio_left_task_num(core->prio_sched));
	SYSFS_BUF_ASSERT(len , ret);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	ret += sprintf(buf + ret, "%s\t%s\t\t%s\t%s\t%s\t%s\n",
					"index",
					"id:hwid:uid",
					"group",
					"prio",
					"s_time",
					"p_time(us)");
	
	SYSFS_BUF_ASSERT(len , ret);
	now_point = bpu_get_time_point();
	prio_num = BPU_CORE_PRIO_NUM(core);
	for (i = prio_num - 1; i >= 0; i--) {
		osal_spin_lock_irqsave(core_spin_lock, &flags);
		osal_list_for_each_entry(tmp_task, &core->run_task_list[i], list) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			ret += sprintf(buf + ret,
					"%d\t%lld:%d:%lld\t%d:%d\t%d\t%lld\t%lld\n",
					tmp_task->index, tmp_task->info.id, tmp_task->hw_id, tmp_task->info.user_id,
					bpu_group_id(tmp_task->info.g_id), bpu_group_user(tmp_task->info.g_id),
					tmp_task->info.priority,
					tmp_task->start_point / NSEC_PER_MSEC,
					((int64_t)now_point - (int64_t)tmp_task->start_point) / NSEC_PER_USEC);
		}
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		ret += sprintf(buf + ret, "\n");
		SYSFS_BUF_ASSERT(len , ret);
	}
	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @brief linux sys show callback for bpu core processed tasks information
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_task_time_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	struct bpu_task *tmp_tasks;
	int32_t i;
	int32_t ret;
	int32_t task_num;
	tmp_tasks = (struct bpu_task *)osal_kzalloc((sizeof(struct bpu_task)
			* (uint32_t)BPU_CORE_RECORE_NUM), OSAL_KMALLOC_KERNEL);
	if (tmp_tasks == NULL) {
		return sprintf(buf, "Alloc debug buffer failed!\n");
	}
	memset(buf, 0, len);
	ret = sprintf(buf, "index\tid:hwid\ttype\tgroup\tprio\ts_time\te_time\tr_time\n");
	SYSFS_BUF_ASSERT(len , ret);

	task_num = (int32_t)osal_fifo_len(&core->done_task_fifo);
	if (task_num <= 0) {
		osal_kfree((void *)tmp_tasks);
		return ret;
	}
	task_num = osal_fifo_out_peek(&core->done_task_fifo, tmp_tasks, (uint32_t)(task_num));

	for(i = 0; i < task_num / sizeof(struct bpu_task); i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		ret += sprintf(buf + ret,
				"%d\t%lld:%d\t%d\t%d:%d\t%d\t%lld\t%lld\t%lldus\n",
				tmp_tasks[i].index, tmp_tasks[i].info.id, tmp_tasks[i].hw_id,
				tmp_tasks[i].info.type,
				bpu_group_id(tmp_tasks[i].info.g_id), bpu_group_user(tmp_tasks[i].info.g_id),
				tmp_tasks[i].info.priority,
				tmp_tasks[i].start_point / NSEC_PER_MSEC,
				tmp_tasks[i].end_point / NSEC_PER_MSEC,
				(tmp_tasks[i].end_point - tmp_tasks[i].start_point) / NSEC_PER_USEC);
		SYSFS_BUF_ASSERT(len , ret);
	}
	osal_kfree((void *)tmp_tasks);

	return ret;
}

/**
 * @brief linux sys show callback for bpu core user informations
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_users_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	struct bpu_user *tmp_user;
	osal_list_head_t *pos, *pos_n;
	int32_t ret = 0;

	if (core == NULL) {
		return sprintf(buf, "core not inited!\n");
	}

	ret += sprintf(buf, "*User via BPU Core(%d)*\n", core->index);
	SYSFS_BUF_ASSERT(len , ret);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	ret += sprintf(buf + ret, "%s\t\t%s\n", "user", "ratio");
	
	SYSFS_BUF_ASSERT(len , ret);
	osal_list_for_each_safe(pos, pos_n, &core->user_list) {
		tmp_user = (struct bpu_user *)osal_list_entry(pos, struct bpu_user, list);
		if (tmp_user != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			ret += sprintf(buf + ret, "%d\t\t%d\n",
				(uint32_t)(tmp_user->id & USER_MASK), bpu_user_ratio(tmp_user));
			SYSFS_BUF_ASSERT(len , ret);
		}
	}

	return ret;
}

/**
 * @brief linux sys show callback for bpu core hotplug status
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hotplug_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->hotplug);
}

/**
 * @brief linux sys store callback for bpu core hotplug
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hotplug_store(struct sysfs *sys, const char *name,
				  	char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t hotplug_en;
	int32_t ret;

	ret = sscanf(buf, "%du", &hotplug_en);
	if (ret < 0) {
		return 0;
	}

	if (hotplug_en <= 0) {
		core->hotplug = 0;
	} else {
		core->hotplug = 1;
	}

	return (ssize_t)len;
}

/**
 * @brief linux sys show callback for bpu core power enable status
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_power_en_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->hw_enabled);
}

/**
 * @brief linux sys store callback for bpu core power enable
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_power_en_store(struct sysfs *sys, const char *name,
				  	char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t power_en;
	int32_t ret;

	ret = sscanf(buf, "%du", &power_en);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);

	if (power_en <= 0) {
		ret = bpu_core_disable(core);
	} else {
		ret = bpu_core_enable(core);
	}
	osal_mutex_unlock(&core->m_lock);
	if (ret < 0) {
		return (ssize_t)len;
	}

	return (ssize_t)len;
}
#if 0
/**
 * @brief linux sys show callback for bpu core power level
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_power_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->power_level);
}

/**
 * @brief linux sys store callback for bpu core power level
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_power_store(struct sysfs *sys, const char *name,
				  	char *buf, uint32_t len)
{
#if CONFIG_PM_READY
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t power_level;
	int32_t ret;

	ret = sscanf(buf, "%du", &power_level);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);

	ret = bpu_core_set_freq_level(core, power_level);

	osal_mutex_unlock(&core->m_lock);
	if (ret < 0) {
		return 0;
	}
#endif
	return (ssize_t)len;
}
#endif
/**
 * @brief linux sys show callback for bpu core vm threshold value
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_thres_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->inst.vm_thres);
}

/**
 * @brief linux sys store callback for bpu core vm threshold value
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_thres_store(struct sysfs *sys, const char *name,
				char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t tmp_thres;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_thres);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);

	if (tmp_thres > (int32_t)PERSENT) {
		tmp_thres = (int32_t)PERSENT;
	}
	core->inst.vm_thres = (uint8_t)tmp_thres;

	osal_mutex_unlock(&core->m_lock);

	return (ssize_t)len;
}

/**
 * @brief linux sys show callback for bpu core limit number
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_limit_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->inst.task_buf_limit);
}

/**
 * @brief linux sys store callback for bpu core limit
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_limit_store(struct sysfs *sys, const char *name,
				  char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t task_buf_limit;
	int32_t ret;

	ret = sscanf(buf, "%du", &task_buf_limit);
	if (ret < 0) {
		return 0;
	}

	ret = bpu_core_set_limit(core, task_buf_limit);
	if (ret != 0) {
		bpu_pr_err("Bpu core Set prio limit failed\n");
	}

	return (ssize_t)len;
}

/**
 * @brief linux sys show callback for bpu core hardware prio enable status
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hw_prio_en_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->inst.hw_prio_en);
}

/**
 * @brief linux sys store callback for bpu core hardware prio enable
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hw_prio_en_store(struct sysfs *sys, const char *name,
			char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t ret;
	uint32_t tmp_val;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		bpu_dev_err(core, "BPU core%d sscanf hw_prio_en error\n",
				core->index);
		return 0;
	}

	if ((tmp_val) > 0u) {
		core->inst.hw_prio_en = 1;
	} else {
		core->inst.hw_prio_en = 0;
	}

	return (ssize_t)len;
}

/**
 * @brief linux sys show callback for bpu core hardware debug
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hw_debug_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t count = 0;
	int32_t i;
	static const char *bpu_core_hw_debug_info[] = {
		"read fw regs: 'reg_address reg_numbers 0'",
		"write fw regs: 'reg_address reg_value 1'"
	};

	if (core->hw_io != NULL) {
		if (core->hw_io->ops.debug == NULL) {
			return sprintf(buf, "%s\n", "The bpu core not support remote debug!!");
		}
	}

	for (i = 0; i < (int32_t)(sizeof(bpu_core_hw_debug_info) / sizeof(bpu_core_hw_debug_info[0])); i++)
	{
		count += sprintf(&buf[count], "%s\n", bpu_core_hw_debug_info[i]);
	}

	return (ssize_t)count;
}

/**
 * @brief linux sys store for bpu core hw debug
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_hw_debug_store(struct sysfs *sys, const char *name,
			char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	struct device *dev = NULL;
	unsigned long long debug_args[3] = {0};
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
	char *str = (char *)buf;
	uint32_t debug_args_num = 0, base;
	char *sub_str;
	int32_t ret;
	bpu_hw_ops_t *ops;
	bpu_core_fw_debug_t fw_debug;

	while ((sub_str = strsep(&str, " ")) != NULL) {
		if (strlen(sub_str) == 0u) {
			continue;
		}
		if (debug_args_num == 2u) {
			base = 10;
		} else {
			base = 16;
		}
		ret = kstrtoull(sub_str, base, &debug_args[debug_args_num]);
		if (ret) {
			osal_pr_err("Get invalid number");
			return (ssize_t)len;
		}
		debug_args_num++;
		if (debug_args_num >= 3u) {
			break;
		}
	}

	/* bpu fw debug rawdata */
	if ((uint32_t)debug_args[2] == (uint32_t)DEBUG_REG_READ) {
		fw_debug.type = (uint32_t)DEBUG_REG_READ;
		fw_debug.reg_read.reg_base = debug_args[0];
		fw_debug.reg_read.reg_num = (uint32_t)debug_args[1];
	} else if ((uint32_t)debug_args[2] == (uint32_t)DEBUG_REG_WRITE) {
		fw_debug.type = (uint32_t)DEBUG_REG_WRITE;
		fw_debug.reg_write.reg_base = debug_args[0];
		fw_debug.reg_write.reg_val = (uint32_t)debug_args[1];
	} else {
		dev_err(dev, "Invalid debug inputs\n");
		return -EINVAL;
	}

	osal_mutex_lock(&core->m_lock);
	if (core->hw_io != NULL && core->hw_enabled == 1U) {
		ops = &core->hw_io->ops;
		if (ops->debug != NULL) {
			ret = ops->debug(&core->inst, &fw_debug, NULL, 0);
			if (ret != 0) {
				osal_mutex_unlock(&core->m_lock);
				dev_err(dev, "BPU Do remote debug Failed[0x%llx 0x%llx %lld]!\n",
					debug_args[0], debug_args[1], debug_args[2]);
				return ret;
			}
		} else {
			dev_err(dev, "The bpu core not support remote debug!!");
		}
	}
	osal_mutex_unlock(&core->m_lock);

	return (ssize_t)len;
}
/**
 * @brief linux sys show callback for bpu core hardware mem range size
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_mem_heap_size_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;

	return sprintf(buf, "%d\n", core->inst.mem_heap_size);
}

/**
 * @brief linux sys store callback for bpu core hardware mem heap size
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_mem_heap_size_store(struct sysfs *sys,
				const char *name, char *buf, uint32_t count)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	int32_t ret;
	uint32_t tmp_val;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		bpu_dev_err(core, "BPU core%d sscanf heap size error\n",
				core->index);
		return 0;
	}

	core->inst.mem_heap_size = tmp_val;
	return 0;
}

/**
 * @brief linux sys show callback for bpu core debug information
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_trace_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	uint64_t value = 0;

	osal_mutex_lock(&core->m_lock);

	value = core->trace_mem.phy_addr;

	osal_mutex_unlock(&core->m_lock);

	return sprintf(buf, "0x%llx\n", value);
}

/**
 * @brief linux sys store callback for bpu debug
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int32_t bpu_core_trace_store(struct sysfs *sys,
				const char *name, char *buf, uint32_t count)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct bpu_core_mem *trace_mem = &core->trace_mem;
	static uint32_t last_val = 0;
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(core_m_lock);

	if (tmp_val > 0u) {
		if (trace_mem->addr == NULL && (last_val == 0u)) {
			(void)memset(trace_mem, 0, sizeof(struct bpu_core_mem));
			ret = bpu_memory_allocate(TRACE_MEM_SIZE, &trace_mem->phy_addr,
					&trace_mem->addr, &trace_mem->reserved);
			if (ret < 0) {
				last_val = 0;
				osal_mutex_unlock(core_m_lock);
				bpu_dev_err(core, "BPU trace mem alloc failed, can't use trace function\n");
				return 0;
			}
			memset(trace_mem->addr, 0, TRACE_MEM_SIZE);
			trace_mem->size = TRACE_MEM_SIZE;
			trace_mem->use_cnt += 2;
			last_val = 1;
		}
	} else {
		if ((trace_mem->addr != NULL) && (last_val > 0u)) {
			trace_mem->use_cnt--;
			if (trace_mem->use_cnt <= 1) {
				(void)bpu_memory_free(trace_mem->size, trace_mem->phy_addr,
						trace_mem->addr, trace_mem->reserved);
				(void)memset(trace_mem, 0, sizeof(struct bpu_core_mem));
				last_val = 0;
			}
		}
	}

	osal_mutex_unlock(core_m_lock);

	return 0;
}

/**
 * @brief linux sys show callback for bpu core use iommu information
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_use_iommu_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	uint8_t value = 0;

	osal_mutex_lock(&core->m_lock);

	value = core->use_iommu;

	osal_mutex_unlock(&core->m_lock);

	return sprintf(buf, "%d\n", value);
}

/**
 * @brief linux sys store callback for bpu use iommu
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int32_t bpu_core_use_iommu_store(struct sysfs *sys,
				const char *name, char *buf, uint32_t count)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);
#if CONFIG_SMMU_READY
	if (tmp_val > 0u) {
		if (core->osdev.dev->iommu == NULL) {
			bpu_pr_err("The bpu core not support iommu\n");
		} else {
			core->use_iommu = 1u;
		}
	} else {
		core->use_iommu = 0u;
	}
#endif
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

typedef enum {
	BPU_TEST_INVAL = 0,
	BPU_TEST_IPC_TIME,
	BPU_TEST_ACU,
	BPU_TEST_SPU,
	BPU_TEST_VPU,
	BPU_TEST_ERR_REPORT,
	BPU_TEST_EXT_INT,
	BPU_TEST_PANIC,
	BPU_TEST_ALL,
} bpu_test_type_t;

/**
 * @brief test bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] type: bpu test type
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void do_bpu_core_test(struct bpu_core *core, bpu_test_type_t type)
{
	int32_t ret;
	uint64_t start_test_point, end_test_point;
	bpu_hw_io_t *core_hw_io = core->hw_io;

	if (core_hw_io != NULL) {
		if (core_hw_io->ops.cmd != NULL) {
			start_test_point = bpu_get_time_point();
			ret = core_hw_io->ops.cmd(&core->inst, (uint32_t)BPU_TEST, type);
			if (ret != 0) {
				bpu_dev_err(core, "BPU Test Case(%d) Failed(%d)!\n", type, ret);
			} else {
				end_test_point = bpu_get_time_point();
				bpu_dev_err(core, "BPU Test Case(%d) Pass, Use time(%lldus)!\n",
							type, (end_test_point - start_test_point) / (uint64_t)NSEC_PER_USEC);
			}
		} else {
			bpu_dev_err(core, "BPU Core Nots support test!\n");
		}
	} else {
		bpu_dev_err(core, "Makesure load valid type BPU module!\n");
	}
}

/**
 * @brief linux sys for bpu test, test while print test result
 *
 * @param[in] dev: linux device poinster
 * @param[in] attr: linux device attribute
 * @param[in] buf: data buf
 * @param[in] len: store data len
 *
 * @return linux sys store callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_test_store(struct sysfs *sys,
				const char *name, char *buf, uint32_t count)
{
	struct bpu_core *core = (struct bpu_core *)sys->priv;
	uint32_t tmp_val;
	int32_t ret, i;
	static const char *bpu_test_type_info[9] = {
		[BPU_TEST_IPC_TIME] = "Test IPC timeout between host <-> bpu firmware",
		[BPU_TEST_ACU] = "Test BPU acu job in APM",
		[BPU_TEST_SPU] = "Test BPU spu job in APM",
		[BPU_TEST_VPU] = "Test BPU vpu job in APM",
		[BPU_TEST_ERR_REPORT] = "Test BPU report error to Host",
		[BPU_TEST_EXT_INT] = "Test BPU external int enable",
		[BPU_TEST_PANIC] = "Test BPU Fw Panic",
		[BPU_TEST_ALL] = NULL
	};

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	if (core->hw_enabled == 0u) {
		bpu_pr_err( "BPU Core not Power ON, Can't be test\n");
		return -EIO;
	}

	osal_mutex_lock(&core->m_lock);

	if ((tmp_val > (uint32_t)BPU_TEST_INVAL) || (tmp_val >= (uint32_t)BPU_TEST_ALL)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		do_bpu_core_test(core, tmp_val);
	} else {
		bpu_pr_err("!!Please use Valid test case id!!\n");
		for (i = (int32_t)BPU_TEST_INVAL + 1; i < (int32_t)BPU_TEST_ALL; i++) {
			bpu_pr_err("[%d]: %s\n", i, bpu_test_type_info[i]);
		}
	}

	osal_mutex_unlock(&core->m_lock);

	return -EIO;
}



SYSFS_DIR_START(bpu0)
SYSFS_DIR_ADD_FILE(ratio, bpu_core_ratio_show, NULL),
SYSFS_DIR_ADD_FILE(fw_version, bpu_core_fw_version_show, NULL),
SYSFS_DIR_ADD_FILE(queue, bpu_core_queue_show, NULL),
SYSFS_DIR_ADD_FILE(task_time, bpu_core_task_time_show, NULL),
SYSFS_DIR_ADD_FILE(task_running, bpu_core_task_running_show, NULL),
SYSFS_DIR_ADD_FILE(users, bpu_core_users_show, NULL),
SYSFS_DIR_ADD_FILE(thres, bpu_core_thres_show, bpu_core_thres_store),
SYSFS_DIR_ADD_FILE(power_enable, bpu_core_power_en_show, bpu_core_power_en_store),
SYSFS_DIR_ADD_FILE(hotplug, bpu_core_hotplug_show, bpu_core_hotplug_store),
SYSFS_DIR_ADD_FILE(limit, bpu_core_limit_show, bpu_core_limit_store),
SYSFS_DIR_ADD_FILE(hw_prio_en, bpu_core_hw_prio_en_show, bpu_core_hw_prio_en_store),
SYSFS_DIR_ADD_FILE(hw_debug, bpu_core_hw_debug_show, bpu_core_hw_debug_store),
SYSFS_DIR_ADD_FILE(mem_heap_size, bpu_core_mem_heap_size_show, bpu_core_mem_heap_size_store),
SYSFS_DIR_ADD_FILE(trace, bpu_core_trace_show, bpu_core_trace_store),
SYSFS_DIR_ADD_FILE(test, NULL, bpu_core_test_store),
SYSFS_DIR_ADD_FILE(use_iommu, bpu_core_use_iommu_show, bpu_core_use_iommu_store),
SYSFS_DIR_END();




/**
 * @brief linux sys show callback for bpu ratio
 *
 * @param[in] kobj: linux kobject poinster
 * @param[in] attr: linux kobject attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_ratio_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}

	return sprintf(buf, "%d\n", bpu_ratio(g_bpu));
}

/**
 * @brief linux sys show callback for bpu core number information
 *
 * @param[in] kobj: linux kobject poinster
 * @param[in] attr: linux kobject attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_num_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	osal_list_head_t *pos, *pos_n;
	int32_t core_num = 0;

	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}

	osal_list_for_each_safe(pos, pos_n, &g_bpu->core_list) {
		core_num++;
	}

	return sprintf(buf, "%d\n", core_num);
}

/**
 * @brief linux sys show callback for bpu group information
 *
 * @param[in] kobj: linux kobject poinster
 * @param[in] attr: linux kobject attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_group_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_task_group *tmp_group;
	osal_list_head_t *pos, *pos_n;
	int32_t ret = 0;

	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}
	ret += sprintf(buf, "%s\t\t%s\t%s\n", "group", "prop", "ratio");
	SYSFS_BUF_ASSERT(len, ret);
	if (osal_list_empty(&g_bpu->group_list)) {
		bpu_pr_err("bpu_group_show: error error, group list is empty\n");
		return ret;
	}
	osal_list_for_each_safe(pos, pos_n, &g_bpu->group_list) {
		tmp_group = (struct bpu_task_group *)osal_list_entry(pos, struct bpu_task_group, list);
		if (tmp_group != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			ret += sprintf(buf + ret, "%d(%d)\t\t%d\t%d\n",
				bpu_group_id(tmp_group->id),
				bpu_group_user(tmp_group->id),
				tmp_group->proportion,
				bpu_task_group_ratio(tmp_group));
			SYSFS_BUF_ASSERT(len, ret);
		}
	}

	return ret;
}


/**
 * @brief report bpu ratio to sysfs
 *
 * @param[in] user_list: bpu user list
 * @param[in] buf: user buffer
 *
 * @return buffer size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int32_t fill_user_ratio_buffer(osal_list_head_t *user_list, char *buf)
{
	int32_t cnt = 0;
	struct bpu_user *b_user;

	osal_list_for_each_entry(b_user, user_list, list) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		cnt += sprintf(buf + cnt, "%d\t\t%d\n",
			(uint32_t)(b_user->id & USER_MASK), bpu_user_ratio(b_user));
		//SYSFS_BUF_ASSERT(len, cnt);
	}

	return cnt;
}

/**
 * @brief linux sys show callback for bpu user information
 *
 * @param[in] kobj: linux kobject poinster
 * @param[in] attr: linux kobject attribute
 * @param[out] buf: buf to store show data
 *
 * @return linux sys show callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_users_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	struct bpu_core *tmp_core;
	int32_t ret = 0;

	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}

	ret += sprintf(buf, "*User via BPU Bus*\n");
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	ret += sprintf(buf + ret, "%s\t\t%s\n", "user", "ratio");
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	ret += fill_user_ratio_buffer(&g_bpu->user_list, buf + ret);
	SYSFS_BUF_ASSERT(len, ret);

	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
		ret += sprintf(buf + ret, "*User via BPU Core(%d)*\n", tmp_core->index);
		ret += fill_user_ratio_buffer(&tmp_core->user_list, buf + ret);
		SYSFS_BUF_ASSERT(len, ret);
	}

	return ret;
}


SYSFS_DIR_START(bpu)
SYSFS_DIR_ADD_FILE(ratio, bpu_ratio_show, NULL),
SYSFS_DIR_ADD_FILE(core_num, bpu_core_num_show, NULL),
SYSFS_DIR_ADD_FILE(group, bpu_group_show, NULL),
SYSFS_DIR_ADD_FILE(users, bpu_users_show, NULL),
SYSFS_DIR_END();


/**
 * @NO{S04E02C01I}
 * @brief create sysfs nodes for bpu core
 *
 * @param[in] core: bpu core struct pointer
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

int32_t bpu_core_create_sys(struct bpu_core *core)
{
	struct sysfs *sfs = &core->osdev.sysfs;
	int32_t ret;

	ret = snprintf(sfs->path, sizeof(sfs->path), "/sys/devices/system/bpu/bpu%d", core->index);
	if (ret <= 0) {
		bpu_pr_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}

	sfs->nbytes = BPU_MAX_SYSFS_SIZE;
	sfs->isparam = 0;
	sfs->exit = 0;
	sfs->root = SYSFS_DIR_USE(bpu0); // TODO: 要解决这个名字和index对应的问题
	sfs->priv = core;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		bpu_pr_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_create_sys);
/**
 * @NO{S04E02C01I}
 * @brief remove sysfs node for bpu core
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

void bpu_core_discard_sys(struct bpu_core *core)
{
	struct sysfs *sysfs = &core->osdev.sysfs;
	if (sysfs && (sysfs->thd >= 0)) {
		pthread_join(sysfs->thd, NULL);
		if (sysfs->resmgr_id >= 0) {
			resmgr_detach(sysfs->dpp, sysfs->resmgr_id,  _RESMGR_DETACH_ALL);
			sysfs->resmgr_id = -1;
		}
		if (sysfs->dpp) {
			dispatch_destroy(sysfs->dpp);
			sysfs->dpp = NULL;
		}
	}

	return;
}
EXPORT_SYMBOL(bpu_core_discard_sys);

/**
 * @brief create bus sub system in /sys/devices/system/
 *
 * @param[in] bpu: bpu framework pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t bpu_sys_system_init(struct bpu *bpu_dev)
{
	struct sysfs *sfs = &bpu_dev->osdev.sysfs;
	int32_t ret;

	ret = snprintf(sfs->path, sizeof(sfs->path), "/sys/devices/system/bpu");
	if (ret <= 0) {
		(void)bpu_pr_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}

	sfs->nbytes = BPU_MAX_SYSFS_SIZE;
	sfs->isparam = 0;
	sfs->exit = 0;
	sfs->root = SYSFS_DIR_USE(bpu);
	sfs->priv = bpu_dev;
	ret = os_sysfs_init(sfs);
	if (ret < 0) {
		(void)bpu_pr_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}

	return 0;
}

/**
 * @brief remove bus sub system in /sys/devices/system/
 *
 * @param[in] bpu: bpu framework pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_sys_system_exit(struct bpu *bpu_dev)
{
	struct sysfs *sysfs;
	if (bpu_dev == NULL) {
		return;
	}
	sysfs = &bpu_dev->osdev.sysfs;

	if (sysfs && (sysfs->thd >= 0)) {
		pthread_join(sysfs->thd, NULL);
		if (sysfs->resmgr_id >= 0) {
			resmgr_detach(sysfs->dpp, sysfs->resmgr_id,  _RESMGR_DETACH_ALL);
			sysfs->resmgr_id = -1;
		}
		if (sysfs->dpp) {
			dispatch_destroy(sysfs->dpp);
			sysfs->dpp = NULL;
		}
	}

}

#ifdef CONFIG_FAULT_INJECTION_ATTR
/**
 * @brief for fault injection test
 *
 * @param[in] dev: linux device pointer
 * @param[in] buf: store data
 * @param[in] len: data len
 *
 * @return store data length
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int bpu_core_fault_injection_store(struct sysfs *sys,
				const char *name, char *buf, uint32_t count)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret;

	if (core->hw_enabled > 0u) {
		bpu_pr_err("Working BPU Core(%d) Can not Do Fualt Injection\n", core->index);
		return len;
	}
	/* use reserved[3] to store fault inject bits*/
	ret = sscanf(buf, "%lldu", &core->reserved[3]);
	if (ret < 0) {
		return 0;
	}

	ret = osal_mutex_lock(&core->mutex_lock);
	if (ret < 0) {
		return 0;
	}
	(void)bpu_core_enable(core);
	(void)bpu_core_disable(core);
	osal_mutex_unlock(&core->mutex_lock);
	core->reserved[3] = 0u;

	return len;
}

static const char *bpu_core_fault_info[] = {
	"1 CSR Fault Inject test(core0:332 or 335 core1:376 or 379)",
	"2 ECC Fault Inject test(core0:331 or 332 core1:375 or 376)",
	"4 Datapath Parity Fault Inject test(core0:332 or 334 core1:376 or 378)",
	"8 Subsys CSR Fault Inject(core0:297 core1:341)",
	"Add value to run the corresponding tests"
};

/**
 * @brief for fault injection test, show test number
 *
 * @param[in] dev: linux device pointer
 * @param[in] buf: to store show data
 * @param[in] len: data len
 *
 * @return show data length
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int bpu_core_fault_injection_show(struct device *dev,
		char *buf, uint32_t len)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t count = 0;
	uint32_t i;

	if (sizeof(bpu_core_fault_info) > len) {
		dev_err(dev, "bpu core(%d) bad fault info size\n", core->index);
		return 0;
	}

	for (i = 0; i < sizeof(bpu_core_fault_info) / sizeof(bpu_core_fault_info[0]); i++) {
		count += sprintf(&buf[count], "%s\n", bpu_core_fault_info[i]);
	}

	return count;
}
EXPORT_SYMBOL(bpu_core_fault_injection_store);
EXPORT_SYMBOL(bpu_core_fault_injection_show);
#endif


/**
 * @brief get property data
 *
 * @param[in] np: linux device node
 * @param[in] propname: node name
 * @param[out] out_value: store read value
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_property_read_u32(const struct device_node *np,
		const char *propname,
		u32 *out_value)
{
	return of_property_read_u32(np, propname, out_value);
}
EXPORT_SYMBOL(bpu_property_read_u32);

/**
 * @brief get memory resource by name
 *
 * @param[in] dev: linux platform device node
 * @param[in] name: to find name string
 *
 * @retval = NULL: failure
 * @retval !=NULL: the resource pointer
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
struct resource *bpu_get_resource_byname(struct platform_device *dev,
						  const char *name)
{
	return platform_get_resource_byname(dev, IORESOURCE_MEM, name);
}
EXPORT_SYMBOL(bpu_get_resource_byname);

#define BUF_NUM (2)
typedef enum {
	BUF_EMPTY = 0,
	BUF_HALF,
	BUF_FULL,
	BUF_STATE_END,
} log_buf_state_t;

typedef struct log_buf_header{
	uint32_t buf_num;
	uint32_t state[BUF_NUM];
	uint32_t base_offset[BUF_NUM];
	uint32_t head_offset[BUF_NUM];
	uint32_t tail_offset[BUF_NUM];
} log_buf_header_t;

/**
 * @brief bpu message open function callback
 *
 * @param[in] ind: file inode
 * @param[in] filp: file pointer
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
static int bpu_msg_open(resmgr_context_t *ctp, io_open_t *msg,
			RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct proc_entry *entry = container_of(handle, struct proc_entry, iofunc_attr);
	iofunc_ocb_t *ocb = NULL;
	int32_t ret;

	ThreadCtl(_NTO_TCTL_IO_PRIV, 0);
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		bpu_pr_err("%s:alloc ocb mem failed\n", __func__);
		return -ENOMEM;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, &entry->iofunc_attr, NULL);
	if (ret != 0) {
		osal_free(ocb);
		bpu_pr_err("attach ocb failed\n");
		return ret;
	}
	ocb->reserved = entry;

	return 0;
}

/**
 * @brief bpu message release function callback
 *
 * @param[in] ind: file inode
 * @param[in] filp: file pointer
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
static int bpu_msg_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	ocb->reserved = NULL;
	iofunc_ocb_detach(ctp, ocb);
	free(ocb);
	return 0;
}

/**
 * @brief clear message buffer
 *
 * @param[in] log_header: bpu log message header pointer
 * @param[in] index: buffer index
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_msg_clear_log_buf(log_buf_header_t *log_header, int32_t index)
{
	if (log_header != NULL) {
		log_header->head_offset[index] = 0;
		log_header->tail_offset[index] = 0;
		log_header->state[index] = (uint32_t)BUF_EMPTY;
	}
}

/**
 * @brief read bpu message to user buffer
 *
 * @param[in] buf: user buffer
 * @param[in] count: read count
 * @param[in] msg_base: bpu log message base
 *
 * @return read length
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
static uint32_t bpu_msg_read(char __user *buf, size_t count, void *msg_base)
{
	log_buf_header_t *log_header;
	void *to_out_base = NULL;
	uint32_t tmp_head = 0, tmp_tail = 0, to_out_len = 0;
	int32_t i, use_buf_index, ret;
	uint32_t *state;
	uint32_t *base_offset;
	uint32_t *head_offset;
	uint32_t *tail_offset;

	if (msg_base == NULL) {
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	log_header = (log_buf_header_t *)msg_base;
	state = log_header->state;
	base_offset = log_header->base_offset;
	head_offset = log_header->head_offset;
	tail_offset = log_header->tail_offset;

	for (i = 0; i < BUF_NUM; i++) {
		tmp_head = head_offset[i];
		tmp_tail = tail_offset[i];
		if (state[i] == (uint32_t)BUF_FULL) {
			if (tmp_head < tmp_tail) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
				to_out_base = msg_base + base_offset[i] + tmp_head;
				use_buf_index = i;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_02
				goto to_out;
			} else {
				bpu_msg_clear_log_buf(log_header, i);
			}
		}
	}

	for (i = 0; i < BUF_NUM; i++) {
		tmp_head = head_offset[i];
		tmp_tail = tail_offset[i];
		if ((state[i] == (uint32_t)BUF_HALF) && (tmp_head < tmp_tail)) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			to_out_base = msg_base + base_offset[i] + tmp_head;
			use_buf_index = i;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_02
			goto to_out;
		}
	}

to_out:
	if (to_out_base != NULL) {
		to_out_len = min((tmp_tail - tmp_head), (u32)count);
		ret = (int32_t)osal_copy_to_app(buf, to_out_base, to_out_len);
		if (ret != 0) {
			return 0;
		}

		head_offset[use_buf_index] = tmp_head + to_out_len;
		if ((state[use_buf_index] == (uint32_t)BUF_FULL) &&
				(head_offset[use_buf_index] == tmp_tail)) {
			bpu_msg_clear_log_buf(log_header, use_buf_index);
		}
	}

	return to_out_len;
}
extern void dump_memory(void *addr, size_t length);

/**
 * @brief bpu message read function callback
 *
 * @param[in] filp: file pointer
 * @param[in] buf: user buffer
 * @param[in] count: read count
 * @param[in] ppos: read position
 *
 * @return read count
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_log_msg_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct proc_entry *entry;
	struct bpu_core_osdev *osdev;
	struct bpu_core *tmp_core;
	ssize_t ret;
	char *buf = (char *)msg;
	int32_t len = msg->i.nbytes;

	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK)
		return ret;
	entry = (struct proc_entry *)ocb->reserved;
	osdev = container_of(entry, struct bpu_core_osdev, log_entry);
	tmp_core = container_of(osdev, struct bpu_core, osdev);

	osal_mutex_lock(&tmp_core->m_lock);
	ret = (ssize_t)bpu_msg_read(buf, len, tmp_core->log_mem.addr);
	osal_mutex_unlock(&tmp_core->m_lock);
	if (ret < 0) {
		bpu_pr_err("bpu msg read %d bytes failed\n", len);
		return -EIO;
	} else {
		_IO_SET_READ_NBYTES(ctp, ret);
		return _RESMGR_PTR(ctp, buf, ret);
	}

}
#if 0
/**
 * @brief bpu message poll function callback
 *
 * @param[in] filp: file pointer
 * @param[in] wait: wait queue
 *
 * @return poll status
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static __poll_t bpu_log_msg_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *tmp_core = (struct bpu_core *)filp->private_data;

	if (tmp_core == NULL) {
		return ENODEV;
	}

	/*poll_wait(file, &log_wait, wait);
	if (do_syslog(SYSLOG_ACTION_SIZE_UNREAD, NULL, 0, SYSLOG_FROM_PROC))
		return EPOLLIN | EPOLLRDNORM;
		*/

	return 0;
}
#endif
/**
 * @brief bpu trace message read function callback
 *
 * @param[in] filp: file pointer
 * @param[in] buf: user buffer
 * @param[in] count: read count
 * @param[in] ppos: read position
 *
 * @return read count
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_trace_msg_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct proc_entry *entry = (struct proc_entry *)ocb->reserved;
	struct bpu_core_osdev *osdev = container_of(entry, struct bpu_core_osdev, trace_entry);
	struct bpu_core *tmp_core = container_of(osdev, struct bpu_core, osdev);
	ssize_t ret;
	char *buf = (char *)&msg;
	int32_t len = msg->i.nbytes;

	if (tmp_core == NULL) {
		return -ENODEV;
	}

	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK)
		return ret;

	osal_mutex_lock(&tmp_core->m_lock);
	/*if (tmp_core->hw_enabled == 0) {
		osal_mutex_unlock(&tmp_core->mutex_lock);
		return 0;
	}*/
	ret = (ssize_t)bpu_msg_read(buf, len, tmp_core->trace_mem.addr);

	osal_mutex_unlock(&tmp_core->m_lock);
	if (ret < 0) {
		bpu_pr_err("bpu msg read %d bytes failed\n", len);
		return -EIO;
	} else {
		_IO_SET_READ_NBYTES(ctp, ret);
		return _RESMGR_PTR(ctp, buf, ret);
	}
}

/**
 * @brief bpu trace message poll function callback
 *
 * @param[in] filp: file pointer
 * @param[in] wait: wait queue
 *
 * @return poll status
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
static __poll_t bpu_trace_msg_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *tmp_core = (struct bpu_core *)filp->private_data;

	if (tmp_core == NULL) {
		return ENODEV;
	}
	/*poll_wait(file, &log_wait, wait);
	if (do_syslog(SYSLOG_ACTION_SIZE_UNREAD, NULL, 0, SYSLOG_FROM_PROC))
		return EPOLLIN | EPOLLRDNORM;
		*/
	return 0;
}
#endif

static void *proc_io_thread(void *data)
{
	struct proc_entry *entry = (struct proc_entry *)data;
	dispatch_context_t *ctp;

	ctp = dispatch_context_alloc(entry->dpp);

	/* start the resource manager message loop */
	while(1) {
		if(dispatch_block(ctp) == NULL) {
			bpu_pr_err("%s block error\n", __func__);
			break;
		}

		dispatch_handler(ctp);
	}

	return NULL;

}

static int32_t proc_create_resmgr(struct proc_entry *entry, void *open,
			resmgr_io_funcs_t* io_funcs_p, const char *pathname)
{
	int32_t ret = 0;

	ThreadCtl(_NTO_TCTL_IO, 0);
	entry->dpp = dispatch_create();
	if (entry->dpp == NULL) {
		bpu_pr_err("Unable to allocate dispatch handle\n");
		return -ENOMEM;
	}

	memset(&entry->resmgr_attr, 0, sizeof(entry->resmgr_attr));
	entry->resmgr_attr.nparts_max = 1;
	entry->resmgr_attr.msg_max_size = 2048;

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &entry->connect_funcs,
					_RESMGR_IO_NFUNCS, &entry->io_funcs);
	entry->connect_funcs.open = open;
	entry->io_funcs.read = io_funcs_p->read;
	entry->io_funcs.close_ocb = io_funcs_p->close_ocb;

	iofunc_attr_init(&entry->iofunc_attr, S_IFNAM | 0666, 0, 0);
	entry->iofunc_attr.nbytes = 2048;
	// entry->iofunc_attr.reserved = ;

	entry->link_id = resmgr_attach(entry->dpp, &entry->resmgr_attr, pathname, _FTYPE_ANY, 0,
				&entry->connect_funcs, &entry->io_funcs, &entry->iofunc_attr);
	if (entry->link_id < 0) {
		dispatch_destroy(entry->dpp);
		bpu_pr_err("Unable to attach %s.\n", pathname);
		return -ENODEV;
	}

	ret = pthread_create(&entry->io_thd, NULL, proc_io_thread, entry);
	if (ret != 0) {
		bpu_pr_err("failed to create io thread for %s \n", pathname);
		return ret;
	}

	return 0;
}


/**
 * @brief bpu message init, create message point in proc fs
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
int32_t bpu_core_msg_init(struct bpu_core *core)
{
	char name[64];
	int32_t ret;
	static resmgr_io_funcs_t bpu_log_msg_proc_ops = {
		.read = bpu_log_msg_read,
		//.notify = bpu_log_msg_poll
		.close_ocb = bpu_msg_release,
	};
	static resmgr_io_funcs_t bpu_trace_msg_proc_ops = {
		.read = bpu_trace_msg_read,
		//.notify = bpu_trace_msg_poll,
		.close_ocb = bpu_msg_release,
	};

	if (core == NULL) {
		return -EINVAL;
	}

	(void)snprintf(name, 64, "/proc/bpu%d_msg", core->index);
	ret = proc_create_resmgr(&core->osdev.log_entry, (void *)bpu_msg_open, &bpu_log_msg_proc_ops, name);
	if (ret != 0) {
		bpu_pr_err("create resmgr %s failed\n", name);
		return -EINVAL;
	}
	(void)snprintf(name, 64, "/proc/bpu%d_trace", core->index);
	ret = proc_create_resmgr(&core->osdev.trace_entry, (void *)bpu_msg_open, &bpu_trace_msg_proc_ops, name);
	if (ret != 0) {
		bpu_pr_err("create resmgr %s failed\n", name);
		return -EINVAL;
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_msg_init);

/**
 * @brief bpu message deinit, remove message point in proc fs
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

void bpu_core_msg_deinit(struct bpu_core *core)
{
	osal_pr_debug("bpu_core_msg_deinit.\n");
	if (core == NULL) {
		return;
	}
	pthread_detach(core->osdev.log_entry.io_thd);
	pthread_detach(core->osdev.trace_entry.io_thd);

}
EXPORT_SYMBOL(bpu_core_msg_deinit);

#define DIAG_ERRNO_MAKE(_file_no, _line_no)	(((uint64_t)((uint64_t)(_file_no) << 16u)) | ((uint64_t)(_line_no)))
/**
 * @brief print bpu error message
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] file_no: file number
 * @param[in] line_no: line number
 * @param[in] fmt: print format
 * @param[in] ...: print args
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS] ## violation reason SYSSW_V_17.2_01
void bpu_error_report(struct bpu_core *core, uint16_t file_no, uint16_t line_no, const char *fmt, ...)
{

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
	va_list args;
	char buffer[256];

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
	va_start(args, fmt);
	vsnprintf(buffer, sizeof(buffer), fmt, args);
	if (core != NULL) {
		osal_pr_err("[%d]", line_no);
		osal_pr_err("%s", buffer);
		bpu_extra_ops_report(&core->inst, 0, (uint64_t)DIAG_ERRNO_MAKE(file_no, line_no), 2u);
	} else {
		osal_pr_err("%s", buffer);
	}

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
	va_end(args);
}
EXPORT_SYMBOL(bpu_error_report);


struct file* filp_open(const char *filename, int flags, umode_t mode)
{
	int64_t fd = open(filename, flags, mode);
	if (fd < 0) {
		int errno_ = errno;
		osal_pr_err("open file(%s) failed with errno:%d(%s)\n", filename, errno_, strerror(errno_));
		return ERR_PTR(-errno_);
	}
	struct file *fp = malloc(sizeof(struct file));
	fp->private_data = (void *)fd;
	fp->f_pos = 0;
	return fp;
}

int filp_close(struct file *fp, ...)
{
	if (NULL == fp) {
		return -1;
	}

	close((int64_t)fp->private_data);
	free(fp);

	return 0;
}

static ssize_t kernel_write(struct file *fp, const void *buf, size_t count, loff_t *pos)
{
	ssize_t w_count = write((uint64_t)fp->private_data, buf, count);
	return w_count;
}


/**
 * @brief dump bpu firmware memory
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
int bpu_fw_dumpmem(void)
{
	struct resource reserved_mem = {0};
	struct file *log_file;
	char *ioaddr = NULL;
	loff_t pos = 0;
	int32_t ret = 0;
	struct device_node *dev_node, *rnode;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	log_file = filp_open("/map/bpu_log.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (IS_ERR(log_file)) {
        osal_pr_err("Failed to open file\n");
        return -EAGAIN;
    }

	rnode = of_find_node_by_path("/reserved-memory");
	if (rnode != NULL) {
		dev_node = of_find_node_by_name(rnode, "bpu_region");
		if (dev_node != NULL) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			if (!of_address_to_resource(dev_node, 0, &reserved_mem)) {
				ioaddr = osal_iomap(reserved_mem.start, resource_size(&reserved_mem));
			}
		}
	}

	if (ioaddr != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ret = kernel_write(log_file, ioaddr, resource_size(&reserved_mem), &pos);
		if (ret < 0) {
			(void)filp_close(log_file, NULL);
			return -EAGAIN;
		}
	}

	filp_close(log_file, NULL);
	osal_pr_info("dump bpu ddr in /map/bpu_log.txt");
	return 0;
}
EXPORT_SYMBOL(bpu_fw_dumpmem);

