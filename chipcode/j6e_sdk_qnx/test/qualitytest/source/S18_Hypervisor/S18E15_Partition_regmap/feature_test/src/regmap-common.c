/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *                  normal regmap driver
 *************************************************************************/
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
#include <uapi/linux/sched/types.h>
#include "regmap-common.h"


#define PER_TEST_REGION_LEN 5

int32_t
do_test_for_regmap_update_bits(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	uint32_t value;
	int32_t ret;
	uint32_t tmp_save;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	struct regmap *map = NULL;
	uint32_t i;
	uint32_t test_addr;

	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		dev_warn(&pdev->dev, "map idx %u exceed max %u\n", test_info->map_idx, regmap_ipc_test_dev->map_count);
		return -1;
	}

	map = regmap_ipc_test_dev->map_arry[test_info->map_idx];
	if (map == NULL) {
		dev_warn(&pdev->dev, "get map failed\n");
		return -1;
	}

	for (i = 0; i < test_info->len / 4; i++) {
		test_addr = test_info->addr + i * 4;

		ret = regmap_read(map, test_addr, &value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read map %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}
		/* mask is 0, so expect not change the value*/
		ret = regmap_write_bits(map, test_addr, test_info->mask, ~value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap update map %u 0x%x failed, ret %d\n",
				 test_info->map_idx, test_addr, ret);
			return ret;
		}

		ret = regmap_read(map, test_addr, &tmp_save);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read map %u from 0x%x failed, ret %d\n",
				 test_info->map_idx, test_addr, ret);
			return ret;
		}

		if ((value & test_info->mask) != ((~tmp_save) & test_info->mask)) {
			dev_warn(&pdev->dev, "value expect to be 0x%x, but is 0x%x\n", value, tmp_save);
			return -1;
		}
	}

	dev_info(&pdev->dev, "test map %u addr 0x%x read-update-bits success\n",
				test_info->map_idx, test_info->addr);

	return 0;
}

int32_t
test_bulk_read_regmap_register(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	int32_t ret;
	int32_t i;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	struct regmap *map = NULL;
	int values[5];

	map = regmap_ipc_test_dev->map_arry[test_info->map_idx];
	if (map == NULL) {
		dev_warn(&pdev->dev, "get map failed\n");
		return -1;
	}

	ret = regmap_bulk_read(map, test_info->addr, &values,test_info->len);
	if (ret) {
		dev_warn(&pdev->dev, "regmap read from 0x%x failed, ret %d\n", test_info->addr, ret);
		return ret;
	}
	for ( i = 0; i < test_info->len; ++i) {
        dev_warn(&pdev->dev,"values[%d] = %d\n", i, values[i]);
    }

	ret = regmap_bulk_write(map, test_info->addr, values,test_info->len);
	if (ret) {
		dev_warn(&pdev->dev, "regmap write from 0x%x failed, ret %d\n", test_info->addr, ret);
		return ret;
	}
	else {
		dev_info(&pdev->dev, "test map %u addr 0x%x read-write-bulk success\n",
				test_info->map_idx, test_info->addr);
	}

	return 0;
}
int32_t
do_test_for_regmap_read_write(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	uint32_t value;
	int32_t ret;
	uint32_t tmp_save;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	struct regmap *map = NULL;
	uint32_t i;
	uint32_t test_addr;

	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		dev_warn(&pdev->dev, "map idx %u exceed max %u\n", test_info->map_idx, regmap_ipc_test_dev->map_count);
		return -1;
	}

	map = regmap_ipc_test_dev->map_arry[test_info->map_idx];
	if (map == NULL) {
		dev_warn(&pdev->dev, "get map failed\n");
		return -1;
	}

	for (i = 0; i < test_info->len / 4; i++) {
		test_addr = test_info->addr + i * 4;

		if (map == NULL) {
			dev_warn(&pdev->dev, "get map failed\n");
			return -1;
		}

		ret = regmap_read(map, test_addr, &value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}
		dev_warn(&pdev->dev, "-----value is 0x%x------", value);
		ret = regmap_write(map, test_addr, ~value);
		if (ret) {
			dev_warn(&pdev->dev, "regmap write map %u value 0x%x to address 0x%x failed, ret %d\n",
				test_info->map_idx, ~value, test_addr, ret);
			return ret;
		}
		dev_warn(&pdev->dev, "-----write value is 0x%x------", ~value);
		ret = regmap_read(map, test_addr, &tmp_save);
		if (ret) {
			dev_warn(&pdev->dev, "regmap read %u from 0x%x failed, ret %d\n",
				test_info->map_idx, test_addr, ret);
			return ret;
		}
		if (tmp_save != ~value){
			dev_warn(&pdev->dev, "regmap read %u from 0x%x failed, expect %d,but value is %d\n",
				test_info->map_idx, test_addr, ~value,tmp_save);
			return -1;
		}

	}

	dev_info(&pdev->dev, "test map %u addr 0x%x read-write success\n",
				test_info->map_idx, test_info->addr);

	return 0;
}


