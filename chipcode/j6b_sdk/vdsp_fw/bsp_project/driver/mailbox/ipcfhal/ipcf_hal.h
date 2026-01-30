/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

#ifndef IPC_HAL_H
#define IPC_HAL_H

#include <xtensa/xos_types.h>
#include <stddef.h>
#include <stdint.h>

#include "hb_mbox.h"
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_data.h"

#define	DEVICE_NAME			"ipc-shm-hal"
#define	IPCF_IOC_MAGIC			'i'
#define IPCF_IO_MASK_CHANNEL_CONFIG	_IO(IPCF_IOC_MAGIC, 8)
#define IPCF_IO_MASK_CHANNEL_DISABLE	_IO(IPCF_IOC_MAGIC, 9)
#define IPCF_IO_CHECK_VERSION		_IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)
#define IPCF__VER_MAJOR			(1)/**< major version*/
#define IPCF__VER_MINOR			(0)/**< minor version*/
#define	IPCF_CHAN_NUM_MIN		(0)/* min channel */
#define	IPCF_CHAN_NUM_MAX		(32)/* max channel num */
#define IPCF_BUF_NUM_MAX		(1024)/* max buf num */
#define	IPCF_POOL_NUM_MAX		(1)/* number of buffer pools */
#define	IPCF_TIMEOUT_MAX		(10000)/* max timeout, ms */

#define	LEN_FIFO_SIZE			(4u << 10)/* Len FIFO size*/
#define	DATA_FIFO_SIZE			(64u << 10)/* Data FIFO size*/

#define DEV_TIMESTAMP_INVALID		(0)
#define DEV_TIMESTAMP_IRQ		BIT(0)
#define DEV_TIMESTAMP_WRITE		BIT(1)

#define DEV_DUMP_DISABLE		(-1)
#define DEV_DUMP_BUFSIZE		(128u)
#define DEV_TEMP_BUFSIZE		(256u)
#define DEV_README_BUFSIZE		(2048u)

struct ipc_statistic_t {
	uint32_t acq_cnt;
	uint32_t shm_tx_cnt;
	uint32_t cb_cnt;
	uint32_t err_acq;
	uint32_t err_shm_tx;
	uint32_t err_cb;

	uint32_t packages;
	uint64_t datalen;
};

int32_t ipcf_channel_config(ipcfhal_chan_t *channel);
int32_t ipcf_channel_deconfig(ipcfhal_chan_t *channel);
int32_t ipcfhal_send(int32_t instance, int32_t channel_id, const uint8_t *buffer, uint32_t size);
int32_t ipcfhal_sendv(int32_t instance, int32_t channel_id, struct ipcf_bufv *bufv, uint32_t bufv_num);
int32_t ipcfhal_recv(int32_t instance, int32_t channel_id, uint8_t *buffer, uint32_t size, int32_t timeout);
int32_t ipcfhal_init(void);
int32_t ipcfhal_deinit(void);
int32_t ipcfhal_register_callback(int32_t instance, int32_t channel_id,
				  uint8_t *user_data, user_cb_t user_cb);

#endif /* IPC_HAL_H */
