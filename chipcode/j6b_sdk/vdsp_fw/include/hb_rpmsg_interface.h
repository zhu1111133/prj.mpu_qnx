/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_rpmsg_interface.h
 *
 * @NO{S05E01C02}
 * @ASIL{B}
 */
#ifndef HB_RPMSG_INTERFACE_H
#define HB_RPMSG_INTERFACE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

// Receive callback function type.
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef int32_t (*rl_ept_rx_cb_t)(void *payload, uint32_t payload_len, uint32_t src, void *priv);

// Rpmsg handle type
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef void rpmsg_handle;

/* transfer features */
#define RPMSG_F_BLOCK                       (0x1U)
#define RPMSG_F_NONBLOCK                    (0U)
#define RPMSG_F_QUEUE_RECV                  (0x2U)
#define RPMSG_F_CB_RECV                     (0U)
#define RPMSG_F_CRC_CHECK                   (0x4U)

/* error code */
#define RPMSG_ERR_INVALID_ARG               (-1)
#define RPMSG_ERR_PATH_NOT_LINK             (-2)
#define RPMSG_ERR_SERVER_NOT_CONNECT        (-3)
#define RPMSG_ERR_OUT_OF_RES                (-4)
#define RPMSG_ERR_SEND_BUF_OVERSIZE         (-5)
#define RPMSG_ERR_NO_MEM                    (-6)
#define RPMSG_ERR_TIMEOUT                   (-7)
#define RPMSG_ERR_RECV_BUF_OVERFLOW         (-8)
#define RPMSG_ERR_INVALID_SERVER            (-9)
#define RPMSG_ERR_CRC_CHECK                 (-10)

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Establish connection with communication service.
 *
 * @param[in] server_name: communication service name
 * @param[in] flags: transfer features, such as block or nonblock
 * @param[in] rx_cb: callback func,if use queue rx this is NULL
 * @param[in] rx_cb_data: callback param
 * @param[in] timeout: timeout
 * @param[out] handle: return communication handle
 *
 * @retval "0": successful
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_OUT_OF_RES: out of resoure
 * @retval RPMSG_ERR_TIMEOUT: timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_start_server(const char* server_name, uint32_t flags,
			rl_ept_rx_cb_t rx_cb, void* rx_cb_data, uint32_t timeout, rpmsg_handle ** handle);

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Stop connection with communication service.
 *
 * @param[in] handle: communication handle
 *
 * @retval "0": successful
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_PATH_NOT_LINK: not link up
 * @retval RPMSG_ERR_TIMEOUT: timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_stop_server(rpmsg_handle* handle);

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Send frame on specific communication service.
 *
 * @param[in] handle: communication handle want to send
 * @param[in] buf: contain frame data want to send
 * @param[in] len: data length want to send
 *
 * @retval ">0": the number of bytes sent
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_SEND_BUF_OVERSIZE: buffer oversize
 * @retval RPMSG_ERR_PATH_NOT_LINK: not link up
 * @retval RPMSG_ERR_INVALID_SERVER: invalid server
 * @retval RPMSG_ERR_NO_MEM: not memory
 * @retval RPMSG_ERR_TIMEOUT: timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_send(const rpmsg_handle* handle, char *buf, uint32_t len);

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Receive frame on specific communication service
 *
 * @param[in] handle: communication handle want to receive
 * @param[out] buf: contain received data
 * @param[in] len: received data length
 *
 * @retval ">0": the number of bytes received
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_PATH_NOT_LINK: not link up
 * @retval RPMSG_ERR_INVALID_SERVER: invalid server
 * @retval RPMSG_ERR_RECV_BUF_OVERFLOW: buffer overflow
 * @retval RPMSG_ERR_NO_MEM: not memory
 * @retval RPMSG_ERR_TIMEOUT: timeout
 * @retval RPMSG_ERR_CRC_CHECK: crc check error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_recv(rpmsg_handle* handle, char* buf, uint32_t len);

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Send frame on specific communication service, wait for timeout
 *
 * @param[in] handle: communication handle want to send
 * @param[in] buf: contain frame data want to send
 * @param[in] len: data length want to send
 * @param[in] timeout: timeout to send
 *
 * @retval ">0": the number of bytes sent
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_SEND_BUF_OVERSIZE: buffer oversize
 * @retval RPMSG_ERR_PATH_NOT_LINK: not link up
 * @retval RPMSG_ERR_INVALID_SERVER: invalid server
 * @retval RPMSG_ERR_NO_MEM: not memory
 * @retval RPMSG_ERR_TIMEOUT: timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_send_timeout(const rpmsg_handle* handle, char *buf, uint32_t len, uint32_t timeout);

/**
 * @NO{S05E01C02I}
 * @ASIL{B}
 * @brief Receive frame on specific communication service, wait for timeout
 *
 * @param[in] handle: communication handle want to receive
 * @param[out] buf: contain received data
 * @param[in] len: received data length
 * @param[in] timeout: timeout to send
 *
 * @retval ">0": the number of bytes received
 * @retval RPMSG_ERR_INVALID_ARG: invalid params
 * @retval RPMSG_ERR_PATH_NOT_LINK: not link up
 * @retval RPMSG_ERR_INVALID_SERVER: invalid server
 * @retval RPMSG_ERR_RECV_BUF_OVERFLOW: buffer overflow
 * @retval RPMSG_ERR_NO_MEM: not memory
 * @retval RPMSG_ERR_TIMEOUT: timeout
 * @retval RPMSG_ERR_CRC_CHECK: crc check error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_rpmsg_recv_timeout(rpmsg_handle* handle, char* buf, uint32_t len, uint32_t timeout);

#ifdef __cplusplus
}
#endif
#endif /* HB_RPMSG_INTERFACE_H */
