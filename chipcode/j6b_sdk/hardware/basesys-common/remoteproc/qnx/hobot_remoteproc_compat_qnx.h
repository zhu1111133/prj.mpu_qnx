/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_remoteproc_compat.h
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */
#ifndef HOBOT_REMOTEPROC_COMPAT_H
#define HOBOT_REMOTEPROC_COMPAT_H

#include <osal.h>
#include <sys/poll.h>
#include <pm_runtime.h>
#include <hb_hwspinlock.h>
#include <ratelimit.h>

// common
#if !defined __read_mostly
#define __read_mostly
#endif

static inline int ___ratelimit(struct ratelimit_state *rs, const char *func)
{
	return __ratelimit(rs, func);
}

#undef __ratelimit
#define __ratelimit(state) ___ratelimit(state, __func__)

#if !defined access_ok
#define access_ok(...) (0)
#endif

// module
#define module_param_named(...)
#define MODULE_PARM_DESC(name, desc)
#define MODULE_VERSION(...)
#define module_param_string(...)

// alloc/free
#if !defined GFP_KERNEL
#define GFP_KERNEL OSAL_KMALLOC_KERNEL
#endif
#if !defined kzalloc
#define kzalloc osal_kzalloc
#endif
#if !defined kfree
#define kfree osal_kfree
#endif

// log
#define pr_debug osal_pr_debug
#define pr_info osal_pr_info
#define pr_warn osal_pr_warn
#define pr_err osal_pr_err

// list
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define list_for_each(pos, head) osal_list_for_each((pos), (head))
#define list_for_each_entry(pos, head, member) osal_list_for_each_entry((pos), (head), member)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define list_for_each_entry_safe(pos, n, head, member) osal_list_for_each_entry_safe((pos), (n), (head), member)
#define INIT_LIST_HEAD(list) osal_list_head_init(list)
#define list_del(entry) osal_list_del(entry)
#define list_add_tail(_new, head) osal_list_add_tail((_new), (head))
#define list_first_entry(ptr, type, member) osal_list_first_entry((ptr), type, member)

// fifo
#undef roundup_pow_of_two
#define roundup_pow_of_two(x) (1UL << (32 - __builtin_clz((x) - 1)))
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DECLARE_KFIFO(name, type, n)					\
	struct fifo_##name { union { osal_fifo_t fifo; }; type data[n]; } name
#define INIT_KFIFO(f) osal_fifo_init((osal_fifo_t*)&(f), (void*)&f.data, sizeof((f).data))
#define kfifo_avail(fifo) (osal_fifo_avail((osal_fifo_t*)(fifo)) / sizeof((fifo)->data[0]))
#define kfifo_in(fifo, buf, n) osal_fifo_in((osal_fifo_t*)(fifo), buf, ((uint32_t)(n)) * sizeof((fifo)->data[0]))
#define kfifo_is_empty(fifo) osal_fifo_is_empty((osal_fifo_t*)(fifo))
#define kfifo_out(fifo, buf, n) (osal_fifo_out((osal_fifo_t*)(fifo), buf, ((uint32_t)(n)) * sizeof((fifo)->data[0])) / sizeof((fifo)->data[0]))
#define kfifo_to_user(fifo, to, len, copied) (osal_fifo_copy_to_user((osal_fifo_t*)(fifo), (to), (len), (copied)))

// poll
#define poll_wait(...)
#define poll_table struct poll_table_struct

// wait queue
#define wait_queue_head_t osal_waitqueue_t
#define init_waitqueue_head osal_waitqueue_init
#define wait_event_interruptible_locked(wq, condition) ({ osal_wait_event_interruptible((wq), (condition)); })
#define wake_up_locked osal_wake_up
#define wait_for_completion_interruptible osal_complete_wait_interruptible
#define wait_for_completion_timeout(comp, timeout) osal_complete_wait_interruptible_timeout((comp), (uint32_t)(timeout))
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define wait_for_completion_interruptible_timeout wait_for_completion_timeout
#define wake_up_interruptible osal_wake_up
#define cancel_work cancel_work_sync
#define to_delayed_work(_work) container_of(_work, struct delayed_work, work)
#define INIT_DELAYED_WORK(_work, _func)					\
	do {osal_timer_init(&(_work)->timer, osal_timer_fn, _work); (_work)->work.func = _func;	} while(0)
