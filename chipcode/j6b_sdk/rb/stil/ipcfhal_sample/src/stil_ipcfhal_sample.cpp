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

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

#define pr_fmt(fmt)		"[stil_ipcfhal_sample] " fmt

#define SMP_LEN				(1024)/**< sample send and recv data max length*/
#define SMP_TIMEOUT_VAL		(1000)/**< sample recv timeout value*/
#define SMP_USLEEP_1MS		(1000u)/**< sample sleep 1ms*/
#define SMP_USLEEP_10MS		(10000u)/**< sample sleep 10ms*/
#define SMP_USLEEP_100MS	(100000u)/**< sample sleep 10ms*/
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/
#define SMP_CFG_FILE		"stil_ipcfhal_sample_config.json"

// print macros
#define pr_raw(fmt, ...)	fprintf(stdout, fmt, ##__VA_ARGS__)
#define pr_info(fmt, ...)	fprintf(stdout, pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	fprintf(stderr, pr_fmt(fmt), ##__VA_ARGS__)

//globals
bool mode_send = false;
bool mode_rec = false;
bool stop_rec = false;
uint32_t loop_send = 1;
uint32_t timeout = 60;
char* data2send = "5354494c"; //STIL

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
	char* data;/**< data*/
	uint32_t sleep_time;/**< send period*/
	bool result;/**< thread running result*/
};

char* binaryToHex(const uint8_t* binaryData, size_t dataLength, char* hexString, size_t bufferSize) 
{
    if (bufferSize < (dataLength * 2 + 1)) {
        return nullptr;
    }

    const char hexChars[] = "0123456789abcdef";
    char* p = hexString;

    for (size_t i = 0; i < dataLength; ++i) {
        uint8_t byte = binaryData[i];
        *p++ = hexChars[byte >> 4];
        *p++ = hexChars[byte & 0x0F];
    }

    *p = '\0';  

    return hexString;
}

int hexCharToValue(char c)
{
    if (c >= '0' && c <= '9') 
	{
        return c - '0';
    }  
    if (c >= 'a' && c <= 'f') 
	{
        return c - 'a' + 10;
    }  
    if (c >= 'A' && c <= 'F') 
	{
        return c - 'A' + 10;
    } 

    return -1;
}

int hexToBinary(const char* hexString, uint8_t* binaryData, size_t bufferSize) 
{
    size_t hexLen = strlen(hexString);

    if (hexLen % 2 != 0) 
	{
        return -1;
    }

    size_t dataLength = hexLen / 2;
    if (bufferSize < dataLength) 
	{
        return -1;
    }

    for (size_t i = 0; i < dataLength; ++i) 
	{
        int high = hexCharToValue(hexString[i * 2]);
        int low = hexCharToValue(hexString[i * 2 + 1]);

        if (high == -1 || low == -1) {
            return -1;
        }
        binaryData[i] = (static_cast<uint8_t>(high) << 4) | static_cast<uint8_t>(low);
    }
    
    return dataLength;
}

static void *tx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	int32_t loop_cnt = 0;
	uint8_t data[SMP_LEN] = {0u};	// tx buffer
	char str[SMP_LEN] = {0u};		// str buffer
	uint8_t dataLen = 0;
	if (pth_arg == NULL) 
	{
		return NULL;
	}

	while (pth_arg->Is_Enable) 
	{
		loop_cnt++;
		// convert to uint8_t[]
		dataLen = hexToBinary(pth_arg->data, data, sizeof(data));
		ret = hb_ipcfhal_send(data, dataLen, &pth_arg->ch);
		if (ret != dataLen) 	// return data len
		{
			printf("[stil-ipcfhal-sample] Ins[%u]Ch[%u] Send failed: %d\n", pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->result = false;
		}
		else
		{
			printf("[stil-ipcfhal-sample] Ins[%u]Ch[%u] Data sent (cnt: %d): %s, length: %d\n", pth_arg->ch.instance, pth_arg->ch.id, loop_cnt, binaryToHex(data, ret, str, sizeof(str)), ret);		
		}
		
		if(loop_cnt >= loop_send)
		{
			pth_arg->Is_Enable = false;	// only send once!
		}
		
		usleep(pth_arg->sleep_time);
	}
	
	return NULL;
}

static void *rx_pthread(void *argv)
{
	int32_t ret = 0;
	struct th_arg_t *pth_arg = (struct th_arg_t *)argv;
	uint8_t data[SMP_LEN] = {0u};	// rx buffer
	int32_t timeout = SMP_TIMEOUT_VAL;
	uint32_t rx_cnt = 0u;

	char str[SMP_LEN] = {0u};	// str buffer

	if (pth_arg == NULL) 
	{
		return NULL;
	}

	while (pth_arg->Is_Enable) 
	{
		
		//memset(data, 0u, pth_arg->data_len);
		ret = hb_ipcfhal_recv(data, pth_arg->data_len, timeout, &pth_arg->ch);	
		if (ret != -IPCF_HAL_E_TIMEOUT && ret < 0)	// error
		{
			printf("[stil-ipcfhal-sample] Ins[%u]Ch[%u] Receive failed: %d\n", pth_arg->ch.instance, pth_arg->ch.id, ret);
			pth_arg->Is_Enable = false;
			pth_arg->result = false;
			break;
		}
		else if (ret > 0)	// receive
		{
			rx_cnt++;
			printf("[stil-ipcfhal-sample] Ins[%u]Ch[%u] Data received (cnt: %d): %s, length: %d\n", pth_arg->ch.instance, pth_arg->ch.id, rx_cnt, binaryToHex(data, ret, str, sizeof(str)), ret);
		} 
		else if (ret == -IPCF_HAL_E_TIMEOUT || ret == 0) 	// timeout
		{
			// do nothing
			printf("[stil-ipcfhal-sample] Ins[%u]Ch[%u] Receive timeout occurred!\n", pth_arg->ch.instance, pth_arg->ch.id);
		}

		usleep(SMP_USLEEP_1MS);
	}

	return NULL;
}

