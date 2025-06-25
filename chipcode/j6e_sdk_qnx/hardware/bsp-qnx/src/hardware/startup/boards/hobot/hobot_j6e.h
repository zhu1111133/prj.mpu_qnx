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
 * Hobot J6E processor with ARMv8
 */

#ifndef __AARCH64_HOBOT_J6E_H_INCLUDED
#define __AARCH64_HOBOT_J6E_H_INCLUDED

#ifndef BIT
#define BIT(nr)		(1UL << (nr))
#endif

#define J6E_MACHINE_STRING       "hobot-j6e"

/*
#define SDRAM_BASE_ADDR        HBT_DDR0_BASE
#ifndef STARTUP_SDRAM_SIZE
#define STARTUP_SDRAM_SIZE    HBT_DDR0_SIZE
#endif
*/

#define SRAM_START_ADDR 0x23210000U
#define SRAM_SIZE 0x00010000U

#define VDSP_TCM_ADDR 0x08000000U
#define VDSP_TCM_SIZE 0x00090000U


#if 0
#define CARVEOUT_START_ADDR 0xB0000000
#define CARVEOUT_SIZE 0x20000000

#define RESERVED_CMA_START_ADDR 0xD0000000
#define RESERVED_CMA_SIZE 0x20000000

#define DMA_START_ADDR 0xF0000000
#define DMA_SIZE 0x10000000

#define PCI_EP_BAR_START_ADDR 0x94500000
#define PCI_EP_BAR_SIZE 0x300000
#define PCI_DMA_BUF_START_ADDR 0x94800000
#define PCI_DMA_BUF_SIZE 0x400000
#endif

/*
 * GPIO
 */
#define GPIO_GROUP0_BASE 0x394F0000
#define GPIO_GROUP0_SIZE 0x10000

#define GPIO_GROUP1_BASE 0x3950000
#define GPIO_GROUP1_SIZE 0x10000

#define GPIO_INTMASK_OFFSET		0x34
#define GPIO_SETMASK_OFFSET		0x124
#define GPIO_UNMASK_OFFSET		0x128
#define GPIO_SRCPND_OFFSET		0x12C

#define J6E_GPIO_SIZE            0x78

 // GPIO Registers, offset from GPIO_BASE


/*
 * Pin Function Control
 */
#define J6E_PINCTRL_SIZE			0x1000
#define J6E_PADC_BASE			0xA6003000
#define J6E_PADC_SIZE           		0x200

#define GPIO_PER_GROUP			15
#define GPIO_CFG_REG_GAP		0x10

#define J6E_GPIO_MIN				0
#define J6E_GPIO_MAX				118
#define J6E_GPIO_END				119

#define PINMUX_MODE(val)		((val) & 0x3)

 /* PFC registers */


/*
 * Clock Pulse Generator
 */

 /* CPG registers */


/*
 * Advanced Power Management Unit registers
 */

/*
 * Reset registers
 */

#define J6E_CORE0_RESET_BASE    0x42020080
#define J6E_CORE1_RESET_BASE    0x42020088

#if 0
/*
 * System Controller
 */
#define J6E_SYSCTRL_BASE				0x42020000
#define J6E_SYSCTRL_SIZE    	        0x1000

#define J6E_OSC_CLK					24000000
#define J6E_PLL_PERF_CLK				1500000000

#define J6E_ARMPLL1_FREQ_CTRL		(J6E_SYSCTRL_BASE + 0x000)
#define J6E_ARMPLL1_PD_CTRL			(J6E_SYSCTRL_BASE + 0x004)
#define J6E_ARMPLL1_STATUS			(J6E_SYSCTRL_BASE + 0x008)

#define J6E_ARMPLL2_FREQ_CTRL		(J6E_SYSCTRL_BASE + 0x010)
#define J6E_ARMPLL2_PD_CTRL			(J6E_SYSCTRL_BASE + 0x014)
#define J6E_ARMPLL2_STATUS			(J6E_SYSCTRL_BASE + 0x018)

#define J6E_CNNPLL_FREQ_CTRL			(J6E_SYSCTRL_BASE + 0x020)
#define J6E_CNNPLL_PD_CTRL			(J6E_SYSCTRL_BASE + 0x024)
#define J6E_CNNPLL_STATUS			(J6E_SYSCTRL_BASE + 0x028)

#define J6E_DDRPLL_FREQ_CTRL			(J6E_SYSCTRL_BASE + 0x030)
#define J6E_DDRPLL_PD_CTRL			(J6E_SYSCTRL_BASE + 0x034)
#define J6E_DDRPLL_STATUS			(J6E_SYSCTRL_BASE + 0x038)

#define J6E_VIOPLL_FREQ_CTRL			(J6E_SYSCTRL_BASE + 0x040)
#define J6E_VIOPLL_PD_CTRL			(J6E_SYSCTRL_BASE + 0x044)
#define J6E_VIOPLL_STATUS			(J6E_SYSCTRL_BASE + 0x048)

#define J6E_PERIPLL_FREQ_CTRL		(J6E_SYSCTRL_BASE + 0x050)
#define J6E_PERIPLL_PD_CTRL			(J6E_SYSCTRL_BASE + 0x054)
#define J6E_PERIPLL_STATUS			(J6E_SYSCTRL_BASE + 0x058)

