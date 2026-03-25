/**
 * @file ddr-perf-monitor.c
 *
 * @NO{S03E05C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

/**
 * @def pr_fmt
 * @brief define the prefix of print info
 */
#define pr_fmt(fmt) "DDR Perf Monitor: " fmt

#ifdef __lnx__
#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/device.h>
#include <linux/device/class.h>
#include <linux/interrupt.h>
#include <linux/ioctl.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/units.h>
#endif

#include "ddr_perf_monitor.h"
#ifdef DDR_MONITOR_USE_REMOVE
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct class *ddr_perf_mon_class = NULL;
#endif

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief
 *
 * @param[in] inode: the inode of target char device
 *		range: (0, ~); default: the inode of target char device
 * @param[out] file: file pointer of target char device, update ddr_mon_dev
 *into private_data range: (0, ~); default: file pointer of target char device
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int ddr_perf_monitor_open(struct inode *inode, struct file *file)
{
	struct ddr_perf_monitor *ddr_mon_dev;
	int ret = 0;

	ddr_mon_dev =
		// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		container_of(inode->i_cdev, struct ddr_perf_monitor, cdev);
	if (ddr_mon_dev == NULL) {
		pr_err("No device\n");
		return -ENODEV;
	}
	file->private_data = ddr_mon_dev;
	mutex_lock(&ddr_mon_dev->mutex);
	if (ddr_mon_dev->opened_cnt > 0) {
		ret = -EBUSY;
		// pr_err("ddr_perf_mon %d has been opened by pid: %d. However pid:%d tries to open it",
		// 	ddr_mon_dev->index, ddr_mon_dev->pid, current->pid);
	} else {
		ddr_mon_dev->opened_cnt = 1;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		writel(0xFFFF, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
		// ddr_mon_dev->pid = current->pid;
	}
	mutex_unlock(&ddr_mon_dev->mutex);

	return ret;
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief release
 *
 * @param[in] inode: the inode of target char device
 *		range: (0, ~); default: the inode of target char device
 * @param[out] file: file pointer of target char device, update ddr_mon_dev
 *into private_data range: (0, ~); default: file pointer of target char device
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int ddr_perf_monitor_release(struct inode *inode, struct file *file)
{
	struct ddr_perf_monitor *ddr_mon_dev;

	ddr_mon_dev =
		// coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		container_of(inode->i_cdev, struct ddr_perf_monitor, cdev);
	file->private_data = ddr_mon_dev;
	mutex_lock(&ddr_mon_dev->mutex);
	ddr_mon_dev->opened_cnt = 0;
	ddr_mon_dev->pid = 0;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x0, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	mutex_unlock(&ddr_mon_dev->mutex);
	return 0;
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief Read perf monitor data into user buffer.
 * This function will wait until driver collect enough information
 *
 * @param[in] file: file pointer of target cdev, using the private_data member
 *		range: (0, ~); default: file pointer of target char device
 * @param[out] buffer: copy perf monitor data into this buffer
 *		range: (0, ~); default: user buffer
 * @param[in] count: not used
 *		range: (0, ~); default: not 0
 * @param[out] ppos: not used
 *		range: (0, ~); default: not 0
 *
 * @retval > 0: the length of copied data
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t ddr_perf_monitor_read(struct file *file, char __user *buffer,
				     size_t count, loff_t *ppos)
{
	struct ddr_perf_monitor *ddr_mon_dev;
	struct ddr_perf_mon_sample *sample;
	struct ddr_perf_mon_data *ddr_info, *buf;
	uint32_t sample_cnt;
	int rec_cnt;
	uint32_t index, start;
	unsigned long flags;
	unsigned long len = 0;
	ssize_t ret = 0;
	uint32_t i = 0;

	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ddr_mon_dev = file->private_data;
	if (ddr_mon_dev == NULL) {
		pr_err("No DDR monitor device\n");
		return -ENODEV;
	}

	spin_lock_irqsave(&ddr_mon_dev->lock, flags);
	sample = &ddr_mon_dev->sample;
	sample_cnt = sample->count;
	if (sample_cnt == 0U) {
		pr_err("wrong sample count\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unlock;
	}
	spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	wait_event_interruptible(ddr_mon_dev->wq_head,
				 atomic_read(&ddr_mon_dev->rec_cnt) >=
					 (int32_t)sample_cnt);
	spin_lock_irqsave(&ddr_mon_dev->lock, flags);
	ddr_info = ddr_mon_dev->all_record;

	rec_cnt = atomic_read(&ddr_mon_dev->rec_cnt);
	if (rec_cnt <= 0) {
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unlock;
	}

	if (rec_cnt > (int32_t)MAX_SAMPLE_CNT)
		rec_cnt = (int32_t)MAX_SAMPLE_CNT;

	start = (ddr_mon_dev->write_index + MAX_SAMPLE_CNT - (uint32_t)rec_cnt) %
		MAX_SAMPLE_CNT;
	buf = ddr_mon_dev->record_buffer;
	// pr_err("size of ddr_mon_dev->record_buffer %ld\n", sizeof(ddr_mon_dev->record_buffer));
	for (i = 0; i < (uint32_t)rec_cnt; i++) {
		index = (start + i) % MAX_SAMPLE_CNT;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(buf + i, ddr_info + index, sizeof(struct ddr_perf_mon_data));
	}
	atomic_set(&ddr_mon_dev->rec_cnt, 0);
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	len = ((unsigned long)rec_cnt * sizeof(struct ddr_perf_mon_data));
	ret = (ssize_t)len;
	spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);

	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
	if (copy_to_user(buffer, buf, len)) {
		pr_err("failed to copy data to user.\n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto exit;

err_unlock:
	spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);
exit:
	return ret;
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief Callback function for cdev's write
 *
 * @param[in] file: not used
 *		range: (0, ~); default: not 0
 * @param[in] buffer: not used
 *		range: (0, ~); default: not 0
 * @param[in] count: not used
 *		range: (0, ~); default: not 0
 * @param[out] ppos: not used
 *		range: (0, ~); default: not 0
 *
 * @retval = 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t ddr_perf_monitor_write(struct file *file,
				      const char __user *buffer, size_t count,
				      loff_t *ppos)
{
	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Start the specific monitor
 *
 * @param[in] ddr_mon_dev: Start the specific monitor
 * @param[out] ddr_mon_dev: Update information in specific monitor
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_monitor_start(struct ddr_perf_monitor *ddr_mon_dev)
{
	uint32_t reg_enable;
	ulong flags;
	void __iomem *port_base; /* TODO readw? */
	(void)port_base;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	port_base = ddr_mon_dev->base +  MPXX_BASE_OFFSET;
	if (ddr_mon_dev->dev_start) {
		dev_warn(&ddr_mon_dev->pdev->dev,
			 "perf monitor already start\n");
	}

	spin_lock_irqsave(&ddr_mon_dev->lock, flags);
	memset(ddr_mon_dev->record_buffer, 0,
	       sizeof(struct ddr_perf_mon_data) * MAX_SAMPLE_CNT);
	memset(ddr_mon_dev->all_record, 0, sizeof(struct ddr_perf_mon_data) * MAX_SAMPLE_CNT);
	ddr_mon_dev->write_index = 0;
	atomic_set(&ddr_mon_dev->rec_cnt, 0);
	ddr_mon_dev->ktime_start = (ktime_t)ktime_get();
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg_enable = readl(ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg_enable = reg_enable | REG_PERF_MONITOR_ENABLE_GLOBAL_ENABLE |
		     REG_PERF_MONITOR_ENABLE_DDRC_ENABLE;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x00, ddr_mon_dev->base + REG_PERF_MONITOR_SETMASK);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x01, ddr_mon_dev->base + REG_PERF_MONITOR_UNMASK);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0xFFFF, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	ddr_mon_dev->dev_start = 1;
	spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief
 *
 * @param[in] ddr_mon_dev: Stop the specific monitor
 * @param[out] ddr_mon_dev: Update information in specific monitor
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_monitor_stop(struct ddr_perf_monitor *ddr_mon_dev)
{
	ulong flags;

	spin_lock_irqsave(&ddr_mon_dev->lock, flags);

	ddr_mon_dev->dev_start = 0;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x0, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);

	spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief write info's enable, rid, wid regs
 *
 * @param[in] ddr_mon_dev: an ddr_perf_monitor, provides address.
 * @param[in] info: regs written according to.
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void set_port_cfg_regs(struct ddr_perf_monitor *ddr_mon_dev,
				     struct ddr_perf_mon_port_info *info)
{
	void __iomem *port_base; /* TODO readw? */
	ulong val;
	// coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_02
	// coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	u32 low, up;
	u32 reg;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	port_base = ddr_mon_dev->base + (info->idx + 1U) * MPXX_BASE_OFFSET;
	/* write enable reg */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = readl(ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	if (info->port_start) {
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		set_bit((uint64_t)info->idx + 1U, &val);
	} else {
		// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		clear_bit((uint64_t)info->idx + 1U, &val);
	}

	/* TODO change here */
	// writel(val, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	/* write read range reg */
	low = info->read_low_bound;
	up = info->read_up_bound;
	reg = low | (up << 8);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(reg, port_base + MASTER_RID_CFG_OFFSET);
	/* write write range reg */
	low = info->write_low_bound;
	up = info->write_up_bound;
	reg = low | (up << 8);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(reg, port_base + MASTER_WID_CFG_OFFSET);
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Set specific port status in a ddr perf monitor
 * read/write lower/upper bound
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[out] ddr_mon_dev: update port info in ddr perf monitor
 * @param[in] info: Store the information of port
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_monitor_set_port(struct ddr_perf_monitor *ddr_mon_dev,
				     struct ddr_perf_mon_port_info *info)
{
	if (ddr_mon_dev->dev_start) {
		dev_warn(&ddr_mon_dev->pdev->dev,
			 "perf monitor already start, should "
			 "stop monitor to set port info\n");
		return -EINVAL;
	}

	if (info->idx >= (u32)TYPE_CNT) {
		dev_warn(&ddr_mon_dev->pdev->dev, "port index %u exceed max\n",
			 info->idx);
		return -EINVAL;
	}

	set_port_cfg_regs(ddr_mon_dev, info);

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief get  port configs. e.g. enable, read/write lower/upper bounds
 *  from ddr_mon_dev
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[out] info: Store the information of port
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_monitor_get_port_info(struct ddr_perf_monitor *ddr_mon_dev,
					  struct ddr_perf_mon_port_info *info)
{
	void __iomem *port_base;
	ulong val;
	uint32_t val_u32;

	if (info->idx >= (uint32_t)TYPE_CNT) {
		dev_warn(&ddr_mon_dev->pdev->dev, "port index %u exceed max\n",
			 info->idx);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	port_base = ddr_mon_dev->base + (info->idx + 1U) * MPXX_BASE_OFFSET;
	/* read enable status into port info */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = readl(ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	// coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	info->port_start = test_bit(info->idx + 1U, &val);
	/* read rid_cfg into port info */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val_u32 = readl(port_base + MASTER_RID_CFG_OFFSET);
	info->read_low_bound = val_u32 & 0xffU;
	info->read_up_bound = (val_u32 >> 8) & 0xffU;
	/* read wid_cfg into port info */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val_u32 = readl(port_base + MASTER_WID_CFG_OFFSET);
	info->write_low_bound = val_u32 & 0xffU;
	info->write_up_bound = (val_u32 >> 8) & 0xffU;

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Set ddr perf monitor's sample information
 *
 * @param[in/out] ddr_mon_dev:
 * @param[in/out] sample: sample configs. period, count.
 *
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[out] ddr_mon_dev: update port info in ddr perf monitor
 * @param[in] sample: Sample information
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int
ddr_perf_monitor_set_sample_config(struct ddr_perf_monitor *ddr_mon_dev,
				   struct ddr_perf_mon_sample *sample)
{
	void __iomem *base;
	u32 pclks;

	base = ddr_mon_dev->base;
	if (base == NULL) {
		pr_err("can not get ddr_mon_dev base register addr\n");
		return -EINVAL;
	}

	pclks = (uint32_t)(sample->period * (SYS_PCLK_HZ / HZ_PER_MHZ));

	spin_lock(&ddr_mon_dev->lock);
	memcpy(&ddr_mon_dev->sample, sample,
	       sizeof(struct ddr_perf_mon_sample));
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(pclks, base + REG_PERF_MONITOR_PERIOD);
	spin_unlock(&ddr_mon_dev->lock);

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Set ddr perf monitor's sample information
 *
 * @param[in/out] ddr_mon_dev:
 * @param[in/out] sample:
 *
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[out] sample: sampling information
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int
ddr_perf_monitor_get_sample_config(struct ddr_perf_monitor *ddr_mon_dev,
				   struct ddr_perf_mon_sample *sample)
{
	void __iomem *base;

	base = ddr_mon_dev->base;
	if (base == NULL) {
		pr_err("can not get register addr\n");
		return -EINVAL;
	}

	spin_lock(&ddr_mon_dev->lock);
	/* for accurancy, read period count directly */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	sample->period = readl(base + REG_PERF_MONITOR_PERIOD);
	sample->count = ddr_mon_dev->sample.count;
	spin_unlock(&ddr_mon_dev->lock);

	pr_info("get sample, period: %u, count %u\n", sample->period,
	       sample->count);
	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief get ddr perf monitor's sample information
 *
 * @param[in/out] ddr_mon_dev:
 * @param[in/out] sample:
 *
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[in] info: Buffer to store the global information of ddr perf monitor
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int
ddr_perf_monitor_get_global_info(struct ddr_perf_monitor *ddr_mon_dev,
				 struct ddr_perf_mon_global_info *info)
{
	void __iomem *base;
	u32 val;
	int32_t ret;

	base = ddr_mon_dev->base;
	if (base == NULL) {
		pr_err("can not get register addr\n");
		return -EINVAL;
	}

	ret = ddr_perf_monitor_get_sample_config(ddr_mon_dev, &info->sample);
	if (ret != 0) {
		pr_err("get sample failed\n");
		return -EINVAL;
	}

	spin_lock(&ddr_mon_dev->lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = readl(base + REG_PERF_MONITOR_ENABLE);
	info->enable = val;
	/* TODO: check whether global enable status meet with ddrc enable status*/
	spin_unlock(&ddr_mon_dev->lock);

	return 0;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief check params into ioctl
 *
 * @param[in] ddr_mon_dev: the specific ddr perf monitor to operate
 * @param[in] cmd: cmd used in ioctl
 * @param[in] arg: arg from userspace ioctl
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int check_ioctl_input(struct file *file, unsigned int cmd,
			     unsigned long arg)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct ddr_perf_monitor *ddr_mon_dev = file->private_data;

	struct device *dev = NULL;
	(void)dev;

	if (ddr_mon_dev == NULL)
		return -ENODEV;

	if (ddr_mon_dev->base == NULL) {
		pr_err("can not get register addr\n");
		return -EINVAL;
	}

	if (NULL != ddr_mon_dev->pdev)
		dev = &ddr_mon_dev->pdev->dev;
	else
		return -ENODEV;

	if (arg == 0U) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (cmd != IOCTL_DDR_MONITOR_START &&
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		    cmd != IOCTL_DDR_MONITOR_STOP) {
			dev_err(dev, "too few arguments\n");
			return -EINVAL;
		}
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static long ioctl_case_part1(struct file *file, unsigned int cmd,
			     unsigned long arg)
{
	unsigned long flags;
	struct ddr_perf_monitor *ddr_mon_dev;
	struct ddr_perf_mon_data *ddr_info;
	struct ddr_perf_mon_sample sample;
	void __iomem *base;
	struct ddr_perf_mon_reg reg;
	u32 index;
	int32_t ret;
	struct device *dev;
	(void)dev;

	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ddr_mon_dev = file->private_data;
	base = ddr_mon_dev->base;
	dev = &ddr_mon_dev->pdev->dev;

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_REG_READ:
		// coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (copy_from_user(&reg, (struct ddr_perf_mon_reg __user *)arg,
				   sizeof(reg))) {
			pr_err("failed to copy data from user.\n");
			return -EFAULT;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		reg.value = readl(base + reg.offset);
		// coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((struct ddr_perf_mon_reg __user *)arg, &reg,
				 sizeof(reg))) {
			pr_err("failed to copy data to user.\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_REG_WRITE:
		// coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_from_user(&reg, (struct ddr_perf_mon_reg __user *)arg,
				   sizeof(reg))) {
			pr_err("failed to copy data from user.\n");
			return -EFAULT;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		writel(reg.value, base + reg.offset);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	case IOCTL_DDR_MONITOR_CUR_GET:
		spin_lock_irqsave(&ddr_mon_dev->lock, flags);
		ddr_info = ddr_mon_dev->record_buffer;
		index = ddr_mon_dev->write_index;
		spin_unlock_irqrestore(&ddr_mon_dev->lock, flags);

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)arg, (void *)(ddr_info + index),
				 sizeof(*ddr_info))) {
			pr_err("failed to copy data to user.\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_SAMPLE_SET:
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_from_user((void *)&sample, (void __user *)arg,
				   sizeof(struct ddr_perf_mon_sample))) {
			pr_err("failed to copy data from user.\n");
			return -EINVAL;
		}
		ret = ddr_perf_monitor_set_sample_config(ddr_mon_dev, &sample);
		if (ret != 0) {
			dev_err(dev, "set sample failed\n");
			return -EINVAL;
		}
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static long ioctl_case_part2(struct file *file, unsigned int cmd,
			     unsigned long arg)
{
	struct ddr_perf_monitor *ddr_mon_dev;
	void __iomem *base;
	int32_t ret;
	struct device *dev = NULL;
	struct ddr_perf_mon_port_info info;
	struct ddr_perf_mon_global_info global_info;

	(void)base;
	(void)dev;
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ddr_mon_dev = file->private_data;
	base = ddr_mon_dev->base;
	dev = &ddr_mon_dev->pdev->dev;
	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	case IOCTL_DDR_MONITOR_PORT_SET:
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_from_user((void *)&info, (void __user *)arg,
				   sizeof(struct ddr_perf_mon_port_info))) {
			dev_err(dev,
				"failed to copy port set data from user.\n");
			return -EINVAL;
		}

		ret = ddr_perf_monitor_set_port(ddr_mon_dev, &info);
		if (ret != 0) {
			dev_err(dev, "set port info failed\n");
			return -EINVAL;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_PORT_GET:
		// coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_from_user((void *)&info, (void __user *)arg,
				   sizeof(struct ddr_perf_mon_port_info))) {
			dev_err(dev, "failed to copy data from user.\n");
			return -EINVAL;
		}

		ret = ddr_perf_monitor_get_port_info(ddr_mon_dev, &info);
		if (ret != 0) {
			dev_err(dev, "set port status failed\n");
			return -EINVAL;
		}

		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)arg, (void *)&info,
				 sizeof(struct ddr_perf_mon_port_info))) {
			pr_err("failed to copy data to user.\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_GLOBAL_GET:
		ret = ddr_perf_monitor_get_global_info(ddr_mon_dev,
						       &global_info);
		if (ret != 0) {
			dev_err(dev, "get global port info failed\n");
			return -EINVAL;
		}

		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)arg, (void *)&global_info,
				 sizeof(struct ddr_perf_mon_global_info))) {
			pr_err("failed to copy data to user.\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_START:
		ret = ddr_perf_monitor_start(ddr_mon_dev);
		if (ret != 0) {
			dev_err(dev, "start monitor failed\n");
			return -EINVAL;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case IOCTL_DDR_MONITOR_STOP:
		ret = ddr_perf_monitor_stop(ddr_mon_dev);
		if (ret != 0) {
			dev_err(dev, "stop monitor failed\n");
			return -EINVAL;
		}
		break;
	default:
		dev_err(dev, "ioctl cmd 0x%x invalid\n", cmd);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief Ioctl callback function for perf monitor cdev.
 * This function will call different function based on ioctl param
 *
 * @param[in] file: The pointer of cdev's file
 * @param[in] cmd: The cmd of ioctl
 * @param[in] arg: Param passed by user
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
// coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static long ddr_perf_monitor_ioctl(struct file *file, unsigned int cmd,
				   unsigned long arg)
{
	struct ddr_perf_monitor *ddr_mon_dev;
	void __iomem *base;
	int32_t ret = 0;
	struct device *dev = NULL;
	(void)base;
	(void)dev;

	ret = check_ioctl_input(file, cmd, arg);
	if (ret)
		return -EINVAL;

	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ddr_mon_dev = file->private_data;
	base = ddr_mon_dev->base;
	dev = &ddr_mon_dev->pdev->dev;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (cmd == IOCTL_DDR_MONITOR_REG_READ ||
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	    cmd == IOCTL_DDR_MONITOR_REG_WRITE ||
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	    cmd == IOCTL_DDR_MONITOR_CUR_GET ||
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	    cmd == IOCTL_DDR_MONITOR_SAMPLE_SET) {
		ret = (int32_t)ioctl_case_part1(file, cmd, arg);
	} else {
		ret = (int32_t)ioctl_case_part2(file, cmd, arg);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct file_operations ddr_perf_mon_fops = {
	.owner = THIS_MODULE,
	.open = ddr_perf_monitor_open,
	.read = ddr_perf_monitor_read,
	.write = ddr_perf_monitor_write,
	.unlocked_ioctl = ddr_perf_monitor_ioctl,
	.release = ddr_perf_monitor_release,
};

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief read all ports' data from regs.
 *
 * @param[in] pdata: pointer to a ddr port's data
 * @param[in] ddr_mon_dev: pointer to a specific ddr perf monitor
 *
 * @data_read None
 * @data_updated pdata
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void read_ports_into_pdata(struct ddr_perf_port_data *pdata,
			   struct ddr_perf_monitor *ddr_mon_dev)
{
	u32 i = 0;
	void __iomem *addr;

	for (i = 0; i < PORT_NUM_PER_MONITOR; i++, pdata++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		addr = ddr_mon_dev->base + (i + 1U) * MPXX_BASE_OFFSET;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->master_rid_cfg = readl(addr + MASTER_RID_CFG_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->raddr_tx_num = readl(addr + RADDR_TX_NUM_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->rdata_tx_num = readl(addr + RDATA_TX_NUM_OFFSET);
		// pr_err_ratelimited("ZGH rdata_tx_num %u\n", pdata->rdata_tx_num);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->raddr_st_cyc = readl(addr + RADDR_ST_CYC_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->ra2lstrd_lanency = readl(addr + RA2LSTRD_LATENCY_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->master_wid_cfg = readl(addr + MASTER_WID_CFG_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->waddr_tx_num = readl(addr + WADDR_TX_NUM_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->wdata_tx_num = readl(addr + WDATA_TX_NUM_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		// pr_err_ratelimited("ZGH wdata_tx_num %u\n", pdata->wdata_tx_num);
		pdata->waddr_st_cyc = readl(addr + WADDR_ST_CYC_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		pdata->wa2bresp_latency = readl(addr + WA2BRESP_LATENCY_OFFSET);
	}
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief read monitor data excluding ports from regs.
 *
 * @param[in] one_record: one record of struct ddr_perf_mon_data.
 * @param[in] ddr_mon_dev: pointer to a specific ddr perf monitor.
 *
 * @data_read None
 * @data_updated pdata
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void read_ex_ports_one_record(struct ddr_perf_mon_data *one_record,
			      struct ddr_perf_monitor *ddr_mon_dev)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->enable_status =
		readl(ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->rd_cmd_tx_num =
		readl(ddr_mon_dev->base + REG_RD_CMD_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->wr_cmd_tx_num =
		readl(ddr_mon_dev->base + REG_WR_CMD_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->mwr_cmd_tx_num =
		readl(ddr_mon_dev->base + REG_MWR_CMD_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->rdwr_switch_num =
		readl(ddr_mon_dev->base + REG_RDWR_SWITCH_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->act_cmd_num = readl(ddr_mon_dev->base + REG_ACT_CMD_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->act_cmd_for_rd_tx_num =
		readl(ddr_mon_dev->base + REG_ACT_CMD_FOR_RD_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->war_hazardz_num =
		readl(ddr_mon_dev->base + REG_WAR_HAZARD_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->raw_hazard_num =
		readl(ddr_mon_dev->base + REG_RAW_HAZARD_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->waw_hazard_num =
		readl(ddr_mon_dev->base + REG_WAW_HAZARD_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->precharge_cmd_tx_num =
		readl(ddr_mon_dev->base + REG_PRECHARGE_CMD_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->precharge_cmd_for_rdwr_tx_num =
		readl(ddr_mon_dev->base + REG_PRECHARGE_CMD_FOR_RDWR_TX_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->dfi_wr_data_cycles_num =
		readl(ddr_mon_dev->base + REG_DFI_WR_DATA_CYCLES_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->dfi_rd_data_cycles_num =
		readl(ddr_mon_dev->base + REG_DFI_RD_DATA_CYCLES_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->cas_num = readl(ddr_mon_dev->base + REG_CAS_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->cas_ws_num = readl(ddr_mon_dev->base + REG_CAS_WS_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->cas_ws_off_num =
		readl(ddr_mon_dev->base + REG_CAS_WS_OFF_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->cas_wck_sus_num =
		readl(ddr_mon_dev->base + REG_CAS_WCK_SUS_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->rfm_num = readl(ddr_mon_dev->base + REG_RFM_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->ie_blk_hazard_num =
		readl(ddr_mon_dev->base + REG_IE_BLK_HAZARD_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->refresh_num = readl(ddr_mon_dev->base + REG_REFRESH_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->crit_ref_num = readl(ddr_mon_dev->base + REG_CRIT_REF_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->spec_ref_num = readl(ddr_mon_dev->base + REG_SPEC_REF_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->bg_diff_num = readl(ddr_mon_dev->base + REG_BG_DIFF_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->selfref_mode_rank0_num =
		readl(ddr_mon_dev->base + REG_SELFREF_MODE_RANK0_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->enter_selfref_rank0_num =
		readl(ddr_mon_dev->base + REG_ENTER_SELFREF_RANK0_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->selfref_mode_rank1_num =
		readl(ddr_mon_dev->base + REG_SELFREF_MODE_RANK1_NUM);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record->enter_selfref_rank1_num =
		readl(ddr_mon_dev->base + REG_ENTER_SELFREF_RANK1_NUM);
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Interrupt handle function for ddr perf monitor.
 * When interrupt occur, it will record ddr perf monitor register information
 * into buffer; when sample number bigger than user required, it will wake up
 * user read waiter to read buffer into user space.
 *
 * @param[in] irq: The virtual irq number of ddr perf monitor device
 * @param[in] data: The private data isr used
 *
 * @retval IRQ_HANDLED: irq is handled correctly
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t ddr_perf_monitor_isr(int irq, void *data)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct ddr_perf_monitor *ddr_mon_dev = (struct ddr_perf_monitor *)data;
	struct ddr_perf_mon_data *one_record;
	struct ddr_perf_port_data *pdata;
	ktime_t time;
	uint32_t index;
	uint32_t irq_status;

	for (;;){
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		irq_status = readl(ddr_mon_dev->base + REG_PERF_MONITOR_SRCPND);
		if (irq_status != 0U)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			writel(0x1, ddr_mon_dev->base + REG_PERF_MONITOR_SRCPND);
		else
			break;
	}
	spin_lock(&ddr_mon_dev->lock);

	index = ddr_mon_dev->write_index;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	one_record = (struct ddr_perf_mon_data *)(ddr_mon_dev->all_record) + index;
	pdata = one_record->pdata;

	time = ktime_sub((ktime_t)ktime_get(), ddr_mon_dev->ktime_start);
	one_record->elapsed_time = ktime_to_us((uint64_t)time);

	read_ports_into_pdata(pdata, ddr_mon_dev);
	read_ex_ports_one_record(one_record, ddr_mon_dev);
	ddr_mon_dev->write_index = (index + 1U) % MAX_SAMPLE_CNT;

	if (atomic_inc_return(&ddr_mon_dev->rec_cnt) >=
	    (int32_t)ddr_mon_dev->sample.count) {
		wake_up_interruptible(&ddr_mon_dev->wq_head);
	}

	spin_unlock(&ddr_mon_dev->lock);

	return IRQ_HANDLED;
}

/**
 * @NO{S03E05C01U}
 * @ASIL{B}
 * @brief Parse device tree node of specific perf monitor and request for
 * resource.
 *
 * @param[in] pdev: The pointer of platform device
 * @param[out] ddr_mon_dev: Store device tree information and requested
 * resource into this structure
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int _ddr_perf_mon_parse_dts(struct platform_device *pdev,
				  struct ddr_perf_monitor *ddr_mon_dev)
{
	struct device_node *np;
	struct device *dev = &pdev->dev;
	int ret;
	struct resource *mem;


	if (ddr_mon_dev == NULL) {
		return -ENODEV;
	}
	np = dev->of_node;

	mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ddr_mon_dev->base = devm_ioremap_resource(&pdev->dev, mem);
	if (IS_ERR(ddr_mon_dev->base)) {
		dev_err(dev, "Unable to ioremap register\n");
		return (int)PTR_ERR(ddr_mon_dev->base);
	}

	ret = of_property_read_u32(np, "core-index", &ddr_mon_dev->index);
	if (ret < 0) {
		dev_err(dev, "failed to parse index prop\n");
		return ret;
	}

	return 0;
}

/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] pdev: The platform device
 * @param[in/out] ddr_mon_dev: The pointer of platform device
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_mon_parse_dts(struct platform_device *pdev, struct ddr_perf_monitor *ddr_mon_dev)
{
	int ret = 0;
	struct device *dev = &pdev->dev;
	(void)dev;

	ret = _ddr_perf_mon_parse_dts(pdev, ddr_mon_dev);
	if (ret < 0) {
		dev_err(dev, "Failed to parse DTS\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	if (ddr_mon_dev->index >= (uint32_t)DDR_MONITOR_CNT) {
		dev_err(dev, "Out of bound\n");
		ret = -EINVAL;
	}
exit:
	return ret;
}


/**
 * @NO{S03E05C01I}
 * @ASIL{B}
 * @brief Probe funciton for ddr perf monitor.
 * It will malloc neccessary structure and init it based on device tree;
 * and will request irq and register char device.
 *
 * @param[in] pdev: The pointer of platform device
 *
 * @retval = 0: success
 * @retval < 0: failure
 *
 * @data_read ddr_perf_mon_class: Device class of ddr perf monitor
 * @data_updated ddr_perf_mon_class: Device class of ddr perf monitor
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int ddr_perf_monitor_probe(struct platform_device *pdev)
{
	int ret;
	struct ddr_perf_monitor *ddr_mon_dev;
	struct device *dev = &pdev->dev;
	char devname[DEV_NAME_LEN];

	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ddr_mon_dev = devm_kzalloc(dev, sizeof(*ddr_mon_dev), GFP_KERNEL);
	if (ddr_mon_dev == NULL) {
		dev_err(dev, "Out of memory\n");
		return -ENOMEM;
	}
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ddr_mon_dev->record_buffer = devm_kzalloc(ddr_mon_dev->pdev, sizeof(struct ddr_perf_mon_data) * MAX_SAMPLE_CNT, GFP_KERNEL);
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ddr_mon_dev->all_record = devm_kzalloc(ddr_mon_dev->pdev, sizeof(struct ddr_perf_mon_data) * MAX_SAMPLE_CNT, GFP_KERNEL);

	ret = ddr_perf_mon_parse_dts(pdev, ddr_mon_dev);
	if (ret < 0) {
		dev_err(dev, "Failed to parse DTS\n");
		devm_kfree(ddr_mon_dev->record_buffer);
		devm_kfree(ddr_mon_dev->all_record);
		devm_kfree(ddr_mon_dev);
		return ret;
	}

	init_waitqueue_head(&ddr_mon_dev->wq_head);
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	spin_lock_init(&ddr_mon_dev->lock);

	#ifdef __lnx__
	if (ddr_perf_mon_class == NULL) {
		ddr_perf_mon_class =
			class_create(THIS_MODULE, "ddr_perf_monitor");
		if (IS_ERR(ddr_perf_mon_class)) {
			dev_err(dev, "Unable to create class\n");
			ret = (int)PTR_ERR(ddr_perf_mon_class);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto error;
		}
	}

	ret = alloc_chrdev_region(&ddr_mon_dev->devt, 0, 1, "ddr_perf_monitor");
	if (ret < 0) {
		dev_err(dev, "Unable to allocate char dev region\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_alloc_chr;
	}
	#endif // __lnx__
	(void)snprintf(devname, DEV_NAME_LEN, "ddrmonitor%d", ddr_mon_dev->index);
	ddr_perf_monitor_stop(ddr_mon_dev);
	ddr_mon_dev->cdev.io_size = 4*1024*1024;

	/* Fill in the data structures */
	ret = qnx_drv_register_ops(&ddr_mon_dev->cdev, devname, 0, &ddr_perf_mon_fops);
	if (ret) {
		pr_err("Failed Register char device %s", devname);
		return -1;
	}
	#ifdef __lnx__
	cdev_init(&ddr_mon_dev->cdev, &ddr_perf_mon_fops);
	ddr_mon_dev->cdev.owner = THIS_MODULE;

	ret = cdev_add(&ddr_mon_dev->cdev, ddr_mon_dev->devt, 1);
	if (ret < 0) {
		dev_err(dev, "Can not add cdev\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_alloc;
	}
	snprintf(devname, DEV_NAME_LEN, "ddrmonitor%d", ddr_mon_dev->index);
	ddr_mon_dev->char_dev = device_create(ddr_perf_mon_class, NULL,
					      ddr_mon_dev->devt, NULL, devname);
	if (IS_ERR(ddr_mon_dev->char_dev)) {
		dev_err(dev, "Failed to create device\n");
		ret = (int)PTR_ERR(ddr_mon_dev->char_dev);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_add;
	}
	#endif

	ddr_mon_dev->pdev = pdev;
	platform_set_drvdata(pdev, ddr_mon_dev);

	ddr_mon_dev->irq = platform_get_irq(pdev, 0);
	ret = devm_request_irq(dev, (uint32_t)ddr_mon_dev->irq, ddr_perf_monitor_isr,
			       IRQF_TRIGGER_HIGH, dev_name(dev), ddr_mon_dev);
	if (ret < 0) {
		dev_err(dev, "Could not request IRQ\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}
	dev_info(dev, "DDR Perf Monitor probed successfully.\n");
	ret = 0;
	mutex_init(&ddr_mon_dev->mutex);
	mutex_lock(&ddr_mon_dev->mutex);
	ddr_mon_dev->opened_cnt = 0;
	mutex_unlock(&ddr_mon_dev->mutex);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto exit;

#ifdef __lnx__
err_add:
	cdev_del(&ddr_mon_dev->cdev);
err_alloc:
	unregister_chrdev_region(ddr_mon_dev->devt, 1);
err_alloc_chr:
	class_destroy(ddr_perf_mon_class);
#endif
error:
	return -1;
exit:
	return ret;
}

#ifdef DDR_MONITOR_USE_REMOVE
/**
 * @NO{S03E05C01}
 * @ASIL{B}
 * @brief Remove callback function for ddr perf monitor;
 * Mainly focus on unregister char device; if there is no more device
 * in device class, it will destroy class.
 *
 * @param[in] pdev: The pointer of platform device
 *
 * @retval = 0: success
 *
 * @data_read ddr_perf_mon_class: Device class of ddr perf monitor
 * @data_updated ddr_perf_mon_class: Device class of ddr perf monitor
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ddr_perf_monitor_remove(struct platform_device *pdev)
{
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct ddr_perf_monitor *ddr_mon_dev = platform_get_drvdata(pdev);
	// struct class_dev_iter iter;

	if (ddr_mon_dev == NULL)
		return 0;
	if (ddr_perf_mon_class == NULL)
		return 0;
	#ifdef _lnx__
	if (ddr_perf_mon_class->p == NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN(1, "%s called for class '%s' before it was initialized",
		     __func__, ddr_perf_mon_class->name);
		return 0;
	}
	#endif
	/* disable ddr_perf_monitor */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x0, ddr_mon_dev->base + REG_PERF_MONITOR_ENABLE);
	/* set int mask */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x1, ddr_mon_dev->base + REG_PERF_MONITOR_SETMASK);
	/* clear isr */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x1, ddr_mon_dev->base + REG_PERF_MONITOR_SRCPND);

	#ifdef _lnx__
	device_del(ddr_mon_dev->char_dev);
	cdev_del(&ddr_mon_dev->cdev);
	unregister_chrdev_region(ddr_mon_dev->devt, 1);

	class_dev_iter_init(&iter, ddr_perf_mon_class, NULL, NULL);
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
	while (class_dev_iter_next(&iter)) {
		class_dev_iter_exit(&iter);
		return 0;
	}
	class_dev_iter_exit(&iter);
	class_destroy(ddr_perf_mon_class);
	#endif
	ddr_perf_mon_class = NULL;
	pr_info("DDR Perf Monitor removed successfully\n");

	return 0;
}
#endif

#ifdef _lnx__

static const struct of_device_id ddr_perf_monitor_match[] = {
	{ .compatible = "hobot,j6-ddrmonitor" },
	{}
};
MODULE_DEVICE_TABLE(of, ddr_perf_monitor_match);

static struct platform_driver
	ddr_perf_monitor_driver = {
		.probe = ddr_perf_monitor_probe,
		.remove = ddr_perf_monitor_remove,
		.driver = {
			.name = "ddr_perf_monitor",
			.of_match_table = ddr_perf_monitor_match,
		}
	};
module_platform_driver(ddr_perf_monitor_driver);
#endif /* _lnx__ */

#ifdef __QNX__

int32_t main(int32_t argc, char **argv)
{
	struct platform_device *pdev = NULL;
	pdev = qnx_drv_register_device(NULL, "hobot,j6-ddrmonitor", ddr_perf_monitor_probe);

	if (pdev != NULL) {
		pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		pr_err("Can not find ddr_mon device\n");
        return -1;
	}

	while (1) {
		osal_msleep(1000);
	}
}
#endif

#ifdef _lnx__
MODULE_AUTHOR("zhipeng.shi, guohao01.zhang");
MODULE_DESCRIPTION("Horizon J6 DDR Perf Monitor Driver");
MODULE_LICENSE("GPL v2");
#endif /* _lnx__ */

