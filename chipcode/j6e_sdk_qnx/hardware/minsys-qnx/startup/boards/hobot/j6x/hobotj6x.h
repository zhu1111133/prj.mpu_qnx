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

#define HOBOT_J6X_NUM_CPUS        (6)

#define HOBOT_J6X_IRQ_OFFSET      (32U)

#define HOBOT_J6X_DEBUG_PORT      ("0x394b0000^2.0.200000000.1")
#define HOBOT_J6X_BOARD_NAME      ("hobotj6x-evm")

#define HOBOT_J6X_SDRAM_ADDR_0    (0x90000000UL)
#define HOBOT_J6X_SDRAM_SIZE_0    (0x70000000UL)

#define HOBOT_J6X_GICD_ADDR       (0x29c00000UL)
#define HOBOT_J6X_GICR_ADDR       (0x29c80000UL)

#define HOBOT_J6X_UART0_BASE      (0x394A0000UL)
#define HOBOT_J6X_UART1_BASE      (0x394B0000UL)
#define HOBOT_J6X_UART2_BASE      (0x394C0000UL)
#define HOBOT_J6X_UART3_BASE      (0x394D0000UL)
#define HOBOT_J6X_UART_SIZE       (0x10000U)

#define HOBOT_J6X_UART0_IRQ       (153 + HOBOT_J6X_IRQ_OFFSET)
#define HOBOT_J6X_UART1_IRQ       (154 + HOBOT_J6X_IRQ_OFFSET)
#define HOBOT_J6X_UART2_IRQ       (155 + HOBOT_J6X_IRQ_OFFSET)
#define HOBOT_J6X_UART3_IRQ       (156 + HOBOT_J6X_IRQ_OFFSET)

#define J6X_WWDT0_BASE            (0x30100000UL)
#define J6X_WWDT1_BASE            (0x30110000UL)
#define J6X_WWDT2_BASE            (0x30120000UL)
#define J6X_WWDT3_BASE            (0x30130000UL)
#define J6X_WWDT4_BASE            (0x308E0000UL)
#define J6X_WWDT5_BASE            (0x308F0000UL)

#define WDT_REG_CR                (0x00)
#define WDT_REG_TORR              (0x04)
#define WDT_REG_CCVR              (0x08)
#define WDT_REG_CRR               (0x0C)
#define WDT_REG_STAT              (0x10)
#define WDT_REG_EOI               (0x14)

#define PERI_IOMUX_BASE_ADDR      (0x39FF5000UL)
#define PERI_IO_PG4_BASE_ADDR     (0x39FF6000UL)
#define VIDEO_IOMUX_BASE_ADDR     (0x36090000UL)
#define EMMC_RST_GPIO_BASE        (0x360b0000UL)

#define SD_POWER_MODE_ADDR        (0x39FF5040UL)

#define EMMC_PERI_RSTO_CTRL       (VIDEO_IOMUX_BASE_ADDR + 0x14)
#define EMMC_PERI_RSTO_FUNC       (VIDEO_IOMUX_BASE_ADDR + 0x64)

#define SD_CLK_FUNC               (PERI_IOMUX_BASE_ADDR + 0x70)
#define SD_CMD_FUNC               (PERI_IOMUX_BASE_ADDR + 0x74)
#define SD_DATA0_FUNC             (PERI_IOMUX_BASE_ADDR + 0x78)
#define SD_DATA1_FUNC             (PERI_IOMUX_BASE_ADDR + 0x7C)
#define SD_DATA2_FUNC             (PERI_IOMUX_BASE_ADDR + 0x80)
#define SD_DATA3_FUNC             (PERI_IOMUX_BASE_ADDR + 0x84)
#define SD_DATA4_FUNC             (PERI_IOMUX_BASE_ADDR + 0x88)
#define SD_DATA5_FUNC             (PERI_IOMUX_BASE_ADDR + 0x8C)
#define SD_DATA6_FUNC             (PERI_IOMUX_BASE_ADDR + 0x90)
#define SD_DATA7_FUNC             (PERI_IOMUX_BASE_ADDR + 0x94)
#define SD_DATA_STRB_FUNC         (PERI_IOMUX_BASE_ADDR + 0x98)

#define SPI0_CSN0_FUNC            (PERI_IOMUX_BASE_ADDR + 0xAC)
#define SPI0_CSN1_FUNC            (PERI_IOMUX_BASE_ADDR + 0xB0)
#define SPI0_MOSI_FUNC            (PERI_IOMUX_BASE_ADDR + 0xB4)
#define SPI0_MISO_FUNC            (PERI_IOMUX_BASE_ADDR + 0xB8)
#define SPI0_SCLK_FUNC            (PERI_IOMUX_BASE_ADDR + 0xBC)
#define SPI1_CSN0_FUNC            (PERI_IOMUX_BASE_ADDR + 0xC0)
#define SPI1_CSN1_FUNC            (PERI_IOMUX_BASE_ADDR + 0xC4)
#define SPI1_MOSI_FUNC            (PERI_IOMUX_BASE_ADDR + 0xC8)
#define SPI1_MISO_FUNC            (PERI_IOMUX_BASE_ADDR + 0xCC)
#define SPI1_SCLK_FUNC            (PERI_IOMUX_BASE_ADDR + 0xD0)

#define SD_CLK_CTRL               (PERI_IO_PG4_BASE_ADDR + 0x20)
#define SD_CMD_CTRL               (PERI_IO_PG4_BASE_ADDR + 0x24)
#define SD_DATA0_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x28)
#define SD_DATA1_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x2C)
#define SD_DATA2_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x30)
#define SD_DATA3_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x34)
#define SD_DATA4_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x38)
#define SD_DATA5_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x3C)
#define SD_DATA6_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x40)
#define SD_DATA7_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x44)
#define SD_DATA_STRB_CTRL         (PERI_IO_PG4_BASE_ADDR + 0x48)
#define SD_DET_N_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x4C)
#define SD_WPROT_CTRL             (PERI_IO_PG4_BASE_ADDR + 0x50)

#define SPI0_CSN0_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x5C)
#define SPI0_CSN1_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x60)
#define SPI0_MOSI_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x64)
#define SPI0_MISO_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x68)
#define SPI0_SCLK_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x6C)
#define SPI1_CSN0_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x70)
#define SPI1_CSN1_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x74)
#define SPI1_MOSI_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x78)
#define SPI1_MISO_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x7C)
#define SPI1_SCLK_CTRL            (PERI_IO_PG4_BASE_ADDR + 0x80)

#endif //__HOBOT_J6X_H_INCLUDED
