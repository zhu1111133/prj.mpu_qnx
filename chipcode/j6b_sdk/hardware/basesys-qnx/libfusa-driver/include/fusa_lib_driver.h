/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/


#ifndef HB_LIB_FUSA_DRIVER_H
#define HB_LIB_FUSA_DRIVER_H


#define FUNC_REGIS_INIT_ONCE    1

#ifndef BIT
#define BIT(n)				(1u << n)
#endif /*BIT*/

#define FUNC_FUSA_HANDLE_CB_BIT         BIT(1)
#define FUNC_INJECT_CB_BIT              BIT(2)
#define FUNC_SLEFCHECK_CB_BIT           BIT(3)
#define FUNC_CLEAR_CB_BIT               BIT(4)
#define FUNC_PERIODIC_NOTIFY_BIT        BIT(5)

#define FUSA_STL_MAGIC	'd'
#define IOCS_GET_PERIOD_PERMIT                  _IOWR(FUSA_STL_MAGIC, 0x66, int)
 
#define DIAG_DRIVER_DEFAULT_PERIOD_CHECK_TIME 100 //ms
#define DIAG_DRIVER_DEFAULT_TIME 2000 //ms
#define TURN_ON_DRIVER_PERIOD_CHECK 1
#define TURN_OFF_DRIVER_PERIOD_CHECK 2

#define DIAG_PERIOIDC_MAX_FAULT_NUM 3
#define DIAG_PERIOIDC_FLASH_TIME    20

#define PERIODIC_CHECK_PRIORITY     55
#define LIBFUSA_DRIVER_PRIORITY     60
#define PERIODIC_FAULT_MAXINUM      5

#define MAX_PAYLOAD_SIZE 16

enum stl_register_status {
    STL_REGISTER_OK = 1,
    STL_REGISTER_NOT_OK
};

enum stl_period_wakeup_flag {
    STL_PERIOD_WAKEUP = 1,
    STL_PERIOD_NOT_WAKEUP
};

struct fusalib_driver_period_permit {
    uint32_t all_period_permit;
    uint32_t period_time;
    uint16_t module_id;
    uint16_t module_permit;
    enum stl_period_wakeup_flag flag;
};
struct fusa_lib_driver_q {
    osal_waitqueue_t stl_ops_queue;
    osal_waitqueue_t stl_ops_selfcheck_queue;
    osal_waitqueue_t stl_ops_handle_queue;
    osal_waitqueue_t stl_ops_inject_queue;
    osal_atomic_t stl_ops_num;
    osal_atomic_t stl_ops_selfcheck_num;
    osal_atomic_t stl_ops_handle_num;
    osal_atomic_t stl_ops_inject_num;
    osal_list_head_t stl_ops_list;
    osal_list_head_t stl_ops_selfcheck_list;
    osal_list_head_t stl_ops_handle_list;
    osal_list_head_t stl_ops_inject_list;
    osal_list_head_t stl_ops_periodic_list;
    osal_spinlock_t stl_ops_spinlock;
    osal_spinlock_t stl_ops_selfcheck_spinlock;
    osal_spinlock_t stl_ops_handle_spinlock;
    osal_spinlock_t stl_ops_inject_spinlock;

    osal_atomic_t init_once;

    struct fusalib_driver_period_permit period_t;
};

struct fusa_lib_driver_thread {
    pthread_t pth_wait_event;
    pthread_t pth_assign_ops;
    pthread_t pth_selfcheck;
    pthread_t pth_handle;
    pthread_t pth_inject;
    pthread_t pth_periodic;
};

struct func_register_qnx {
    uint16_t module_id;
    uint32_t func_null_sign;
};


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

int32_t l2_fchm_cf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_clear_ncf_debug_port(uint16_t fchm_id);
int32_t l2_fchm_clear_cf_debug_port(uint16_t fchm_id);
#endif /* HB_LIB_FUSA_DRIVER_H */