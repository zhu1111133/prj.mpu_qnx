/***************************************************************************
 *   Copyright (C) 2019 by horizon.                                        *
 *   bo01.chen@horizon.ai                                                  *
 *                                                                         *
 *   Diag dev header file.                                                 *
 *     version: v1.0                                                         *
 *                                                                         *
 ***************************************************************************/
#ifndef DIAG_DEV_H
#define DIAG_DEV_H
#include <osal.h>
#if defined __QNX__
#include <hobot_diag.h>
#else
#include <linux/completion.h>
#include <linux/hobot_diag.h>
#endif

enum hal_or_kernel_case {
    DIAG_HAL_CASE = 0,
    DIAG_KERNEL_CASE,
    DIAG_NCE_ERR_CODE_COUNT,
};

enum test_result {
    TEST_CASE_FAIL = 0,
    TEST_CASE_SUCC,
};

struct diag_hal_case {
    uint8_t case_num;
    int8_t caes_result;
};

#define FUSA_STL_MAGIC	'd'
#define IOCS_DIAG_DEV_SELF_TEST                 _IOWR(FUSA_STL_MAGIC, 0x01, int)
#define IOCS_DIAG_DEV_UNMASK_ID                 _IOWR(FUSA_STL_MAGIC, 0x03, int)
#define IOCS_DIAGDRIVER_STA                     _IOWR(FUSA_STL_MAGIC, 0x07, int)
#define IOCS_SEND_CASE_RESULT                   _IOWR(FUSA_STL_MAGIC, 0x08, int)
#define IOCS_REPORT_APP_READY_OK                _IOWR(FUSA_STL_MAGIC, 0x10, int)
#define IOCS_SET_PERIOD_PERMIT                  _IOWR(FUSA_STL_MAGIC, 0x65, int)
#define IOCS_GET_PERIOD_PERMIT                  _IOWR(FUSA_STL_MAGIC, 0x66, int)
#define IOCS_REPORT_SERVICE_STARTUP_STATE       _IOWR(FUSA_STL_MAGIC, 0x11, int)
#define IOCS_REPORT_SERVICE_WAKEUP_STATE        _IOWR(FUSA_STL_MAGIC, 0x12, int)
#define IOCS_SET_ACORE_PWM                      _IOWR(FUSA_STL_MAGIC, 0x13, int)
#define DIAGDRIVER_STARTWORK 0x01
#define DIAGDRIVER_STOPWORK 0x02
#define FUSA_DEV_MAGIC	'd'
#define IOCS_INJECT_ERR_INFO                    _IOWR(FUSA_DEV_MAGIC, 0x39, int)
#define IOCS_GET_PERMIT_INFO                    _IOWR(FUSA_DEV_MAGIC, 0x40, int)
#define IOCS_NCF_COUNT_INFO                     _IOWR(FUSA_DEV_MAGIC, 0x41, int)
#define IOCS_GET_INJECT_RESULT                  _IOWR(FUSA_DEV_MAGIC, 0x71, int)
#define IOCS_GET_REGISTER_RESULT                _IOWR(FUSA_DEV_MAGIC, 0x42, int)
#define IOCS_INFORM_CHECK_STL_RESULT            _IOWR(FUSA_DEV_MAGIC, 0x49, int)
#define IOCS_GET_STL_RUN                        _IOWR(FUSA_DEV_MAGIC, 0x58, int)
#define IOCS_ERRCODE_SWITCH                     _IOWR(FUSA_DEV_MAGIC, 0x51, int)
#define IOCS_ERRCODE_ANS_CORE                   _IOWR(FUSA_DEV_MAGIC, 0x54, int)
#define IOCS_UIO_LOCK                           _IOWR(FUSA_DEV_MAGIC, 0x52, int)
#define IOCS_DYNAMIC_FCHM_FUNC                  _IOWR(FUSA_DEV_MAGIC, 0x53, int)
#define IOCS_STL_MODULEID_FUNC                  _IOWR(FUSA_DEV_MAGIC, 0x57, int)
#define IOCS_GET_MODULE_ERR_INFO                _IOWR(FUSA_DEV_MAGIC, 0x60, int)
#define IOCS_SEND_SWITCH                        _IOWR(FUSA_DEV_MAGIC, 0x44, int)
#define IOCS_PRINT_SWITCH                       _IOWR(FUSA_DEV_MAGIC, 0x43, int)
#define IOCS_DEBUG_SWITCH                       _IOWR(FUSA_DEV_MAGIC, 0x45, int)

