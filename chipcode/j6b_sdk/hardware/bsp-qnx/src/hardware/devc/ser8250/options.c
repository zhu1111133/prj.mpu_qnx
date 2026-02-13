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
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include "hb_powman.h"

#define HB_PM_UART_PRIORITY (HB_PM_PRIORITY_LOWEST + 10U)

unsigned
options(const int argc, char *argv[]) {
	int opt, i, enabled_cnt = 0, numports = 0;
	unsigned fifo_tx = DEFAULT_TX_FIFO_SIZE; /* Default TX FIFO size */
	unsigned fifo_rx = DEFAULT_RX_TRIG_LVL;  /* Default RX FIFO trigger level */
	unsigned dma_channel = DEFAULT_NOT_USE_DMA;
	DEV_8250 *device_list[MAX_DEVICES];
	struct device *suspend_resume_device;

	static TTYINIT devinit = {
        .port = 0,
        .port_shift = 0,
        .intr = 0,
        .baud = 57600,
        .isize = 2048,
        .osize = 2048,
        .csize = 256,
        .c_cflag = 0,
        .c_iflag = 0,
        .c_lflag = 0,
        .c_oflag = 0,
        .fifo = (DEFAULT_TX_FIFO_SIZE << DEV_TX_FIFO_SHIFT) | DEFAULT_RX_TRIG_LVL,
        .clk = DEFAULT_CLK,
        .div = DEFAULT_DIV,
        .name = "/dev/ser",
        .reserved1 = NULL,
        .reserved2 = 0,
        .verbose = 0,
        .highwater = 0,
        .logging_path = "",
        .lflags = 0,
        .unit = 1
	};

	/* Initialize the devinit to raw mode */
	ttc(TTC_INIT_RAW, &devinit, 0);

	while(optind < argc) {
		/* Process dash options. */
		while((opt = getopt(argc, argv, IO_CHAR_SERIAL_OPTIONS "t:T:D:")) != -1) {
			switch(ttc(TTC_SET_OPTION, &devinit, opt)) {
			case 't':
				fifo_rx = (unsigned)strtoul(optarg, NULL, 0);
				if(fifo_rx > FCR_RX_TRIG_MASK) {
					fprintf(stderr,"Illegal RX FIFO trigger level. \n");
					fprintf(stderr,"Trigger level must be [0 ~ 3]. \n");
					fprintf(stderr,"RX FIFO trigger level will be set to default.\n\n");
					fifo_rx = DEFAULT_RX_TRIG_LVL;
				}
				devinit.fifo &= 0x00000FF0;
				devinit.fifo |= fifo_rx;
				break;
			case 'T':
				fifo_tx = (unsigned)strtoul(optarg, NULL, 0);
				if(fifo_tx >= DEV_TX_FIFO_MASK) {
					fprintf(stderr,"Illegal TX FIFO size. \n");
					fprintf(stderr,"TX FIFO size must be < %d bytes. \n", DEV_TX_FIFO_MASK);
					fprintf(stderr,"TX FIFO size will be set to default.\n\n");
					fifo_tx = DEFAULT_TX_FIFO_SIZE;
				}
				devinit.fifo &= 0x0000000F;
				devinit.fifo |= (fifo_tx << DEV_TX_FIFO_SHIFT);
				break;
			case 'D':
				dma_channel = (unsigned)strtoul(optarg, NULL, 0);
				devinit.reserved2 = dma_channel + 1;
			default:
				/* the other options has parsed by ttc function */
				break;
			}
		}

		/* Process ports and interrupts. */
		while((optind < argc) && (*argv[optind] != '-')) {
			optarg = argv[optind];
			devinit.port = strtoul(optarg, &optarg, 16);
			if(*optarg == '^') {
				devinit.port_shift = (unsigned)strtoul(optarg + 1, &optarg, 0);
			}
			if(*optarg == ',') {
				devinit.intr = (unsigned)strtoul(optarg + 1, NULL, 0);
			}
			device_list[numports] = create_device(&devinit);
			devinit.unit++;
			if(device_list[numports] == NULL) {
				slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Initialization of /dev/ser%d (port 0x%lx) failed", devinit.unit - 1, devinit.port);
				fprintf(stderr, "io-char: Initialization of port 0x%lx failed\n", devinit.port);
			} else {
				++numports;
			}
			++optind;
		}
	}
	if(numports == 0) {
#if defined(__X86_64__)
		void *device = NULL;
		for( ;; ) {
			device = query_default_device(&devinit, device);
			if(device == NULL) break;
			device_list[numports] = create_device(&devinit);
			devinit.unit++;
			if(device_list[numports] == NULL) {
				slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Initialization of /dev/ser%d (port 0x%lx) failed", devinit.unit - 1, devinit.port);
				fprintf(stderr, "io-char: Initialization of port 0x%lx failed\n", devinit.port);
			} else {
				++numports;
			}
		}
#endif
	}
	/* Enable all ports (Attach ISR and pathname entry) */
	for(i = 0; i < numports; i++) {
		if(device_list[i]->tty.verbose) {
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Port .......................... %s (0x%lx)", device_list[i]->tty.name, device_list[i]->port[0]);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "IRQ ........................... 0x%x", device_list[i]->intr);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input Clock ................... %d", device_list[i]->clk);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Clock Divisor ................. %d", device_list[i]->div);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "TX FIFO size .................. %d", (device_list[i]->tty.fifo >> DEV_TX_FIFO_SHIFT));
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "RX FIFO trigger level ......... %d", (device_list[i]->tty.fifo & FCR_RX_TRIG_MASK));
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input buffer size ............. %d", device_list[i]->tty.ibuf.size);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input flow control highwater .. %d", device_list[i]->tty.highwater);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Output buffer size ............ %d", device_list[i]->tty.obuf.size);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Canonical buffer size ......... %d\n", device_list[i]->tty.cbuf.size);
		}
		if(enable_device(device_list[i]) != -1) {
			enabled_cnt++;
		}
		suspend_resume_device = (struct device *)osal_malloc(sizeof(struct device));
		if (suspend_resume_device == NULL) {
			osal_pr_err("%s: malloc suspend resume device failed!",__FUNCTION__);
			return -ENOMEM;
		}

		dev_set_drvdata(suspend_resume_device, device_list[i]);
		hb_powman_register(suspend_resume_device, "uart", HB_PM_UART_PRIORITY, &uart_pm_ops);
	}

	return (enabled_cnt);
}
