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
#define _i2c_slogf(dev, level, fmt, ...) \
	(i2c_slogf((dev)->verbosity, (level), (fmt), ##__VA_ARGS__))

#define I2C_REGS_BUFSIZE	(1024u)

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
	dev->functionality = I2C_FUNC_10BIT_ADDR | (uint32_t)DW_IC_DEFAULT_FUNCTIONALITY;	/* PRQA S 4542, 1841 */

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
	for (i = 0; i < ARRAY_SIZE(supported_speeds); i++) {	/* PRQA S 1822, 1840, 3395 */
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
	return clk_get_rate(dev->i2c_pclk) / I2C_KHZ_DIV;
}

static int32_t hobot_j6i2c_scl_timing_init(hobot_j6i2c_t *dev, uint32_t ht)
{


	hobot_j6i2c_prepare_clk(dev, true);

	if (dev->i2c_pclk)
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

i2c_status_t hobot_j6i2c_send(void *hdl, void *buf, unsigned int len,
		unsigned int stop)
{
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg *msg;
	int32_t ret;

	if ((msg = calloc(1, sizeof(struct i2c_msg))) == NULL) {
		dev_err(dev, "%s: calloc msg fail\n", __func__);
		dev->status = I2C_STATUS_ERROR;
		goto end;
	}

	if (len == 0) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = I2C_STATUS_DONE;
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= I2C_M_TEN;

	msg->addr = dev->slave_addr;
	msg->buf = buf;
	msg->len = len;

	ret = hobot_j6i2c_xfer(dev, msg, 1);
	if(ret == 0)
		dev->status = I2C_STATUS_ERROR;

end:
	free(msg);
	return dev->status;
}

i2c_status_t hobot_j6i2c_recv(void *hdl, void *buf, unsigned int len,
		unsigned int stop)
{
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg *msg;
	int32_t ret;

	if ((msg = calloc(1, sizeof(struct i2c_msg))) == NULL) {
		dev_err(dev, "%s: calloc msg fail\n", __func__);
		dev->status = I2C_STATUS_ERROR;
		goto end;
	}

	if (len == 0) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = I2C_STATUS_DONE;
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= I2C_M_TEN;

	msg->flags |= I2C_M_RD;
	msg->addr = dev->slave_addr;
	msg->buf = buf;
	msg->len = len;
	ret = hobot_j6i2c_xfer(dev, msg, 1);
	if(ret == 0)
		dev->status = I2C_STATUS_ERROR;

end:
	free(msg);
	return dev->status;
}
i2c_status_t hobot_j6i2c_sendrecv(void *hdl, void *txbuf, unsigned int tx_len,
		void *rxbuf, unsigned int rx_len, unsigned int stop)
{
	hobot_j6i2c_t  *dev = hdl;
	struct i2c_msg msg[2];
	int32_t ret;

	if (tx_len == 0 || rx_len == 0) {
		dev_info(dev, "%s: I2C_STATUS_DONE\n", __func__);
		dev->status = I2C_STATUS_DONE;
		goto end;
	}

	if (dev->slave_addr_fmt == I2C_ADDRFMT_10BIT)
		msg->flags |= I2C_M_TEN;

	msg[0].flags = 0;
	msg[0].addr = dev->slave_addr;
	msg[0].buf = txbuf;
	msg[0].len = tx_len;

	msg[1].flags = 0;
	msg[1].flags |= I2C_M_RD;
	msg[1].addr = dev->slave_addr;
	msg[1].buf = rxbuf;
	msg[1].len = rx_len;
	ret = hobot_j6i2c_xfer(dev, msg, 2);
	if(ret == 0)
		dev->status = I2C_STATUS_ERROR;
end:
	return dev->status;
}

/*
	BEWARE: This function overrides _i2c_master_sendrecv in lib/i2c/master/sendrecv.c
			and is called from _i2c_devctl in lib/i2c/master/devctl.c
*/
int _i2c_master_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb);

int _i2c_master_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
	i2c_dev_t		   *dev = (i2c_dev_t *)ocb->hdr.attr;
	i2c_sendrecv_t	  *hdr;
	void				*txbuf, *rxbuf;
	i2c_status_t		mstatus;
	unsigned			maxbuflen;

	if (msg->i.nbytes < sizeof(*hdr)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Incomplete sendrecv hdr");
		return EINVAL;
	}

	hdr = _DEVCTL_DATA(msg->i);

	if (hdr->send_len < hdr->recv_len) {
		maxbuflen = hdr->recv_len;
	}
	else {
		maxbuflen = hdr->send_len;
	}

	if (maxbuflen == 0) {
		memset(&msg->o, 0, sizeof(msg->o));
		return _RESMGR_PTR(ctp, msg, sizeof(*msg) + sizeof(*hdr));
	}

	if ((sizeof(*hdr) + hdr->send_len) > msg->i.nbytes) {
		_i2c_slogf(dev, _SLOG_ERROR, "Incomplete send data");
		return EINVAL;
	}

	if ((sizeof(*hdr) + hdr->recv_len) > msg->i.nbytes) {
		_i2c_slogf(dev, _SLOG_ERROR, "Receive buffer too short");
		return EINVAL;
	}

	if ((sizeof(*msg) + sizeof(*hdr) + maxbuflen) > ctp->msg_max_size) {
		if (maxbuflen > dev->buflen) {
			free(dev->buf);
			dev->buf = malloc(maxbuflen);
			if (dev->buf == NULL) {
				dev->buflen = 0;
				return ENOMEM;
			}
			dev->buflen = maxbuflen;
		}
	}

	if ((sizeof(*msg) + sizeof(*hdr) + hdr->send_len) > ctp->msg_max_size) {
		int status;
		status = (int)resmgr_msgread(ctp, dev->buf, (size_t)hdr->send_len, sizeof(*msg) + sizeof(*hdr));
		if (status < 0) {
			return errno;
		}
		if ((unsigned)status < hdr->send_len) {
			return EFAULT;
		}
		txbuf = dev->buf;
	} else {
		txbuf = (void *)(hdr + 1);
	}

	if ((sizeof(*msg) + sizeof(*hdr) + hdr->recv_len) > ctp->msg_max_size) {
		rxbuf = dev->buf;
	} else {
		rxbuf = (void *)(hdr + 1);
	}

	SETIOV(&ctp->iov[0], msg, sizeof(*msg) + sizeof(*hdr));
	SETIOV(&ctp->iov[1], rxbuf, hdr->recv_len);

	if (dev->bus_speed != ocb->bus_speed) {
		if (-1 == dev->mfuncs.set_bus_speed(dev->hdl, ocb->bus_speed, NULL)) {
			_i2c_slogf(dev, _SLOG_ERROR, "Bad bus speed: %d: %s", ocb->bus_speed, strerror(errno));
			return EIO;
		}
		dev->bus_speed = ocb->bus_speed;
	}

	if (-1 == dev->mfuncs.set_slave_addr(dev->hdl, hdr->slave.addr, hdr->slave.fmt)) {
		_i2c_slogf(dev, _SLOG_ERROR, "Bad slave address: %x (%s): %s", hdr->slave.addr,
				   (hdr->slave.fmt == I2C_ADDRFMT_7BIT)? "7-bit": "10-bit", strerror(errno));
		return EIO;
	}
	ocb->status = 0;

	if (hdr->send_len + hdr->recv_len > 0) {
		mstatus = hobot_j6i2c_sendrecv(dev->hdl, txbuf, hdr->send_len, rxbuf, hdr->recv_len, hdr->stop);
		ocb->status = mstatus;
		if (mstatus != I2C_STATUS_DONE) {
			if (!(mstatus & I2C_STATUS_DONE)) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv did not terminate for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_ERROR) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv timeout for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_ADDR_NACK) {
				_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv address NACK for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_DATA_NACK) {
				_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv data NACK for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_ARBL) {
				_i2c_slogf(dev, _SLOG_WARNING, "Master sendrecv ARBL for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_BUSY) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv BUSY for slave 0x%x", hdr->slave.addr);
			}
			if (mstatus & I2C_STATUS_ABORT) {
				_i2c_slogf(dev, _SLOG_ERROR, "Master sendrecv ABORT for slave 0x%x", hdr->slave.addr);
			}
			/* General error code - more info is available through a devctl */
			return EIO;
		}
		dev->hdr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
	}

	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = (int)hdr->recv_len;
	msg->o.nbytes = (unsigned)sizeof(*hdr) + hdr->recv_len;
	return _RESMGR_NPARTS(2);

}

