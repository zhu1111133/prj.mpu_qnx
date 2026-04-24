/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file mbox_os.h
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include <string.h>
#include <stdlib.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos_common.h>

#include "mbox_os.h"
#include "hb_mbox.h"
#include "mbox_common.h"
#include "hb_vdsp_common.h"
#include "platform.h"
#include "hb_hardware_cfg.h"

/*timeout parameter*/
#define DEFAULT_TIMEOUT			(1)/**< default timeout value*/
#define UDELAY_TIME			(1)/**< udelay time*/
#define TIME_FACTOR			(1000)/**< time factor, ms to s*/

/*softirq thread*/
/**
 * The J6B fusa version of libxos.a will increase the usage of thread stacks.
*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define MBOX_SOFTIRQ_STACK_SIZE		(XOS_STACK_MIN_SIZE + 1024 * 20)/**< softirq thread stack size*/
#else
#define MBOX_SOFTIRQ_STACK_SIZE		(XOS_STACK_MIN_SIZE + 1024 * 10)/**< softirq thread stack size*/
#endif
#define MBOX_SOFTIRQ_PRIORITY		(10)/**< softirq thread priority*/
#define MBOX_SEM_MAX			(1)/**< maximum count of semaphore*/

/**
 * @enum mbox_state
 * Describe mailbox state
 */
enum mbox_state {
	MBOX_FREE = 0u,/**< mailbox used*/
	MBOX_USED = 1u,/**< mailbox free and can be used*/
	MBOX_ERROR = 2u,/**< there are some errors*/
};

/**
 * @struct mbox_os_chan
 * Define the descriptor of os mailbox channel
 * @NO{S17E09C06}
 */
struct mbox_os_chan {
	uint8_t ipcm_id;/**< ipcm id*/
	uint8_t chan_id;/**< channel id*/
	uint8_t send_mbox_id;/**< used to send msg, be inited by local core*/
	uint8_t recv_mbox_id;/**< used to recv msg, be inited by remote core*/
	uint8_t local_id;/**< local core id*/
	uint8_t remote_id;/**< remote core id*/
	uint32_t local_ack_link_mode;/**< PL320 mode, including auto ack and auto link*/
	uint32_t timeout;/**< waiting ACK time, =0 default time, >0 specific time*/
	uint32_t trans_flags;/**< bit[0]: =0, async, =1, sync;
				  bit[1]: reserved;
				  bit[2]: =0, sleep waiting, =1, spin waiting;
				  bit[31:3]: reserved*/
	mbox_cb_t rx_cb;/**< recevied callback function*/
	void *rx_cb_arg;/**< recevied callback arguments*/
	uint32_t rx_data[NUM_DATA_PER_IPCM];/**< recevied user data*/
	uint32_t size;/**< recevied userdata size*/
	uint32_t state;/**< channel state*/
	uint32_t irq;/**< irq number*/
	XosSem tx_sem;/**< tx sem*/
	XosSem softirq_sem;/**< softirq sem*/
	XosThread softirq_thread;/**< softirq thread*/
	uint8_t softirq_stack[MBOX_SOFTIRQ_STACK_SIZE] __attribute__((aligned(8)));/**< softirq thread stack*/
	XosMutex tx_lock;/**< tx lock*/
};

/**
 * @struct mbox_os_ipcm
 * Define the descriptor of os ipcm
 * @NO{S17E09C06}
 */
struct mbox_os_ipcm {
	uint8_t *base;/**< ipcm base address*/
	uint32_t state;/**< ipcm state*/
	struct mbox_os_chan ch[NUM_CHAN_PER_IPCM];/**< mailbox channel*/
};

/*os specific private data*/
static struct mbox_os_ipcm g_priv[NUM_IPCM] = {
	{
		.base = 0,
		.state = (uint32_t)MBOX_FREE,
	},
};

