/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *
 *************************************************************************/
#ifndef __REGMAP_COMMON_H__
#define __REGMAP_COMMON_H__

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kthread.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/spinlock.h>
#include <linux/platform_device.h>
#include <linux/ktime.h>

extern struct proc_dir_entry *root_irq_dir;

enum action_type {
	REGMAP_SIGNLE = 0,
	REGMAP_INIT_THREAD = 1,
    REGMAP_DEINIT_THREAD = 2,
	REGMAP_SINGLE_CHECK = 3,
    REGMAP_READ_BULK = 4,
	REGMAP_END
};

typedef struct hobot_regmap_ipc_test_per_thread_data {
	uint32_t idx;
	struct task_struct* task;
} hobot_regmap_ipc_test_per_thread_data;

typedef struct hobot_regmap_ipc_test_single_info {
	uint32_t addr;
	uint32_t len;
	uint32_t map_idx;
	uint32_t test_mode;
	uint32_t mask;
} hobot_regmap_ipc_test_single_info_t;

typedef struct hobot_regmap_ipc_test_dev {
	struct regmap **map_arry;
	int32_t map_count;
	struct platform_device *pdev;
	hobot_regmap_ipc_test_single_info_t* test_info_array;
	int32_t info_count;
	uint32_t total_thread;
	hobot_regmap_ipc_test_per_thread_data* thread_data_array;
} hobot_regmap_ipc_test_dev_t;

int32_t
do_test_for_regmap_update_bits(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info);
int32_t
test_bulk_read_regmap_register(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info);
int32_t
do_test_for_regmap_read_write(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info);
int32_t
do_test_for_regmap_one_iterm(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 uint32_t idx);
int32_t
do_test_for_regmap_specific_iterm(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info);

void hobot_regmap_deinit_threads(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev);

int32_t hobot_regmap_test_thread_func(void* data);
int32_t hobot_regmap_init_threads(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev);

uint32_t hobot_regmap_ipc_test_info_sanity_check(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				hobot_regmap_ipc_test_single_info_t* test_info);
ssize_t fault_injection_proc_write(struct file *file,
		const char __user *buffer, size_t count, loff_t *pos);
int32_t gic_fault_injection_proc_show(struct seq_file *m, void *v);
int32_t gic_fault_injection_proc_open(struct inode *inode, struct file *file);
int32_t gic_register_procfs(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev);
#endif /*__REGMAP_COMMON_H__*/