void * hobot_j6i2c_init(int argc, char *argv[])
{
	hobot_j6i2c_t  *dev = NULL;
	int ret;
	uint64_t flags;
	uint32_t clock_freq;

	if (-1 == ThreadCtl(_NTO_TCTL_IO_PRIV, 0)) {
		perror("ThreadCtl");
		return NULL;
	}

	dev = calloc(1, sizeof(hobot_j6i2c_t));
	if ((!dev)) {
		perror("fail malloc of dev");
		return NULL;
	}

	if (-1 == hobot_j6i2c_parse_options(dev, argc, argv)) {
		fprintf(stderr, "Incorrect arguments. Check the use message.");
		dev_err(dev, "%s: fail j5_i2c_parse_options", __func__);
		goto fail;
	}

	ret = of_property_read_u32(dev->dev.of_node, "clock-frequency", &clock_freq);
	if (ret) {
        dev_warn(dev, "fail to get dts clock-frequecey, use default 100KHz");
		clock_freq = 100000u;
    }
	dev->verbose = i2c_normal_verbose;
	dev->clk_freq = clock_freq;
	dev->curr_freq = dev->clk_freq;


	if (!dev->physbase || !dev->irq) {
		dev_err(dev, "%s: missing physbase or irq", __func__);
		goto fail;
	}

	dev->i2c_pclk = devm_clk_get(&dev->dev, "apb_pclk");
	if (IS_ERR(dev->i2c_pclk)) {
		dev_err(dev, "%s: can't find i2c pclk", __func__);
		goto fail;
	}

	dev->regsize = I2C_OFFSET_SIZE;
	if((dev->regbase =
			(uintptr_t)mmap_device_io(dev->regsize, dev->physbase))
			== (uintptr_t)MAP_FAILED) {
		dev_err(dev, "%s: fail mmap_device_io %x, %d",
				__func__, dev->physbase, sizeof(uintptr32_t));
		goto fail;
	}

	mtx_init(&dev->lock, mtx_plain);

	ret = hobot_j6i2c_early_init(dev);
	if (ret != 0) {
		dev_err(dev, "i2c early init failed\n");
		goto fail;
	}

	ret = devm_pinctrl_set(dev->dev.of_node->index, "default");
	if (ret < 0) {
		dev_err(dev, "%s: i2c set pinctrl failed", __func__);
		goto fail;
	}

	hobot_j6i2c_reset(dev);

	ret=hobot_j6i2c_master_probe(dev);
	if (ret < 0)
		goto fail;
	else
		dev_info(dev,"%s done\n", __func__);
#ifdef CONFIG_I2C_DEBUG
	ret = hobot_j6i2c_debugfs_init(dev);
	if (ret != 0) {
        dev_err(dev, "i2c debugfs init failed\n");
    }
#endif
#ifdef CONFIG_I2C_STL
	if (dev->mode == DW_IC_MASTER) {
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
	return dev;

	fail:
		dev_err(dev,"%s faild\n", __func__);
		if (dev->i2c_pclk)
			devm_clk_release(&dev->dev, dev->i2c_pclk);
		if (dev->regbase)
			munmap_device_io((uintptr_t)dev->regbase, dev->regsize);
		if (dev)
			free(dev);
		return NULL;
}
