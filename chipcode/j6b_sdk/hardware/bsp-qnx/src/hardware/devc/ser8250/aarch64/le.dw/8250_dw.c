/*
 * Copyright (c) 2020, 2022, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 */

#include "proto.h"
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void dw8250_clear_fifos(const DEV_8250* const dev)
{
    const uintptr_t* const port = dev->port;

    write_8250(port[REG_FC], 0x01);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    write_8250(port[REG_FC], 0x01 | 0x02 | 0x04);
    write_8250(port[REG_FC], 0);
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void dw8250_reinit_fifos(const DEV_8250* const dev)
{
    const uintptr_t* const port = dev->port;

    write_8250(port[REG_FC], dev->fcr);
}

/* The write to some of the LCR fields is ignored while the uart is busy. */
static int dw8250_set_lc(const DEV_8250* const dev, unsigned mask, unsigned data)
{
    const uintptr_t* const port = dev->port;
    int retries = 500, busy = 0, wait = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    write_8250(port[REG_MC], read_8250(port[REG_MC]) | 0x10);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    busy = read_8250(port[REG_USR]) & 0x01;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (busy && wait < 10) {
        usleep(1000);
        dw8250_clear_fifos(dev);
        dw8250_reinit_fifos(dev);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        busy = read_8250(port[REG_USR]) & 0x01;
        wait++;
    }

    /* LCR[5] is reserved */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    mask &= ~(1 << 5);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    data &= ~(1 << 5);

    set_port(port[REG_LC], mask, data);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while(--retries && ((read_8250(port[REG_LC]) & mask) != data)) {
        usleep(1000);
        dw8250_clear_fifos(dev);
        dw8250_reinit_fifos(dev);
        set_port(port[REG_LC], mask, data);
    }

    if(retries == 0) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
                "ser8250: Failed to set LC register. Mask=0x%x data=0x%x %s", mask, data, dev->tty.name);
        return (EBUSY);
    } else {
        if(dev->tty.verbose) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG2,
                "ser8250: set LC register. Mask=0x%x data=0x%x %s", mask, data, dev->tty.name);
        }
    }
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    write_8250(port[REG_MC], read_8250(port[REG_MC]) & ~(0x10));

    return (EOK);
}

void dw8250_set_lc_port(const DEV_8250* const dev, const unsigned mask, const unsigned data)
{
    dw8250_set_lc(dev, mask, data);
}

void dw8250_set_divisor(DEV_8250 *dev, const unsigned divisor)
{
    const uintptr_t* const port = dev->port;
    int res = EOK;
    unsigned temp = 0;
    unsigned frac_val = 0;

    if(dev->baud == dev->tty.baud) return;
    /* WA: If device tree has 'disable_baud_set', skip baud rate set*/
    if (dev->disable_baud_set) {
        return;
    }

    if(dev->tty.verbose) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG2, "io-char: %s: Line %d: Changing baud rate from %d to %d",__func__, __LINE__, dev->baud, dev->tty.baud);
    }

    temp = (dev->clk << (DLF_SIZE - 4)) / dev->tty.baud;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    frac_val = temp & ((1 << DLF_SIZE) - 1);

    dev_lock(&dev->tty);
    res = dw8250_set_lc(dev, LCR_DLAB, LCR_DLAB);
    if(res == EOK) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        set_port(port[REG_DL0], 0xff, divisor & 0xff);
        set_port(port[REG_DL1], 0xff, divisor >> 8);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        set_port(port[REG_DLF], 0xff, frac_val);
        res = dw8250_set_lc(dev, LCR_DLAB, 0);
        dev->baud = dev->tty.baud;
    }
    dev_unlock(&dev->tty);

    if(dev->tty.verbose) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG2, "io-char: %s: Line %d: Baud rate: int_val=%d, frac_val=%d",__func__, __LINE__, divisor, frac_val);
    }

    if(res != EOK) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
            "ser8250: Failed to set LC register and divisor while interrupt locked");
    }
}

void dw8250_init(DEV_8250 *dev)
{
    dev->baud = ~0U;
}