/*ipcm base address arry*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const uint32_t IPCM_BASE_ARRY[NUM_IPCM] = {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	CPU_IPCM0_BASE
#else
	CPU_IPCM1_BASE
#endif
};

static inline uint8_t *os_get_ipcmbase(uint8_t ipcm_id)
{
	return g_priv[ipcm_id].base;
}

static inline void mbox_chan_txdone(struct mbox_os_chan *chan, int32_t status)
{
	if (status >= 0) {
		//todo:complete
	}
}

static inline void mbox_chan_received_data(struct mbox_os_chan *chan)
{
	if (chan->rx_cb != NULL) {
		chan->rx_cb(chan->rx_cb_arg, chan->ipcm_id, chan->chan_id,
			   (void *)chan->rx_data);
	}
}

static int32_t mbox_softirq(void *arg, int32_t wake_value)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mbox_os_chan *chan = (struct mbox_os_chan *)arg;
	uint8_t *ipcmbase;

	(void)wake_value;
	while(xos_sem_test(&chan->softirq_sem) >= 0 && hb_is_thread_stop() != 1) {
		mbox_dbg("softirq...\n");
		/* wait for signal from interrupt handler */
		xos_sem_get(&chan->softirq_sem);
		ipcmbase = os_get_ipcmbase(chan->ipcm_id);
		(void)mbox_chan_received_data(chan);
		if (chan->trans_flags & (uint32_t)MBOX_SYNC_TRANS) {
			(void)com_ack_notify(ipcmbase, chan->recv_mbox_id);
		}

		mbox_dbg("enableirq...\n");
		(void)xos_interrupt_enable(chan->irq);
	}

	mbox_dbg("softirq thread end\n");

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hb_mbox_handler(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mbox_os_chan *chan = (struct mbox_os_chan *)arg;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	uint32_t i = 0;

	mbox_dbg("handler...\n");
	if (arg == NULL) {
		mbox_err("handler arg is NULL\n");
		return;
	}
	(void)xos_interrupt_disable(chan->irq);
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);

	/*ack irq handle*/
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_ipcmmis(ipcmbase, chan->local_id) & (uint32_t)BIT(chan->send_mbox_id)) != 0U &&
			com_get_sendreg(ipcmbase, chan->send_mbox_id) == ACK_NOTIFY){
		mbox_dbg("pl320 get ack irq\n");
		(void)com_clear_sendreg(ipcmbase, chan->send_mbox_id);
		/* schedule send completion */
		xos_sem_put_max(&chan->tx_sem, MBOX_SEM_MAX);
	}

	/*recv irq handle*/
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_ipcmmis(ipcmbase, chan->local_id) & (uint32_t)BIT(chan->recv_mbox_id)) != 0U &&
		com_get_sendreg(ipcmbase, chan->recv_mbox_id) == SEND_NOTIFY){
		mbox_dbg("pl320 get recv irq\n");
		(void)com_clear_sendreg(ipcmbase, chan->recv_mbox_id);
		data_addr = com_get_mboxdata_addr(ipcmbase, chan->recv_mbox_id, 0);
		for (i = 0; i < NUM_DATA_PER_IPCM; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			chan->rx_data[i] = os_read_register(data_addr + i * sizeof(uint32_t));
		}
		if (chan->rx_data[NUM_DATA_PER_IPCM - 1U] != chan->recv_mbox_id) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			mbox_err("mbox channel consistency check error, irq chan is %d, data chan is %d\n",
					chan->recv_mbox_id, chan->rx_data[NUM_DATA_PER_IPCM - 1]);
			return;
		}

		if (MBOX_BOOT_IRQ == (int32_t)chan->irq) {
			(void)mbox_chan_received_data(chan);
			if (chan->trans_flags & (uint32_t)MBOX_SYNC_TRANS) {
				(void)com_ack_notify(ipcmbase, chan->recv_mbox_id);
			}
			(void)xos_interrupt_enable(chan->irq);
		} else {
			/* schedule deferred interrupt handler */
			xos_sem_put_max(&chan->softirq_sem, MBOX_SEM_MAX);
		}
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void get_chan_data(uint8_t ipcm_id, uint8_t chan_id, struct user_chan_cfg *ucfg)
{
	struct mbox_os_chan *chan;

	chan = &g_priv[ipcm_id].ch[chan_id];
	chan->ipcm_id = ipcm_id;
	chan->chan_id = chan_id;
	chan->timeout = ucfg->timeout;
	chan->trans_flags = ucfg->trans_flags;
	chan->rx_cb = ucfg->rx_cb;
	chan->rx_cb_arg = ucfg->rx_cb_arg;
	chan->send_mbox_id = ucfg->cdev->send_mbox_id;
	chan->recv_mbox_id = ucfg->cdev->recv_mbox_id;
	chan->local_id = ucfg->cdev->local_id;
	chan->remote_id = ucfg->cdev->remote_id;
	chan->local_ack_link_mode = ucfg->cdev->local_ack_link_mode;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t open_mbox(struct mbox_os_chan *chan)
{
	int32_t ret;
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if (com_get_src(ipcmbase, chan->send_mbox_id) != 0U) {
		mbox_err("mailbox %d channel %d busy\n",
			  chan->ipcm_id, chan->send_mbox_id);

		return -EBUSY;
	}

	ret = com_set_src(ipcmbase, chan->send_mbox_id, chan->local_id);
	if (ret < 0) {
		mbox_err("taken src register failed: %d\n", ret);

		return ret;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_src(ipcmbase, chan->send_mbox_id) & (uint32_t)BIT(chan->local_id)) == 0U) {
		mbox_err("mailbox %d channel %d was occupied\n",
			  chan->ipcm_id, chan->send_mbox_id);

		return -EBUSY;
	}

	(void)com_set_dst(ipcmbase, chan->send_mbox_id, chan->remote_id);
	(void)com_set_mode(ipcmbase, chan->send_mbox_id, chan->local_ack_link_mode);
	//register interrupt irq and hanlder
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((chan->trans_flags & (uint32_t)MBOX_SPIN_WAIT) &&
	    (chan->trans_flags & (uint32_t)MBOX_SYNC_TRANS)) {
		(void)com_disable_irq(ipcmbase, chan->send_mbox_id, chan->local_id);
	} else {
		(void)com_enable_irq(ipcmbase, chan->send_mbox_id, chan->local_id);
	}
	(void)com_enable_irq(ipcmbase, chan->send_mbox_id, chan->remote_id);
	mbox_dbg("txmbox %d, txsrc %d, txdst %d, txmod %d\n",
	 	  chan->send_mbox_id, chan->local_id, chan->remote_id,
		  chan->local_ack_link_mode);

	return 0;
}

