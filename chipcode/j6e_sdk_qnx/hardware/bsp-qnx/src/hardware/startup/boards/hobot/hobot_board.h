/*
* $QNXLicenseC:
* Copyright (c) 2017, QNX Software Systems. All Rights Reserved.
*
* You must obtain a written license from and pay applicable license fees to QNX
* Software Systems before you may reproduce, modify or distribute this software,
* or any work that includes all or part of this software. Free development
* licenses are available for evaluation and non-commercial purposes. For more
* information visit http://licensing.qnx.com or email licensing@qnx.com.
*
* This file may contain contributions from others. Please review this entire
* file for other proprietary rights or license notices, as well as the QNX
* Development Suite License Guide at http://licensing.qnx.com/license-guide/
* for other information.
* $
*/

#ifndef __HOBOT_BOARD_H_INCLUDED
#define __HOBOT_BOARD_H_INCLUDED

#ifndef BIT
#define BIT(x)              (1 << x)
#endif
#define BITS(x,y)           (((2 << (y-x)) - 1) << x)

#define DISABLE             0
#define ENABLE              1

#define GPSR_IO             0 /* GPIO */
#define GPSR_IP             1 /* Peripheral Function, mux with IPSR */
#define GPSR_PF             2 /* Peripheral Function, no mux */

#define GPIO_IN             0
#define GPIO_OUT            1
#define GPIO_INT            2

#define PUEN_DISABLE        0
#define PUEN_ENABLE         0xFFFFFFFF

#define DRV(mask,shift)     (mask << shift)
#define DRV3                0x7
#define DRV2                0x3

#define DRVCAP(val, shift)  (val << shift)
#define DRV3_1_8            0x0
#define DRV3_2_8            0x1
#define DRV3_3_8            0x2
#define DRV3_1_2            0x3
#define DRV3_5_8            0x4
#define DRV3_6_8            0x5
#define DRV3_7_8            0x6
#define DRV3_FULL           0x7

#define DRV2_1_4            0x0
#define DRV2_1_2            0x1
#define DRV2_3_4            0x2
#define DRV2_FULL           0x3

#define POC_1_8V            0x0
#define POC_3_3V            0xFFFFFFFF

#define TDSEL(val, shift)   (val << shift)
#define TDSEL_10PF          0x0
#define TDSEL_20PF          0x2
#define TDSEL_30PF          0x1
#define TDSEL_40PF          0x3

typedef struct {
    uint32_t pwr_base;      /* GPIO Module Base */
    uint16_t pwr_offset;    /* OUTDT Offset */
    uint16_t pwr_vdd;       /* Vdd pin */
    uint16_t pwr_if;        /* Vddqva pin */
    uint32_t pfc_base;      /* PFC Module Base */
    uint16_t pfc_offset;    /* POCCTRL Offset */
    uint16_t pfc_mask;      /* Pin mask */
    uint16_t pfc_shift;     /* Mask shift */
} sd_info_t;

#endif //__HOBOT_BOARD_H_INCLUDED

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: $ $Rev: $")
#endif
