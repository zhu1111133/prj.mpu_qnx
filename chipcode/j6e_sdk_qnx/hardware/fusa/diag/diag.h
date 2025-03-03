/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef __DIAG_H__
#define __DIAG_H__

#include "diag_dev.h"

#if defined __QNX__

#else
#include <linux/list.h>
#include <linux/workqueue.h>
#include <linux/netlink.h>
#include <linux/hobot_diag.h>s
#endif

extern struct diag *g_diag_info;
extern struct diaglib_period_permit g_period_permit;


#define DIAG_VERSION "linux_kernel=5.10, V22.3.24 "

#if defined(__linux__)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_printk_ratelimited(_rs, fmt, ...)                    \
({                                    \
    if (__ratelimit(&_rs))                        \
        printk(fmt, ##__VA_ARGS__);                \
})

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_err_ratelimit(_rs, fmt, ...)    \
    diag_printk_ratelimited(_rs, KERN_ERR pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_warn_ratelimit(_rs, fmt, ...)    \
    diag_printk_ratelimited(_rs, KERN_WARNING pr_fmt(fmt), ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_info_ratelimit(_rs, fmt, ...)    \
    diag_printk_ratelimited(_rs, KERN_INFO pr_fmt(fmt), ##__VA_ARGS__)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_err(con, fmt, ...) \
    do { \
        if (con) { \
            printk(KERN_ERR pr_fmt(fmt), ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_warn(con, fmt, ...) \
    do { \
        if (con) { \
            printk(KERN_WARNING pr_fmt(fmt), ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_info(con, fmt, ...) \
    do { \
        if (con) { \
            printk(KERN_INFO pr_fmt(fmt), ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_debug(con, fmt, ...) \
    do { \
        if (con) { \
            printk(KERN_DEBUG pr_fmt(fmt), ##__VA_ARGS__); \
        } \
    } while(0)
#elif defined(__QNX__)

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "DIAG"
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_printk_ratelimited(_rs, fmt, ...)                    \
({                                    \
    if (__ratelimit(&_rs))                        \
        printf(fmt, ##__VA_ARGS__);                \
})


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_err(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_warn(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_info(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_debug(con, fmt, ...) \
    do { \
        if (con) { \
            (void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

static inline ktime_t ktime_get_boottime(void)
{
	ktime_t kt = 0;

	struct timespec tp = {0};
	int ret = 0;

	ret = clock_gettime(CLOCK_MONOTONIC, &tp);
	if (ret) {
		osal_pr_err("%s: clock_gettime error:%d\n", __func__, ret);
		return 0;
	}

	kt = tp.tv_sec * NSEC_PER_SEC + tp.tv_nsec;

	return kt;
}
static inline s64 ktime_to_ms(const ktime_t kt)
{
	return kt/NSEC_PER_MSEC;
}
static inline s64 ktime_to_us(const ktime_t kt)
{
	return kt/NSEC_PER_USEC;
}

#endif

#define DIAG_DRIVER_INIT_OK     1
#define DIAG_DRIVER_INIT_NOT_OK 0

#define NCF_MAX_ALLOW_CNT     100
#define DIAG_CHECK_MODULE_MAX_ID 733

#define DIAG_SUCC                 0 /* no error */
#define DIAG_EINVAL              -1 /* invalid parameter */
#define DIAG_RESOURCE_NO_READY   -2 /* resource no ready */
#define DIAG_NO_REGISTER         -3 /* no register */
#define DIAG_MEM_FAIL            -4 /* no memery */
#define DIAG_UNREGISTER_FAIL     -5 /* unregister fail */
#define DIAG_TIME_INTERNEL_FAIL  -6 /* out of range time */
#define DIAG_ADD_LIST_FAIL       -7 /* add to list fail */
#define DIAG_REPEAT_REGISTER     -8 /* repeat register */

#define EVENT_LOG_MAX    8000
#define EVENT_NCF_ELEMENT_ALL    8000
#define EVENT_CF_ELEMENT_ALL    50
#define FCHM_INFO_ELEMENT_ALL 800
#define ERROR_ELEMENT_ALL    6000
#define DIAG_CORRECT_SOFTWARE_VERSION "MC_V01.00.00"   // Mcu software version
#define DIAG_MCORE_VERSION_LEN 12
#define DIAG_MCORE_VERSION_NUMBER_LEN 9
#define DIAG_POLLING_CHECK_TIME (3 * HZ)
#if defined __QNX__
#define DIAG_DEFAULT_PERIOD_CHECK_TIME 600 //ms
#else
#define DIAG_DEFAULT_PERIOD_CHECK_TIME 100 //ms
#endif

extern int32_t diag_is_ready(void);
#ifndef NETLINK_DIAG
#define NETLINK_DIAG 23
#endif
/*
 * stl location.
 */
enum stl_location_u {
    USER_SPACE_LOC = 1,
    KERNEL_SPACE_LOC,
};
/*
 * stl_run_permit_u.
 */
enum stl_run_permit_u {
    STL_RUN_OK = 1,
    STL_RUN_NOT_OK,
};

struct diag_send_rcore_event {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_sta;
    uint32_t sec;                  // record occurrence_time of the event
    uint16_t msec;
    uint8_t payload[MAX_PAYLOAD_SIZE];
    };

struct module_map_setting
{
    uint16_t module_id;
    uint16_t module_map_id;
};
struct level3_map_setting {
    uint16_t module_id;
    uint16_t event_id;
};

#define LEVEL3_MAPPING_MAX 80
#define DEFAULT_DIAG_CLEAR_TIME 1000
/*
 * acore and mcore interactive start
*/
#define CONST_FEAD 0xdeedfeadu
#define DIAG_ACORE_MAX_HEARTBEAT 4000000000
#define DIAG_HEATBEAT_TIME_INTERVAL 10 // ms

#define DIAG_STL_REGISTER_OK 1
#define DIAG_STL_REGISTER_NOT_OK 0

#define STL_REGISTER_SUCC 1
#define STL_REGISTER_FAIL 0

#define POLLING_CHECK_SERVICE_OPEN  1
#define POLLING_CHECK_SERVICE_CLOSE 0

#define DIAG_THREAD_SCHED_PRIORITY 40
#define STL_SELFCHECK_WAIT_TIME 10 //ms

#define TURN_ON_STL_PERIOD_CHECK 1
#define TURN_OFF_STL_PERIOD_CHECK 2

enum diag_mapped_module_id {
    ModuleDiag_mapped_mipi_host0 = 0x0c00, //(0x0c00)
    ModuleDiag_mapped_mipi_host1, //(0x0c01)
    ModuleDiag_mapped_mipi_host2, //(0x0c02)
    ModuleDiag_mapped_mipi_host3, //(0x0c03)
    ModuleDiag_mapped_mipi_erm, //(0x0c04)
    ModuleDiag_mapped_mipi_dev, //(0x0c05)
    ModuleDiag_mapped_cim, //(0x0c06)
    ModuleDiag_mapped_isp0, //(0x0c07)
    ModuleDiag_mapped_isp1, //(0x0c08)
    ModuleDiag_mapped_stitch, //(0x0c09)
    ModuleDiag_mapped_pym, //(0x0c0a)
    ModuleDiag_mapped_gdc, //(0x0c0b)
    ModuleDiag_mapped_i2c0, //(0x0c0c)
    ModuleDiag_mapped_i2c1, //(0x0c0d)
    ModuleDiag_mapped_i2c2, //(0x0c0e)
    ModuleDiag_mapped_i2c3, //(0x0c0f)
    ModuleDiag_mapped_i2c4, //(0x0c10)
    ModuleDiag_mapped_i2c5, //(0x0c11)
    ModuleDiag_mapped_i2c6, //(0x0c12)
    ModuleDiag_mapped_i2c7, //(0x0c13)
    ModuleDiag_mapped_bpu, //(0x0c14)
    ModuleDiag_mapped_timer, //(0x0c15)
    ModuleDiag_mapped_uart0, //(0x0c16)
    ModuleDiag_mapped_uart1, //(0x0c17)
    ModuleDiag_mapped_uart2, //(0x0c18)
    ModuleDiag_mapped_uart3, //(0x0c19)
    ModuleDiag_mapped_dma, //(0x0c1a)
    ModuleDiag_mapped_a55_core, //(0x0c1b)
    ModuleDiag_mapped_vdsp0, //(0x0c1c)
    ModuleDiag_mapped_vdsp1, //(0x0c1d)
    ModuleDiag_mapped_vdsp_erm, //(0x0c1e)
    ModuleDiag_mapped_spi_slave0, //(0x0c1f)
    ModuleDiag_mapped_spi_slave1, //(0x0c20)
    ModuleDiag_mapped_lpwm, //(0x0c21)
    ModuleDiag_mapped_spacc, //(0x0c22)
    ModuleDiag_mapped_ospi, //(0x0c23)
    ModuleDiag_mapped_emmc, //(0x0c24)
    ModuleDiag_mapped_eth0, //(0x0c25)
    ModuleDiag_mapped_eth1, //(0x0c26)
    ModuleDiag_mapped_opt, //(0x0c27)
    ModuleDiag_mapped_peri_misc, //(0x0c28)
    ModuleDiag_mapped_cmm, //(0x0c29)
    ModuleDiag_mapped_syscnt, //(0x0c2a)
    ModuleDiag_mapped_spinlock, //(0x0c2b)
    ModuleDiag_mapped_gpio, //(0x0c2c)
    ModuleDiag_mapped_gic, //(0x0c2d)
    ModuleDiag_mapped_pvt, //(0x0c2e)
    ModuleDiag_mapped_fchm, //(0x0c2f)
    ModuleDiag_mapped_rtc, //(0x0c30)
    ModuleDiag_mapped_wdt, //(0x0c31)
    ModuleDiag_mapped_mstar, //(0x0c32)
    ModuleDiag_mapped_pmu, //(0x0c33)
    ModuleDiag_mapped_aon, //(0x0c34)
    ModuleDiag_mapped_ddr, //(0x0c35)
    ModuleDiag_mapped_sram, //(0x0c36)
    ModuleDiag_mapped_top_and_noc, //(0x0c37)
    ModuleDiag_mapped_cim_dma, //(0x0c38)
    ModuleDiag_mapped_tee, //(0x0c39)
    ModuleDiag_mapped_videosys, //(0x0c3A)
    ModuleDiag_mapped_idu0, //(0x0c3B)
    ModuleDiag_mapped_idu1, //(0x0c3c)
    ModuleDiag_mapped_diag = 0x0c40,//(0x0c40)
    ModuleDiag_mapped_can, //(0x0c41)
    ModuleDiag_mapped_pwm, //(0x0c42)
    ModuleDiag_mapped_spi_master0, //(0x0c43)
    ModuleDiag_mapped_spi_master1, //(0x0c44)
    ModuleDiag_mapped_spi_master2, //(0x0c45)
    ModuleDiag_mapped_spi_master3, //(0x0c46)
    ModuleDiag_mapped_pcie, //(0x0c47);
};


/*
 * event report to upstairs
 */
struct diag_module_event {
    struct diag_event_info event;

    uint8_t cnt;
    uint8_t clear_poll_cnt;
    osal_list_head_t list;
};

/*
 * allocate for each module.
 */
struct diag_module {
    uint16_t module_id;
    callback_f fusa_handler_cb;
    callback_f inject_cb;
    callback_f selfcheck_cb;
    callback_f clear_cb;
    callback_f periodic_check;
    void *data;

    uint8_t module_register_status;
    uint8_t module_run_phase;
    osal_list_head_t list;
};

struct diag {
    /* list for all modules */
    osal_list_head_t module_list;
    osal_raw_spinlock_t module_list_spinlock;
    osal_mutex_t module_list_mutex;

    osal_list_head_t ncf_prio_list;
    osal_list_head_t ncf_prio_clear_list;
    osal_list_head_t cf_prio_list;
    osal_list_head_t cf_event_list;
    osal_raw_spinlock_t ncf_spinlock;
    osal_raw_spinlock_t cf_spinlock;
    osal_raw_spinlock_t cf_event_spinlock;

    /* list for user space debug event */
    osal_list_head_t cf_empty_list;
    osal_raw_spinlock_t cf_empty_spinlock;

#ifdef CONFIG_PREEMPT_RT
#if defined(__linux__)
    struct task_struct *ncf_event_handle_thread;
    struct swait_queue_head ncf_swait_queue;
    atomic_t ncf_handle_cnt;

    struct task_struct *cf_event_handle_thread;
    struct swait_queue_head cf_swait_queue;
    atomic_t cf_handle_cnt;

    struct task_struct *eventfd_handle_thread;
    struct swait_queue_head eventfd_swait_queue;
    atomic_t eventfd_handle_cnt;
    // period self check
    struct task_struct *polling_case_thread;
#elif defined(__QNX__)
    osal_thread_t ncf_event_handle_thread;
    osal_waitqueue_t ncf_swait_queue;
    osal_atomic_t ncf_handle_cnt;

    osal_thread_t cf_event_handle_thread;
    osal_waitqueue_t cf_swait_queue;
    osal_atomic_t cf_handle_cnt;

    // osal_thread_t eventfd_handle_thread;
    // osal_waitqueue_t eventfd_swait_queue;
    // osal_atomic_t eventfd_handle_cnt;
    // period self check
    osal_thread_t polling_case_thread;
#endif
#else
    struct work_struct diag_work;
    struct work_struct debug_diag_work;
    struct work_struct eventfd_work;
#endif
    struct diag_module_event *ncf_module_event;
    struct diag_module_event *cf_module_event;

    /* list for ip driver event */
    osal_list_head_t ncf_empty_list;
    osal_raw_spinlock_t ncf_empty_spinlock;

    struct sock *diag_netlink_sock;
    osal_mutex_t netlink_mutex;

    /* list for level upgrade */
    osal_raw_spinlock_t diag_upgrade_spinlock;

    struct class *diag_class;
    struct device *diag_device;
    dev_t diag_dev_num;
};

struct diag_fchm_info {
    uint16_t module_id;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t fchm_fault_index;
};

/*
 * Register_Status of stl driver.
 */
enum stl_register_u {
    Rigstered = 1,
    NoRegistered,
};

struct diag_whitelist {
    uint16_t sw_fchmcode[EventId_Max];
    uint8_t whitelist_status;
};

#define WhiteList_Not_Ok 0
#define WhiteList_Ok 1

struct diag_stl_record {
    uint8_t module_run_phase;
    uint8_t stl_register;
    int8_t stl_location;
    uint8_t error_cnt;             // Module_id contain the count of error;
    osal_list_head_t errcode_list;
};

struct error_info_record {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint8_t if_selfcheck;
    uint8_t errcode_level;
    osal_list_head_t list;
};

struct diag_record_stl {
    struct diag_stl_record stl_status[ModuleDiag_KernelMax];
    osal_raw_spinlock_t stl_info_spinlock;

    osal_list_head_t error_empty_list;
    struct error_info_record *error;
};
#define EVENT_STA_SHOW(x) ((x) == (uint8_t)EventStaFail ) ? "Occur":"Fixed"
//#define EVENT_TIME_SHOW(x) ((x) == (uint8_t)EventStaFail ) ? "time_3":"time_7"
#define EVENT_LEVEL_SHOW(x) ((x) == (uint8_t)NCF_LEVEL ) ? "NCF":"CF"

int32_t diag_out_fchm_kfifo(struct diag_fchm_info *f_kfifo);
void diag_record_event_occurr_time(struct diag_event_info *event);
int32_t diag_driver_inject_cb(uint16_t module_id, uint16_t fchm_id, uint16_t fchm_err_code, uint16_t source_id, uint16_t err_bit);
void diag_set_stl_phase(uint16_t module_id, uint8_t stl_run_phase);
enum stl_run_permit_u diag_get_stl_permit(uint16_t module_id);
int32_t diag_begin_fchm_callback(uint16_t fchm_id, uint16_t fchm_err_code, uint32_t fchm_fault_index);
void diag_userspace_selfcheck_result(void);
struct diag_record_stl *diag_get_record_stl(void);
int8_t diag_get_stl_location(uint16_t module_id);
void diag_set_stl_period(struct diaglib_period_permit *pinfo);
void diag_get_stl_period(struct diaglib_period_permit *pinfo);
void diag_log_open_switch(void);
void diag_log_close_switch(void);
void diag_send_open_switch(void);
void diag_send_close_switch(void);
void diag_ncf_thread_handle_and_move(void);
void diag_cf_thread_handler(void);
void diag_execute_polling_case(void);
void diag_handle_resource_init(void);
void diag_kernelsapce_selfcheck_result(uint16_t module_id);

int32_t  diag_probe_inter(void);
#ifdef __linux__
int32_t  diag_remove_inter(void);
int32_t diag_suspend_inter(void);
#endif
int32_t diag_polling_check_service_init(void);

#if defined __QNX__
void* diag_qnx_kernelsapce_selfcheck_result(void *arg);
#endif
#endif  /* end of __DIAGNOSE_DRIVER_HOBOT_H__ */