static int32_t close_mbox(struct mbox_os_chan *chan)
{
	int32_t ret;
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_src(ipcmbase, chan->send_mbox_id) & (uint32_t)BIT(chan->local_id)) != 0U) {
		ret = com_clear_src(ipcmbase, chan->send_mbox_id, chan->local_id);
		if (ret < 0){
			mbox_err("clear src register failed: %d\n", ret);

			return ret;
		}
	}

	if (com_get_src(ipcmbase, chan->send_mbox_id) != 0U){
		mbox_err("mailbox free failed\n");

		return -EINVAL;
	}

	return 0;
}

static int32_t flush_mbox(struct mbox_os_chan *chan)
{
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_ipcmris(ipcmbase, chan->local_id) & (uint32_t)BIT(chan->send_mbox_id)) != 0U &&
	     com_get_sendreg(ipcmbase, chan->send_mbox_id) == (uint32_t)ACK_NOTIFY){
		mbox_dbg("pl320 check chan ack valid\n");
		(void)com_clear_sendreg(ipcmbase, chan->send_mbox_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		return (uint32_t)BIT(chan->send_mbox_id);
	}

	return 0;
}

/**
 * @ASIL{B}
 * @brief os specific open mailbox channel
 *
 * @param[in] ipcm_id: ipcm id
 * @param[in] chan_id: channel id
 * @param[in] ucfg: user configuation
 *
 * @retval "0": success
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t os_mbox_open_chan(uint8_t ipcm_id, uint8_t chan_id, struct user_chan_cfg *ucfg)
{
	int32_t ret;
	struct mbox_os_chan *chan;
	xos_thread_state_t thread_state;

	chan = &g_priv[ipcm_id].ch[chan_id];
	if (g_priv[ipcm_id].state != (uint32_t)MBOX_USED || chan->state != (uint32_t)MBOX_FREE) {
		mbox_err("ipcm_id %d chan_id %d has been opened by others\n", ipcm_id, chan_id);
		return -EINVAL;
	}

	(void)get_chan_data(ipcm_id, chan_id, ucfg);
	ret = open_mbox(chan);
	if (ret < 0) {
		mbox_err("ipcm_id %d chan_id %d open mbox failed: %d\n",
			  ipcm_id, chan_id, ret);
		return ret;
	}

	/* enable_irq*/
	chan->irq = ucfg->cdev->irq;
	ret = xos_mutex_create(&chan->tx_lock, 0, 0);
	if (ret < 0) {
		mbox_err("ipcm_id %d chan_id %d xos_mutex_create failed: %d\n",
					  ipcm_id, chan_id, ret);
		return ret;
	}
	/* make sure the softirq thread was not initialized already */
	thread_state = xos_thread_get_state(&chan->softirq_thread);
	if (thread_state != XOS_THREAD_STATE_INVALID
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		xos_mutex_delete(&chan->tx_lock);
		return 0;
	}

	ret = xos_sem_create(&chan->tx_sem, XOS_SEM_WAIT_PRIORITY, 0);
	if (ret != XOS_OK) {
		xos_mutex_delete(&chan->tx_lock);
		return -ENOMEM;
	}

	ret = xos_sem_create(&chan->softirq_sem, XOS_SEM_WAIT_PRIORITY, 0);
	if (ret != XOS_OK) {
		xos_sem_delete(&chan->tx_sem);
		xos_mutex_delete(&chan->tx_lock);
		return -ENOMEM;
	}