// usage
static void print_usage(void)
{
	pr_raw("Usage: %s [-S/-R/-d/-T/-h]\n", "stil-ipcfhal-sample");
	pr_raw("  -S 	send hex data (default: \"5354494c\")\n");
	pr_raw("  -d 	hex data to send (-d 001122ff)\n");
	pr_raw("  -l 	number of data transmissions (default: 1)\n");
	pr_raw("  -R 	start receiving data\n");
	pr_raw("  -T 	timeout for receiving data [s] (default: 60s)\n");
	pr_raw("  -h 	this help\n");
}

// parse options
static void parse_opts(int32_t argc, char *argv[])
{
	int32_t cmd_ret;
	const char short_options[] =
		"Sd:l:"
		"R"
		"T:"
		"h";
	
	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, NULL, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
			case 'S':
			mode_send = true;
			break;
		case 'd':
			if (strlen(optarg) == 0 || optarg[0] == '#')
			{
				pr_info("Provide hex data after -d!\n");
				exit(0);
			}
			else
			{
				data2send = optarg;
				pr_info("Data = %s\n", data2send);
			}
			break;
		case 'l':
			if (strlen(optarg) == 0 || optarg[0] == '#')
			{
				pr_info("Provide number of loops after -l!\n");
				exit(0);
			}
			else
			{
				loop_send = strtol(optarg, NULL, 0);
				pr_info("Number of loops = %d\n", loop_send);
			}
			break;	
		case 'R':
			mode_rec = true;
			break;
		case 'T':
			timeout = strtol(optarg, NULL, 0);
			pr_info("Timeout = %ds\n", timeout);
			break;
		case 'h':
			print_usage();
			exit(0);
			break;
		default:
			print_usage();
			break;
		}
	}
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
	pthread_t thread_id_send;
	pthread_t thread_id_rec;
	struct th_arg_t thread_arg_send;
	struct th_arg_t thread_arg_rec;
	ipcfhal_chan_t chn;
	char* chan_name = "cpu2mcu";

	thread_arg_send.result = true;
	thread_arg_rec.result = true;

	// parse options
	parse_opts(argc, argv);

	

	if(mode_send || mode_rec)
	{
		// get channel info
		ret = hb_ipcfhal_getchan_byjson(chan_name, &chn, json_path);
		if (ret < 0) {// return channel id
			printf("[stil-ipcfhal-sample] %s not found, ret %d\n", chan_name, ret);
			return ret;
		}

		// init channel
		ret = hb_ipcfhal_init(&chn);
		if (ret < 0) {
			printf("[stil-ipcfhal-sample] %s init failed, ret %d\n", chn.name, ret);
			hb_ipcfhal_deinit(&chn);
			return ret;
		}

		// config channel
		ret = hb_ipcfhal_config(&chn);
		if (ret < 0) {
			printf("[stil-ipcfhal-sample] %s config failed, ret %d\n", chn.name, ret);
			hb_ipcfhal_deinit(&chn);
			return ret;
		}
	}

	// set thread args
	// send
	if(mode_send)
	{	
		pr_info("[stil-ipcfhal-sample] Sending...\n");
		thread_arg_send.ch = chn;
		thread_arg_send.sleep_time = SMP_USLEEP_100MS;
		thread_arg_send.data_len = strlen(data2send);
		thread_arg_send.Is_Enable = true;
		thread_arg_send.data = data2send;
		thread_arg_send.result = true;
		(void)pthread_create(&thread_id_send, NULL, tx_pthread, &thread_arg_send);	
	}

	// receive
	if(mode_rec)
	{	
		pr_info("[stil-ipcfhal-sample] Receiving...\n");
		thread_arg_rec.ch = chn;
		thread_arg_rec.sleep_time = SMP_USLEEP_10MS;
		thread_arg_rec.data_len = SMP_LEN;
		thread_arg_rec.Is_Enable = true;
		thread_arg_rec.result = true;
		(void)pthread_create(&thread_id_rec, NULL, rx_pthread, &thread_arg_rec);	
	}

	// run thread(s)
	clock_gettime(CLOCK_MONOTONIC, &test_start_time);
	clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < timeout) 
	{
		sleep(SMP_SLEEP_1S);
		if ((mode_rec && thread_arg_rec.Is_Enable == false) || (mode_send && thread_arg_send.Is_Enable == false))	// wait for threads
		{
			break;
		}
		clock_gettime(CLOCK_MONOTONIC, &test_cur_time);
	}

	if(mode_send)
	{
		thread_arg_send.Is_Enable = false;	// stop thread
		usleep(SMP_USLEEP_10MS);
		pthread_detach(thread_id_send);
	}
	if(mode_rec)
	{
		thread_arg_rec.Is_Enable = false;	// stop thread
		usleep(SMP_USLEEP_10MS);
		pthread_detach(thread_id_rec);
	}
	
	if(mode_send || mode_rec)
	{
		(void)hb_ipcfhal_deinit(&chn);	// deinit channel
	}

	// return
	result = (result && thread_arg_send.result && thread_arg_rec.result);
	if (result == false) {
		printf("[stil-ipcfhal-sample] Running failed\n");
		return -1;
	} else {
		printf("[stil-ipcfhal-sample] Running success\n");
		return 0;
	}
}