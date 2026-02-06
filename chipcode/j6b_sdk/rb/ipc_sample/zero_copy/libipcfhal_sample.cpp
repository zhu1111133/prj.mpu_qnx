/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/time.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>

#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define SMP_1KB_LEN		(1024)/**< sample shm block buf size, unit: Bytes*/
#define SMP_MPU_SHM_BASE	(0x42000000)/**< MPU WR, MCU R*/
#define SMP_MCU_SHM_BASE	(0x41B00000)/**< MCU WR, MPU R*/
#define SMP_SHM_SIZE		(0x100000)/**< MPU or MCU share memory size, unit: Bytes*/
#define SMP_CHAN_NAME		"cpu2mcu_ins0ch0"/**< sample channel name*/
#define SMP_CFG_FILE	"ipcfhal_sample_config.json"

/******************************************************************************/
/*---------------------------- Local Function -------------------------------*/
/******************************************************************************/
int32_t enable_ipcfhal_channel(ipcfhal_chan_t *hd)
{
	int32_t ret = 0;

	ret = hb_ipcfhal_getchan_byjson(SMP_CHAN_NAME, hd, SMP_CFG_FILE);
	if (ret < 0) {/* return channel id*/
		printf("%s not found, ret %d\n", SMP_CHAN_NAME, ret);
		return ret;
	}

	ret = hb_ipcfhal_init(hd);
	if (ret < 0) {
		printf("%s init failed, ret %d\n", SMP_CHAN_NAME, ret);
		return ret;
	}

	ret = hb_ipcfhal_config(hd);
	if (ret < 0) {
		printf("%s config failed, ret %d\n", SMP_CHAN_NAME, ret);
		hb_ipcfhal_deinit(hd);
		return ret;
	}

	return 0;
}

void disable_ipcfhal_channel(ipcfhal_chan_t *hd)
{
	hb_ipcfhal_deinit(hd);
}

uint8_t get_checksum(uint8_t *data, uint32_t length)
{
	uint8_t checksum = 0;

	for (uint32_t i = 0; i < length; ++i) {
		checksum += data[i];
	}

	return checksum;
}

void write_data_to_mpu_shm(uint8_t *mpu_addr, uint32_t buf_id)
{
	memcpy(mpu_addr, &buf_id, sizeof(uint32_t));
	mpu_addr[SMP_1KB_LEN / 2] = 0xA5;
	mpu_addr[SMP_1KB_LEN - 1] = get_checksum(mpu_addr, SMP_1KB_LEN - 2);
}

int32_t read_data_from_mcu_shm(uint8_t *mcu_base, uint32_t rx_data[2], uint32_t buf_id)
{
	uint8_t *mcu_addr;
	uint8_t checksum = 0;

	printf("mpu recv info from mcu: buf_id[%u] buf_addr[0x%x] buf_size[%u]\n",
		buf_id, rx_data[0], rx_data[1]);
	if (rx_data[0] < SMP_MCU_SHM_BASE ||
	    rx_data[0] + rx_data[1] > SMP_MCU_SHM_BASE + SMP_SHM_SIZE) {
		printf("recv mcu shm address invalid, buf_id %d\n", buf_id);
		return -1;
	}

	mcu_addr = rx_data[0] - SMP_MCU_SHM_BASE + mcu_base;
	checksum = get_checksum(mcu_addr, rx_data[1] - 2);
	if (memcmp(mcu_addr, &buf_id, sizeof(uint32_t)) != 0 ||
	    mcu_addr[rx_data[1] / 2] != 0xA5 ||
	    mcu_addr[rx_data[1] - 1] != checksum) {
		printf("mcu shm data no match, buf_id %d\n", buf_id);
		return -1;
	}

	return 0;
}

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
int main(int argc, char *argv[])
{
	int32_t ret = 0;
	int32_t timeout = 1000;//ms
	uint8_t *mpu_virt_base, *mcu_virt_base;
	ipcfhal_chan_t handle;/**< ipcfhal channel*/
	uint32_t tx_data[2], rx_data[2];
	uint32_t data_size = 8u;

	/*step1: mmap mpu share memory*/
	mpu_virt_base = (uint8_t *)mmap_device_memory(NULL,
					SMP_SHM_SIZE,
					PROT_READ | PROT_WRITE | PROT_NOCACHE,
					MAP_SHARED,
					SMP_MPU_SHM_BASE);
	if (mpu_virt_base == MAP_FAILED) {
		printf("mpu_virt_base mmap failed\n");
		return -1;
	}

	/*step2: mmap mcu share memory*/
	mcu_virt_base = (uint8_t *)mmap_device_memory(NULL,
					SMP_SHM_SIZE,
					PROT_READ | PROT_NOCACHE,
					MAP_SHARED,
					SMP_MCU_SHM_BASE);
	if (mcu_virt_base == MAP_FAILED) {
		printf("mcu_virt_base mmap failed\n");
		munmap(mpu_virt_base, SMP_SHM_SIZE);
		return -1;
	}

	/*step3: enable ipcfhal channel*/
	ret = enable_ipcfhal_channel(&handle);
	if (ret < 0) {
		printf("enable_ipcfhal_channel failed, ret %d\n", ret);
		return ret;
	}

	for (uint32_t buf_id = 0; buf_id < SMP_SHM_SIZE / SMP_1KB_LEN; buf_id++) {
		/*step4: write data to mpu share memory*/
		write_data_to_mpu_shm(buf_id * SMP_1KB_LEN + mpu_virt_base, buf_id);

		/*step5: send mpu address and size to mcu*/
		tx_data[0] = buf_id * SMP_1KB_LEN + SMP_MPU_SHM_BASE;
		tx_data[1] = SMP_1KB_LEN;
		printf("mpu send info to   mcu: buf_id[%u] buf_addr[0x%x] buf_size[%u]\n",
			buf_id, tx_data[0], tx_data[1]);
		ret = hb_ipcfhal_send((uint8_t *)tx_data, data_size, &handle);
		if (ret != (int32_t)data_size) {/*return data length*/
			printf("ipcfhal send failed, buf_id %d, ret %d\n", buf_id, ret);
			break;
		}

		/*step6: recv mcu address and size from mcu*/
		ret = hb_ipcfhal_recv((uint8_t *)rx_data, data_size, timeout, &handle);
		if (ret != (int32_t)data_size) {/*return data length*/
			printf("ipcfhal recv failed, buf_id %d, ret %d\n", buf_id, ret);
			break;
		}

		/*step7: read data from mcu share memory*/
		ret = read_data_from_mcu_shm(mcu_virt_base, rx_data, buf_id);
		if (ret < 0) {
			printf("mcu shm read failed, buf_id %d, ret %d\n", buf_id, ret);
			break;
		}
		usleep(10000);
	}

	/*step8: disable ipcfhal channel*/
	disable_ipcfhal_channel(&handle);

	/*step9: sample end*/
	if (ret != 0) {
		printf("[ipc-sample] ipc sample running failed\n");
		return -1;
	} else {
		printf("[ipc-sample] ipc sample running success\n");
		return 0;
	}
}