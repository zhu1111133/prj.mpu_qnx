/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2018 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot-j6i2c.h"

#define for_each_set_bit(bit, addr, size) \
	for ((bit) = find_first_bit((addr), (size));		\
	     (bit) < (size);					\
	     (bit) = find_next_bit((addr), (size), (bit) + 1))

static const char *abort_sources[ABRT_NUM] __attribute__((unused));
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const char *abort_sources[ABRT_NUM] = {
	[ABRT_7B_ADDR_NOACK] = "slave address not acknowledged (7bit mode)",
	[ABRT_10ADDR1_NOACK] = "first address byte not acknowledged (10bit mode)",
	[ABRT_10ADDR2_NOACK] = "second address byte not acknowledged (10bit mode)",
	[ABRT_TXDATA_NOACK] = "data not acknowledged",
	[ABRT_GCALL_NOACK] = "no acknowledgement for a general call",
	[ABRT_GCALL_READ] = "read after general call",
	[ABRT_RESERVE_6] = "",
	[ABRT_SBYTE_ACKDET] = "start byte acknowledged",
	[ABRT_RESERVE_8] = "",
	[ABRT_SBYTE_NORSTRT] = "trying to send start byte when restart is disabled",
	[ABRT_10B_RD_NORSTRT] = "trying to read when restart is disabled (10bit mode)",
	[ABRT_MASTER_DIS] = "trying to use disabled adapter",
	[ARB_LOST] = "lost arbitration",
	[ABRT_SLAVE_FLUSH_TXFIFO] = "read command so flush old data in the TX FIFO",
	[ABRT_SLAVE_ARBLOST] = "slave lost the bus while transmitting data to a remote master",
	[ABRT_SLAVE_RD_INTX] = "incorrect slave-transmitter mode configuration",
};

static unsigned long __ffs(unsigned long word)
{
	int num = 0;

#if BITS_PER_LONG == 64
	if ((word & 0xffffffffUL) == 0UL) {
	num += 32;
	word >>= 32;
	}
#endif
	if ((word & 0xffffUL) == 0UL) {
	num += 16;
	word >>= 16;
	}
	if ((word & 0xffUL) == 0U) {
	num += 8;
	word >>= 8;
	}
	if ((word & 0xfUL) == 0UL) {
	num += 4;
	word >>= 4;
	}
	if ((word & 0x3UL) == 0UL) {
	num += 2;
	word >>= 2;
	}
	if ((word & 0x1UL) == 0UL)
	num += 1;
	return (unsigned long)num;
}
/*
 * This is a common helper function for find_next_bit, find_next_zero_bit, and
 * find_next_and_bit. The differences are:
 *  - The "invert" argument, which is XORed with each fetched word before
 *    searching it for one bits.
 *  - The optional "addr2", which is anded with "addr1" if present.
 */
