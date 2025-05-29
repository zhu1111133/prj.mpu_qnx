/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot-j6i2c.h"
#include "hobot-j6i2c-debug.h"
#include "hobot-j6i2c-stl.h"

static void hobot_j6i2c_configure_scl_timing_standard_mode(const hobot_j6i2c_t *dev)
{
	uint32_t hcnt, lcnt;
	uint32_t sda_falling_time, scl_falling_time;

	/* Set standard and fast speed deviders for high/low periods */
	sda_falling_time = (dev->sda_falling_time > 0u) ? dev->sda_falling_time : DEFAULT_FALLING_TIME; /* ns */
	scl_falling_time = (dev->scl_falling_time > 0u) ? dev->scl_falling_time : DEFAULT_FALLING_TIME; /* ns */

	/* Set SCL timing parameters for standard-mode */
	if ((dev->ss_hcnt > 0u) && (dev->ss_lcnt > 0u)) {
		hcnt = dev->ss_hcnt;
		lcnt = dev->ss_lcnt;
	} else {
		hcnt = hobot_j6i2c_scl_hcnt(hobot_j6i2c_clk_rate(dev),
					TIME_5000NS,	/* tHD;STA = tHIGH = 5.0 us */
					sda_falling_time,
					1,		/* 0: DW default, 1: Ideal */
					0);		/* No offset */
		lcnt = hobot_j6i2c_scl_lcnt(hobot_j6i2c_clk_rate(dev),
					TIME_4700NS,	/* tLOW = 4.7 us */
					scl_falling_time,
					0);		/* No offset */
	}
	hobot_j6i2c_writel(dev, hcnt, DW_IC_SS_SCL_HCNT);
	hobot_j6i2c_writel(dev, lcnt, DW_IC_SS_SCL_LCNT);
}

static void hobot_j6i2c_configure_scl_timing_fast_mode(const hobot_j6i2c_t *dev)
{
	uint32_t hcnt, lcnt;
	uint32_t sda_falling_time, scl_falling_time;

	/* Set standard and fast speed deviders for high/low periods */
	sda_falling_time = (dev->sda_falling_time > 0u) ? dev->sda_falling_time : DEFAULT_FALLING_TIME; /* ns */
	scl_falling_time = (dev->scl_falling_time > 0u) ? dev->scl_falling_time : DEFAULT_FALLING_TIME; /* ns */

	/* Set SCL timing parameters for fast-mode or fast-mode plus */
	if ((dev->clk_freq == FREQ_1MHZ) && (dev->fp_hcnt > 0u) && (dev->fp_lcnt > 0u)) {
		hcnt = dev->fp_hcnt;
		lcnt = dev->fp_lcnt;
	} else if ((dev->fs_hcnt > 0u) && (dev->fs_lcnt > 0u)) {
		hcnt = dev->fs_hcnt;
		lcnt = dev->fs_lcnt;
	} else {
		hcnt = hobot_j6i2c_scl_hcnt(hobot_j6i2c_clk_rate(dev),
					TIME_900NS,	/* tHD;STA = tHIGH = 0.9 us */
					sda_falling_time,
					1,		/* 0: DW default, 1: Ideal */
					0);		/* No offset */
		lcnt = hobot_j6i2c_scl_lcnt(hobot_j6i2c_clk_rate(dev),
					TIME_1300NS,	/* tLOW = 1.3 us */
					scl_falling_time,
					0);		/* No offset */
	}
	hobot_j6i2c_writel(dev, hcnt, DW_IC_FS_SCL_HCNT);
	hobot_j6i2c_writel(dev, lcnt, DW_IC_FS_SCL_LCNT);
}

static void hobot_j6i2c_configure_scl_timing_high_mode(hobot_j6i2c_t *dev)
{
	uint32_t hcnt, lcnt;
	uint32_t comp_param1 = hobot_j6i2c_readl(dev, DW_IC_COMP_PARAM_1);

	if ((dev->master_cfg & DW_IC_CON_SPEED_MASK) == DW_IC_CON_SPEED_HIGH) {
		if ((comp_param1 & DW_IC_COMP_PARAM_1_SPEED_MODE_MASK)	/* PRQA S 1840 */
				!= DW_IC_COMP_PARAM_1_SPEED_MODE_HIGH) {
			dev_err(dev, "High Speed not supported!\n");
			dev->master_cfg &= ~DW_IC_CON_SPEED_MASK;
			dev->master_cfg |= DW_IC_CON_SPEED_FAST;
		} else if ((dev->hs_hcnt > 0u) && (dev->hs_lcnt > 0u)) {
			hcnt = dev->hs_hcnt;
			lcnt = dev->hs_lcnt;
			hobot_j6i2c_writel(dev, hcnt, DW_IC_HS_SCL_HCNT);
			hobot_j6i2c_writel(dev, lcnt, DW_IC_HS_SCL_LCNT);
		} else {
			dev_warn(dev, "not support\n");
		}
	}
}

