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

#include <linux_compat.h>
#ifdef MBOX_TOOL
#include <sysfs_api.h>
#endif
#include <hobot_diag_id.h>
#include <hobot_diag.h>
#include <ipc_os.h>

#include "mbox_os.h"
#include "mbox_common.h"

#define MIN(x,y) ((x)<(y)?(x):(y))
#define NODE_NAME_MAX_LEN (50)

/*mailbox mode information*/
#define MBOX_NO_AUTO_ACK (0)/**< disable auto ack*/
#define MBOX_NO_AUTO_LINK (0)/**< disable auto link*/
#define MBOX_ACK_LINK_DEFAULT (MBOX_NO_AUTO_ACK|MBOX_NO_AUTO_LINK)/**< default disable auto ack and auto link*/
#define MBOX_IRQ_ENABLE (1)/**< local interrupt ennable*/
#define MBOX_IRQ_DEFAULT MBOX_IRQ_ENABLE/**< default interrupt*/

/*trans_flags config bit*/
#define TRANS_BIT (0)/**< transform mode bit */
#define WAIT_ACK_BIT (2)/**< waiting ack mode bit*/

/*trans_flags information*/
#define ASYNC_TRANS (0)/**< async mode*/
#define SYNC_TRANS (BIT(TRANS_BIT))/**< sync mode*/
#define SLEEP_WAIT (0)/**< sleep waiting ack*/
#define SPIN_WAIT (BIT(WAIT_ACK_BIT))/**< spin waiting ack*/

/*delay parameter*/
#define MBOX_TOOL_LEN (128)/**< mbox tool row length*/
#define MBOX_TOOL_OFFSET (2)/**< mbox tool offset row*/
#define IPCM1_CHAN_OFFSET (3)/**< mbox channel offset row*/
#define MAX_FLUSH_TIMEOUT (100lu)/**< mbox flush ack timeout max value, ms*/
#define MBOX_FUSA_STL/**< FUSA STL*///FPGA no supoort fusa
#define WAIT_SUSPEND_TIME (50u)/**< mbox wait suspend time*/
#define DUMP_OFFSET(x,y) (((x) * 0x80u) + ((y) * 4u))/**< mbox send channel dump offset*/
#define SRCREG_IDX (0u)/**< mbox dump src register index*/
#define MASKREG_IDX (1u)/**< mbox dump mask register index*/
#define SENDREG_IDX (2u)/**< mbox dump send register index*/
#define DATAREG_IDX (3u)/**< mbox dump data register index*/

/*
enum irqreturn {
	IRQ_NONE		= (0 << 0),
	IRQ_HANDLED		= (1 << 0),
	IRQ_WAKE_THREAD		= (1 << 1),
};
typedef enum irqreturn irqreturn_t;
*/

// typedef uint64_t time64_t;

struct timespec64 {
	time64_t	tv_sec;			/* seconds */
	long		tv_nsec;		/* nanoseconds */
};

#define IPC_MODULE_CLASS_NAME "ipcdrv"

/**
 * @enum mbox_ipcm_id_e
 * Define the descriptor of mbox ipcm id information.
 * @NO{S17E09C06}
 */
enum mbox_ipcm_id_e {
	MBOX_IPCM0 = 0,/**< mbox ipcm0 index*/
	MBOX_IPCM1,/**< mbox ipcm1 index*/
	MBOX_IPCM2,/**< mbox ipcm2 index*/
	MBOX_IPCM3,/**< mbox ipcm3 index*/
	MBOX_IPCM4,/**< mbox ipcm4 index*/
};

/**
 * @enum mbox_dts_info_e
 * Define the descriptor of mbox dts information.
 * @NO{S17E09C06}
 */
enum mbox_dts_info_e {
	MBOX_CHAN_ID = 0,/**< mbox channel index*/
	SEND_MBOX_ID,/**< send mbox id*/
	RECV_MBOX_ID,/**< recv mbox id */
	ALL_ARGS_NUM/**< number of all args*/
};

/**
 * @struct pl320_mbox
 * @brief Define the descriptor of pl320 mbox information.
 * @NO{S17E09C06}
 */
struct pl320_mbox {
	struct device *dev;/**< device*/
	struct mbox_chan chan[MAX_CHAN_PER_IPCM];/**< mailbox channel*/
	struct mbox_controller controller;/**< mailbox controller*/
	uint8_t ipcm_id;/**< ipcm id*/
	uint8_t num_data;/**< number of data register per ipcm*/
	uint8_t num_int;/**< number of interrupt per ipcm*/
	uint8_t num_mbox;/**< number of mailbox per ipcm*/
	uint8_t num_local_irq;/**< number of local irq per ipcm*/
	uint8_t num_mbox_chan;/**< number of mailbox channel per ipcm*/
	uint8_t *base;/**< ipcm base address*/
};

/**
 * @struct hb_pl320_dev
 * @brief Define the descriptor of pl320 device.
 * @NO{S17E09C06}
 */
struct hb_pl320_dev {
	osal_atomic_t refcnt;/**< hb_pl320 reference counter*/
	uint16_t fusa_module_id;/**< fusa moudle id*/
	struct pl320_mbox *mbox;/**< mailbox insatnce*/
	uint8_t *reg_dump;/**< mailbox register dump for suspend and resume*/
	uint64_t reg_size;/**< mailbox register size for suspend and resume*/
	struct sysfs sys;
	struct sysfs_node sys_node;
	char *name;
};

static struct hb_pl320_dev *hb_pl320_devs[NUM_IPCM];

#ifdef MBOX_TOOL
static ssize_t hb_pl320_tool_show(struct sysfs *sys, const char *name, char *buf, uint32_t len);
static ssize_t hb_pl320_tool_store(struct sysfs *sys, const char *name, char *buf, uint32_t len);
#endif

static int devm_mbox_controller_register(struct device *dev, struct mbox_controller *mbox)
{
	int err = 0;

	err = mbox_controller_register(mbox);
	if (err < 0) {
		mbox_err("mbox_controller_register error:%d\n", err);
		return err;
	}

	return 0;
}

