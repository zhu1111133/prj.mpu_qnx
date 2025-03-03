/*************************************************************************
 *
 * Copyright(C) 2023-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/
/**
 * lock test of HOBOT J6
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
#include <linux/arm-smccc.h>

#define HB_SIP_WDG_CONTROL 0x8200000c
#define HB_SIP_WDG_ENTRY_DEBUG  0x01

static long timer_expire = 0; //ms
module_param(timer_expire, long, 0);
MODULE_PARM_DESC(timer_expire, "bl31 hang time (default= infinity)");

static void optee_smccc_smc(unsigned long a0, unsigned long a1,
				unsigned long a2, unsigned long a3,
                unsigned long a4, unsigned long a5,
                unsigned long a6, unsigned long a7,
                struct arm_smccc_res *res)
{
    arm_smccc_smc(a0, a1, a2, a3, a4, a5, a6, a7, res);
}

static int bl31_entry_test_init(void)
{
	struct arm_smccc_res res;

	pr_info("bl31 entry test !\n");
	mdelay(10);

	optee_smccc_smc(HB_SIP_WDG_CONTROL, HB_SIP_WDG_ENTRY_DEBUG, timer_expire, 0, 0, 0, 0, 0, &res);

	pr_info("bl31 entry test end !\n");
	return 0;
}

static void bl31_entry_test_exit(void)
{
	return;
}

module_init(bl31_entry_test_init);
module_exit(bl31_entry_test_exit);

MODULE_DESCRIPTION("Hobot J6 lock irq test");
MODULE_AUTHOR("Horizon Inc.");
MODULE_LICENSE("GPL v2");
