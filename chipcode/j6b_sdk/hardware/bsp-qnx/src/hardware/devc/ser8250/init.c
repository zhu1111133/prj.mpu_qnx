/*
 * Copyright (c) 2008, 2023, BlackBerry Limited.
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
#include <sys/mman.h>
#include "8250_stl.h"
#include "pinctrl-client.h"

void
set_port(const uintptr_t port, const unsigned mask, const unsigned data)
{
	unsigned c;

	c = read_8250(port);
	write_8250(port, (unsigned char)((c & ~mask) | (data & mask)));
}

static void
clear_device(const uintptr_t* const port)
{
	write_8250(port[REG_IE], IE_CLR_ALL);	/* Disable all interrupts		*/
	read_8250(port[REG_LS]);				/* Clear Line Status Interrupt	*/
	read_8250(port[REG_RX]);				/* Clear RX Interrupt			*/
	read_8250(port[REG_TX]);				/* Clear TX Interrupt			*/
	read_8250(port[REG_MS]);				/* Clear Modem Interrupt		*/
	write_8250(port[REG_FC], 0x00);			/* Disable and reset FIFOs		*/
}

/*
 * Clean up the device then add it to the interrupt list and enable it.
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int
ser_attach_intr(DEV_8250 *dev)
{
	const uintptr_t* const port = dev->port;
	struct dev_list	**owner;
	struct dev_list *curr;

	/* According to the National bug sheet you must wait for the transmit
	   holding register to be empty. */
	do {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	} while((read_8250(port[REG_LS]) & LSR_TXRDY) == 0);

	/* Clean the device so we get a level change on the intr line to the bus.
	   Enable out2 (gate intr to bus) */
	set_port(port[REG_MC], MCR_OUT2, MCR_OUT2);
	clear_device(port);

	/* Add it to the interrupt list */
	owner = &devices;
	for( ;; ) {
		curr = *owner;
		if(curr == NULL) {
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			curr = malloc(sizeof(*curr));
			if(curr == NULL) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of device interrupt entry failed (%d)", errno);
				return (-1);
			}
			*owner = curr;
			curr->next = NULL;
			curr->device = NULL;
			break;
		}
		if(curr->device->intr == dev->intr) break;
		owner = &curr->next;
	}
	/* Delay interrupts while we're fiddling around with the list */
	InterruptMask((int)dev->intr, -1);
	dev->next = curr->device;
	curr->device = dev;
	InterruptUnmask((int)dev->intr, -1);

	/* If first handler, attach the interrupt. */
	if(curr->device->next == NULL) {

		struct sigevent event;
		/* Associate a pulse which will call the event handler. */
		event.sigev_code = (short)pulse_attach(ttyctrl.dpp, MSG_FLAG_ALLOC_PULSE, 0, &interrupt_event_handler, curr);
		if(event.sigev_code == -1) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				"Unable to attach event pulse: %s", strerror(errno));
			return (-1);
		}

		/* Init the pulse for interrupt event */
		event.sigev_notify = SIGEV_PULSE;
		event.sigev_coid = ttyctrl.coid;

		/* If the interrupt is being handled by an event, then set the event priority
		   to the io-char event priority+1 and make sure it does not exceed max priority */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		event.sigev_priority = (short)min(ttyctrl.event.sigev_priority + 1, sched_get_priority_max(SCHED_RR));
		event.sigev_value.sival_int = 0;

		curr->iid = InterruptAttachEvent((int)dev->intr, &event, _NTO_INTR_FLAGS_TRK_MSK);
		if(curr->iid == -1) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01ss
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				"Unable to attach InterruptEvent: %s", strerror(errno));
			pulse_detach(ttyctrl.dpp, event.sigev_code, 0);
			return (-1);
		}
	}

	/* Enable ALL interrupt sources. */
	if(dev->tty.c_cflag & CREAD) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		write_8250(port[REG_IE], IE_SET_ALL);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		write_8250(port[REG_IE], (IE_SET_ALL & ~IE_RX));
	}

	return (EOK);
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void
ser_detach_intr(DEV_8250 *dev)
{
	struct dev_list		*curr_list, *prev_list;
	DEV_8250			*curr_dev, *prev_dev;
	const uintptr_t* const	port = dev->port;

	/* Disable ALL interrupt sources */
	write_8250(port[REG_IE], IE_CLR_ALL);	/* Disable interrupts */
	set_port(port[REG_MC], MCR_OUT2, 0x00);	/* Disable out2 */

	/*
	 * Remove from list of devices to scan on an interrupt.
	 */

	/* Delay interrupts while we're fiddling around with the list */
	InterruptMask((int)dev->intr, -1);

	/* Find the right interrupt list */
	curr_list = devices;
	prev_list = devices;
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	while(curr_list) {
		if(curr_list->device->intr == dev->intr) {
			/* Now that we found the right interrupt list
			 * find and remove the device from the device list (but don't free it)
			 */
			prev_dev = curr_list->device;
			curr_dev = curr_list->device;
			//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
			while(curr_dev) {
				if(curr_dev == dev) {
					if(curr_dev == curr_list->device) {	/* If first entry in device list */
						curr_list->device = curr_list->device->next;
						if(curr_list->device == NULL) {	/* No more devices in list */
							if(curr_list == devices) {	/* If first list in list of lists :-) */
								devices = devices->next;
							} else {
								prev_list->next = curr_list->next;
							}
							InterruptDetach(curr_list->iid);
							//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
							free(curr_list);  /* Free empty list */
							curr_list = NULL;
						}
					} else {
						prev_dev->next = curr_dev->next;
					}
					curr_dev = NULL;
					curr_list = NULL; /* We found what we were looking for, now bail out of both loops */
				} else {
					if(prev_dev != curr_dev) {
						prev_dev = prev_dev->next;
					}
					curr_dev = curr_dev->next;
				}
			}
		} else {
			if(prev_list != curr_list) {
				prev_list = prev_list->next;
			}
			curr_list = curr_list->next;
		}
	}

	clear_device(dev->port);
	InterruptUnmask((int)dev->intr, -1);

	dev->intr = _NTO_INTR_SPARE;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int
hobot_8250_parse_devicetree(DEV_8250 *dev)
{
    int ret = 0;
    struct device_node *dev_node = NULL;
    struct resource res;
    ret = libfdt_init_once();
    if (ret) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "libfdt_init_once error: %d", ret);
        return -1;
    }

    while ((dev_node = of_find_compatible_node(dev_node, NULL, "snps,dw-apb-uart")) != NULL) {
        ret = of_address_to_resource(dev_node, 0, &res);
        if (ret) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "of_address_to_resource error: %d", ret);
            return -1;
        }


        if (res.start == dev->phy_port) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG1, "find uart-0x%lx dts node", res.start);
            ret = of_property_read_u32(dev_node, "module-id", &dev->module_id);
            if (ret) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "of_property_read_u32 error: %d", ret);
                return -1;
            }
            ret = devm_pinctrl_set(dev_node->index, "default");
            if (ret < 0) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "devm_pinctrl_set error: %d", ret);
                return -1;
            }
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG1, "set uart-0x%lx pinctrl successed", res.start);
			//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
            if (of_find_property(dev_node, "hobot,disable_baud_set", NULL))
                dev->disable_baud_set = true;
            return 0;
        }
    }

    return -1;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void *
