/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#include <osal.h>
#include <of_fdt.h>

#include "mbox_os.h"
#include "mbox_common.h"

#define TXDONE_BY_IRQ	BIT(0) /* controller has remote RTR irq */
#define TXDONE_BY_POLL	BIT(1) /* controller can read status of last TX */
#define TXDONE_BY_ACK	BIT(2) /* S/W ACK received by Client ticks the TX */

#define ERR_PTR(err)    ((void *)((long)(err)))

static osal_list_head_t mbox_cons;
static osal_mutex_t con_mutex;

static int add_to_rbuf(struct mbox_chan *chan, void *mssg)
{
	uint32_t idx;
	unsigned long flags;

	osal_spin_lock_irqsave(&chan->lock, &flags);

	/* See if there is any space left */
	if (chan->msg_count == (unsigned)MBOX_TX_QUEUE_LEN) {
		osal_spin_unlock_irqrestore(&chan->lock, &flags);
		return -ENOBUFS;
	}

	idx = chan->msg_free;
	chan->msg_data[idx] = mssg;
	chan->msg_count++;

	if (idx == MBOX_TX_QUEUE_LEN - 1U)
		chan->msg_free = 0;
	else
		chan->msg_free++;

	osal_spin_unlock_irqrestore(&chan->lock, &flags);

	return (int)idx;
}

static void msg_submit(struct mbox_chan *chan)
{
	unsigned count, idx;
	unsigned long flags;
	void *data;
	int err = -EBUSY;

	osal_spin_lock_irqsave(&chan->lock, &flags);

	if ((chan->msg_count == 0U) || (chan->active_req != NULL))
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;

	count = chan->msg_count;
	idx = chan->msg_free;
	if (idx >= count)
		idx -= count;
	else
		idx += MBOX_TX_QUEUE_LEN - count;

	data = chan->msg_data[idx];

	if (chan->cl->tx_prepare != NULL)
		chan->cl->tx_prepare(chan->cl, data);
	/* Try to submit a message to the MBOX controller */
	err = chan->mbox->ops->send_data(chan, data);
	if (err == 0) {
		chan->active_req = data;
		chan->msg_count--;
	}
exit:
	osal_spin_unlock_irqrestore(&chan->lock, &flags);

	// if (!err && (chan->txdone_method & TXDONE_BY_POLL)) {
	// 	/* kick start the timer immediately to avoid delays */
	// 	osal_spin_lock_irqsave(&chan->mbox->poll_hrt_lock, &flags);
	// 	hrtimer_start(&chan->mbox->poll_hrt, 0, HRTIMER_MODE_REL);
	// 	osal_spin_unlock_irqrestore(&chan->mbox->poll_hrt_lock, &flags);
	// }
}

