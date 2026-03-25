/***************************************************************************
 *					  COPYRIGHT NOTICE
 *			 Copyright 2018 Horizon Robotics, Inc.
 *					 All rights reserved.
 ***************************************************************************/

#include <sys/mman.h>
#include <sys/neutrino.h>
#include <math.h>
#include <threads.h>
#include <assert.h>
#include <atomic.h>
#include <string.h>
#include <time.h>

#include "hobot-j6i2c.h"
#include "hobot-j6i2c-debug.h"
#include "hobot-j6i2c-stl.h"
#include "hobot-j6i2c-buslock.h"
#include "hb_powman.h"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define _i2c_slogf(dev, level, fmt, ...) \
	(i2c_slogf((dev)->verbosity, (level), (fmt), ##__VA_ARGS__))

#define I2C_REGS_BUFSIZE	(1024u)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hb_powman *powman;

enum {
	i2c_idle,
	i2c_write,
	i2c_read,
	i2c_write_read,
};


static void hobot_j6i2c_reset(hobot_j6i2c_t *dev)
{
	/*only support i2c0,1 reset*/
	//if (dev->bus_num < 2) {
	//	writel(1 << (dev->bus_num + 4), dev->safty_sys_base+ 0x24);
	//	usleep(2);
	//	writel(0 << (dev->bus_num + 4), dev->safty_sys_base + 0x24);
	//}
}


static void hobot_j6i2c_configure_master(hobot_j6i2c_t *dev)
{
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_1
	dev->functionality = (uint32_t)I2C_FUNC_10BIT_ADDR | (uint32_t)DW_IC_DEFAULT_FUNCTIONALITY;	/* PRQA S 4542, 1841 */

	dev->master_cfg = DW_IC_CON_MASTER | DW_IC_CON_SLAVE_DISABLE | DW_IC_CON_RESTART_EN;

	dev->mode = DW_IC_MASTER;

	switch (dev->clk_freq) {
	case I2C_SPEED_STANDARD_MODE:
		dev->master_cfg |= DW_IC_CON_SPEED_STD;
		break;
	case I2C_SPEED_HIGH_MODE:
		dev->master_cfg |= DW_IC_CON_SPEED_HIGH;
		break;
	default:
		dev->master_cfg |= DW_IC_CON_SPEED_FAST;
		break;
	}
}

static void hobot_j6i2c_set_fifo_size(hobot_j6i2c_t *dev)
{
	uint32_t param, tx_fifo_depth, rx_fifo_depth;

	/*
	 * Try to detect the FIFO depth if not set by interface driver,
	 * the depth could be from 2 to 256 from HW spec.
	 */
	param = hobot_j6i2c_read_comp_param(dev);
	tx_fifo_depth = ((param >> I2C_LEFT_16BIT) & I2C_MASK_8BIT) + 1u;
	rx_fifo_depth = ((param >> I2C_LEFT_8BIT)  & I2C_MASK_8BIT) + 1u;
	if (dev->tx_fifo_depth == 0u) {
		dev->tx_fifo_depth = tx_fifo_depth;
		dev->rx_fifo_depth = rx_fifo_depth;
	} else if (tx_fifo_depth >= I2C_FIFO_MIN_LEN) {
		dev->tx_fifo_depth = min(dev->tx_fifo_depth, tx_fifo_depth);/* PRQA S ALL */
		dev->rx_fifo_depth = min(dev->rx_fifo_depth, rx_fifo_depth);/* PRQA S ALL */
	} else {
		dev->tx_fifo_depth = tx_fifo_depth;
		dev->rx_fifo_depth = rx_fifo_depth;
	}
}


static void hobot_j6i2c_clk_init(hobot_j6i2c_t *dev)
{
	int32_t i;
	uint32_t acpi_speed;
	const uint32_t supported_speeds[] = {
		I2C_SPEED_HIGH_MODE,
		I2C_SPEED_FAST_PULS_MODE,
		I2C_SPEED_FAST_MODE,
		I2C_SPEED_STANDARD_MODE
	};

	acpi_speed = 0;
	/*
	 * Some DSTDs use a non standard speed, round down to the lowest
	 * standard speed.
	 */
	for (i = 0; i < (int32_t)ARRAY_SIZE(supported_speeds); i++) {	/* PRQA S 1822, 1840, 3395 */
		if (acpi_speed >= supported_speeds[i]) {
			acpi_speed = supported_speeds[i];
			break;
		}
	}

	/*
	 * Find bus speed from the "clock-frequency" device property, ACPI
	 * or by using fast mode if neither is set.
	 */
	if ((acpi_speed != 0u) && (dev->clk_freq != 0u))
		dev->clk_freq = min(dev->clk_freq, acpi_speed);	/* PRQA S ALL */
	else if ((acpi_speed != 0u) || (dev->clk_freq != 0u))
		dev->clk_freq = max(dev->clk_freq, acpi_speed);	/* PRQA S ALL */
	else
		dev->clk_freq = I2C_SPEED_FAST_MODE;
}

static uint32_t hobot_j6i2c_get_clk_rate_khz(const hobot_j6i2c_t *dev)
{
	return (uint32_t)clk_get_rate(dev->i2c_pclk) / I2C_KHZ_DIV;
}

static int32_t hobot_j6i2c_scl_timing_init(hobot_j6i2c_t *dev, uint32_t ht)
{


	hobot_j6i2c_prepare_clk(dev, true);

	if (dev->i2c_pclk != NULL)
		dev->get_clk_rate_khz = hobot_j6i2c_get_clk_rate_khz;

	if ((dev->sda_hold_time == 0u) && (ht != 0u))
		dev->sda_hold_time = (uint32_t)div_u64(((uint64_t)hobot_j6i2c_clk_rate(dev) * ht)
				+ SDA_HOLD_TIME_UP, SDA_HOLD_TIME_DIV);

	dev->hs_hcnt = (uint16_t)hobot_j6i2c_scl_hcnt(hobot_j6i2c_clk_rate(dev),
				TIME_130NS,		/* tHD;STA = tHIGH = 0.13 us */
				0,
				1,  		/* 0: DW default, 1: Ideal */
				0); 		/* No offset */
	dev->hs_lcnt = (uint16_t)hobot_j6i2c_scl_lcnt(hobot_j6i2c_clk_rate(dev),
				TIME_160NS,   	/* tLOW = 0.16 us */
				0,
				0); 		/* No offset */

	dev->fp_hcnt = (uint16_t)hobot_j6i2c_scl_hcnt(hobot_j6i2c_clk_rate(dev),
				TIME_500NS,		/* tHD;STA = tHIGH = 0.5 us */
				0,
				1,  		/* 0: DW default, 1: Ideal */
				0); 		/* No offset */
	dev->fp_lcnt = (uint16_t)hobot_j6i2c_scl_lcnt(hobot_j6i2c_clk_rate(dev),
				TIME_500NS,   	/* tLOW = 0.5 us */
				0,
				0); 		/* No offset */

	return 0;
}


static int32_t hobot_j6i2c_param_init(hobot_j6i2c_t *dev)
{
	int32_t ret;
	uint32_t ht = 0;

	hobot_j6i2c_clk_init(dev);

	/*
	 * Only standard mode at 100kHz, fast mode at 400kHz,
	 * fast mode plus at 1MHz and high speed mode at 3.4MHz are supported.
	 */
	if ((dev->clk_freq != I2C_SPEED_STANDARD_MODE) && (dev->clk_freq != I2C_SPEED_FAST_MODE)
			&& (dev->clk_freq != I2C_SPEED_FAST_PULS_MODE) && (dev->clk_freq != I2C_SPEED_HIGH_MODE)) {
		dev_err(dev, "%d Hz is unsupported, only 100kHz, "
				"400kHz, 1MHz and 3.4MHz are supported\n", dev->clk_freq);
		return -EINVAL;
	}

	hobot_j6i2c_configure_master(dev);

	ret = hobot_j6i2c_scl_timing_init(dev, ht);
	if (ret != 0) {
		dev_err(dev, "i2c scl timing init failed\n");
		return ret;
	}

	hobot_j6i2c_set_fifo_size(dev);

	return 0;
}


static int32_t hobot_j6i2c_early_init(hobot_j6i2c_t *dev)
{
	int32_t  ret;

	ret = hobot_j6i2c_param_init(dev);
	if (ret != 0) {
		dev_err(dev, "%s failed\n", __func__);
		return ret;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
i2c_status_t hobot_j6i2c_send(void *hdl, void *buf, unsigned int len,
		unsigned int stop)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg *msg;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	if ((msg = calloc(1, sizeof(struct i2c_msg))) == NULL) {
		dev_err(dev, "%s: calloc msg fail\n", __func__);
		dev->status = (uint32_t)I2C_STATUS_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	if (len == 0u) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = (uint32_t)I2C_STATUS_DONE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= (uint16_t)I2C_M_TEN;

	msg->addr = (uint16_t)dev->slave_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	msg->buf = buf;
	msg->len = (uint16_t)len;

	ret = hobot_j6i2c_xfer(dev, msg, 1);
	if(ret == 0)
		dev->status = (uint32_t)I2C_STATUS_ERROR;

end:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(msg);
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	return (i2c_status_t)dev->status;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
i2c_status_t hobot_j6i2c_recv(void *hdl, void *buf, unsigned int len,
		unsigned int stop)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg *msg;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	if ((msg = calloc(1, sizeof(struct i2c_msg))) == NULL) {
		dev_err(dev, "%s: calloc msg fail\n", __func__);
		dev->status = (uint32_t)I2C_STATUS_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	if (len == 0u) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = (uint32_t)I2C_STATUS_DONE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= (uint16_t)I2C_M_TEN;

	msg->flags |= (uint16_t)I2C_M_RD;
	msg->addr = (uint16_t)dev->slave_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	msg->buf = buf;
	msg->len = (uint16_t)len;
	ret = hobot_j6i2c_xfer(dev, msg, 1);
	if(ret == 0)
		dev->status = (uint32_t)I2C_STATUS_ERROR;

end:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(msg);
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	return (i2c_status_t)dev->status;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static i2c_status_t hobot_j6i2c_sendrecv(void *hdl, void *txbuf, unsigned int tx_len,
		void *rxbuf, unsigned int rx_len, unsigned int stop)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg msg[2];
	int32_t ret;

	msg->flags = 0;

	if (tx_len == 0u || rx_len == 0u) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = (uint32_t)I2C_STATUS_DONE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= (uint16_t)I2C_M_TEN;

	msg[0].flags = 0;
	msg[0].addr = (uint16_t)dev->slave_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	msg[0].buf = txbuf;
	msg[0].len = (uint16_t)tx_len;

	msg[1].flags = 0;
	msg[1].flags |= (uint16_t)I2C_M_RD;
	msg[1].addr = (uint16_t)dev->slave_addr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	msg[1].buf = rxbuf;
	msg[1].len = (uint16_t)rx_len;
	ret = hobot_j6i2c_xfer(dev, msg, 2);
	if(ret == 0)
		dev->status = (uint32_t)I2C_STATUS_ERROR;
end:
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	return (i2c_status_t)dev->status;
}

static void _i2c_master_mstatus_print(i2c_status_t mstatus, i2c_dev_t *dev, i2c_sendrecv_t *hdr)
{
	if (!(((uint32_t)mstatus & (uint32_t)I2C_STATUS_DONE) != 0u)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv did not terminate for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ERROR) != 0u) {
		_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv unknown error for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ADDR_NACK) != 0u) {
		//_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv address NACK for slave 0x%x", hdr->slave.addr);
		_i2c_slogf(dev, _SLOG_DEBUG1, "Master sendrecv address NACK for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_DATA_NACK) != 0u) {
		//_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv data NACK for slave 0x%x", hdr->slave.addr);
		_i2c_slogf(dev, _SLOG_DEBUG1, "Master sendrecv data NACK for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ARBL) != 0u) {
		_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv ARBL for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_BUSY) != 0u) {
		_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv BUSY for slave 0x%x", hdr->slave.addr);
	}
	if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ABORT) != 0u) {
		_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv ABORT for slave 0x%x", hdr->slave.addr);
	}
}

static unsigned _i2c_master_sendrecv_get_maxbuflen(i2c_sendrecv_t *hdr)
{
	unsigned maxbuflen;
	if (hdr->send_len < hdr->recv_len) {
		maxbuflen = hdr->recv_len;
	}
	else {
		maxbuflen = hdr->send_len;
	}
	return maxbuflen;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int _i2c_master_sendrecv_check(resmgr_context_t *ctp, i2c_dev_t *dev,
								i2c_sendrecv_t	**hdr, io_devctl_t *msg)
{
	unsigned maxbuflen;
	if (msg->i.nbytes < sizeof(**hdr)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Incomplete sendrecv hdr");
		return EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	*hdr = _DEVCTL_DATA(msg->i);

	maxbuflen = _i2c_master_sendrecv_get_maxbuflen(*hdr);
	if (maxbuflen == 0u) {
		memset(&msg->o, 0, sizeof(msg->o));
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		return -1;
	}

	if ((sizeof(**hdr) + (*hdr)->send_len) > msg->i.nbytes) {
		_i2c_slogf(dev, _SLOG_ERROR, "Incomplete send data");
		return EINVAL;
	}

	if ((sizeof(**hdr) + (*hdr)->recv_len) > msg->i.nbytes) {
		_i2c_slogf(dev, _SLOG_ERROR, "Receive buffer too short");
		return EINVAL;
	}

	if ((sizeof(*msg) + sizeof(**hdr) + maxbuflen) > ctp->msg_max_size) {
		if (maxbuflen > dev->buflen) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(dev->buf);
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			dev->buf = malloc(maxbuflen);
			if (dev->buf == NULL) {
				dev->buflen = 0;
				return ENOMEM;
			}
			dev->buflen = maxbuflen;
		}
	}
	return 0;
}

static size_t i2c_master_sendrecv_calsize(io_devctl_t *msg,i2c_sendrecv_t *hdr){
	return sizeof(*msg) + sizeof(*hdr);
}

static int i2c_master_sendrecv_checksize(i2c_dev_t *dev,io_devctl_t *msg,i2c_sendrecv_t *hdr,
		resmgr_context_t *ctp,void **txbuf,void **rxbuf) {
	if ((i2c_master_sendrecv_calsize(msg,hdr) + hdr->send_len) > ctp->msg_max_size) {
		int status;
		status = (int)resmgr_msgread(ctp, dev->buf, (size_t)hdr->send_len, i2c_master_sendrecv_calsize(msg,hdr));
		if (status < 0) {
			return errno;
		}
		if ((unsigned)status < hdr->send_len) {
			return EFAULT;
		}
		*txbuf = dev->buf;
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		*txbuf = (void *)(hdr + 1);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	*rxbuf = ((i2c_master_sendrecv_calsize(msg,hdr) + hdr->recv_len) > ctp->msg_max_size) ? dev->buf : (void *)(hdr + 1);

	SETIOV(&ctp->iov[0], msg, i2c_master_sendrecv_calsize(msg,hdr));
	SETIOV(&ctp->iov[1], *rxbuf, hdr->recv_len);
	return 0;
}

/*
	BEWARE: This function overrides _i2c_master_send in lib/i2c/master/send.c
			and is called from _i2c_devctl in lib/i2c/master/devctl.c
*/
int _i2c_master_send(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int _i2c_master_send(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
	i2c_dev_t		   *dev = (i2c_dev_t *)ocb->hdr.attr;
	i2c_send_t	  *hdr;
	void	*txbuf  = NULL;
	i2c_status_t		mstatus;
#ifdef CONFIG_I2C_BUSLOCK
	struct i2c_client_info client_info;
	int ret;
	client_info.pid = ctp->info.pid;
	client_info.tid = ctp->info.tid;
	//_i2c_slogf(dev, _SLOG_ERROR, "client pid %d tid %d", ctp->info.pid, ctp->info.tid);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ret = hobot_j6i2c_check_buslock((hobot_j6i2c_t *)dev->hdl, &client_info);
	if(ret < 0) {
		return -ret;
	}
#endif

	if (msg->i.nbytes < sizeof(*hdr)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Incomplete sendrecv hdr");
        return EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	hdr = _DEVCTL_DATA(msg->i);

    if (hdr->len == (uint32_t)0) {
        memset(&msg->o, 0, sizeof(msg->o));
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        return _RESMGR_PTR(ctp, msg, sizeof(*msg) + sizeof(*hdr));
    }

    if ((sizeof(*hdr) + hdr->len) > msg->i.nbytes) {
        _i2c_slogf(dev, _SLOG_ERROR, "Incomplete send data");
        return EINVAL;
    }

    if ((sizeof(*msg) + sizeof(*hdr) + hdr->len) > ctp->msg_max_size) {
        int status;
        if (hdr->len > dev->buflen) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
            free(dev->buf);
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
            dev->buf = malloc(hdr->len);
            if (dev->buf == NULL) {
                dev->buflen = 0;
                return ENOMEM;
            }
            dev->buflen = hdr->len;
        }
        status = (int)resmgr_msgread(ctp, dev->buf, (size_t)hdr->len, sizeof(*msg) + sizeof(*hdr));
        if (status < 0) {
            return errno;
        }
        if ((unsigned)status < hdr->len) {
            return EFAULT;
        }
        txbuf = dev->buf;
    } else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        txbuf = (void *)(hdr + 1);
    }

    SETIOV(&ctp->iov[0], msg, sizeof(*msg) + sizeof(*hdr));
    //SETIOV(&ctp->iov[1], rxbuf, hdr->recv_len);

    if (dev->bus_speed != ocb->bus_speed) {
        if (-1 == dev->mfuncs.set_bus_speed(dev->hdl, ocb->bus_speed, NULL)) {
            _i2c_slogf(dev, _SLOG_ERROR, "Bad bus speed: %d: %s", ocb->bus_speed, strerror(errno));
            return EIO;
        }
        dev->bus_speed = ocb->bus_speed;
    }

    if (-1 == dev->mfuncs.set_slave_addr(dev->hdl, hdr->slave.addr, hdr->slave.fmt)) {
        _i2c_slogf(dev, _SLOG_ERROR, "Bad slave address: %x (%s): %s", hdr->slave.addr,
                   (hdr->slave.fmt == (unsigned int)I2C_ADDRFMT_7BIT)? "7-bit": "10-bit", strerror(errno));
        return EIO;
    }

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
    ocb->status = (i2c_status_t)0;
	 if (hdr->len > (uint32_t)0) {
        mstatus = hobot_j6i2c_send(dev->hdl, txbuf, hdr->len, hdr->stop);
        ocb->status = mstatus;
        if (mstatus != I2C_STATUS_DONE) {
			if (!(((uint32_t)mstatus & (uint32_t)I2C_STATUS_DONE) != 0u)) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master send did not terminate for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ERROR) != 0u) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master send unknown error for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ADDR_NACK) != 0u) {
				//_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv address NACK for slave 0x%x", hdr->slave.addr);
				_i2c_slogf(dev, _SLOG_DEBUG1, "Master send address NACK for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_DATA_NACK) != 0u) {
				//_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv data NACK for slave 0x%x", hdr->slave.addr);
				_i2c_slogf(dev, _SLOG_DEBUG1, "Master send data NACK for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ARBL) != 0u) {
				_i2c_slogf(dev, _SLOG_WARNING, "Master send ARBL for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_BUSY) != 0u) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master send BUSY for slave 0x%x", hdr->slave.addr);
			}
			if (((uint32_t)mstatus & (uint32_t)I2C_STATUS_ABORT) != 0u) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master send ABORT for slave 0x%x", hdr->slave.addr);
			}
            /* General error code - more info is available through a devctl */
            return EIO;
        }
        dev->hdr.flags |= (uint32_t)IOFUNC_ATTR_MTIME | (uint32_t)IOFUNC_ATTR_CTIME;
    }

	memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = (int)0;
    msg->o.nbytes = (unsigned)sizeof(*hdr) + (unsigned)1;
    return _RESMGR_NPARTS(1);
}

/*
	BEWARE: This function overrides _i2c_master_sendrecv in lib/i2c/master/send.c
			and is called from _i2c_devctl in lib/i2c/master/devctl.c
*/
int _i2c_master_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int _i2c_master_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
	i2c_dev_t		   *dev = (i2c_dev_t *)ocb->hdr.attr;
	i2c_sendrecv_t	  *hdr;
	void				*txbuf  = NULL, *rxbuf = NULL;
	i2c_status_t		mstatus;
#ifdef CONFIG_I2C_BUSLOCK
	int ret;
	struct i2c_client_info client_info;
	client_info.pid = ctp->info.pid;
	client_info.tid = ctp->info.tid;
	//_i2c_slogf(dev, _SLOG_ERROR, "client pid %d tid %d", ctp->info.pid, ctp->info.tid);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ret = hobot_j6i2c_check_buslock((hobot_j6i2c_t *)dev->hdl, &client_info);
	if( ret < 0 ) {
		return -ret;
	}
#endif
	ret = _i2c_master_sendrecv_check(ctp, dev, &hdr, msg);
	if( ret == EINVAL || ret == ENOMEM) {
		return ret;
	}
	if(ret == -1){
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		return _RESMGR_PTR(ctp, msg, i2c_master_sendrecv_calsize(msg,hdr));
	}
	int ret1 = i2c_master_sendrecv_checksize(dev, msg, hdr, ctp, &txbuf, &rxbuf);
	if(ret1 == errno || ret1 == EFAULT)
		return ret1;

	if (dev->bus_speed != ocb->bus_speed) {
		if (-1 == dev->mfuncs.set_bus_speed(dev->hdl, ocb->bus_speed, NULL)) {
			_i2c_slogf(dev, _SLOG_ERROR, "Bad bus speed: %d: %s", ocb->bus_speed, strerror(errno));
			return EIO;
		}
		dev->bus_speed = ocb->bus_speed;
	}

	if (-1 == dev->mfuncs.set_slave_addr(dev->hdl, hdr->slave.addr, hdr->slave.fmt)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Bad slave address: %x (%s): %s", hdr->slave.addr,
				   (hdr->slave.fmt == (unsigned int)I2C_ADDRFMT_7BIT)? "7-bit": "10-bit", strerror(errno));
		return EIO;
	}
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	ocb->status = (i2c_status_t)0;

	if (hdr->send_len + hdr->recv_len > 0u) {
		mstatus = hobot_j6i2c_sendrecv(dev->hdl, txbuf, hdr->send_len, rxbuf, hdr->recv_len, hdr->stop);
		ocb->status = mstatus;
		if (mstatus != I2C_STATUS_DONE) {
			_i2c_master_mstatus_print(mstatus, dev, hdr);
			/* General error code - more info is available through a devctl */
			return EIO;
		}
		dev->hdr.flags |= (uint32_t)IOFUNC_ATTR_MTIME | (uint32_t)IOFUNC_ATTR_CTIME;
	}

	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = (int)hdr->recv_len;
	msg->o.nbytes = (unsigned)sizeof(*hdr) + hdr->recv_len;
	return _RESMGR_NPARTS(2);

}

