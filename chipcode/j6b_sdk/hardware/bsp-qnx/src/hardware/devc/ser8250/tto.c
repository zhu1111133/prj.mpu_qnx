/*
 * Copyright (c) 2008, 2022, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless 1ired by applicable law or agreed to in writing, software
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int
tto(TTYDEV* const dev, const int action, const int arg)
{

	const TTYBUF* const	bup = &dev->obuf;
	DEV_8250		*dev8250 = (DEV_8250 *)dev;
	const uintptr_t* const port = dev8250->port;
	unsigned char	c;
	int				nbytes_tx = 0;

	switch(action) {
	case TTO_STTY:
		ser_stty(dev8250);
		return(0);

	case TTO_CTRL:
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
		if(arg & _SERCTL_BRK_CHG) {
#if defined(VARIANT_dw)
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			dw8250_set_lc_port(dev8250, LCR_BREAK, (unsigned)((arg &_SERCTL_BRK) ? LCR_BREAK : 0));
#else
			set_port(port[REG_LC], LCR_BREAK, (unsigned)((arg &_SERCTL_BRK) ? LCR_BREAK : 0));
#endif
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if(arg & _SERCTL_DTR_CHG) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			set_port(port[REG_MC], MCR_DTR, (unsigned)((arg & _SERCTL_DTR) ? MCR_DTR : 0));
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if(arg & _SERCTL_RTS_CHG) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			set_port(port[REG_MC], MCR_RTS, (unsigned)((arg & _SERCTL_RTS) ? MCR_RTS : 0));
		}

		return(0);

	case TTO_LINESTATUS:
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		return(((read_8250(port[REG_MS]) << 8) | read_8250(port[REG_MC])) & 0xf003);

	case TTO_DATA:
	case TTO_EVENT:
		break;

	default:
		return(0);
	}


	/* With FIFOs enable LSR_TXRDY is set when the last byte is moved from
	 * the TX fifo to the TX shift register (TX FIFO empty). LSR_TXRDY is cleared
	 * when a byte is added to the TX FIFO. Since there is no TX trigger level
	 * for 16550 style UARTs, we only ever write when the FIFO is empty to ensure
	 * we do not overrun the TX fifo.
	 * NOTE: Do not confuse the LSR_TXDRY with the II_TX which is cleared on read
	 *       of the II register and/or when a byte is written to the TX Fifo
	 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(read_8250(port[REG_LS]) & LSR_TXRDY) {
		/* If fifo is disabled, let it through once */
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if(!dev8250->tx_fifo) {
			nbytes_tx = -1;
		} else {
			nbytes_tx = 0;
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		while((bup->cnt > 0) && (nbytes_tx < (int)dev8250->tx_fifo)) {
			/*
			 * If the OSW_PAGED_OVERRIDE flag is set then allow
			 * transmit of character even if output is suspended via
			 * the OSW_PAGED flag. This flag implies that the next
			 * character in the obuf is a software flow control
			 * charater (STOP/START).
			 * Note: tx_inject sets it up so that the contol
			 *       character is at the start (tail) of the buffer.
			 *
			 */
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if((dev8250->tty.flags & (OHW_PAGED|OSW_PAGED)) && !(dev8250->tty.xflags & OSW_PAGED_OVERRIDE)) {
				break;
			}

			/* Get character from obuf and do any output processing */
			dev_lock(&dev8250->tty);
			c = tto_getchar(&dev8250->tty);
			dev_unlock(&dev8250->tty);

			/* Print the character */
			dev8250->tty.un.s.tx_tmr = 3;  /* Timeout */
			write_8250(port[REG_TX], c);
			nbytes_tx++;
			/* Clear the OSW_PAGED_OVERRIDE flag as we only want
			 * one character to be transmitted in this case.
			 */
			if(dev8250->tty.xflags & OSW_PAGED_OVERRIDE) {
				atomic_clr(&dev8250->tty.xflags, OSW_PAGED_OVERRIDE);
				break;
			}
		}
	}

	/* Check the client lists for notify conditions */
	return (tto_checkclients(&dev8250->tty));
}

