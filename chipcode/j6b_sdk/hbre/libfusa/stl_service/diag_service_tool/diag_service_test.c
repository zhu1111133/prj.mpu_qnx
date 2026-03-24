//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "logging.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define SMP_CHAN_ID                     (0)/**< sample channel id*/
#define SMP_CHAN_FIFO_SIZE              (64000)/**< sample channel fifo size*/
#define SMP_CHAN_FIFO_TYPE              (0)/**< sample channel fifo size*/
#define SMP_CHAN_PKG_SIZE_MAX           (4096u)/**< sample channel pkg size max*/
#define SMP_CHAN_NAME                   "diag-service"/**< sample channel device name*/
#define SMP_CHAN_DEV_PATH               "/dev/ipcdrv"/**< sample channel device path*/
#define SMP_CHAN_DEV_NAME               "ipcdrv"/**< sample channel device name*/
#define SMP_CHAN_TX_RX_LEN              (32)/**< sample channel send and recv data len*/
#define SMP_CHAN_TX_RX_CNT              (5)/**< sample channel send and recv data count*/
#define SMP_CHAN_RX_TIMEOUT             (1000)/**< sample channel recv timeout*/

#pragma pack(1)
struct SpiSingleFaultMsg {
    uint16_t module_id;
    uint16_t event_id;
    uint8_t reserve_0;
    uint8_t event_status;
    uint16_t err_code;
    uint16_t sum_check;
    uint16_t reserve_1;
    uint32_t time_s;
    uint16_t time_ms;
    uint32_t payload;
    uint16_t reserve_2;
};
#pragma pack()

static uint64_t send_cnt = 0;
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Static variables------------------------------*/
/******************************************************************************/
/* 1. Define the user group information structure */
static struct IPCFHAL_Channel G_CHANNEL;

/* enable or disable pthread */
static bool Is_Enable = false;
/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
/******************************************************************************/
/*---------------------------Static Function----------------------------------*/
/******************************************************************************/
/**
 * @brief routine handler of singals
 * @param[in] signo: signal number.
 * @return null.
 */
static void service_sig_routine(int signo)
{
        if (signo == SIGINT) {
                Is_Enable = false;
                HorizonHal_IPCF_Deinit(&G_CHANNEL);
                sleep(1);
                exit(0);
        }
        return;
}

static void *send_pthread(void *argv)
{
        int ret = 0;
        uint64_t state = 0;
        uint64_t tx_cnt = 0;
        struct SpiSingleFaultMsg send_msg = {
            .module_id = 1,
            .event_id = 1,
            .reserve_0 = 0,
            .event_status = 1,
            .err_code = 1,
            .sum_check = 1,
            .reserve_1 =2,
            .time_s = 20,
            .time_ms = 23,
            .payload = 3,
            .reserve_2 = 4,
            };
        while (1) {
                if (Is_Enable) {
                        tx_cnt++;
                        ret = HorizonHal_IPCF_Send((const uint8_t *)&send_msg, sizeof(struct SpiSingleFaultMsg), &G_CHANNEL);
                        if (ret < 0) {
                                pr_err("[Diag-service] ERROR: user send failed: %d\n", ret);
                                return NULL;
                        }
                        if (tx_cnt >= send_cnt) {
                                pr_info("[Diag-service] INFO: user send success, tx_cnt %ld\n", tx_cnt);
                                return NULL;
                        }
                        //sleep(1);
                } else {
                        state++;
                        if (state >= send_cnt)
                                break;
                        //sleep(1);
                }
        }
        return NULL;
}
#if 0
static void *recv_pthread(void *argv) {
        int ret = 0;
        int state = 0;
        int i = 0;
        uint64_t rx_cnt = 0, rx_timeout_cnt = 0;
        uint8_t rxdata[SMP_CHAN_TX_RX_LEN] = {0};

        while (1) {
                if (Is_Enable) {
                        rx_cnt++;
                        ret = HorizonHal_IPCF_Recv(&rxdata[0], SMP_CHAN_TX_RX_LEN,
                                                SMP_CHAN_RX_TIMEOUT, &G_CHANNEL);
                        if (ret < 0) {  // negative return but is not timeout
                                if (ret !=-IPCF_HAL_E_TIMEOUT) {
                                        pr_err("[TEST] ERROR: user recv failed: %d\n", ret);
                                        return NULL;
                                } else {
                                        rx_timeout_cnt++;
                                        if (rx_cnt >= send_cnt) {
                                                pr_warn("[TEST] WARN: user recv timeout, "
                                                        "rx_cnt %ld timeout %ld\n",
                                                        rx_cnt, rx_timeout_cnt);
                                                return NULL;
                                        }
                                }
                        } else {
                                if (rx_cnt >= send_cnt) {
                                        pr_info("[TEST] INFO: user recv success, "
                                                "rx_cnt %ld timeout %ld ret: %d\n",
                                                rx_cnt, rx_timeout_cnt, ret);
                                        return NULL;
                                }
                                for (i = 0; i < SMP_CHAN_TX_RX_LEN; i++) {
                                        pr_info("[TEST] INFO: user recv success, "
                                                "data[%d]: %x, cnt: %ld, ret: %d\n",
                                                i, rxdata[i], rx_cnt, ret);
                                }
                        }
                } else {
                        state++;
                        if (state > send_cnt)
                                break;
                        usleep(1);
                }
        }

        return NULL;
}
#endif

