/*
 * $QNXLicenseC:
 * Copyright 2017, QNX Software Systems.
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
 * $
 */

#ifndef __TEE_REGMAP_H_INCLUDED
#define __TEE_REGMAP_H_INCLUDED

#include <stdint.h>
#include "hb_regmap.h"

static inline uint32_t tee_readl(uint32_t reg)
{

	register unsigned long reg0 asm("r0") = HB_SIP_REGMAP_CONTROL;
	register unsigned long reg1 asm("r1") = REGMAP_READ;
	register unsigned long reg2 asm("r2") = reg;
	asm volatile("smc #0\n\t" :"+r" (reg0), "+r" (reg1) ,"+r" (reg2));

	return reg1;
}

static inline void tee_writel(uint32_t reg, uint32_t value)
{
	register unsigned long reg0 asm("r0") = HB_SIP_REGMAP_CONTROL;
	register unsigned long reg1 asm("r1") = REGMAP_WRITE;
	register unsigned long reg2 asm("r2") = reg;
	register unsigned long reg3 asm("r3") = value;
	asm volatile("smc #0\n\t" :"+r" (reg0), "+r" (reg1), "+r" (reg2), "+r" (reg3));
}

static inline void tee_write_bits(uint32_t reg, uint32_t mask, uint32_t value)
{
	register unsigned long reg0 asm("r0") = HB_SIP_REGMAP_CONTROL;
	register unsigned long reg1 asm("r1") = REGMAP_UPDATE;
	register unsigned long reg2 asm("r2") = reg;
	register unsigned long reg3 asm("r3") = value;
	register unsigned long reg4 asm("r4") = mask;
	asm volatile("smc #0\n\t" :"+r" (reg0), "+r" (reg1), "+r" (reg2), "+r" (reg3), "+r" (reg4));
}

/**
 * Please use a register we can read & write all 32bit.
 */
static inline int tee_reg_test(uint32_t reg)
{
	uint32_t value, orig_value;
	uint32_t signal_write_pattern[] = {
		0x0, 0xffffffff, 0x55555555, 0xaaaaaaaa, 0x5a5a5a5a, 0xa5a5a5a5,
		0x12345678, 0x87654321
	};
	int32_t i;

	orig_value = tee_readl(reg);
	/**
	 * Test for basic read & write
	 *
	 */
	for (i = 0;
	     i < sizeof(signal_write_pattern) / sizeof(signal_write_pattern[0]);
	     i++) {
		tee_writel(reg, signal_write_pattern[i]);
		if (tee_readl(reg) != signal_write_pattern[i]) {
			tee_writel(reg, orig_value);
			return -1;
		}
	}
	/**
	 * Test for update
	 *
	 */
	for (i = 0; i < 32; i++) {
		tee_writel(reg, 0x0);
		tee_write_bits(reg, 1 << i, 1 << i);
		if (tee_readl(reg) != 1 << i) {
			tee_writel(reg, orig_value);
			return -2;
		}
	}

	for (i = 0; i < 32; i++) {
		tee_writel(reg, 0xffffffff);
		tee_write_bits(reg, 1 << i, 0);
		if (tee_readl(reg) != ~(1 << i)) {
			tee_writel(reg, orig_value);
			return -3;
		}
	}

	tee_writel(reg, orig_value);

	return 0;
}

#endif //__TEE_REGMAP_H_INCLUDED
