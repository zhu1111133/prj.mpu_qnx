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
static int
ser_attach_intr(DEV_8250 *dev)
{
	const uintptr_t* const port = dev->port;
	struct dev_list	**owner;
	struct dev_list *curr;

	/* According to the National bug sheet you must wait for the transmit
	   holding register to be empty. */
	do {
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
			curr = malloc(sizeof(*curr));
			if(curr == NULL) {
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
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
				"Unable to attach event pulse: %s", strerror(errno));
			return (-1);
		}

		/* Init the pulse for interrupt event */
		event.sigev_notify = SIGEV_PULSE;
		event.sigev_coid = ttyctrl.coid;

		/* If the interrupt is being handled by an event, then set the event priority
		   to the io-char event priority+1 and make sure it does not exceed max priority */
		event.sigev_priority = (short)min(ttyctrl.event.sigev_priority + 1, sched_get_priority_max(SCHED_RR));
		event.sigev_value.sival_int = 0;

		curr->iid = InterruptAttachEvent((int)dev->intr, &event, _NTO_INTR_FLAGS_TRK_MSK);
		if(curr->iid == -1) {
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR,
				"Unable to attach InterruptEvent: %s", strerror(errno));
			pulse_detach(ttyctrl.dpp, event.sigev_code, 0);
			return (-1);
		}
	}

	/* Enable ALL interrupt sources. */
	if(dev->tty.c_cflag & CREAD) {
		write_8250(port[REG_IE], IE_SET_ALL);
	} else {
		write_8250(port[REG_IE], (IE_SET_ALL & ~IE_RX));
	}

	return (EOK);
}

void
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
	while(curr_list) {
		if(curr_list->device->intr == dev->intr) {
			/* Now that we found the right interrupt list
			 * find and remove the device from the device list (but don't free it)
			 */
			prev_dev = curr_list->device;
			curr_dev = curr_list->device;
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

int
hobot_8250_parse_devicetree(DEV_8250 *dev)
{
    int ret = 0;
    struct device_node *dev_node = NULL;
    struct resource res;
    ret = libfdt_init_once();
    if (ret) {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "libfdt_init_once error: %d", ret);
        return -1;
    }

    while ((dev_node = of_find_compatible_node(dev_node, NULL, "snps,dw-apb-uart")) != NULL) {
        ret = of_address_to_resource(dev_node, 0, &res);
        if (ret) {
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "of_address_to_resource error: %d", ret);
            return -1;
        }


        if (res.start == dev->phy_port) {
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG1, "find uart-0x%x dts node", res.start);
            ret = of_property_read_u32(dev_node, "module-id", &dev->module_id);
            if (ret) {
                slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "of_property_read_u32 error: %d", ret);
                return -1;
            }
            ret = devm_pinctrl_set(dev_node->index, "default");
            if (ret < 0) {
                slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "devm_pinctrl_set error: %d", ret);
                return -1;
            }
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_DEBUG1, "set uart-0x%x pinctrl successed", res.start);

            if (of_find_property(dev_node, "hobot,disable_baud_set", NULL))
                dev->disable_baud_set = true;
            return 0;
        }
    }

    return -1;
}

void *
stl_init_func(void *arg)
{
	DEV_8250 *dev = (DEV_8250 *)arg;

	sleep(1);

	hobot_8250_stl_init(dev);
}