int32_t
do_test_for_regmap_one_iterm(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 uint32_t idx)
{
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	hobot_regmap_ipc_test_single_info_t* test_info;
	int32_t ret;

	if (idx >= regmap_ipc_test_dev->info_count) {
		dev_err(&pdev->dev, "idx %u exceed max count %u\n", idx, regmap_ipc_test_dev->info_count);
		return -1;
	}

	test_info = &regmap_ipc_test_dev->test_info_array[idx];

	if (test_info->test_mode == 0) {
		ret = do_test_for_regmap_read_write(regmap_ipc_test_dev, test_info);
	} else {
		ret = do_test_for_regmap_update_bits(regmap_ipc_test_dev, test_info);
	}
	if (ret) {
		dev_warn(&pdev->dev, "do test for idx %u failed, ret is %d\n",
			idx, ret);
	}
	return ret;
}

int32_t
do_test_for_regmap_specific_iterm(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				 hobot_regmap_ipc_test_single_info_t* test_info)
{
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t ret;

	if (test_info->test_mode == 0) {
		ret = do_test_for_regmap_read_write(regmap_ipc_test_dev, test_info);
	} else {
		ret = do_test_for_regmap_update_bits(regmap_ipc_test_dev, test_info);
	}
	if (ret) {
		dev_warn(&pdev->dev, "do test failed, ret is %d\n", ret);
	}
	return ret;
}

void hobot_regmap_deinit_threads(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev);


int32_t hobot_regmap_test_thread_func(void* data)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = (struct hobot_regmap_ipc_test_dev *)data;
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t i;
	int32_t ret;
	uint32_t cnt = 0;
	uint32_t rand_num;
	struct sched_param sp = { .sched_priority = MAX_RT_PRIO / 2 };
	struct sched_attr attr = {
		.sched_policy = SCHED_NORMAL,
	};

	for (i = 0; i < regmap_ipc_test_dev->total_thread; i++) {
		if (regmap_ipc_test_dev->thread_data_array[i].task == current)
			break;
	}

	if (i == regmap_ipc_test_dev->total_thread) {
		dev_warn(&pdev->dev, "cannot find thread\n");
		return -1;
	}

	while (!kthread_should_stop()) {
		cnt++;
		if (cnt >= 10) {
			get_random_bytes(&rand_num, sizeof(rand_num));

			rand_num = rand_num % 160;

			if (rand_num >= MAX_RT_PRIO) {
				attr.sched_nice = (rand_num % NICE_WIDTH) + MIN_NICE;
				WARN_ON_ONCE(sched_setattr_nocheck(current, &attr) != 0);
			} else {
				sp.sched_priority = rand_num;
				if (sp.sched_priority == 0)
					sp.sched_priority = 1;
				ret = sched_setscheduler(current, SCHED_FIFO, &sp);
				if (ret != 0) {
					dev_info(&pdev->dev, "-------------- set schedule failed, ret is %d-----------\n", ret);
					dev_info(&pdev->dev, "-------------- set schedule failed, prio is %d-----------\n", sp.sched_priority);
				}
			}
			cnt = 0;
		}

		ret = do_test_for_regmap_one_iterm(regmap_ipc_test_dev, i);
		if (ret) {
			dev_warn(&pdev->dev, "thread %u test failed, ret is %d\n",
				 regmap_ipc_test_dev->thread_data_array[i].idx, ret);
			panic("test failed\n");
			hobot_regmap_deinit_threads(regmap_ipc_test_dev);
			return -1;
		}
		dev_info(&pdev->dev, "test idx %u success\n", i);
		msleep(100);
	}

	return 0;
}

