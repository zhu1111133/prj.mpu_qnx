/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_shm.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */
#include "ipc_os.h"
#include "ipc_shm.h"
#include "hb_ipc_interface.h"
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
#include "osal.h"
#elif defined(IPC_XOS)
#include "osal_alloc.h"
#include "osal_mutex.h"
#elif defined(IPC_FREERTOS)
#include "osal_lantin.h"
#endif

#ifdef __QNX__
#define IPC_SHM_INS_MUTEX
#define IPC_SHM_CHN_MUTEX
#endif

#define ipc_max(x, y)		(((x) > (y)) ? (x) : (y))

/* magic number to indicate the driver is initialized */
#define IPC_SHM_STATE_READY	0x49504346U/*IPCF*/
#define IPC_SHM_STATE_CLEAR	0u

/**
 * @enum ipc_shm_instance_state
 * @brief Define the used for IPC instance status.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
enum ipc_shm_instance_state {
	IPC_SHM_INSTANCE_USED = 0u,/**< instance is used*/
	IPC_SHM_INSTANCE_FREE,/**< instance is free and can be used*/
	IPC_SHM_INSTANCE_ERROR/**< there are some errors*/
};

/**
 * @struct ipc_shm_bd
 * Define the descriptor of buffer descriptor (store buffer location and data size)
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_shm_bd {
	int16_t pool_id;/**< index of buffer pool*/
	uint16_t buf_id;/**< index of buffer from buffer pool*/
	uint32_t data_size;/**< size of data written in buffer*/
};

/**
 * @struct ipc_shm_pool
 * Define the descriptor of buffer pool private data
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_shm_pool {
	uint16_t num_bufs;/**< number of buffers in pool*/
	uint32_t buf_size;/**< size of buffers*/
	uint32_t data_size;/**< size of data share memory*/
	uint64_t data_local_addr;/**< address of local buffer pool data*/
	uint64_t data_remote_addr;/**< address of remote buffer pool data*/
	uint32_t ctrl_size;/**< size of ctrl shared memory mapped by this pool*/
	uint64_t ctrl_local_addr;/**< address of local buffer pool ctrl*/
	uint64_t ctrl_remote_addr;/**< address of remote buffer pool ctrl*/
	struct ipc_queue bd_queue;/**< queue containing BDs of free buffers*/
};

/**
 * @struct ipc_shm_channel
 * Define the descriptor of channel private data
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_shm_channel {
	int32_t id;/**< channel id*/
	int32_t trans_flags;/**< transmission flags*/
	struct ipc_queue bd_queue;/**< queue containing BDs of sent/received buffers*/
	int32_t num_pools;/**< number of buffer pools*/
	struct ipc_shm_pool pools[MAX_NUM_POOL_PER_CHAN];/**< buffer pools private data*/
	void (*recv_callback)(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size);/**< receive callback*/
	uint8_t *userdata;/**< optional receive callback argument*/
#ifdef IPC_SHM_CHN_MUTEX
	osal_mutex_t chn_send_mutex;/**< channel send mutex*/
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spinlock_t chn_send_spinlock;/**< channel send spinlock*/
	osal_spinlock_t chn_release_spinlock;/**< channel release spinlock*/
	osal_spinlock_t chn_acquire_spinlock;/**< channel acquire spinlock*/
#else
	osal_mutex_t chn_release_mutex;/**< channel release mutex*/
	osal_mutex_t chn_acquire_mutex;/**< channel acquire mutex*/
#endif
#endif

};

/**
 * @struct ipc_shm_global
 * Define the descriptor of ipc shm global data shared with remote
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_shm_global {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t state;/**< state to indicate whether local is initialized*/
	uint32_t reserve;/**< reserve for 8 bytes align*/
};

/**
 * @struct ipc_shm_priv
 * Define the descriptor of ipc shm private data
 * @NO{S17E09C06}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ipc_shm_priv {
	int32_t ins_used_cnt;/**< instance shm used count*/
 	uint32_t data_size;/**< local/remote shared memory size*/
 	uint32_t ctrl_size;/**< local/remote shared memory size*/
 	int32_t num_chans;/**< number of shared memory channels*/
 	struct ipc_shm_channel channels[MAX_NUM_CHAN_PER_INSTANCE];/**< ipc channels private data*/
 	struct ipc_shm_global *global;/**< local global data shared with remote*/
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spinlock_t ins_shm_spinlock;/**< instance shm spinlock*/
#endif
	osal_mutex_t ins_shm_mutex;/**< instance shm mutex*/
#endif
};
/* ipc shm private data */
static struct ipc_shm_priv g_ipc_shm_priv_data[INS_ENABLE_NUM];

static void ipc_shm_channel_lock_init(struct ipc_shm_channel *ch)
{
#ifdef IPC_SHM_CHN_MUTEX
			osal_mutex_init(&ch->chn_send_mutex);
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
			osal_spin_init(&ch->chn_send_spinlock);
			osal_spin_init(&ch->chn_release_spinlock);
			osal_spin_init(&ch->chn_acquire_spinlock);
#elif defined(IPC_XOS) || defined(IPC_FREERTOS)
			osal_mutex_init(&ch->chn_release_mutex);
			osal_mutex_init(&ch->chn_acquire_mutex);
#endif
#endif
}

void ipc_shm_mutex_init(void)
{
	for (int32_t i = 0; i < INS_ENABLE_NUM; i++) {
		for (int32_t j = 0; j < MAX_NUM_CHAN_PER_INSTANCE; j++) {
			ipc_shm_channel_lock_init(&g_ipc_shm_priv_data[i].channels[j]);
		}
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_init(&g_ipc_shm_priv_data[i].ins_shm_spinlock);
#endif
	osal_mutex_init(&g_ipc_shm_priv_data[i].ins_shm_mutex);
#endif
	}
}

/* get channel without validation (used in internal functions only) */
static inline struct ipc_shm_channel *get_channel_priv(int32_t instance,
		int32_t chan_id)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	return &g_ipc_shm_priv_data[instance].channels[chan_id];
}

/* get channel with validation (can be used in API functions) */
static inline struct ipc_shm_channel *get_channel(int32_t instance,
		int32_t chan_id)
{
	return get_channel_priv(instance, chan_id);
}