DEV_8250 *
create_device(const TTYINIT* const dip)
{
	DEV_8250	*dev;
	unsigned	i;
	uintptr_t	port;

	/* Get a device entry and the input/output buffers for it. */
	dev = malloc(sizeof(*dev));
	if(dev == NULL) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of device entry failed (%d)", errno);
		return (dev);
	}
	memset(dev, 0, sizeof(*dev));

	/* Get buffers. */
	dev->tty.ibuf.head = malloc((size_t)dip->isize);
	if(dev->tty.ibuf.head == NULL) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of input buffer failed (%d)", errno);
		free(dev);
		return (NULL);
	}
	dev->tty.ibuf.size = dip->isize;
	dev->tty.ibuf.tail = dev->tty.ibuf.head;
	dev->tty.ibuf.buff = dev->tty.ibuf.head;

	dev->tty.obuf.head = malloc((size_t)dip->osize);
	if(dev->tty.obuf.head == NULL) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of output buffer failed (%d)", errno);
		free(dev->tty.ibuf.head);
		free(dev);
		return (NULL);
	}
	dev->tty.obuf.size = dip->osize;
	dev->tty.obuf.tail = dev->tty.obuf.head;
	dev->tty.obuf.buff = dev->tty.obuf.head;

	dev->tty.cbuf.head = malloc((size_t)dip->csize);
	if(dev->tty.cbuf.head == NULL) {
		slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Allocation of canonical buffer failed (%d)", errno);
		free(dev->tty.ibuf.head);
		free(dev->tty.obuf.head);
		free(dev);
		return (NULL);
	}
	dev->tty.cbuf.size = dip->csize;
	dev->tty.cbuf.tail = dev->tty.cbuf.head;
	dev->tty.cbuf.buff = dev->tty.cbuf.head;

	if(dip->highwater) {
		dev->tty.highwater = dip->highwater;
	} else {
		dev->tty.highwater = dev->tty.ibuf.size - FIFO_SIZE * 2;
	}

	if(dev->tty.highwater <= 0) {
		free(dev->tty.ibuf.head);
		free(dev->tty.obuf.head);
		free(dev->tty.cbuf.head);
		free(dev);
		return (NULL);
	}

	strcpy(dev->tty.name, dip->name);

	dev->tty.baud = dip->baud;
	dev->tty.fifo = dip->fifo;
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
	ttc(TTC_INIT_TTYNAME, &dev->tty, (int)(SET_NAME_NUMBER(dip->unit) | NUMBER_DEV_FROM_USER));

	/* Disable Interrupts on port
	 * Interrupts must be disbled on chip for all ports on a
	 * multiport card before attaching an ISR to any of the ports.
	 * enable_device() must be called for each port before returning
	 * from options() to complete port initialization
	 */
	clear_device(dev->port);

	(void)hobot_8250_parse_devicetree(dev);

	pthread_create(NULL, NULL, stl_init_func, (void *)dev);

	return (dev);
}

static void free_device(DEV_8250* const dev)
{
	free(dev->tty.ibuf.head);
	free(dev->tty.obuf.head);
	free(dev->tty.cbuf.head);
	ser_detach_intr(dev);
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

		if(dev->dma_channel > 0)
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
	dev->rx_fifo = (unsigned char)(dev->tty.fifo & FCR_RX_TRIG_MASK);

	/* Set RX FIFO trigger level */
	dev->fcr = (unsigned char)(dev->rx_fifo << FCR_RX_TRIG_SHIFT);

	/* Extract the TX FIFO size */
	dev->tx_fifo = (unsigned char)((dev->tty.fifo >> DEV_TX_FIFO_SHIFT) & DEV_TX_FIFO_MASK);

	if(dev->tx_fifo) {
		dev->fcr |= FCR_FIFO_ENABLE;
	}

	write_8250(dev->port[REG_FC], dev->fcr);

	/* Turn on DTR and RTS */
	set_port(dev->port[REG_MC], MCR_DTR|MCR_RTS, MCR_DTR|MCR_RTS);

	/* Get current MSR stat */
	reg = (unsigned char)read_8250(dev->port[REG_MS]);

	if(reg & MSR_DDCD) {
		tti(&dev->tty, (reg & MSR_DCD) ? TTI_CARRIER : TTI_HANGUP);
	}

	if((reg & MSR_DCTS) && (dev->tty.c_cflag & OHFLOW)) {
		tti(&dev->tty, (reg & MSR_CTS) ? TTI_OHW_CONT : TTI_OHW_STOP);
	}

	/* Attach the resource manager */
	ttc(TTC_INIT_ATTACH, &dev->tty, 0);
	return (EOK);
}