#define J6E_CNNSYS_CLKEN_SET			(J6E_SYSCTRL_BASE + 0x124)
#define J6E_CNNSYS_CLKEN_CLR			(J6E_SYSCTRL_BASE + 0x128)

#define J6E_DDRSYS_CLKEN_SET			(J6E_SYSCTRL_BASE + 0x134)
#define J6E_DDRSYS_CLKEN_CLR			(J6E_SYSCTRL_BASE + 0x138)

#define J6E_VIOSYS_CLKEN_SET			(J6E_SYSCTRL_BASE + 0x144)
#define J6E_VIOSYS_CLKEN_CLR			(J6E_SYSCTRL_BASE + 0x148)

#define J6E_PERISYS_CLKEN_SET		(J6E_SYSCTRL_BASE + 0x154)
#define J6E_PERISYS_CLKEN_CLR		(J6E_SYSCTRL_BASE + 0x158)

#define J6E_CNNSYS_CLK_DIV_SEL		(J6E_SYSCTRL_BASE + 0x220)
#define J6E_CNNSYS_CLKOFF_STA		(J6E_SYSCTRL_BASE + 0x228)

#define J6E_DDRSYS_CLK_DIV_SEL		(J6E_SYSCTRL_BASE + 0x230)
#define J6E_DDRSYS_CLKOFF_STA		(J6E_SYSCTRL_BASE + 0x238)

#define J6E_VIOSYS_CLK_DIV_SEL1		(J6E_SYSCTRL_BASE + 0x240)
#define J6E_VIOSYS_CLK_DIV_SEL2		(J6E_SYSCTRL_BASE + 0x244)
#define J6E_VIOSYS_CLKOFF_STA		(J6E_SYSCTRL_BASE + 0x244)

#define J6E_PERISYS_CLK_DIV_SEL		(J6E_SYSCTRL_BASE + 0x250)
#define J6E_PERISYS_CLKOFF_STA		(J6E_SYSCTRL_BASE + 0x258)

#define J6E_PLLCLK_SEL				(J6E_SYSCTRL_BASE + 0x300)

#define J6E_VIOSYS_CLK_CTRL			(J6E_SYSCTRL_BASE + 0x310)
#define J6E_SD0_CCLK_CTRL			(J6E_SYSCTRL_BASE + 0x320)
#define J6E_SD1_CCLK_CTRL			(J6E_SYSCTRL_BASE + 0x330)
#define J6E_ETH0_CLK_CTRL			(J6E_SYSCTRL_BASE + 0x340)
#define J6E_I2S0_CLK_CTRL			(J6E_SYSCTRL_BASE + 0x350)
#define J6E_I2S1_CLK_CTRL			(J6E_SYSCTRL_BASE + 0x360)

#define J6E_SYSC_CNNSYS_SW_RSTEN		(J6E_SYSCTRL_BASE + 0x420)
#define J6E_SYSC_DDRSYS_SW_RSTEN		(J6E_SYSCTRL_BASE + 0x430)
#define J6E_SYSC_VIOSYS_SW_RSTEN		(J6E_SYSCTRL_BASE + 0x440)
#define J6E_SYSC_PERISYS_SW_RSTEN	(J6E_SYSCTRL_BASE + 0x450)
#endif

/*
 *	SMMU
*/

/*
 * CLK TOP
*/
#define J6E_CLK_TOP_BASE 0x29000000
#define J6E_CLK_TOP_SIZE 0x10000

/*
 *	SPINLOCK
 */
#define J6E_SPINLOCK_BASE	0x22210000
#define J6E_SPINLOCK_SIZE	0x1000

/*
 * CAMSYS
 */
#define J6E_CAMSYS_BASE          0x47010000
#define J6E_IPE0_BASE            0x470b0000
#define J6E_IPE1_BASE            0x47100000
#define J6E_CAMSYS_SIZE          0x1000


/*
 * CIM
 */
#define J6E_CIM0_BASE            0x37430000
#define J6E_CIM1_BASE            0x37630000
#define J6E_CIM4_BASE            0x37C30000
#define J6E_CIM_SIZE			 0x10000

/*
 * ISP
 */
#define J6E_ISP0_BASE            0x470C0000
#define J6E_ISP0_SIZE            0x00020000

/*
 * MIPI
 */
#define J6E_MIPIHOST0_BASE0      0x37420000
#define J6E_MIPIHOST0_BASE1      0x37200000
#define J6E_MIPIHOST1_BASE0      0x37620000
#define J6E_MIPIHOST1_BASE1      0x37240000
#define J6E_MIPIHOST4_BASE0      0x37c20000
#define J6E_MIPIHOST4_BASE1      0x37280000
#define J6E_MIPIHOST_SIZE0       0x10000
#define J6E_MIPIHOST_SIZE1       0x40000
#define J6E_MIPIDEV0_BASE       0x47150000
#define J6E_MIPIDEV1_BASE       0x47160000
#define J6E_MIPIDEV_SIZE        0x10000
#define J6E_MIPIDPHY_BASE       0x372c0000
#define J6E_MIPIDPHY_SIZE       0x10000

/*
 * PYM
 */