struct delayed_work {
	struct work_struct work;
	osal_timer_t timer;
};
static inline osal_timer_fn_ret_t osal_timer_fn(void *data) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	struct delayed_work *dwork = (struct delayed_work *)data;
	dwork->work.func(&dwork->work);
	return OSAL_TIMER_NORESTART;
}
static inline bool queue_delayed_work(
	struct workqueue_struct *wq, struct delayed_work *dwork, unsigned long delay) {
	if (1 == osal_timer_active(&dwork->timer)) {
		return 0;
	}
	osal_timer_restart(&dwork->timer, delay*1000u);
	return 1;
}

// spinlock
#define __RAW_SPIN_LOCK_UNLOCKED(lockname) 0
#define spin_lock_init osal_spin_init

#define atomic_long_t osal_atomic_long_t
#define atomic_long_read osal_cmn_atomic_long_read
#define atomic_long_set osal_cmn_atomic_long_set

// mutex
struct mutex {
	osal_mutex_t internal_mutex;
};

#define mutex_init(lock) osal_mutex_init((osal_mutex_t*)lock)
#define mutex_destroy(lock) osal_mutex_destroy((osal_mutex_t*)lock)
#define mutex_lock(lock) osal_mutex_lock((osal_mutex_t*)lock)
#define mutex_unlock(lock) osal_mutex_unlock((osal_mutex_t*)lock)
#define mutex_lock_interruptible(lock) (osal_mutex_lock((osal_mutex_t*)lock), 0)

// complete
#define complete osal_complete
#define init_completion osal_complete_init
#define reinit_completion osal_complete_reinit

// pm
struct dev_pm_ops {
	int (*prepare)(struct device *dev);
	void (*complete)(struct device *dev);
	int (*suspend)(struct device *dev);
	int (*resume)(struct device *dev);
	int (*freeze)(struct device *dev);
	int (*thaw)(struct device *dev);
	int (*poweroff)(struct device *dev);
	int (*restore)(struct device *dev);
	int (*suspend_late)(struct device *dev);
	int (*resume_early)(struct device *dev);
	int (*freeze_late)(struct device *dev);
	int (*thaw_early)(struct device *dev);
	int (*poweroff_late)(struct device *dev);
	int (*restore_early)(struct device *dev);
	int (*suspend_noirq)(struct device *dev);
	int (*resume_noirq)(struct device *dev);
	int (*freeze_noirq)(struct device *dev);
	int (*thaw_noirq)(struct device *dev);
	int (*poweroff_noirq)(struct device *dev);
	int (*restore_noirq)(struct device *dev);
	int (*runtime_suspend)(struct device *dev);
	int (*runtime_resume)(struct device *dev);
	int (*runtime_idle)(struct device *dev);
};

#define pm_sleep_ptr(_ptr) _ptr
#define SYSTEM_SLEEP_PM_OPS(suspend_fn, resume_fn)	\
	.suspend = pm_sleep_ptr(suspend_fn),		\
		.resume = pm_sleep_ptr(resume_fn),	\
		.freeze = pm_sleep_ptr(suspend_fn),	\
		.thaw = pm_sleep_ptr(resume_fn),	\
		.poweroff = pm_sleep_ptr(suspend_fn),	\
		.restore = pm_sleep_ptr(resume_fn),

#define RUNTIME_PM_OPS(suspend_fn, resume_fn, idle_fn)	\
	.runtime_suspend = suspend_fn,			\
		.runtime_resume = resume_fn,		\
		.runtime_idle = idle_fn,

