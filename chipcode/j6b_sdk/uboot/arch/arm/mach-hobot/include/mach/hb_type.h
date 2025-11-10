/*
 *    COPYRIGHT NOTICE
 *   Copyright 2020 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef HB_INFO_H
#define HB_INFO_H

/* som type */
#define SOM_TYPE_J5		0x3

/* base board type */
#define BASE_BOARD_J5_FPGA		0x5
#define BASE_BOARD_J5_CVB		0x6
#define BASE_BOARD_J5_DVB		0x7

#define BASE_BOARD_CUSTOMER_BOARD 0x8

#define J5_SOC_ID_1_0  (0x5010000U)
#define J5_SOC_ID_2_0  (0x5020000U)

/* Boot strap Bit0 is reserved */
#define PIN_1STBOOT_SEL(x)		((x) & 0x1)
#define PIN_2NDBOOT_SEL(x)		(((x) >> 1) & 0x7)
/* Reuse strap Bit15 as fastboot mode except usb boot */
#define PIN_FASTBOOT_SEL(x)		(((x) >> 16) & 0x1)
#define DDR_CAPACITY_SEL(x)  (((x) >> 16) & 0xf)
#define SOM_TYPE_SEL(x)  (((x) >> 8) & 0xff)
#define BASE_BOARD_SEL(x)  ((x) & 0xff)
#define PIN_BASE_BOARD_SEL(x)	((((x >> 14) & 0x1) << 0x1) |	\
								 ((x >> 12) & 0x1))
#define PIN_BOARD_SEL(x, y)		((((x) >> 8) & 0x3) << 4)		\
	| ((((y) >> 7) & 0x1) << 3) | ((((y) >> 10) & 0x1) << 2)	\
		| ((((y) >> 11) & 0x1) << 1) | (((y) >> 12) & 0x1)

#endif