void hobot_regmap_deinit_threads(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev)
{
	int32_t i;
	hobot_regmap_ipc_test_per_thread_data* thread_data;

	if (regmap_ipc_test_dev->thread_data_array == NULL) {
		return ;
	}

	for (i = 0; i < regmap_ipc_test_dev->total_thread; i++) {
		thread_data = &regmap_ipc_test_dev->thread_data_array[i];
		if (thread_data->task != NULL) {
			kthread_stop(thread_data->task);
		}
	}

	return;
}

int32_t hobot_regmap_init_threads(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev)
{
	int32_t i;
	struct platform_device *pdev;
	hobot_regmap_ipc_test_per_thread_data* thread_data;
	uint32_t count;

	pdev = regmap_ipc_test_dev->pdev;

	count = of_property_count_u32_elems(pdev->dev.of_node, "test_region");
	if ((count <= 0)
	    || (count % PER_TEST_REGION_LEN != 0)) {
		dev_warn(&pdev->dev, "get count failed, count is %d\n",
			count);
		return -1;
	}

	regmap_ipc_test_dev->total_thread = count / PER_TEST_REGION_LEN;

	regmap_ipc_test_dev->thread_data_array =
			devm_kcalloc(&pdev->dev, regmap_ipc_test_dev->total_thread,
				     sizeof(hobot_regmap_ipc_test_per_thread_data),
				     GFP_KERNEL);
	if (regmap_ipc_test_dev->thread_data_array == NULL) {
		dev_err(&pdev->dev, "failed alloc thread data array buffer\n");
		return -1;
	}

	for (i = 0; i < regmap_ipc_test_dev->total_thread; i++) {
		thread_data = &regmap_ipc_test_dev->thread_data_array[i];
		thread_data->task = kthread_create(hobot_regmap_test_thread_func, regmap_ipc_test_dev, "regmap_ipc_test_%u", i);
		if (thread_data->task == NULL) {
			dev_err(&pdev->dev, "failed create thread %u\n", i);
			goto failed;
		}

		thread_data->idx = i;
		wake_up_process(thread_data->task);
	}

	return 0;

failed:
	hobot_regmap_deinit_threads(regmap_ipc_test_dev);
	return -1;

}

uint32_t hobot_regmap_ipc_test_info_sanity_check(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev,
				hobot_regmap_ipc_test_single_info_t* test_info)
{
	if (test_info->test_mode >= 2) {
		pr_err("test mode %u not valid\n", test_info->test_mode);
		return -1;
	}

	if (test_info->map_idx >= regmap_ipc_test_dev->map_count) {
		pr_err("map idx %u not valid\n", test_info->map_idx);
		return -1;
	}

	if (!IS_ALIGNED(test_info->addr, 4)) {
		pr_err("addr %u not valid\n", test_info->addr);
		return -1;
	}

	if (!IS_ALIGNED(test_info->len, 4)) {
		pr_err("len %u not valid\n", test_info->len);
		return -1;
	}

	return 0;
}


#ifdef CONFIG_PROC_FS
struct proc_dir_entry *root_irq_dir = NULL;

/**
 * fault_injection_proc_write - handle of proc write
 * @file: the pointer of proc file
 * @buffer: buffer of write data
 * @count: the length of write data
 * @pos: the write position of proc file
 */