#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(chan->softirq_stack, sizeof(chan->softirq_stack)/sizeof(chan->softirq_stack[0]));
#endif
	ret = xos_thread_create(&chan->softirq_thread, NULL, mbox_softirq,
				(void *)chan, "softirq", chan->softirq_stack,
				sizeof(chan->softirq_stack)/sizeof(chan->softirq_stack[0]), MBOX_SOFTIRQ_PRIORITY,
				NULL, 0);
	if (ret != XOS_OK) {
		xos_sem_delete(&chan->softirq_sem);
		xos_sem_delete(&chan->tx_sem);
		xos_mutex_delete(&chan->tx_lock);

		return -ENOMEM;
	}

	//irq handler
	ret = xos_register_interrupt_handler(chan->irq, (XosIntFunc *)hb_mbox_handler, (void *)chan);
	if (ret != XOS_OK) {
		mbox_err("ipcm_id %d chan_id %d xos_register_interrupt failed\n",
				ipcm_id, chan_id);
		/*
		* thread abortion is not guaranteed to be immediate after this
		* call, so join the thread until we make sure is exited to
		* delete it and free up all its resources
		*/
		if (xos_thread_abort(&chan->softirq_thread, 0) == XOS_OK) {
			xos_thread_join(&chan->softirq_thread, NULL);
			xos_thread_delete(&chan->softirq_thread);
		}
		xos_sem_delete(&chan->tx_sem);
		xos_sem_delete(&chan->softirq_sem);
		xos_mutex_delete(&chan->tx_lock);

		return ret;
	}
	(void)xos_interrupt_enable(chan->irq);
	chan->state = (uint32_t)MBOX_USED;

	return 0;
}

