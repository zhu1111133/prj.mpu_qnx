/**
 * @file bpu_os.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_OSDEP_H__
#define __BPU_OSDEP_H__

#include "osal.h"

#ifdef __linux__
#include <linux/interrupt.h>
#include <linux/devfreq.h>
#include <linux/miscdevice.h>
#include <linux/platform_device.h>
#else

#endif

#ifdef __QNX__
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <sysfs_api.h>
#include <osal.h>
#include <ion_client.h>
#include <hb_mem_mgr.h>
#include <ion.h>
#include <pm_runtime.h>

#define kstrtou64 kstrtoull
#endif

#define BPU_PAGE_SIZE  65536u
#define POLLIN		0x0001
#define POLLRDNORM	0x0040

#define NSEC_PER_MSEC	1000000L

#define CONFIG_BPU_PRIO_NUM 8

struct bpu_osdev {
#if  defined(__linux__)
	struct miscdevice miscdev;

#elif defined(__QNX__)
	struct device *dev;
	struct bus_type *bus;
	dispatch_t *dpp;
	thread_pool_t *tpp;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	iofunc_attr_t iofunc_attr;
	int32_t link_id;
	pthread_t io_thd;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct sysfs sysfs;
#endif

};
#if defined(__QNX__)
struct proc_entry {
	dispatch_t *dpp;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	iofunc_attr_t iofunc_attr;
	int32_t link_id;
	pthread_t io_thd;
};
#endif
struct bpu_core_osdev {
	struct device *dev;
	struct device *stl_dev;
	struct bpu_clocks *clks;
	struct reset_control *rst;
	struct proc_dir_entry *log_msg_proc;
	struct proc_dir_entry *trace_msg_proc;
#if defined(__linux__)
	struct miscdevice miscdev;
	struct regulator *regu;


#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	struct bpu_core_dvfs *dvfs;
#else
	void *dvfs;
#endif

#ifdef CONFIG_HOBOT_XJ3
	struct pm_qos_request pm_qos_req;
#endif
#ifdef CONFIG_HOBOT_J5
	struct hwspinlock *hwlock;
#endif

#elif defined(__QNX__)
	int irq_id;
	dispatch_t *dpp;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	iofunc_attr_t iofunc_attr;
	int32_t link_id;
	pthread_t io_thd;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct sysfs sysfs;
	struct proc_entry log_entry;
	struct proc_entry trace_entry;
#endif
};



/**
 * @struct bpu_extra_ops
 * extended callback for special function
 * @NO{S04E02C01}
 *
 * @var bpu_extra_ops::driver
 * if need register driver, set the val
 * @var bpu_extra_ops::init
 * init callback for extended ops which call when bpu hardware power/clock on
 * @var bpu_extra_ops::post_init
 * post_init callback for extended ops, call when bpu hardware inited
 * @var bpu_extra_ops::report
 * report callback for extended ops, for report something to extra
 * @var bpu_extra_ops::deinit
 * call when bpu hardware disable (before power/clock off)
 */
struct bpu_extra_ops {
#ifdef __linux__

	struct platform_driver *driver;
#elif __QNX__
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct platform_device *device;
#endif
	/**
	 * init()- call when bpu hardware power/clock on
	 * @dev: could not be null, the extra device
	 *
	 * Return:
	 * * =0				- success
	 * * <0				- error code
	 */
	int32_t (*init)(struct device *dev);
	/**
	 * post_init()- call when bpu hardware inited
	 * @dev: could not be null, the extra device
	 *
	 * Return:
	 * * =0				- success
	 * * <0				- error code
	 */
	int32_t (*post_init)(struct device *dev);
	/**
	 * report()- report info when needed
	 * @dev: could not be null, the extra device
	 * @info: report infomation, which define appoint
	 * @data: report data if have, can be 0
	 * @error: 0,no error; not 0, error happen
	 *
	 * Return:
	 * * =0				- report success
	 * * <0				- error code
	 */
	int32_t (*report)(struct device *dev, uint32_t info, uint64_t data, uint32_t error);
	/**
	 * deinit()- call when bpu hardware disable (before power/clock off)
	 * @dev: could not be null, the extra device
	 */
	void (*deinit)(struct device *dev);

};
int32_t bpu_property_read_u32(const struct device_node *np,
		const char *propname,
		u32 *out_value);
