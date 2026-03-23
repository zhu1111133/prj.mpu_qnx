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
#include <io.h>

#include "mbox_os.h"
#include "hb_mbox.h"
#include "mbox_common.h"

/*timeout parameter*/
#define DEFAULT_TIMEOUT			(1)/**< default timeout value*/
#define UDELAY_TIME			(1)/**< udelay time*/
#define TIME_FACTOR			(1000)/**< time factor, ms to us*/

/* interrupt callback function*/
typedef void (*handler_t)(void);

/**
 * @enum mbox_state
 * Describe mailbox state
 */
enum mbox_state {
	MBOX_FREE = 0u,/**< mailbox used*/
	MBOX_USED = 1u,/**< mailbox free and can be used*/
	MBOX_ERROR = 2u,/**< there are some errors*/
};

enum ipcm_idx {
	BPU_IPCM0 = 0,
	BPU_IPCM1,
	BPU_IPCM2,
};

enum chan_idx {
	MBOX_CHAN0 = 0,
	MBOX_CHAN1,
	MBOX_CHAN2,
	MBOX_CHAN3,
	MBOX_CHAN4,
	MBOX_CHAN5,
	MBOX_CHAN6,
	MBOX_CHAN7,
	MBOX_CHAN8,
	MBOX_CHAN9,
	MBOX_CHAN10,
	MBOX_CHAN11,
	MBOX_CHAN12,
	MBOX_CHAN13,
	MBOX_CHAN14,
	MBOX_CHAN15,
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
	uint32_t irq;/**< local irq*/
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
		.base = NULL,
		.state = MBOX_FREE,
	},
	{
		.base = NULL,
		.state = MBOX_FREE,
	},
	{
		.base = NULL,
		.state = MBOX_FREE,
	},
};

/*mbox irq init, only used by bpu*/
static uint8_t mbox_irq_inited = 0;

static inline uint8_t *os_get_ipcmbase(uint8_t ipcm_id)
{
	return g_priv[ipcm_id].base;
}

static inline void mbox_chan_txdone(struct mbox_os_chan *chan, int32_t status)
{
	if (status >= 0) {
		/*adapter mbox framwork*/
		return;
	}
}

static inline void mbox_chan_received_data(struct mbox_os_chan *chan)
{
	if (chan->rx_cb) {
		chan->rx_cb(chan->rx_cb_arg, chan->ipcm_id, chan->chan_id,
			   (void *)chan->rx_data);
	}
}

static void mbox_handler(void *arg)
{
	struct mbox_os_chan *chan = (struct mbox_os_chan *)arg;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	uint8_t *size_addr;

	/* disable irq*/
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if ((com_get_ipcmmis(ipcmbase, chan->local_id) & BIT(chan->recv_mbox_id)) != 0 &&
	     com_get_sendreg(ipcmbase, chan->recv_mbox_id) == SEND_NOTIFY){
		mbox_dbg("pl320 get recv irq\n");
		(void)com_clear_sendreg(ipcmbase, chan->recv_mbox_id);
		data_addr = com_get_mboxdata_addr(ipcmbase, chan->recv_mbox_id, 0);
		for (int32_t i = 0; i < NUM_DATA_PER_IPCM; i++) {
			chan->rx_data[i] = os_read_register(data_addr + i * sizeof(uint32_t));
		}

		if (chan->rx_data[NUM_DATA_PER_IPCM - 1] != chan->recv_mbox_id) {
			mbox_err("mbox channel consistency check error, irq chan is %d, data chan is %d\n",
					chan->recv_mbox_id, chan->rx_data[NUM_DATA_PER_IPCM - 1]);
			return;
		}

		(void)mbox_chan_received_data(chan);
		if (chan->trans_flags & MBOX_SYNC_TRANS) {
			(void)com_ack_notify(ipcmbase, chan->recv_mbox_id);
		}
	}

	if ((com_get_ipcmmis(ipcmbase, chan->local_id) & BIT(chan->send_mbox_id)) != 0 &&
		    com_get_sendreg(ipcmbase, chan->send_mbox_id) == ACK_NOTIFY){
		mbox_dbg("pl320 get ack irq\n");
		(void)com_clear_sendreg(ipcmbase, chan->send_mbox_id);
	}
}

