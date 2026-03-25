/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *				   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
//xos_internal.h must be included by defining XOS_INCLUDE_INTERNAL before including xos.h
#define XOS_INCLUDE_INTERNAL
#include <xtensa/xos.h>
#include <xtensa/xos_msgq.h>
#include <xtensa/xos_mutex.h>
#include <xtensa/xos_semaphore.h>
#include <errno.h>

#include "ipcf_hal.h"
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_data.h"
#include "hb_ipc_interface.h"
#include "ipc_os.h"

#define RX_MSGQ_ELEMENT_NUM		16
#define XOS_MSGQ_SIG			0x4d534751U // Valid object signature

struct ipc_shm_channel_t {
	/* dev info */
	uint32_t users;
	uint32_t channel_id;
	int32_t state;
	XosMutex channel_lock;  /* channel protect lock */

	/* tx */
	XosMutex txbuf_lock;	/* tx buf protect lock */

	/* rx */
	XosMsgQueue *rx_msgq_data;
	XosMsgQueue *rx_msgq_len;
	XosMutex rx_msgq_lock;
	XosSem sem_read;  /* callback ok completion */

	/* user callback*/
	XosMutex user_cb_lock; /* user callback lock*/
	user_cb_t user_cb; /* user callabck */
	uint8_t *user_data; /* user callback private data*/
	uint8_t *user_buf; /* user callback buffer*/
	uint32_t buf_size; /* user callback buffer size*/

	/* statistic info */
	struct ipc_statistic_t datalink_tx;
	struct ipc_statistic_t datalink_rx;
};

struct ipc_shm_data_t {
	uint32_t users;
	uint32_t instance;  /* instance */
	int32_t num_chans;
	struct ipc_shm_channel_t *channel; // channel
};

static struct ipc_shm_data_t g_ipc_shm_data[INS_ENABLE_NUM];

static int32_t hal_msgq_create(void** queue, uint32_t num, uint32_t size, uint16_t flags)
{
	int32_t ret = 0;

	if (queue == NULL) {
		IPCF_HAL_LOGERR("[x][x]invalid queueu: %p\n", queue);
		return -EINVAL;
	}

	if ((size % sizeof(uint32_t)) > 0U) {
		IPCF_HAL_LOGWARN("[x][x]size should algin 4: 0x%x\n", size);
		size = size + sizeof(uint32_t) - (size % sizeof(uint32_t));
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	*queue = malloc(sizeof(XosMsgQueue) + ((uint32_t)num * (uint32_t)size) - sizeof(uint32_t)); /*PRQA S 5118, 2706*/
	if (*queue == ((void *)0))
	{
		IPCF_HAL_LOGERR("[x][x]alloc message queue create failed, num:%d, size:0x%x\n", num, size);
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ret = xos_msgq_create((XosMsgQueue *)*queue, (uint16_t)num, (uint32_t)size, flags);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[x][x]message queue create failed, num:%d, size:0x%x\n", num, size);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(*queue);
		*queue = NULL;
	}

	return ret;
}

static int32_t hal_msgq_destroy(XosMsgQueue *queue)
{
	int32_t ret = 0;

	if (queue == NULL) {
		IPCF_HAL_LOGERR("[x][x]invalid queue: %p\n", queue);
		return -EINVAL;
	}

	ret = xos_msgq_delete((XosMsgQueue *)queue);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[x][x]queue delete failed\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(queue);

	return ret;
}

__attribute__((always_inline))
static inline uint32_t
xos_msgq_to_uint32(XosMsgQueue *arg)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return (uint32_t)arg;// parasoft-suppress MISRAC2012-RULE_11_4-a-4 "Type conversion checked"
}

//-----------------------------------------------------------------------------
//  Timer callback to handle wait timeouts.
//-----------------------------------------------------------------------------
#if XOS_OPT_WAIT_TIMEOUT
static void
msgq_wakeup_cb(void *arg)
{
	XosThread *thread = xos_voidp_to_threadp(arg);

	XOS_ASSERT(thread != XOS_NULL);

	// If the thread is already unblocked or blocked on something else
	// that will be handled inside xos_thread_wake().
	xos_thread_wake(thread, xos_blkon_msgq, XOS_ERR_TIMEOUT);
}
#endif

//-----------------------------------------------------------------------------
//  Push a message into the queue and wake a reader if needed. This must not
//  be called directly from application code.
//  NOTE: Must be called with interrupts disabled.
//-----------------------------------------------------------------------------
static int32_t
hb_msgq_put_int(XosMsgQueue *msgq, const uint8_t *msg, uint32_t len)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	XOS_ASSERT(IN_CRITICAL_SECTION != 0);

	if ((len == 0u) || (len > msgq->msize)) {
		ret = XOS_ERR_INVALID_PARAMETER;
	} else if ((msgq->flags & XOS_MSGQ_FULL) != 0U) {
		ret = XOS_ERR_MSGQ_FULL;
	}
	else {
		const uint8_t *src = msg;
		uint8_t *dst = (uint8_t *)&(msgq->msg[((msgq->head * msgq->msize) / sizeof(uint32_t))]);

		memcpy(dst, src, len);
		msgq->head++;
		if (msgq->head >= msgq->count) {
			msgq->head = 0U;
		}
		if (msgq->head == msgq->tail) {
			msgq->flags |= XOS_MSGQ_FULL;
		}
#if XOS_OPT_STATS
		msgq->num_send++;
#endif

#if (XTENSA_SWVERSION >= 1411000)
		xos_log_sysevent(XOS_SE_MSGQ_PUT,
				xos_log_tid(),
				xos_msgq_to_uint32(msgq));
#endif

		// If we have a read waiter then wake it. May cause immediate
		// context switch.
		if (msgq->readq.head != XOS_NULL) {
			xos_thread_wake(xos_q_pop(&msgq->readq), xos_blkon_msgq, XOS_OK);
		}

		ret = XOS_OK;
	}

	return ret;
}

