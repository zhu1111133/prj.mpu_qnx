#ifndef __IPCF_FUNC_H__
#define __IPCF_FUNC_H__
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
#include <stdint.h>
#include <string>

void init_buf(uint32_t config_num);
void deinit_buf(uint32_t config_num);
int8_t writeCtl2shm();
int8_t parse_json(const char* json_file);
void print_monitor_status(void *arg);
void send_thread(void *arg);
void recv_thread(void *arg);

struct cmd_json{
    uint8_t config_num;
    uint8_t reserved[3];
    char chanName[64];
    uint8_t instanceID;
    uint8_t chanID;
    uint32_t cpu_send_size;
    uint32_t mcu_send_size;
    uint64_t cpu_send_num;
    uint64_t mcu_send_num;
    uint32_t send_delay;
    uint8_t test_per;
    uint8_t use_irq;
    uint8_t use_mdma;
    uint64_t cpu_recv_status;
    uint64_t mcu_recv_status;
    uint8_t coreID;
    uint8_t once_num;
    uint32_t mcu_sendTimeout;
};


struct thread_info{
    uint8_t pthreadID;
    ipcfhal_chan_t channel;
};





#ifdef __cplusplus
} //extern "C"
#endif

#endif
