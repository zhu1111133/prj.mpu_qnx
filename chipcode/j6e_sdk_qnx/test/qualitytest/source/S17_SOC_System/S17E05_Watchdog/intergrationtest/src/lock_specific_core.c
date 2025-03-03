#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/spinlock.h>

static raw_spinlock_t test_lock;
static long timer_expire = 0; //ms
module_param(timer_expire, long, 0);
MODULE_PARM_DESC(timer_expire, "lock core hang time (default= infinity)");

static int cpu_id = 0;
module_param(cpu_id, int, 0644);
MODULE_PARM_DESC(cpu_id, "The ID of the CPU on which to run the kthread");

static int lock_specific_core_func(void *data) {
	unsigned long flags;

    while (!kthread_should_stop()) {
		unsigned int cpu = raw_smp_processor_id();
		pr_info("kthread_module: Running on CPU %u\n", cpu);
        raw_spin_lock_irqsave(&test_lock, flags);
		if (timer_expire) {
			mdelay(timer_expire);
			raw_spin_unlock_irqrestore(&test_lock, flags);
			pr_info("Spinlock unlocked\n");
		}
    }

    pr_info("kthread_module: Thread stopping\n");
    return 0;
}

static struct task_struct *thread = NULL;

static int __init lock_specific_core_init(void) {
    pr_info("kthread_module: Initializing on CPU %d\n", cpu_id);
	raw_spin_lock_init(&test_lock);

    if (cpu_id < 0 || cpu_id >= nr_cpu_ids) {
        pr_alert("kthread_module: Invalid CPU ID %d\n", cpu_id);
        return -EINVAL;
    }

    thread = kthread_create(lock_specific_core_func, (void *)(unsigned long)cpu_id, "kthread_on_cpu_%d", cpu_id);
    if (IS_ERR(thread)) {
        pr_alert("kthread_module: Failed to create kthread\n");
        return PTR_ERR(thread);
    }

    kthread_bind(thread, cpu_id);
    wake_up_process(thread);

    pr_info("kthread_module: kthread started on CPU %d\n", cpu_id);
    return 0;
}

// 清理模块
static void __exit lock_specific_core_exit(void) {
    if (thread) {
        kthread_stop(thread);
    }
}


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Huayi.Zhao@horizon.cc");
MODULE_DESCRIPTION("Lock specific core test module");
// 注册模块初始化和清理函数
module_init(lock_specific_core_init);
module_exit(lock_specific_core_exit)
