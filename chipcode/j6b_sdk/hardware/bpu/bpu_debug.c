/**
 * @file bpu_debug.c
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
#include <linux/device.h>
#include <linux/proc_fs.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/of_address.h>
#include <linux/delay.h>
#else
#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sysfs_api.h>
#define BPU_MAX_SYSFS_SIZE  2048
#endif
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"

/* Use for diagnose report payload code */
#define DIAG_ID	206
#ifdef __linux__
/**
 * @brief alloc bpu debug memory
 *
 * @param[in] mem: bpu core memory struct pointer
 * @param[in] size: buffer size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_debug_mem_alloc(struct bpu_core_mem *mem, size_t size)
{
	int32_t ret;

	if ((mem == NULL) || (size == 0U)) {
		return -EINVAL;;
	}

	(void)memset(mem, 0, sizeof(struct bpu_core_mem));

	ret = bpu_memory_allocate(size, &mem->phy_addr, &mem->addr, &mem->reserved);
	if (ret < 0) {
		(void)memset(mem, 0, sizeof(struct bpu_core_mem));
		return ret;
	}

	memset(mem->addr, 0, size);
	mem->size = size;
	mem->use_cnt += 2;

	return ret;
}

/**
 * @brief free bpu debug memory
 *
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_debug_mem_free(struct bpu_core_mem *mem)
{
	if (mem == NULL) {
		return;
	}

	mem->use_cnt--;
	if (mem->use_cnt <= 1) {
		(void)bpu_memory_free(mem->size, mem->phy_addr,
			mem->addr, mem->reserved);
		(void)memset(mem, 0, sizeof(struct bpu_core_mem));
	}
}
#endif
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
static ssize_t bpu_core_ratio_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_fw_version_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret = 0;

	osal_mutex_lock(&core->m_lock);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			ret = core->hw_io->ops.cmd(&core->inst, (uint32_t)BPU_FW_VERSION, 0);
		}
	}
	osal_mutex_unlock(&core->m_lock);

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
static ssize_t bpu_core_queue_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint32_t cap = 0;
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->task_capacity > (uint32_t)core->running_task_num) {
			cap = core->hw_io->task_capacity - ((uint32_t)core->running_task_num);
		}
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
static ssize_t bpu_core_task_running_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ret = sprintf(buf, "BPU Core[%d] limit(%d), prio buffer tasks[0x%x]\n",
			core->index, core->inst.task_buf_limit,
			bpu_prio_left_task_num(core->prio_sched));

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	ret += sprintf(buf + ret, "%s\t%s\t\t%s\t%s\t%s\t%s\n",
					"index",
					"id:hwid:uid",
					"group",
					"prio",
					"s_time",
					"p_time(us)");
	now_point = bpu_get_time_point();
	prio_num = BPU_CORE_PRIO_NUM(core);
	for (i = prio_num - 1; i >= 0; i--) {
		osal_spin_lock_irqsave(core_spin_lock, &flags);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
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
static ssize_t bpu_core_task_time_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct bpu_task *tmp_tasks;
	int32_t i, len, start = 0, end = 0;
	int32_t ret;

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ret = sprintf(buf, "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
					"index",
					"id:hwid",
					"type",
					"group",
					"prio",
					"s_time",
					"e_time",
					"r_time");

	len = (int32_t)osal_fifo_len(&core->done_task_fifo);
	if (len <= 0) {
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	tmp_tasks = (struct bpu_task *)osal_kzalloc(len, OSAL_KMALLOC_KERNEL);
	if (tmp_tasks == NULL) {
		return sprintf(buf, "Alloc debug buffer failed!\n");
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	len = osal_fifo_out_peek(&core->done_task_fifo, tmp_tasks, (uint32_t)len);
	end = len / (int32_t)sizeof(struct bpu_task);
	if (end > MAX_TASK_TIME_RECORD) {
		start = end - MAX_TASK_TIME_RECORD;
	}
	for(i = start; i < end; i++) {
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
static ssize_t bpu_core_users_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct bpu_user *tmp_user;
	osal_list_head_t *pos, *pos_n;
	int32_t ret = 0;

	if (core == NULL) {
		return sprintf(buf, "core not inited!\n");
	}

	ret += sprintf(buf, "*User via BPU Core(%d)*\n", core->index);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	ret += sprintf(buf + ret, "%s\t\t%s\n", "user", "ratio");
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	osal_list_for_each_safe(pos, pos_n, &core->user_list) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		tmp_user = (struct bpu_user *)osal_list_entry(pos, struct bpu_user, list);
		if (tmp_user != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			ret += sprintf(buf + ret, "%d\t\t%d\n",
				(uint32_t)(tmp_user->id & USER_MASK), bpu_user_ratio(tmp_user));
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
static ssize_t bpu_core_hotplug_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_hotplug_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_power_en_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_power_en_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
#ifdef __linux__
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
static ssize_t bpu_core_power_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_power_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_thres_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_thres_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_limit_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_limit_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_hw_prio_en_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_hw_prio_en_store(struct device *dev, struct device_attribute *attr,
		const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_hw_debug_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t count = 0;
	int32_t i;
	static const char *bpu_core_hw_debug_info[] = {
		"read fw regs: 'reg_address reg_numbers 0'",
		"write fw regs: 'reg_address reg_value 1'"
	};

	osal_mutex_lock(&core->m_lock);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.debug == NULL) {
			osal_mutex_unlock(&core->m_lock);
			return sprintf(buf, "%s\n", "The bpu core not support remote debug!!");
		}
	}
	osal_mutex_unlock(&core->m_lock);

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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t bpu_core_hw_debug_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
#ifdef __linux__
	uint64_t debug_args[3] = {0};
#else
	unsigned long long debug_args[3] = {0};
#endif
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
	char *str = (char *)buf;
	uint32_t debug_args_num = 0, base;
	char *sub_str;
	int32_t ret;
	bpu_hw_ops_t *ops;
	bpu_core_fw_debug_t fw_debug;
	struct bpu_core_fw_debug_node *fw_debug_node;
	struct bpu_core_debug *debug = &core->debug;

	while ((sub_str = strsep(&str, " ")) != NULL) {
		if (strlen(sub_str) == 0u) {
			continue;
		}
		if (debug_args_num == 2u) {
			base = 10;
		} else {
			base = 16;
		}
		ret = kstrtou64(sub_str, base, &debug_args[debug_args_num]);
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

	if (debug->fw_aon_debug) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		fw_debug_node = osal_kzalloc(sizeof(*fw_debug_node), OSAL_KMALLOC_KERNEL);
		if (fw_debug_node != NULL) {
			fw_debug_node->fw_debug = fw_debug;
			fw_debug_node->ext_data = NULL;
			osal_list_add_tail(&fw_debug_node->list, &debug->fw_debug_list);
		} else {
			dev_err(dev, "bpu core aon debug record failed\n");
		}
	}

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
 * @brief linux sys store for bpu core fw debug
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t bpu_core_fw_debug_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	int32_t ret;
	bpu_hw_ops_t *ops;
	bpu_core_fw_debug_t fw_debug;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
#ifdef __linux__
	char *ext_data, *raw_buf;
	struct bpu_core_fw_debug_node *fw_debug_node;
	struct bpu_core_debug *debug = &core->debug;

	/* bpu fw debug rawdata, padding with \0 */
	fw_debug.type = (uint32_t)DEBUG_STR_WRITE;
	fw_debug.str_write.len = (uint32_t)(len + 1U);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	raw_buf = (char *)osal_kzalloc(fw_debug.str_write.len, OSAL_KMALLOC_KERNEL);
	if (raw_buf == NULL) {
		return -ENOMEM;
	}

	osal_mutex_lock(&core->m_lock);

	if (debug->fw_aon_debug) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		ext_data = osal_kzalloc(fw_debug.str_write.len, OSAL_KMALLOC_KERNEL);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		fw_debug_node = osal_kzalloc(sizeof(*fw_debug_node), OSAL_KMALLOC_KERNEL);
		if (fw_debug_node != NULL && ext_data != NULL) {
			fw_debug_node->fw_debug = fw_debug;
			fw_debug_node->ext_data = ext_data;
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			memcpy((void*)ext_data, (void*)buf, len);
			osal_list_add_tail(&fw_debug_node->list, &debug->fw_debug_list);
		} else {
			if (fw_debug_node != NULL) {
				osal_kfree(fw_debug_node);
			}
			if (ext_data != NULL) {
				osal_kfree(ext_data);
			}
			dev_err(dev, "bpu core aon debug record failed\n");
		}
	}

	if (core->hw_io != NULL && core->hw_enabled == 1U) {
		ops = &core->hw_io->ops;
		if (ops->debug != NULL) {
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			memcpy((void*)raw_buf, (void*)buf, len);
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			ret = ops->debug(&core->inst, &fw_debug, (void*)raw_buf, fw_debug.str_write.len);
			if (ret != 0) {
				osal_mutex_unlock(&core->m_lock);
				osal_kfree(raw_buf);
				dev_err(dev, "bpu core str debug failed\n");
				return ret;
			}
		} else {
			dev_err(dev, "The bpu core not support remote debug!!");
		}
	}
	osal_mutex_unlock(&core->m_lock);
	osal_kfree(raw_buf);
