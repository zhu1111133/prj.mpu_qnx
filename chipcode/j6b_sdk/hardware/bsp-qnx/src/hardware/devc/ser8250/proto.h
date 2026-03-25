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


#ifndef PROTO_H_
#define PROTO_H_

#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <termios.h>
#include <devctl.h>
#include <sys/dcmd_chr.h>
#include <sys/iomsg.h>
#include <atomic.h>
#include <hw/inout.h>
#include <hw/8250.h>
#include <sys/io-char.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <variant.h>
#include <hw/dma.h>
#include "externs.h"
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
#define dma_addr_t _dma_addr_t
#include "osal.h"
#undef dma_addr_t

#ifndef DEV_8250				/* Can be defined in variant.h to override default */
typedef struct dev_8250 {
	TTYDEV			tty;
	struct dev_8250	*next;
	unsigned		intr;
	unsigned		clk;
	unsigned		div;
	unsigned		baud;			/* Local copy of the baud rate to avoid writing the baud rate every time */
	unsigned char	rx_fifo;		/* RX FIFO trigger level */
	unsigned char	tx_fifo;		/* TX FIFO size */
	unsigned char	fcr;			/* FCR is write-only register, so keep local copy for read-modify-write */
	unsigned char	lcr;			/* Local copy of LCR to avoid writing LCR every time */
	uintptr_t		port[REG_TOTAL];
	uint32_t module_id;
	bool disable_stl;
	osal_spinlock_t dw8250_stl_spinlock;

	serial_dma_t dma;
	unsigned phy_port;
	struct _pulse pulse;
	int chid;
	unsigned use_dma;

} DEV_8250;
#endif

struct dev_list {
	struct dev_list	*next;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	DEV_8250		*device;
	int				iid;
};

#define MAX_DEVICES	16
#define FIFO_SIZE	16

#define DEV_TX_FIFO_SHIFT    (0x4)
#define DEV_TX_FIFO_MASK     (0xFF)
#define DEFAULT_TX_FIFO_SIZE (14)
#define DEFAULT_RX_TRIG_LVL  (2)

#define DEFAULT_NOT_USE_DMA (0)

#define DEFAULT_CLK 1843200
#define DEFAULT_DIV 16

#ifndef IE_SET_ALL
    #define IE_SET_ALL ( IE_RX | IE_TX | IE_LS | IE_MS )
#endif

#ifndef IE_CLR_ALL
    #define IE_CLR_ALL 0x0
#endif

DEV_8250 *create_device(const TTYINIT* const dip);
void ser_stty(DEV_8250* const dev);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void ser_ctrl(DEV_8250 *dev, unsigned flags);

#if defined(__X86_64__)
void *query_default_device(TTYINIT* const dip, const void* const device);
#endif
int enable_device(DEV_8250 *dev);

void set_port(uintptr_t port, unsigned mask, unsigned data);

int interrupt_event_handler(message_context_t * msgctp, int code, unsigned flags, void *handle);

void dw8250_clear_fifos(const DEV_8250* const dev);

void dw8250_reinit_fifos(const DEV_8250* const dev);

int serial8250_request_dma(DEV_8250*  dev);

unsigned options(const int argc, char *argv[]);

#endif /* PROTO_H_ */
