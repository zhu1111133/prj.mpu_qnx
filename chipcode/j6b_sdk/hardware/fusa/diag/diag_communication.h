/***************************************************************************
 *   Copyright (C) 2019 by horizon.                                        *
 *   zhe01.zhang@horizon.cc                                                *
 *                                                                         *
 *   Diag communication header file.                                       *
 *	 version: v1.0                                                         *
 *                                                                         *
 ***************************************************************************/
#ifndef __DIAG_COMMUNICATION_H
#define __DIAG_COMMUNICATION_H

#if defined __linux__
#include <net/sock.h>
#include <net/netlink.h>
#endif
#include <diag.h>

#define NETLINK_DIAG 23
#define USER_PORT 100

#define MSG_WITHOUT_ENV		0
#define MSG_WITH_ENV		1

#define NET_PAYLOAD_SIZE 128
#define ENV_NETLINK_SIZE 168

#define NCF_IPC 1
#define CF_IPC  2

#define NCF_EVENT_INSTANCE 14
#define CF_EVENT_INSTANCE  13

#define NCF_EVENT_CHAN_ID  0
#define CF_EVENT_CHAN_ID   1

#define NCF_EVENT_BUF_SIZE 0x2000
#define CF_EVENT_BUF_SIZE  0x200

#define EVENT_IPC_SIZE 64
#define NCF_EVENT_IPC_NUM 32
#define CF_EVENT_IPC_NUM  2
#define IPC_INIT_OK 1
#define IPC_INIT_NOT_OK 0

#define FUSA_KERNEL_EVENT       (1U)
#define FUSA_DIAG_START         (2U)
#define FUSA_BIST_END           (3U)
#define FUSA_USER_EVENT         (4U)

#pragma pack(1)
struct diag_ipc_data {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_level;
    uint8_t event_status;
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint32_t fchm_fault_sequence;
    uint32_t sec;
    uint16_t msec;
    uint8_t payload[MAX_PAYLOAD_SIZE];
};

struct diag_event_ipcmsg {
    uint16_t msg_type;
    struct diag_ipc_data d_msg;
    uint32_t checksum;
};

struct common_ipcmsg {
    uint16_t msg_type;
    uint32_t checksum;
};

struct diag_start_ipcmsg {
    uint16_t msg_type;
    uint32_t checksum;
};

struct bist_end_ipcmsg {
    uint16_t msg_type;
    uint32_t checksum;
};

union fusa_ipcmsg {
    struct common_ipcmsg comm;
    struct diag_start_ipcmsg diag_start;
    struct bist_end_ipcmsg bist_end;
    struct diag_event_ipcmsg diag_event;
};
#pragma pack()

struct diag_msg_header {
    uint8_t msg_type;
    uint16_t msg_len;
    uint32_t checksum;
};

/* data part in struct diag_msg */
struct diag_msg_data {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t event_sta;                //event status
    uint32_t sec;                     // record occurrence_time of the event
    uint16_t msec;
    uint8_t event_level;
    uint16_t fchm_err_code;
    uint8_t payload[NET_PAYLOAD_SIZE];
    uint8_t env_len;
};

/*
 * message send from kernel space to user space
 */
struct diag_msg {
    struct diag_msg_header header;
    struct diag_msg_data data;
};

#define DIAG_MSG_SIZE sizeof(struct diag_msg)

extern int32_t diag_cf_event_ipc_send(struct diag_module_event *event);
extern int32_t diag_ncf_event_ipc_send(struct diag_module_event *event);
extern void diag_event_ipc_init(void);
#ifdef __linux__
extern void diag_event_ipc_deinit(void);
#endif
#endif