static inline void lock_chn_send(struct ipc_shm_channel *chan)
{
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	uint32_t sync_flag;
	uint32_t spin_flag;
#endif
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_lock(&chan->chn_send_spinlock);
#else
	osal_mutex_lock(&chan->chn_send_mutex);
#endif
#endif

#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	sync_flag = (uint32_t)chan->trans_flags & (uint32_t)SYNC_TRANS;
	spin_flag = (uint32_t)chan->trans_flags & (uint32_t)SPIN_WAIT;
	if (sync_flag > 0U && spin_flag == 0U) {
#ifdef IPC_SHM_CHN_MUTEX
		osal_spin_unlock(&chan->chn_send_spinlock);
		osal_mutex_lock(&chan->chn_send_mutex);
#endif
	}
#endif
}

static inline void unlock_chn_send(struct ipc_shm_channel *chan)
{
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	uint32_t sync_flag;
	uint32_t spin_flag;
#endif
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	sync_flag = (uint32_t)chan->trans_flags & (uint32_t)SYNC_TRANS;
	spin_flag = (uint32_t)chan->trans_flags & (uint32_t)SPIN_WAIT;
	if (sync_flag > 0U && spin_flag == 0U) {
#ifdef IPC_SHM_CHN_MUTEX
	osal_mutex_unlock(&chan->chn_send_mutex);
#endif
	} else {
#ifdef IPC_SHM_CHN_MUTEX
	osal_spin_unlock(&chan->chn_send_spinlock);
#endif
	}
#else
#ifdef IPC_SHM_CHN_MUTEX
	osal_mutex_unlock(&chan->chn_send_mutex);
#endif
#endif
}

static inline void lock_chn_acquire(struct ipc_shm_channel *chan)
{
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_lock(&chan->chn_acquire_spinlock);
#else
	osal_mutex_lock(&chan->chn_acquire_mutex);
#endif
#endif
}

static inline void unlock_chn_acquire(struct ipc_shm_channel *chan)
{
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_unlock(&chan->chn_acquire_spinlock);
#else
	osal_mutex_unlock(&chan->chn_acquire_mutex);
#endif
#endif
}

static inline void lock_chn_release(struct ipc_shm_channel *chan)
{
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_lock(&chan->chn_release_spinlock);
#else
	osal_mutex_lock(&chan->chn_release_mutex);
#endif
#endif
}

static inline void unlock_chn_release(struct ipc_shm_channel *chan)
{
#ifdef IPC_SHM_CHN_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_unlock(&chan->chn_release_spinlock);
#else
	osal_mutex_unlock(&chan->chn_release_mutex);
#endif
#endif
}

static inline void lock_ins_shm(struct ipc_shm_priv *priv_data)
{
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_lock(&priv_data->ins_shm_spinlock);
#else
	osal_mutex_lock(&priv_data->ins_shm_mutex);
#endif
#endif
}

static inline void unlock_ins_shm(struct ipc_shm_priv *priv_data)
{
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_unlock(&priv_data->ins_shm_spinlock);
#else
	osal_mutex_unlock(&priv_data->ins_shm_mutex);
#endif
#endif
}

static inline int32_t ins_cnt_test_and_inc(struct ipc_shm_priv *priv_data)
{

	lock_ins_shm(priv_data);
	if (priv_data->ins_used_cnt <= 0) {
		ipc_err("instance shm have been freed, the ins_used_cnt is %d\n",
			priv_data->ins_used_cnt);
		unlock_ins_shm(priv_data);
		return -EACCES;
	}
	priv_data->ins_used_cnt++;
	unlock_ins_shm(priv_data);
	return 0;
}

static inline void ins_cnt_dec_and_test(struct ipc_shm_priv *priv_data, int32_t instance)
{
	lock_ins_shm(priv_data);
	priv_data->ins_used_cnt--; /* decrease for release success */
	/* check ins_used_cnt to release global instance */
	if(priv_data->ins_used_cnt == 0) {
		priv_data->global->state = IPC_SHM_STATE_CLEAR;
		priv_data->global = NULL;
		ipc_os_free(instance);
	}
	unlock_ins_shm(priv_data);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void dump_queue(struct ipc_queue *queue)
{
	struct ipc_shm_bd *p_elem;
	if (queue == NULL) return;
	ipc_info("current push write[%u] read[%u] pop write[%u] read[%u]\n",
		queue->push_ring->write_idx, queue->push_ring->read_idx,
		queue->pop_ring->write_idx, queue->pop_ring->read_idx);
	for (uint16_t i = 0u; i < queue->elem_num; i++){
		p_elem = (struct ipc_shm_bd *)&queue->push_ring->data[i * queue->elem_size];
		ipc_info("push_ring elem[%u]: pool_id[%d]  buf_id[%u] data_size[%u]\n",
			i, p_elem->pool_id, p_elem->buf_id, p_elem->data_size
		);
		p_elem = (struct ipc_shm_bd *)&queue->pop_ring->data[i * queue->elem_size];
		ipc_info("pop_ring  elem[%u]: pool_id[%d]  buf_id[%u] data_size[%u]\n",
			i, p_elem->pool_id, p_elem->buf_id, p_elem->data_size
		);
	}
}

/**
 * @ASIL{B}
 * @brief handle Rx for a single channel
 *
 * @param[in] instance: instance id
 * @param[in] chan_id: channel id
 * @param[in] budget: available work budget (number of messages to be processed)
 *
 * @return work done
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipc_channel_rx(int32_t instance, int32_t chan_id, int32_t budget)
{
	struct ipc_shm_channel *chan = get_channel_priv(instance, chan_id);
	struct ipc_shm_pool *pool;
	struct ipc_shm_bd bd;
	uint64_t buf_addr;
	int32_t err;
	int32_t work = 0;

	/* managed channels: process incoming BDs in the limit of budget */
	while (work < budget) {
		err = ipc_queue_pop(&chan->bd_queue, &bd);
		if (err != 0) {
			break;
		}
		pool = &chan->pools[bd.pool_id];
		buf_addr = pool->data_remote_addr +
				((uint64_t)bd.buf_id * (uint64_t)pool->buf_size);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		chan->recv_callback((uint8_t *)(chan->userdata), instance, chan->id,
				(uint8_t *)buf_addr, bd.data_size);
		work++;
	}

	return work;
}