static void hobot_j6i2c_configure_sda_hold_time(hobot_j6i2c_t *dev)
{
	uint32_t reg = hobot_j6i2c_readl(dev, DW_IC_COMP_VERSION);

	if (reg >= DW_IC_SDA_HOLD_MIN_VERS) {
		if (dev->sda_hold_time == 0u) {
			/* Keep previous hold time setting if no one set it */
			dev->sda_hold_time = hobot_j6i2c_readl(dev, DW_IC_SDA_HOLD);
		}
		/*
		 * Workaround for avoiding TX arbitration lost in case I2C
		 * slave pulls SDA down "too quickly" after falling egde of
		 * SCL by enabling non-zero SDA RX hold. Specification says it
		 * extends incoming SDA low to high transition while SCL is
		 * high but it apprears to help also above issue.
		 */
		if ((dev->sda_hold_time & DW_IC_SDA_HOLD_RX_MASK) == 0u) {	/* PRQA S 1840 */
			uint64_t tmp = (uint64_t)dev->sda_hold_time | (1UL << DW_IC_SDA_HOLD_RX_SHIFT);
			dev->sda_hold_time = (uint32_t)tmp;
		}
		hobot_j6i2c_writel(dev, dev->sda_hold_time, DW_IC_SDA_HOLD);
	} else {
		dev_warn(dev, "Hardware too old to adjust SDA hold time.\n");
	}
}

static void hobot_j6i2c_configure_fifo(const hobot_j6i2c_t *dev)
{
	/* Configure Tx/Rx FIFO threshold levels */
	hobot_j6i2c_writel(dev, dev->tx_fifo_depth / I2C_FIFO_LEN_DIV, DW_IC_TX_TL);
#ifdef CONFIG_I2C_STL
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	hobot_j6i2c_readback_check((hobot_j6i2c_t *)dev, DW_IC_TX_TL, dev->tx_fifo_depth / I2C_FIFO_LEN_DIV);
#endif
	hobot_j6i2c_writel(dev, 0, DW_IC_RX_TL);

	/* Configure the I2C master */
	hobot_j6i2c_writel(dev, dev->master_cfg, DW_IC_CON);
}

/**
 * i2c_dw_init() - Initialize the designware I2C master hardware
 * @dev: device private data
 *
 * This functions configures and enables the I2C master.
 * This function is called during I2C init function, and in case of timeout at
 * run time.
 */
int32_t hobot_j6i2c_init_master(hobot_j6i2c_t *dev)
{
	uint32_t reg;
	mtx_lock(&dev->lock);

	reg = hobot_j6i2c_readl(dev, DW_IC_COMP_TYPE);
	if (reg == DW_IC_COMP_TYPE_VALUE) {	/* PRQA S 3469 */
		/* Configure register endianess access */
		dev->flags |= ACCESS_SWAP;
	} else if (reg == (DW_IC_COMP_TYPE_VALUE & DW_IC_COMP_TYPE_MASK)) {
		/* Configure register access mode 16bit */
		dev->flags |= ACCESS_16BIT;
	} else {
		if (reg != DW_IC_COMP_TYPE_VALUE) {			/* PRQA S 2004 */
			dev_err(dev, "Unknown Synopsys component type: 0x%08x\n", reg);
			mtx_unlock(&dev->lock);
			return -ENODEV;
		}
	}
	/* Disable the adapter */
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
	hobot_j6i2c_enable_and_wait(dev, (uint32_t)false);

	/* Set SCL timing parameters for standard-mode */
	hobot_j6i2c_configure_scl_timing_standard_mode(dev);

	/* Set SCL timing parameters for fast-mode or fast-mode plus */
	hobot_j6i2c_configure_scl_timing_fast_mode(dev);

	/* Set SCL timing parameters for high-mode */
	hobot_j6i2c_configure_scl_timing_high_mode(dev);

	/* Configure SDA Hold Time if required */
	hobot_j6i2c_configure_sda_hold_time(dev);

	/* transmit FIFO DMA channel disabled */
	hobot_j6i2c_writel(dev, 0, DW_IC_DMA_CR);

	hobot_j6i2c_configure_fifo(dev);

	mtx_unlock(&dev->lock);
	return 0;
}

