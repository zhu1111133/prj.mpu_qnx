/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mbox_platform.h
 *
 * @NO{S17E09C06I}
 * @ASIL{B}
 */
#ifndef HB_MBOX__H
#define HB_MBOX__H

#ifdef __QNX__
#include <ipc_os.h>
#endif
#include <osal.h>

/*config information in cpusys*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define NUM_IPCM		(20)/**< ipcm number*/
#else
#define NUM_IPCM		(5)/**< ipcm number*/
#endif
#define NUM_DATA		(7)/**< data number*/
#define NUM_INT			(32)/**< ini number*/
#define NUM_MBOX		(32)/**< mailbox number*/
#define MAX_CHAN_PER_IPCM	(16)/**< channel number per ipcm*/
#define MAX_CHAN_TOTAL		(32)/**< channel number total*/
#define MAX_LOCAL_IRQ		(16)/**< local irq number*/
#define NUM_USER_DATA		(5)/**< user data register number*/
#define BYTES_USER_DATA		(20)/**< user data max bytes*/
#define BYTES_TOTAL_DATA	(28)/**< user data max bytes*/
#define SIZE_DATA_ID		(6)/**< size location in data register*/

/**
 * @enum mbox_trans_flags_e
 * Define the descriptor of mbox transmission flags.
 * @NO{S17E09C06}
 */
enum mbox_trans_flags_e {
	MBOX_ASYNC_TRANS = 0,/**< mbox asynchronous transmission mode*/
	MBOX_SYNC_TRANS = 0x1,/**< mbox synchronous transmission mode*/
	MBOX_SLEEP_WAIT = 0,/**< sleep wait for acknowledgement after sends a meesage*/
	MBOX_SPIN_WAIT = 0x4,/**< spin wait for acknowledgement after sends a meesage, no sleep*/
	MBOX_MAX_TRANSMISSION_FLAG = 0x10000/**<  max value of transmission flags*/
};

/**
 * @struct mbox_chan_cfg
 * @brief Define the descriptor of mbox channel information.
 * @NO{S17E09C06}
 */
struct mbox_chan_cfg {
	uint8_t send_mbox_id;/**< used to send msg, be inited by local core*/
	uint8_t recv_mbox_id;/**< used to recv msg, be inited by remote core*/
	uint8_t local_id;/**< local core id*/
	uint8_t remote_id;/**< remote core id*/
	uint32_t local_ack_link_mode;/**< PL320 mode, including auto ack and auto link*/
	uint32_t trans_flags;/**< bit[0]: =0, async, =1, sync;
				  bit[1]: reserved;
				  bit[2]: =0, sleep waiting, =1, spin waiting;
				  bit[31:3]: reserved*/
	uint32_t rx_data[NUM_DATA];/**< recevied user data*/
	uint32_t size;/**< recevied userdata size*/
	uint32_t irq;/**< irq number*/
	struct pl320_mbox *parent;/**< pointer of struct pl320_mbox*/
	osal_spinlock_t irq_spinlock;/**< irq spinlock*/
	osal_spinlock_t flush_spinlock;/**< mailbox channel flush spinlock*/
	osal_mutex_t client_lock;/**< protect client_lock */
	bool state;/** mailbox channel state*/
#ifdef __QNX__
	pthread_t pthread;
#endif
};

/**
 * @ASIL{B}
 * @brief cfg transfer flags to mailbox channel
 *
 * @param[in] chan:  mailbox channel
 * @param[in] trans_flags: trnasfer flags
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mbox_cfg_trans_flags(struct mbox_chan *chan, int32_t trans_flags);


#endif /* HB_MBOX__H */