#define J6E_PYM0_BASE           0x470E0000
#define J6E_PYM1_BASE           0x47130000
#define J6E_PYM2_BASE           0x47190000
#define J6E_PYM_SIZE            0x10000

/*
 * STITCHING
 */
#define J6E_STITCHING_BASE      0x471B0000
#define J6E_STITCHING_SIZE      0x10000

/*
 * GDC
 */
#define J6E_GDC_BASE      	0x471A0000
#define J6E_GDC_SIZE      	0x10000

/*
 * LKOF
 */
#define J6E_LKOF0_BASE           0x4A020000
#define J6E_LKOF_SIZE            0x10000

/*
 * BPU
 */
#define J6E_BPU0_BASE           0x46020000
#define J6E_BPU1_BASE           0x46820000
#define J6E_BPU_SIZE            0x10000

/*
 * LiteMMU
 */
#define J6E_LITEMMU_CIM_BASE         0x47010068
#define J6E_LITEMMU_CIM_SIZE         0x40
#define J6E_LITEMMU_PYRAMID2_BASE    0x470100A8
#define J6E_LITEMMU_PYRAMID2_SIZE    0x40
#define J6E_LITEMMU_GDC_BASE         0x470100E8
#define J6E_LITEMMU_GDC_SIZE         0x40
#define J6E_LITEMMU_STITCH_BASE      0x47010128
#define J6E_LITEMMU_STITCH_SIZE      0x40
#define J6E_LITEMMU_ISP0_BASE        0x470b0048
#define J6E_LITEMMU_ISP0_SIZE        0x40
#define J6E_LITEMMU_ISP1_BASE        0x47100048
#define J6E_LITEMMU_ISP1_SIZE        0x40
#define J6E_LITEMMU_PYRAMID0_BASE    0x470b0088
#define J6E_LITEMMU_PYRAMID0_SIZE    0x40
#define J6E_LITEMMU_PYRAMID1_BASE    0x47100088
#define J6E_LITEMMU_PYRAMID1_SIZE    0x40
#define J6E_LITEMMU_IDU0_BASE        0x47010168
#define J6E_LITEMMU_IDU0_SIZE        0x40
#define J6E_LITEMMU_IDU1_BASE        0x470101A8
#define J6E_LITEMMU_IDU1_SIZE        0x40
#define J6E_LITEMMU_OPTICALFLOW_BASE 0x4A010014
#define J6E_LITEMMU_OPTICALFLOW_SIZE 0x10
#define J6E_LITEMMU_VPU_BASE         0x49010014
#define J6E_LITEMMU_VPU_SIZE         0x10
#define J6E_LITEMMU_JPU_BASE         0x49010024
#define J6E_LITEMMU_JPU_SIZE         0x10
#define J6E_LITEMMU_BPU0_BASE        0x46010028
#define J6E_LITEMMU_BPU0_SIZE        0x10
#define J6E_LITEMMU_BPU1_BASE        0x46810028
#define J6E_LITEMMU_BPU1_SIZE        0x10
#define J6E_LITEMMU_SPACC_BASE       0x48010150
#define J6E_LITEMMU_SPACC_SIZE       0x10

/* PLL_FREQ_CTRL */
#define FBDIV_BITS(x)		((x & 0xFFF) << 0)
#define REFDIV_BITS(x)		((x & 0x3F) << 12)
#define POSTDIV1_BITS(x)	((x & 0x7) << 20)
#define POSTDIV2_BITS(x)	((x & 0x7) << 24)

#define GET_FBDIV(x)		((x) & 0xFFF)
#define GET_REFDIV(x)		(((x) >> 12) & 0x3F)
#define GET_POSTDIV1(x)		(((x) >> 20) & 0x7)
#define GET_POSTDIV2(x)		(((x) >> 24) & 0x7)

/* PLL_PD_CTRL */
#define PD_BIT				(1 << 0)
#define DSMPD_BIT			(1 << 4)
#define FOUTPOST_DIV_BIT	(1 << 8)
#define FOUTVCO_BIT			(1 << 12)
#define BYPASS_BIT			(1 << 16)

/* PLL_STATUS */
#define LOCK_BIT		(1 << 0)

/* SYSCTRL PERISYS_CLK_DIV_SEL */
#define UART_MCLK_DIV_SEL(x)		(((x) & 0xF) << 4)
#define GET_UART_MCLK_DIV(x)		((((x) >> 4) & 0xF) + 1)

/* SYSCTRL PLL_CLK_SEL */
#define ARMPLL_SEL_BIT		(1 << 0)
#define CPUCLK_SEL_BIT		(1 << 4)
#define CNNCLK_SEL_BIT		(1 << 8)
#define DDRCLK_SEL_BIT		(1 << 12)
#define VIOCLK_SEL_BIT		(1 << 16)
#define PERICLK_SEL_BIT		(1 << 20)

#define get_divider(reg, offset, mask)		((in32((reg)) >> (offset)) & (mask))

#define set_divider(reg, offset, mask, divider)		\
		{		\
			uint32_t value = in32((reg));		\
			value = value & (~((mask) << (offset)));	\
			value = value | (((divider) & (mask)) << (offset));		\
			out32((reg), value);	\
		}