static void hobot_j6i2c_xfer_init(hobot_j6i2c_t *dev)
{
	struct i2c_msg *msgs = dev->msgs;
	uint32_t ic_con, ic_tar = 0;

	/* Disable the adapter */
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
	hobot_j6i2c_enable_and_wait(dev, (uint32_t)false);

	/* If the slave address is ten bit address, enable 10BITADDR */
	ic_con = hobot_j6i2c_readl(dev, DW_IC_CON);
	if ((msgs[dev->msg_write_idx].flags & (uint16_t)I2C_M_TEN) != 0u) {
		ic_con |= DW_IC_CON_10BITADDR_MASTER;
		/*
		 * If I2C_DYNAMIC_TAR_UPDATE is set, the 10-bit addressing
		 * mode has to be enabled via bit 12 of IC_TAR register.
		 * We set it always as I2C_DYNAMIC_TAR_UPDATE can't be
		 * detected from registers.
		 */
		ic_tar = (uint32_t)DW_IC_TAR_10BITADDR_MASTER;
	} else {
		ic_con &= ~DW_IC_CON_10BITADDR_MASTER;
	}

	/*support the function of changing speed in the process of xfering data*/
	if (dev->curr_freq != dev->clk_freq) {
		switch (dev->clk_freq) {
		case I2C_SPEED_STANDARD_MODE:
			ic_con |= DW_IC_CON_SPEED_STD;
			break;
		case I2C_SPEED_HIGH_MODE:
			ic_con |= DW_IC_CON_SPEED_HIGH;
			break;
		default:
			ic_con |= DW_IC_CON_SPEED_FAST;
			break;
		}
	}

	dev->curr_freq = dev->clk_freq;
	hobot_j6i2c_writel(dev, ic_con, DW_IC_CON);

	/*
	 * Set the slave (target) address and enable 10-bit addressing mode
	 * if applicable.
	 */
	hobot_j6i2c_writel(dev, msgs[dev->msg_write_idx].addr | ic_tar, DW_IC_TAR);

	/* Enforce disabled interrupts (due to HW issues) */
	hobot_j6i2c_disable_int(dev);

	/* Clear and enable interrupts */
	(void)hobot_j6i2c_readl(dev, DW_IC_CLR_INTR);
	hobot_j6i2c_writel(dev, DW_IC_INTR_MASTER_MASK, DW_IC_INTR_MASK);

	/* Enable the adapter */
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
	hobot_j6i2c_enable(dev, (uint32_t)true);

	/* Dummy read to avoid the register getting stuck on Bay Trail */
	(void)hobot_j6i2c_readl(dev, DW_IC_ENABLE_STATUS);
}

static bool hobot_j6i2c_xfer_msg_helper_writel(hobot_j6i2c_t *dev,struct i2c_msg *msgs,uint32_t cmd,
		uint32_t *rx_limit,uint8_t **buf){
	if ((msgs[dev->msg_write_idx].flags & (uint16_t)I2C_M_RD)) {	/* PRQA S 4542, 1861 */
			/* Avoid rx buffer overrun */
			if (dev->rx_outstanding >= dev->rx_fifo_depth)
				return true;
			hobot_j6i2c_writel(dev, cmd | (uint32_t)DW_IC_DATA_CMD_READ, DW_IC_DATA_CMD);
			(*rx_limit)--;
			dev->rx_outstanding++;
		} else {
			hobot_j6i2c_writel(dev, cmd | **buf, DW_IC_DATA_CMD);
			(*buf)++;
		}
	return false;
}