static void hb_mbox_handler_p0c0(void)
{
	(void)mbox_handler((void *)&(g_priv[BPU_IPCM0].ch[MBOX_CHAN0]));
}

static void hb_mbox_handler_p1c0(void)
{
	(void)mbox_handler((void *)&(g_priv[BPU_IPCM1].ch[MBOX_CHAN0]));
}

static void hb_mbox_handler_p2c0(void)
{
	(void)mbox_handler((void *)&(g_priv[BPU_IPCM2].ch[MBOX_CHAN0]));
}

/*callback*/
static const handler_t G_HANDLER_ARRY[NUM_IPCM][NUM_CHAN_PER_IPCM] = {
	{
		hb_mbox_handler_p0c0,
	},
	{
		hb_mbox_handler_p1c0,
	},
	{
		hb_mbox_handler_p2c0,
	},
};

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

static int32_t open_mbox(struct mbox_os_chan *chan)
{
	int32_t ret;
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	/*clear src, only used by bpu*/
	(void)com_clear_src(ipcmbase, chan->send_mbox_id, chan->local_id);

	if (com_get_src(ipcmbase, chan->send_mbox_id) != 0) {
		mbox_err("mailbox %d channel %d busy\n",
			  chan->ipcm_id, chan->send_mbox_id);

		return -EBUSY;
	}

	ret = com_set_src(ipcmbase, chan->send_mbox_id, chan->local_id);
	if (ret < 0) {
		mbox_err("taken src register failed: %d\n", ret);

		return ret;
	}

	if ((com_get_src(ipcmbase, chan->send_mbox_id) & BIT(chan->local_id)) == 0) {
		mbox_err("mailbox %d channel %d was occupied\n",
			  chan->ipcm_id, chan->send_mbox_id);

		return -EBUSY;
	}

	(void)com_set_dst(ipcmbase, chan->send_mbox_id, chan->remote_id);
	(void)com_set_mode(ipcmbase, chan->send_mbox_id, chan->local_ack_link_mode);
	//register interrupt irq and hanlder
	if ((chan->trans_flags & MBOX_SPIN_WAIT) &&
	    (chan->trans_flags & MBOX_SYNC_TRANS)) {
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
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_src(ipcmbase, chan->send_mbox_id) & BIT(chan->local_id)) != 0) {
		ret = com_clear_src(ipcmbase, chan->send_mbox_id, chan->local_id);
		if (ret < 0){
			mbox_err("clear src register failed: %d\n", ret);

			return ret;
		}
	}

	if (com_get_src(ipcmbase, chan->send_mbox_id) != 0){
		mbox_err("mailbox free failed\n");

		return -EINVAL;
	}

	return 0;
}