static inline const char *os_devname(struct hb_pl320_dev *dev)
{
	if ((dev != NULL) && (dev->name != NULL)) {
		return dev->name;
	} else {
		return "unknown";
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int device_create_file(void *dev_arg)
{
#ifdef MBOX_TOOL
	struct sysfs *sys = NULL;
	struct sysfs_node *sys_node = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct device *dev = (struct device *)dev_arg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hb_pl320_dev *mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(dev);
	int ret = 0;
	char *mbox_tool_name[] = {"29f00000.mailbox0", "29f01000.mailbox1"};
	uint32_t ipcm_id = mbox_pm->mbox->ipcm_id;

	sys = &mbox_pm->sys;
	sys_node = &mbox_pm->sys_node;

	ret = snprintf(sys->path, sizeof(sys->path), "/sys/devices/platform/soc/%s", mbox_tool_name[ipcm_id]);
	if (ret <= 0) {
		(void)mbox_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}

	sys->nbytes = (NUM_MBOX * MBOX_TOOL_LEN * MBOX_TOOL_OFFSET) + MBOX_TOOL_LEN;
	sys->isparam = 0;
	sys->exit = 0;
	sys->root = NULL;
	sys->self = NULL;
	sys->priv = dev;

	ret = os_sysfs_init(sys);
	if (ret < 0) {
		(void)mbox_err("[%s] init sysfs error %d\n", __func__, ret);
		return ret;
	}

	sys_node = &mbox_pm->sys_node;
	sys_node->name = "mbox_tool";
	sys_node->isdir = 0;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	sys_node->func.show = hb_pl320_tool_show;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	sys_node->func.store = hb_pl320_tool_store;

	ret = os_sysfs_create_file(sys, sys_node);
	if (ret < 0) {
		(void)mbox_err("sysfs create file:%s/%s error %d\n", mbox_tool_name[ipcm_id], sys_node->name, ret);
		return ret;
	}
#endif
	return 0;
}

//static int device_remove_file(struct hb_pl320_dev *pdev)
//{
//	// os_sysfs_exit(sys);
//
//	return 0;
//}

/*mailbox debug parameter*/
// static int g_enable_timestamp = -1;
// module_param(g_enable_timestamp, int, 0644);
// MODULE_PARM_DESC(g_enable_timestamp, "enable timestamp log for specific irq");

static inline uint8_t *os_get_ipcmbase(struct mbox_chan_cfg *mchan)
{
	struct pl320_mbox *mbox = mchan->parent;

	return mbox->base;
}

/**
 * @ASIL{B}
 * @NO{S17E09C06I}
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mbox_cfg_trans_flags(struct mbox_chan *chan, int32_t trans_flags)
{
	struct mbox_chan_cfg *mchan;
	uint8_t *ipcmbase;

	if (chan == NULL || chan->con_priv== NULL || trans_flags < 0) {
		mbox_err("invalid paramter\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	mchan->trans_flags = (uint32_t)trans_flags;
	ipcmbase = os_get_ipcmbase(mchan);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((trans_flags & (int32_t)MBOX_SYNC_TRANS) &&
		(trans_flags & (int32_t)MBOX_SPIN_WAIT) == 0) {
		/*enable ack interrupt*/
		com_enable_irq(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	} else {
		/*disable ack interrupt*/
		com_disable_irq(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	}

	/*enable remote recv interrupt*/
	com_enable_irq(ipcmbase, mchan->send_mbox_id, mchan->remote_id);

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(hb_mbox_cfg_trans_flags);

static int get_recv_softirq(uint8_t *ipcmbase, struct hb_pl320_dev *mbox_pm,
			struct mbox_chan *chan, uint32_t sync_flag)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t *data_addr;
	int32_t stl_ret = 0;
	uint8_t recv_mbox_id = mchan->recv_mbox_id;

	if ((com_get_ipcmmis(ipcmbase, mchan->local_id) & BIT(recv_mbox_id)) != 0U &&
	     com_get_sendreg(ipcmbase, recv_mbox_id) == (uint32_t)SEND_NOTIFY){
		mbox_dbg("pl320 get recv irq\n");
		(void)com_clear_sendreg(ipcmbase, recv_mbox_id);
		data_addr = com_get_mboxdata_addr(ipcmbase, recv_mbox_id, 0);
		for (uint32_t i = 0; i < (uint32_t)NUM_DATA; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			mchan->rx_data[i] = os_read_register(data_addr + i * sizeof(uint32_t));
		}

		if (mchan->rx_data[NUM_DATA - 1] != recv_mbox_id) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			mbox_err("mbox channel consistency check error, irq chan is %d, data chan is %d\n",
				recv_mbox_id, mchan->rx_data[NUM_DATA - 1]);
			(void)stl_ret;
#ifdef MBOX_FUSA_STL
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			stl_ret = diag_send_event_software(mbox_pm->fusa_module_id, EventId_CheckErr,
						NCF_LEVEL, EventStaFail);
			if (stl_ret < 0) {
				mbox_err("mbox channel consistency checking diag report error, irq chan is %d\n",
					recv_mbox_id);
			}
#endif
			return -EFAULT;
		}

		osal_mutex_lock(&mchan->client_lock);
		if (chan->cl == NULL) {
			mbox_err("mbox channel cl is NULL, channel maybe be freed, recv_mbox_id %d\n",
				recv_mbox_id);
			osal_mutex_unlock(&mchan->client_lock);
			return -ENODEV;
		}
		(void)mbox_chan_received_data(chan, mchan->rx_data);
		osal_mutex_unlock(&mchan->client_lock);
		if (sync_flag) {
			(void)com_ack_notify(ipcmbase, recv_mbox_id);
		}
	}

	return 0;
}

static int get_ack_softirq(uint8_t *ipcmbase,struct mbox_chan *chan,
			uint32_t sync_flag, uint32_t spin_flag)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t send_mbox_id = mchan->send_mbox_id;

	if ((com_get_ipcmmis(ipcmbase, mchan->local_id) & BIT(send_mbox_id)) != 0U &&
	     com_get_sendreg(ipcmbase, send_mbox_id) == (uint32_t)ACK_NOTIFY){
		mbox_dbg("pl320 get ack irq\n");
		(void)com_clear_sendreg(ipcmbase, send_mbox_id);
		if (sync_flag > 0U && spin_flag == 0U) {
			osal_mutex_lock(&mchan->client_lock);
			if (chan->cl == NULL) {
				mbox_err("mbox channel cl is NULL, channel maybe be freed, send_mbox_id %d\n",
					send_mbox_id);
				osal_mutex_unlock(&mchan->client_lock);
				return -ENODEV;
			}
			mbox_chan_txdone(chan, 0);
			osal_mutex_unlock(&mchan->client_lock);
		}
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int hb_mbox_softirq(int irq, void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mbox_chan *chan = (struct mbox_chan *)arg;
	struct mbox_chan_cfg *mchan;
	uint8_t *ipcmbase;
	uint32_t sync_flag;
	uint32_t spin_flag;
	struct hb_pl320_dev *mbox_pm;
	// struct timespec64 soft_start_time, soft_end_time;
	osal_atomic_t *refcnt;
	int32_t stl_ret = 0;

	// if (irq == g_enable_timestamp) {
	// 	ktime_get_real_ts64(&soft_start_time);
	// }

	mbox_dbg("info: pl320 handler thread irq %d\n", irq);

	if (chan == NULL || chan->con_priv== NULL) {
		mbox_dbg("invalid parameter\n");

		return (int)IRQ_NONE;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	ipcmbase = os_get_ipcmbase(mchan);
	sync_flag = (uint32_t)mchan->trans_flags & (uint32_t)SYNC_TRANS;
	spin_flag = (uint32_t)mchan->trans_flags & (uint32_t)SPIN_WAIT;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(mchan->parent->dev);
	refcnt = &mbox_pm->refcnt;
	osal_atomic_inc(refcnt);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox_dbg("ipcm %pK local %d recvmbox %d sendmbox %d mis %d sendreg %d, mchan %pK, chan %pK, arg %pK\n",
		ipcmbase, mchan->local_id, mchan->recv_mbox_id, mchan->send_mbox_id,
		com_get_ipcmmis(ipcmbase, mchan->local_id),
		com_get_sendreg(ipcmbase, mchan->recv_mbox_id), mchan, chan, arg);
	if (get_recv_softirq(ipcmbase, mbox_pm, chan, sync_flag) < 0) {
		osal_atomic_dec(refcnt);

#ifdef MBOX_FUSA_STL
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl_ret = diag_send_event_software(mbox_pm->fusa_module_id, EventId_IrqMismatch,
							(uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
		if (stl_ret < 0) {
			mbox_err("mbox channel interrupt checking diag report error, irq chan is %d\n",
				mchan->recv_mbox_id);
		}
#endif
		return (int)IRQ_HANDLED;
	}

	if (get_ack_softirq(ipcmbase, chan, sync_flag, spin_flag) < 0) {
		osal_atomic_dec(refcnt);

#ifdef MBOX_FUSA_STL
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		stl_ret = diag_send_event_software(mbox_pm->fusa_module_id, EventId_IrqMismatch,
							(uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
		if (stl_ret < 0) {
			mbox_err("mbox channel interrupt checking diag report error, irq chan is %d\n",
				mchan->recv_mbox_id);
		}
#endif
		return (int)IRQ_HANDLED;
	}

	osal_atomic_dec(refcnt);
	// if (irq == g_enable_timestamp) {
	// 	ktime_get_real_ts64(&soft_end_time);
	// 	mbox_info("[acore irq %d soft] [sta][%09lld.%09ld]\n", irq,
	// 		soft_start_time.tv_sec, soft_start_time.tv_nsec);
	// 	mbox_info("[acore irq %d soft] [end][%09lld.%09ld]\n", irq,
	// 		soft_end_time.tv_sec, soft_end_time.tv_nsec);
	// }

	return (int)IRQ_HANDLED;
}

static irqreturn_t hb_mbox_handler(int32_t irq, void *arg)
{
	mbox_dbg("irq handler called\n");

	// if (irq == g_enable_timestamp) {
	// 	ktime_get_real_ts64(&hard_start_time);
	// 	mbox_info("[acore irq %d hard] [sta][%09lld.%09ld]\n", irq,
	// 		hard_start_time.tv_sec, hard_start_time.tv_nsec);
	// }
	return IRQ_WAKE_THREAD;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int pl320_send_data(struct mbox_chan *chan, void *data)
{
	struct mbox_chan_cfg *mchan;
	uint8_t *ipcmbase;
	uint8_t *data_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint32_t *pdata = (uint32_t *)data;
	uint32_t i = 0;

	mbox_dbg("pl320 senddata start\n");
	if (chan == NULL || chan->con_priv== NULL ||  data == NULL) {
		mbox_err("pl320 send data invalid paramter\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	ipcmbase = os_get_ipcmbase(mchan);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) == 0U){
		mbox_err("mailbox channel send mbox %d invalid parameter\n",
			  mchan->send_mbox_id);

		return -EINVAL;
	}

	data_addr = com_get_mboxdata_addr(ipcmbase, mchan->send_mbox_id, 0);
	for (i = 0; i < (uint32_t)NUM_DATA - 1U; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)os_write_register(data_addr + i * sizeof(uint32_t), pdata[i]);
	}

	/*mailbox channel consistency check */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	(void)os_write_register(data_addr + (uint32_t)(NUM_DATA - 1U) * sizeof(uint32_t), mchan->send_mbox_id);

	mbox_dbg("info: pl320 send chan :%d\n", mchan->send_mbox_id);
	(void)com_tx_notify(ipcmbase, mchan->send_mbox_id);
	mbox_dbg("info: pl320 senddata success\n");

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int pl320_startup(struct mbox_chan *chan)
{
	int32_t err;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t *ipcmbase;

	mbox_dbg("info: pl320 startup\n");
	ipcmbase = os_get_ipcmbase(mchan);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	err = com_clear_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	if (err < 0){
		mbox_dbg("send_mbox %d src register has been cleared\n", mchan->send_mbox_id);
	}

	if (com_get_src(ipcmbase, mchan->send_mbox_id) != 0U) {
		mbox_err("mailbox channel send mbox %d busy\n", mchan->send_mbox_id);

		return -EBUSY;
	}

	err = com_set_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	if (err < 0) {
		mbox_err("taken src register failed: %d\n", err);

		return err;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) == 0U) {
		mbox_err("mailbox channel send mbox %d was occupied\n", mchan->send_mbox_id);

		return -EBUSY;
	}

	(void)com_set_dst(ipcmbase, mchan->send_mbox_id, mchan->remote_id);
	(void)com_set_mode(ipcmbase, mchan->send_mbox_id, mchan->local_ack_link_mode);
	//enable mbox irq
	(void)com_enable_irq(ipcmbase, mchan->send_mbox_id, mchan->local_id);
	(void)com_enable_irq(ipcmbase, mchan->send_mbox_id, mchan->remote_id);

	mchan->state = true;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox_dbg("txmbox %d, txsrc %d, txdst %d, txmod %d, ipcmbase %pK, mchan %pK, true %d, chan %pK\n",
	 	  mchan->send_mbox_id, mchan->local_id, mchan->remote_id,
		  mchan->local_ack_link_mode, ipcmbase, mchan, true, chan);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void pl320_shutdown(struct mbox_chan *chan)
{
	int32_t err;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct mbox_chan_cfg *mchan = (struct mbox_chan_cfg *)chan->con_priv;
	uint8_t *ipcmbase;

	mbox_dbg("pl320 shutdown\n");
	ipcmbase = os_get_ipcmbase(mchan);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return;
	}

	if ((com_get_src(ipcmbase, mchan->send_mbox_id) & BIT(mchan->local_id)) != 0U) {
		err = com_clear_src(ipcmbase, mchan->send_mbox_id, mchan->local_id);
		if (err < 0){
			mbox_err("clear src register failed: %d\n", err);

			return;
		}
	}

	if (com_get_src(ipcmbase, mchan->send_mbox_id) != 0U){
		mbox_err("mailbox free failed\n");

		return;
	}

	mchan->state = false;
}

static int32_t flush_mbox(struct mbox_chan_cfg *mchan)
{
	uint8_t *ipcmbase;

	ipcmbase = os_get_ipcmbase(mchan);
	if (ipcmbase == NULL) {
		mbox_err("ipcmbase is NULL\n");

		return -EINVAL;
	}

	if ((com_get_ipcmris(ipcmbase, mchan->local_id) & BIT(mchan->send_mbox_id)) != 0U &&
		com_get_sendreg(ipcmbase, mchan->send_mbox_id) == (uint32_t)ACK_NOTIFY)	{
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
			mbox_dbg("pl320 check chan ack valid\n");
			(void)com_clear_sendreg(ipcmbase, mchan->send_mbox_id);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			return BIT(mchan->send_mbox_id);
	}

	return 0;
}

static int32_t pl320_flush(struct mbox_chan *chan, unsigned long timeout)
{
	int32_t err;
	unsigned long expire;
	struct mbox_chan_cfg *mchan;

	if (chan == NULL || chan->con_priv== NULL) {
		mbox_err("invalid channel\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	if ((mchan->trans_flags & (uint32_t)MBOX_SYNC_TRANS) == 0U ||
		(mchan->trans_flags & (uint32_t)MBOX_SPIN_WAIT) == 0U) {
		mbox_err("channel is configed to sleep wait mode, disbale use flush API\n");

		return -EINVAL;
	}

	if (timeout > MAX_FLUSH_TIMEOUT) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		mbox_dbg("mbox tiemout out of range [0, %lums], use default value[%lums]\n",
			MAX_FLUSH_TIMEOUT, MAX_FLUSH_TIMEOUT);
		timeout = MAX_FLUSH_TIMEOUT;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	// expire = msecs_to_jiffies(timeout) + jiffies;
	expire = timeout;
	for (;;) {
		/* check ack */
		err = flush_mbox(mchan);
		if (err != 0)
			break;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		osal_msleep(1);
		if (--expire <= 0U) {
			err = -ETIME;
			mbox_err("wait ack timeout %ld\n", timeout);
			break;
		}
	}

	mbox_chan_txdone(chan, err);
	if (err > 0) {
		return 0;
	}

	return err;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
struct mbox_chan_ops pl320_chan_ops = {
	.send_data = pl320_send_data,
	.startup = pl320_startup,
	.shutdown = pl320_shutdown,
	.flush = pl320_flush,
};

#ifdef MBOX_TOOL
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t hb_pl320_tool_show(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct device *dev = (struct device *)sys->priv;
	struct hb_pl320_dev *mbox_pm = NULL;
	struct pl320_mbox *mbox = NULL;
	int8_t mbox_id = 0;
	uint8_t *ipcmbase = NULL;
	uint32_t reg_src, reg_dst, reg_mset, reg_send;
	int32_t err = 0;
	char reg_dump[MBOX_TOOL_LEN];
	int32_t num_ch_mbox = NUM_MBOX;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	mbox_dbg("%s mbox debug tool show entry\n", dev_name(dev));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(dev);
	mbox = mbox_pm->mbox;
	if (mbox == NULL || (mbox->base) == NULL) {
		mbox_err("%s mbox or mbox->base is NULL\n", dev_name(dev));

		return -EINVAL;
	}

	memset(buf, 0, len);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	err = snprintf(buf + mbox_id * MBOX_TOOL_LEN * MBOX_TOOL_OFFSET,
			MBOX_TOOL_LEN,
			"%s\n", dev_name(dev));
	if (err < 0){
		mbox_err("%s snprintf dev_name failed: %d\n", dev_name(dev), err);

		return err;
	}

	ipcmbase = mbox->base;
	if (mbox->ipcm_id >= (uint8_t)MBOX_IPCM2) {
		mbox_err("%s: BPU mailbox does not support viewing register status!!!\n", dev_name(dev));
		return 0;
	}

	for (mbox_id = 0; mbox_id < num_ch_mbox; mbox_id++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		reg_src = com_get_src(ipcmbase, mbox_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		reg_dst = com_get_dst(ipcmbase, mbox_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		reg_mset = com_get_irq_cfgstatus(ipcmbase, mbox_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		reg_send = com_get_sendreg(ipcmbase, mbox_id);
		if (reg_src) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			err = snprintf(buf + mbox_id * MBOX_TOOL_LEN * MBOX_TOOL_OFFSET + MBOX_TOOL_LEN,
					MBOX_TOOL_LEN,
					"\tmbox_id[%02d]\tstatus: used\t",
					mbox_id);
			if (err < 0){
				mbox_err("%s mbox_id[%d] snprintf failed: %d\n", dev_name(dev), mbox_id, err);

				return err;
			}
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			err = snprintf(buf + mbox_id * MBOX_TOOL_LEN * MBOX_TOOL_OFFSET + MBOX_TOOL_LEN,
					MBOX_TOOL_LEN,
					"\tmbox_id[%02d]\tstatus: unused\t",
					mbox_id);
			if (err < 0){
				mbox_err("%s mbox_id[%d] snprintf failed: %d\n", dev_name(dev), mbox_id, err);

				return err;
			}
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		memset(reg_dump, '\0', MBOX_TOOL_LEN);
		err = snprintf(reg_dump, MBOX_TOOL_LEN,
				"src[%08x]\tdst[%08x]\tmset[%08x]\tsend[%08x]\n",
				reg_src, reg_dst, reg_mset, reg_send);
		if (err < 0){
			mbox_err("%s mbox_id[%d] snprintf register failed: %d\n", dev_name(dev), mbox_id, err);

			return err;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		strncat(buf + mbox_id * MBOX_TOOL_LEN * MBOX_TOOL_OFFSET + MBOX_TOOL_LEN,
			reg_dump, MBOX_TOOL_LEN);
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	mbox_dbg("%s mbox debug tool show exit\n", dev_name(dev));

	return ((ssize_t)mbox_id * (ssize_t)MBOX_TOOL_LEN * (ssize_t)MBOX_TOOL_OFFSET);
}

static ssize_t hb_pl320_tool_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	mbox_dbg("mbox debug tool store\n");

	return (ssize_t)len;
}
#endif

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
// static DEVICE_ATTR(mbox_tool, S_IRUGO | S_IWUSR, hb_pl320_tool_show, hb_pl320_tool_store);

static struct mbox_chan *pl320_chan_xlate(struct mbox_controller *controller,
					   const struct of_phandle_args *spec)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_pl320_dev *mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(controller->dev);
	struct pl320_mbox *mbox = mbox_pm->mbox;
	struct mbox_chan_cfg *mchan;
	struct mbox_chan *chan;
	uint32_t offset = 0;

	if (mbox->ipcm_id == (uint8_t)MBOX_IPCM1)
		offset = IPCM1_CHAN_OFFSET;
	if ((spec->args[MBOX_CHAN_ID] >= (uint32_t)MAX_CHAN_PER_IPCM) ||
	    (spec->args[MBOX_CHAN_ID] < offset) ||
	    (spec->args[SEND_MBOX_ID] >= (uint32_t)NUM_MBOX) ||
	    (spec->args[RECV_MBOX_ID] >= (uint32_t)NUM_MBOX)) {
		dev_err(mbox->dev, "Invalid mailbox channel parameter  %d\n", spec->args[MBOX_CHAN_ID]);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return ERR_PTR(-EINVAL);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	chan = mbox->chan + spec->args[MBOX_CHAN_ID];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mchan = (struct mbox_chan_cfg *)chan->con_priv;
	mchan->send_mbox_id = (uint8_t)spec->args[SEND_MBOX_ID];
	mchan->recv_mbox_id = (uint8_t)spec->args[RECV_MBOX_ID];
	mchan->local_id = (uint8_t)spec->args[SEND_MBOX_ID];
	mchan->remote_id = (uint8_t)spec->args[RECV_MBOX_ID];
	mchan->local_ack_link_mode = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox_dbg("mbox_info sendmbox %d, recvmbox %d, local_id %d remote_id %d linkmod %d chan %pK mchan %pK\n",
		mchan->send_mbox_id, mchan->recv_mbox_id, mchan->local_id, mchan->remote_id,
		mchan->local_ack_link_mode, chan, mchan);

	return chan;
}

static void *mbox_irq_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mbox_chan *chan = (struct mbox_chan *)data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mbox_chan_cfg *chan_cfg = (struct mbox_chan_cfg *)chan->con_priv;
	int32_t id;
	struct sched_param param = {0};

	char th_name[16];
	(void)snprintf(th_name, sizeof(th_name), "mbox_irq-%d", chan_cfg->local_id);
	(void)pthread_setname_np(0, th_name);

	id = InterruptAttachThread((int)chan_cfg->irq, _NTO_INTR_FLAGS_NO_UNMASK);
	if (id == -1) {
		mbox_err("mbox: Failed to InterruptAttachThread of irq:%d", chan_cfg->irq);
		return NULL;
	}

	param.sched_priority = OSAL_THREAD_PRI_IRQ;
	(void)sched_setscheduler(0, SCHED_FIFO, &param);

	mbox_dbg("mbox chan:%d irq:%d attach success\n", chan_cfg->local_id, chan_cfg->irq);

	for (;;) {
		mbox_dbg("wait irq %d\n", chan_cfg->irq);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		int const rc = InterruptWait((int)(_NTO_INTR_WAIT_FLAGS_UNMASK |
						_NTO_INTR_WAIT_FLAGS_FAST), NULL);
		mbox_dbg("get  irq %d\n", chan_cfg->irq);

		if (rc == -1) {
			mbox_err("mbox: InterruptWait error, rc:%d", rc);
			break;
		}

		if (hb_mbox_handler((int32_t)chan_cfg->irq, NULL) == IRQ_WAKE_THREAD) {
			hb_mbox_softirq((int)chan_cfg->irq, chan);
		}
	}

	return NULL;
}

int32_t mbox_chan_irq_register(uint32_t mbox_id, struct of_phandle_args *spec)
{
	int32_t ret = 0;
	struct pl320_mbox *mbox = NULL;
	struct mbox_chan_cfg *mchan;
	uint32_t index = spec->args[MBOX_CHAN_ID];

	mbox_dbg("mbox_id:%u, index:%u\n", mbox_id, index);

	if (hb_pl320_devs[mbox_id] == NULL) {
		mbox_err("mbox_id:%u is not init.\n", mbox_id);
		return -EINVAL;
	}

	mbox = hb_pl320_devs[mbox_id]->mbox;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	mchan = (struct mbox_chan_cfg *)mbox->chan[index].con_priv;

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (mchan->pthread == 0) {
		mbox_dbg("mbox_info irq %d, devname, chan_idx:%d arg %pK\n",
			mchan->irq, index, &mbox->chan[index]);

		ret = pthread_create(&mchan->pthread, NULL, mbox_irq_thread, &mbox->chan[index]);
		if (ret < 0) {
			return ret;
		}
	}

	// err = devm_request_threaded_irq(dev, mchan->irq,
	// 				hb_mbox_handler,
	// 				hb_mbox_softirq,
	// 				IRQF_ONESHOT,
	// 				dev_name(dev),
	// 				(void *)&mbox->chan[i + offset]);
	// if (err) {
	// 	mbox_err("Failed to request mailbox irq %d, err = %d\n", mchan->irq, err);
	// 	return err;
	// }

	return 0;
}

static int32_t get_mbox_irq_resource(struct platform_device *pdev, struct pl320_mbox *mbox,
					uint32_t offset)
{
	struct mbox_chan_cfg *mchan;
	struct mbox_chan_cfg *pchan;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pchan = (struct mbox_chan_cfg *)osal_kzalloc(mbox->num_mbox_chan * sizeof(struct mbox_chan_cfg), GFP_KERNEL);
	if (pchan == NULL){
		dev_err(&pdev->dev,"no memory for mailbox channel\n");
		return -ENOMEM;
	}
	for (uint32_t i = 0; i < mbox->num_mbox_chan; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		mchan = pchan + i;
		mchan->irq = (uint32_t)platform_get_irq(pdev, (uint32_t)i);
		mchan->parent = mbox;
		mbox->chan[i + offset].con_priv = (void *)mchan;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mbox_dbg("mbox_info irq %d, devname %s, arg %pK\n",
			mchan->irq, dev_name(&pdev->dev), &mbox->chan[i + offset]);
		// err = devm_request_threaded_irq(dev, mchan->irq,
		// 				hb_mbox_handler,
		// 				hb_mbox_softirq,
		// 				IRQF_ONESHOT,
		// 				dev_name(dev),
		// 				(void *)&mbox->chan[i + offset]);
		// if (err) {
		// 	dev_err(dev, "Failed to request mailbox irq %d, err = %d\n", mchan->irq, err);
		// 	return err;
		// }
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_spin_init(&mchan->irq_spinlock);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_spin_init(&mchan->flush_spinlock);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_mutex_init(&mchan->client_lock);
	}
	//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t get_mbox_dev_resource(struct platform_device *pdev, struct pl320_mbox *mbox)
{
	int32_t err;
	struct device *dev = &pdev->dev;
	struct device_node *mailbox_node;
	uint8_t int_arry[MAX_LOCAL_IRQ];
	struct hb_pl320_dev *mbox_pm = NULL;
	struct resource *res = NULL;
	uint32_t offset = 0;

	mailbox_node = dev->of_node;
	if (mailbox_node == NULL){
		dev_err(dev,"no pl320 mailbox device ndoe\n");

		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	mbox_pm = (struct hb_pl320_dev *)osal_kzalloc(sizeof(*mbox_pm), GFP_KERNEL);
	if (mbox_pm == NULL) {
		dev_err(dev,"mbox_pm kzalloc fail\n");
		return -ENOMEM;
	}

	dev_set_drvdata(dev, (void *)mbox_pm);
	err = of_property_read_u8(mailbox_node, "ipcm_id", &mbox->ipcm_id);
	if ((err != 0) || (mbox->ipcm_id >= (uint8_t)NUM_IPCM)) {
		dev_err(dev, "ipcm_id read failed %d\n", err);

		return err;
	}

	if (mbox->ipcm_id == (uint32_t)MBOX_IPCM1) {
		offset = IPCM1_CHAN_OFFSET;
	}
	err = of_property_read_u8(mailbox_node, "num_mbox_chan", &mbox->num_mbox_chan);
	if ((err != 0) || (mbox->num_mbox_chan > (uint8_t)MAX_CHAN_PER_IPCM - offset)) {
		dev_err(dev, "num_mbox_chan read failed %d\n", err);

		return err;
	}

	err = of_property_read_u8(mailbox_node, "num_local_irq", &mbox->num_local_irq);
	if ((err != 0) || (mbox->num_local_irq > (uint8_t)MAX_LOCAL_IRQ)) {
		dev_err(dev, "num_local_irq read failed %d\n", err);

		return err;
	}

	err = of_property_read_variable_u8_array(mailbox_node, "int_id", int_arry, 1, MAX_LOCAL_IRQ);
	if (err < 0) {
		dev_err(dev, "int_id arry read failed %d\n", err);

		return err;
	}

	mbox_pm->fusa_module_id = (uint16_t)ModuleId_Mailbox3 + (uint16_t)mbox->ipcm_id;
	osal_atomic_set(&mbox_pm->refcnt, 0);
	mbox->num_data = NUM_DATA;
	mbox->num_int = NUM_INT;
	mbox->num_mbox = NUM_MBOX;
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		dev_err(dev, "platform_get_resource failed\n");

		return -ENODEV;
	}

	mbox_dbg("platform_get_resource:start:0x%x, size:0x%x\n",res->start, res->end - res->start + 1U);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	mbox->base =(uint8_t *)osal_iomap(res->start, res->end - res->start + 1U);
	if (mbox->base == NULL) {
		dev_err(dev, "ioremap failed\n");

		return -ENOMEM;
	}
	mbox_pm->reg_size = (uint64_t)(res->end - res->start) + 1llu;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	mbox_pm->reg_dump = osal_kzalloc(mbox_pm->reg_size, GFP_KERNEL);
	if (mbox_pm->reg_dump == NULL){
		dev_err(dev,"no memory for reg_dump\n");
		osal_iounmap((void *)mbox->base);
		return -ENOMEM;
	}

	err = get_mbox_irq_resource(pdev, mbox, offset);
	if (err < 0) {
		dev_err(dev, "Failed to request mailbox irq resource, err = %d\n", err);
		osal_iounmap((void *)mbox->base);
		return err;
	}

	mbox_pm->mbox = mbox;
	hb_pl320_devs[mbox->ipcm_id] = mbox_pm;

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox_dbg("ipcmid %d, numchan %d, numlocalirq %d\n",
		mbox->ipcm_id, mbox->num_mbox_chan, mbox->num_local_irq);

	return 0;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_pl320_probe(struct platform_device *pdev)
{
	int32_t err;
	struct device *dev = &pdev->dev;
	struct pl320_mbox *mbox;
	struct hb_pl320_dev *mbox_pm = NULL;

	dev_dbg(dev, "hb_pl320 initing\n");

	mbox_framework_api_init();

	if (of_device_is_compatible(dev->of_node, "hobot,hobot-pl320") == 0){
		dev_err(dev,"no node for hobot-pl320\n");

		return -ENODEV;
	}
	/* Allocate memory for mbox */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	mbox = (struct pl320_mbox *)osal_kzalloc(sizeof(*mbox), GFP_KERNEL);
	if (mbox == NULL){
		dev_err(dev,"no memory for mailbox\n");
		return -ENOMEM;
	}

	err = get_mbox_dev_resource(pdev, mbox);
	if(err){
		dev_err(dev,"get resource of mailbox failed\n");

		return err;
	}

	mbox->dev = dev;
	mbox->controller.dev = dev;
	mbox->controller.ipcm_id = mbox->ipcm_id;
	mbox->controller.chans = mbox->chan;
	mbox->controller.num_chans = MAX_CHAN_PER_IPCM;
	mbox->controller.ops = &pl320_chan_ops;
	mbox->controller.of_xlate = pl320_chan_xlate;
	/*tx_done intterrupt*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox->controller.txdone_irq = true;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	mbox->controller.txdone_poll = false;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(&pdev->dev);
	mbox_pm->mbox = mbox;

#ifdef MBOX_FUSA_STL // fusa
	err = diag_report_probe_sta(mbox_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_probe_sta failed: %d\n", err);
	}
#endif
	err = devm_mbox_controller_register(dev, &mbox->controller);
	if (err) {
		dev_err(dev, "Failed to register mailboxes %d\n", err);
		osal_iounmap((void *)mbox->base);

		return err;
	}

	err = device_create_file(dev);
	if (err < 0) {
		dev_err(dev,"device_create_file failed: %d\n", err);
		osal_iounmap((void *)mbox->base);

		return err;
	}
#ifdef MBOX_FUSA_STL // fusa
	err = diag_report_probe_sta(mbox_pm->fusa_module_id, MODULE_STATE_END);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_probe_sta failed: %d\n", err);
	}
#endif
	dev_info(dev, "PL320 Mailbox:%u registered\n", mbox->ipcm_id);

	return 0;
}

#if 0
static int32_t hb_pl320_remove(struct hb_pl320_dev *mbox_pm)
{
	int32_t err = 0;
	struct pl320_mbox *mbox;

	device_remove_file(mbox_pm);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	// mbox_pm = (struct hb_pl320_dev *)dev_get_drvdata(&pdev->dev);
	mbox = mbox_pm->mbox;
	if (mbox == NULL || (mbox->base) == NULL) {
		mbox_err("%s mbox or mbox->base is NULL\n", os_devname(mbox_pm));

		return -EINVAL;
	}
	osal_iounmap((void *)mbox->base);
#ifdef MBOX_FUSA_STL//fusa
	err = diag_report_remove_sta(mbox_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_remove_sta failed: %d\n", err);
	}

	err = diag_report_remove_sta(mbox_pm->fusa_module_id, MODULE_STATE_END);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_remove_sta failed: %d\n", err);
	}
#endif
	mbox_info("hb_pl320 removed\n");

	return err;
}


static void suspend_dump_register(struct hb_pl320_dev *mbox_pm, uint32_t offset)
{
	struct mbox_chan_cfg *mchan;
	uint32_t tmp_val = 0u;
	uint8_t *ipcmbase = mbox_pm->mbox->base;
	uint8_t send_mbox_id;

	for (uint8_t i = 0u; i < mbox_pm->mbox->num_mbox_chan; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		mchan = (struct mbox_chan_cfg *)mbox_pm->mbox->chan[i + offset].con_priv;
		if (mchan->state == false) {
			continue;
		}
		send_mbox_id = mchan->send_mbox_id;
		/*dump send_mbox_id register*/
		tmp_val = com_get_src(ipcmbase, send_mbox_id);
		memcpy(&mbox_pm->reg_dump[DUMP_OFFSET(i, SRCREG_IDX)],
			(uint8_t *)&tmp_val, sizeof(uint32_t));
		if (tmp_val != 0u) {
			tmp_val = com_get_irq_cfgstatus(ipcmbase, send_mbox_id);
			memcpy(&mbox_pm->reg_dump[DUMP_OFFSET(i, MASKREG_IDX)],
				(uint8_t *)&tmp_val, sizeof(uint32_t));
			tmp_val = com_get_sendreg(ipcmbase, send_mbox_id);
			memcpy(&mbox_pm->reg_dump[DUMP_OFFSET(i, SENDREG_IDX)],
				(uint8_t *)&tmp_val, sizeof(uint32_t));
			for (uint8_t j = 0; j < (uint8_t)NUM_DATA; j++) {
				tmp_val = com_get_mboxdata(ipcmbase, send_mbox_id, j);
				memcpy(&mbox_pm->reg_dump[DUMP_OFFSET(i, DATAREG_IDX + j)],
					(uint8_t *)&tmp_val, sizeof(uint32_t));
			}
		}
	}
}

static int32_t hb_pl320_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_pl320_dev *mbox_pm = (struct hb_pl320_dev * )dev_get_drvdata(dev);
	int32_t err = 0;
	uint32_t offset = 0u;
	struct mbox_chan_cfg *mchan;
	uint32_t t = WAIT_SUSPEND_TIME;

	if (IS_ERR_OR_NULL((void*)mbox_pm)) {
		mbox_err("Invalid dev, mbox_pm is invlaid or null\n");
		return -EINVAL;
	}

	if (mbox_pm->mbox == NULL) {
		mbox_err("Invalid dev, mbox_pm->mbox is null\n");
		return -EINVAL;
	}

	if (mbox_pm->reg_dump == NULL) {
		mbox_err("Invalid dev, mbox_pm->reg_dump is null\n");
		return -EINVAL;
	}
#ifdef MBOX_FUSA_STL
	err = diag_obtain_execution_permissions(mbox_pm->fusa_module_id);
	if (err < 0) {
		mbox_err("hb_pl320 diag_obtain_execution_permissions failed: %d\n", err);
	}

	err = diag_report_suspend_sta(mbox_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_resume_sta failed: %d\n", err);
	}
#endif
	if (mbox_pm->mbox->ipcm_id == (uint32_t)MBOX_IPCM1) {
		offset = IPCM1_CHAN_OFFSET;
	}

	for (uint8_t i = 0u; i < mbox_pm->mbox->num_mbox_chan; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		mchan = (struct mbox_chan_cfg *)mbox_pm->mbox->chan[i + offset].con_priv;
		osal_disable_irq(mchan->irq);
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	while ((t--) && (osal_atomic_read(&mbox_pm->refcnt) != 0)) {
		osal_msleep(1);
	}

	if (osal_atomic_read(&mbox_pm->refcnt) != 0) {
		mbox_err("hb_pl320 refcnt is %d\n", osal_atomic_read(&mbox_pm->refcnt));
		for (uint8_t i = 0u; i < mbox_pm->mbox->num_mbox_chan; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			mchan = (struct mbox_chan_cfg *)mbox_pm->mbox->chan[i + offset].con_priv;
			osal_enable_irq(mchan->irq);
		}
		return -EBUSY;
	}

	if (mbox_pm->mbox->ipcm_id < (uint32_t)MBOX_IPCM2) {
		suspend_dump_register(mbox_pm, offset);
	}
#ifdef MBOX_FUSA_STL
	err = diag_report_suspend_sta(mbox_pm->fusa_module_id, MODULE_STATE_END);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_resume_sta failed: %d\n", err);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	mbox_dbg("hb_pl320 suspended\n");

	return err;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void resume_fill_register(struct hb_pl320_dev *mbox_pm, uint32_t offset)
{
	struct mbox_chan_cfg *mchan;
	uint32_t tmp_val = 0u;
	uint8_t *ipcmbase = mbox_pm->mbox->base;
	uint8_t send_mbox_id;
	uint8_t local_id;
	uint8_t remote_id;
	uint8_t *reg_dump = mbox_pm->reg_dump;

	for (uint8_t i = 0u; i < mbox_pm->mbox->num_mbox_chan; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		mchan = (struct mbox_chan_cfg *)mbox_pm->mbox->chan[i + offset].con_priv;
		if (mchan->state == false) {
			continue;
		}
		send_mbox_id = mchan->send_mbox_id;
		local_id = mchan->local_id;
		remote_id = mchan->remote_id;
		/*resume send_mbox_id register*/
		memcpy((uint8_t *)&tmp_val, &reg_dump[DUMP_OFFSET(i, SRCREG_IDX)], sizeof(uint32_t));
		if (tmp_val != 0u) {
			(void)com_set_src(ipcmbase, send_mbox_id, local_id);
			(void)com_set_dst(ipcmbase, send_mbox_id, remote_id);
			(void)com_set_mode(ipcmbase, send_mbox_id,
				mchan->local_ack_link_mode);
			memcpy((uint8_t *)&tmp_val, &reg_dump[DUMP_OFFSET(i, MASKREG_IDX)], sizeof(uint32_t));
			if ((tmp_val & BIT(local_id)) != 0u) {
				(void)com_enable_irq(ipcmbase, send_mbox_id, local_id);
			}
			if ((tmp_val & BIT(remote_id)) != 0u) {
				(void)com_enable_irq(ipcmbase, send_mbox_id, remote_id);
			}
			memcpy((uint8_t *)&tmp_val, &reg_dump[DUMP_OFFSET(i, SENDREG_IDX)], sizeof(uint32_t));
			if (tmp_val == SEND_NOTIFY) {
				com_tx_notify(ipcmbase, send_mbox_id);
			} else if (tmp_val == ACK_NOTIFY) {
				com_ack_notify(ipcmbase, send_mbox_id);
			} else {
				mbox_dbg("sendreg val %u\n", tmp_val);
			}
			for (uint8_t j = 0; j < (uint8_t)NUM_DATA; j++) {
				memcpy((uint8_t *)&tmp_val, &reg_dump[DUMP_OFFSET(i, DATAREG_IDX + j)],
					sizeof(uint32_t));
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				(void)os_write_register(com_get_mboxdata_addr(ipcmbase, send_mbox_id, j), tmp_val);
			}
		}
	}
}

static int32_t hb_pl320_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_pl320_dev *mbox_pm = (struct hb_pl320_dev * )dev_get_drvdata(dev);
	int32_t err = 0;
	uint32_t offset = 0u;
	struct mbox_chan_cfg *mchan;

	if (IS_ERR_OR_NULL((void*)mbox_pm)) {
		mbox_err("Invalid dev, mbox_pm is invlaid or null\n");
		return -EINVAL;
	}

	if (mbox_pm->mbox == NULL) {
		mbox_err("Invalid dev, mbox_pm->mbox is null\n");
		return -EINVAL;
	}

	if (mbox_pm->reg_dump == NULL) {
		mbox_err("Invalid dev, mbox_pm->reg_dump is null\n");
		return -EINVAL;
	}
#ifdef MBOX_FUSA_STL
	err = diag_report_resume_sta(mbox_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_resume_sta failed: %d\n", err);
	}
#endif

	if (mbox_pm->mbox->ipcm_id == (uint32_t)MBOX_IPCM1) {
		offset = IPCM1_CHAN_OFFSET;
	}

	if (mbox_pm->mbox->ipcm_id < (uint32_t)MBOX_IPCM2) {
		resume_fill_register(mbox_pm, offset);
	}

	for (uint8_t i = 0u; i < mbox_pm->mbox->num_mbox_chan; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		mchan = (struct mbox_chan_cfg *)mbox_pm->mbox->chan[i + offset].con_priv;
		osal_enable_irq(mchan->irq);
	}
#ifdef MBOX_FUSA_STL
	err = diag_report_resume_sta(mbox_pm->fusa_module_id, MODULE_STATE_END);
	if (err < 0) {
		mbox_err("hb_pl320 diag_report_resume_sta failed: %d\n", err);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	mbox_dbg("hb_pl320 resumed\n");

	return err;
}
#endif