stl_init_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	DEV_8250 *dev = (DEV_8250 *)arg;

	sleep(1);

	hobot_8250_stl_init(dev);
//coverity[misra_c_2012_rule_17_4_violation:SUPPRESS], ## violation reason SYSSW_V_17.4_01
	return NULL;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_17_4_violation:SUPPRESS], ## violation reason SYSSW_V_17.4_01
DEV_8250 *
create_device(const TTYINIT* const dip)
{
	DEV_8250	*dev;
	unsigned	i;
	uintptr_t	port;
	int			ret;

	/* Get a device entry and the input/output buffers for it. */
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev = malloc(sizeof(*dev));
	if(dev == NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of device entry failed (%d)", errno);
		return (dev);
	}
	memset(dev, 0, sizeof(*dev));

	/* Get buffers. */
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev->tty.ibuf.head = malloc((size_t)dip->isize);
	if(dev->tty.ibuf.head == NULL) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of input buffer failed (%d)", errno);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev);
		return (NULL);
	}
	dev->tty.ibuf.size = dip->isize;
	dev->tty.ibuf.tail = dev->tty.ibuf.head;
	dev->tty.ibuf.buff = dev->tty.ibuf.head;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev->tty.obuf.head = malloc((size_t)dip->osize);
	if(dev->tty.obuf.head == NULL) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of output buffer failed (%d)", errno);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.ibuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev);
		return (NULL);
	}
	dev->tty.obuf.size = dip->osize;
	dev->tty.obuf.tail = dev->tty.obuf.head;
	dev->tty.obuf.buff = dev->tty.obuf.head;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	dev->tty.cbuf.head = malloc((size_t)dip->csize);
	if(dev->tty.cbuf.head == NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of canonical buffer failed (%d)", errno);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.ibuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.obuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev);
		return (NULL);
	}
	dev->tty.cbuf.size = dip->csize;
	dev->tty.cbuf.tail = dev->tty.cbuf.head;
	dev->tty.cbuf.buff = dev->tty.cbuf.head;

	if(dip->highwater) {
		dev->tty.highwater = dip->highwater;
	} else {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		dev->tty.highwater = dev->tty.ibuf.size - FIFO_SIZE * 2;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(dev->tty.highwater <= 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.ibuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.obuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.cbuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev);
		return (NULL);
	}

	strcpy(dev->tty.name, dip->name);

	dev->tty.baud = dip->baud;
	dev->tty.fifo = dip->fifo;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	dev->phy_port = dip->port;
	port = mmap_device_io(
		(sizeof(dev->port) / sizeof(dev->port[0])) << dip->port_shift, dip->port);
	for(i = 0; i < sizeof(dev->port) / sizeof(dev->port[0]); ++i) {
		dev->port[i] = port;
		port += 1ul << dip->port_shift;
	}
	dev->intr = dip->intr;
	dev->clk =  dip->clk;
	dev->div =  dip->div;

	dev->tty.flags = EDIT_INSERT | LOSES_TX_INTR;
	dev->tty.c_cflag = dip->c_cflag;
	dev->tty.c_iflag = dip->c_iflag;
	dev->tty.c_lflag = dip->c_lflag;
	dev->tty.c_oflag = dip->c_oflag;
	dev->tty.verbose = dip->verbose;

	dev->dma_channel = dip->reserved2;

	/* Initialize termios cc codes to an ANSI terminal. */
	ttc(TTC_INIT_CC, &dev->tty, 0);

	/* Initialize the device's name.
	 * Assume that the basename is set in device name.  This will attach
	 * to the path assigned by the unit number/minor number combination
	 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ttc(TTC_INIT_TTYNAME, &dev->tty, (int)(SET_NAME_NUMBER(dip->unit) | NUMBER_DEV_FROM_USER));

	/* Disable Interrupts on port
	 * Interrupts must be disbled on chip for all ports on a
	 * multiport card before attaching an ISR to any of the ports.
	 * enable_device() must be called for each port before returning
	 * from options() to complete port initialization
	 */
	clear_device(dev->port);

	(void)hobot_8250_parse_devicetree(dev);

	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	ret = pthread_create(NULL, NULL, stl_init_func, (void *)dev);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.ibuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.obuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev->tty.cbuf.head);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(dev);
		return (NULL);
	}

	return (dev);
}