static void tx_tick(struct mbox_chan *chan, int r)
{
	unsigned long flags;
	void *mssg;

	osal_spin_lock_irqsave(&chan->lock, &flags);
	mssg = chan->active_req;
	chan->active_req = NULL;
	osal_spin_unlock_irqrestore(&chan->lock, &flags);

	/* Submit next message */
	msg_submit(chan);

	if (mssg == NULL)
		return;

	/* Notify the client */
	if (chan->cl->tx_done != NULL)
		chan->cl->tx_done(chan->cl, mssg, r);

	if (r != -ETIME && chan->cl->tx_block)
		osal_complete(&chan->tx_complete);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
struct mbox_chan *mbox_request_channel(struct mbox_client *cl, int index)
{
	struct device *dev = cl->dev;
	struct mbox_controller *mbox;
	struct of_phandle_args spec;
	struct mbox_chan *chan;
	unsigned long flags;
	int ret;

	if ((dev == NULL) || (dev->of_node == NULL)) {
		mbox_dbg("%s: No owner device node\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		return ERR_PTR(-ENODEV);
	}

	osal_mutex_lock(&con_mutex);

	if (of_parse_phandle_with_args(dev->of_node, "mboxes",
				       "#mbox-cells", index, &spec)) {
		mbox_dbg("%s: can't parse \"mboxes\" property\n", __func__);
		osal_mutex_unlock(&con_mutex);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		return ERR_PTR(-ENODEV);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	chan = ERR_PTR(-EPROBE_DEFER);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry(mbox, &mbox_cons, node)
		if (mbox->dev->of_node == spec.np) {
			chan = mbox->of_xlate(mbox, &spec);
			if (!IS_ERR(chan))
				break;
		}

	of_node_put(spec.np);

	if (IS_ERR(chan)) {
		osal_mutex_unlock(&con_mutex);
		return chan;
	}

	if (chan->cl != NULL) {
		mbox_dbg("%s: mailbox not free\n", __func__);
		osal_mutex_unlock(&con_mutex);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		return ERR_PTR(-EBUSY);
	}

	osal_spin_lock_irqsave(&chan->lock, &flags);
	chan->msg_free = 0;
	chan->msg_count = 0;
	chan->active_req = NULL;
	chan->cl = cl;
	osal_complete_init(&chan->tx_complete);

	if (chan->txdone_method	== TXDONE_BY_POLL && cl->knows_txdone)
		chan->txdone_method = (unsigned)TXDONE_BY_ACK;

	osal_spin_unlock_irqrestore(&chan->lock, &flags);

	if (chan->mbox->ops->startup != NULL) {
		ret = chan->mbox->ops->startup(chan);

		if (ret) {
			mbox_err("Unable to startup the chan (%d)\n", ret);
			mbox_free_channel(chan);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			chan = ERR_PTR(ret);
		}
	}

	osal_mutex_unlock(&con_mutex);

	ret = mbox_chan_irq_register(chan->mbox->ipcm_id, &spec);
	if (ret) {
		mbox_err("mbox_chan_irq_register error:%d\n", ret);
	}

	return chan;
}

int mbox_send_message(struct mbox_chan *chan, void *mssg)
{
	int t;

	if ((chan == NULL) || (chan->cl == NULL))
		return -EINVAL;

	t = add_to_rbuf(chan, mssg);
	if (t < 0) {
		mbox_err("Try increasing MBOX_TX_QUEUE_LEN\n");
		return t;
	}

	msg_submit(chan);

	if (chan->cl->tx_block) {
		unsigned long wait;
		int ret;

		if (chan->cl->tx_tout == 0UL) { /* wait forever */
			// wait = msecs_to_jiffies(3600000);
			wait = 3600000;
		} else {
			// wait = msecs_to_jiffies(chan->cl->tx_tout);
			wait = chan->cl->tx_tout;
		}

		ret = (int)osal_complete_wait_interruptible_timeout(&chan->tx_complete, (uint32_t)wait);
		if (ret == 0) {
			t = -ETIME;
			tx_tick(chan, t);
		}
	}

	return t;
}

void mbox_chan_txdone(struct mbox_chan *chan, int r)
{
	if ((chan->txdone_method & TXDONE_BY_IRQ) == 0U) {
		mbox_err("Controller can't run the TX ticker\n");
		return;
	}

	tx_tick(chan, r);
}

int mbox_flush(struct mbox_chan *chan, unsigned long timeout)
{
	int ret;

	if (chan->mbox->ops->flush == NULL)
		return -EINVAL;

	ret = chan->mbox->ops->flush(chan, timeout);
	if (ret < 0)
		tx_tick(chan, ret);

	return ret;
}

int mbox_controller_register(struct mbox_controller *mbox)
{
	int i;
	uint32_t txdone;

	/* Sanity check */
	if ((mbox == NULL) || (mbox->dev == NULL) || (mbox->ops == NULL) || (mbox->num_chans == 0))
		return -EINVAL;

	if (mbox->txdone_irq)
		txdone = (uint32_t)TXDONE_BY_IRQ;
	else if (mbox->txdone_poll)
		txdone = (uint32_t)TXDONE_BY_POLL;
	else /* It has to be ACK then */
		txdone = (uint32_t)TXDONE_BY_ACK;

	for (i = 0; i < mbox->num_chans; i++) {
		struct mbox_chan *chan = &mbox->chans[i];

		chan->cl = NULL;
		chan->mbox = mbox;
		chan->txdone_method = txdone;
		osal_spin_init(&chan->lock);
	}

	osal_mutex_lock(&con_mutex);
	osal_list_add_tail(&mbox->node, &mbox_cons);
	osal_mutex_unlock(&con_mutex);

	return 0;
}

void mbox_chan_received_data(struct mbox_chan *chan, void *mssg)
{
	/* No buffering the received data */
	if (chan->cl->rx_callback != NULL)
		chan->cl->rx_callback(chan->cl, mssg);
}


void mbox_free_channel(struct mbox_chan *chan)
{
	unsigned long flags;

	if ((chan == NULL) || (chan->cl == NULL))
		return;

	(void)mbox_chan_irq_unregister(chan);
	if (chan->mbox->ops->shutdown != NULL)
		chan->mbox->ops->shutdown(chan);

	/* The queued TX requests are simply aborted, no callbacks are made */
	osal_spin_lock_irqsave(&chan->lock, &flags);
	chan->cl = NULL;
	chan->active_req = NULL;
	if (chan->txdone_method == TXDONE_BY_ACK)
		chan->txdone_method = (unsigned)TXDONE_BY_POLL;

	// module_put(chan->mbox->dev->driver->owner);
	osal_spin_unlock_irqrestore(&chan->lock, &flags);
}

int mbox_framework_api_init(void)
{
	static bool init_done = false;

	if (!init_done) {
		init_done = true;

		osal_list_head_init(&mbox_cons);
		osal_mutex_init(&con_mutex);
	}

	return 0;
}