/**
 * @ASIL{B}
 * @brief os specific close mailbox channel
 *
 * @param[in] ipcm_id: ipcm id
 * @param[in] chan_id: channel id
 *
 * @retval "0": success
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t os_mbox_close_chan(uint8_t ipcm_id, uint8_t chan_id)
{
	struct mbox_os_chan *chan;
	xos_thread_state_t thread_state;

	/*optee needless to remap ipc base*/
	chan = &g_priv[ipcm_id].ch[chan_id];
	if (g_priv[ipcm_id].state != (uint32_t)MBOX_USED || chan->state != (uint32_t)MBOX_USED) {
		mbox_dbg("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);

		return 0;
	}
	xos_mutex_delete(&chan->tx_lock);
	(void)xos_interrupt_disable(chan->irq);
	(void)xos_unregister_interrupt_handler(chan->irq);
	thread_state = xos_thread_get_state(&chan->softirq_thread);
	if ((thread_state != XOS_THREAD_STATE_INVALID)
		&& (thread_state != XOS_THREAD_STATE_EXITED)) {
		/*
		* thread abortion is not guaranteed to be immediate after this
		* call, so join the thread until we make sure is exited to
		* delete it and free up all its resources
		*/
		if (xos_thread_abort(&chan->softirq_thread, 0) == XOS_OK) {
			xos_thread_join(&chan->softirq_thread, NULL);
			xos_thread_delete(&chan->softirq_thread);
		}

		xos_sem_delete(&chan->softirq_sem);
		xos_sem_delete(&chan->tx_sem);
	}

	(void)close_mbox(&g_priv[ipcm_id].ch[chan_id]);
	chan->rx_cb = NULL;
	chan->rx_cb_arg = NULL;
	chan->state = (uint32_t)MBOX_FREE;

	return 0;
}

/**
 * @ASIL{B}
 * @brief os specific send notify
 *
 * @param[in] ipcm_id: ipcm id
 * @param[in] chan_id: channel id
 * @param[in] data: send data, no NULL
 *
 * @retval "0": success
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t os_mbox_send(uint8_t ipcm_id, uint8_t chan_id, void *data)
{
	int32_t ret;
	struct mbox_os_chan *chan;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint32_t *pdata = (uint32_t *)data;
	uint64_t expire;
	uint32_t i;

	if (data == NULL) {
		mbox_err("data is NULL\n");

		return -EINVAL;
	}
	chan = &g_priv[ipcm_id].ch[chan_id];
	ret = xos_mutex_lock(&chan->tx_lock);
	if (ret < 0) {
		mbox_err("ipcm_id %d chan_id %d xos_mutex_lock failed: %d\n",
			ipcm_id, chan_id, ret);
		return ret;
	}
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");
		xos_mutex_unlock(&chan->tx_lock);

		return -EINVAL;
	}

	if (g_priv[ipcm_id].state != (uint32_t)MBOX_USED || chan->state != (uint32_t)MBOX_USED) {
		mbox_err("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);
		xos_mutex_unlock(&chan->tx_lock);

		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	if ((com_get_src(ipcmbase, chan->send_mbox_id) & (uint32_t)BIT(chan->local_id)) == 0U){
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		mbox_err("ipcm_id %d chan_id %d local mailbox has been closed, src: 0x%x, id :0x%x\n",
			  ipcm_id, chan_id, com_get_src(ipcmbase, chan->send_mbox_id), BIT(chan->local_id));
		xos_mutex_unlock(&chan->tx_lock);

		return -EINVAL;
	}
	data_addr = com_get_mboxdata_addr(ipcmbase, chan->send_mbox_id, 0);
	for (i = 0; i < NUM_DATA_PER_IPCM - 1U; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		(void)os_write_register(data_addr + i * sizeof(uint32_t), pdata[i]);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	(void)os_write_register(data_addr + (uint32_t)(NUM_DATA_PER_IPCM - 1) * sizeof(uint32_t), chan->send_mbox_id);

	(void)com_tx_notify(ipcmbase, chan->send_mbox_id);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((chan->trans_flags & (uint32_t)MBOX_SYNC_TRANS) &&
	    (chan->trans_flags & (uint32_t)MBOX_SPIN_WAIT) == 0u) {
		if (chan->timeout == 0U) {
			expire = xos_msecs_to_cycles((uint64_t)DEFAULT_TIMEOUT);
		} else {
			expire = xos_msecs_to_cycles((uint64_t)(chan->timeout));
		}
		ret = xos_sem_get_timeout(&chan->tx_sem, expire);
		if (ret < 0) {
			mbox_err("ipcm_id %d chan_id %d wait ack failed: %d\n",
				ipcm_id, chan_id, ret);
			xos_mutex_unlock(&chan->tx_lock);
			return ret;
		}
	}
	mbox_dbg("pl320 send success\n");
	xos_mutex_unlock(&chan->tx_lock);

	return 0;
}

/**
 * @ASIL{B}
 * @brief os specific flush channel, check ack
 *
 * @param[in] ipcm_id: ipcm id
 * @param[in] chan_id: channel id
 * @param[in] timeout: waiting time, 0 default time, >0 specific time
 *
 * @retval "0": success
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t os_mbox_flush(uint8_t ipcm_id, uint8_t chan_id, uint32_t timeout)
{
	int32_t ret;
	uint64_t expire;
	struct mbox_os_chan *chan;
	uint8_t *ipcmbase;
	uint64_t count0;
	uint64_t freq = (uint64_t)xos_get_clock_freq();

	chan = &g_priv[ipcm_id].ch[chan_id];
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if (g_priv[ipcm_id].state != (uint32_t)MBOX_USED || chan->state != (uint32_t)MBOX_USED) {
		mbox_err("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);

		return -EINVAL;
	}

	if ((chan->trans_flags & (uint32_t)MBOX_SPIN_WAIT) == 0U) {
		mbox_err("ipcm_id %d chan_id %d is configed to sleep wait mode, disable to use flush API\n",
			  ipcm_id, chan_id);

		return -EINVAL;
	}

	if (timeout == 0U) {
		expire = (uint64_t)DEFAULT_TIMEOUT * freq / (uint64_t)TIME_FACTOR;
	} else {
		expire = (uint64_t)timeout * freq / (uint64_t)TIME_FACTOR;
	}

	ret = 0;
	count0 = (uint64_t)xos_get_system_cycles() + expire;
	while ((uint64_t)xos_get_system_cycles() < count0) {
		/* check ack */
		ret = flush_mbox(chan);
		if (ret != 0)
			break;
	}

	if (ret == 0) {
		ret = flush_mbox(chan);
	}

	(void)mbox_chan_txdone(chan, ret);
	if (ret > 0) {
		ret = 0;
	} else {
		ret = -ETIME;
	}

	return ret;
}