/**
 * @ASIL{B}
 * @brief shm Rx handler, called from softirq
 *
 * @param[in] instance: instance id
 * @param[in] budget: available work budget (number of messages to be processed)
 *
 * @return work done
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipc_shm_rx(int32_t instance, int32_t budget)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	int32_t num_chans = g_ipc_shm_priv_data[instance].num_chans;
	int32_t chan_budget, chan_work;
	int32_t more_work = 1;
	int32_t work = 0;
	int32_t i;

	/* fair channel handling algorithm */
	while ((work < budget) && (more_work > 0)) {
		chan_budget = ipc_max(((budget - work) / num_chans), 1);
		more_work = 0;

		for (i = 0; i < num_chans; i++) {
			chan_work = ipc_channel_rx(instance, i, chan_budget);
			work += chan_work;

			if (chan_work == chan_budget)
				more_work = 1;
		}
	}

	return work;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ipc_buf_pool_match(struct ipc_shm_pool *pool, int32_t pool_id)
{
	int32_t err = 0;
	struct ipc_shm_bd bd;
	struct ipc_queue *bd_queue = &pool->bd_queue;
	struct ipc_ring *push_ring = bd_queue->push_ring;
	struct ipc_ring *pop_ring = bd_queue->pop_ring;
	uint16_t elem_num = bd_queue->elem_num;

	/* automatic corrective measure!!!
	 * if the data is dirty, set the value to 0.
	 */
#ifdef IPC_UBOOT_DCACHE
	invalidate_dcache_range((unsigned long)(pop_ring),
		(unsigned long)((unsigned long)(pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_invalidate((const void *)pop_ring, sizeof(struct ipc_ring));
#endif
	if (pop_ring->read_idx >= elem_num) {
		ipc_dbg("pool shm data is dirty, remote read[%u] >= elem_num[%d], local write will set 0\n",
			pop_ring->read_idx,
			elem_num);
		push_ring->write_idx = 0u;
	} else {
		push_ring->write_idx = pop_ring->read_idx;
	}

	if (pop_ring->write_idx >= elem_num) {
		ipc_dbg("pool shm data is dirty, remote write[%u] >= elem_num[%d], local read will set 1\n",
			pop_ring->write_idx, elem_num);
		push_ring->read_idx = 1u;
	} else {
		push_ring->read_idx = (pop_ring->write_idx + 1u) % elem_num;
	}
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(push_ring),
		(unsigned long)((unsigned long)(push_ring) + sizeof(struct ipc_ring)));
	flush_dcache_range((unsigned long)(pop_ring),
		(unsigned long)((unsigned long)(pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)push_ring, sizeof(struct ipc_ring));
	osal_dma_cache_clean((const void *)pop_ring, sizeof(struct ipc_ring));
#endif
	/* populate bd_queue with free BDs from remote pool */
	for (uint16_t i = 0; i < pool->num_bufs; i++) {
		bd.pool_id = (int16_t)pool_id;
		bd.buf_id = i;
		bd.data_size = 0;
		err = ipc_queue_push(bd_queue, &bd);
		if (err != 0) {
			if (err == -ENOMEM) {
				dump_queue(bd_queue);
			}
			ipc_err("Unable to init queue with free buffer descriptors "
				"for buf %u pool %d of channel, err = %d\n",
				i, pool_id, err);
			return err;
		}
	}

	return 0;
}

/*resume instance element, used in acore & mcu resume only*/
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
static void ipc_buf_chan_match( struct ipc_ring *push_ring,
			struct ipc_ring *pop_ring, uint16_t elem_num);
int32_t ipc_shm_resume_element(int32_t instance)
{
	struct ipc_shm_channel *chan = NULL;
	int32_t err = 0;
	struct ipc_queue *bd_queue;

	if ((instance >= INS_ENABLE_NUM) || (instance < 0)) {
		ipc_err("instance %d is invalid, out of [%d, %d]\n",
			instance, 0, INS_ENABLE_NUM);
		return -EINVAL;
	}
	for (int32_t ch = 0; ch < g_ipc_shm_priv_data[instance].num_chans; ch++) {
		chan = get_channel_priv(instance, ch);
		bd_queue = &chan->bd_queue;
		ipc_buf_chan_match(bd_queue->push_ring, bd_queue->pop_ring, bd_queue->elem_num);
		for (int32_t pl = 0; pl < chan->num_pools; pl++) {
			err = ipc_buf_pool_match(&chan->pools[pl], pl);
			if (err < 0) {
				ipc_err("ipc_buf_pool_match failed "
					"for ins %d chan %d pool %d, err = %d\n",
					instance, ch, pl, err);
				return err;
			}
		}
	}

	return 0;
}
#endif

/**
 * @ASIL{B}
 * @brief initialize one shared memory device
 *
 * @param[in] instance: instance id
 * @param[in] chan_id: channel index
 * @param[in] pool_id: ipc instance id
 * @param[in] local_shm: local channel shared memory address
 * @param[in] remote_shm: remote channel shared memory address
 * @param[in] cfg: channel configuration parameters
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ipc_buf_pool_init(int32_t instance, int32_t chan_id, int32_t pool_id,
		uint64_t local_shm, uint64_t remote_shm,
		uint64_t data_local_shm, uint64_t data_remote_shm,
		const struct ipc_instance_cfg *cfg)
{
	uint32_t queue_mem_size;
	int32_t err;
	struct ipc_shm_channel *chan = get_channel(instance, chan_id);
	struct ipc_shm_pool *pool = &chan->pools[pool_id];
	struct ipc_pool_info *pools_cfg = &cfg->custom_cfg.chans[chan_id].pools[pool_id];

	if (pools_cfg->num_bufs > (uint32_t)MAX_NUM_BUF_PER_POOL) {
		ipc_err("Too many buffers configured in pool. "
				"Increase MAX_NUM_BUF_PER_POOL if needed\n");

		return -EINVAL;
	}

	pool->num_bufs = pools_cfg->num_bufs;
	pool->buf_size = pools_cfg->buf_size;

	/* init pool bd_queue with push ring mapped at the start of local
	 * pool shm and pop ring mapped at start of remote pool shm
	 */
	err = ipc_queue_init(&pool->bd_queue, pool->num_bufs,
		(uint16_t)sizeof(struct ipc_shm_bd), local_shm, remote_shm);
	if (err != 0) {
		ipc_err("pool queue init failed\n");

		return err;
	}

	/* init local/remote buffer pool addrs */
	queue_mem_size = ipc_queue_mem_size(&pool->bd_queue);

	/* init actual local buffer pool addr */
	pool->ctrl_local_addr = local_shm + queue_mem_size;

	/* init actual remote buffer pool addr */
	pool->ctrl_remote_addr = remote_shm + queue_mem_size;

	pool->ctrl_size = queue_mem_size;
	pool->data_size = pools_cfg->buf_size * pools_cfg->num_bufs;
	pool->data_local_addr = data_local_shm;
	pool->data_remote_addr = data_remote_shm;

	/* check if pool fits into shared memory */
	if ((local_shm + pool->ctrl_size)
			> (ipc_os_get_ctrl_local_shm(instance)
				+ cfg->custom_cfg.ctrl_size)) {
		ipc_err("Not enough shared memory for pool %d from channel %d\n",
				pool_id, chan_id);

		return -ENOMEM;
	}

	if ((data_local_shm + pool->data_size)
			> (ipc_os_get_data_local_shm(instance)
				+ cfg->custom_cfg.data_size)) {
		ipc_err("Not enough shared memory for pool %d from channel %d\n",
				pool_id, chan_id);

		return -ENOMEM;
	}

	err = ipc_buf_pool_match(pool, pool_id);
	if (err < 0) {
		ipc_err("ipc_buf_pool_match failed for pool %d from channel %d, err = %d\n",
				pool_id, chan_id, err);
		return err;
	}

	ipc_dbg("ipc shm pool %d of chan %d initialized\n", pool_id, chan_id);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_param_channel_init(struct ipc_shm_channel *chan, struct ipc_channel_info *chan_cfg)
{
	if (chan == NULL) {
		ipc_err("chan is NULL\n");
		return -EINVAL;
	}

	if (chan_cfg == NULL) {
		ipc_err("NULL channel configuration argument\n");

		return -EINVAL;
	}

	if (chan_cfg->recv_callback == NULL) {
		ipc_err("Receive callback not specified\n");

		return -EINVAL;
	}

	if (chan_cfg->pools == NULL) {
		ipc_err("NULL buffer pool configuration argument\n");

		return -EINVAL;
	}

	if ((chan_cfg->num_pools < 1) ||
		(chan_cfg->num_pools > MAX_NUM_POOL_PER_CHAN)) {
		ipc_err("Number of pools must be between 1 and %d, num_pools[%d]\n",
				MAX_NUM_POOL_PER_CHAN, chan_cfg->num_pools);

		return -EINVAL;
	}

	return 0;
}

static void ipc_buf_chan_match( struct ipc_ring *push_ring,
			struct ipc_ring *pop_ring, uint16_t elem_num)
{
	/* automatic corrective measure!!!
	 * if the data is dirty, set the value to 0.
	 */
#ifdef IPC_UBOOT_DCACHE
	invalidate_dcache_range((unsigned long)(pop_ring),
		(unsigned long)((unsigned long)(pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_invalidate((const void *)pop_ring, sizeof(struct ipc_ring));
#endif
	if (pop_ring->read_idx >= elem_num) {
		ipc_dbg("chan shm data is dirty, remote read[%u] >= elem_num[%d], local write will set 0\n",
			pop_ring->read_idx, elem_num);
		push_ring->write_idx = 0u;
	} else {
		push_ring->write_idx = pop_ring->read_idx;
	}

	if (pop_ring->write_idx >= elem_num) {
		ipc_dbg("chan shm data is dirty, remote write[%u] >= elem_num[%d], local read will set 0\n",
			pop_ring->write_idx, elem_num);
		push_ring->read_idx = 0u;
	} else {
		push_ring->read_idx = pop_ring->write_idx;
	}
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(push_ring),
		(unsigned long)((unsigned long)(push_ring) + sizeof(struct ipc_ring)));
	flush_dcache_range((unsigned long)(pop_ring),
		(unsigned long)((unsigned long)(pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)push_ring, sizeof(struct ipc_ring));
	osal_dma_cache_clean((const void *)pop_ring, sizeof(struct ipc_ring));
#endif
}

/**
 * @ASIL{B}
 * @brief initialize shared memory IPC channel
 *
 * @param[in] instance: instance id
 * @param[in] chan_id: channel index
 * @param[in] local_shm: local channel shared memory address
 * @param[in] remote_shm: remote channel shared memory address
 * @param[in] cfg: channel configuration parameters
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t ipc_shm_channel_init(int32_t instance, int32_t chan_id,
		uint64_t local_shm, uint64_t remote_shm,
		uint64_t data_local_shm, uint64_t data_remote_shm,
		const struct ipc_instance_cfg *cfg)
{
	struct ipc_pool_info *pool_cfg;
	uint64_t ctrl_local_pool_shm;
	uint64_t ctrl_remote_pool_shm;
	uint64_t data_local_pool_shm;
	uint64_t data_remote_pool_shm;
	uint32_t queue_mem_size;
	uint32_t prev_buf_size = 0;
	uint16_t total_bufs = 0;
	int32_t err, i;
	struct ipc_shm_channel *chan = get_channel(instance, chan_id);
	struct ipc_channel_info *chan_cfg = &cfg->custom_cfg.chans[chan_id];
	struct ipc_queue *bd_queue;
	struct ipc_shm_pool *pools;

	err = check_param_channel_init(chan, chan_cfg);
	if (err < 0) {
		ipc_err("ipc_shm_channel_init invalid param, err = %d\n", err);
		return err;
	}

	/* save common channel parameters */
	chan->id = chan_id;
	chan->recv_callback = chan_cfg->recv_callback;
	chan->userdata = chan_cfg->userdata;
	chan->num_pools = chan_cfg->num_pools;
	chan->trans_flags = cfg->trans_flags;

	/* check that pools are sorted in ascending order by buf size
	 * and count total number of buffers from all pools
	 */
	for (i = 0; i < chan->num_pools; i++) {
		pool_cfg = &chan_cfg->pools[i];

		if (pool_cfg->buf_size < prev_buf_size) {
			ipc_err("Pools must be sorted in ascending order by buffer size\n");

			return -EINVAL;
		}
		prev_buf_size = pool_cfg->buf_size;
		total_bufs += pool_cfg->num_bufs;
	}

	/* init channel bd_queue with push ring mapped at the start of local
	 * channel shm and pop ring mapped at start of remote channel shm
	 */
	err = ipc_queue_init(&chan->bd_queue, total_bufs,
			     (uint16_t)sizeof(struct ipc_shm_bd),
			     local_shm, remote_shm);
	if (err != 0) {
		ipc_err("channel queue init failed\n");

		return err;
	}

	bd_queue = &chan->bd_queue;
	ipc_buf_chan_match(bd_queue->push_ring, bd_queue->pop_ring, bd_queue->elem_num);

	/* init&map buffer pools after channel bd_queue */
	queue_mem_size = ipc_queue_mem_size(&chan->bd_queue);
	ctrl_local_pool_shm = local_shm + queue_mem_size;
	ctrl_remote_pool_shm = remote_shm + queue_mem_size;
	data_local_pool_shm = data_local_shm;
	data_remote_pool_shm = data_remote_shm;

	/* check if pool fits into shared memory */
	if ((ctrl_local_pool_shm) > (ipc_os_get_ctrl_local_shm(instance)
		+ cfg->custom_cfg.ctrl_size)) {
		ipc_err("Not enough ctrl shared memory for channel %d\n",
				chan_id);

		return -ENOMEM;
	}

	if ((data_local_pool_shm) > (ipc_os_get_data_local_shm(instance)
		+ cfg->custom_cfg.data_size)) {
		ipc_err("Not enough data shared memory for channel %d\n",
				chan_id);

		return -ENOMEM;
	}

	for (i = 0; i < chan->num_pools; i++) {
		err = ipc_buf_pool_init(instance, chan_id, i,
				ctrl_local_pool_shm, ctrl_remote_pool_shm,
				data_local_pool_shm, data_remote_pool_shm,
				cfg);
		if (err != 0) {
			ipc_err("pool init failed\n");

			return err;
		}

		/* compute next pool local/remote shm base address */
		pools = &chan->pools[i];
		ctrl_local_pool_shm += pools->ctrl_size;
		ctrl_remote_pool_shm += pools->ctrl_size;
		data_local_pool_shm += pools->data_size;
		data_remote_pool_shm += pools->data_size;
	}

	ipc_dbg("ipc shm channel %d initialized\n", chan_id);

	return 0;
}

/* Get channel local mapped memory size */
static uint32_t get_chan_memmap_size(int32_t instance, int32_t chan_id)
{
	struct ipc_shm_channel *chan = get_channel(instance, chan_id);
	uint32_t size = 0;
	int32_t i;

	if (chan == NULL) {
		ipc_err("Invalid channel parameter\n");

		return (uint32_t)0;
	}
	/* channels: size of BD queue + size of buf pools */
	size = ipc_queue_mem_size(&chan->bd_queue);
	for (i = 0; i < chan->num_pools; i++) {
		size += chan->pools[i].ctrl_size;
	}

	return size;
}

/* Get channel data local mapped memory size */
static uint32_t get_chan_data_memmap_size(int32_t instance, int32_t chan_id)
{
	struct ipc_shm_channel *chan = get_channel(instance, chan_id);
	uint32_t size = 0;
	int32_t i;

	if (chan == NULL) {
		ipc_err("Invalid channel parameter\n");

		return (uint32_t)0;
	}
	/* channels data size*/
	for (i = 0; i < chan->num_pools; i++) {
		size += chan->pools[i].data_size;
	}

	return size;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t init_instance_shm(int32_t instance,
	struct ipc_instance_cfg *cfg)
{
	uint64_t ctrl_local_chan_shm;
	uint64_t ctrl_remote_chan_shm;
	uint64_t data_local_chan_shm;
	uint64_t data_remote_chan_shm;
	uint64_t ctrl_local_shm;
	uint32_t chan_ctrl_size;
	uint32_t chan_data_size;
	size_t chan_offset;
	int32_t err, i;
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spinlock_t *ins_shm_spinlock;
#endif
	osal_mutex_t *ins_shm_mutex;
#endif

	if (cfg == NULL) {
		ipc_err("cfg is NULL\n");

		return -EINVAL;
	}

	if ((cfg->custom_cfg.num_chans <= 0) ||
	    (cfg->custom_cfg.num_chans > MAX_NUM_CHAN_PER_INSTANCE)) {
		ipc_err("Number of channels must be between 1 and %d\n",
				MAX_NUM_CHAN_PER_INSTANCE);

		return -EINVAL;
	}

#ifdef IPC_SHM_INS_MUTEX
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	ins_shm_mutex = &g_ipc_shm_priv_data[instance].ins_shm_mutex;
	osal_mutex_lock(ins_shm_mutex);
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	ins_shm_spinlock = &g_ipc_shm_priv_data[instance].ins_shm_spinlock;
	osal_spin_lock(ins_shm_spinlock);
#endif
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (g_ipc_shm_priv_data[instance].ins_used_cnt > 0) {
		ipc_err("ipc shm instance:%d have initialized!\n", instance);
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
		osal_spin_unlock(ins_shm_spinlock);
#endif
		osal_mutex_unlock(ins_shm_mutex);
#endif
		return -EBUSY;
	}
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	osal_spin_unlock(ins_shm_spinlock);
#endif
#endif
	/* init OS specific resources */
	err = ipc_os_init(instance, cfg, ipc_shm_rx);
	if (err != 0) {
		ipc_err("ipc os init failed: %d\n", err);
#ifdef IPC_SHM_INS_MUTEX
		osal_mutex_unlock(ins_shm_mutex);
#endif
		return err;
	}

	/* global data stored at beginning of local shared memory */
	ctrl_local_shm = ipc_os_get_ctrl_local_shm(instance);

	/* init channels */
	chan_offset = sizeof(struct ipc_shm_global);
	ctrl_local_chan_shm = ctrl_local_shm + (uint64_t) chan_offset;
	ctrl_remote_chan_shm = ipc_os_get_ctrl_remote_shm(instance)
			+ (uint64_t) chan_offset;
	data_local_chan_shm = ipc_os_get_data_local_shm(instance);
	data_remote_chan_shm = ipc_os_get_data_remote_shm(instance);
	ipc_dbg("initializing channels...\n");
	for (i = 0; i < cfg->custom_cfg.num_chans; i++) {
		err = ipc_shm_channel_init(instance, i,
				ctrl_local_chan_shm, ctrl_remote_chan_shm,
				data_local_chan_shm, data_remote_chan_shm,
				cfg);
		if (err < 0) {
			ipc_err("ipc channel %d init failed: %d\n", i, err);
			break;
		}

		/* compute next channel local/remote shm base address */
		chan_ctrl_size = get_chan_memmap_size(instance, i);
		if (chan_ctrl_size == 0U) {
			ipc_err("ipc channel %d get_chan_memmap_size failed: %d\n", i, chan_ctrl_size);
			err = -EINVAL;
			break;
		}
		chan_data_size = get_chan_data_memmap_size(instance, i);
		if (chan_data_size == 0U) {
			ipc_err("ipc channel %d get_chan_data_memmap_size failed: %d\n", i, chan_data_size);
			err = -EINVAL;
			break;
		}
		ctrl_local_chan_shm += chan_ctrl_size;
		ctrl_remote_chan_shm += chan_ctrl_size;
		data_local_chan_shm += chan_data_size;
		data_remote_chan_shm += chan_data_size;
	}
	if (err < 0) {
		ipc_os_free(instance);
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		g_ipc_shm_priv_data[instance].global = NULL;
		for(;i >= 0; i--) {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			memset(&g_ipc_shm_priv_data[instance].channels[i], 0x0,
				sizeof(g_ipc_shm_priv_data[instance].channels[i]));
			/*Restore the lock to its initial state.*/
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			ipc_shm_channel_lock_init(&g_ipc_shm_priv_data[instance].channels[i]);
		}
#ifdef IPC_SHM_INS_MUTEX
		osal_mutex_unlock(ins_shm_mutex);
#endif
		return err;
	}

	/* save api params */
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].data_size = cfg->custom_cfg.data_size;
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].ctrl_size = cfg->custom_cfg.ctrl_size;
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].num_chans = cfg->custom_cfg.num_chans;
	/* global data stored at beginning of local shared memory */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].global = (struct ipc_shm_global *)ctrl_local_shm;
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].global->state = IPC_SHM_STATE_READY;
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(&g_ipc_shm_priv_data[instance].global->state),
			(unsigned long)((unsigned long)(&g_ipc_shm_priv_data[instance].global->state)
			+ sizeof(g_ipc_shm_priv_data[instance].global->state)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)&g_ipc_shm_priv_data[instance].global->state,
			sizeof(g_ipc_shm_priv_data[instance].global->state));
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_ipc_shm_priv_data[instance].ins_used_cnt++;

#ifdef IPC_SHM_INS_MUTEX
	osal_mutex_unlock(ins_shm_mutex);
#endif
	ipc_dbg("ipc shm initialized\n");

	return 0;
}

