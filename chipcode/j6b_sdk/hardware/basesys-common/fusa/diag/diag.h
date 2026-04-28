/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef __DIAG_H__
#define __DIAG_H__

#include "diag_dev.h"

#if defined __linux__
#include <linux/list.h>
#include <linux/workqueue.h>
#include <linux/netlink.h>
#include <linux/hobot_diag.h>
#else
#include "diag_qnx.h"
#endif

#define DIAG_VERSION "linux_kernel=5.10, V22.3.24 "

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern bool print_switch;
extern bool debug_switch;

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

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_debug_info(fmt, ...) pr_debug(fmt, ##__VA_ARGS__);

#endif /* end of linux */

#define DIAG_DRIVER_INIT_OK     1
#define DIAG_DRIVER_INIT_NOT_OK 0

#define NCF_MAX_ALLOW_CNT     100
#define DIAG_CHECK_MODULE_MAX_ID 927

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
#define ERROR_ELEMENT_ALL    18000
#define DIAG_CORRECT_SOFTWARE_VERSION "MC_V01.00.00"   // Mcu software version
#define DIAG_MCORE_VERSION_LEN 12
#define DIAG_MCORE_VERSION_NUMBER_LEN 9
#define DIAG_POLLING_CHECK_TIME (3 * HZ)
#define DIAG_DEFAULT_PERIOD_CHECK_TIME 100 //ms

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

#define TURN_ON_STL_PERIOD_CHECK 1
#define TURN_OFF_STL_PERIOD_CHECK 2
#ifdef __QNX__
#define SHUTDOWN_STL_PERIOD_FLAG   3u
#endif

#define SELFCHECK_FUSA_INTR_MAX 20u

/*
 * diagnose event struct defintion
 */
struct diag_event_info {
    uint16_t module_id;
    uint16_t event_id;
    struct fchm_info fchm_err;
    uint8_t event_level;        //event priority
    uint8_t event_status;        //event status
    uint32_t sec;                // record occurrence_time of the event
    uint16_t msec;
    uint32_t event_num;
    uint8_t payload[MAX_PAYLOAD_SIZE];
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
#ifdef __QNX__
    osal_thread_t ncf_event_handle_thread;
    osal_waitqueue_t ncf_swait_queue;
    osal_atomic_t ncf_handle_cnt;

    osal_thread_t cf_event_handle_thread;
    osal_waitqueue_t cf_swait_queue;
    osal_atomic_t cf_handle_cnt;
    osal_thread_t polling_case_thread;
#else
    // linux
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
#endif /* endif linux*/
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
    uint8_t stl_register_cnt;
    uint8_t stl_selfcheck_state;   // 1: stl selfcheck end; 0: stl selfcheck no end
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
void diag_check_selfcheck_result(uint16_t module_id);
struct diag_record_stl *diag_get_record_stl(void);
int8_t diag_get_stl_location(uint16_t module_id);
void diag_set_stl_period(struct diaglib_period_permit *pinfo);
void diag_get_stl_period(struct diaglib_period_permit *pinfo);
void diag_log_open_switch(void);
void diag_log_close_switch(void);
void diag_send_open_switch(void);
void diag_send_close_switch(void);
void diag_send_open_debug_switch(void);
void diag_send_close_debug_switch(void);
uint8_t diag_get_stl_phase(uint16_t module_id);
int32_t diag_fchm_detect_storm_judge(uint16_t fchm_id, uint16_t fchm_err_code, int8_t on_off_flag);
#endif  /* end of __DIAGNOSE_DRIVER_HOBOT_H__ */