struct resource *bpu_get_resource_byname(struct platform_device *dev,
					      const char *name);


#if defined(__linux__)

int32_t bpu_device_add_group(struct device *dev, const struct attribute_group *grp);
void bpu_device_remove_group(struct device *dev, const struct attribute_group *grp);
#ifdef CONFIG_FAULT_INJECTION_ATTR
int bpu_core_fault_injection_store(struct device *dev,
		const char *buf, size_t len);
int bpu_core_fault_injection_show(struct device *dev,
		char *buf, size_t len);
#endif

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
/**
 * @struct bpu_core_dvfs
 * Define the struct to store information for linux dvfs
 * @NO{S04E02C02}
 *
 * @var bpu_core_dvfs::devfreq
 * store linux devfreq struct pointer
 * @var bpu_core_dvfs::cooling
 * store linux thermal cooling device struct pointer
 * @var bpu_core_dvfs::profile
 * store linux devfreq profile struct pointer
 * @var bpu_core_dvfs::rate
 * store now work clock rate
 * @var bpu_core_dvfs::volt
 * store now work power work voltage
 * @var bpu_core_dvfs::level_num
 * store work freq level number
 */
struct bpu_core_dvfs {
	struct device *dev;
	struct devfreq *freq;
	struct thermal_cooling_device *cooling;
	struct devfreq_dev_profile profile;
	uint64_t rate;
	uint64_t volt;
	uint32_t level_num;

#ifdef SOC_J6
	struct scmi_protocol_handle *ph; /**< SCMI perf protocol handle. */
	const struct scmi_perf_proto_ops *
		perf_ops; /**< Represents the various operations provided by SCMI Performance Protocol. */
	int32_t domain_id; /**< Domain id of dmc freq. */
	struct scmi_device *sdev; /**< Pointer to the scmi device. */
#endif
};
#endif


#endif

struct bpu_clocks {
	struct clk *clks[6];
	char *names[6];
};
#ifdef __QNX__
#define poll_table struct poll_table_struct
#define LOGLEVEL_ERR 0
struct kobj_attribute {
	struct attribute attr;
	ssize_t (*show)(struct kobject *kobj, struct kobj_attribute *attr,
			char *buf);
	ssize_t (*store)(struct kobject *kobj, struct kobj_attribute *attr,
			 const char *buf, size_t count);
};

static inline int mutex_lock_interruptible(osal_mutex_t *lock)
{
	osal_mutex_lock(lock);
	return 0;
}

static inline int device_add_group(struct device *dev,
					const struct attribute_group *grp)
{
	const struct attribute_group *groups[] = { grp, NULL };

	return  sysfs_create_groups(&dev->kobj, groups);
}

static inline void device_remove_group(struct device *dev,
				       const struct attribute_group *grp)
{
	const struct attribute_group *groups[] = { grp, NULL };

	return sysfs_remove_groups(&dev->kobj, groups);
}
static inline void bus_unregister(struct bus_type *bus)
{
	// printf("$$$$$$ ERROR: %s not implemented\n", __func__);
}
static void inline sysfs_remove_link(struct kobject *kobj, const char *name)
{
	// printf("$$$$$$ ERROR: %s not implemented\n", __func__);
}

struct device *bpu_stl_so_init(void);
unsigned long find_next_zero_bit(const unsigned long *bitmap, unsigned long bits, unsigned long start);
void dev_vprintk_emit(int level, const struct device *dev,
		     const char *fmt, va_list args);
void vprintk_emit(int facility, int level,
			    void* dev_info,
			    const char *fmt, va_list args);
struct file* filp_open(const char *filename, int flags, umode_t mode);
int filp_close(struct file *fp, ...);
ssize_t kernel_write(struct file *fp, const void *buf, size_t count, loff_t *pos);
typedef struct {
	iofunc_notify_t notify[3];
} os_poll_wait_t;
static inline void os_poll_wait_init(os_poll_wait_t *poll_wait)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	IOFUNC_NOTIFY_INIT(poll_wait->notify);
}

static inline void os_poll_wait_wake(os_poll_wait_t *poll_wait)
{
	iofunc_notify_trigger(poll_wait->notify, 1, IOFUNC_NOTIFY_INPUT);
}
void init_default_attr(pthread_attr_t *attr);
#endif
#endif
