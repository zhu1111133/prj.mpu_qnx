/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#ifndef __HOBOT_J6X_H_INCLUDED
#define __HOBOT_J6X_H_INCLUDED

#include "hobot_startup.h"
#include "hobotj6x_pinmux.h"

#define HOBOT_J6X_NUM_CPUS        (4)

#define HOBOT_J6X_IRQ_OFFSET      (32U)

#define HOBOT_J6X_DEBUG_PORT      ("0x25005000^2.0.200000000.1")
#define HOBOT_J6X_BOARD_NAME      ("Hobot-J6B")

#define HOBOT_J6X_GICD_ADDR       (0x21600000UL)
#define HOBOT_J6X_GICR_ADDR       (0x21640000UL)

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define J6X_WWDT0_BASE            (0x30100000UL)
#define J6X_WWDT1_BASE            (0x30110000UL)
#define J6X_WWDT2_BASE            (0x30120000UL)
#define J6X_WWDT3_BASE            (0x30130000UL)
#define J6X_WWDT4_BASE            (0x308E0000UL)
#define J6X_WWDT5_BASE            (0x308F0000UL)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define J6X_WWDT0_BASE            (0x21090000UL)
#define J6X_WWDT1_BASE            (0x210A0000UL)
#define J6X_WWDT2_BASE            (0x210B0000UL)
#define J6X_WWDT3_BASE            (0x210C0000UL)
#endif

#define WDT_REG_CR                (0x00UL)
#define WDT_REG_TORR              (0x04UL)
#define WDT_REG_CCVR              (0x08UL)
#define WDT_REG_CRR               (0x0CUL)
#define WDT_REG_STAT              (0x10UL)
#define WDT_REG_EOI               (0x14UL)


#endif //__HOBOT_J6X_H_INCLUDED
