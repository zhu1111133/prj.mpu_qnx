/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2014, Linaro Limited
 */

#ifndef PLATFORM_CONFIG_H
#define PLATFORM_CONFIG_H

#include <mm/generic_ram_layout.h>
#include <stdint.h>

/* Make stacks aligned to data cache line length */
#define STACK_ALIGNMENT		64
#define SZ_1G				0x40000000

#if defined(PLATFORM_FLAVOR_j6p)

#define GIC_BASE		0x30B00000
#define UART0_BASE		0x39050000
#define UART1_BASE		0x39060000

#define CONSOLE_UART_BASE	UART0_BASE
#define CONSOLE_UART_SIZE	ULL(0x1000)
#define CONSOLE_UART_CLK_IN_HZ  6250000

#define IPC0_BASE		0x23E40000
#define IPC0_SIZE		ULL(0x1000)
#define IPC1_BASE		0x23E50000
#define IPC1_SIZE		ULL(0x1000)

#define DRAM_BASE		0x1000000000UL
#define DRAM_SIZE		(ULL(0x20) * SZ_1G)

#elif defined(PLATFORM_FLAVOR_j6e)

#define GIC_BASE		0x29C00000
#define UART1_BASE		0x394b0000

#define CONSOLE_UART_BASE	UART1_BASE
#define CONSOLE_UART_SIZE	ULL(0x1000)

#define IPC0_BASE	0x23E40000
#define IPC0_SIZE	(0x1000U)
#define IPC1_BASE	0x23E50000
#define IPC1_SIZE	(0x1000U)
#define MCU_BASE	0x23E00000
#define MCU_SIZE	(0x1000U)

#define DRAM_BASE		0x80000000UL
#define DRAM_SIZE		(ULL(0x20) * SZ_1G)

#define KEY_SRAM_BASE		0x0CDFC000 //no use
#define KEY_SRAM_SIZE		0x2000     //no use

#else
#error "Unknown platform flavor"
#endif

#define GICD_OFFSET		0
#define GICC_OFFSET		0x10000

#ifdef GIC_BASE
#define GICD_BASE		(GIC_BASE + GICD_OFFSET)
#define GICC_BASE		(GIC_BASE + GICC_OFFSET)
#endif

#ifndef UART_BAUDRATE
#define UART_BAUDRATE		921600
#endif
#ifndef CONSOLE_BAUDRATE
#define CONSOLE_BAUDRATE	UART_BAUDRATE
#endif

#define CONSOLE_UART_CLK_IN_HZ	200000000

#endif /*PLATFORM_CONFIG_H*/