//-----------------------------------------------------------------------------
//  Put a message into the queue. If called from thread context, block until
//  space is available or the timeout expires.
//-----------------------------------------------------------------------------
static int32_t
hb_msgq_put_timeout(XosMsgQueue *msgq, const uint8_t *msg, uint32_t len, uint64_t to_cycles)
{
	int32_t ret = XOS_OK;
	uint32_t ps;

#if XOS_OPT_WAIT_TIMEOUT
	XosTimer timer;
	bool timer_started = false;
#endif

	if ((msgq == XOS_NULL) || (msgq->sig != XOS_MSGQ_SIG) || (msg == XOS_NULL)) {
		return XOS_ERR_INVALID_PARAMETER;
	}

	ps = xos_critical_enter();
	ret = hb_msgq_put_int(msgq, msg, len);

	if ((INTERRUPT_CONTEXT) || (ret == XOS_OK) || (ret == XOS_ERR_INVALID_PARAMETER)) {
		xos_critical_exit(ps);
		return ret;
	}

	while (ret == XOS_ERR_MSGQ_FULL) {
#if XOS_OPT_WAIT_TIMEOUT
		// If specified and enabled, set up a timeout for the wait.
		// Set the timer on the first pass and check it for expiry
		// on subsequent passes.
		if (to_cycles > 0ULL) {
			if (!timer_started) {
				(void) xos_timer_init(&timer);
				ret = xos_timer_start(&timer,
							to_cycles,
							XOS_TIMER_DELTA | XOS_TIMER_FROM_NOW,
							&msgq_wakeup_cb,
							xos_curr_threadptr);
				if (ret != XOS_OK) {
					break;
				}

				timer_started = true;
			}
			else {
				// Timer was started, see if it expired.
				if (xos_timer_is_active(&timer) == 0) {
					ret = XOS_ERR_TIMEOUT;
					break;
				}
			}
		}
#else
		UNUSED(to_cycles);
#endif

		ret = xos_block(xos_blkon_msgq,
				&msgq->writeq,
				0,
				((msgq->flags & XOS_MSGQ_WAIT_FIFO) != 0U) ? 0 : 1);
#if XOS_OPT_STATS
		msgq->num_send_blks++;
#endif

		if (ret != XOS_OK) {
			break;
		}

		// This exit/enter sequence allows interrupts to be processed.
		xos_critical_exit(ps);
		ps = xos_critical_enter();
		ret = hb_msgq_put_int(msgq, msg, len);
	}

#if XOS_OPT_WAIT_TIMEOUT
	if (timer_started) {
		(void) xos_timer_stop(&timer);
	}
#endif

	xos_critical_exit(ps);

	return ret;
}

//-----------------------------------------------------------------------------
//  Pull a message from the queue and wake a writer if needed. This must not
//  be called directly from application code.
//  NOTE: Must be called with interrupts disabled.
//-----------------------------------------------------------------------------
static int32_t
hb_msgq_get_int(XosMsgQueue *msgq, uint8_t *msg, uint32_t len)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	XOS_ASSERT(IN_CRITICAL_SECTION != 0U);

	// Is queue empty ?
	if ((len == 0U) || (len > msgq->msize)) {
		ret = XOS_ERR_INVALID_PARAMETER;
	} else if ((msgq->tail == msgq->head) && ((msgq->flags & XOS_MSGQ_FULL) == 0U)) {
		ret = XOS_ERR_MSGQ_EMPTY;
	}
	else {
		uint8_t *src = (uint8_t *)&(msgq->msg[((msgq->tail * msgq->msize) / sizeof(uint32_t))] );
		uint8_t *dst = msg;

		memcpy(dst, src, len);
		msgq->tail++;
		if (msgq->tail >= msgq->count) {
			msgq->tail = 0U;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		msgq->flags &= ~XOS_MSGQ_FULL;
#if XOS_OPT_STATS
		msgq->num_recv++;
#endif

#if (XTENSA_SWVERSION >= 1411000)
		xos_log_sysevent(XOS_SE_MSGQ_GET,
				xos_log_tid(),
				xos_msgq_to_uint32(msgq));
#endif

		// If we have a write waiter then wake it. May cause immediate
		// context switch.
		if (msgq->writeq.head != XOS_NULL) {
			xos_thread_wake(xos_q_pop(&msgq->writeq), xos_blkon_msgq, XOS_OK);
		}

		ret = XOS_OK;
	}

	return ret;
}