#else
	/* bpu fw debug rawdata */
	fw_debug.type = (uint32_t)DEBUG_STR_WRITE;
	fw_debug.str_write.len = (uint32_t)len;

	ret = mutex_lock_interruptible(&core->m_lock);
	if (ret < 0) {
		return ret;
	}
	if (core->hw_io != NULL && core->hw_enabled == 1U) {
		ops = &core->hw_io->ops;
		if (ops->debug != NULL) {
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			ret = ops->debug(&core->inst, &fw_debug, (void*)buf, len);
			if (ret != 0) {
				osal_mutex_unlock(&core->m_lock);
				dev_err(dev, "bpu core str debug failed\n");
				return ret;
			}
		} else {
			dev_err(dev, "The bpu core not support remote debug!!");
		}
	}
	osal_mutex_unlock(&core->m_lock);
#endif
	return (ssize_t)len;
}
#ifdef __linux__
/**
 * @brief release memory for bpu debug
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
static void bpu_core_release_fw_debug_mem(struct bpu_core_debug *debug)
{
	struct bpu_core_fw_debug_node *fw_debug_node, *fw_debug_node_next;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	osal_list_for_each_entry_safe(fw_debug_node, fw_debug_node_next, &debug->fw_debug_list, list) {
		osal_list_del(&fw_debug_node->list);
		if (fw_debug_node->ext_data != NULL) {
			osal_kfree(fw_debug_node->ext_data);
		}
		osal_kfree(fw_debug_node);
	}
}

/**
 * @brief linux sys show for bpu always on debug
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
static ssize_t bpu_core_aon_debug_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t count = 0;
	bpu_core_fw_debug_t *fw_debug;
	struct bpu_core_fw_debug_node *fw_debug_node;
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct bpu_core_debug *debug = &core->debug;

	osal_mutex_lock(&core->m_lock);

	if (debug->fw_aon_debug) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		osal_list_for_each_entry(fw_debug_node, &debug->fw_debug_list, list) {
			fw_debug = &fw_debug_node->fw_debug;
			if (fw_debug->type == (uint32_t)DEBUG_STR_WRITE) {
				/* ext_data always end with \n */
				count += sprintf(&buf[count], "[fw_debug] %s", fw_debug_node->ext_data);
			} else if (fw_debug->type == (uint32_t)DEBUG_REG_READ) {
				count += sprintf(&buf[count], "[hw_debug] 0x%llx 0x%x 0\n",
					fw_debug->reg_read.reg_base, fw_debug->reg_read.reg_num);
			} else {
				count += sprintf(&buf[count], "[hw_debug] 0x%llx 0x%x 1\n",
					fw_debug->reg_write.reg_base, fw_debug->reg_write.reg_val);
			}
		}
		if (count == 0) {
			count += sprintf(&buf[count], "aon debug on\n");
		}
	} else {
		count += sprintf(&buf[count], "aon debug off\n");
	}

	osal_mutex_unlock(&core->m_lock);

	return (ssize_t)count;
}

