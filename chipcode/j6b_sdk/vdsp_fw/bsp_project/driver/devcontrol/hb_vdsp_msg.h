/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_msg.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef HB_VDSP_MSG_H
#define HB_VDSP_MSG_H

#include <stdint.h>
#include <hb_ipcfhal_interface.h>
#include <hb_msg_interface.h>
#include "ipcf_hal_data.h"

#define VDSP_MSG_IPCFHAL_INS_MAX		(2)
#define VDSP_MSG_CH_PER_INS_MAX			(8)
#define VDSP_MSG_CH_NAME_LEN_MAX		(64)

/** vch_id 64-bit structure:
 *
 * checksum_val		[63:48]
 * instance_id		[47:40]
 * channel_id		[39:32]
 * connection_id	[31:0]
 *
 **/
#define CHECK_SUM_SHIFT				(48)
#define INSTANCE_ID_SHIFT			(40)
#define CHANNEL_ID_SHIFT			(32)
#define CONNECTION_ID_SHIFT			(0)

#define CHECK_SUM_MASK				(0x0000FFFFFFFFFFFFULL)
#define INSTANCE_ID_MASK			(0xFFULL)
#define CHANNEL_ID_MASK				(0xFFULL)
#define CONNECTION_ID_MASK			(0xFFFFFFFFULL)

#define MSG_MODE_OFF				(0)
#define MSG_MODE_ON				(1)

#define CLOSE_REQUEST_EN			(1u)
#define CLOSE_CONFIRM_EN			(1u)
#define RECV_ABORT_EN				(1u)

struct vdsp_msg_hdr {
	union {
		uint32_t header[6];
		struct {
			uint32_t vdsp_id;
			uint32_t cid;
			uint32_t seq;
			uint32_t payload_size;
			uint32_t timeout;
			union {
				uint32_t flags;
				struct {
					uint32_t close_request :1;
					uint32_t close_confirm: 1;
					uint32_t recv_abort: 1;
				};
			};
		};
	};
	uint8_t payload[0];
};

struct vdsp_close_msg_req {
	struct vdsp_msg_hdr msg_hdr;
	uint32_t pid;
};

struct hb_vdsp_msg_context {
	int32_t enable_flag;

	hb_vdsp_msg_callback msg_callback;
	void *msg_callback_userdata;
	hb_vdsp_event_callback event_callback;
	void *event_callback_userdata;
	XosMutex msg_callback_lock[VDSP_MSG_IPCFHAL_INS_MAX];
	XosMutex event_callback_lock[VDSP_MSG_IPCFHAL_INS_MAX];
	ipcfhal_chan_t ipcfhal_ch[VDSP_MSG_IPCFHAL_INS_MAX][VDSP_MSG_CH_PER_INS_MAX];
};

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief init msg context
 *
 * @retval 0: init success
 * @retval <0: init failed
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vdsp_msg_ctx_init();

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief deinit msg context
 *
 * @retval 0: deinit success
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vdsp_msg_ctx_deinit();

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief return msg mode enable/disable state
 *
 * @retval "MSG_MODE_OFF": msg mode not enable
 * @retval "MSG_MODE_ON": msg mode was enabled
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vdsp_get_msg_state();

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief set msg mode enable/disable state
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void vdsp_set_msg_state(int32_t state);

#endif