static void hobot_j6i2c_init_dev_free(hobot_j6i2c_t  *dev) {
	if (dev->i2c_pclk != NULL)
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		devm_clk_release(&dev->dev, dev->i2c_pclk);
	if (dev->regbase)
		munmap_device_io((uintptr_t)dev->regbase, (uint64_t)dev->regsize);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev);
}

static bool hobot_j6i2c_init_check(hobot_j6i2c_t  *dev){
	if (!(dev->physbase != 0u) || !(dev->irq != 0u)) {
		dev_err(dev, "%s: missing physbase or irq", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return true;
	}

	dev->i2c_pclk = devm_clk_get(&dev->dev, "apb_pclk");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(dev->i2c_pclk)) {
		dev_warn(dev, "%s: can't find i2c pclk", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		dev->i2c_pclk = NULL;
	}

	dev->regsize = I2C_OFFSET_SIZE;
	if((dev->regbase =
			(uintptr_t)mmap_device_io((size_t)dev->regsize, dev->physbase))
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_04
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			== (uintptr_t)MAP_FAILED) {
		dev_err(dev, "%s: fail mmap_device_io %x, %d",
				__func__, dev->physbase, dev->regsize);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return true;
	}
	return false;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_j6i2c_suspend(struct device *device)
{
	uint64_t flags;
	int ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)container_of(device, hobot_j6i2c_t, dev);
	ret = mtx_trylock(&dev->lock);
	if ( ret != thrd_success ) {
		dev_err(dev, "i2c %d is transferring",  dev->bus_num);
		return -EBUSY;
	}
	dev->is_suspend = true;
	(void)mtx_unlock(&dev->lock);
	osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), &flags);
	dev->is_assert = true;
	osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), &flags);
	dev_info(dev, "%s", __func__);
	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_j6i2c_resume(struct device *device)
{
	uint64_t flags;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)container_of(device, hobot_j6i2c_t, dev);
	osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), &flags);
	dev->is_assert = false;
	osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), &flags);
	(void)mtx_lock(&dev->lock);
	dev->is_suspend = false;
	(void)mtx_unlock(&dev->lock);
	dev_info(dev, "%s", __func__);
	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hb_powman_pm_ops hobot_j6i2c_pm_ops = {
   .suspend = hobot_j6i2c_suspend,
   .resume = hobot_j6i2c_resume,
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void * hobot_j6i2c_init(int argc, char *argv[])
{
	hobot_j6i2c_t  *dev = NULL;
	int ret;
	bool avail;
	uint64_t flags;
	uint32_t clock_freq;

	if (-1 == ThreadCtl(_NTO_TCTL_IO_PRIV, NULL)) {
		perror("ThreadCtl");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev = calloc(1, sizeof(hobot_j6i2c_t));
	if ((!(dev != NULL))) {
		perror("fail malloc of dev");
		return NULL;
	}

	memset(dev, 0, sizeof(hobot_j6i2c_t));
	dev->verbose = _SLOG_DEBUG1;
	if (-1 == hobot_j6i2c_parse_options(dev, argc, argv)) {
		(void)fprintf(stderr, "Incorrect arguments. Check the use message.");
		dev_err(dev, "%s: fail i2c_parse_options", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	avail = of_device_is_available(dev->dev.of_node);
	if (avail == false) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto disable;
	}
	ret = of_property_read_u32(dev->dev.of_node, "clock-frequency", &clock_freq);
	if (ret) {
        dev_warn(dev, "fail to get dts clock-frequecey, use default 100KHz");
		clock_freq = 100000u;
    }
	dev->clk_freq = clock_freq;
	dev->curr_freq = dev->clk_freq;

	if(hobot_j6i2c_init_check(dev)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	mtx_init(&dev->lock, mtx_plain);

	ret = hobot_j6i2c_early_init(dev);
	if (ret != 0) {
		dev_err(dev, "i2c early init failed");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	ret = devm_pinctrl_set(dev->dev.of_node->index, "default");
	if (ret < 0) {
		dev_err(dev, "%s: i2c set pinctrl failed", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	hobot_j6i2c_reset(dev);

	ret=hobot_j6i2c_master_probe(dev);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
#ifdef CONFIG_I2C_DEBUG
	ret = hobot_j6i2c_debugfs_init(dev);
	if (ret != 0) {
        dev_err(dev, "i2c debugfs init failed");
    }
#endif
#ifdef CONFIG_I2C_STL
	if (dev->mode == (uint32_t)DW_IC_MASTER) {
        osal_spin_init(&(dev->i2c_stl_spinlock));
        osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), &flags);
        dev->is_assert = true;
        osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), &flags);
        dev->module_id = 0;
		ret = of_property_read_u32(dev->dev.of_node, "module-id", &dev->module_id);
		if (ret == 0)
			hobot_j6i2c_stl_init(dev);
    }
#endif
#ifdef CONFIG_I2C_BUSLOCK
	ret = hobot_j6i2c_create_buslock(dev);
	if (ret != 0) {
		dev_err(dev, "%s: create buslock failed", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
#endif
#ifdef CONFIG_I2C_STL
        osal_spin_lock_irqsave(&(dev->i2c_stl_spinlock), &flags);
        dev->is_assert = false;
        osal_spin_unlock_irqrestore(&(dev->i2c_stl_spinlock), &flags);
#endif

	char name[NAME_MAX_LEN];
	(void)snprintf(name, sizeof(name), "i2c-%d", dev->bus_num);
	powman = hb_powman_register(&dev->dev, name, (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 90, &hobot_j6i2c_pm_ops);
	if (powman == NULL)
		dev_err(dev, "hb_powman_register fail");

	dev_info(dev,"%s done", __func__);
	return dev;
	fail:
		dev_err(dev,"%s faild", __func__);
		hobot_j6i2c_init_dev_free(dev);
		return NULL;
	disable:
		dev_warn(dev,"i2c%d status not okay,exit!!", dev->bus_num);
		hobot_j6i2c_init_dev_free(dev);
		return NULL;
}