#define CNN1_MCLK_DIV			(get_divider(J6E_CNNSYS_CLK_DIV_SEL, 12, 0x7) + 1)
#define CNN1_ACLK_DIV			(get_divider(J6E_CNNSYS_CLK_DIV_SEL, 8, 0x7) + 1)
#define CNN0_MCLK_DIV			(get_divider(J6E_CNNSYS_CLK_DIV_SEL, 4, 0x7) + 1)
#define CNN0_ACLK_DIV			(get_divider(J6E_CNNSYS_CLK_DIV_SEL, 0, 0x7) + 1)

#define MIPI_CFG_2ND_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 29, 0x7) + 1)
#define MIPI_CFG_1ST_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 24, 0x1f) + 1)
#define IAR_PIX_CLK_DIV			(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 20, 0xf) + 1)
#define PYM_MCLK_DIV			(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 16, 0x7) + 1)
#define SIF_MCLK_DIV			(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 12, 0x7) + 1)
#define MIPI_IPI_2ND_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 9, 0x7) + 1)
#define MIPI_IPI_1ST_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 4, 0x1f) + 1)
#define VIO_ACLK_DIV			(get_divider(J6E_VIOSYS_CLK_DIV_SEL1, 0, 0x7) + 1)
#define SENSOR_MCLK_2ND_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL2, 20, 0x7) + 1)
#define SENSOR_MCLK_1ST_DIV		(get_divider(J6E_VIOSYS_CLK_DIV_SEL2, 12, 0x1f) + 1)
#define MIPI_PHY_REF_2ND_DIV	(get_divider(J6E_VIOSYS_CLK_DIV_SEL2, 8, 0x7) + 1)
#define MIPI_PHY_REF_1ST_DIV	(get_divider(J6E_VIOSYS_CLK_DIV_SEL2, 0, 0x1f) + 1)

#define I2C_MCLK_DIV			(get_divider(J6E_PERISYS_CLK_DIV_SEL, 16, 0xf) + 1)
#define PWM_MCLK_DIV			(get_divider(J6E_PERISYS_CLK_DIV_SEL, 12, 0xf) + 1)
#define SPI_MCLK_DIV			(get_divider(J6E_PERISYS_CLK_DIV_SEL, 8, 0xf) + 1)
#define UART_MCLK_DIV			(get_divider(J6E_PERISYS_CLK_DIV_SEL, 4, 0xf) + 1)
#define PERI_ACLK_DIV			(get_divider(J6E_PERISYS_CLK_DIV_SEL, 0, 0x7) + 1)

#define SD0_PHCLK_DIV			(get_divider(J6E_SD0_CCLK_CTRL, 4, 0x7) + 1)
#define SD0_REFCLK_DIV			(get_divider(J6E_SD0_CCLK_CTRL, 0, 0xf) + 1)
#define SD1_PHCLK_DIV			(get_divider(J6E_SD1_CCLK_CTRL, 4, 0x7) + 1)
#define SD1_REFCLK_DIV			(get_divider(J6E_SD1_CCLK_CTRL, 0, 0xf) + 1)
#define ETH0_EPHY_2ND_DIV		(get_divider(J6E_ETH0_CLK_CTRL, 20, 0x7) + 1)
#define ETH0_EPHY_1ST_DIV		(get_divider(J6E_ETH0_CLK_CTRL, 12, 0x1f) + 1)
#define ETH0_DIVCLK_DIV			(get_divider(J6E_ETH0_CLK_CTRL, 8, 0x7) + 1)
#define ETH0_PRE_DIVCLK_DIV		(get_divider(J6E_ETH0_CLK_CTRL, 0, 0x1f) + 1)
#define I2S0_BCLK_DIV			(get_divider(J6E_I2S0_CLK_CTRL, 16, 0x7) + 1)
#define I2S0_MCLK_DIV			(get_divider(J6E_I2S0_CLK_CTRL, 8, 0xf) + 1)
#define I2S0_PRE_MCLK_DIV		(get_divider(J6E_I2S0_CLK_CTRL, 0, 0x1f) + 1)
#define I2S1_BCLK_DIV			(get_divider(J6E_I2S1_CLK_CTRL, 16, 0x7) + 1)
#define I2S1_MCLK_DIV			(get_divider(J6E_I2S1_CLK_CTRL, 8, 0xf) + 1)
#define I2S1_PRE_MCLK_DIV		(get_divider(J6E_I2S1_CLK_CTRL, 0, 0x1f) + 1)

#define SET_CNN1_MCLK_DIV(x)			set_divider(J6E_CNNSYS_CLK_DIV_SEL, 12, 0x7, x)
#define SET_CNN1_ACLK_DIV(x)			set_divider(J6E_CNNSYS_CLK_DIV_SEL, 8, 0x7, x)
#define SET_CNN0_MCLK_DIV(x)			set_divider(J6E_CNNSYS_CLK_DIV_SEL, 4, 0x7, x)
#define SET_CNN0_ACLK_DIV(x)			set_divider(J6E_CNNSYS_CLK_DIV_SEL, 0, 0x7, x)