static inline unsigned long _find_next_bit(const unsigned long *addr1,
                const unsigned long *addr2, unsigned long nbits,
                unsigned long start, unsigned long invert)
{
        unsigned long tmp;

        if (start >= nbits)
                return nbits;

        tmp = addr1[start / (unsigned long)BITS_PER_LONG];
        if (addr2 != NULL)
                tmp &= addr2[start / (unsigned long)BITS_PER_LONG];
        tmp ^= invert;

        /* Handle 1st word */
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        tmp &= (unsigned long)BITMAP_FIRST_WORD_MASK((int)start);
        //start = round_down(start, BITS_PER_LONG);

        while (!(tmp != 0u)) {
                start += (unsigned long)BITS_PER_LONG;
                if (start >= nbits)
                        return nbits;

                tmp = addr1[start / (unsigned long)BITS_PER_LONG];
                if (addr2 != NULL)
                        tmp &= addr2[start / (unsigned long)BITS_PER_LONG];
                tmp ^= invert;
        }

        return min(start + __ffs(tmp), nbits);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static unsigned long find_next_bit(const unsigned long *addr, unsigned long size,
                            unsigned long offset)
{
        return _find_next_bit(addr, NULL, size, offset, 0UL);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static unsigned long find_first_bit(const unsigned long *addr, unsigned long size)
{
	unsigned long idx;

	for (idx = 0; idx * (unsigned long)BITS_PER_LONG < size; idx++) {
			if (addr[idx])
					return min(idx * (unsigned long)BITS_PER_LONG + __ffs(addr[idx]), size);
	}

	return size;
}

uint32_t hobot_j6i2c_readl(const hobot_j6i2c_t *dev, uint32_t offset)
{
	return readl(dev->regbase + offset);
}

void hobot_j6i2c_writel(const hobot_j6i2c_t *dev, uint32_t val, uint32_t offset)
{
	writel(val,dev->regbase + offset);
}

uint32_t hobot_j6i2c_scl_hcnt(uint32_t ic_clk, uint32_t tSYMBOL, uint32_t tf, uint32_t cond, uint32_t offset)
{
	/*
	 * DesignWare I2C core doesn't seem to have solid strategy to meet
	 * the tHD;STA timing spec.  Configuring _HCNT based on tHIGH spec
	 * will result in violation of the tHD;STA spec.
	 */
	if (cond > 0u) {
		/*
		 * Conditional expression
		 *
		 *   IC_[FS]S_SCL_HCNT + (1+4+3) >= IC_CLK * tHIGH
		 *
		 * This is based on the DW manuals, and represents an ideal
		 * configuration.  The resulting I2C bus speed will be
		 * faster than any of the others.
		 *
		 * If your hardware is free from tHD;STA issue, try this one.
		 */
		return (((ic_clk * tSYMBOL) + IC_CLK_TOLERANCE) / IC_CLK_MHZ) - SCL_8CNT + offset;
	}

	/*
	 * Conditional expression
	 *
	 * IC_[FS]S_SCL_HCNT + 3 >= IC_CLK * (tHD;STA + tf)
	 *
	 * This is just experimental rule; the tHD;STA period turned
	 * out to be proportinal to (_HCNT + 3).  With this setting,
	 * we could meet both tHIGH and tHD;STA timing specs.
	 *
	 * If unsure, you'd better to take this alternative.
	 *
	 * The reason why we need to take into account "tf" here,
	 * is the same as described in hobot_j6i2c_scl_lcnt().
	 */
	return (((ic_clk * (tSYMBOL + tf)) + IC_CLK_TOLERANCE) / IC_CLK_MHZ) - SCL_3CNT + offset;
}

uint32_t hobot_j6i2c_scl_lcnt(uint32_t ic_clk, uint32_t tLOW, uint32_t tf, uint32_t offset)
{
	/*
	 * Conditional expression
	 *
	 *   IC_[FS]S_SCL_LCNT + 1 >= IC_CLK * (tLOW + tf)
	 *
	 * DW I2C core starts counting the SCL CNTs for the LOW period
	 * of the SCL clock (tLOW) as soon as it pulls the SCL line.
	 * In order to meet the tLOW timing spec, we need to take into
	 * account the fall time of SCL signal (tf).  Default tf value
	 * should be 0.3 us, for safety.
	 */
	return (((ic_clk * (tLOW + tf)) + IC_CLK_TOLERANCE) / IC_CLK_MHZ) - SCL_1CNT + offset;
}

void hobot_j6i2c_enable(const hobot_j6i2c_t *dev, uint32_t enable)
{
	hobot_j6i2c_writel(dev, enable, DW_IC_ENABLE);
}

void hobot_j6i2c_enable_and_wait(const hobot_j6i2c_t *dev, uint32_t enable)
{
	uint32_t timeout = WAIT_TIMES;
	do {
		hobot_j6i2c_enable(dev, enable);
		if ((hobot_j6i2c_readl(dev, DW_IC_ENABLE_STATUS) & DW_IC_ENABLE_STATUS_ENABLE) == enable)
			return;
		/*
		 * Wait 10 times the signaling period of the highest I2C
		 * transfer supported by the driver (for 400KHz this is
		 * 25us) as described in the DesignWare I2C databook.
		 */
		//usleep_range(SLEEP_25US, SLEEP_250US);
		usleep(SLEEP_25US);
		timeout--;
	} while (timeout != 0u);

	dev_warn(dev, "timeout in %sabling adapter\n", (enable != 0u) ? "en" : "dis");
}

uint32_t hobot_j6i2c_clk_rate(const hobot_j6i2c_t *dev)
{
	if (!(dev->get_clk_rate_khz != NULL))
		return 0;
	/*
	 * Clock is not necessary if we got LCNT/HCNT values directly from
	 * the platform code.
	 */
	return dev->get_clk_rate_khz(dev);
}

int hobot_j6i2c_prepare_clk(const hobot_j6i2c_t *dev, bool prepare)
{
    int ret;

    if (prepare) {
        /* Optional interface clock */
        ret = clk_prepare_enable(dev->i2c_pclk);
        //if (ret)
        //    return ret;
        //
        //ret = clk_prepare_enable(dev->clk);
        //if (ret)
        //    clk_disable_unprepare(dev->pclk);

        return ret;
    }

    //clk_disable_unprepare(dev->clk);
    clk_disable_unprepare(dev->i2c_pclk);

    return 0;
}
/*
 * Waiting for bus not busy
 */
int32_t hobot_j6i2c_wait_bus_not_busy(const hobot_j6i2c_t *dev)
{
	uint32_t timeout = TIMEOUT;

	while ((hobot_j6i2c_readl(dev, DW_IC_STATUS) & DW_IC_STATUS_ACTIVITY) != 0u) {
		if (timeout == 0u) {
			dev_warn(dev, "timeout waiting for bus ready\n");
			return -EBUSY;
		}
		timeout--;
		//usleep_range(SLEEP_1000US, SLEEP_1100US);
		usleep(SLEEP_1000US);
	}

	return 0;
}

int32_t hobot_j6i2c_handle_tx_abort(hobot_j6i2c_t *dev)
{
	unsigned long abort_source = dev->abort_source;	/* PRQA S 5209 */
	unsigned long i;
	if (abort_source & DW_IC_TX_ABRT_NOACK) {
		//coverity[ARRAY_VS_SINGLETON:SUPPRESS], ## violation reason ARRAY_VS_SINGLETON_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],  ## violation reason SYSSW_V_18.1_01
		for_each_set_bit(i, &abort_source, ARRAY_SIZE(abort_sources))
			dev_dbg(dev, " %s: %s", __func__, abort_sources[i]);
		if (abort_source & DW_IC_ABRT_NOSLAVE)
			dev->status |= (uint32_t)I2C_STATUS_ADDR_NACK;
		else
			dev->status |= (uint32_t)I2C_STATUS_DATA_NACK;
		return -EIO;
	}

	//coverity[ARRAY_VS_SINGLETON:SUPPRESS], ## violation reason ARRAY_VS_SINGLETON_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],  ## violation reason SYSSW_V_18.1_01
    for_each_set_bit(i, &abort_source, ARRAY_SIZE(abort_sources))
    {
        if ((long)i == ARB_LOST) {
            dev_warn(dev, " %s: %s", __func__, abort_sources[i]);
        } else {
            dev_err(dev, " %s: %s", __func__, abort_sources[i]);
        }
    }

	dev->status |= (uint32_t)I2C_STATUS_ABORT;
	if ((abort_source & DW_IC_TX_ARB_LOST) != 0u)
		return -EAGAIN;

	if ((abort_source & DW_IC_TX_ABRT_GCALL_READ) != 0u)
		return -EINVAL; /* wrong msgs[] data */

	return -EIO;
}

void hobot_j6i2c_disable(const hobot_j6i2c_t *dev)
{
	/* Disable controller */
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_02
	hobot_j6i2c_enable_and_wait(dev, (uint32_t)false);

	/* Disable all interupts */
	hobot_j6i2c_writel(dev, 0, DW_IC_INTR_MASK);
	(void)hobot_j6i2c_readl(dev, DW_IC_CLR_INTR);
}

void hobot_j6i2c_disable_int(const hobot_j6i2c_t *dev)
{
	hobot_j6i2c_writel(dev, 0, DW_IC_INTR_MASK);
}

uint32_t hobot_j6i2c_read_comp_param(const hobot_j6i2c_t *dev)
{
	return hobot_j6i2c_readl(dev, DW_IC_COMP_PARAM_1);
}

int hobot_j6i2c_recover_bus(const hobot_j6i2c_t *dev)
{
	if (!(dev->rinfo.recover_bus != NULL))
		return -EBUSY;

	dev_dbg(dev, "Trying i2c bus recovery\n");
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return dev->rinfo.recover_bus((hobot_j6i2c_t *)dev);
}