/**
 * @ASIL{B}
 * @brief os specific mailbox init
 *
 * @retval "0": success
 * @retval "<0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t os_mbox_init(void)
{
	int32_t ret = 0;
	uint32_t i, j;

	for (i = 0; i < NUM_IPCM; i++) {
		/*ipcm base address remap to virt*/
		if (g_priv[i].state == (uint32_t)MBOX_FREE) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			g_priv[i].base = (uint8_t *)(IPCM_BASE_ARRY[i] + xthal_get_prid() * IPCM_SIZE);
			g_priv[i].state = (uint32_t)MBOX_USED;
			for (j = 0; j < NUM_CHAN_PER_IPCM; j++) {
				g_priv[i].ch[j].state = (uint32_t)MBOX_FREE;
			}
		} else {
			mbox_err("ipcm %d has been inited, state[%d]\n", i, g_priv[i].state);
			ret = -EINVAL;
			break;
		}
	}

	return ret;
}

/**
 * @ASIL{B}
 * @brief os specific mailbox deinit
 *
 * @callgraph
 * @callergraph
 * @design
 */
void os_mbox_deinit(void)
{
	uint32_t i, j;

	for (i = 0; i < NUM_IPCM; i++) {
		if (g_priv[i].state != (uint32_t)MBOX_USED) {
			continue;
		}

		if (os_get_ipcmbase((uint8_t)i) == NULL) {
			continue;
		}
		for (j = 0; j < NUM_CHAN_PER_IPCM; j++) {
			if (g_priv[i].ch[j].state != (uint32_t)MBOX_USED) {
				continue;
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)os_mbox_close_chan(i, j);
		}
		g_priv[i].base = NULL;
		g_priv[i].state = (uint32_t)MBOX_FREE;
	}
}