static int32_t flush_mbox(struct mbox_os_chan *chan)
{
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_ipcmris(ipcmbase, chan->local_id) & BIT(chan->send_mbox_id)) != 0 &&
	     com_get_sendreg(ipcmbase, chan->send_mbox_id) == ACK_NOTIFY){
		mbox_dbg("pl320 check chan ack valid\n");
		(void)com_clear_sendreg(ipcmbase, chan->send_mbox_id);

		return BIT(chan->send_mbox_id);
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
int32_t os_mbox_open_chan(uint8_t ipcm_id, uint8_t chan_id, struct user_chan_cfg *ucfg)
{
	int32_t ret;
	struct mbox_os_chan *chan;

	chan = &g_priv[ipcm_id].ch[chan_id];
	if (g_priv[ipcm_id].state != MBOX_USED || chan->state != MBOX_FREE) {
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
	if (mbox_irq_inited == 0) {
		(void)bpu_base_int_init(chan->irq, (void *)G_HANDLER_ARRY[ipcm_id][chan_id], NULL);
		mbox_irq_inited = 1;//only used by bpu
	}

	chan->state = MBOX_USED;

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

	chan = &g_priv[ipcm_id].ch[chan_id];
	if (g_priv[ipcm_id].state != MBOX_USED || chan->state != MBOX_USED) {
		mbox_dbg("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);

		return 0;
	}

	(void)close_mbox(&g_priv[ipcm_id].ch[chan_id]);
	chan->rx_cb = NULL;
	chan->rx_cb_arg = NULL;
	chan->state = MBOX_FREE;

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
int32_t os_mbox_send(uint8_t ipcm_id, uint8_t chan_id, void *data)
{
	struct mbox_os_chan *chan;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	uint32_t *pdata = (uint32_t *)data;
	int32_t i;

	if (!data) {
		mbox_err("data is NULL\n");

		return -EINVAL;
	}
	chan = &g_priv[ipcm_id].ch[chan_id];
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if (g_priv[ipcm_id].state != MBOX_USED || chan->state != MBOX_USED) {
		mbox_err("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);

		return -EINVAL;
	}

	if ((com_get_src(ipcmbase, chan->send_mbox_id) & BIT(chan->local_id)) == 0){
		mbox_err("ipcm_id %d chan_id %d invalid parameter\n",
			  ipcm_id, chan_id);

		return -EINVAL;
	}

	data_addr = com_get_mboxdata_addr(ipcmbase, chan->send_mbox_id, 0);
	for (i = 0; i < NUM_DATA_PER_IPCM - 1; i++) {
		(void)os_write_register(data_addr + i * sizeof(uint32_t), pdata[i]);
	}

	(void)os_write_register(data_addr + (NUM_DATA_PER_IPCM - 1) * sizeof(uint32_t), chan->send_mbox_id);
	(void)com_tx_notify(ipcmbase, chan->send_mbox_id);

	mbox_dbg("pl320 send success\n");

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

	chan = &g_priv[ipcm_id].ch[chan_id];
	ipcmbase = os_get_ipcmbase(chan->ipcm_id);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if (g_priv[ipcm_id].state != MBOX_USED || chan->state != MBOX_USED) {
		mbox_err("ipcm_id %d chan_id %d closed\n", ipcm_id, chan_id);

		return -EINVAL;
	}

	if (!(chan->trans_flags & MBOX_SPIN_WAIT)) {
		mbox_err("ipcm_id %d chan_id %d is configed to sleep wait mode, disable to use flush API\n",
			  ipcm_id, chan_id);

		return -EINVAL;
	}

	if (!timeout) {
		expire = DEFAULT_TIMEOUT * TIME_FACTOR;
	} else {
		expire = timeout * TIME_FACTOR;
	}

	ret = -ETIME;
	while (expire--) {
		/* check ack */
		ret = flush_mbox(chan);
		if (ret != 0)
			break;
	}

	(void)mbox_chan_txdone(chan, ret);
	if (ret > 0) {
		return 0;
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
	int32_t i, j;

	for (i = 0; i < NUM_IPCM; i++) {
		/*ipcm base address remap to virt*/
		if (g_priv[i].state == MBOX_FREE) {
			g_priv[i].base = (uint8_t *)g_bpu_base.ipc[i];
			g_priv[i].state = MBOX_USED;
			for (j = 0; j < NUM_CHAN_PER_IPCM; j++) {
				g_priv[i].ch[j].state = MBOX_FREE;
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
	int32_t i, j;

	for (i = 0; i < NUM_IPCM; i++) {
		if (g_priv[i].state != MBOX_USED) {
			continue;
		}

		if (!os_get_ipcmbase(i)) {
			continue;
		}
		for (j = 0; j < NUM_CHAN_PER_IPCM; j++) {
			if (g_priv[i].ch[j].state != MBOX_USED) {
				continue;
			}

			(void)os_mbox_close_chan(i, j);
		}

		g_priv[i].base = (uint8_t *)g_bpu_base.ipc[i];
		g_priv[i].state = MBOX_FREE;
	}
}