#define _DEFINE_DEV_PM_OPS(name, suspend_fn, resume_fn, runtime_suspend_fn, runtime_resume_fn, idle_fn) \
	const struct dev_pm_ops name = {				\
		SYSTEM_SLEEP_PM_OPS(suspend_fn, resume_fn)		\
		RUNTIME_PM_OPS(runtime_suspend_fn, runtime_resume_fn, idle_fn) \
	}

// io map/unmap
#define ioremap osal_iomap
#define ioremap_wc osal_iomap
#define ioremap_np osal_iomap
#define iounmap osal_iounmap

// time
struct timespec64 {
	union {
		osal_time_t ts;
		struct {
			int64_t tv_sec;
			uint64_t tv_nsec;
		};
	};
};

static inline void ktime_get_real_ts64(struct timespec64 *ts)
{
	osal_time_get_real((osal_time_t *)ts);
}

static inline ktime_t ktime_get_boottime()
{
	struct timespec tp = {};
	int ret = 0;
	ret = clock_gettime(CLOCK_MONOTONIC, &tp);
	if (ret) {
		pr_err("%s: clock_gettime error:%d\n", __func__, ret);
		return 0;
	}

	return tp.tv_sec * NSEC_PER_SEC + tp.tv_nsec;
}
#define ktime_get ktime_get_boottime
#define ktime_get_raw ktime_get_boottime

static inline s64 ktime_to_ms(const ktime_t kt)
{
	return kt/NSEC_PER_MSEC;
}

static inline s64 ktime_to_us(const ktime_t kt)
{
	return kt/NSEC_PER_USEC;
}

static inline ktime_t ktime_add_ms(const ktime_t kt, const u64 msec)
{
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	return kt + (ktime_t)(msec * (u64)NSEC_PER_MSEC);
}

static inline s64 ktime_ms_delta(const ktime_t later, const ktime_t earlier)
{
	return ktime_to_ms(later - earlier);
}

static inline bool ktime_after(const ktime_t cmp1, const ktime_t cmp2)
{
	return cmp1 > cmp2;
}

static inline void time64_to_tm(time64_t totalsecs, int offset, struct tm *tm_time)
{
	gmtime_r((time_t *)&totalsecs, tm_time);
}

/* Add two ktime_t variables. res = lhs + rhs: */
#define ktime_add(lhs, rhs)	((lhs) + (rhs))
/* Subtract two ktime_t variables. rem = lhs -rhs: */
#define ktime_sub(lhs, rhs)	((lhs) - (rhs))

// sleep
#define msecs_to_jiffies(ms) (ms)
#define jiffies_to_msecs(j) (j)
#define msleep osal_msleep
#define msleep_interruptible osal_msleep

// hwspinlock
struct hwspinlock {
	uint32_t lock_id;
	uint32_t timeout;
	uint32_t flags;
};

static inline
struct hwspinlock* devm_hwspin_lock_request_specific(struct device *dev, uint32_t lock_id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	struct hwspinlock* hwlock = (struct hwspinlock*)calloc(sizeof(struct hwspinlock), 1);
	if (hwlock == NULL) {
		pr_err("alloc hwspinlock failed\n");
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return ERR_PTR(-ENOMEM);
	}

	hwlock->lock_id = lock_id;
	hwlock->timeout = 500; // unit: ms
	hwlock->flags = 0;

	hb_hwspinlock_reset(hwlock->lock_id);

	return hwlock;
}

static inline int hwspin_trylock_irqsave(struct hwspinlock *hwlock, unsigned long *flags)
{
	if (NULL == hwlock || NULL == flags) {
		return -EINVAL;
	}
	return hb_hwspinlock_lock(hwlock->lock_id, hwlock->timeout, hwlock->flags);
}

static inline void hwspin_unlock_irqrestore(struct hwspinlock *hwlock, unsigned long *flags)
{
	if (NULL != hwlock) {
		(void)hb_hwspinlock_unlock(hwlock->lock_id);
	}
}

// task/thread
#define TASK_RUNNING          0x00000000U
#define TASK_INTERRUPTIBLE    0x00000001U
#define TASK_UNINTERRUPTIBLE  0x00000002U
#define TASK_NORMAL           (TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)
#define PF_NOFREEZE           0x00008000U

