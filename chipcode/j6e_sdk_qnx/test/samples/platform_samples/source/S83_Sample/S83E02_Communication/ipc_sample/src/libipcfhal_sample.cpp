/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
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

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
extern "C"
{
#include "hobot_clock_hal.h"
}
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define SMP_4KB_LEN			(4096)/**< sample send and recv data length*/
#define SMP_TIMEOUT_VAL		(1000)/**< sample recv timeout value*/
#define SMP_USLEEP_1MS		(1000u)/**< sample sleep 1ms*/
#define SMP_USLEEP_10MS		(10000u)/**< sample sleep 10ms*/
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/
#define SMP_RUN_TIME		(10l)/**< sample run time, unit: s*/
#define SMP_100CNT			(100u)/**< sample 100 counts*/
#define SMP_CHAN_NUM		(8)/**< sample channel number*/
#define SMP_THREAD_NUM		(SMP_CHAN_NUM * 2)/**< sample thread number*/
#define SMP_ROLL_POS		(4)/**< sample rolling count position*/
#define SMP_CFG_FILE		"ipcfhal_sample_config.json"
#define SMP_TIME_POS		(8)

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
void *send_pthread(void *argv);
void *recv_pthread(void *argv);

/******************************************************************************/
/*---------------------------- Local Function -------------------------------*/
/******************************************************************************/
/*thread arg*/
struct th_arg_t {
	ipcfhal_chan_t ch;/**< ipcfhal channel*/
	bool Is_Enable;/**< thread status*/
	uint32_t data_len;/**< send data length*/
	uint32_t sleep_time;/**< send period*/
	bool result;/**< thread running result*/
};

static void *tx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t tx_data[SMP_4KB_LEN] = {0u};
	uint32_t *tx_cnt = NULL, fail_cnt = 0u;
	uint32_t *rtc_val = NULL;

	timesyncClock rtc_clock;/* rtc clcok */
	struct timespec rtc_ts; /* snapshot time */
	struct timespec rtc_current_time;/* current time */

	if (pth_arg == NULL) {
		return NULL;
	}

	ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        printf("Open rtc clock failed\n");
        return NULL;
    }
    printf("Open rtc clock succeed\n");

	memset(&rtc_current_time, 0, sizeof(rtc_current_time));
	ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time);
	if (ret < 0) {
		printf("Get rtc clock current time failed\n");
		return NULL;
	}
	printf("Get rtc clock current time succeed: sec = %ld, nsec = %ld\n", 
		rtc_current_time.tv_sec, rtc_current_time.tv_nsec);

	tx_cnt = (uint32_t *)(&tx_data[SMP_ROLL_POS]);
	rtc_val = (uint32_t *)(&tx_data[SMP_TIME_POS]);

	while (pth_arg->Is_Enable) {
		/*tx*/
		(*tx_cnt)++;/*rolling count*/

		/*rtc for checking latency*/
		memset(&rtc_clock, 0, sizeof(rtc_clock));
		ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time);
		if (ret < 0) {
			printf("Get rtc clock current time failed\n");
			memset(&rtc_current_time, 0, sizeof(rtc_current_time));
		}

		*rtc_val = (uint32_t)rtc_current_time.tv_sec;/*snapshot time sec*/
		*(rtc_val + 1) = (uint32_t)rtc_current_time.tv_nsec;/*snapshot time nsec*/
		
		ret = hb_ipcfhal_send(tx_data, pth_arg->data_len, &pth_arg->ch);
		if (ret != (int32_t)pth_arg->data_len) {/*return data_len*/
			printf("Ins[%u]Ch[%u]TxCnt[%u] send failed, ret %d\n",
				pth_arg->ch.instance, pth_arg->ch.id, *tx_cnt, ret);
				fail_cnt++;
				pth_arg->result = false;
			}
			
		if ((*tx_cnt) % SMP_100CNT == 0u) {//100count log
			printf("\tIns[%u]Ch[%u]\tTxCnt[%u]TxFailCnt[%u] at time: sec = %ld, nsec = %ld\t-------\n",
				pth_arg->ch.instance, pth_arg->ch.id, *tx_cnt, fail_cnt,
				rtc_current_time.tv_sec, rtc_current_time.tv_nsec);
		}
		usleep(pth_arg->sleep_time);
	}

	timesyncCloseClock(&rtc_clock);

	printf("[SampleEnd]Ins[%u]Ch[%u]TxCnt[%u]TxFailCnt[%u]\n",
		pth_arg->ch.instance, pth_arg->ch.id, *tx_cnt, fail_cnt);

	return NULL;
}