static void hobot_j6i2c_xfer_msg_helper(hobot_j6i2c_t *dev)
{
	struct i2c_msg *msgs = dev->msgs;
	uint32_t buf_len = dev->tx_buf_len;
	uint8_t *buf = dev->tx_buf;
	bool need_restart = (bool)false;

	uint32_t flags = msgs[dev->msg_write_idx].flags;
	uint32_t tx_limit = dev->tx_fifo_depth - hobot_j6i2c_readl(dev, DW_IC_TXFLR);
	uint32_t rx_limit = dev->rx_fifo_depth - hobot_j6i2c_readl(dev, DW_IC_RXFLR);

	if ((dev->status & STATUS_WRITE_IN_PROGRESS) == 0u) {
		/* new i2c_msg */
		buf = msgs[dev->msg_write_idx].buf;
		buf_len = msgs[dev->msg_write_idx].len;

		/*
		 * If both IC_EMPTYFIFO_HOLD_MASTER_EN and
		 * IC_RESTART_EN are set, we must manually
		 * set restart bit between messages.
		 */
		if (((dev->master_cfg & DW_IC_CON_RESTART_EN) != 0u) && (dev->msg_write_idx > 0))
			need_restart = (bool)true;
	}

	while ((buf_len > 0u) && (tx_limit > 0u) && (rx_limit > 0u)) {
		uint32_t cmd = 0;

		/*
		 * If IC_EMPTYFIFO_HOLD_MASTER_EN is set we must
		 * manually set the stop bit. However, it cannot be
		 * detected from the registers so we set it always
		 * when writing/reading the last byte.
		 */

		/*
		 * i2c-core always sets the buffer length of
		 * I2C_FUNC_SMBUS_BLOCK_DATA to 1. The length will
		 * be adjusted when receiving the first byte.
		 * Thus we can't stop the transaction here.
		 */
		if ((dev->msg_write_idx == (dev->msgs_num - 1)) && (buf_len == 1u)
				&& ((flags & (uint32_t)I2C_M_RECV_LEN) == 0u))	/* PRQA S 4542, 1841 */ {
			cmd |= (uint32_t)DW_IC_DATA_CMD_STOP;
		}

		if (need_restart) {
			cmd |= (uint32_t)DW_IC_DATA_CMD_RESTART;
			need_restart = (bool)false;
		}

		if(hobot_j6i2c_xfer_msg_helper_writel(dev,msgs,cmd,&rx_limit,&buf))
			break;

		tx_limit--;
		buf_len--;
	}

	dev->tx_buf = buf;
	dev->tx_buf_len = buf_len;
}

/*
 * Initiate (and continue) low level master read/write transaction.
 * This function is only called from hobot_j6i2c_isr, and pumping i2c_msg
 * messages into the tx buffer.  Even if the size of i2c_msg data is
 * longer than the size of the tx buffer, it handles everything.
 */
static void hobot_j6i2c_xfer_msg(hobot_j6i2c_t *dev)
{
	struct i2c_msg *msgs = dev->msgs;
	uint32_t intr_mask = DW_IC_INTR_MASTER_MASK;
	uint32_t addr = msgs[dev->msg_write_idx].addr;
	uint32_t buf_len, flags;

	for (; dev->msg_write_idx < dev->msgs_num; dev->msg_write_idx++) {
		/*
		 * If target address has changed, we need to
		 * reprogram the target address in the I2C
		 * adapter when we are done with this transfer.
		 */
		if (msgs[dev->msg_write_idx].addr != addr) {
			dev->msg_err = -EINVAL;
			break;
		}

		if (msgs[dev->msg_write_idx].len == 0u) {
			dev->msg_err = -EINVAL;
			break;
		}
		hobot_j6i2c_xfer_msg_helper(dev);

		buf_len = dev->tx_buf_len;
		flags = msgs[dev->msg_write_idx].flags;
		/*
		* Because we don't know the buffer length in the
		* I2C_FUNC_SMBUS_BLOCK_DATA case, we can't stop
		* the transaction here.
		*/
		if ((buf_len > 0u) || ((flags & (uint32_t)I2C_M_RECV_LEN) != 0u)) {	/* PRQA S 1841, 4542 */
			/* more bytes to be written */
			dev->status |= STATUS_WRITE_IN_PROGRESS;
			break;
		} else {
			dev->status &= ~STATUS_WRITE_IN_PROGRESS;
		}
	}

	/*
	 * If i2c_msg index search is completed, we don't need TX_EMPTY
	 * interrupt any more.
	 */
	if (dev->msg_write_idx == dev->msgs_num)
		intr_mask &= ~DW_IC_INTR_TX_EMPTY;

	if (dev->msg_err != 0)
		intr_mask = 0;

	hobot_j6i2c_writel(dev, intr_mask,  DW_IC_INTR_MASK);
}