#define SET_MIPI_CFG_2ND_DIV(x)			set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 29, 0x7, x)
#define SET_MIPI_CFG_1ST_DIV(x)			set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 24, 0x1f, x)
#define SET_IAR_PIX_CLK_DIV(x)			set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 20, 0xf, x)
#define SET_PYM_MCLK_DIV(x)				set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 16, 0x7, x)
#define SET_SIF_MCLK_DIV(x)				set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 12, 0x7, x)
#define SET_MIPI_IPI_2ND_DIV(x)			set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 9, 0x7, x)
#define SET_MIPI_IPI_1ST_DIV(x)			set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 4, 0x1f, x)
#define SET_VIO_ACLK_DIV(x)				set_divider(J6E_VIOSYS_CLK_DIV_SEL1, 0, 0x7, x)
#define SET_SENSOR_MCLK_2ND_DIV(x)		set_divider(J6E_VIOSYS_CLK_DIV_SEL2, 20, 0x7, x)
#define SET_SENSOR_MCLK_1ST_DIV(x)		set_divider(J6E_VIOSYS_CLK_DIV_SEL2, 12, 0x1f, x)
#define SET_MIPI_PHY_REF_2ND_DIV(x)		set_divider(J6E_VIOSYS_CLK_DIV_SEL2, 8, 0x7, x)
#define SET_MIPI_PHY_REF_1ST_DIV(x)		set_divider(J6E_VIOSYS_CLK_DIV_SEL2, 0, 0x1f, x)

#define SET_I2C_MCLK_DIV(x)				set_divider(J6E_PERISYS_CLK_DIV_SEL, 16, 0xf, x)
#define SET_PWM_MCLK_DIV(x)				set_divider(J6E_PERISYS_CLK_DIV_SEL, 12, 0xf, x)
#define SET_SPI_MCLK_DIV(x)				set_divider(J6E_PERISYS_CLK_DIV_SEL, 8, 0xf, x)
#define SET_UART_MCLK_DIV(x)			set_divider(J6E_PERISYS_CLK_DIV_SEL, 4, 0xf, x)
#define SET_PERI_ACLK_DIV(x)			set_divider(J6E_PERISYS_CLK_DIV_SEL, 0, 0x7, x)

#define SET_SD0_PHCLK_DIV(x)			set_divider(J6E_SD0_CCLK_CTRL, 4, 0x7, x)
#define SET_SD0_REFCLK_DIV(x)			set_divider(J6E_SD0_CCLK_CTRL, 0, 0xf, x)
#define SET_SD1_PHCLK_DIV(x)			set_divider(J6E_SD1_CCLK_CTRL, 4, 0x7, x)
#define SET_SD1_REFCLK_DIV(x)			set_divider(J6E_SD1_CCLK_CTRL, 0, 0xf, x)
#define SET_ETH0_EPHY_2ND_DIV(x)		set_divider(J6E_ETH0_CLK_CTRL, 20, 0x7, x)
#define SET_ETH0_EPHY_1ST_DIV(x)		set_divider(J6E_ETH0_CLK_CTRL, 12, 0x1f, x)
#define SET_ETH0_DIVCLK_DIV(x)			set_divider(J6E_ETH0_CLK_CTRL, 8, 0x7, x)
#define SET_ETH0_PRE_DIVCLK_DIV(x)		set_divider(J6E_ETH0_CLK_CTRL, 0, 0x1f, x)
#define SET_I2S0_BCLK_DIV(x)			set_divider(J6E_I2S0_CLK_CTRL, 16, 0x7, x)
#define SET_I2S0_MCLK_DIV(x)			set_divider(J6E_I2S0_CLK_CTRL, 8, 0xf, x)
#define SET_I2S0_PRE_MCLK_DIV(x)		set_divider(J6E_I2S0_CLK_CTRL, 0, 0x1f, x)
#define SET_I2S1_BCLK_DIV(x)			set_divider(J6E_I2S1_CLK_CTRL, 16, 0x7, x)
#define SET_I2S1_MCLK_DIV(x)			set_divider(J6E_I2S1_CLK_CTRL, 8, 0xf, x)
#define SET_I2S1_PRE_MCLK_DIV(x)		set_divider(J6E_I2S1_CLK_CTRL, 0, 0x1f, x)

/*
 * PMU
 */
#define HOBOT_J6E_PMU_BASE			0x22240000

#define WDT_RST_TRIG_CTRL_OFFSET	0x20

/*
 * PCIe
 */
#define PCIE_DBI_BASE			0x59c00000
#define PCIE_DBI_SIZE			0x00400000
#define PCIE_APB_BASE			0x48070000
#define PCIE_APB_SIZE			0x00010000
#define PCIE_ADDR_SPACE_BASE	0x480000000
#define PCIE_ADDR_SPACE_SIZE	0x100000000

/*
 * Hobot J6E Timer
 */
#define J6E_TIMER0_BASE		0xA1002000
#define J6E_TIMER1_BASE		0xA1003000
#define J6E_TIMER2_BASE		0xA1004000

/*
 * Hobot J6E RTC
 */
#define J6E_RTC_BASE		0x43070000
#define J6E_RTC_SIZE		0x10000
/*
 * Hobot J6E Watchdog Timer
 */
