/*
 * $QNXLicenseC:
 * Copyright 2014, 2016 QNX Software Systems.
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

#include <startup.h>
#include <arm/scif.h>

#if 0
static void parse_line(unsigned channel, const char *line, unsigned long *baud,
			unsigned long *clk, unsigned long *div, unsigned *extclk) {
	if(*line != '.' && *line != '\0') {
		dbg_device[channel].base = strtopaddr(line, (char **)&line, 16);
		if(*line == '^') dbg_device[channel].shift = strtoul(line+1, (char **)&line, 0);
	}
	if(*line == '.') ++line;
	if(*line != '.' && *line != '\0') *baud = strtoul(line, (char **)&line, 0);
	if(*line == '.') ++line;
	if(*line != '.' && *line != '\0') *clk = strtoul(line, (char **)&line, 0);
	if(*line == '.') ++line;
	if(*line != '.' && *line != '\0') *div = strtoul(line, (char **)&line, 0);
}
#endif

void init_scif(unsigned channel, const char *init, const char *defaults)
{
	dbg_device[channel].base = 0x394B0000;
}

void put_scif(int c)
{
	unsigned base = dbg_device[0].base;
	//LSR Line Status Register,TEMT Transmitter Empty bit.
	while ( !(in32(base + 0x14) & (1<<6)) );
	//Receive Buffer Register RBR
	out32(base + 0, c);

	/*
	unsigned base = dbg_device[0].base;
	while( !(in16(base + SCIF_SCFSR_OFF) & SCIF_SCSSR_TDFE) );
	out8(base + SCIF_SCFTDR_OFF, c);
	out16(base + SCIF_SCFSR_OFF, 0);
	while( !(in16(base + SCIF_SCFSR_OFF) & SCIF_SCSSR_TEND) );
	*/
}