#define IOCS_CLEAR_ERRCODE_SWITCH               _IOWR(FUSA_DEV_MAGIC, 0x62, int)

#define IOCS_SET_INJECT_FLAG                    _IOWR(FUSA_STL_MAGIC, 0x83, int)

#define SELFTEST_SIZE 4
#define SELFTEST_MIN_MS 20
#define SELFTEST_MAX_MS 100
#define IOCS_GET_FCHM_INFO                      _IOWR(FUSA_DEV_MAGIC, 0x21, int)
#define IOCS_USER_EVENT_INFO                    _IOWR(FUSA_DEV_MAGIC, 0x35, int)
#define ENV_PAYLOAD_SIZE 16

#ifdef __QNX__
#define IOCS_SET_PERIODIC_INFO                  _IOWR(FUSA_DEV_MAGIC, 0x22, int)
#define IOCS_GET_STL_RESTRAT_STATUS             _IOWR(FUSA_DEV_MAGIC, 0x23, int)
struct get_stl_restart_status {
    uint16_t module_id;
    uint32_t status;
};
#endif

struct stl_service_info {
    int32_t pidd;
    uint32_t eventfd;
};
#if defined __linux__
void diag_eventfd_plus_one(void);
#endif

struct diag_user_msg {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_status;
    uint8_t event_level;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t fchm_fault_sequence;
    uint8_t payload[MAX_PAYLOAD_SIZE];
};

struct stl_location_set {
    uint16_t module_id;
    int8_t s_location;
    int8_t stl_run_para;
    int8_t selfcheck_para;
};

struct register_result_g {
    uint16_t module_id;
    uint16_t register_result;
};

struct stl_inject_info {
    uint16_t module_id;
    uint16_t source_id;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint16_t err_bit;
};

struct stl_permit_info {
    uint16_t module_id;
    uint16_t permit;
};

struct inject_fusa_fg {
    uint16_t module_id;
    int8_t get_inject_flag;
};

struct ncf_count {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t ncf_cnt;
};

struct switch_fchm_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint8_t switch_flag;
};

struct core_fchm_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint8_t core;
};

struct inject_result_record {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_status;
    uint8_t event_level;
    uint16_t fchm_id;
    uint16_t fchm_err_code;

    struct list_head list;
};

struct CfInjectInfo_1{
    uint32_t FchmId :8;
    uint32_t ErrCode :12;
    uint32_t ModuleId :12;
};

struct CfInjectInfo_2{
    uint32_t EventId :8;
    uint32_t EventLevel :2;
    uint32_t Seq : 12;
    uint32_t Rsved: 10;
};

struct CfInjectInfo_3{
    uint32_t Msec: 10;
    uint32_t Sec : 22;
};

struct stl_inject_result {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_status;
    uint8_t event_level;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    int8_t result;
};

#define UIO_LOCK 1
#define UIO_UNLOCK 2
struct stl_uio_lock {
    uint16_t module_id;
    uint16_t lock_flag;
};


enum stl_period_wakeup_flag {
    STL_PERIOD_WAKEUP = 1,
    STL_PERIOD_NOT_WAKEUP
};

struct diaglib_period_permit {
    uint32_t all_period_permit;
    uint32_t period_time;
    uint16_t module_id;
    uint16_t module_permit;
    enum stl_period_wakeup_flag flag;
};
int32_t diag_add_inject_result(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t event_level, uint16_t fchm_id, uint16_t fchm_err_code);
int8_t diag_get_inject_result(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t event_level, uint16_t fchm_id, uint16_t fchm_err_code);

#endif