/**
 * @brief linux sys store for bpu always on debug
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
static ssize_t bpu_core_aon_debug_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	int32_t val;
	int32_t ret;
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct bpu_core_debug *debug = &core->debug;

	ret = sscanf(buf, "%d", &val);
	if (ret < 0 || (val != 0 && val != 1)) {
		return -EINVAL;
	}

	osal_mutex_lock(&core->m_lock);

	if (val == 1) {
		debug->fw_aon_debug = 1;
	} else {
		if (debug->fw_aon_debug) {
			bpu_core_release_fw_debug_mem(debug);
		}
		debug->fw_aon_debug = 0;
	}

	osal_mutex_unlock(&core->m_lock);
	return (ssize_t)len;
}
#endif
/**
 * @NO{S04E02C01I}
 * @brief resume all bpu debug when bpu re-enable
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void bpu_core_resume_debug(struct bpu_core *core)
{
	bpu_hw_ops_t *ops = NULL;
	struct bpu_core_fw_debug_node *fw_debug_node;
	struct bpu_core_debug *debug = &core->debug;

	if (core->hw_io == NULL) {
		return;
	}

	ops = &core->hw_io->ops;
	if (debug->fw_aon_debug == 1 && ops->debug != NULL) {
		/* ensure hbfw init done */
		osal_mdelay(100);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		osal_list_for_each_entry(fw_debug_node, &debug->fw_debug_list, list) {
			bpu_core_fw_debug_t *fw_debug = &fw_debug_node->fw_debug;
			if (fw_debug->type == (uint32_t)DEBUG_STR_WRITE) {
				ops->debug(&core->inst, fw_debug,
					(void*)fw_debug_node->ext_data, fw_debug->str_write.len);
			} else {
				ops->debug(&core->inst, fw_debug, NULL, 0);
			}
		}
	}
}
EXPORT_SYMBOL(bpu_core_resume_debug);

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
static ssize_t bpu_core_mem_heap_size_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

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
static ssize_t bpu_core_mem_heap_size_store(struct device *dev, struct device_attribute *attr,
		const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret;
	uint32_t tmp_val;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		bpu_dev_err(core, "BPU core%d sscanf heap size error\n",
				core->index);
		return 0;
	}

	core->inst.mem_heap_size = tmp_val;

	return (ssize_t)len;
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
static ssize_t bpu_core_trace_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t bpu_core_trace_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct bpu_core_mem *trace_mem = &core->trace_mem;
	struct bpu_core_mem *spu_trace_mem = &core->spu_trace_mem;
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(core_m_lock);
	if (core->hw_enabled > 0u) {
		osal_mutex_unlock(core_m_lock);
		return -EINVAL;
	}

	if (tmp_val > 0u) {
		if (trace_mem->addr == NULL && (trace_mem->phy_addr == 0ULL)) {
			ret = bpu_debug_mem_alloc(trace_mem, TRACE_MEM_SIZE);
			if (ret < 0) {
				osal_mutex_unlock(core_m_lock);
				bpu_dev_err(core, "BPU trace mem alloc failed, can't use trace function\n");
				return (ssize_t)len;
			}
		}
	} else {
		if ((trace_mem->addr != NULL) && (trace_mem->phy_addr != 0ULL)) {
			bpu_debug_mem_free(trace_mem);
			if ((spu_trace_mem->addr != NULL) && (spu_trace_mem->phy_addr != 0ULL)) {
				bpu_debug_mem_free(spu_trace_mem);
			}
		}
	}
	osal_mutex_unlock(core_m_lock);
#endif

	return (ssize_t)len;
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
static ssize_t bpu_core_spu_trace_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint64_t value = 0;

	osal_mutex_lock(&core->m_lock);

	value = core->spu_trace_mem.phy_addr;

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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t bpu_core_spu_trace_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct bpu_core_mem *trace_mem = &core->trace_mem;
	struct bpu_core_mem *spu_trace_mem = &core->spu_trace_mem;
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(core_m_lock);
	if (core->hw_enabled > 0u) {
		osal_mutex_unlock(core_m_lock);
		return -EINVAL;
	}

	if ((trace_mem->addr == NULL) && (trace_mem->phy_addr == 0ULL)) {
		osal_mutex_unlock(core_m_lock);
		bpu_dev_err(core, "BPU spu trace enable failed, enable trace first\n");
		return -EINVAL;
	}

	if (tmp_val > 0u) {
		if (spu_trace_mem->addr == NULL && (spu_trace_mem->phy_addr == 0ULL)) {
			ret = bpu_debug_mem_alloc(spu_trace_mem, TRACE_MEM_SIZE);
			if (ret < 0) {
				osal_mutex_unlock(core_m_lock);
				bpu_dev_err(core, "BPU spu trace mem alloc failed, can't use trace function\n");
				return (ssize_t)len;
			}
		}
	} else {
		if ((spu_trace_mem->addr != NULL) && (spu_trace_mem->phy_addr != 0ULL)) {
			bpu_debug_mem_free(spu_trace_mem);
		}
	}
	osal_mutex_unlock(core_m_lock);
#endif

	return (ssize_t)len;
}