static void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t data[SMP_4KB_LEN] = {0u};
	int32_t timeout = SMP_TIMEOUT_VAL;
	uint32_t rx_cnt = 0u;
	uint32_t roll_cnt = 0u;
	uint32_t roll_cnt_offset = 0u;

	if (pth_arg == NULL) {
		return NULL;
	}

	while (pth_arg->Is_Enable) {
		memset(data, 0u, pth_arg->data_len);
		ret = hb_ipcfhal_recv(data, SMP_4KB_LEN, timeout, &pth_arg->ch);
		if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0) {
			printf("Ins[%u]Ch[%u] recv failed: %d\n",
				pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->Is_Enable = false;
			pth_arg->result = false;
			break;
		}

		if (ret >= 0) {
			rx_cnt++;
			if (rx_cnt == 1u) {//first frame data
				roll_cnt = *((uint32_t *)(&data[SMP_ROLL_POS])) - 1u;
				roll_cnt_offset = *((uint32_t *)(&data[SMP_ROLL_POS])) - 1u;
			}

			// if ((roll_cnt + 1u) != *((uint32_t *)(&data[SMP_ROLL_POS]))) {//rolling count
			// 	printf("Ins[%u]Ch[%u]Id[0] user recv data check failed,\n\
			// 		pre_cnt[%u] cur_cnt[%u]\n",
			// 		pth_arg->ch.instance, pth_arg->ch.id,
			// 		roll_cnt - roll_cnt_offset,
			// 		*((uint32_t *)(&data[SMP_ROLL_POS])) - roll_cnt_offset);
			// 		pth_arg->result = false;
			// }

			if (rx_cnt % SMP_100CNT == 0u) {//100count log
				printf("\tIns[%u]Ch[%u]\t\t\t\t-------\tRxCnt[%u]RxRollCnt[%u]\n",
					pth_arg->ch.instance, pth_arg->ch.id, rx_cnt, roll_cnt + 1u - roll_cnt_offset);
			}
			roll_cnt = *((uint32_t *)(&data[SMP_ROLL_POS]));
		} else if (ret == -IPCF_HAL_E_TIMEOUT) {
			pth_arg->result = false;
		}

		usleep(SMP_USLEEP_1MS);
	}
	printf("[SampleEnd]Ins[%u]Ch[%u]RxCnt[%u]RxRollCnt[%u]\n",
		pth_arg->ch.instance, pth_arg->ch.id, rx_cnt, roll_cnt - roll_cnt_offset);

	return NULL;
}

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
int main(int argc, char *argv[])
{
	const char *json_path = SMP_CFG_FILE;
	struct timespec test_start_time, test_cur_time;
	int32_t ret = 0;
	bool result = true;
	pthread_t thread_tid[SMP_THREAD_NUM];
	struct th_arg_t thread_arg[SMP_CHAN_NUM];
	const char *chan_name[SMP_CHAN_NUM] = {
		"cpu2mcu_ins0ch0",
		"cpu2mcu_ins0ch1",
		"cpu2mcu_ins0ch2",
		"cpu2mcu_ins0ch3",
		"cpu2mcu_ins0ch4",
		"cpu2mcu_ins0ch5",
		"cpu2mcu_ins0ch6",
		"cpu2mcu_ins0ch7",
	};

	for (int32_t i = 0; i < SMP_CHAN_NUM; i++) {
		/*step1: get channel info by json file*/
		ret = hb_ipcfhal_getchan_byjson(chan_name[i], &thread_arg[i].ch, json_path);
		if (ret < 0) {/* return channel id*/
			printf("%s not found, ret %d\n", chan_name[i], ret);
			return ret;
		}

		/*step2: init channel*/
		ret = hb_ipcfhal_init(&thread_arg[i].ch);
		if (ret < 0) {
			printf("%s init failed, ret %d\n", thread_arg[i].ch.name, ret);
			for (int32_t j = 0; j < i; j++) {
				hb_ipcfhal_deinit(&thread_arg[j].ch);
			}
			return ret;
		}

		/*step3: config channel*/
		ret = hb_ipcfhal_config(&thread_arg[i].ch);
		if (ret < 0) {
			printf("%s config failed, ret %d\n", thread_arg[i].ch.name, ret);
			for (int32_t j = 0; j <= i; j++) {
				hb_ipcfhal_deinit(&thread_arg[j].ch);
			}
			return ret;
		}

		/*step4: set thread arg*/
		thread_arg[i].sleep_time = SMP_USLEEP_10MS;
		thread_arg[i].data_len = SMP_4KB_LEN;
		thread_arg[i].Is_Enable = true;
		thread_arg[i].result = true;
		(void)pthread_create(&thread_tid[i], NULL, tx_pthread, &thread_arg[i]);
		(void)pthread_create(&thread_tid[i+1], NULL, rx_pthread, &thread_arg[i]);
	}

	/*step5: run send and recv thread*/
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < SMP_RUN_TIME) {
		for (int32_t i = 0; i < SMP_CHAN_NUM; i++) {
			if (thread_arg[i].Is_Enable == false) {
				break;
			}
		}
		sleep(SMP_SLEEP_1S);
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	/*step6: deinit channel*/
	for (int32_t i = 0; i < SMP_CHAN_NUM; i++) {
		thread_arg[i].Is_Enable = false;//stop thread
		usleep(SMP_USLEEP_10MS);
		pthread_detach(thread_tid[i]);
		pthread_detach(thread_tid[i+1]);
		(void)hb_ipcfhal_deinit(&thread_arg[i].ch);

		result = (result && thread_arg[i].result);
	}

	if (result == false) {
		printf("[ipc-sample] ipc sample running failed\n");
		return -1;
	} else {
		printf("[ipc-sample] ipc sample running success\n");
		return 0;
	}
}