/**
 * @ASIL{B}
 * @brief initialize one shared memory device
 *
 * @param[in] instance: ipc instance id
 * @param[in] cfg: configuration parameters
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipc_shm_init_instance(int32_t instance,
	const struct ipc_instance_cfg *cfg)
{
	struct ipc_instance_cfg ipc_cfg;
	struct ipc_instance_info ipc_tmp;
	int32_t ret = 0;

	if (cfg == NULL) {
		ipc_err("cfg is NULL\n");
		return -EINVAL;
	}

	if ((instance >= INS_ENABLE_NUM) || (instance < 0)) {
		ipc_err("instance %d is invalid, out of [%d, %d]\n",
			instance, 0, INS_ENABLE_NUM);
		return -EINVAL;
	}

	ipc_cfg = *cfg;
	if ((cfg->custom_cfg.data_local_addr == 0UL) &&
	    (cfg->custom_cfg.data_remote_addr == 0UL) &&
	    (cfg->custom_cfg.ctrl_local_addr == 0UL) &&
	    (cfg->custom_cfg.ctrl_remote_addr == 0UL) &&
	    (cfg->custom_cfg.data_size == 0U) &&
	    (cfg->custom_cfg.ctrl_size == 0U)) {
		memset(&ipc_tmp, 0, sizeof(ipc_tmp));
		ret = ipc_os_get_def_shm_info(instance, &ipc_tmp);
		if (ret < 0) {
			ipc_err("instance %d get dts infor failed\n", instance);
			return -ENODEV;
		}
		ipc_cfg.custom_cfg.data_local_addr = ipc_tmp.data_local_addr;
		ipc_cfg.custom_cfg.data_remote_addr = ipc_tmp.data_remote_addr;
		ipc_cfg.custom_cfg.data_size = ipc_tmp.data_size;
		ipc_cfg.custom_cfg.ctrl_local_addr = ipc_tmp.ctrl_local_addr;
		ipc_cfg.custom_cfg.ctrl_remote_addr = ipc_tmp.ctrl_remote_addr;
		ipc_cfg.custom_cfg.ctrl_size = ipc_tmp.ctrl_size;
		ipc_dbg("instance %d using default dts infor:\n\
			data_local_addr[0x%llx]\n\
			data_remote_addr[0x%llx]\n\
			data_size[0x%x]\n\
			ctrl_local_addr[0x%llx]\n\
			ctrl_remote_addr[0x%llx]\n\
			ctrl_size[0x%x]\n",
			instance,
			(long long unsigned int)ipc_tmp.data_local_addr,
			(long long unsigned int)ipc_tmp.data_remote_addr,
			ipc_tmp.data_size,
			(long long unsigned int)ipc_tmp.ctrl_local_addr,
			(long long unsigned int)ipc_tmp.ctrl_remote_addr,
			ipc_tmp.ctrl_size
			);
	}

	ret = init_instance_shm(instance, &ipc_cfg);
	if (ret != 0) {
		ipc_err("instance%d init failed\n", instance);
	}
	return ret;
}

/**
 * @ASIL{B}
 * @brief release one instances of shared memory device
 *
 * @param[in] instance: ipc instance id
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipc_shm_free_instance(int32_t instance)
{
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	uint32_t ins_irq;
#endif

#ifdef IPC_SHM_INS_MUTEX
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	osal_mutex_lock(&g_ipc_shm_priv_data[instance].ins_shm_mutex);
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	osal_spin_lock(&g_ipc_shm_priv_data[instance].ins_shm_spinlock);
#endif
#endif
	/* check if instance must be free */
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (g_ipc_shm_priv_data[instance].ins_used_cnt <= 0) {
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		ipc_err("instance%d shm have been freed, the ins_used_cnt is %d\n",
			instance, g_ipc_shm_priv_data[instance].ins_used_cnt);
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		osal_spin_unlock(&g_ipc_shm_priv_data[instance].ins_shm_spinlock);
#endif
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		osal_mutex_unlock(&g_ipc_shm_priv_data[instance].ins_shm_mutex);
#endif
		return -EINVAL;
	} else {
#ifdef IPC_SHM_INS_MUTEX
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		osal_spin_unlock(&g_ipc_shm_priv_data[instance].ins_shm_spinlock);
#endif
#endif
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		if (g_ipc_shm_priv_data[instance].global->state == IPC_SHM_STATE_READY) {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			g_ipc_shm_priv_data[instance].global->state = IPC_SHM_STATE_CLEAR;
#ifdef IPC_UBOOT_DCACHE
			flush_dcache_range((unsigned long)(&g_ipc_shm_priv_data[instance].global->state),
				(unsigned long)((unsigned long)(&g_ipc_shm_priv_data[instance].global->state)
				+ sizeof(g_ipc_shm_priv_data[instance].global->state)));
#elif defined(IPC_FREERTOS)
			osal_dma_cache_clean((const void *)&g_ipc_shm_priv_data[instance].global->state,
				sizeof(g_ipc_shm_priv_data[instance].global->state));
#endif
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
			ins_irq = ipc_os_get_ins_irq(instance);
			disable_irq(ins_irq);
#endif
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			g_ipc_shm_priv_data[instance].ins_used_cnt--;
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			if (g_ipc_shm_priv_data[instance].ins_used_cnt == 0) {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				g_ipc_shm_priv_data[instance].global = NULL;
				ipc_os_free(instance);
			} else {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				ipc_info("instance%d shm still used, the ins_used_cnt is %d\n",
					instance, g_ipc_shm_priv_data[instance].ins_used_cnt);
			}
#if defined (IPC_LINUX_KERNEL) || defined(__QNX__)
			enable_irq(ins_irq);
#endif
		}
	}

