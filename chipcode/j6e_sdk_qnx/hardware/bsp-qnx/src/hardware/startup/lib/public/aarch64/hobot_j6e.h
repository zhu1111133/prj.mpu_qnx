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

#define J6E_MACHINE_STRING       "hobot-j6e"

//#define J6E_SDRAM_ADDR_0    0x90000000
//#define J6E_SDRAM_SIZE_0    0x70000000

#define HBT_SDRAM0_BASE   0x89000000ul
#define HBT_SDRAM0_SIZE   (0x100000000ul - HBT_SDRAM0_BASE)
#define HBT_SDRAM1_BASE   0x400000000ul
#define HBT_SDRAM1_SIZE   (MEG(4096ul))       /* 4GB */
#define HBT_SDRAM2_BASE   0x800000000ul
#define HBT_SDRAM2_SIZE	  (MEG(4096ul))       /* 4GB */
#define HBT_SDRAM3_BASE   0xC80000000ul
#define HBT_SDRAM3_SIZE   (MEG(2048ul))		/* 2GB */

#ifdef USE_above4G

#ifdef ENABLE_QNX_SMMU
#define J6E_RESERVED_ADDR   0x400000000
#define J6E_RESERVED_SIZE   0x80000000
#define J6E_CARVEOUT_ADDR   0x800000000
#define J6E_CARVEOUT_SIZE   0x80000000
#define J6E_CMA_ADDR        0xC80000000
#define J6E_CMA_SIZE        0x20000000
#else
#define J6E_RESERVED_ADDR   0xAB400000
#define J6E_RESERVED_SIZE   0x04C00000
#define J6E_CARVEOUT_ADDR   0xB6000000
#define J6E_CARVEOUT_SIZE   0x3A000000
#define J6E_CMA_ADDR        0xF1000000
#define J6E_CMA_SIZE        0X0F000000
#endif
#else

#define J6E_RESERVED_ADDR   0xAB400000
#define J6E_RESERVED_SIZE   0x04C00000

#define J6E_CARVEOUT_ADDR   0xB6000000
#define J6E_CARVEOUT_SIZE   0x14000000

#define J6E_CMA_ADDR        0xCA000000
#define J6E_CMA_SIZE        0X04900000

#endif

#define SDRAM_BASE_ADDR    HBT_SDRAM0_BASE
#define STARTUP_SDRAM_SIZE HBT_SDRAM0_SIZE

#define J6E_GICD_ADDR  0x29c00000
#define J6E_GICR_ADDR  0x29c80000

#endif /* __AARCH64_HOBOT_J6E_H_INCLUDED */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