void
ser_stty(DEV_8250* const dev)
{
	unsigned		lcr = 0;
	const uintptr_t *const port = dev->port;
	unsigned		value;

	/* Set Baud rate */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	value = (dev->tty.baud == 0) ? 0 : (dev->clk / (dev->tty.baud * dev->div));

#if defined(VARIANT_dw)
	dw8250_set_divisor(dev, value);
#else
	dev_lock(&dev->tty);
	set_port(port[REG_LC], LCR_DLAB, LCR_DLAB);
	set_port(port[REG_DL0], 0xff, value & 0xff);
	set_port(port[REG_DL1], 0xff, value >> 8);
	set_port(port[REG_LC], LCR_DLAB, 0);
	dev_unlock(&dev->tty);


#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if((dev->tty.c_cflag & CREAD) && !(read_8250(port[REG_IE]) & 0x1)) {
		/* Enable receiver */
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		write_8250(dev->port[REG_FC], (unsigned char)(dev->fcr | FCR_RX_FIFO_RESET));	/* Clear RX FIFO */
		set_port(port[REG_IE], 0x1, 0x1);								/* Enable receive interrupt */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	} else if(!(dev->tty.c_cflag & CREAD) && (read_8250(port[REG_IE]) & 0x1)) {
		/* Disable receiver */
		set_port(port[REG_IE], 0x1, 0x0);								/* Disable receive interrupt */
	} else {
		/* Empty clause */
	}


	/* Set data bits */
	switch(dev->tty.c_cflag & CSIZE) {
	case CS8:
		++lcr;
		/*FALLTHROUGH*/
	case CS7:
		++lcr;
		/*FALLTHROUGH*/
	case CS6:
		++lcr;
	    break;
	default:
	//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
	    break;
	}

	/* Set stop bits */
	if(dev->tty.c_cflag & CSTOPB) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		lcr |= LCR_STB2;
	}

	/* Set parity bits */
	if(dev->tty.c_cflag & PARENB) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		lcr |= LCR_PEN;
		if(dev->tty.c_cflag & PARODD) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			lcr &= ~(LCR_EPS);				/* Clear even bit if odd parity */
		} else {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			lcr |= LCR_EPS;
		}
		if(dev->tty.c_cflag & PARSTK) {		/* Check if Mark/Space parity enabled */
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			lcr |= LCR_SPS;
		} else {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			lcr &= ~(LCR_SPS);
		}
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		lcr &= ~(LCR_PEN);
	}

#if defined(VARIANT_dw)
	if(dev->lcr == lcr) {
		return;
	}

	if(dev->tty.verbose) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG2, "io-char: %s: Line %d: LCR changing from 0x%x to 0x%x",__func__, __LINE__, dev->lcr, lcr);
	}
	dev->lcr = (unsigned char)lcr;

	dw8250_set_lc_port(dev, 0xFF, lcr);
#else
	set_port(port[REG_LC], 0xFF, lcr);
#endif
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int drain_check(TTYDEV * const dev, uintptr_t * count)
{
	const TTYBUF* const		bup = &dev->obuf;
	const DEV_8250*	const	dev8250 = (DEV_8250 *)dev;
	const uintptr_t* const	port = dev8250->port;

	/* if the device has DRAINED, return 1 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if((bup->cnt == 0) && (read_8250(port[REG_LS]) & LSR_TSRE)) return (1);

	/* if the device has not DRAINED, set a timer based on 50ms counts
	 * wait for the time it takes for one character to be transmitted
	 * out the shift register.  We do this dynamically since the
	 * baud rate can change.
	 */
	if(count != NULL) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		*count = (dev->baud == 0) ? 0 : (uintptr_t)(((IO_CHAR_DEFAULT_BITSIZE * 20) / dev->baud) + 1);
	}

	return (0);
}