static void free_device(DEV_8250* const dev)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev->tty.ibuf.head);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev->tty.obuf.head);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev->tty.cbuf.head);
	ser_detach_intr(dev);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(dev);
}

int
enable_device(DEV_8250 *dev)
{
	unsigned char		reg;

	/* Setup IRQ handler */
	if(dev->intr != _NTO_INTR_SPARE) {
		/*
		 * If CREAD is set (default) then we must clear it before we call ser_stty(),
		 * else ser_stty() will enable the receive interrupt before we attach our ISR.
		 * ser_attach_intr() will enable all the interrupts after the ISR is attached.
		 */
		if(dev->tty.c_cflag & CREAD) {
			dev->tty.c_cflag &= ~(CREAD);
			ser_stty(dev);
			dev->tty.c_cflag |= CREAD;
		} else {
			ser_stty(dev);
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(dev->dma_channel > 0)
			//coverity[misra_c_2012_rule_17_3_violation:SUPPRESS], ## violation reason SYSSW_V_17.3_01
			serial8250_request_dma(dev);

		if(ser_attach_intr(dev) == -1) {
			free_device(dev);
			return (-1);
		}
	}

#if defined(VARIANT_dw)
	dw8250_init(dev);
#endif


	/* Extract the RX FIFO trigger level */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	dev->rx_fifo = (unsigned char)(dev->tty.fifo & FCR_RX_TRIG_MASK);

	/* Set RX FIFO trigger level */
	dev->fcr = (unsigned char)(dev->rx_fifo << FCR_RX_TRIG_SHIFT);

	/* Extract the TX FIFO size */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	dev->tx_fifo = (unsigned char)((dev->tty.fifo >> DEV_TX_FIFO_SHIFT) & DEV_TX_FIFO_MASK);

	if(dev->tx_fifo) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		dev->fcr |= FCR_FIFO_ENABLE;
	}

	write_8250(dev->port[REG_FC], dev->fcr);

	/* Turn on DTR and RTS */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	set_port(dev->port[REG_MC], MCR_DTR|MCR_RTS, MCR_DTR|MCR_RTS);

	/* Get current MSR stat */
	reg = (unsigned char)read_8250(dev->port[REG_MS]);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(reg & MSR_DDCD) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		tti(&dev->tty, (reg & MSR_DCD) ? TTI_CARRIER : TTI_HANGUP);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if((reg & MSR_DCTS) && (dev->tty.c_cflag & OHFLOW)) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		tti(&dev->tty, (reg & MSR_CTS) ? TTI_OHW_CONT : TTI_OHW_STOP);
	}

	/* Attach the resource manager */
	ttc(TTC_INIT_ATTACH, &dev->tty, 0);
	return (EOK);
}
