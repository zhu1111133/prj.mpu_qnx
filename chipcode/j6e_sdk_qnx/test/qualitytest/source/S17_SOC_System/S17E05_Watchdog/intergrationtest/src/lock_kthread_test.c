/**
 * lock test of HOBOT J5
 *
 * Copyright (C) 2020, Hobot.
 *
 * This software file (the "File") is distributed by Hobot International
 * Ltd. under the terms of the GNU General Public License Version 2, June 1991
 * (the "License").  You may use, redistribute and/or modify this File in
 * accordance with the terms and conditions of the License, a copy of which
 * is available on the worldwide web at
 * http://www.gnu.org/licenses/old-licenses/gpl-2.0.txt.
 *
 * THE FILE IS DISTRIBUTED AS-IS, WITHOUT WARRANTY OF ANY KIND, AND THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE
 * ARE EXPRESSLY DISCLAIMED.  The License provides additional details about
 * this warranty disclaimer.
 **/
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/random.h>
#include <uapi/linux/sched/types.h>

static long timer_expire = 100; //ms
module_param(timer_expire, long, 0);
MODULE_PARM_DESC(timer_expire, "kthread hang time (default= 100 ms)");

static long loop = 100;
module_param(loop, long, 0);
MODULE_PARM_DESC(loop, "kthread loop time (default= 100 times)");

static int cpu_id = 0;
module_param(cpu_id, int, 0);
MODULE_PARM_DESC(cpu_id, "CPU core on which to bind the thread (default= 0)");

struct task_struct *kthread;

static int kthread_fn(void *data)
{
	struct sched_param param = {.sched_priority = MAX_RT_PRIO-50};
	(void)sched_setscheduler(current, SCHED_FIFO, &param);
	while(!kthread_should_stop()) {
		while(loop) {
			mdelay(timer_expire);
			pr_info("kthread hang test. %ld\n", --loop);
		}
	}
	return 0;
}

static int lock_kthread_test_init(void)
{
	struct task_struct *kthread;
	pr_info("kthread hang test.\n");

	kthread = kthread_create(kthread_fn, NULL, "hang-test");
	if (IS_ERR(kthread)) {
		pr_err("could not start hang-test thread\n");
		return -ENOMEM;
	}
    if (cpu_id >= 0 && cpu_id < nr_cpu_ids) {
        kthread_bind(kthread, cpu_id);
    } else {
        pr_warn("CPU id %d is out of allowed range. Using default CPU id.\n", cpu_id);
    }
	wake_up_process(kthread);

	return 0;
}

static void lock_kthread_test_exit(void)
{
	return;
}

module_init(lock_kthread_test_init);
module_exit(lock_kthread_test_exit);

MODULE_DESCRIPTION("Hobot J5 kthread hang test");
MODULE_AUTHOR("Horizon Inc.");
MODULE_LICENSE("GPL v2");