static uint8_t hobot_j6i2c_recv_len(hobot_j6i2c_t *dev, uint8_t len)
{
	struct i2c_msg *msgs = dev->msgs;
	uint32_t flags = msgs[dev->msg_read_idx].flags;
	uint8_t tmp = len;

	/*
	 * Adjust the buffer length and mask the flag
	 * after receiving the first byte.
	 */
	tmp += ((flags & (uint32_t)I2C_CLIENT_PEC) > 0u) ? 2u : 1u;	/* PRQA S 4542, 1841, 3120 */
	dev->tx_buf_len = (uint32_t)(tmp - min(tmp, dev->rx_outstanding));	/* PRQA S ALL */
	msgs[dev->msg_read_idx].len = tmp;
	msgs[dev->msg_read_idx].flags &= ~((uint16_t)I2C_M_RECV_LEN);	/* PRQA S ALL */

	return tmp;
}

static void hobot_j6i2c_read(hobot_j6i2c_t *dev)
{
	struct i2c_msg *msgs = dev->msgs;
	uint32_t rx_valid;

	for (; dev->msg_read_idx < dev->msgs_num; dev->msg_read_idx++) {
		uint32_t len;
		uint8_t *buf;

		if ((msgs[dev->msg_read_idx].flags & (uint16_t)I2C_M_RD) == 0u)	/* PRQA S 4542, 1861 */
			continue;

		if ((dev->status & STATUS_READ_IN_PROGRESS) == 0u) {
			len = msgs[dev->msg_read_idx].len;
			buf = msgs[dev->msg_read_idx].buf;
		} else {
			len = dev->rx_buf_len;
			buf = dev->rx_buf;
		}

		rx_valid = hobot_j6i2c_readl(dev, DW_IC_RXFLR);

		while((len > 0u) && (rx_valid > 0u)) {
			uint32_t flags = msgs[dev->msg_read_idx].flags;
			*buf = (uint8_t)hobot_j6i2c_readl(dev, DW_IC_DATA_CMD);
			/* Ensure length byte is a valid value */
			if (((flags & (uint32_t)I2C_M_RECV_LEN) != 0u)	/* PRQA S 4542, 1841 */
					&& (*buf <= (uint8_t)I2C_SMBUS_BLOCK_MAX) && (*buf > 0u))
				len = hobot_j6i2c_recv_len(dev, *buf);

			buf++;
			dev->rx_outstanding--;
			rx_valid--;
			len--;

		}

		if (len > 0u) {
			dev->status |= STATUS_READ_IN_PROGRESS;
			dev->rx_buf_len = len;
			dev->rx_buf = buf;
			return;
		}

		dev->status &= ~STATUS_READ_IN_PROGRESS;
	}
}

static bool hobot_j6i2c_xfer_setdev(hobot_j6i2c_t *dev,struct i2c_msg *msg,int num,int32_t *ret){
	dev->msgs_num = num;
	dev->msgs = msg;
	dev->cmd_err = 0;
	dev->msg_write_idx = 0;
	dev->msg_read_idx = 0;
	dev->msg_err = 0;
	dev->status = STATUS_IDLE;
	dev->abort_source = 0;
	dev->rx_outstanding = 0;
	dev->to = HOBOT_J6I2C_TIMEOUT;

	/* no need use lock */
	//mtx_lock(&dev->lock);
	pthread_setschedprio(pthread_self(), OSAL_THREAD_PRI_IRQ);

	*ret = hobot_j6i2c_wait_bus_not_busy(dev);
	if (*ret < 0) {
		dev_err(dev, "hobot_j6i2c_wait_bus_not_busy error");
		dev->status |= (uint32_t)I2C_STATUS_BUSY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return true;	/* PRQA S 2001 */
	}

	/* Start the transfers */
	hobot_j6i2c_xfer_init(dev);

	//usleep(2);
	*ret = hobot_j6i2c_wait_xfer_completion(dev);
	if (*ret < 0) {
		dev_err(dev, "%s: wait xfer complete faild\n", __func__);
		hobot_j6i2c_recover_bus(dev);
		hobot_j6i2c_init_master(dev);
		*ret = -ETIMEDOUT;
		dev->status |= (uint32_t)I2C_STATUS_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return true;
	}
	return false;

}


