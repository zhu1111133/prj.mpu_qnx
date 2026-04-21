#ifndef _SERVER_CMD_H
#define _SERVER_CMD_H

#include <stdint.h>
#include "hb_tool_server.h"
#include "sys/system_mutex.h"
#include "manager/receive_buf.h"

typedef struct _param_buf_s {
	uint32_t param_id;
	uint32_t param_data;
} param_buf_t;

typedef struct _send_buf_s {
	uint32_t param_num;
	param_buf_t *param;
} send_buf_t;

typedef struct _cmd_header_s {
	uint32_t length;
	uint8_t type;//raw or yuv or jpg or video
	uint8_t format;//raw: raw8 raw10 raw12 raw14 raw16 yuv:yuv420 yuv444
	uint32_t width;
	uint32_t height;
	uint32_t stride;
	uint32_t frame_id;
	uint32_t frame_plane;//dol
	uint8_t code_type;//compression mode h264,h265
} cmd_header_t;

typedef struct _tranfer_info_s {
	uint8_t tcp_open;
	uint8_t raw_enable;
	uint8_t raw_serial_num;
	uint8_t yuv_enable;
	uint8_t yuv_serial_num;
	uint8_t jepg_enable;
	uint8_t video_enable;
	uint8_t video_code;
	uint16_t bit_stream;
	uint16_t fream_interval;
	uint16_t pipe_line;
	uint16_t channel_id;
	param_buf_t video_cfg;
} tranfer_info_t;

#define DEFAULT_IP_PORT   (10086)
#define MAX_FD_NUM        (10)

typedef enum read_flag_e {
    READ_CMD_OLD_HEADER = 1,
    READ_CMD_NEW_HEADER,
    READ_BUF_DATA_OLD_HEADER,
    READ_BUF_DATA_NEW_HEADER,
    READ_CMD_ERR,
} read_flag_t;

typedef struct _socket_param_s {
	struct bufferevent *bev[MAX_FD_NUM];
	struct event_base *base;
	struct evconnlistener *listener;
	struct event *signal_event;
	int socket_num;
	volatile int32_t cb_flag;
	sys_mutex send_mutex;
	pthread_t socket_pid;
	uint32_t port;
} socket_param_t;

typedef struct _socket_rec_s {
	cmd_header_new_t cmd_header;
	read_flag_t read_flag;
	tranfer_info_t tranfer_ctrl;
} socket_rec_t;

typedef struct _callback_param_s {
	uint32_t cb_flag;
	uint32_t cb_run;
	pthread_t cb_pid;
} callback_param_t;

typedef struct _tool_base_s {
	void *ev_base;
	tool_event_t event;
	void *cbarg;
	buf_manager_info_t receive_buf;
	socket_param_t socket;
	socket_rec_t rece_info;
	callback_param_t cb_param;
    uint32_t ip_port;
	uint32_t ip_flag;
} tool_base_t;

#endif // CLIENTCOMMAND_H
