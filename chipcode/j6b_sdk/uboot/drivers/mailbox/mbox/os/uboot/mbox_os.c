/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file mbox_os.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include <common.h>
#include <dm.h>
#include <mailbox-uclass.h>
#include <malloc.h>
#include <dm/device_compat.h>
#include <linux/bitops.h>

#include "mbox_os.h"
#include "mbox_common.h"

/*config information in optee*/
#define NUM_DATA (7)/**< data register number per ipcm*/
#define NUM_CHAN (16)/**< mailbox channel number per ipcm*/
#define NUM_MBOX (32)/**< mailbox channel number per ipcm*/
#define NUM_INT (32)/**< mailbox channel number per ipcm*/
#define MBOX_NO_AUTO_ACK (0)/**< disable auto ack*/
#define MBOX_NO_AUTO_LINK (0)/**< disable auto link*/
#define MBOX_ACK_LINK_DEFAULT (MBOX_NO_AUTO_ACK|MBOX_NO_AUTO_LINK)/**< default disable auto ack and auto link*/

enum mbox_dts_info {
	MBOX_CHAN_ID = 0,
	SEND_MBOX_ID,
	RECV_MBOX_ID,
	ALL_ARGS_NUM
};

struct mbox_chan_cfg {
	uint8_t send_mbox_id;/**< used to send msg, be inited by local core*/
	uint8_t recv_mbox_id;/**< used to recv msg, be inited by remote core*/
	uint8_t local_id;/**< local core id*/
	uint8_t remote_id;/**< remote core id*/
	uint32_t rx_data[NUM_DATA];/**< recevied user data*/
	void *parent;/**< pointer of struct pl320_mbox*/
};

struct pl320_mbox {
	uint8_t *base;
	struct mbox_chan_cfg mchan[NUM_CHAN];
};

static inline uint8_t *os_get_ipcmbase(struct mbox_chan_cfg *mchan)
{
	struct pl320_mbox *mbox = (struct pl320_mbox *)mchan->parent;

	return mbox->base;
}

static int32_t pl320_mbox_request(struct mbox_chan *chan)
{
	int32_t err;
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t *ipcmbase;

	mbox_dbg("info: pl320 startup\n");
	ipcmbase = os_get_ipcmbase(mchan);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	err = com_clear_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	if (err < 0){
		mbox_dbg("send_mbox %d src register has been cleared\n", mchan->send_mbox_id);
	}

	if (com_get_src(ipcmbase, mchan->send_mbox_id) != 0) {
		mbox_err("mailbox channel send mbox %d busy\n", mchan->send_mbox_id);

		return -EBUSY;
	}

	err = com_set_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	if (err < 0) {
		mbox_err("taken src register failed: %d\n", err);

		return err;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) == 0) {
		mbox_err("mailbox channel send mbox %d was occupied\n", mchan->send_mbox_id);

		return -EBUSY;
	}

	(void)com_set_dst(ipcmbase, mchan->send_mbox_id, mchan->remote_id);
	(void)com_set_mode(ipcmbase, mchan->send_mbox_id, MBOX_ACK_LINK_DEFAULT);
	/*disable ack interrupt*/
	(void)com_disable_irq(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	/*enable remote recv interrupt*/
	(void)com_enable_irq(ipcmbase, mchan->send_mbox_id, mchan->remote_id);
	mbox_dbg("txmbox %d, txsrc %d, txdst %d\n",
	 	  mchan->send_mbox_id, mchan->local_id, mchan->remote_id);

	return 0;
}

static int32_t pl320_mbox_free(struct mbox_chan *chan)
{
	int32_t err;
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t *ipcmbase;

	mbox_dbg("pl320 shutdown\n");
	ipcmbase = os_get_ipcmbase(mchan);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) != 0) {
		err = com_clear_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
		if (err < 0){
			mbox_err("clear src register failed: %d\n", err);

			return -EINVAL;
		}
	}

	if (com_get_src(ipcmbase, mchan->send_mbox_id) != 0){
		mbox_err("mailbox free failed\n");

		return -EINVAL;
	}
	mbox_dbg("pl320 shutdown success\n");

	return 0;
}

static int32_t pl320_mbox_send(struct mbox_chan *chan, const void *data)
{
	struct mbox_chan_cfg *mchan;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	uint32_t *pdata = (uint32_t *)data;
	int32_t i = 0;

	mbox_dbg("pl320 senddata start\n");
	if (!chan || !chan->con_priv) {
		mbox_err("pl320 send data invalid paramter\n");

		return -EINVAL;
	}

	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	ipcmbase = os_get_ipcmbase(mchan);
	if (!ipcmbase) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) == 0){
		mbox_err("mailbox channel send mbox %d invalid parameter\n",
			  mchan->send_mbox_id);

		return -EINVAL;
	}

	data_addr = com_get_mboxdata_addr(ipcmbase, mchan->send_mbox_id, 0);
	for (i = 0; i < NUM_DATA - 1; i++) {
		if (pdata)
			(void)os_write_register(data_addr + i * sizeof(uint32_t), pdata[i]);
		else
			(void)os_write_register(data_addr + i * sizeof(uint32_t), 0);
	}

	/*mailbox channel consistency check */
	(void)os_write_register(data_addr + (NUM_DATA - 1) * sizeof(uint32_t), mchan->send_mbox_id);
	(void)com_tx_notify(ipcmbase, mchan->send_mbox_id);
	mbox_dbg("info: pl320 senddata success\n");

	return 0;
}

