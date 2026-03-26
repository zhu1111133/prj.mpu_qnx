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


#ifndef VARIANT_H_
#define VARIANT_H_

#include <inttypes.h>
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
#define dma_addr_t _dma_addr_t
#include "osal.h"
#undef dma_addr_t
#undef BIT
#include <hw/dma.h>
#undef REG_TOTAL
#define REG_TOTAL                   64

#define REG_USR                     0x1f
#define II_BUSY                     0x7

#define REG_DLF                     (0xC0 >> 2)
#define DLF_SIZE                    (6)
typedef struct {
    dma_functions_t     dma_funcs;
    dma_attach_flags    dma_flags;
    void                *rx_ch_handle;
    void                *tx_ch_handle;
    uint32_t            rx_channel;
    uint32_t            tx_channel;
    dma_addr_t *src_addr;
    dma_addr_t *dst_addr;
} serial_dma_t;

/* Override the DEV_8250 struct to support backing up the divisor */
typedef struct dev_8250 {
	TTYDEV			tty;
	struct dev_8250	*next;
	unsigned		intr;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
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
	unsigned dma_channel;
	bool disable_baud_set;

} DEV_8250_DW;

#define DEV_8250                    DEV_8250_DW

#define	write_8250(__port,__val)    (out32((__port), (__val)))
#define	read_8250(__port)           (in32((__port)))

void dw8250_init(DEV_8250 *dev);
void dw8250_set_divisor(DEV_8250 *dev, unsigned divisor);
void dw8250_set_lc_port(const DEV_8250* const dev, const unsigned mask, const unsigned data);

#endif /* VARIANT_H_ */