ssize_t fault_injection_proc_write(struct file *file,
		const char __user *buffer, size_t count, loff_t *pos)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = (struct hobot_regmap_ipc_test_dev *)
		(((struct seq_file *)file->private_data)->private);
	struct platform_device *pdev = regmap_ipc_test_dev->pdev;
	int32_t i, j;
	enum action_type action_id = 0;
	u64 args[16] = {0};
	char buf[128] = {0};
	hobot_regmap_ipc_test_single_info_t test_info;

	if (copy_from_user((void *)buf, (const void *)buffer, count) != 0u) {
		return -EFAULT;
	}

	i = j = 0;
	while ((i < 128) && (buf[i] != (char)0)) {
		args[j] = simple_strtol(buf + i, NULL, 16);
		j++;
		if (j >= 16) {
			break;
		}
		while ((i < 128) && (i < (int32_t)count) && (buf[i] != ' ')) {
			i++;
		}
		i++;
	}
	action_id = args[0];
	switch (action_id) {
	case REGMAP_SIGNLE:
		do_test_for_regmap_one_iterm(regmap_ipc_test_dev, args[1]);
		break;
	case REGMAP_INIT_THREAD:
		hobot_regmap_init_threads(regmap_ipc_test_dev);
		break;
	case REGMAP_DEINIT_THREAD:
		hobot_regmap_deinit_threads(regmap_ipc_test_dev);
		break;
	case REGMAP_READ_BULK:
		test_info = regmap_ipc_test_dev->test_info_array[0];
		test_bulk_read_regmap_register(regmap_ipc_test_dev,&test_info);
		break;
	case REGMAP_SINGLE_CHECK:
		test_info.addr = args[1];
		test_info.len = args[2];
		test_info.map_idx = args[3];
		test_info.test_mode = args[4];
		test_info.mask = args[5];
		if (hobot_regmap_ipc_test_info_sanity_check(regmap_ipc_test_dev, &test_info)) {
			dev_err(&pdev->dev, "args not ok\\n");
			return count;
		}
		do_test_for_regmap_specific_iterm(regmap_ipc_test_dev, &test_info);
		break;
	default:
		break;
	}

	return count;
}

/**
 * gic_fault_injection_proc_show - handle of proc read
 * @m: the pointer of struct seq_file
 * @v: not used yet
 */
int32_t gic_fault_injection_proc_show(struct seq_file *m, void *v)
{
	seq_puts(m, "Fault-Injections:\n");
	seq_puts(m, "\t0 EventIdCheckErr\n");
	seq_puts(m, "\t1 EventIdRBackErr\n");
	seq_puts(m, "\t2 EventIdIntervalRBackErr\n");
	seq_puts(m, "\t3 EventIdGicPendCheckErr\n");
	return 0;
}


/**
 * gic_fault_injection_proc_open - handle of proc open
 * @m: the pointer of proc inode
 * @file: the pointer of proc file
 */
int32_t gic_fault_injection_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, gic_fault_injection_proc_show, pde_data(inode));
}


const struct proc_ops gic_fault_inject_proc_fops = {
	.proc_open		= gic_fault_injection_proc_open,
	.proc_read		= seq_read,
	.proc_lseek		= seq_lseek,
	.proc_release		= single_release,
	.proc_write		= fault_injection_proc_write,
};


#define GIC_FAULT_INJECTION_MODE 444
int32_t gic_register_procfs(hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev)
{
	struct proc_dir_entry *entry;
	char name[32];
	const char *idx;
	struct platform_device *pdev;
	int32_t ret;

	pdev = regmap_ipc_test_dev->pdev;

	ret = of_property_read_string(pdev->dev.of_node, "idx", &idx);
	if (ret) {
		dev_err(&pdev->dev, "read idx failed\n");
		return -1;
	}

	snprintf(name, 32, "test_%s", idx);

	entry = proc_create_data(name, GIC_FAULT_INJECTION_MODE, root_irq_dir,
			 &gic_fault_inject_proc_fops, (void *)regmap_ipc_test_dev);
	if (entry == NULL) {
		return -ENOMEM;
	}
	return 0;
}
#endif
MODULE_DESCRIPTION("Driver for hobot Partition Regmap Test");
MODULE_AUTHOR("Lei zhang<lei10.zhang@horizon.cc>");
MODULE_LICENSE("GPL");