#ifdef __linux__
/**
 * @brief linux sys show callback for bpu spu log information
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
static ssize_t bpu_core_log_spu_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint64_t value = 0;

	osal_mutex_lock(&core->m_lock);

	value = core->spu_log_mem.phy_addr;

	osal_mutex_unlock(&core->m_lock);

	return sprintf(buf, "0x%llx\n", value);
}

/**
 * @brief linux sys store callback for bpu spu log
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t bpu_core_log_spu_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct bpu_core_mem *spu_log_mem = &core->spu_log_mem;
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(core_m_lock);

	if (core->hw_enabled > 0u) {
		osal_mutex_unlock(core_m_lock);
		return -EINVAL;
	}

	if (tmp_val > 0u) {
		if (spu_log_mem->addr == NULL && (spu_log_mem->phy_addr == 0ULL)) {
			ret = bpu_debug_mem_alloc(spu_log_mem, LOG_MEM_SIZE);
			if (ret < 0) {
				osal_mutex_unlock(core_m_lock);
				bpu_dev_err(core, "BPU spu log mem alloc failed, can't use spu log\n");
				return (ssize_t)len;
			}
		}
	} else {
		if ((spu_log_mem->addr != NULL) && (spu_log_mem->phy_addr != 0ULL)) {
			bpu_debug_mem_free(spu_log_mem);
		}
	}

	osal_mutex_unlock(core_m_lock);

	return (ssize_t)len;
}
#endif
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
static ssize_t bpu_core_use_iommu_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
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
static ssize_t bpu_core_use_iommu_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint32_t tmp_val;
	int32_t ret;

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);

	if (tmp_val > 0u) {
		if (core->dev->iommu == NULL) {
			dev_err(core->dev, "The bpu core not support iommu\n");
		} else {
			core->use_iommu = 1u;
		}
	} else {
		core->use_iommu = 0u;
	}

	osal_mutex_unlock(&core->m_lock);

	return (ssize_t)len;
}

#define BUFCNT_VAL_OFFSET(_idx)                (0xFE0u + (_idx >> 1u) * 4u)
/**
 * @brief linux sys show callback for bpu core bufcnt usage information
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
static ssize_t bpu_core_bufcnt_info_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int64_t *user_bias_record;
	int32_t ret = 0, i ;
	uint32_t reg_val;
	uint16_t value;

	osal_mutex_lock(&core->m_lock);
	for(i = 0; i < (int32_t)BUFCNT_NUM; i++) {
		if ((core->bufcnt_infos[i].user_id != 0u) && (core->hw_enabled > 0u)) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			reg_val = readl(core->inst.base + BUFCNT_VAL_OFFSET(core->bufcnt_infos[i].index));
			if ((core->bufcnt_infos[i].index % 2u) == 0u) {
				value = (uint16_t)(reg_val & 0xFFFFu);
			} else {
				value = (uint16_t)(reg_val >> 16);
			}
			if (core->bufcnt_infos[i].id_info_offset == 0u) {
				//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
				ret = sprintf(buf, "%s\t%s\t%s\n", "index", "user", "value");
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
				ret += sprintf(buf + ret, "%d\t%d\t%d\n", core->bufcnt_infos[i].index,
						(uint32_t)(core->bufcnt_infos[i].user_id & USER_MASK), value);
			} else {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
				user_bias_record = (int64_t *)(g_bpu->id_info_mem.addr + core->bufcnt_infos[i].id_info_offset);
				//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
				ret = sprintf(buf, "%s\t%s\t%s\t%s\n", "index", "user", "value", "user_bias");
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
				ret += sprintf(buf + ret, "%d\t%d\t%d\t%lld\n", core->bufcnt_infos[i].index,
						(uint32_t)(core->bufcnt_infos[i].user_id & USER_MASK), value, user_bias_record[i]);
			}
		}
	}
	osal_mutex_unlock(&core->m_lock);

	return ret;
}

/**
 * @brief linux sys show callback for bpu core core lock information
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
static ssize_t bpu_core_core_lock_info_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret;

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ret = sprintf(buf, "%s:%s\n", "user", "lock_flags");

	osal_mutex_lock(&core->exclusive_config_lock);
	if (core->execusive_user_id != 0u) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		ret += sprintf(buf + ret, "%d\t0x%llx\n", (uint32_t)(core->execusive_user_id & USER_MASK), core->execusive_lock_flags);
	}
	osal_mutex_unlock(&core->exclusive_config_lock);

	return ret;
}

typedef enum {
	BPU_TEST_INVAL = 0, /**< invalid test */
	BPU_TEST_IPC_TIME, /**< IPC test*/
	BPU_TEST_ACU, /**< ACU test */
	BPU_TEST_SPU, /**< SPU test */
	BPU_TEST_VPU, /**< VPU test */
	BPU_TEST_ERR_REPORT, /**< error report test */
	BPU_TEST_EXT_INT, /**< extern interrupt test */
	BPU_TEST_PANIC, /**< panic test */
	BPU_TEST_RCORE_FRQ, /**< rcore frq config test */
	BPU_TEST_PIOPT, /**< piopt config test */
	BPU_TEST_L2SCHEDULER, /**< L2schedule test */
	BPU_TEST_ACU_L2SCHEDULER, /**< L2schedule test */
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
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static void do_bpu_core_test(struct bpu_core *core, bpu_test_type_t type)
{
	int32_t ret;
	uint64_t start_test_point, end_test_point;
	struct device *dev = core->dev;
	bpu_hw_io_t *core_hw_io = core->hw_io;

	if (core_hw_io != NULL) {
		if (core_hw_io->ops.cmd != NULL) {
			start_test_point = bpu_get_time_point();
			ret = core_hw_io->ops.cmd(&core->inst, (uint32_t)BPU_TEST, type);
			if (ret != 0) {
				dev_err(dev, "BPU Test Case(%d) Failed(%d)!\n", type, ret);
			} else {
				end_test_point = bpu_get_time_point();
				dev_err(dev, "BPU Test Case(%d) Pass, Use time(%lldus)!\n",
							type, (end_test_point - start_test_point) / (uint64_t)NSEC_PER_USEC);
			}
		} else {
			dev_err(dev, "BPU Core Nots support test!\n");
		}
	} else {
		dev_err(dev, "Makesure load valid type BPU module!\n");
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
static ssize_t bpu_core_test_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint32_t tmp_val;
	int32_t ret, i;
	static const char *bpu_test_type_info[13] = {
		[BPU_TEST_IPC_TIME] = "Test IPC timeout between host <-> bpu firmware",
		[BPU_TEST_ACU] = "Test BPU acu job in APM",
		[BPU_TEST_SPU] = "Test BPU spu job in APM",
		[BPU_TEST_VPU] = "Test BPU vpu job in APM",
		[BPU_TEST_ERR_REPORT] = "Test BPU report error to Host",
		[BPU_TEST_EXT_INT] = "Test BPU external int enable",
		[BPU_TEST_PANIC] = "Test BPU Fw Panic",
		[BPU_TEST_RCORE_FRQ] = "Test rcore frq config",
		[BPU_TEST_PIOPT] = "Test piopt config test ",
		[BPU_TEST_L2SCHEDULER] = "Test L2schedule DMA",
		[BPU_TEST_ACU_L2SCHEDULER] = "Test ACU L2schedule ",
		[BPU_TEST_ALL] = NULL
	};

	ret = sscanf(buf, "%du", &tmp_val);
	if (ret < 0) {
		return 0;
	}

	if (core->hw_enabled == 0u) {
		dev_err(core->dev, "BPU Core not Power ON, Can't be test\n");
		return (ssize_t)len;
	}

	osal_mutex_lock(&core->m_lock);

	if ((tmp_val > (uint32_t)BPU_TEST_INVAL) && (tmp_val <= (uint32_t)BPU_TEST_ALL)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		do_bpu_core_test(core, tmp_val);
	} else {
		osal_pr_info("!!Please use Valid test case id!!\n");
		for (i = (int32_t)BPU_TEST_INVAL + 1; i < (int32_t)BPU_TEST_ALL; i++) {
			osal_pr_info("[%d]: %s\n", i, bpu_test_type_info[i]);
		}
	}

	osal_mutex_unlock(&core->m_lock);

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(ratio, S_IRUGO, bpu_core_ratio_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fw_version, S_IRUGO, bpu_core_fw_version_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(queue, S_IRUGO, bpu_core_queue_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(task_time, S_IRUGO, bpu_core_task_time_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(task_running, S_IRUGO, bpu_core_task_running_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(users, S_IRUGO, bpu_core_users_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(bufcnt_info, S_IRUGO, bpu_core_bufcnt_info_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(core_lock_info, S_IRUGO, bpu_core_core_lock_info_show, NULL);

/*
 * core power level >0: kernel dvfs;
 * 0:highest; -1,-2...: different work power level */
#ifdef __linux__
static DEVICE_ATTR(power_level, S_IRUGO | S_IWUSR,
		bpu_core_power_show, bpu_core_power_store);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(thres, S_IRUGO | S_IWUSR,
		bpu_core_thres_show, bpu_core_thres_store);

/* power on/off, > 0 power on; <= 0 power off*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(power_enable, S_IRUGO | S_IWUSR,
		bpu_core_power_en_show, bpu_core_power_en_store);

/* power on/off, > 0 power on; <= 0 power off*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(hotplug, S_IRUGO | S_IWUSR,
		bpu_core_hotplug_show, bpu_core_hotplug_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(limit, S_IRUGO | S_IWUSR,
		bpu_core_limit_show, bpu_core_limit_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(hw_prio_en, S_IRUGO | S_IWUSR,
		bpu_core_hw_prio_en_show, bpu_core_hw_prio_en_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(hw_debug, S_IRUGO | S_IWUSR,
		bpu_core_hw_debug_show, bpu_core_hw_debug_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fw_debug, S_IRUGO | S_IWUSR,
		NULL, bpu_core_fw_debug_store);
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(aon_debug, S_IRUGO | S_IWUSR,
		bpu_core_aon_debug_show, bpu_core_aon_debug_store);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(mem_heap_size, S_IRUGO | S_IWUSR,
		bpu_core_mem_heap_size_show, bpu_core_mem_heap_size_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(trace, S_IRUGO | S_IWUSR,
		bpu_core_trace_show, bpu_core_trace_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(trace_spu, S_IRUGO | S_IWUSR,
		bpu_core_spu_trace_show, bpu_core_spu_trace_store);

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(test, S_IWUSR,
		NULL, bpu_core_test_store);
#ifdef __linux__
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(log_spu, S_IRUGO | S_IWUSR,
		bpu_core_log_spu_show, bpu_core_log_spu_store);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(use_iommu, S_IRUGO | S_IWUSR,
		bpu_core_use_iommu_show, bpu_core_use_iommu_store);

static struct attribute *bpu_core_attrs[] = {
	&dev_attr_ratio.attr,
	&dev_attr_fw_version.attr,
	&dev_attr_queue.attr,
	&dev_attr_task_time.attr,
	&dev_attr_task_running.attr,
#ifdef __linux__
	&dev_attr_power_level.attr,
#endif
	&dev_attr_thres.attr,
	&dev_attr_power_enable.attr,
	&dev_attr_hotplug.attr,
	&dev_attr_users.attr,
	&dev_attr_limit.attr,
	&dev_attr_hw_prio_en.attr,
	&dev_attr_hw_debug.attr,
	&dev_attr_fw_debug.attr,
#ifdef __linux__
	&dev_attr_aon_debug.attr,
#endif
	&dev_attr_mem_heap_size.attr,
	&dev_attr_trace.attr,
	&dev_attr_trace_spu.attr,
	&dev_attr_test.attr,
#ifdef __linux__
	&dev_attr_log_spu.attr,
#endif
	&dev_attr_use_iommu.attr,
	&dev_attr_bufcnt_info.attr,
	&dev_attr_core_lock_info.attr,
	NULL,
};

static struct attribute_group bpu_core_attr_group = {
	.attrs = bpu_core_attrs,
};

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
static ssize_t bpu_ratio_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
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
static ssize_t bpu_core_num_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	osal_list_head_t *pos, *pos_n;
	int32_t core_num = 0;

	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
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
static ssize_t bpu_group_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	struct bpu_task_group *tmp_group;
	osal_list_head_t *pos, *pos_n;
	int32_t ret = 0;

	if (g_bpu == NULL) {
		return sprintf(buf, "bpu not inited!\n");
	}
	ret += sprintf(buf, "%s\t\t%s\t%s\n", "group", "prop", "ratio");

	if (osal_list_empty(&g_bpu->group_list)) {
		osal_pr_err("bpu_group_show: error error, group list is empty\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_safe(pos, pos_n, &g_bpu->group_list) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		tmp_group = (struct bpu_task_group *)osal_list_entry(pos, struct bpu_task_group, list);
		if (tmp_group != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
			ret += sprintf(buf + ret, "%d(%lld)\t\t%d\t%d\n",
				bpu_group_id(tmp_group->id),
				tmp_group->user_id & USER_MASK,
				tmp_group->proportion,
				bpu_task_group_ratio(tmp_group));
		}
	}

	return ret;
}
#ifdef __linux__
/**
 * @brief register attribute to sysfs
 *
 * @param[in] dev: bpu device
 * @param[in] grp: attribute group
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
int32_t bpu_device_add_group(struct device *dev, const struct attribute_group *grp)
{
	return device_add_group(dev, grp);
}
EXPORT_SYMBOL(bpu_device_add_group);

/**
 * @brief unregister attribute from sysfs
 *
 * @param[in] dev: bpu device
 * @param[in] grp: attribute group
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
void bpu_device_remove_group(struct device *dev, const struct attribute_group *grp)
{
	device_remove_group(dev, grp);
}
EXPORT_SYMBOL(bpu_device_remove_group);
#endif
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
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	osal_list_for_each_entry(b_user, user_list, list) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		cnt += sprintf(buf + cnt, "%d\t\t%d\n",
			(uint32_t)(b_user->id & USER_MASK), bpu_user_ratio(b_user));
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
static ssize_t bpu_users_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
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

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
		ret += sprintf(buf + ret, "*User via BPU Core(%d)*\n", tmp_core->index);
		ret += fill_user_ratio_buffer(&tmp_core->user_list, buf + ret);
	}

	return ret;
}

#ifdef __linux__
static void bpu_core_debug_data_init(struct bpu_core *core)
{
	struct bpu_core_debug *debug = &core->debug;

	debug->fw_aon_debug = 0;
	osal_list_head_init(&debug->fw_debug_list);
}
static struct bus_type bpu_subsys = {
	.name = "bpu",
};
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
	char core_name[10];
	int32_t ret;

	if (core == NULL) {
		return -ENODEV;
	}

	if (g_bpu->bus == NULL) {
		bpu_dev_err(core, "BPU not register bus for sys\n");
		return -ENODEV;
	}

	ret = sprintf(core_name, "bpu%d", core->index);
	if (ret < 0) {
		bpu_dev_err(core, "Create debug name failed\n");
		return ret;
	}

	ret = device_add_group(core->dev, &bpu_core_attr_group);
	if (ret < 0) {
		bpu_dev_err(core, "Create bpu core debug group failed\n");
		return ret;
	}

	ret = sysfs_create_link(&bpu_subsys.dev_root->kobj,
			&core->dev->kobj, core_name);
	if (ret != 0) {
		device_remove_group(core->dev, &bpu_core_attr_group);
		bpu_dev_err(core, "Create link to bpu bus failed\n");
		return ret;
	}

	bpu_core_debug_data_init(core);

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
	char core_name[10];
	int32_t ret;
	struct bpu_core_debug *debug;
	struct bpu_core_mem *trace_mem;
	struct bpu_core_mem *spu_trace_mem;
	struct bpu_core_mem *spu_log_mem;;

	if (core == NULL) {
		return;
	}

	ret = sprintf(core_name, "bpu%d", core->index);
	if (ret > 0) {
		sysfs_remove_link(&bpu_subsys.dev_root->kobj, core_name);
		device_remove_group(core->dev, &bpu_core_attr_group);
	}

	trace_mem = &core->trace_mem;
	if ((trace_mem->addr != NULL) && (trace_mem->phy_addr != 0ULL)) {
		bpu_debug_mem_free(trace_mem);
	}

	spu_trace_mem = &core->spu_trace_mem;
	if ((spu_trace_mem->addr != NULL) && (spu_trace_mem->phy_addr != 0ULL)) {
		bpu_debug_mem_free(spu_trace_mem);
	}

	spu_log_mem = &core->spu_log_mem;
	if ((spu_log_mem->addr != NULL) && (spu_log_mem->phy_addr != 0ULL)) {
		bpu_debug_mem_free(spu_log_mem);
	}

	debug = &core->debug;
	if (debug->fw_aon_debug) {
		bpu_core_release_fw_debug_mem(debug);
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_sys_system_init(struct bpu *bpu_dev)
{
	int32_t ret;
	static struct kobj_attribute ratio_info = __ATTR(ratio, S_IRUGO, bpu_ratio_show, NULL);
	static struct kobj_attribute core_num_info = __ATTR(core_num, S_IRUGO, bpu_core_num_show, NULL);
	static struct kobj_attribute grp_info = __ATTR(group, S_IRUGO, bpu_group_show, NULL);
	static struct kobj_attribute users_info = __ATTR(users, S_IRUGO, bpu_users_show, NULL);
	static struct attribute *bpu_attrs[] = {
		&ratio_info.attr,
		&core_num_info.attr,
		&grp_info.attr,
		&users_info.attr,
		NULL,
	};
	static struct attribute_group bpu_attr_group = {
		.attrs = bpu_attrs,
	};
	static const struct attribute_group *bpu_attr_groups[] = {
		&bpu_attr_group,
		NULL,
	};

	if (bpu_dev == NULL) {
		bpu_pr_err("no device for bpu subsystem\n");
		return -ENODEV;
	}

	ret = subsys_system_register(&bpu_subsys, bpu_attr_groups);
	if (ret != 0) {
		bpu_pr_err("failed to register bpu subsystem\n");
	}

	bpu_dev->bus = &bpu_subsys;

	return ret;
}
#endif

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct bus_type bpu_subsys = {
	.name = "bpu",
};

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
void bpu_core_discard_sys(const struct bpu_core *core)
{
	char core_name[10];
	int32_t ret;

	if (core == NULL) {
		return;
	}

	ret = sprintf(core_name, "bpu%d", core->index);
	if (ret > 0) {
		sysfs_remove_link(&bpu_subsys.dev_root->kobj, core_name);
		device_remove_group(core->dev, &bpu_core_attr_group);
	}

	return;
}
EXPORT_SYMBOL(bpu_core_discard_sys);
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
	int32_t ret;

	if (core == NULL) {
		return -ENODEV;
	}

	ret = snprintf(core->dev->kobj.sfs.path, sizeof(core->dev->kobj.sfs.path),
					"/sys/devices/system/bpu/bpu%d", core->index);
	if (ret <= 0) {
		bpu_pr_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}

	ret = sysfs_create_group(&core->dev->kobj, &bpu_core_attr_group);
	if (ret < 0) {
		bpu_dev_err(core, "Create bpu core debug group failed\n");
		return ret;
	}
	core->dev->kobj.dev = core->dev;
	core->dev->kobj.sfs.nbytes = BPU_MAX_SYSFS_SIZE;
	dev_set_drvdata(core->dev, core);

	return 0;
}

EXPORT_SYMBOL(bpu_core_create_sys);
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_sys_system_init(struct bpu *bpu_dev)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	static struct kobj_attribute ratio_info = __ATTR(ratio, S_IRUGO, bpu_ratio_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static struct kobj_attribute core_num_info = __ATTR(core_num, S_IRUGO, bpu_core_num_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static struct kobj_attribute grp_info = __ATTR(group, S_IRUGO, bpu_group_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static struct kobj_attribute users_info = __ATTR(users, S_IRUGO, bpu_users_show, NULL);
	static struct kobj_attribute bpu0_info = __ATTR(bpu0, S_IRUGO, bpu_users_show, NULL);
	static struct attribute *bpu_attrs[] = {
		&ratio_info.attr,
		&core_num_info.attr,
		&grp_info.attr,
		&users_info.attr,
		&bpu0_info.attr,
		NULL,
	};
	static struct attribute_group bpu_attr_group = {
		.attrs = bpu_attrs,
	};

	if (bpu_dev == NULL) {
		bpu_pr_err("no device for bpu subsystem\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	bpu_dev->dev = (struct device *)osal_malloc(sizeof(struct device));
	if(bpu_dev->dev == NULL)
		return -ENOMEM;
	(void)memset(bpu_dev->dev, 0, sizeof(struct device));
	ret = snprintf(bpu_dev->dev->kobj.sfs.path, sizeof(bpu_dev->dev->kobj.sfs.path),
					"/sys/devices/system/bpu");
	if (ret <= 0) {
		bpu_pr_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}
	ret = sysfs_create_group(&bpu_dev->dev->kobj, &bpu_attr_group);
	if (ret < 0) {
		bpu_pr_err("Create bpu core debug group failed\n");
		return ret;
	}
	bpu_dev->dev->kobj.dev = bpu_dev->dev;
	bpu_dev->dev->kobj.sfs.nbytes = BPU_MAX_SYSFS_SIZE;
	dev_set_drvdata(bpu_dev->dev, bpu_dev);

	return ret;
}
#endif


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
void bpu_sys_system_exit(const struct bpu *bpu_dev)
{
	if (bpu_dev == NULL) {
		return;
	}
	if (bpu_dev->bus != NULL) {
		bus_unregister(bpu_dev->bus);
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
int bpu_core_fault_injection_store(struct device *dev,
		const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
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

	osal_mutex_lock(&core->mutex_lock);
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
		char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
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
static int bpu_msg_open(struct inode *ind, struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *tmp_core = (struct bpu_core *)pde_data(ind);

	if (tmp_core == NULL) {
		return -ENODEV;
	}

	filp->private_data = tmp_core;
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
static int bpu_msg_release(struct inode *ind, struct file *filp)
{
	filp->private_data = NULL;
	return 0;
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
uint32_t bpu_msg_read(char __user *buf, size_t count, void *msg_base)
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
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
		to_out_len = min((tmp_tail - tmp_head), (u32)count);
#ifdef __linux__
		if (is_vmalloc_addr(buf)) {
			memcpy((void *)buf, (void *)to_out_base, (size_t)to_out_len);
		} else {
#endif
		ret = (int32_t)osal_copy_to_app(buf, to_out_base, to_out_len);
		if (ret != 0) {
			return 0;
		}
#ifdef __linux__
		}
#endif

		head_offset[use_buf_index] = tmp_head + to_out_len;
		if ((state[use_buf_index] == (uint32_t)BUF_FULL) &&
				(head_offset[use_buf_index] == tmp_tail)) {
			bpu_msg_clear_log_buf(log_header, use_buf_index);
		}
	}

	return to_out_len;
}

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
static ssize_t bpu_log_msg_read(struct file *filp, char __user *buf,
			 size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *tmp_core = (struct bpu_core *)filp->private_data;
	ssize_t ret;

	if (tmp_core == NULL) {
		return -ENODEV;
	}

	osal_mutex_lock(&tmp_core->m_lock);
	ret = (ssize_t)bpu_msg_read(buf, count, tmp_core->log_mem.addr);

	osal_mutex_unlock(&tmp_core->m_lock);

	return ret;
}
#ifdef __linux__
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

/**
 * @brief bpu spu log read function callback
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
static ssize_t bpu_spu_log_msg_read(struct file *filp, char __user *buf,
			 size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)filp->private_data;
	ssize_t ret;

	if (core == NULL) {
		return -ENODEV;
	}

	osal_mutex_lock(&core->m_lock);

	ret = (ssize_t)bpu_msg_read(buf, count, core->spu_log_mem.addr);

	osal_mutex_unlock(&core->m_lock);

	return ret;
}


/**
 * @brief bpu spu log poll function callback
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
static __poll_t bpu_spu_log_msg_poll(struct file *filp, poll_table *wait)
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

static uint32_t bpu_trace_fill_msg(trace_element_t *ele, void *buf, uint32_t start_pos)
{
	uint32_t ret;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ret = snprintf(buf + start_pos, TRACE_BUFFER_SIZE, "%c %llu %u %u %u %u %u %u %s\n",
		ele->t_name, ele->timestamp, ele->task_id, ele->model_id, ele->u_id,
		ele->prio, ele->vm_id, ele->type, ele->info);

	return ret;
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
#ifdef __linux__
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static ssize_t trace_msg_read(struct bpu_core *core, char __user *buf, void *base,
			 size_t count, loff_t *ppos)
{
	uint32_t w_bytes = 0;
	int32_t ret;
	uint32_t r_index, w_index;
	void *trace_data_buf;

	if (base == NULL) {
		return 0;
	}

	trace_data_buf = osal_kmalloc(count, OSAL_KMALLOC_KERNEL);
	if (trace_data_buf == NULL) {
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	trace_buf_header_t *header = (trace_buf_header_t*)base;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
	trace_element_t *elts = (trace_element_t*)((void*)header + sizeof(trace_buf_header_t));

	osal_mutex_lock(&core->m_lock);

	r_index = header->r_index;
	w_index = header->w_index;

	/* no trace data */
	if (r_index == w_index) {
		osal_mutex_unlock(&core->m_lock);
		osal_kfree(trace_data_buf);
		return 0;
	} else if (r_index < w_index) {
		/* read to the position of w_index */
		w_bytes = 0;
		do {
			r_index++;
			w_bytes += bpu_trace_fill_msg(&elts[r_index], trace_data_buf, w_bytes);
			/* no space for next one */
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if ((size_t)(w_bytes + TRACE_BUFFER_SIZE) > count) {
				break;
			}
		} while(r_index < w_index);
	} else {
		/* read to the end */
		w_bytes = 0;
		for (r_index++; r_index < header->elt_size; r_index++) {
			w_bytes += bpu_trace_fill_msg(&elts[r_index], trace_data_buf, w_bytes);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if ((size_t)(w_bytes + TRACE_BUFFER_SIZE) > count) {
				break;
			}
		}

		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if ((size_t)(w_bytes + TRACE_BUFFER_SIZE) <= count) {
			r_index = 0;
			w_bytes += bpu_trace_fill_msg(&elts[r_index], trace_data_buf, w_bytes);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			if ((size_t)(w_bytes + TRACE_BUFFER_SIZE) <= count) {
				do {
					r_index++;
					w_bytes += bpu_trace_fill_msg(&elts[r_index], trace_data_buf, w_bytes);
					//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
					if ((size_t)(w_bytes + TRACE_BUFFER_SIZE) > count) {
						break;
					}
				} while(r_index < w_index);
			}
		}
	}

	/* update read index */
	header->r_index = r_index;

	ret = (int32_t)copy_to_user(buf, trace_data_buf, w_bytes);
	if (ret != 0) {
		w_bytes = 0;
	}

	osal_mutex_unlock(&core->m_lock);
	osal_kfree(trace_data_buf);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	return w_bytes;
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static ssize_t bpu_trace_msg_read(struct file *filp, char __user *buf,
			 size_t count, loff_t *ppos)
{
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)filp->private_data;

	if (core == NULL) {
		return -ENODEV;
	}

	return trace_msg_read(core, buf, core->trace_mem.addr, count, ppos);
#else
	return 0;
#endif
}

static ssize_t bpu_spu_trace_msg_read(struct file *filp, char __user *buf,
			 size_t count, loff_t *ppos)
{
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)filp->private_data;

	if (core == NULL) {
		return -ENODEV;
	}

	return trace_msg_read(core, buf, core->spu_trace_mem.addr, count, ppos);
#else
	return 0;
#endif
}

#ifdef __linux__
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_msg_init(struct bpu_core *core)
{
	char name[32];
	struct proc_dir_entry *log_msg_proc;
#ifdef __linux__
	struct proc_dir_entry *spu_log_msg_proc;
#endif
	struct proc_dir_entry *trace_msg_proc;
	struct proc_dir_entry *spu_trace_msg_proc;
	static const struct proc_ops bpu_log_msg_proc_ops = {
#ifdef __linux__
		.proc_flags	= PROC_ENTRY_PERMANENT,
		.proc_poll	= bpu_log_msg_poll,
		.proc_lseek	= generic_file_llseek,
#endif
		.proc_read	= bpu_log_msg_read,
		.proc_open	= bpu_msg_open,
		.proc_release	= bpu_msg_release,
	};

#ifdef __linux__
	static const struct proc_ops bpu_spu_log_msg_proc_ops = {
		.proc_flags	= PROC_ENTRY_PERMANENT,
		.proc_poll	= bpu_spu_log_msg_poll,
		.proc_lseek	= generic_file_llseek,

		.proc_read	= bpu_spu_log_msg_read,
		.proc_open	= bpu_msg_open,
		.proc_release	= bpu_msg_release,
	};
#endif

	static const struct proc_ops bpu_trace_msg_proc_ops = {
#ifdef __linux__
		.proc_flags	= PROC_ENTRY_PERMANENT,
		.proc_poll	= bpu_trace_msg_poll,
		.proc_lseek	= generic_file_llseek,
#endif
		.proc_read	= bpu_trace_msg_read,
		.proc_open	= bpu_msg_open,
		.proc_release	= bpu_msg_release,
	};

	static const struct proc_ops bpu_spu_trace_msg_proc_ops = {
#ifdef __linux__
		.proc_flags	= PROC_ENTRY_PERMANENT,
		.proc_poll	= bpu_trace_msg_poll,
		.proc_lseek	= generic_file_llseek,
#endif
		.proc_read	= bpu_spu_trace_msg_read,
		.proc_open	= bpu_msg_open,
		.proc_release	= bpu_msg_release,
	};

	if (core == NULL) {
		return -EINVAL;
	}

	(void)snprintf(name, 32, "bpu%d_msg", core->index);
	log_msg_proc = proc_create_data(name, S_IRUSR, NULL,
			&bpu_log_msg_proc_ops, (void *)core);
	core->log_msg_proc = log_msg_proc;
	if (log_msg_proc == NULL) {
		return -EINVAL;
	}

#ifdef __linux__
	(void)snprintf(name, 32, "bpu%d_spu_msg", core->index);
	spu_log_msg_proc = proc_create_data(name, S_IRUSR, NULL,
			&bpu_spu_log_msg_proc_ops, (void *)core);

	core->spu_log_msg_proc = spu_log_msg_proc;
	if (spu_log_msg_proc == NULL) {
		proc_remove(core->log_msg_proc);
		return -EINVAL;
	}
#endif

	(void)snprintf(name, 32, "bpu%d_trace", core->index);
	trace_msg_proc = proc_create_data(name, S_IRUSR, NULL,
			&bpu_trace_msg_proc_ops, (void *)core);
	core->trace_msg_proc = trace_msg_proc;
	if (trace_msg_proc == NULL) {
		proc_remove(core->log_msg_proc);
#ifdef __linux__
		proc_remove(core->spu_log_msg_proc);
#endif
		return -EINVAL;
	}

	(void)snprintf(name, 32, "bpu%d_spu_trace", core->index);
	spu_trace_msg_proc = proc_create_data(name, S_IRUSR, NULL,
			&bpu_spu_trace_msg_proc_ops, (void *)core);
	core->spu_trace_msg_proc = spu_trace_msg_proc;
	if (spu_trace_msg_proc == NULL) {
		proc_remove(core->log_msg_proc);
#ifdef __linux__
		proc_remove(core->spu_log_msg_proc);
#endif
		proc_remove(core->trace_msg_proc);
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
	if (core == NULL) {
		return;
	}
	proc_remove(core->trace_msg_proc);
	proc_remove(core->log_msg_proc);
#ifdef __linux__
	proc_remove(core->spu_log_msg_proc);
#endif
	proc_remove(core->spu_trace_msg_proc);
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

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
	va_start(args, fmt);
	if (core != NULL) {
		dev_vprintk_emit(LOGLEVEL_ERR, core->dev, fmt, args);
		bpu_extra_ops_report(&core->inst, 0, (uint64_t)DIAG_ERRNO_MAKE(file_no, line_no), 2u);
	} else {
		vprintk_emit(0, LOGLEVEL_ERR, NULL, fmt, args);
	}

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS] ## violation reason SYSSW_V_17.1_01
	va_end(args);
}
EXPORT_SYMBOL(bpu_error_report);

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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
				ioaddr = (char *)osal_iomap(reserved_mem.start, resource_size(&reserved_mem));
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

/**
 * @NO{S04E02C01I}
 * @brief Report bpu excepiotn event to fw for debug
 *
 * @param[in] core_index: the bpu core index
 * @param[in] err_code: exception error code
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_core_exception_event(int32_t core_index, uint32_t err_code)
{
	struct bpu_core *tmp_core;
	uint64_t flags;

	if (core_index < 0) {
		return;
	}

	if (g_bpu == NULL) {
		return;
	}

	osal_spin_lock_irqsave(&g_bpu->spin_lock, &flags);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (tmp_core->inst.index == core_index) {
			osal_spin_lock(&tmp_core->spin_lock);
			osal_spin_lock(&tmp_core->hw_io_spin_lock);
			if (tmp_core->hw_io != NULL) {
				if (tmp_core->hw_io->ops.cmd!= NULL) {
					(void)tmp_core->hw_io->ops.cmd(&tmp_core->inst, (uint32_t)BPU_EXCEPTION, (uint64_t)err_code);
				}
			}
			osal_spin_unlock(&tmp_core->hw_io_spin_lock);
			osal_spin_unlock(&tmp_core->spin_lock);

			osal_spin_unlock_irqrestore(&g_bpu->spin_lock, &flags);
			return;
		}
	}
	osal_spin_unlock_irqrestore(&g_bpu->spin_lock, &flags);
}
EXPORT_SYMBOL(bpu_core_exception_event);
