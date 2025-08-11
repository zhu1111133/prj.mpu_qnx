/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_ipc_interface.h
 *
 * @NO{S17E09C06I}
 * @ASIL{B}
 */
#ifndef HB_IPC_INTERFACE_H
#define HB_IPC_INTERFACE_H

#ifdef __QNX__
#include <stdint.h>
#include <stddef.h>
#endif

/*trans infor*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MAX_MBOX_IDX			(64)/**< max index of mailbox channel*/
#define MAX_NUM_INSTANCE		(64)/**< max index of ipc instance*/
#else
#define MAX_MBOX_IDX			(35)/**< max index of mailbox channel*/
#define MAX_NUM_INSTANCE		(35)/**< max index of ipc instance*/
#endif
#define MAX_NUM_CHAN_PER_INSTANCE	(32)/**< max number of channel per instance*/
#define MAX_NUM_POOL_PER_CHAN		(8)/**< max number of pool per channel*/
#define MAX_NUM_BUF_PER_POOL		(1024)/**< max number of buffer per pool*/
#define MAX_TIMEOUT			(30000)/**< max value of timeout*/

/**
 * @enum trans_flags_e
 * Define the descriptor of ipc transmission flags.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum trans_flags_e {
	ASYNC_TRANS = 0,/**< ipc asynchronous transmission mode*/
	SYNC_TRANS = 0x1,/**< ipc synchronous transmission mode*/
	SLEEP_WAIT = 0,/**< sleep wait for acknowledgement after sends a meesage in synchronous transmission mode*/
	SPIN_WAIT = 0x4,/**< spin wait for acknowledgement after sends a meesage, no sleep, in synchronous transmission mode*/
	MAX_TRANS_FLAG = 0x10/**<  max value of transmission flags*/
};

/**
 * @struct ipc_pool_info
 * @brief Define the descriptor of pool.
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_pool_info {
	uint16_t num_bufs;/**< number of buffers,
				* range:(0,MAX_NUM_BUF_PER_POOL);
				*/
	uint32_t buf_size;/**< size of buffers,
				* range:(0,);
				*/
};

/**
 * @struct ipc_channel_info
 * @brief Define the descriptor of channel.
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_channel_info {
	int32_t num_pools;/**< number of pools,
				* range:(0,MAX_NUM_POOL_PER_CHAN];
				*/
	struct ipc_pool_info *pools;/**< pointer to pools*/
	void (*recv_callback)(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size);/**< receive callback function*/
	uint8_t *userdata;/**< user data of callback function*/
};

/**
 * @struct ipc_instance_info
 * @brief Define the descriptor of instance.share memory
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_instance_info {
	uint64_t data_local_addr;/**< address of data local share memory*/
	uint64_t data_remote_addr;/**< address of data remote share memory*/
	uint32_t data_size;/**< size of data share memory, remote size is equal to local size*/
	uint64_t ctrl_local_addr;/**< ctrl address of local share memory*/
	uint64_t ctrl_remote_addr;/**< ctrl address of remote share memory*/
	uint32_t ctrl_size;/**< size of ctrl share memory, remote size is equal to local size*/
	int32_t num_chans;/**< number of channel*/
	struct ipc_channel_info *chans;/**< pointer to channels*/
};

/**
 * @struct ipc_instance_cfg
 * @brief Define the descriptor of ipc instance common information.
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_instance_cfg {
	int32_t timeout;/**< blocking time,
				* range:[0,MAX_TIMEOUT]; 0 default value, > 0 timeout
				*/
	int32_t trans_flags;/**< transmission flags,,
				* range:[0,MAX_TRANS_FLAG);
				* bit0 = 0, async, bit0 = 1 sync
				* bit2 = 0, hb_ipc_send no sleep, bit2 = 1, hb_ipc_send sleep
				*/
	int32_t mbox_chan_idx;/**< mailbox channel index, must be equal to instance id,
				* range:[0,MAX_MBOX_IDX]; >= 0 mailbox channel id
				*/
	struct ipc_instance_info custom_cfg;/**< information of custom configuration*/
};

/**
 * @ASIL{B}
 * @brief open a ipc instance, and updata instance status to opened
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
 * @param[in] cfg: ipc instance data, including share memory information and mailbox channel index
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
int32_t hb_ipc_open_instance(int32_t instance, const struct ipc_instance_cfg *cfg);

/**
 * @ASIL{B}
 * @brief close a ipc instance, and updata instance status to closed
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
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
int32_t hb_ipc_close_instance(int32_t instance);

/**
 * @ASIL{B}
 * @brief acquire a local buffer for the specified instance and channel
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
 * @param[in] chan_id: ipc channel id
 *			range: [0, MAX_NUM_CHAN_PER_INSTANCE)
 * @param[in] size: size of data acquired
 *			range: [0, )
 *
 * @param[out] buf: pointer to buffer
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
int32_t hb_ipc_acquire_buf(int32_t instance, int32_t chan_id, uint64_t size, uint8_t **buf);

/**
 * @ASIL{B}
 * @brief release a remote buffer for the specified instance and channel
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
 * @param[in] chan_id: ipc channel id
 *			range: [0, MAX_NUM_CHAN_PER_INSTANCE)
 * @param[in] buf: pointer to buffer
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
int32_t hb_ipc_release_buf(int32_t instance, int32_t chan_id, const uint8_t *buf);

/**
 * @ASIL{B}
 * @brief send notification to remote processor
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
 * @param[in] chan_id: ipc channel id
 *			range: [0, MAX_NUM_CHAN_PER_INSTANCE)
 * @param[in] buf: pointer to buffer
 * @param[in] size: size of data
 *			range: [0, )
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
int32_t hb_ipc_send(int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);

/**
 * @ASIL{B}
 * @brief check the status of remote processor
 *
 * @param[in] instance: ipc instance id
 *			range: [0, MAX_NUM_INSTANCE)
 *
 * @retval "0": remote processor readied
 * @retval "!0": remote processor not ready
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_ipc_is_remote_ready(int32_t instance);

/**
 * @ASIL{B}
 * @brief poll a instance, if the instance received message, call receive callback function.
 *
 * @param[in] instance: ipc instance id
 *
 *
 * @retval ">0": number of received messages
 * @retval "0": no message
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_ipc_poll_instance(int32_t instance);

#endif /* HB_IPC_INTERFACE_H */