int32_t hobot_j6i2c_xfer(hobot_j6i2c_t *dev, struct i2c_msg *msg, int num)
{
	int32_t ret = 0;

	if(hobot_j6i2c_xfer_setdev(dev,msg,num,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto done;	/* PRQA S 2001 */
	}

	/*
	 * We must disable the adapter before returning and signaling the end
	 * of the current transfer. Otherwise the hardware might continue
	 * generating interrupts which in turn causes a race condition with
	 * the following transfer.  Needs some more investigation if the
	 * additional interrupts are a hardware bug or this driver doesn't
	 * handle them correctly yet.
	 */
	 hobot_j6i2c_disable(dev);

	if (dev->msg_err != 0) {
		dev_err(dev, "msg err = %d\n", dev->msg_err);
		dev->status |= (uint32_t)I2C_STATUS_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto done;	/* PRQA S 2001 */
	}

	/* No error */
	if ((dev->cmd_err == 0u) && (dev->status == 0u)) {
		ret = dev->msgs_num;
	} else {
		/* We have an error */
		if (dev->cmd_err == DW_IC_ERR_TX_ABRT) {
			ret = hobot_j6i2c_handle_tx_abort(dev);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto done;
		}
		if (dev->status != 0u) {
			dev_err(dev, "transfer terminated early - interrupt latency too high?\n");
			ret = 0;
		}
	}

done:
#ifdef CONFIG_I2C_DEBUG
    if (dev->abort_source != 0U || dev->msg_err != 0 || dev->cmd_err != 0U) {
        /* If a transfer error occurs, we need to dump msgs and error code */
        hobot_j6i2c_msgs_rel_dump(dev, ERR_RELDUMP_ENABLE);
    } else {
        hobot_j6i2c_msgs_rel_dump(dev, ERR_RELDUMP_DISABLE);
    }

    hobot_j6i2c_msgs_fifo_in(dev);
#endif

	/* no need use lock */
	//mtx_unlock(&dev->lock);
	dev->status |= (uint32_t)I2C_STATUS_DONE;
	return ret;
}

static uint32_t hobot_j6i2c_read_clear_intrbits(hobot_j6i2c_t *dev)
{
	uint32_t stat;

	/*
	 * The IC_INTR_STAT register just indicates "enabled" interrupts.
	 * Ths unmasked raw version of interrupt status bits are available
	 * in the IC_RAW_INTR_STAT register.
	 *
	 * That is
	 *   stat = hobot_j6i2c_readl(IC_INTR_STAT);	PRQA S ALL qac-9.7.0-2051
	 * equals to
	 *   stat = hobot_j6i2c_readl(IC_RAW_INTR_STAT) & hobot_j6i2c_readl(IC_INTR_MASK);	PRQA S ALL qac-9.7.0-2051
	 *
	 * The raw version might be useful for debugging purposes.
	 */
	stat = hobot_j6i2c_readl(dev, DW_IC_INTR_STAT);

	/*
	 * Do not use the IC_CLR_INTR register to clear interrupts, or
	 * you'll miss some interrupts, triggered during the period from
	 * hobot_j6i2c_readl(IC_INTR_STAT) to hobot_j6i2c_readl(IC_CLR_INTR).
	 *
	 * Instead, use the separately-prepared IC_CLR_* registers.
	 */
	if ((stat & DW_IC_INTR_RX_UNDER) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_RX_UNDER);
	if ((stat & DW_IC_INTR_RX_OVER) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_RX_OVER);
	if ((stat & DW_IC_INTR_TX_OVER) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_TX_OVER);
	if ((stat & DW_IC_INTR_RD_REQ) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_RD_REQ);
	if ((stat & DW_IC_INTR_TX_ABRT) != 0u) {
		/*
		 * The IC_TX_ABRT_SOURCE register is cleared whenever
		 * the IC_CLR_TX_ABRT is read.  Preserve it beforehand.
		 */
		dev->abort_source = hobot_j6i2c_readl(dev, DW_IC_TX_ABRT_SOURCE);
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_TX_ABRT);
	}
	if ((stat & DW_IC_INTR_RX_DONE) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_RX_DONE);
	if ((stat & DW_IC_INTR_ACTIVITY) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_ACTIVITY);
	if ((stat & DW_IC_INTR_STOP_DET) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_STOP_DET);
	if ((stat & DW_IC_INTR_START_DET) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_START_DET);
	if ((stat & DW_IC_INTR_GEN_CALL) != 0u)
		(void)hobot_j6i2c_readl(dev, DW_IC_CLR_GEN_CALL);

	return stat;
}

