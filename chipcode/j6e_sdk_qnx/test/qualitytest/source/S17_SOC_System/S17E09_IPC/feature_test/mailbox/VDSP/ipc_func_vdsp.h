#ifndef MY_HEADER_FILE_H
#define MY_HEADER_FILE_H

#include <stdio.h>
#include <stdlib.h>
#include "hb_ipc_interface.h"

#define MAX_QUEUE_SIZE 8

typedef struct callback_info_s{
        int32_t instance;
        int32_t chan_id;
        uint8_t *ptr;
        uint64_t size;
}callback_info_t;

void data_chan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);
void data_tenchan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);
int32_t vdsp_Ipc_Send_Func(int32_t instance, int32_t chanId, struct ipc_instance_cfg* cfg, uint64_t size, uint32_t send_num);
void vdsp_Recv_poll_Func(int32_t instance, struct ipc_instance_cfg* cfg);
void vdsp_Ipc_Recv_Func(int32_t instance, struct ipc_instance_cfg* cfg);
void ipcf_send_recv_func(struct ipcf_info_t ipcfinfo);

#endif
