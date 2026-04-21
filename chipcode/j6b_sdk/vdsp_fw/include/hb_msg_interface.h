/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_msg_interface.h
 *
 * @NO{S05E03C01I}
 * @ASIL{B}
 */
#ifndef HB_MSG_INTERFACE_H
#define HB_MSG_INTERFACE_H

#include <stdint.h>

#if !defined unit64_t
#define unit64_t long long unsigned
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define HB_MSG_OK			(0)  /**< success */
#define HB_MSG_ERR_MODE_OFF		(-1) /**< msg mode not enable */
#define HB_MSG_ERR_INVALID_PARAMS	(-2) /**< invalid param */
#define HB_MSG_ERR_IPCF_SEND_FAIL	(-3) /**< ipcf send failed */

/**
 * @struct hb_vdsp_user_msg
 * @brief Define user msg common struct header
 * @NO{S05E03C01}
 */
struct hb_vdsp_user_msg {
	uint32_t pid;/**< pid */
	uint32_t msg_type;/**< msg type */
	uint64_t timestamp;/**< msg timestamp */
	uint8_t msg_data[0];/**< msg data */
};

/**
 * @struct hb_vdsp_event
 * @brief Define event struct
 * @NO{S05E03C01}
 */
struct hb_vdsp_event {
	uint32_t pid;/**< pid */
	enum {
		E_EVENT_CONNECTION_VALID = 0,/**< valid connection */
		E_EVENT_CONNECTION_INVALID = 1,/**< invalid connection */
	}type;/**< type */
};

typedef void (*hb_vdsp_msg_callback)(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *user_data);
typedef void (*hb_vdsp_event_callback)(
	unit64_t vch_id, const struct hb_vdsp_event *event, void *user_data);

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief register user msg recv callback
 *
 * @param[in] cb: msg recv handler
 * @param[in] user_data: handler private user data
 *
 * @retval "0": successful
 * @retval "-1": msg_mode disabled
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vdsp_msg_callback_register(hb_vdsp_msg_callback cb, void *user_data);

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief register event callback
 *
 * @param[in] cb: event handler
 * @param[in] user_data: handler private user data
 *
 * @retval "0": successful
 * @retval "-1": msg_mode disabled
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vdsp_event_callback_register(hb_vdsp_event_callback cb, void *user_data);

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief trace event point
 *
 * @param[in] vch_id: msg connection unique identifier, obtain it from the input parameters of msg callback or event callback
 * @param[in] msg_data: msg.
 * @param[in] msg_size: msg size.
 *
 * @retval "0": successful
 * @retval "<0": reply failed
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_vdsp_msg_reply(uint64_t vch_id, const uint8_t *msg_data, uint32_t msg_size);

#ifdef __cplusplus
}
#endif

#endif