/*
 * Interrupt service routine. This gets called whenever an I2C master interrupt
 * occurs.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int hobot_j6i2c_irq_handler_master(hobot_j6i2c_t *dev)
{
	uint32_t stat = hobot_j6i2c_read_clear_intrbits(dev);
	if ((stat & DW_IC_INTR_TX_ABRT) != 0u) {
		dev->cmd_err |= DW_IC_ERR_TX_ABRT;
		dev->status = STATUS_IDLE;
		/*
		 * Anytime TX_ABRT is set, the contents of the tx/rx
		 * buffers are flushed. Make sure to skip them.
		 */
		hobot_j6i2c_writel(dev, 0, DW_IC_INTR_MASK);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto tx_aborted;/* PRQA S 2001 */
	}

	if ((stat & DW_IC_INTR_RX_FULL) != 0u) {
		hobot_j6i2c_read(dev);
	}

	if ((stat & DW_IC_INTR_TX_EMPTY) != 0u) {
		hobot_j6i2c_xfer_msg(dev);
	}
	/*
	 * No need to modify or disable the interrupt mask here.
	 * hobot_j6i2c_xfer_msg() will take care of it according to
	 * the current transmit status.
	 */

tx_aborted:
	if (((stat & (DW_IC_INTR_TX_ABRT | DW_IC_INTR_STOP_DET)) != 0u) || (dev->msg_err != 0)) {
		return EOK;
	} else {
		if ((dev->flags & ACCESS_INTR_MASK) != 0u) {
			/* Workaround to trigger pending interrupt */
			stat = hobot_j6i2c_readl(dev, DW_IC_INTR_MASK);
			hobot_j6i2c_disable_int(dev);
			hobot_j6i2c_writel(dev, stat, DW_IC_INTR_MASK);
		}
	}

	return EAGAIN;
}

//const struct sigevent *hobot_j6i2c_isr(void *arg, int32_t id)		/* PRQA S 3206 */
int hobot_j6i2c_isr(hobot_j6i2c_t *dev)		/* PRQA S 3206 */
{
	//hobot_j6i2c_t *dev = (hobot_j6i2c_t *)arg;

	uint32_t stat, enabled;
	enabled = hobot_j6i2c_readl(dev, DW_IC_ENABLE);
	stat = hobot_j6i2c_readl(dev, DW_IC_RAW_INTR_STAT);

	if ((enabled == 0u) || ((stat & ~DW_IC_INTR_ACTIVITY) == 0u))
	{
#ifdef CONFIG_I2C_STL
		hobot_j6i2c_report_irq_mismatch(dev);
#endif
		dev_err(dev, "r null\n");
		return 0;
	}

	return hobot_j6i2c_irq_handler_master(dev);
}

int32_t hobot_j6i2c_master_probe(hobot_j6i2c_t *dev)
{
	int32_t ret = 0;

	dev->init = hobot_j6i2c_init_master;
	dev->disable = hobot_j6i2c_disable;
	dev->disable_int = hobot_j6i2c_disable_int;

	ret = dev->init(dev);
	if (ret != 0)
		return ret;

	hobot_j6i2c_disable_int(dev);

	 /* Initialize interrupt handler */
    SIGEV_INTR_INIT(&dev->intrevent);
	dev->intr = InterruptAttachEvent((int)dev->irq, &dev->intrevent, _NTO_INTR_FLAGS_TRK_MSK);
    if (dev->intr == -1) {
		dev_err(dev, "%s: fail InterruptAttach %x", __FUNCTION__, dev->irq);
        perror("InterruptAttach");
        return -1;
    }
	ret = i2c_init_recovery(dev);
	if (ret < 0) {
		dev_info(dev, "i2c_recovery init failed, can not recover the bus!!!");
	}

	return ret;
}

