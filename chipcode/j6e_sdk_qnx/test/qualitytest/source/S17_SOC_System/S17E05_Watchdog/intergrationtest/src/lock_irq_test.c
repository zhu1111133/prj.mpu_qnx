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
#include <linux/delay.h>
#include <linux/random.h>
static long timer_expire = 100; //ms
module_param(timer_expire, long, 0);
MODULE_PARM_DESC(timer_expire, "irq hang time (default= 100 ms)");

static long loop = 100;
module_param(loop, long, 0);
MODULE_PARM_DESC(loop, "irq loop time (default= 100 times)");

static int lock_irq_test_init(void)
{
	pr_info("irq hang test.\n");
	while(loop--) {
		local_irq_disable();
		mdelay(timer_expire);
		local_irq_enable();
		msleep(get_random_u32()%timer_expire + 1);
		pr_info("irq hang test %ld.\n", loop);
	}

	return 0;
}

static void lock_irq_test_exit(void)
{
	return;
}

module_init(lock_irq_test_init);
module_exit(lock_irq_test_exit);

MODULE_DESCRIPTION("Hobot J5 lock irq test");
MODULE_AUTHOR("Horizon Inc.");
MODULE_LICENSE("GPL v2");