#define J6E_WDT0_BASE		0x43a00000
#define J6E_WDT1_BASE		0x43a10000
#define J6E_WDT2_BASE		0x43a20000
#define J6E_WDT3_BASE		0x43a30000
#define J6E_WDT4_BASE		0x43a40000
#define J6E_WDT5_BASE		0x43a50000
#define J6E_WDT6_BASE		0x43a60000
#define J6E_WDT7_BASE		0x43a70000
#define J6E_WDT_SIZE		0X1000
/*
 * Hobot J6E APB Timer
 */
#define J6E_APT0_BASE		0x439c0000
#define J6E_APT1_BASE		0x439d0000
#define J6E_APT_SIZE		0X10000

/* J6E TIMER register offsets */
#define J6E_TIMER_TMREN_REG	  0x00
#define J6E_TIMER_TMRSTART_REG	  0x04
#define J6E_TIMER_TMRSTOP_REG	  0x08
#define J6E_TIMER_TMRMODE_REG	  0x0C
#define J6E_TIMER_TMR0TGTL_REG	  0x10
#define J6E_TIMER_TMR0TGTH_REG	  0x14
#define J6E_TIMER_TMR0DL_REG 	  0x18
#define J6E_TIMER_TMR0DH_REG 	  0x1C
#define J6E_TIMER_TMR1TGT_REG	  0x20
#define J6E_TIMER_TMR1D_REG		  0x24
#define J6E_TIMER_WDTGT_REG		  0x28
#define J6E_TIMER_WDWAIT_REG 	  0x2C
#define J6E_TIMER_WD1D_REG		  0x30
#define J6E_TIMER_WD2D_REG		  0x34
#define J6E_TIMER_WDCLR_REG		  0x38
#define J6E_TIMER_TMR_SRCPND_REG	  0x3C
#define J6E_TIMER_TMR_INTMASK_REG  0x40
#define J6E_TIMER_TMR_SETMASK_REG  0x44
#define J6E_TIMER_TMR_UNMASK_REG	  0x48

#define J6E_TIMER_SIZE			  0x4C

/* J6E TIMER register op-bit Masks */
#define J6E_TIMER_T0START		  BIT(0)
#define J6E_TIMER_T1START		  BIT(1)
#define J6E_TIMER_T2START		  BIT(2)
#define J6E_TIMER_T0STOP 		  BIT(0)
#define J6E_TIMER_T1STOP 		  BIT(1)
#define J6E_TIMER_T2STOP 		  BIT(2)
#define J6E_TIMER_ONE_MODE		  0x0  /* one-time mode */
#define J6E_TIMER_PRD_MODE		  0x1  /* periodical mode */
#define J6E_TIMER_CON_MODE		  0x2  /* continuous mode */
#define J6E_TIMER_WDT_MODE		  0x3  /* watchdog mode, only for timer2 of timer module0 */
#define J6E_TIMER_T0MODE_OFFSET	  0x0
#define J6E_TIMER_T1MODE_OFFSET	  0x4
#define J6E_TIMER_T2MODE_OFFSET	  0x8
#define J6E_TIMER_WDT_RESET		  BIT(0)
#define J6E_TIMER_T0_INTMASK		  BIT(0)
#define J6E_TIMER_T1_INTMASK		  BIT(1)
#define J6E_TIMER_T2_INTMASK		  BIT(2)
#define J6E_TIMER_WDT_INTMASK	  J6E_TIMER_T2_INTMASK
#define J6E_TIMER_INT_ALLCLR		  0x7

#define J6E_TIMER_T0_WIDTH		  64
#define J6E_TIMER_T1_WIDTH		  32
#define J6E_TIMER_T2_WIDTH		  32

#define J6E_TIMER_REF_CLOCK		  24000000
/*
 * ARM Generic Timer
 */


/*
 * SCU
 */

/*
 * SSIU
 */


/*
 * SSI
 */


/*
 * Interrupt Controller (INTC-AP)
 */

#define J6E_GIC_BASE            0x29C00000
#define J6E_GIC_DIST_BASE       0x29C80000 
//#define J6E_GIC_CPU_BASE        0x90002000

/*
 * Interrupt Controller (INTC-EX)
 */

/*
 * SYSDMAC
 */
#define J6E_SYSDMAC0_BASE       0x59130000
#define J6E_SYSDMAC0_SIZE       0x500

#define J6E_SYSDMAC1_BASE       0x59140000
#define J6E_SYSDMAC1_SIZE       0x1100

 /* SYSDMAC global registers, offset from BASE */

 /* SYSDMAC register, offset from BASE + REGS */


/*
 * SCIF
 */
#define J6E_SCIF0_BASE          0x394A0000
#define J6E_SCIF1_BASE          0x394B0000
#define J6E_SCIF2_BASE          0x394C0000
#define J6E_SCIF3_BASE          0x394D0000
#define J6E_SCIF_SIZE           0x10000

/*
 * CANFD
 */
#define J6E_CAN0_BASE          0x43BC0000
#define J6E_CAN1_BASE          0x43bd0000
#define J6E_CAN2_BASE          0x48190000
#define J6E_CAN3_BASE          0x481a0000
#define J6E_CAN_SIZE          0x1000

/*
 * I2C
 */
#define J6E_I2C0_BASE		   0x39420000
#define J6E_I2C1_BASE		   0x39430000
#define J6E_I2C2_BASE		   0x39440000
#define J6E_I2C3_BASE		   0x39450000
#define J6E_I2C4_BASE		   0x39460000
#define J6E_I2C5_BASE		   0x39470000
#define J6E_I2C_SIZE      	   0x10000

