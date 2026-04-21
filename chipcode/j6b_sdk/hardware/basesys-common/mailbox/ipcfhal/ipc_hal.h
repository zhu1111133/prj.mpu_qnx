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
#ifdef __QNX__
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <ratelimit.h>
#include <qh/log.h>
#else
#include <linux/types.h>
#include <linux/kfifo.h>
#endif
#include <osal.h>

#include "hb_ipc_interface.h"

#define	IPCF_DRV_NAME			"ipc-shm-hal"
#define	IPCF_CHRDEV_NAME		"ipcdrv"
#define	IPCF_IOC_MAGIC			'i'
#ifdef __QNX__
#define	IPCF_IO_MASK_CHANNEL_CONFIG	_IOW(IPCF_IOC_MAGIC, 8, struct ioc_chan_cfg_en)
#define	IPCF_IO_MASK_CHANNEL_DISABLE	_IOW(IPCF_IOC_MAGIC, 9, struct ioc_chan_cfg_dis)
#define	IPCF_IO_CHECK_VERSION		_IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)
#define	IPCF_IO_DATA_READ		_IOWR(IPCF_IOC_MAGIC, 11, struct ipcfhal_read_data_t)
#define	IPCF_IO_DATA_WRITE		_IOWR(IPCF_IOC_MAGIC, 12, struct ipcfhal_write_data_t)
#else
#define	IPCF_IO_MASK_CHANNEL_CONFIG	_IO(IPCF_IOC_MAGIC, 8)
#define	IPCF_IO_MASK_CHANNEL_DISABLE	_IO(IPCF_IOC_MAGIC, 9)
#define	IPCF_IO_CHECK_VERSION		_IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)
#endif
#define	IPCF_IO_MASK_CHANNEL_REQUEST	_IOWR(IPCF_IOC_MAGIC, 13, struct request_chan_info_t)
// ipcf ctrl cmd
#define IPCF_VDSP_MSG_CTRL		_IOWR(IPCF_IOC_MAGIC, 100, struct ipcf_vdsp_ctrl)
#define IPCF_VDSP_MSG_CONN_CREATE	_IOWR(IPCF_IOC_MAGIC, 101, struct ipcf_vdsp_ctrl)
#define IPCF_VDSP_MSG_CONN_DESTROY	_IOWR(IPCF_IOC_MAGIC, 102, struct ipcf_vdsp_ctrl)
#define IPCF_VDSP_MSG_RECV_ABORT	_IOWR(IPCF_IOC_MAGIC, 103, struct ipcf_vdsp_ctrl)
#define IPCF_VDSP_MSG_SEND		_IOWR(IPCF_IOC_MAGIC, 104, int)
#define IPCF_VDSP_MSG_RECV		_IOWR(IPCF_IOC_MAGIC, 105, int)

#define	IPCF__VER_MAJOR			(1)/**< major version*/
#define	IPCF__VER_MINOR			(1)/**< minor version*/
#define	IPCF_CHAN_NUM_MIN		(0U)/**< min channel */
#define	IPCF_CHAN_NUM_MAX		(32U)/**< max channel num */
#define	IPCF_BUF_NUM_MAX		(1024U)/**< max buf num */
#define	IPCF_INS_NUM_MAX		((uint32_t)MAX_NUM_INSTANCE)/**< max number of instacne*/
#define	IPCF_POOL_NUM_MAX		(1U)/**< number of buffer pools */
#define	IPCF_TIMEOUT_MAX		(10000)/**< max timeout, ms */
#ifdef __QNX__
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define IPCF_MAX_MSG_SIZE		(32896) // 32k + 128(control_msg)
#else
#define IPCF_MAX_MSG_SIZE		(8320) // 8k + 128(control_msg)
#endif
#endif

#define	LEN_FIFO_SIZE			(4U << 10)/**< Len FIFO size*/
#define	DATA_FIFO_SIZE			(64U << 10)/**< Data FIFO size*/

#define DEV_TIMESTAMP_INVALID		(0)
#define DEV_TIMESTAMP_IRQ		BIT(0)
#define DEV_TIMESTAMP_WRITE		BIT(1)

#define DEV_DUMP_DISABLE		(-1)
#define DEV_DUMP_BUFSIZE		(128U)
#define DEV_TEMP_BUFSIZE		(256U)
#define DEV_README_BUFSIZE		(2048U)

#define VDSP0_IDX			(0)/**< vdsp0 id*/
#define VDSP1_IDX			(1)/**< vdsp1 id*/
#define VDSP_NUM			(2)/**< vdsp number*/

#define DSP0_INS_MIN			(22u)
#define DSP0_INS_MAX			(23u)
#define DSP1_INS_MIN			(42u)
#define DSP1_INS_MAX			(43u)

/* convenience wrappers for printing errors and debug messages */
#define shm_fmt(fmt) IPCF_DRV_NAME": %s()[%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define shm_err(fmt, ...) osal_pr_err(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define shm_dbg(fmt, ...) osal_pr_debug(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
#define shm_info(fmt, ...) osal_pr_info(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define shm_warn(fmt, ...) osal_pr_warn(shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
#define shm_log_ratelimited(level, fmt, ...) \
		printk_ratelimited(level shm_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

struct ipcf_vdsp_ctrl {
	uint32_t dsp_id;
	union {
		uint32_t enable_flag;
		struct {
			//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
			uint32_t pid;
			uint32_t cid;
			int32_t cleanup;
		};
	};
};

struct vdsp_msg_hdr {
	union {
		uint32_t header[6];
		struct {
			uint32_t dsp_id;
			uint32_t cid;
			uint32_t seq;
			uint32_t payload_size;
			int32_t timeout;
			union {
				uint32_t flags;
				struct {
					uint32_t close_request :1;
					uint32_t close_confirm: 1;
					uint32_t recv_abort: 1;
				};
			};
		};
	};
	uint8_t payload[0];
};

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

/**
 * @struct ipc_recv_ts_t
 * @brief Define the descriptor of recv timestamp.
 * @NO{S17E09C06}
 */
struct ipc_recv_ts_t {
	uint64_t cur_rd_before_ts;/**< current read timestamp before sem*/
	uint64_t cur_cb_ts;/**< current callback timestamp before sem*/
	uint64_t cur_rd_after_ts;/**< current read timestamp after sem*/
	uint64_t max_rd_before_ts;/**< max read timestamp before sem*/
	uint64_t max_cb_ts;/**< max callback timestamp before sem*/
	uint64_t max_rd_after_ts;/**< max read timestamp after sem*/
	uint64_t max_ts_wait;/**< max wait time value*/
	uint64_t max_ts_diff;/**< max timestamp diff value*/
};

#ifdef __QNX__
int32_t kstrtoint_from_user(const char __user *s, size_t count, unsigned int base, int32_t *res);
void init_default_attr(pthread_attr_t *attr);
#endif

#endif
