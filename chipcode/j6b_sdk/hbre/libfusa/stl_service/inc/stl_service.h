/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __STL_SERVICE_H_
#define __STL_SERVICE_H_
#include <mqueue.h>
#include "logging.h"

/* ============== structure definition ============= */
#define LIBFUSA_VERSION  "V1.0.4"
#define ENABLE_TESTLIB 1
#define FUSA_STL_MAGIC	((uint32_t)'d')
#define IOCS_DIAGDRIVER_STA                     _IOWR(FUSA_STL_MAGIC, 0x07, int)
#define IOCS_REPORT_APP_READY_OK                _IOWR(FUSA_STL_MAGIC, 0x10, int)
#define IOCS_SET_PERIOD_PERMIT                  _IOWR(FUSA_STL_MAGIC, 0x65, int)
#define IOCS_GET_PERIOD_PERMIT                  _IOWR(FUSA_STL_MAGIC, 0x66, int)
#define IOCS_SET_ACORE_PWM                      _IOWR(FUSA_STL_MAGIC, 0x13, int)
#define IOCS_SEND_CASE_RESULT                   _IOWR(FUSA_STL_MAGIC, 0x08, int)
#define DIAGDRIVER_STARTWORK                    0x01
#define DIAGDRIVER_STOPWORK                     0x02
#define IOCS_GET_FCHM_INFO                      _IOWR(FUSA_STL_MAGIC, 0x21, int)
#ifdef __QNX__
#define IOCS_SET_PERIODIC_INFO                  _IOWR(FUSA_STL_MAGIC, 0x22, int)
#define IOCS_GET_STL_RESTRAT_STATUS             _IOWR(FUSA_STL_MAGIC, 0x23, int)
#endif

/* ============== interfaces definition ============= */

/*
 * @Description: stl_service init
 * @return: 0 on success, others value on failure
 */
int32_t stl_service_init(void);

/*
 * @Description: stl_service deinit
 * @return: 0 on success, others value on failure
 */
int32_t stl_service_deinit(void);

/*
 * @Description: execute stl_service
 * @return: 0 on success, others value on failure
 */
int32_t stl_service_exec();

struct diag_hal_case {
    uint8_t case_num;
    int8_t caes_result;
};

struct stl_inject_info {
    uint16_t module_id;
    uint16_t source_id;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint16_t err_bit;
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

struct ncf_count {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t ncf_cnt;
};

struct register_result_g {
    uint16_t module_id;
    uint16_t register_result;
};

struct diag_fchm_info {
    uint16_t module_id;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t fchm_fault_index;
};

struct stl_service_info {
    int32_t pidd;
    uint32_t event_fd;
};
#ifdef __QNX__
int32_t stl_service_sta_set(uint8_t ioctrlsta);
void handle_fchm_err(struct user_stl_func* stl_info);
#endif
int32_t diag_inform_check_stl_result(uint16_t module_id);
#endif
