/*
 * Copyright (c) 2008, 2022, BlackBerry Limited.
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
#include "hobot_diag.h"
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void error_recover(DEV_8250* dev)
{
    uintptr_t* port = dev->port;
    int busy = 0, wait = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    write_8250(port[REG_MC], read_8250(port[REG_MC]) | 0x10);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    busy = read_8250(port[REG_USR]) & 0x01;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (busy && wait < 10) {
        usleep(1000);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
        dw8250_clear_fifos(dev);
		//coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
        dw8250_reinit_fifos(dev);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        busy = read_8250(port[REG_USR]) & 0x01;
        wait++;
    }
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    write_8250(port[REG_MC], read_8250(port[REG_MC]) & ~(0x10));
}

/*
 * Process data in a line status register
 */
static unsigned
process_lsr(DEV_8250 *dev, const unsigned char lsr)
{
	unsigned key = 0;

	/* Return immediately if no errors. */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if((lsr & (LSR_BI|LSR_OE|LSR_FE|LSR_PE)) == 0) {
		return(0);
	}

	/* Save the error as out-of-band data which can be retrieved via devctl(). */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	dev->tty.oband_data |= (lsr >> 1) & 0x0f;
	atomic_set(&dev->tty.flags, OBAND_DATA);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(lsr & LSR_BI) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		key |= TTI_BREAK;
	} else {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(lsr & LSR_OE) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			key |= TTI_OVERRUN;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if(lsr & LSR_FE) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			key |= TTI_FRAME;
			error_recover(dev);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if(lsr & LSR_PE) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			key |= TTI_PARITY;
		} else {
			/* Empty clause */
		}
	}

	return (key);
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void do_interrupts(struct dev_list* const list)
{
	int		status = 0;
	int		something_happened;
	unsigned char	msr, lsr;
	DEV_8250	*dev;
	unsigned	c;
	do {
		something_happened = 0;
		for(dev = list->device; dev != NULL; dev = dev->next) {
			unsigned	iir;
			uintptr_t*	const port = dev->port;

			status = 0;

			iir = read_8250(port[REG_II]) & 0x0Fu;

#if defined(IRQMISMATCH_CHECK)
			if (iir == 0) {
			    diag_send_event_software(dev->module_id, EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
			}
#endif

			switch(iir) {
			case II_RX:		/* Receive data */
			case II_RX_TO:	/* Receive data on recv timeout */
#if defined(VARIANT_dw)
				if(dev->dma_channel) break;
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(iir == II_RX_TO) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					if(!(read_8250(port[REG_LS]) & (LSR_RXRDY | LSR_BI))) {
						/* Rx timeout but no data in the fifo. Dummy read from the fifo to
						   clear the timeout interrupt */
						read_8250(port[REG_RX]);
					}
				}
				/* fall through */
#endif
			case II_LS:
				/* Some UARTs will generate a LS interrupt when there is an
				 * error anywhere in the RX FIFO, and will clear this interrupt
				 * only when there are no more errors remaining in the FIFO. The
				 * error bits in REG_LS (BI/PR/FE/OE) always represent the error
				 * status for the received character at the top of the Rx FIFO.
				 * Reading the Rx FIFO updates these bits to the appropriate status
				 * of the new character. This means that it is possible to get an
				 * LS interrupt with none of the error status bits set, in order
				 * to clear the LS interrupt we must read out all of the characters
				 * in the FIFO until we find and handle the erronous character.
				 */
				if(dev->dma_channel) break;
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				while((lsr = (unsigned char)read_8250(port[REG_LS])) & LSR_RXRDY) {
					c = read_8250(port[REG_RX]);
					c |= process_lsr(dev, lsr);
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
					status |= tti(&dev->tty, c);
				}
				/*
				* Observed in a rare case, a particular implementation of the 16550
				* HW behaves differently in receiving a BREAK signal. Normally, upon
				* detecting a BREAK, the HW should 1) set the LSR_BI bit, 2) fill the
				* RX FIFO with '\0', and 3) set the LSR_RXRDY bit. Therefore the above
				* loop would cover processing of BREAK signal. In the special case,
				* however, the particular HW does NOT fill RX FIFO with '\0' and thus
				* does not set the LSR_RXRDY bit. Therefore, the above code would not
				* process the BREAK condition.
				* Note: OE/FE/PE errors all need the presence of RX data to be meaningful.
				* Therefore code below only checks for BI error
				*/
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if((lsr & LSR_BI) && !(lsr & LSR_RXRDY)) {
					const unsigned key = process_lsr(dev, lsr);
					if(key != 0U) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
						status |= tti(&dev->tty, key);
					}
				}
				break;

			case II_TX:		/* Transmit buffer empty */
				dev->tty.un.s.tx_tmr = 0;
				/* Send evnet to io-char, tto() will be processed at thread time */
				atomic_set(&dev->tty.flags, EVENT_TTO);
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				status |= 1;
				break;

			case II_MS:		/* Modem change */
				msr = (unsigned char)read_8250(port[REG_MS]);
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(msr & MSR_DDCD) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					status |= tti(&dev->tty, (msr & MSR_DCD) ? TTI_CARRIER : TTI_HANGUP);
				}

				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if((msr & MSR_DCTS) && (dev->tty.c_cflag & OHFLOW)) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					status |= tti(&dev->tty, (msr & MSR_CTS) ? TTI_OHW_CONT : TTI_OHW_STOP);
				}

				/* OBAND notification of Modem status change */
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				dev->tty.oband_data |= _OBAND_SER_MS;
				atomic_set(&dev->tty.flags, OBAND_DATA);
				atomic_set(&dev->tty.flags, EVENT_NOTIFY_OBAND);
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				status |= 1;
				break;

#if defined(VARIANT_dw)
			case II_BUSY:
				/* Dummy read to the USR register to clear the busy interrupt */
				read_8250(port[REG_USR]);
				break;
#endif
			default:
				continue;
			}

			something_happened = 1;
			if(status) {
				/* interrupt_event_handler() does not return an event, so we must issue the pulse manually */
				iochar_send_event(&dev->tty);
			}
		}
	} while(something_happened);
}

int interrupt_event_handler(message_context_t* const msgctp, const int code, const unsigned flags, void* const handle)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct dev_list* const list = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	do_interrupts(handle);
	InterruptUnmask((int)list->device->intr, list->iid);

	return (EOK);
}
