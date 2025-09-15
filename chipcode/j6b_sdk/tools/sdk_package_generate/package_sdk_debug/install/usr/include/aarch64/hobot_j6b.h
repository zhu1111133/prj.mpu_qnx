/*
 * $QNXLicenseC:
 * Copyright 2016, 2017 QNX Software Systems.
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


/*
 * Hobot J6e processor with ARMv8
 */

#ifndef __AARCH64_HOBOT_J6E_H_INCLUDED
#define __AARCH64_HOBOT_J6E_H_INCLUDED

#ifndef BIT
#define BIT(nr)		(1UL << (nr))
#endif


#define HBT_SDRAM0_BASE   0x86000000ul
#define HBT_SDRAM0_SIZE   (0x100000000ul - HBT_SDRAM0_BASE)
#define HBT_SDRAM1_BASE   0x200000000ul
#define HBT_SDRAM1_SIZE   0x80000000ul


#endif /* __AARCH64_HOBOT_J6E_H_INCLUDED */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
