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

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int main(const int argc, char *argv[]) {

	ttyctrl.max_devs = MAX_DEVICES;

#ifdef __X86_64__
	/* X86 still needs I/O privileges for I/O access */
	if(ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1) == -1)
	{
		fprintf(stderr, "devc-ser8250: Unable to obtain I/O privity (%d)", errno);
		return EXIT_FAILURE;
	}
#endif

	ttc(TTC_INIT_PROC, &ttyctrl, 24);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if(options(argc, argv) == 0) {
		fprintf(stderr, "%s: No serial ports found\n", argv[0]);
	//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		exit(0);
    }

	ttc(TTC_INIT_START, &ttyctrl, 0);
	return EXIT_SUCCESS;
}