#ifdef IPC_SHM_INS_MUTEX
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	osal_mutex_unlock(&g_ipc_shm_priv_data[instance].ins_shm_mutex);
#endif
	ipc_dbg("ipc shm instance %d released\n", instance);
	return 0;
}

/**
 * @ASIL{B}
 * @brief request a buffer for the given channel
 *
 * @param[in] instance: ipc instance id
 * @param[in] chan_id: channel index
 * @param[in] size: required size
 *
 * @return pointer to the buffer base address or NULL if buffer not found
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void *ipc_shm_acquire_buf(int32_t instance, int32_t chan_id, size_t size)
{
	struct ipc_shm_channel *chan;
	struct ipc_shm_pool *pool = NULL;
	struct ipc_shm_bd bd = {.pool_id = 0, .buf_id = 0u, .data_size = 0u};
	uint64_t buf_addr;
	int32_t pool_id;
	struct ipc_shm_global *remote_global;
	struct ipc_shm_priv *priv_data = &g_ipc_shm_priv_data[instance];

	if (size == 0u) {
		ipc_err("size is 0\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (ins_cnt_test_and_inc(priv_data) < 0) {
		ipc_err("instance %d ins_cnt_test_and_inc failed\n", instance);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* global data of remote at beginning of remote shared memory */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	remote_global = (struct ipc_shm_global *)ipc_os_get_ctrl_remote_shm(
			instance);

	/* check if remote is ready*/
	if (remote_global == NULL || remote_global->state != IPC_SHM_STATE_READY) {
		ipc_err("instance %d no ready\n", instance);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if ((chan_id < 0)
		|| (chan_id >= priv_data->num_chans)) {
		ipc_err("Channel id outside valid range: 0 - %d\n",
				priv_data->num_chans);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	chan = get_channel(instance, chan_id);
	lock_chn_acquire(chan);

	/* find first non-empty pool that accommodates the requested size */
	for (pool_id = 0; pool_id < chan->num_pools; pool_id++) {
		pool = &chan->pools[pool_id];

		/* check if pool buf size covers the requested size */
		if (size > pool->buf_size)
			continue;

		/* check if pool has any free buffers left */
		if (ipc_queue_pop(&pool->bd_queue, &bd) == 0)
			break;
	}

	if (pool_id == chan->num_pools) {
		dump_queue(&pool->bd_queue);
		ipc_err("No free buffer found in channel %d\n", chan_id);
		unlock_chn_acquire(chan);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	buf_addr = pool->data_local_addr +
		((uint64_t)bd.buf_id * (uint64_t)pool->buf_size);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("ch %d: pool %d: acquired buffer %d with address %#llx\n",
		chan_id, pool_id, bd.buf_id, (long long unsigned int)buf_addr);
	unlock_chn_acquire(chan);
	ins_cnt_dec_and_test(priv_data, instance);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return (void *)buf_addr;

err1:
	ins_cnt_dec_and_test(priv_data, instance);
err:
	return NULL;
}

/**
 * @ASIL{B}
 * @brief find the pool that owns the specified buffer
 *
 * @param[in] chan: channel pointer
 * @param[in] buf: buffer pointer
 * @param[in] remote: flag telling if buffer is from remote OS
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int16_t find_pool_for_buf(struct ipc_shm_channel *chan,
		uint64_t buf, int32_t remote)
{
	struct ipc_shm_pool *pool;
	uint64_t addr;
	int16_t pool_id;
	uint32_t pool_size;

	for (pool_id = 0; pool_id < chan->num_pools; pool_id++) {
		pool = &chan->pools[pool_id];

		addr = (remote == 1) ?
				pool->data_remote_addr : pool->data_local_addr;
		pool_size = pool->num_bufs * pool->buf_size;

		if ((buf >= addr) && (buf < (addr + pool_size)))
			return pool_id;
	}

	ipc_err("not found buffer\n");

	return -EINVAL;
}

/**
 * @ASIL{B}
 * @brief release a buffer for the given channel
 *
 * @param[in] instance: ipc instance id
 * @param[in] chan_id: channel index
 * @param[in] buf: buffer pointer
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipc_shm_release_buf(int32_t instance, int32_t chan_id, const void *buf)
{
	struct ipc_shm_channel *chan;
	struct ipc_shm_pool *pool;
	struct ipc_shm_bd bd;
	int32_t ret = 0;
	struct ipc_shm_priv *priv_data = &g_ipc_shm_priv_data[instance];
	int16_t pool_id;
	uint16_t buf_id;
	int32_t num_chans = priv_data->num_chans;

	ret = ins_cnt_test_and_inc(priv_data);
	if (ret < 0) {
		ipc_err("instance %d ins_cnt_test_and_inc failed\n", instance);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if ((chan_id < 0) || (chan_id >= num_chans)) {
		ipc_err("Channel id outside valid range: 0 - %d\n", num_chans);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	if (buf == NULL) {
		ipc_err("instance %d buf is null\n", instance);
		ret= -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	chan = get_channel(instance, chan_id);
	lock_chn_release(chan);

	/* Find the pool that owns the buffer */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	pool_id = find_pool_for_buf(chan, (uint64_t) buf, 1);
	if (pool_id == -EINVAL) {
		ipc_err("Buffer address %pK doesn't belong to channel %d\n",
				buf, chan_id);
		ret= -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	pool = &chan->pools[pool_id];
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	buf_id = (uint16_t)(((uint64_t)buf - pool->data_remote_addr) /
			pool->buf_size);
	bd.data_size = 0; /* reset size of written data in buffer */
	bd.pool_id = pool_id;
	bd.buf_id = buf_id;
	ret = ipc_queue_push(&pool->bd_queue, &bd);
	if (ret != 0) {
		if (ret == -ENOMEM) {
			dump_queue(&pool->bd_queue);
		}
		ipc_err("Unable to release buffer %d from pool %d from channel %d with address %pK :%d\n",
				buf_id, pool_id, chan_id, buf, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}
	unlock_chn_release(chan);
	ins_cnt_dec_and_test(priv_data, instance);

	return ret;

err2:
	unlock_chn_release(chan);
err1:
	ins_cnt_dec_and_test(priv_data, instance);
err:
	return ret;
}

/**
 * @ASIL{B}
 * @brief send data on given channel and notify remote
 *
 * @param[in] instance: ipc instance id
 * @param[in] chan_id: channel index
 * @param[in] buf: buffer pointer
 * @param[in] size: size of data written in buffer
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int32_t ipc_shm_tx(int32_t instance, int32_t chan_id, void *buf, size_t size)
{
	struct ipc_shm_channel *chan;
	struct ipc_shm_pool *pool;
	struct ipc_shm_bd bd;
	int32_t ret = 0;
	struct ipc_shm_global *remote_global;
	struct ipc_shm_priv *priv_data = &g_ipc_shm_priv_data[instance];
	int16_t pool_id;
	int32_t num_chans = priv_data->num_chans;

	ret = ins_cnt_test_and_inc(priv_data);
	if (ret < 0) {
		ipc_err("instance %d ins_cnt_test_and_inc failed\n", instance);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	/* global data of remote at beginning of remote shared memory */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	remote_global = (struct ipc_shm_global *)ipc_os_get_ctrl_remote_shm(instance);

	/* check if remote is ready*/
	if (remote_global == NULL || remote_global->state != IPC_SHM_STATE_READY) {
		ipc_err("instance %d no ready\n", instance);
		ret = -EAGAIN;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if ((chan_id < 0) || (chan_id >= num_chans)) {
		ipc_err("Channel id outside valid range: 0 - %d\n", num_chans);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if ((buf == NULL) || (size == 0u)) {
		ipc_err("instance %d buf is null or  size[%llu] is 0\n", instance, (long long unsigned int)size);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	chan = get_channel(instance, chan_id);
	lock_chn_send(chan);

	/* Find the pool that owns the buffer */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	pool_id = find_pool_for_buf(chan, (uint64_t) buf, 0);
	if (pool_id == -EINVAL) {
		ipc_err("Buffer address %pK doesn't belong to channel %d\n",
				buf, chan_id);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	pool = &chan->pools[pool_id];
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	bd.buf_id = (uint16_t) (((uint64_t) buf - pool->data_local_addr) / pool->buf_size);
	bd.data_size = (uint32_t) size;
	bd.pool_id = pool_id;
	/* push buffer descriptor in queue */
	ret = ipc_queue_push(&chan->bd_queue, &bd);
	if (ret != 0) {
		if (ret == -ENOMEM) {
			dump_queue(&chan->bd_queue);
		}
		ipc_err("Unable to push buffer descriptor in channel queue: %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	/* notify remote that data is available */
	ret = ipc_os_mbox_notify(instance);
	if (ret < 0) {
		ipc_err("send notify failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	unlock_chn_send(chan);
	ins_cnt_dec_and_test(priv_data, instance);

	return 0;
err2:
	unlock_chn_send(chan);
err1:
	ins_cnt_dec_and_test(priv_data, instance);
err:
	return ret;
}

/**
 * @ASIL{B}
 * @brief check whether remote is initialized
 *
 * @param[in] instance: ipc instance id
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_shm_is_remote_ready(int32_t instance)
{
	struct ipc_shm_global *remote_global;
	struct ipc_shm_priv *priv_data = &g_ipc_shm_priv_data[instance];

	lock_ins_shm(priv_data);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (g_ipc_shm_priv_data[instance].ins_used_cnt <= 0) {
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		ipc_err("instance%d shm have been freed, the ins_used_cnt is %d\n",
			instance, g_ipc_shm_priv_data[instance].ins_used_cnt);
		unlock_ins_shm(priv_data);
		return -EINVAL;
	}

	/* global data of remote at beginning of remote shared memory */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	remote_global = (struct ipc_shm_global *)ipc_os_get_ctrl_remote_shm(
			instance);

	if (remote_global->state != IPC_SHM_STATE_READY) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("instance %d no ready\n", instance);
		unlock_ins_shm(priv_data);
		return -EAGAIN;
	}

	unlock_ins_shm(priv_data);

	return 0;
}

/**
 * @ASIL{B}
 * @brief poll the channels for available messages to process
 *
 * @param[in] instance: ipc instance id
 *
 * @retval ">=0": number of messages processed
 * @retval "<0": error code
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_shm_poll_channels(int32_t instance)
{
#ifndef IPC_UBOOT
	ipc_err("instance %d no supported poll mode\n", instance);
	return -EINVAL;
#else
	struct ipc_shm_global *remote_global;

	if (g_ipc_shm_priv_data[instance].ins_used_cnt <= 0) {
		ipc_err("instance%d shm have been freed, the ins_used_cnt is %d\n",
			instance, g_ipc_shm_priv_data[instance].ins_used_cnt);
		return -EINVAL;
	}

	/* global data of remote at beginning of remote shared memory */
	remote_global = (struct ipc_shm_global *)ipc_os_get_ctrl_remote_shm(
			instance);

	/* check if remote is ready before polling */
	if (remote_global->state != IPC_SHM_STATE_READY) {
		ipc_err("instance %d no ready\n", instance);

		return -EAGAIN;
	}

	return ipc_os_poll_channels(instance);
#endif
}

#if defined(IPC_XOS)
void ipc_shm_clear_global_variables(void)
{
	memset((void *)&g_ipc_shm_priv_data, 0, sizeof(g_ipc_shm_priv_data));
}
#endif