/*
 * SPI
 */
#define J6E_SPI0_BASE           0x43B00000
#define J6E_SPI1_BASE           0x43B10000
#define J6E_SPI2_BASE           0x48080000
#define J6E_SPI3_BASE           0x48090000
#define J6E_SPIS0_BASE          0x43B20000
#define J6E_SPIS1_BASE          0x480A0000
#define J6E_SPI_SIZE            0x100

/*
 * ETH
 */
#define J6E_ETH0_BASE            0x59110000
#define J6E_ETH1_BASE            0x59120000
#define J6E_ETH_SIZE            0x2000

/*
 * SDHI
 */
#define J6E_SDIO0_BASE          0x394E0000
#define J6E_SDIO_SIZE           0x10000
#define J6E_SDIO_CLOCK          200000000

/*
 * Clock Synchronized Serial Interface with FIFO
 */


/*vio_subsystem*/
#define J6E_IPS_BASE   	                   0xA4000000
#define J6E_IPS_SIZE   	            	   0x100
#define J6E_SIF_BASE   	                   0xA4000100
#define J6E_SIF_SIZE   	            	   0x100
//#define J6E_ISP_BASE   	                   0xA4000200   //~0xA40008FF
//#define J6E_ISP_SIZE   	            	   0x654
#define J6E_IPU_BASE   	                   0xA4000900
#define J6E_IPU_SIZE   	            	   0x400
#define J6E_PYRAMID_BASE   	           0xA4000A00   //~0xA4000CFF
//#define J6E_PYRAMID_SIZE   	           0x1000
#define J6E_IAR_BASE   	                   0xA4001000   //~0xA40014FF
#define J6E_IAR_SIZE   	            	   0x400  //?500
#define J6E_MIPI_HOST_BASE   	           0xA4012000
#define J6E_MIPI_HOST_SIZE   	           0x1000
#define J6E_MIPI_DEV_BASE   	           0xA4013000
#define J6E_MIPI_DEV_SIZE   	           0x1000

/*
 * PWM
 */
#define J6E_PWM0_BASE            0x48130000
#define J6E_PWM1_BASE            0x48140000
#define J6E_PWM_SIZE				0x10000

/*
 * LPWM
 */
#define J6E_LPWM0_BASE            0x370f0000
#define J6E_LPWM1_BASE            0x370f1000
#define J6E_LPWM2_BASE            0x370f2000
#define J6E_LPWM_SIZE               0x1000

#define J6E_HWSPINLOCK_BASE       0x43980000
#define J6E_HWSPINLOCK_SIZE       0x1000
/***************************
 * Interrupt ID for J6E
 ***************************/
#define J6E_INTCSYS_CTII0          (0 + 32)
#define J6E_INTCSYS_CTII1          (1 + 32)
#define J6E_INTCSYS_COMM0          (2 + 32)
#define J6E_INTCSYS_COMM1          (3 + 32)
#define J6E_INTCSYS_PMU0           (4 + 32)
#define J6E_INTCSYS_PMU1           (5 + 32)
#define J6E_INTCSYS_EXTERR         (6 + 32)
#define J6E_INTCSYS_TIMER0_0       (7 + 32)
#define J6E_INTCSYS_TIMER0_1       (8 + 32)
#define J6E_INTCSYS_TIMER0_2       (9 + 32)
#define J6E_INTCSYS_TIMER1_0       (10 + 32)
#define J6E_INTCSYS_TIMER1_1       (11 + 32)
#define J6E_INTCSYS_TIMER1_2       (12 + 32)
#define J6E_INTCSYS_TIMER2_0       (13 + 32)
#define J6E_INTCSYS_TIMER2_1       (14 + 32)
#define J6E_INTCSYS_TIMER2_2       (15 + 32)
#define J6E_INTCSYS_BIFSPI         (16 + 32)
#define J6E_INTCSYS_BIFSD          (17 + 32)
#define J6E_INTCSYS_DMAC0_0		  (3 + 32)
#define J6E_INTCSYS_DMAC0_1        (4 + 32)
#define J6E_INTCSYS_DMAC0_2        (5 + 32)
#define J6E_INTCSYS_DMAC0_3        (6 + 32)
#define J6E_INTCSYS_DMAC1          (108 + 32)
#define J6E_INTCSYS_QSPI           (19 + 32)
#define J6E_INTCSYS_WDT0           (20 + 32)
#define J6E_INTCSYS_WDT1           (21 + 32)
#define J6E_INTCSYS_WDT2           (22 + 32)
#define J6E_INTCSYS_WDT3           (23 + 32)
#define J6E_INTCSYS_WDT4           (24 + 32)
#define J6E_INTCSYS_WDT5           (25 + 32)
#define J6E_INTCSYS_WDT6           (26 + 32)
#define J6E_INTCSYS_WDT7           (27 + 32)
#define J6E_INTCSYS_J6ERTC          (29 + 32)
#define J6E_INTCSYS_IRQ_CAN0       (33 + 32)
#define J6E_INTCSYS_ERRIRQ_CAN0    (34 + 32)
#define J6E_INTCSYS_WAKEIRQ_CAN0   (35 + 32)
#define J6E_INTCSYS_IRQ_CAN1       (36 + 32)
#define J6E_INTCSYS_ERRIRQ_CAN1    (37 + 32)
#define J6E_INTCSYS_WAKEIRQ_CAN1   (38 + 32)
#define J6E_INTCSYS_IRQ_CAN2       (102 + 32)
#define J6E_INTCSYS_ERRIRQ_CAN2    (103 + 32)
#define J6E_INTCSYS_WAKEIRQ_CAN2   (104 + 32)
#define J6E_INTCSYS_IRQ_CAN3       (105 + 32)
#define J6E_INTCSYS_ERRIRQ_CAN3    (106 + 32)
#define J6E_INTCSYS_WAKEIRQ_CAN3   (107 + 32)