struct task_struct {
	osal_thread_t th;
	osal_thread_attr_t th_attr;

	int32_t pid;
	unsigned int __state;
	uint32_t flags;
	osal_atomic_t usage;
};

static inline struct task_struct *get_task_struct(struct task_struct *t) {
	osal_atomic_inc(&t->usage);
	return t;
}

static inline void put_task_struct(struct task_struct *t) {
	if (0 == osal_atomic_dec_return(&t->usage)) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(t);
	}
}

static inline struct task_struct* kthread_run(int32_t(*threadfn)(void*), void* data, const char *namefmt, ...) {
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	struct task_struct *t = (struct task_struct *)calloc(sizeof(struct task_struct), 1);
	int32_t ret = 0;
	if (t == NULL) {
		pr_err("alloc task_struct failed\n");
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return ERR_PTR(-ENOMEM);
	}
	get_task_struct(t);
	ret = osal_thread_init(&t->th, &t->th_attr, threadfn, data);
	if (ret != 0) {
		put_task_struct(t);
		pr_err("osal_thread_init failed, ret %d\n", ret);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return ERR_PTR(-EINVAL);
	}
	pthread_setname_np(t->th.handle, namefmt);
	t->__state = TASK_RUNNING;
	osal_thread_start(&t->th);
	return t;
}

static inline bool task_is_running(struct task_struct *t) {
	return 0u != (t->__state & TASK_RUNNING);
}

static inline bool kthread_should_stop(void) {
	return false;
}

static inline int kthread_stop(struct task_struct *t) {
	pthread_join(t->th.handle, NULL);  // not use osal_thread_destory
	t->__state |= ~TASK_RUNNING;
	put_task_struct(t);
	return 0;
}

static inline int signal_pending(struct task_struct *p)
{
	return 0;
}

static inline struct task_struct* get_current()
{
	static struct task_struct task_s = {};
	task_s.pid = gettid();
	return &task_s;
}

#define current get_current()

// file
#define LOOKUP_FOLLOW 0x0001
#define kern_path(name, flags, _path) ({(void)name, (void)flags, (void)_path, 0;})
#define path_put(...)

struct path {
};

static inline struct file* filp_open(const char *filename, int flags, umode_t mode)
{
	int64_t fd = open(filename, flags, mode);
	if (fd < 0) {
		int errno_ = errno;
		pr_err("open file(%s) failed with errno:%d(%s)\n", filename, errno_, strerror(errno_));
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return ERR_PTR(-errno_);
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	struct file *fp = calloc(sizeof(struct file), 1);
	if (fp == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		close(fd);
		pr_err("alloc file struct failed\n");
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		return ERR_PTR(-ENOMEM);
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	fp->private_data = (void*)fd;
	fp->f_pos = 0;
	return fp;
}

static inline int filp_close(struct file *fp, ...)
{
	if (NULL == fp) {
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	close((int64_t)fp->private_data);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(fp);

	return 0;
}

static inline ssize_t kernel_write(struct file *fp, const void *buf, size_t count, loff_t *pos)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	ssize_t w_count = write((uint64_t)fp->private_data, buf, count);
	return w_count;
}

// drv
#if !defined DMA_BIT_MASK
#define DMA_BIT_MASK(n) (((n) == 64) ? ~0ULL : ((1ULL<<(n))-1))
static inline int dma_set_coherent_mask(struct device *dev, u64 mask)
{
	return 0;
}
#endif

// override dev_set_drvdata impl
#undef dev_set_drvdata
#define dev_set_drvdata(_dev, _data)			\
	_data->miscdev.this_device = _data->dev;	\
	_dev->driver_data = _data

// public functions
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
extern long simple_strtol(const char *cp, char **endp, unsigned int base);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
extern int32_t rpmsg_chrdev_flush(struct file *file, ...);
extern void memcpy_toio(volatile void __iomem *to, const void *from, size_t count);

#endif
