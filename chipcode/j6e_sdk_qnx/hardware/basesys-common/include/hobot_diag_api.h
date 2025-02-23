/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 *  The header file is for external users to use
 */
#ifndef _INCLUDE_HOBOT_DIAG_API_H_
#define _INCLUDE_HOBOT_DIAG_API_H_


#ifdef __linux__
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/hwspinlock.h>
#include <linux/io.h>
#elif defined(__QNX__)
#include <osal.h>
#include <hobot_diag_id.h>
#include <hobot_diag.h>
#endif




#define EventStaFixed   1               // error recovery
#define EventStaFail    2               // error happened
#define MAX_PAYLOAD_SIZE 16

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report software(without FCHM) event with payload
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief report software(without FCHM) event with payload
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_status: EventStaSuccess=1, EventStaFail=2
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_send_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE]);


/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief Registering FUSA Functions
 *
 * @param[in] fusa_register: struct diag_fusa_register
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_fusa_register_u(const struct diag_fusa_register *fusa_register);

/**
 * @NO{S20E01C01}
 * @ASIL{B}
 * @brief Unregistering FUSA Functions
 *
 * @param[in] module_id: module id
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t diag_fusa_unregister_u(uint16_t module_id);

#endif