static int32_t pl320_mbox_recv(struct mbox_chan *chan, void *data)
{
	struct mbox_chan_cfg *mchan;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	int32_t i = 0;
	uint32_t *pdata = (uint32_t *)data;

	mbox_dbg("recv...\n");
	if (!chan || !chan->con_priv) {
		mbox_err("invalid parameter\n");
		return -EINVAL;
	}

	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	ipcmbase = os_get_ipcmbase(mchan);
	if ((com_get_ipcmris(ipcmbase, mchan->local_id) & BIT(mchan->recv_mbox_id)) != 0 &&
	     com_get_sendreg(ipcmbase, mchan->recv_mbox_id) == SEND_NOTIFY){
		mbox_dbg("pl320 get recv data\n");
		(void)com_clear_sendreg(ipcmbase, mchan->recv_mbox_id);
		data_addr = com_get_mboxdata_addr(ipcmbase, mchan->recv_mbox_id, 0);
		for (i = 0; i < NUM_DATA; i++) {
			pdata[i] = os_read_register(data_addr + i * sizeof(uint32_t));
		}

		if (pdata[NUM_DATA - 1] != mchan->recv_mbox_id) {
			mbox_err("mbox channel consistency check error, irq chan is %d, data chan is %d\n",
				mchan->recv_mbox_id, pdata[NUM_DATA - 1]);

			return -EINVAL;
		}

		return 0;
	}

	return -ENODATA;
}

static int32_t pl320_mbox_xlate(struct mbox_chan *chan, struct ofnode_phandle_args *spec)
{
	struct pl320_mbox *mbox = (struct pl320_mbox *)dev_get_priv(chan->dev);
	struct mbox_chan_cfg *mchan;

	if (spec->args_count < ALL_ARGS_NUM) {
		mbox_err("Invalid args_count: %d\n", spec->args_count);

		return -EINVAL;
	}

	if ((spec->args[MBOX_CHAN_ID] >= NUM_CHAN) ||
	    (spec->args[SEND_MBOX_ID] >= NUM_MBOX) ||
	    (spec->args[RECV_MBOX_ID] >= NUM_MBOX) ||
	    (spec->args[SEND_MBOX_ID] >= NUM_INT) ||
	    (spec->args[RECV_MBOX_ID] >= NUM_INT) ) {
		mbox_err("Invalid mailbox channel parameter  %d\n", spec->args[0]);

		return -EINVAL;
	}

	chan->id = spec->args[MBOX_CHAN_ID];
	chan->con_priv = (void *)(&mbox->mchan[chan->id]);
	mchan = &mbox->mchan[chan->id];
	mchan->send_mbox_id = spec->args[SEND_MBOX_ID];
	mchan->recv_mbox_id = spec->args[RECV_MBOX_ID];
	mchan->local_id = spec->args[SEND_MBOX_ID];
	mchan->remote_id = spec->args[RECV_MBOX_ID];
	mbox_dbg("mbox_info sendmbox %d, recvmbox %d, local_id %d remote_id %d\n",
		mchan->send_mbox_id, mchan->recv_mbox_id, mchan->local_id, mchan->remote_id);

	return 0;
}

static int32_t pl320_mbox_probe(struct udevice *dev)
{
	struct pl320_mbox *mbox = dev_get_priv(dev);
	fdt_addr_t addr;
	int32_t i = 0;

	dev_info(dev, "uboot mbox probe...\n");
	addr = dev_read_addr(dev);
	if (addr == FDT_ADDR_T_NONE)
		return -EINVAL;

	mbox->base = (uint8_t *)addr;

	for (i = 0; i < NUM_CHAN; i++) {
		mbox->mchan[i].parent = (void *)mbox;
	}

	return 0;
}

static int32_t pl320_mbox_remove(struct udevice *dev)
{
	dev_info(dev, "uboot mbox removed\n");

	return 0;
}

static const struct udevice_id pl320_mbox_ids[] = {
	{ .compatible = "hobot,hobot-pl320",},
	{ }
};

struct mbox_ops pl320_mbox_ops = {
	.request = pl320_mbox_request,
	.rfree = pl320_mbox_free,
	.send = pl320_mbox_send,
	.recv = pl320_mbox_recv,
	.of_xlate = pl320_mbox_xlate,
};

U_BOOT_DRIVER(pl320_mbox) = {
	.name = "pl320_mbox",
	.id = UCLASS_MAILBOX,
	.of_match = pl320_mbox_ids,
	.probe = pl320_mbox_probe,
	.remove = pl320_mbox_remove,
	.priv_auto = sizeof(struct pl320_mbox),
	.ops = &pl320_mbox_ops,
};
