/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_hal.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifndef IPC_HAL_H
#define IPC_HAL_H
#if defined(IPC_LINUX_KERNEL)
#include <linux/types.h>
#include <linux/kfifo.h>
#elif defined(IPC_QNX)
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <ratelimit.h>
#endif
#include <osal.h>

#if defined(IPC_QNX)
#include <ipc_os.h>
#include <qh/log.h>
#include "hb_ipc_interface.h"
#endif

#define	IPCF_DRV_NAME			"ipc-shm-hal"
#define	IPCF_CHRDEV_NAME		"ipcdrv"
#define	IPCF_IOC_MAGIC			'i'
#define	IPCF_IO_MASK_CHANNEL_CONFIG	_IOW(IPCF_IOC_MAGIC, 8, struct ioc_chan_cfg_en)
#define	IPCF_IO_MASK_CHANNEL_DISABLE	_IOW(IPCF_IOC_MAGIC, 9, struct ioc_chan_cfg_dis)
#define	IPCF_IO_CHECK_VERSION		_IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)
#define	IPCF_IO_DATA_READ		_IOWR(IPCF_IOC_MAGIC, 11, struct ipcfhal_read_data_t)
#define	IPCF_IO_DATA_WRITE		_IOWR(IPCF_IOC_MAGIC, 12, struct ipcfhal_write_data_t)
#define	IPCF__VER_MAJOR			(1)/**< major version*/
#define	IPCF__VER_MINOR			(0)/**< minor version*/
#define	IPCF_CHAN_NUM_MIN		(0U)/**< min channel */
#define	IPCF_CHAN_NUM_MAX		(32U)/**< max channel num */
#define	IPCF_BUF_NUM_MAX		(1024U)/**< max buf num */
#define	IPCF_INS_NUM_MAX		(32U)/**< max number of instacne*/
#define	IPCF_POOL_NUM_MAX		(1U)/**< number of buffer pools */
#define	IPCF_TIMEOUT_MAX		(10000)/**< max timeout, ms */
#define IPCF_MAX_MSG_SIZE		(8320) // 8k + 128(control_msg)

#define	LEN_FIFO_SIZE			(4U << 10)/**< Len FIFO size*/
#define	DATA_FIFO_SIZE			(64U << 10)/**< Data FIFO size*/

#define DEV_TIMESTAMP_INVALID		(0)
#define DEV_TIMESTAMP_IRQ		BIT(0)
#define DEV_TIMESTAMP_WRITE		BIT(1)

#define DEV_DUMP_DISABLE		(-1)
#define DEV_DUMP_BUFSIZE		(128U)
#define DEV_TEMP_BUFSIZE		(256U)
#define DEV_README_BUFSIZE		(2048U)

/**
 * @def shm_fmt
 * @brief ipc shared memory print information format
 * @NO{S17E09C06}
 */
#define shm_fmt(fmt) IPCF_DRV_NAME": %s()[%d]: "fmt

/**
 * @def shm_err
 * @brief error level message print in ipc shared memory
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define shm_err(fmt, ...) osal_pr_err(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

/**
 * @def shm_info
 * @brief information level message print in ipc shared memory
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
#define shm_info(fmt, ...) osal_pr_info(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

/**
 * @def shm_log_ratelimited
 * @brief ratelimited message print in ipc shared memory
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
#define shm_log_ratelimited(level, fmt, ...) \
		printk_ratelimited(level shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

#ifdef IPC_DEBUG
/**
 * @def shm_dbg
 * @brief debug level message print in ipc shared memory
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define shm_dbg(fmt, ...) osal_pr_debug(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#else
#define shm_dbg(fmt, ...) 
#endif

/**
 * @enum dts_ele_idx_e
 * Define the descriptor of ipcfhal dts element idx.
 */
enum dts_ele_idx_e {
	DTS_IPC_INS = 0,/**< ipc instance index in dts*/
	DTS_NUM_CHANS,/**< ipc num_chans index in dts*/
	DTS_NUM_BUFS,/**< ipc num_bufs index in dts*/
	DTS_BUF_SIZE,/**< ipc buf_size index in dts*/
	DTS_ELE_NUM/**< ipc dts element num*/
};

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

#endif
