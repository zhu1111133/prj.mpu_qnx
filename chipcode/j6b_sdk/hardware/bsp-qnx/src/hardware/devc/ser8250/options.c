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

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
unsigned
options(const int argc, char *argv[]) {
	int opt, i, enabled_cnt = 0, numports = 0;
	unsigned fifo_tx = DEFAULT_TX_FIFO_SIZE; /* Default TX FIFO size */
	unsigned fifo_rx = DEFAULT_RX_TRIG_LVL;  /* Default RX FIFO trigger level */
	unsigned dma_channel = DEFAULT_NOT_USE_DMA;
	DEV_8250 *device_list[MAX_DEVICES];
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
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        .fifo = (DEFAULT_TX_FIFO_SIZE << DEV_TX_FIFO_SHIFT) | DEFAULT_RX_TRIG_LVL,
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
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
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
			case 't':
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
				fifo_rx = (unsigned)strtoul(optarg, NULL, 0);
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(fifo_rx > FCR_RX_TRIG_MASK) {
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
					//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
					// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"Illegal RX FIFO trigger level. \n");
					// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"Trigger level must be [0 ~ 3]. \n");
					// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"RX FIFO trigger level will be set to default.\n\n");
					fifo_rx = DEFAULT_RX_TRIG_LVL;
				}
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				devinit.fifo &= 0x00000FF0;
				devinit.fifo |= fifo_rx;
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
			case 'T':
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
				fifo_tx = (unsigned)strtoul(optarg, NULL, 0);
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				if(fifo_tx >= DEV_TX_FIFO_MASK) {
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"Illegal TX FIFO size. \n");
				// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"TX FIFO size must be < %d bytes. \n", DEV_TX_FIFO_MASK);
				// coverity[cert_err33_c_violation:SUPPRESS]
					fprintf(stderr,"TX FIFO size will be set to default.\n\n");
					fifo_tx = DEFAULT_TX_FIFO_SIZE;
				}
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				devinit.fifo &= 0x0000000F;
				devinit.fifo |= (fifo_tx << DEV_TX_FIFO_SHIFT);
				break;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
			case 'D':
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			// coverity[cert_err33_c_violation:SUPPRESS]
				dma_channel = (unsigned)strtoul(optarg, NULL, 0);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				devinit.reserved2 = dma_channel + 1;
			default:
				/* the other options has parsed by ttc function */
				break;
			}
		}

		/* Process ports and interrupts. */
		while((optind < argc) && (*argv[optind] != '-')) {
			optarg = argv[optind];
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
			// coverity[cert_err33_c_violation:SUPPRESS]
			devinit.port = strtoul(optarg, &optarg, 16);
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			if(*optarg == '^') {
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			// coverity[cert_err33_c_violation:SUPPRESS]
				devinit.port_shift = (unsigned)strtoul(optarg + 1, &optarg, 0);
			}
			if(*optarg == ',') {
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			// coverity[cert_err33_c_violation:SUPPRESS]
				devinit.intr = (unsigned)strtoul(optarg + 1, NULL, 0);
			}
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			// coverity[cert_err31_c_violation:SUPPRESS]
			//coverity[cert_str31_c_violation:SUPPRESS]
			device_list[numports] = create_device(&devinit);
			devinit.unit++;
			// coverity[cert_err33_c_violation:SUPPRESS]
			//coverity[cert_str31_c_violation:SUPPRESS]
			if(device_list[numports] == NULL) {
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Initialization of /dev/ser%d (port 0x%lx) failed", devinit.unit - 1, devinit.port);
				// coverity[cert_err33_c_violation:SUPPRESS]
				fprintf(stderr, "io-char: Initialization of port 0x%lx failed\n", devinit.port);
			} else {
				// coverity[cert_err31_c_violation:SUPPRESS]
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
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			// coverity[cert_err33_c_violation:SUPPRESS]
			// coverity[cert_err31_c_violation:SUPPRESS]
			device_list[numports] = create_device(&devinit);
			devinit.unit++;
			// coverity[cert_err33_c_violation:SUPPRESS]sssss
			if(device_list[numports] == NULL) {
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_ERROR, "io-char: Initialization of /dev/ser%d (port 0x%lx) failed", devinit.unit - 1, devinit.port);
				fprintf(stderr, "io-char: Initialization of port 0x%lx failed\n", devinit.port);
			} else {
				//coverity[cert_err31_c_violation:SUPPRESS]
				++numports;
			}
		}
#endif
	}
	/* Enable all ports (Attach ISR and pathname entry) */
	for(i = 0; i < numports; i++) {
		if(device_list[i]->tty.verbose) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Port .......................... %s (0x%lx)", device_list[i]->tty.name, device_list[i]->port[0]);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "IRQ ........................... 0x%x", device_list[i]->intr);
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input Clock ................... %d", device_list[i]->clk);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Clock Divisor ................. %d", device_list[i]->div);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "TX FIFO size .................. %d", (device_list[i]->tty.fifo >> DEV_TX_FIFO_SHIFT));
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "RX FIFO trigger level ......... %d", (device_list[i]->tty.fifo & FCR_RX_TRIG_MASK));
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input buffer size ............. %d", device_list[i]->tty.ibuf.size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Input flow control highwater .. %d", device_list[i]->tty.highwater);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Output buffer size ............ %d", device_list[i]->tty.obuf.size);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO, "Canonical buffer size ......... %d\n", device_list[i]->tty.cbuf.size);
		}
		if(enable_device(device_list[i]) != -1) {
			enabled_cnt++;
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return (enabled_cnt);
}
