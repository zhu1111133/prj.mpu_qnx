/*************************************************************************
 *		     COPYRIGHT NOTICE
 *	    Copyright 2024-2024, Horizon Robotics Co., Ltd.
 *		   All rights reserved.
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
#define SMP_4KB_LEN		(4096)/**< sample recv data length*/
#define SMP_TIMEOUT_VAL		(10000)/**< sample recv timeout value*/
#define SMP_RUN_TIME		(1u)/**< sample running times*/
#define SMP_KEYLENGTH		(32u)/**< sample key length*/
#define SMP_KEYLENGTH_MAX	(32u)/**< sample key length max*/
#define SMP_CRC_TABLE		(256)/**< sample crc table size*/

/*ipcfhal channel info*/
#define SMP_INS_ID		(8)/**< sample instance id*/
#define SMP_CHAN_ID		(7)/**< sample channel id*/
#define SMP_CHAN_FIFO_SIZE	(64000)/**< sample channel fifo size*/
#define SMP_CHAN_FIFO_TYPE	(0)/**< sample channel fifo size*/
#define SMP_CHAN_PKG_SIZE_MAX	(4096u)/**< sample channel pkg size max*/
#define SMP_CHAN_NAME		"key-store-sample"/**< sample channel name*/
#define SMP_CHAN_DEV_PATH	"/dev/ipcdrv"/**< sample channel device path*/
#define SMP_CHAN_DEV_NAME	"ipcdrv"/**< sample channel device name*/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
typedef struct keydata_s {
	uint8_t keyid;
	uint8_t keylength;
	uint8_t keydata[SMP_KEYLENGTH_MAX];
	uint16_t crcval;
} keydata_t;

/******************************************************************************/
/*---------------------------- Local Function -------------------------------*/
/******************************************************************************/
static ipcfhal_chan_t G_CHANNEL;

static uint16_t const crc16_table[SMP_CRC_TABLE] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /* PRQA S 2850 */
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /* PRQA S 2850 */
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /* PRQA S 2850 */
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /* PRQA S 2850 */
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /* PRQA S 2850 */
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /* PRQA S 2850 */
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /* PRQA S 2850 */
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /* PRQA S 2850 */
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /* PRQA S 2850 */
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /* PRQA S 2850 */
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /* PRQA S 2850 */
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /* PRQA S 2850 */
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /* PRQA S 2850 */
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /* PRQA S 2850 */
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /* PRQA S 2850 */
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /* PRQA S 2850 */
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /* PRQA S 2850 */
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /* PRQA S 2850 */
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /* PRQA S 2850 */
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /* PRQA S 2850 */
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /* PRQA S 2850 */
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /* PRQA S 2850 */
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /* PRQA S 2850 */
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /* PRQA S 2850 */
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /* PRQA S 2850 */
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /* PRQA S 2850 */
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /* PRQA S 2850 */
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /* PRQA S 2850 */
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /* PRQA S 2850 */
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /* PRQA S 2850 */
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /* PRQA S 2850 */
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /* PRQA S 2850 */
};

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & 0xff) ^ (data[i] & 0xff)); /* PRQA S 1861, 4542, 4434, 4543, 4532, 1851 */
		result = ((result >> 8) & 0xff) ^ (uint16_t)crc16_table[tableno]; /* PRQA S 1861, 4542, 4434 */
	}

	return result;
}

static void service_sig_routine(int signo)
{
	if (signo == SIGINT) {
		(void)hb_ipcfhal_deinit(&G_CHANNEL);
		exit(0);
	}
}

static int32_t ipcfhal_channel_init(ipcfhal_chan_t *channel)
{
	int32_t ret = 0;

	/* config channel info*/
	channel->instance = SMP_INS_ID;
	channel->id = SMP_CHAN_ID;
	channel->fifo_size = SMP_CHAN_FIFO_SIZE;
	channel->fifo_type = SMP_CHAN_FIFO_TYPE;
	channel->ipcf_hal.pkg_size_max = SMP_CHAN_PKG_SIZE_MAX;
	memcpy(channel->name, SMP_CHAN_NAME, sizeof(SMP_CHAN_NAME));
	memcpy(channel->ipcf_dev.dev_path, SMP_CHAN_DEV_PATH, sizeof(SMP_CHAN_DEV_PATH));
	memcpy(channel->ipcf_dev.dev_name, SMP_CHAN_DEV_NAME, sizeof(SMP_CHAN_DEV_NAME));

	ret = hb_ipcfhal_init(channel);
	if (ret < 0) {
		printf("[%s] channel init failed, ret %d\n",
			channel->name, ret);
		return ret;
	}

	ret = hb_ipcfhal_config(channel);
	if (ret < 0) {
		printf("%s channel config failed, ret %d\n",
				channel->name, ret);
		(void)hb_ipcfhal_deinit(channel);
		return ret;
	}

	return ret;
}

static void msg_cfg(uint8_t keyid, keydata_t *keymsg)
{
	srand(time(NULL));
	keymsg->keyid = keyid;
	keymsg->keylength = SMP_KEYLENGTH;
	for (uint8_t j = 0; j < SMP_KEYLENGTH; j++) {
		keymsg->keydata[j] = (uint8_t)(rand() % 256);
	}
	keymsg->crcval = crc16((uint8_t *)keymsg,
				sizeof(keymsg->keyid) +
				sizeof(keymsg->keylength) +
				sizeof(keymsg->keydata));
}

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
int32_t main(int32_t argc, char *argv[])
{
	int32_t ret = 0;
	keydata_t keymsg;
	uint8_t ackmsg[SMP_4KB_LEN];

	/* register signal SIGINT routine handler, such as ctrl+c */
	signal(SIGINT, service_sig_routine);
	ret = ipcfhal_channel_init(&G_CHANNEL);
	if (ret < 0) {
		printf("[%s] ipcfhal channel init failed, ret %d\n",
				G_CHANNEL.name, ret);
		return ret;
	}

	for (uint8_t i = 0u; i < SMP_RUN_TIME; ++i) {
		msg_cfg(i, &keymsg);
		ret = hb_ipcfhal_send((uint8_t *)&keymsg, sizeof(keymsg), &G_CHANNEL);
		if (ret < 0) {
			printf("[%s] channel send failed, ret %d\n",
					G_CHANNEL.name, ret);
			goto err_deinit;
		}

		ret = hb_ipcfhal_recv(ackmsg, SMP_4KB_LEN,
				SMP_TIMEOUT_VAL, &G_CHANNEL);
		if (ret < 0) {
			printf("[%s] channel recv failed, ret %d\n",
					G_CHANNEL.name, ret);
			goto err_deinit;
		}
		if (strncmp((const char*)ackmsg, "succ", sizeof("succ")) != 0) {
			ret = -1;
			printf("[%s] channel key store failed, ret %d\n",
					G_CHANNEL.name, ret);
			goto err_deinit;
		}
	}
err_deinit:
	(void)hb_ipcfhal_deinit(&G_CHANNEL);
	if (ret < 0) {
		printf("[%s] key store sample running failed, ret %d\n",
					G_CHANNEL.name, ret);
		return -1;
	} else {
		printf("[%s] key store sample running success\n",
					G_CHANNEL.name);
		return 0;
	}
}
