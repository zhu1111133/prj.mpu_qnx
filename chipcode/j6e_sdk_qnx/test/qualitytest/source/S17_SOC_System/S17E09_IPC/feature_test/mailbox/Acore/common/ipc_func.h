#ifndef MY_HEADER_FILE_H
#define MY_HEADER_FILE_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdio.h>
#include <stdlib.h>
//#include "hb_ipc_interface.h"
#include "hb_ipcfhal_interface.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <hbmem.h>


#define MAX_QUEUE_SIZE 8

extern int32_t hb_cfg_timeout;
extern int32_t hb_trans_flags;
extern int32_t hb_mbox_id;
extern uint64_t hb_data_local_addr;
extern uint64_t hb_data_remote_addr;
extern int32_t hb_instance;
extern int32_t hb_chanId;
extern uint32_t hb_size;
extern uint32_t hb_chan_count;
extern uint8_t hb_lightCRC;
extern uint8_t hb_performance;


typedef struct ipcf_info_s{
        const char *chan_name;
        const char *json_file;
        int16_t size;
        uint32_t send_count;
        uint32_t instance;
        uint8_t lightcrc;
        hb_mem_common_buf_t send_buf[2];
        hb_mem_common_buf_t recv_buf[2];
        ipcfhal_chan_t channel;
}ipcf_info_t;
typedef struct callback_info_s{
        int32_t instance;
        int32_t chan_id;
        uint8_t *ptr;
        uint64_t size;
}callback_info_t;
typedef struct {
    callback_info_t data[MAX_QUEUE_SIZE];
    int front, rear;
} FIFOQueue;

typedef enum {
    SYS_BUSY = 0U,
    CPU_PREPARE_OK = 0xA1U,
    MCU_PREPARE_OK = 0xA2U,
    MCU_START_TRANSFER = 0xA3U,
    CPU_START_TRANSFER = 0xA4U,

    CPU_SEND_RANDAM_START = 0xB1U,
    CPU_SEND_START = 0xB2U,
    CPU_SEND_END = 0xB3U,
    CPU_RECV_START = 0xB4U,
    CPU_RECV_END = 0xB5U,

    MCU_SEND_RANDAM_START = 0xC1U,
    MCU_SEND_START = 0xC2U,
    MCU_SEND_END   = 0xC3U,
    MCU_RECV_START = 0xC4U,
    MCU_RECV_END   = 0xC5U,
    MCU_SEND_FAIL  = 0xC6U,
}Sync_Status;

typedef struct Shm_Ctrl_Struct{
    uint32_t mcu_status;
    uint32_t cpu_status[20];
    uint32_t mcu_recv_status;
    uint32_t cpu_recv_status;
    uint32_t mcu_chan_send_status[20][8];
    uint32_t mcu_chan_recv_status[20][8];
    uint32_t cpu_chan_send_status[20][8];
    uint32_t cpu_chan_recv_status[20][8];
    uint32_t cpu_chan_recv_end_status[20][8];
}Shm_Ctrl_t;
extern Shm_Ctrl_t *shm_ctrl;


extern uint8_t stop_flag;

void initQueue(FIFOQueue* queue);
bool isQueueEmpty(FIFOQueue* queue);
bool isQueueFull(FIFOQueue* queue);
void enqueue(FIFOQueue* queue, callback_info_t item);
callback_info_t dequeue(FIFOQueue* queue);

long getcurrentTime();
timespec phc_open(const char *phc);
void writeCurTimeToBuf(uint8_t *buf, timespec tv);
timespec readCurTimeFromBuf(uint8_t *buf);
int32_t get_performance_time(timespec tv1, timespec tv2);
void send_rollingCounter_CRC(uint8_t *buf, size_t size, uint8_t rollingCnt);
int32_t check_recv_crc(uint8_t *buf, size_t size);
void set_send_crc(uint8_t *buf, size_t size);
// int32_t recv_processData(FIFOQueue* queue, int32_t instance);
// void data_chan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);
// void data_chan_rx_cb_delay(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);
// void tx_pthread(void *argv);
// void rx_pthread(void *argv);
// int32_t require_send(int32_t instance, int32_t chanId, uint64_t size, uint32_t send_num);
// void open_require_send_thread(void *arg);
// void open_recv_thread(void *arg);
// void require_send_thread(void *arg);
// void open_require_send_performance(int32_t instance, int32_t chanId, ipc_instance_cfg* cfg, uint64_t size);
// void send_end(int32_t instance, int32_t chanId);

//ipcf
void ipcf_send_recv_func(ipcf_info_t ipcfinfo);
void ipcf_send_func(ipcf_info_t ipcfinfo);
void ipcf_send_lightCRC_func(ipcf_info_t ipcfinfo);
void ipcf_recv_func(ipcf_info_t ipcfinfo);
void ipcf_send_func_thread(void *arg);
void ipcf_send_rollingCRC_thread(void *arg);
void ipcf_send_end(ipcf_info_t ipcfinfo);
void ipcf_send_func_bychan(ipcf_info_t ipcfinfo);
void ipcf_loop_recv_func(ipcf_info_t ipcfinfo, int16_t recv_count);
void ipcf_recv_func_thread(void *arg);
void ipcf_recv_rollingCRC_thread(void *arg);

void clear_crc_result();
void print_crc_result(uint32_t instance);

void stability_ipcf_recv_thread(void *arg);
void stability_ipcf_send_thread(void *arg);
void custmer_ipcf_recv_thread(void *arg);
void custmer_ipcf_send_thread(void *arg);
void init_ipcf_channel(ipcfhal_chan_t channel, ipcf_info_t ipcfinfo_thread);
void print_monitor_status(void *arg);
void tx_pthread(void *argv);
void rx_pthread(void *argv);


uint8_t map_pyaddr();
#ifdef __cplusplus
} //extern "C"
#endif

#endif
