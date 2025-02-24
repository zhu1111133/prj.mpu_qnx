/*************************************************************************
 *
 * Copyright(C) 2023-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/
#define pr_fmt(fmt) KBUILD_MODNAME ":%s: " fmt, __func__

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/sched.h>
#include <linux/cdev.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/uaccess.h>
#include <linux/arm-smccc.h>
#include <linux/arm_sdei.h>
#include <linux/delay.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/smp.h>
#include <linux/errno.h>
#include <linux/cpu.h>
#include <linux/sched/debug.h>
#include <linux/cpumask.h>
#include <linux/kprobes.h>
#include <linux/nmi.h>
#include <linux/irq.h>
#include <linux/kthread.h>
#include <linux/tee_drv.h>
#include <linux/uuid.h>

#include "hobot_sdei_backtrace.h"

struct proc_dir_entry *sdei_backtrace_test_proc = NULL;
struct proc_dir_entry *sdei_backtrace_api_test_proc = NULL;

struct cpu_info_ctx {
	struct completion complete;
	uint64_t mpidr;
	int cpu;
};

#define PTA_CMD_DELAY 0x0

const uuid_t pta_uuid =
		UUID_INIT(0x159eefb9, 0x4b4d, 0x43cf,
			  0xa2, 0x72, 0x9a, 0x11, 0xa8, 0x46, 0x8c, 0x81);

#define MAX_TEE_PARAM_NUM 4

static int optee_ctx_match(struct tee_ioctl_version_data *ver, const void *data)
{
	if (ver->impl_id == TEE_IMPL_ID_OPTEE)
		return 1;
	else
		return 0;
}

static void invoke_optee_delay(struct work_struct *work)
{
	int ret = 0, err = 0;
	struct tee_context *ctx;
	struct tee_ioctl_open_session_arg sess_arg;
	struct tee_ioctl_invoke_arg inv_arg;
	struct tee_param param[MAX_TEE_PARAM_NUM];

	memset(&sess_arg, 0, sizeof(sess_arg));
	memset(&inv_arg, 0, sizeof(inv_arg));
	memset(param, 0, sizeof(param));

	pr_info("%s: invoked on cpu %d\n", __func__, raw_smp_processor_id());
	/* Open context with TEE driver */
	ctx = tee_client_open_context(NULL, optee_ctx_match, NULL,
						   NULL);
	if (IS_ERR(ctx)) {
		pr_err("tee_client_open_context failed\n");
	}

	/* Open session with Trusted App */
	export_uuid(sess_arg.uuid, &pta_uuid);
	sess_arg.clnt_login = TEE_IOCTL_LOGIN_PUBLIC;
	sess_arg.num_params = 0;

	ret = tee_client_open_session(ctx, &sess_arg, NULL);
	if ((ret < 0) || (sess_arg.ret != 0)) {
		pr_err("tee_client_open_session failed, err: %x\n", sess_arg.ret);
		err = -EINVAL;
		goto err;
	}

	inv_arg.func = PTA_CMD_DELAY;
	inv_arg.session = sess_arg.session;
	inv_arg.num_params = MAX_TEE_PARAM_NUM;

	param[0].attr = TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[0].u.value.a = 20000;

	ret = tee_client_invoke_func(ctx, &inv_arg, param);

	if ((ret < 0) || (inv_arg.ret != 0)) {
		pr_err( "optee_delay invoke err: %x\n", inv_arg.ret);
	}

	tee_client_close_session(ctx, sess_arg.session);
err:
	tee_client_close_context(ctx);

}

static int sdei_backtrace_test_proc_show(struct seq_file *m, void *v)
{
	int ret = 0;
	struct work_struct delay_work;
	int cur_cpu = raw_smp_processor_id();
	uint32_t core_count = num_online_cpus();
	int delay_cpu = (cur_cpu + 1) % core_count;

	pr_info("Total %u cpus, cur cpu %d, try delay cpu %d\n", core_count, cur_cpu, delay_cpu);
	/* make optee delay, to simulate a exception */
	INIT_WORK(&delay_work, invoke_optee_delay);
	ret = queue_work_on(delay_cpu, system_wq, &delay_work);

	/* Waitting for optee delay above */
	msleep(2000);

	ret = hb_sdei_backtrace_trigger();
	if (ret) {
		pr_err("sdei backtrace test failed, ret %d\n", ret);
	}

	return ret;
}

static int sdei_backtrace_api_test_proc_show(struct seq_file *m, void *v)
{
	int ret = 0;

	ret = hb_sdei_backtrace_trigger();
	if (ret) {
		pr_err("sdei backtrace api test failed, ret %d\n", ret);
	}

	return ret;
}

static int __init sdei_backtrace_test_drv_init(void)
{

	sdei_backtrace_test_proc = proc_create_single("sdei-backtrace-test", 0, NULL, sdei_backtrace_test_proc_show);
	sdei_backtrace_api_test_proc = proc_create_single("sdei-backtrace-api-test", 0, NULL, sdei_backtrace_api_test_proc_show);
	return 0;
}

static void __exit sdei_backtrace_test_drv_exit(void)
{
	proc_remove(sdei_backtrace_test_proc);
	proc_remove(sdei_backtrace_api_test_proc);
}

module_init(sdei_backtrace_test_drv_init);
module_exit(sdei_backtrace_test_drv_exit);
MODULE_AUTHOR("LiangHong01.Liu@horizon.cc");
MODULE_DESCRIPTION("Hobot Sdei Backtrace Test Driver");
MODULE_LICENSE("GPL");