int main(int argc, char *argv[])
{
        int ret = 0;
        pthread_t tid_send = 0;
//      pthread_t tid_recv = 0;

        if (argc < 2) {
            pr_err("diag_service_test argc wrong!\n");
            return -1;
        }
        send_cnt = (uint64_t)atoi(argv[1]);
        /* register signal SIGINT routine handler, such as ctrl+c */
        signal(SIGINT, service_sig_routine);

        /* config channel info*/
        G_CHANNEL.instance = 9;
        G_CHANNEL.id = SMP_CHAN_ID;
        G_CHANNEL.fifo_size = SMP_CHAN_FIFO_SIZE;
        G_CHANNEL.fifo_type = SMP_CHAN_FIFO_TYPE;
        G_CHANNEL.ipcf_hal.pkg_size_max = SMP_CHAN_PKG_SIZE_MAX;
        memcpy(G_CHANNEL.name, SMP_CHAN_NAME, sizeof(SMP_CHAN_NAME));
        memcpy(G_CHANNEL.ipcf_dev.dev_path, SMP_CHAN_DEV_PATH, sizeof(SMP_CHAN_DEV_PATH));
        memcpy(G_CHANNEL.ipcf_dev.dev_name, SMP_CHAN_DEV_NAME, sizeof(SMP_CHAN_DEV_NAME));

        ret = HorizonHal_IPCF_Init(&G_CHANNEL);// Init API
        if (ret < 0) {
                pr_err("%s channel init failed, ret %d\n", G_CHANNEL.name, ret);
                return ret;
        }
        ret = HorizonHal_IPCF_Config(&G_CHANNEL);// set the config info
        if (ret < 0) {
                pr_err("%s channel config failed, ret %d\n", G_CHANNEL.name, ret);
                return ret;
        }
        pr_info("user channel Init and config success.\n");
        if (!pthread_create(&tid_send, NULL, send_pthread, NULL))
                ret = pthread_setname_np(tid_send, "ipcf-send");
        else
                goto create_err;
//        if (!pthread_create(&tid_recv, NULL, recv_pthread, NULL))
//                ret = pthread_setname_np(tid_recv, "ipcf-recv");
//        else
//                goto create_err;
        Is_Enable = true;
        while (1) {
                if (!Is_Enable)
                        break;
                sleep(1);
        }

create_err:
        // Deinit API
        Is_Enable = false;
        HorizonHal_IPCF_Deinit(&G_CHANNEL);
        sleep(1);

        return 0;
}