#define J6E_INTCSYS_SCIF0          (153 + 32)
#define J6E_INTCSYS_SCIF1          (154 + 32)
#define J6E_INTCSYS_SCIF2          (155 + 32)
#define J6E_INTCSYS_SCIF3          (156 + 32)

#define J6E_INTCSYS_SPI0			  (39 + 32)
#define J6E_INTCSYS_SPI1			  (40 + 32)
#define J6E_INTCSYS_SPI2			  (78 + 32)
#define J6E_INTCSYS_SPI3			  (79 + 32)
#define J6E_INTCSYS_SPIS0		  (2 + 32)
#define J6E_INTCSYS_SPIS1		  (77 + 32)
#define J6E_INTCSYS_APT0           (30 + 32)
#define J6E_INTCSYS_APT1           (31 + 32)
#define J6E_INTCSYS_I2C0           (157 + 32)
#define J6E_INTCSYS_I2C1           (158 + 32)
#define J6E_INTCSYS_I2C2           (159 + 32)
#define J6E_INTCSYS_I2C3           (160 + 32)
#define J6E_INTCSYS_I2C4           (161 + 32)
#define J6E_INTCSYS_I2C5           (162 + 32)
#define J6E_INTCSYS_LPWM0           (145 + 32)
#define J6E_INTCSYS_LPWM1           (146 + 32)
#define J6E_INTCSYS_LPWM2           (147 + 32)
//#define J6E_INTCSYS_PWM2           (38 + 32)
#define J6E_INTCSYS_SD0            (165 + 32)
#define J6E_INTCSYS_ETH0RX         (41 + 32)
#define J6E_INTCSYS_ETH0TX         (42 + 32)
#define J6E_INTCSYS_ETH0           (8 + 32)
#define J6E_INTCSYS_ETH1           (92 + 32)
#define J6E_INTCSYS_RTC            (44 + 32)
#define J6E_INTCSYS_PADC           (45 + 32)
#define J6E_INTCSYS_GPIO0          (46 + 32)
#define J6E_INTCSYS_GPIO1          (47 + 32)
#define J6E_INTCSYS_GPIO2          (48 + 32)
#define J6E_INTCSYS_CNN0           (173 + 32)
#define J6E_INTCSYS_CNN1           (174 + 32)
#define J6E_INTCSYS_MIPIDEV        (49 + 32)
#define J6E_INTCSYS_IPS            (50 + 32)
#define J6E_INTCSYS_IAR            (51 + 32)
#define J6E_INTCSYS_PERFMONITOR    (52 + 32)
#define J6E_INTCSYS_CPUTSENSOR     (53 + 32)
#define J6E_INTCSYS_APBTIMEOUT     (54 + 32)
#define J6E_INTCSYS_PCIE_INTB      (96 + 32)
#define J6E_INTCSYS_PCIE_INTC      (97 + 32)
#define J6E_INTCSYS_PCIE_EDMA      (99 + 32)
#define J6E_INTCSYS_CIM0            (119 + 32)
#define J6E_INTCSYS_CIM1            (129 + 32)
#define J6E_INTCSYS_CIM4            (138 + 32)
#define J6E_INTCSYS_ISP            (179 + 32)
#define J6E_INTCSYS_MIPIHOST0      (118 + 32)
#define J6E_INTCSYS_MIPIHOST1      (128 + 32)
#define J6E_INTCSYS_MIPIHOST4      (133 + 32)
#define J6E_INTCSYS_MIPIDEV0       (177 + 32)
#define J6E_INTCSYS_MIPIDEV1       (178 + 32)
#define J6E_INTCSYS_PYM0           (184 + 32)
#define J6E_INTCSYS_PYM1           (189 + 32)
#define J6E_INTCSYS_PYM2           (197 + 32)
#define J6E_INTCSYS_STITCHING_DONE (202 + 32)
#define J6E_INTCSYS_STITCHING_ERR  (200 + 32)
#define J6E_INTCSYS_GDC            (201 + 32)
#define J6E_INTCSYS_LKOF0          (214 + 32)
#define J6E_INTCSYS_GPSPPS         (229 + 32)
#define J6E_INTCSYS_LIDAR          (230 + 32)
#define J6E_INTCSYS_APSYNC         (231 + 32)
#define J6E_INTCSYS_REMOTEPROC     (19 + 32)
#define HB_BOOT_REASON_BASE     (0x20000d04)


#endif /* __AARCH64_HOBOT_J6E_H_INCLUDED */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