//-----------------------------------------------------------------------------
//  Get a message from the queue. If in thread context, block until a message
//  is available or the timeout expires.
//-----------------------------------------------------------------------------
static int32_t
hb_msgq_get_timeout(XosMsgQueue *msgq, uint8_t *msg, uint32_t len, uint64_t to_cycles)
{
	int32_t ret = XOS_OK;
	uint32_t ps;

#if XOS_OPT_WAIT_TIMEOUT
	XosTimer timer;
	bool timer_started = false;
#endif

	if ((msgq == XOS_NULL) || (msgq->sig != XOS_MSGQ_SIG) || (msg == XOS_NULL)) {
		return XOS_ERR_INVALID_PARAMETER;
	}

	ps = xos_critical_enter();
	ret = hb_msgq_get_int(msgq, msg, len);

	if ((INTERRUPT_CONTEXT) || (ret == XOS_OK) || (ret == XOS_ERR_INVALID_PARAMETER)) {
		xos_critical_exit(ps);
		return ret;
	}

	while (ret == XOS_ERR_MSGQ_EMPTY) {
#if XOS_OPT_WAIT_TIMEOUT
		// If specified and enabled, set up a timeout for the wait.
		// Set the timer on the first pass and check it for expiry
		// on subsequent passes.
		if (to_cycles > 0ULL) {
			if (!timer_started) {
				(void) xos_timer_init(&timer);
				ret = xos_timer_start(&timer,
							to_cycles,
							XOS_TIMER_DELTA | XOS_TIMER_FROM_NOW,
							&msgq_wakeup_cb,
							xos_curr_threadptr);
				if (ret != XOS_OK) {
					break;
				}

				timer_started = true;
			}
			else {
				// Timer was started, see if it expired.
				if (xos_timer_is_active(&timer) == 0) {
					ret = XOS_ERR_TIMEOUT;
					break;
				}
			}
		}
#else
		UNUSED(to_cycles);
#endif

		ret = xos_block(xos_blkon_msgq,
				&msgq->readq,
				0,
				((msgq->flags & XOS_MSGQ_WAIT_FIFO) != 0U) ? 0 : 1);
#if XOS_OPT_STATS
		msgq->num_recv_blks++;
#endif

		if (ret != XOS_OK) {
			break;
		}

		// This exit/enter sequence allows interrupts to be processed.
		xos_critical_exit(ps);
		ps = xos_critical_enter();
		ret = hb_msgq_get_int(msgq, msg, len);
	}

#if XOS_OPT_WAIT_TIMEOUT
	if (timer_started) {
		(void) xos_timer_stop(&timer);
	}
#endif

	xos_critical_exit(ps);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CM_01
static void data_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	uint32_t avail = 0, len = 0;
	bool save_sta = false;
	struct ipc_shm_channel_t *channel = NULL;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	ipcfhal_ins = (struct ipc_shm_data_t *)userdata;
	if (NULL == ipcfhal_ins) {
		IPCF_HAL_LOGERR("[%d][%d] %s get_ipcfhal_ins_byins failed\n", instance, chan_id, __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}
	if ((uint32_t)instance != ipcfhal_ins->instance ||
		chan_id >= ipcfhal_ins->num_chans ||
		chan_id < 0) {
		IPCF_HAL_LOGERR("[%d][%d]ipcfhal callback param no match with userdata[ins %d num_ch %d]\n",
				instance, chan_id, ipcfhal_ins->instance, ipcfhal_ins->num_chans);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}

	channel = &ipcfhal_ins->channel[chan_id];
	if (channel == NULL || buf == NULL) {
		IPCF_HAL_LOGERR("[%d][%d]ipcfhal callback param invalid param, channel: 0x%p, buffer: 0x%p\n",
				instance, chan_id, channel, buf);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}

	if (channel->state == 0) {
		IPCF_HAL_LOGDEBUG("[%d][%d] %s channel is not enable\n", instance, chan_id, __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}

	xos_mutex_lock(&channel->user_cb_lock);
	if (channel->user_cb != NULL) {
		if (channel->user_buf == NULL || size > (uint64_t)channel->buf_size) {
			IPCF_HAL_LOGERR("[%d][%d] user_buf is NULL or size[%llu] > buf_size[%u]\n",
				instance, chan_id, size, channel->buf_size);
			xos_mutex_unlock(&channel->user_cb_lock);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto free_buffer;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		memcpy(channel->user_buf, buf, size);
		channel->user_cb(channel->user_data, instance, chan_id, channel->user_buf, size);
		xos_mutex_unlock(&channel->user_cb_lock);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}
	xos_mutex_unlock(&channel->user_cb_lock);

	if (size > (uint64_t)channel->rx_msgq_data->msize) {
		IPCF_HAL_LOGERR("[%d][%d]ipcfhal callback param invalid param, size[%llu] > msgq_size[%u]\n",
				instance, chan_id, size, channel->rx_msgq_data->msize);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_buffer;
	}
	//Judge whether fifo has free space before fifo in
	xos_mutex_lock(&channel->rx_msgq_lock);
	if (xos_msgq_full(channel->rx_msgq_len) == 0) {
		ret = xos_msgq_put_timeout(channel->rx_msgq_len, (uint32_t *)&size, 0);
		if (ret < 0) {
			IPCF_HAL_LOGDEBUG("[%d][%d] %s msg queue put len failed\n", instance, chan_id, __func__);
			xos_mutex_unlock(&channel->rx_msgq_lock);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto free_buffer;
		}
		ret = hb_msgq_put_timeout(channel->rx_msgq_data, buf, (uint32_t)size, 0);
		if (ret < 0) {
			IPCF_HAL_LOGDEBUG("[%d][%d] %s msg queue put data failed\n", instance, chan_id, __func__);
			(void)xos_msgq_get_timeout(channel->rx_msgq_len, &len, 0);
			xos_mutex_unlock(&channel->rx_msgq_lock);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto free_buffer;
		}
		save_sta = true;
		channel->datalink_rx.packages++;
		channel->datalink_rx.datalen += size;
	} else {
		IPCF_HAL_LOGDEBUG("[%d][%d] %s msg queue is full\n", instance, chan_id, __func__);
		channel->datalink_rx.err_cb++;
	}
	xos_mutex_unlock(&channel->rx_msgq_lock);

	if (save_sta) {
		ret = xos_sem_put(&channel->sem_read);
		if (ret < 0) {
			IPCF_HAL_LOGERR("sem put failed, ret:%d\n", ret);
		}
	} else {
		IPCF_HAL_LOGERR("[%d][%d] failed fifo in len %llu avail %u cnt %u.\n",
					instance, chan_id, size, avail, channel->datalink_rx.err_cb);
	}

free_buffer:
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] failed release buffer.\n", instance, chan_id);
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_init(struct ipc_shm_data_t *ipcfhal_ins,
					 uint32_t channel_id, uint32_t fifo_size, uint32_t pkg_size_max)
{
	int32_t ret = 0;
	uint32_t msg_element_num = 0;

	if (pkg_size_max == 0U) {
		IPCF_HAL_LOGERR("[%d][%d] %s: invalid pkg size max:%d.\n", ipcfhal_ins->instance, channel_id, __func__, pkg_size_max);
		return -EINVAL;
	}

	xos_mutex_lock(&ipcfhal_ins->channel[channel_id].channel_lock);
	if (ipcfhal_ins->channel[channel_id].state) {
		IPCF_HAL_LOGERR("[%d][%d] %s channel has been used.\n", ipcfhal_ins->instance, channel_id, __func__);
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);
		return -EINVAL;
	}

	ipcfhal_ins->channel[channel_id].state = 0; /* disable channel */
	ipcfhal_ins->channel[channel_id].channel_id = channel_id;

	if (0u == fifo_size) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		fifo_size = (uint32_t)DATA_FIFO_SIZE;
	}

	msg_element_num = fifo_size / pkg_size_max;
	if ((fifo_size % pkg_size_max) > 0U) {
		msg_element_num++;
	}

	ret = hal_msgq_create((void *)&ipcfhal_ins->channel[channel_id].rx_msgq_data, msg_element_num, pkg_size_max, XOS_MSGQ_WAIT_FIFO);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] rx msgq alloc failed.\n",
				ipcfhal_ins->instance, ipcfhal_ins->channel[channel_id].channel_id);
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);
		return -ENOMEM;
	}

	ret = hal_msgq_create((void *)&ipcfhal_ins->channel[channel_id].rx_msgq_len, msg_element_num, sizeof(uint32_t), XOS_MSGQ_WAIT_FIFO);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] rx msgq alloc failed.\n",
				ipcfhal_ins->instance, ipcfhal_ins->channel[channel_id].channel_id);
		(void)hal_msgq_destroy(ipcfhal_ins->channel[channel_id].rx_msgq_data);
		ipcfhal_ins->channel[channel_id].rx_msgq_data = NULL;
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);
		return -ENOMEM;
	}


	ipcfhal_ins->channel[channel_id].state = 1; /* enable channel */

	xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);
	IPCF_HAL_LOGINFO("[%d][%d] channel register success.\n",
			ipcfhal_ins->instance, ipcfhal_ins->channel[channel_id].channel_id);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_free(struct ipc_shm_data_t *ipcfhal_ins,
					uint32_t channel_id)
{
	xos_mutex_lock(&ipcfhal_ins->channel[channel_id].channel_lock);
	xos_mutex_lock(&ipcfhal_ins->channel[channel_id].txbuf_lock);
	xos_mutex_lock(&ipcfhal_ins->channel[channel_id].rx_msgq_lock);

	if (ipcfhal_ins->channel[channel_id].state == 0) {
		IPCF_HAL_LOGDEBUG("[%d][%d] %s channel has been release.\n", ipcfhal_ins->instance, channel_id, __func__);
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].rx_msgq_lock);
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].txbuf_lock);
		xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);
		return 0;
	}

	ipcfhal_ins->channel[channel_id].state = 0; /* disable channel */

	hal_msgq_destroy(ipcfhal_ins->channel[channel_id].rx_msgq_data);
	ipcfhal_ins->channel[channel_id].rx_msgq_data = NULL;
	hal_msgq_destroy(ipcfhal_ins->channel[channel_id].rx_msgq_len);
	ipcfhal_ins->channel[channel_id].rx_msgq_len = NULL;
	xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].rx_msgq_lock);

	/*free write res*/
	memset(&ipcfhal_ins->channel[channel_id].datalink_tx, 0, sizeof(struct ipc_statistic_t));
	xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].txbuf_lock);

	/*free read res*/
	memset(&ipcfhal_ins->channel[channel_id].datalink_rx, 0, sizeof(struct ipc_statistic_t));
	(void)xos_sem_put(&ipcfhal_ins->channel[channel_id].sem_read);
	(void)xos_sem_create(&ipcfhal_ins->channel[channel_id].sem_read, XOS_SEM_WAIT_FIFO, 0);

	/*channel member reset*/
	ipcfhal_ins->channel[channel_id].channel_id = 0;
	xos_mutex_unlock(&ipcfhal_ins->channel[channel_id].channel_lock);

	IPCF_HAL_LOGINFO("[%d][%d] channel un-register success.\n",
		 ipcfhal_ins->instance, channel_id);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_ipc_shm_channel_init(struct ipc_shm_data_t *ipc_shm_data, uint32_t buf_size)
{
	int32_t ret = 0, ch = 0, j = 0;
	int32_t error_flag = 0;
	uint8_t *user_buf = NULL;

	ipc_shm_data->users++;
	for (ch = 0; ch < ipc_shm_data->num_chans; ch++) {
		ipc_shm_data->channel[ch].user_data = NULL;
		ipc_shm_data->channel[ch].user_cb = NULL;
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		user_buf = (uint8_t *)malloc(buf_size);
		if (user_buf == NULL) {
			IPCF_HAL_LOGERR("[%d][%d] user_size[%u] alloc failed\n", ipc_shm_data->instance, ch, buf_size);
			error_flag = 1;
			ret = -1;
			break;
		}
		xos_mutex_create(&ipc_shm_data->channel[ch].channel_lock, 0, 0);
		xos_mutex_create(&ipc_shm_data->channel[ch].txbuf_lock, 0, 0);
		xos_mutex_create(&ipc_shm_data->channel[ch].rx_msgq_lock, 0, 0);
		xos_mutex_create(&ipc_shm_data->channel[ch].user_cb_lock, 0, 0);
		ret = xos_sem_create(&ipc_shm_data->channel[ch].sem_read, XOS_SEM_WAIT_FIFO, 0);
		if (ret != XOS_OK) {
			IPCF_HAL_LOGERR("[%d][%d], sem create failed.\n", ipc_shm_data->instance, ch);
			xos_mutex_delete(&ipc_shm_data->channel[ch].channel_lock);
			xos_mutex_delete(&ipc_shm_data->channel[ch].txbuf_lock);
			xos_mutex_delete(&ipc_shm_data->channel[ch].rx_msgq_lock);
			xos_mutex_delete(&ipc_shm_data->channel[ch].user_cb_lock);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(user_buf);
			error_flag = 1;
			break;
		}
		ipc_shm_data->channel[ch].user_buf = user_buf;
		ipc_shm_data->channel[ch].buf_size = buf_size;
		ipc_shm_data->channel[ch].state = 0; /* disable channel */
	}

	if (1 == error_flag) {
		for (j = 0; j < ch; j++) {
			xos_sem_delete(&ipc_shm_data->channel[j].sem_read);
			xos_mutex_delete(&ipc_shm_data->channel[j].channel_lock);
			xos_mutex_delete(&ipc_shm_data->channel[j].txbuf_lock);
			xos_mutex_delete(&ipc_shm_data->channel[j].rx_msgq_lock);
			xos_mutex_delete(&ipc_shm_data->channel[j].user_cb_lock);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(ipc_shm_data->channel[ch].user_buf);
		}
		ipc_shm_data->users--;
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hal_ipc_shm_channel_free(struct ipc_shm_data_t *ipc_shm_data)
{
	int32_t ret = 0;
	uint32_t ch = 0;

	for (ch = 0; ch < (uint32_t)ipc_shm_data->num_chans; ch++) {
		ret = hal_channel_manage_free(ipc_shm_data, ch);
		if (ret) {
			IPCF_HAL_LOGERR("[%d][%d] free failed, ret %d.\n", ipc_shm_data->instance, ch, ret);
		}
		xos_sem_delete(&ipc_shm_data->channel[ch].sem_read);
		xos_mutex_delete(&ipc_shm_data->channel[ch].txbuf_lock);
		xos_mutex_delete(&ipc_shm_data->channel[ch].channel_lock);
		xos_mutex_delete(&ipc_shm_data->channel[ch].rx_msgq_lock);
		xos_mutex_delete(&ipc_shm_data->channel[ch].user_cb_lock);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ipc_shm_data->channel[ch].user_buf);
	}
	ipc_shm_data->users = 0;
	ipc_shm_data->instance = 0;
	ipc_shm_data->num_chans = 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t get_ipcfhal_dev_resource(void)
{
	int32_t ret = 0, error_flag = 0;
	uint32_t i, j;
	struct ipc_pool_info pools;
	struct ipc_instance_cfg ipchal_usercfg = {
		.timeout = 0,
		.trans_flags = 0,
		.custom_cfg = {
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
		},
	};

	memset((void *)&g_ipc_shm_data, 0, sizeof(g_ipc_shm_data));
	for (i = 0; i < sizeof(g_ipcfhal_plat_dev)/sizeof(g_ipcfhal_plat_dev[0]); i++) {
		int32_t instance = g_ipcfhal_plat_dev[i].ipc_dev->instance;
		uint32_t num_chans = g_ipcfhal_plat_dev[i].num_chans;
		uint32_t num_bufs = g_ipcfhal_plat_dev[i].num_bufs;
		uint32_t buf_size = g_ipcfhal_plat_dev[i].buf_size;
		struct ipc_shm_channel_t *usr_ch = NULL;
		struct ipc_channel_info *chans = NULL;
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		usr_ch = (struct ipc_shm_channel_t *)malloc(sizeof(*usr_ch) * num_chans);
		if (usr_ch == NULL) {
			IPCF_HAL_LOGERR("[%d][x] usr_ch alloc failed\n", instance);
			error_flag = 1;
			break;
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		chans = (struct ipc_channel_info *)malloc(sizeof(*chans) * num_chans);
		if (chans == NULL) {
			IPCF_HAL_LOGERR("[%d][x] chans alloc failed\n", instance);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(usr_ch);
			error_flag = 1;
			break;
		}

		pools.num_bufs = (uint16_t)num_bufs;
		pools.buf_size = buf_size;
		// ipc channel init
		for (j = 0; j < num_chans; j ++) {
			chans[j].num_pools = IPCF_POOL_NUM_MAX;
			chans[j].pools = &pools;
			chans[j].recv_callback = data_callback;
			chans[j].userdata = (uint8_t *)(&g_ipc_shm_data[instance]);
		}
		g_ipc_shm_data[instance].instance = (uint32_t)instance;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		g_ipc_shm_data[instance].num_chans = num_chans;
		g_ipc_shm_data[instance].channel = usr_ch;
		ipchal_usercfg.custom_cfg.num_chans = (int32_t)num_chans;
		ipchal_usercfg.custom_cfg.chans = chans;
		ipchal_usercfg.mbox_chan_idx = instance;
		ret = hal_ipc_shm_channel_init(&g_ipc_shm_data[instance], buf_size);
		if (ret < 0) {
			IPCF_HAL_LOGERR("[%d][x] init failed, ret %d!\n", instance, ret);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(chans);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(usr_ch);
			error_flag = 1;
			break;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = hb_ipc_open_instance(g_ipc_shm_data[instance].instance, &ipchal_usercfg);
		if (ret < 0) {
			IPCF_HAL_LOGERR("[%d][x] open failed, ret %d!\n", instance, ret);
			hal_ipc_shm_channel_free(&g_ipc_shm_data[instance]);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(chans);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(usr_ch);
			error_flag = 1;
			break;
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(chans);
	}

	if (1 == error_flag) {
		for (j = 0; j < i; j++) {
			int32_t instance = g_ipcfhal_plat_dev[j].ipc_dev->instance;
			hb_ipc_close_instance(instance);
			hal_ipc_shm_channel_free(&g_ipc_shm_data[instance]);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(g_ipc_shm_data[instance].channel);
			g_ipc_shm_data[instance].channel = NULL;
		}
	}

	return ret;
}

static int32_t free_ipcfhal_dev_resource(void)
{
	struct ipc_shm_data_t *ipc_shm_data;

	for (uint32_t i = 0; i < sizeof(g_ipcfhal_plat_dev)/sizeof(g_ipcfhal_plat_dev[0]); i++) {
		int32_t instance = g_ipcfhal_plat_dev[i].ipc_dev->instance;
		ipc_shm_data = &g_ipc_shm_data[instance];
		if (NULL == ipc_shm_data)
			continue;
		(void)hb_ipc_close_instance(instance);
		hal_ipc_shm_channel_free(ipc_shm_data);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ipc_shm_data->channel);
		ipc_shm_data->channel = NULL;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipcf_channel_config(ipcfhal_chan_t *channel)
{
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	int32_t ret = 0;

	if (channel->instance >= INS_ENABLE_NUM ||
		channel->id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			channel->instance, channel->id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	ipcfhal_ins = &g_ipc_shm_data[channel->instance];
	if (ipcfhal_ins == NULL) {
		IPCF_HAL_LOGERR("[%d][%d] %s not init.\n",
			channel->instance, channel->id, __func__);
		return -EINVAL;
	}

	if (channel->id >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] %s out of [0, %d].\n",
			channel->instance, channel->id, __func__, ipcfhal_ins->num_chans);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hal_channel_manage_init(ipcfhal_ins, channel->id, channel->fifo_size, channel->ipcf_hal.pkg_size_max);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s manage init failed.\n",
			channel->instance, channel->id, __func__);
		return -EINVAL;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipcf_channel_deconfig(ipcfhal_chan_t *channel)
{
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	int32_t ret = 0;

	if (channel->instance >= INS_ENABLE_NUM ||
		channel->id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			channel->instance, channel->id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	ipcfhal_ins = &g_ipc_shm_data[channel->instance];
	if (ipcfhal_ins == NULL) {
		IPCF_HAL_LOGERR("[%d][%d] %s not init.\n",
			channel->instance, channel->id, __func__);
		return -EINVAL;
	}

	if (channel->id >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] %s out of [0, %d].\n",
			channel->instance, channel->id, __func__, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = hal_channel_manage_free(ipcfhal_ins, channel->id);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s manage deinit failed.\n",
			channel->instance, channel->id, __func__);
		return -EINVAL;
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipcfhal_send(int32_t instance, int32_t channel_id, const uint8_t *buffer, uint32_t size)
{
	int32_t ret = 0;
	uint8_t *tx_buf = NULL;
	int32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	/* param check */
	if (instance >= INS_ENABLE_NUM ||
		channel_id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			instance, channel_id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}
	ins = instance;
	ch = channel_id;
	ipcfhal_ins = &g_ipc_shm_data[instance];
	if (ipcfhal_ins == NULL) {
		IPCF_HAL_LOGERR("[%d][%d] %s get ipcfhal_ins failed\n", instance, channel_id, __func__);
		return -EINVAL;
	}
	if (ch >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] %s out of [0, %d].\n",
			ins, ch, __func__, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	/* write buf, need lock TX Buffer */
	xos_mutex_lock(&ipcfhal_ins->channel[ch].txbuf_lock);
	if (ipcfhal_ins->channel[ch].state == 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s channel is not enable.\n", ins, ch, __func__);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EAGAIN;
	}

	ret = hb_ipc_acquire_buf(ins, ch, size, &tx_buf);
	if (NULL == tx_buf || ret < 0) {
		ipcfhal_ins->channel[ch].datalink_tx.err_acq++;
		IPCF_HAL_LOGERR("[%d][%d] can't obtain buf size %u from channel cnt %u.\n",
				ins, ch, size, ipcfhal_ins->channel[ch].datalink_tx.err_acq);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EAGAIN;
	}

	memcpy(tx_buf, buffer, size);
	ret = hb_ipc_send(ins, ch, tx_buf, size);
	if (ret < 0) {
		ipcfhal_ins->channel[ch].datalink_tx.err_shm_tx++;
		IPCF_HAL_LOGERR("[%d][%d] tx size %u failed, ret %d cnt %u.\n",
				ins, ch, size, ret, ipcfhal_ins->channel[ch].datalink_tx.err_shm_tx);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EBADE;
	}

	ipcfhal_ins->channel[ch].datalink_tx.packages++;
	ipcfhal_ins->channel[ch].datalink_tx.datalen += size;

	xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
	IPCF_HAL_LOGDEBUG("[%d][%d] tx size %u success, ret %d.\n", ins, ch, size, ret);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return size;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipcfhal_sendv(int32_t instance, int32_t channel_id, struct ipcf_bufv *bufv, uint32_t bufv_num)
{
	int32_t ret = 0;
	uint8_t *tx_buf = NULL;
	int32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	uint32_t bufv_idx;
	uint32_t size = 0;

	/* param check */
	if (instance >= INS_ENABLE_NUM ||
		channel_id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			instance, channel_id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}
	ins = instance;
	ch = channel_id;
	ipcfhal_ins = &g_ipc_shm_data[instance];
	if (ipcfhal_ins == NULL) {
		IPCF_HAL_LOGERR("[%d][%d] %s get ipcfhal_ins failed\n", instance, channel_id, __func__);
		return -EINVAL;
	}
	if (ch >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] %s out of [0, %d].\n",
			ins, ch, __func__, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	/* get buf total size */
	for (bufv_idx = 0; bufv_idx < bufv_num; bufv_idx++) {
		size += bufv[bufv_idx].size;
	}

	/* write buf, need lock TX Buffer */
	xos_mutex_lock(&ipcfhal_ins->channel[ch].txbuf_lock);
	if (ipcfhal_ins->channel[ch].state == 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s channel is not enable.\n", ins, ch, __func__);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EAGAIN;
	}

	ret = hb_ipc_acquire_buf(ins, ch, size, &tx_buf);
	if (NULL == tx_buf || ret < 0) {
		ipcfhal_ins->channel[ch].datalink_tx.err_acq++;
		IPCF_HAL_LOGERR("[%d][%d] can't obtain buf size %u from channel cnt %u.\n",
				ins, ch, size, ipcfhal_ins->channel[ch].datalink_tx.err_acq);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EAGAIN;
	}

	size = 0;
	for (bufv_idx = 0; bufv_idx < bufv_num; bufv_idx++) {
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
		memcpy(&tx_buf[size], bufv[bufv_idx].base, bufv[bufv_idx].size);
		size += bufv[bufv_idx].size;
	}

	ret = hb_ipc_send(ins, ch, tx_buf, size);
	if (ret < 0) {
		ipcfhal_ins->channel[ch].datalink_tx.err_shm_tx++;
		IPCF_HAL_LOGERR("[%d][%d] tx size %u failed, ret %d cnt %u.\n",
				ins, ch, size, ret, ipcfhal_ins->channel[ch].datalink_tx.err_shm_tx);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
		return -EBADE;
	}

	ipcfhal_ins->channel[ch].datalink_tx.packages++;
	ipcfhal_ins->channel[ch].datalink_tx.datalen += size;

	xos_mutex_unlock(&ipcfhal_ins->channel[ch].txbuf_lock);
	IPCF_HAL_LOGDEBUG("[%d][%d] tx size %u success, ret %d.\n", ins, ch, size, ret);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return size;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ipcfhal_recv(int32_t instance, int32_t channel_id, uint8_t *buffer, uint32_t size, int32_t timeout)
{
	int32_t ret = 0;
	uint32_t frame_len = 0;
	int32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	if (instance >= INS_ENABLE_NUM ||
		channel_id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			instance, channel_id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	ins = instance;
	ch = channel_id;
	ipcfhal_ins = &g_ipc_shm_data[instance];

	if (NULL == ipcfhal_ins) {
		IPCF_HAL_LOGERR("[%d][%d] %s get ipcfhal_ins failed\n", instance, channel_id, __func__);
		return -EINVAL;
	}
	if (ch >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] %s out of [0, %d].\n",
			ins, ch, __func__, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	/* channel state check */
	if (ipcfhal_ins->channel[ch].state == 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s channel is not enable.\n", ins, ch, __func__);
		return -EAGAIN;
	}

	if (timeout == 0) {
		if (xos_sem_tryget(&ipcfhal_ins->channel[ch].sem_read)) {
			IPCF_HAL_LOGERR("[%d][%d] %s get sem failed\n", ins, ch, __func__);
			return -EAGAIN;
		}
	} else if (timeout < 0) {
		if (xos_sem_get(&ipcfhal_ins->channel[ch].sem_read)) {
			return -ERESTART;
		}
	} else {
		timeout = timeout > IPCF_TIMEOUT_MAX ? IPCF_TIMEOUT_MAX : timeout;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (xos_sem_get_timeout(&ipcfhal_ins->channel[ch].sem_read, \
				xos_msecs_to_cycles(timeout))) {
			IPCF_HAL_LOGDEBUG("[%d][%d] read timeout %d.\n", ins, ch, timeout);
			return -ETIMEDOUT;
		}
	}
	// get frame len from len_fifo
	xos_mutex_lock(&ipcfhal_ins->channel[ch].channel_lock);

	/* channel state check */
	if (ipcfhal_ins->channel[ch].state == 0) {
		IPCF_HAL_LOGERR("[%d][%d] %s channel is not enable.\n", ins, ch, __func__);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].channel_lock);
		return -EAGAIN;
	}

	ret = xos_msgq_get_timeout(ipcfhal_ins->channel[ch].rx_msgq_len, &frame_len, 0);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] get rx msgq len failed, ret = %d\n", ins, ch, ret);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].channel_lock);
		return -EFAULT;
	}

	if ((size < frame_len) || (frame_len > ipcfhal_ins->channel[ch].rx_msgq_data->msize)) {
		IPCF_HAL_LOGERR("[%d][%d] rx fifo data len too long, throw it, size[%u] frame_len[%u] msize[%u]\n",
				ins, ch, size, frame_len, ipcfhal_ins->channel[ch].rx_msgq_data->msize);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].channel_lock);
		return -EMSGSIZE;
	}

	ret = hb_msgq_get_timeout(ipcfhal_ins->channel[ch].rx_msgq_data, buffer, frame_len, 0);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[%d][%d] get rx msgq data failed, ret = %d\n", ins, ch, ret);
		xos_mutex_unlock(&ipcfhal_ins->channel[ch].channel_lock);
		return -EFAULT;
	}
	xos_mutex_unlock(&ipcfhal_ins->channel[ch].channel_lock);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return frame_len;
}

int32_t ipcfhal_init(void)
{
	int32_t ret = 0;

	ret = get_ipcfhal_dev_resource();
	if (ret < 0) {
		IPCF_HAL_LOGERR("ipcfhal init failed.\n");
		return ret;
	}
	IPCF_HAL_LOGINFO("ipcfhal_init done.\n");

	return ret;
}

int32_t ipcfhal_deinit(void)
{
	int32_t ret = 0;

	ret = free_ipcfhal_dev_resource();
	if (ret < 0) {
		IPCF_HAL_LOGERR("ipcfhal deinit failed.\n");
		return ret;
	}
	IPCF_HAL_LOGINFO("ipcfhal deinit done.\n");

	return ret;
}

int32_t ipcfhal_register_callback(int32_t instance, int32_t channel_id,
				  uint8_t *user_data, user_cb_t user_cb)
{
	int32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	/* param check */
	if (instance >= INS_ENABLE_NUM ||
		channel_id >= IPCF_CHAN_NUM_MAX) {
		IPCF_HAL_LOGERR("[%d][%d] %s instance out of [0, %d] or channel out of [0, %d].\n",
			instance, channel_id, __func__, INS_ENABLE_NUM, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	ins = instance;
	ch = channel_id;
	ipcfhal_ins = &g_ipc_shm_data[ins];
	if (ch >= ipcfhal_ins->num_chans) {
		IPCF_HAL_LOGERR("[%d][%d] out of [0, %d].\n",
			ins, ch, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	/* register callabck, need lock*/
	xos_mutex_lock(&ipcfhal_ins->channel[ch].user_cb_lock);
	ipcfhal_ins->channel[ch].user_data = user_data;
	ipcfhal_ins->channel[ch].user_cb = user_cb;
	xos_mutex_unlock(&ipcfhal_ins->channel[ch].user_cb_lock);
	IPCF_HAL_LOGDEBUG("[%d][%d] register callback success\n", ins, ch);

	return 0;
}
