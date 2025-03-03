/*
 * $QNXLicenseC:
 * Copyright 2017, QNX Software Systems.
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
#include <hw/hwinfo_private.h>
#include <drvr/hwinfo.h>

#include "hw/hwinfo_j5.h"
#include "aarch64/hobot_j5.h"
#include "hobot_board.h"
#define PSP_SYSPAGE			lsp.syspage.p

void init_hwinfo()
{
	/* uart */
	{
		unsigned i, hwi_off;
		hwiattr_uart_t uart_attr = HWIATTR_UART_T_INITIALIZER;
		/* All the UARTs operate from a fixed functional clock of 20 MHz */
		struct hwi_inputclk uart_clk = {.clk = 192000000, .div = 16};
		/* each UART has an interrupt */
		HWIATTR_UART_SET_NUM_IRQ(&uart_attr, 1);
		HWIATTR_UART_SET_NUM_CLK(&uart_attr, 1);
		dev_info_t uart_dev[] = {
			{ .base = J5_SCIF0_BASE, .irq = J5_INTCSYS_SCIF0 },
			{ .base = J5_SCIF1_BASE, .irq = J5_INTCSYS_SCIF1 },
			{ .base = J5_SCIF2_BASE, .irq = J5_INTCSYS_SCIF2 },
			{ .base = J5_SCIF3_BASE, .irq = J5_INTCSYS_SCIF3 },
		};
		for (i = 0; i < NUM_ELTS(uart_dev); i++) {
			HWIATTR_UART_SET_LOCATION(&uart_attr, uart_dev[i].base,
				J5_SCIF_SIZE, 0, hwi_find_as(uart_dev[i].base , 1));
			hwi_off = hwidev_add_uart(J5_HWI_UART, &uart_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &uart_clk);
			hwitag_set_ivec(hwi_off, 0, uart_dev[i].irq);
		}
	}

	/* CAN */
	{
		unsigned i, hwi_off;
		hwiattr_can_t can_attr = HWIATTR_CAN_T_INITIALIZER;
		/* All the CANs operate from a fixed functional clock of 24 MHz */
		struct hwi_inputclk can_clk = {.clk = 24000000, .div = 0};
		/* each CAN has an three interrupts */
		HWIATTR_UART_SET_NUM_IRQ(&can_attr, 1);
		HWIATTR_UART_SET_NUM_CLK(&can_attr, 1);
		dev_info_t can_dev[] = {
			{ .base = J5_CAN0_BASE, .irq = J5_INTCSYS_IRQ_CAN0 },
			{ .base = J5_CAN1_BASE, .irq = J5_INTCSYS_IRQ_CAN1 },
			{ .base = J5_CAN2_BASE, .irq = J5_INTCSYS_IRQ_CAN2 },
			{ .base = J5_CAN3_BASE, .irq = J5_INTCSYS_IRQ_CAN3 },
		};
		for (i = 0; i < NUM_ELTS(can_dev); i++) {
			HWIATTR_CAN_SET_LOCATION(&can_attr, can_dev[i].base,
				J5_CAN_SIZE, 0, hwi_find_as(can_dev[i].base , 1));
			hwi_off = hwibus_add_can(HWI_NULL_OFF, &can_attr);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &can_clk);
			hwitag_set_ivec(hwi_off, 0, can_dev[i].irq);
		}
	}

	/* ethernet */
	 {
		unsigned i, hwi_off;
		unsigned hwi_bus_internal = 0;
		hwiattr_enet_t enet_attr = HWIATTR_ENET_T_INITIALIZER;
		HWIATTR_ENET_SET_NUM_IRQ(&enet_attr, 1);
		dev_info_t enet_dev[] = {
			//{ .base = J5_ETH0_BASE, .irq = J5_INTCSYS_ETH0 },
			{ .base = J5_ETH1_BASE, .irq = J5_INTCSYS_ETH1 },
		};
		for (i = 0; i < NUM_ELTS(enet_dev); i++) {
			HWIATTR_ENET_SET_LOCATION(&enet_attr, enet_dev[i].base,
					J5_ETH_SIZE, 0,	hwi_find_as(enet_dev[i].base, 1));
			hwi_off = hwidev_add_enet(J5_HWI_ENET, &enet_attr,
					hwi_bus_internal);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_avail_ivec(hwi_off, 0, enet_dev[i].irq);
		}
	}

	/*RTC*/
	 {
		unsigned i, hwi_off;
		hwiattr_rtc_t rtc_attr = HWIATTR_RTC_T_INITIALIZER;
		HWIATTR_RTC_SET_NUM_IRQ(&rtc_attr, 1);
		dev_info_t rtc_dev[] = {
			{ .base = J5_RTC_BASE, .irq = J5_INTCSYS_J5RTC },
		};
		for (i = 0; i < NUM_ELTS(rtc_dev); i++) {
			HWIATTR_RTC_SET_LOCATION(&rtc_attr,
							rtc_dev[i].base,
							J5_RTC_SIZE,
							0,
							hwi_find_as(rtc_dev[i].base, 1));
			hwi_off = hwidev_add_rtc(J5_HWI_RTC, &rtc_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_ivec(hwi_off, 0, rtc_dev[i].irq);
		}
	}

	/* watch dog */
	{
		unsigned i, hwi_off;
		hwiattr_timer_t timer_attr = HWIATTR_TIMER_T_INITIALIZER;
		const struct hwi_inputclk clksrc_kick = {.clk = 24000000, .div = 1};
		HWIATTR_TIMER_SET_NUM_IRQ(&timer_attr, 1);
		HWIATTR_TIMER_SET_NUM_CLK(&timer_attr, 1);
		dev_info_t timer_dev[] = {
			{ .base = J5_WDT0_BASE, .irq = J5_INTCSYS_WDT0 },
			{ .base = J5_WDT1_BASE, .irq = J5_INTCSYS_WDT1 },
			{ .base = J5_WDT2_BASE, .irq = J5_INTCSYS_WDT2 },
			{ .base = J5_WDT3_BASE, .irq = J5_INTCSYS_WDT3 },
			{ .base = J5_WDT4_BASE, .irq = J5_INTCSYS_WDT4 },
			{ .base = J5_WDT5_BASE, .irq = J5_INTCSYS_WDT5 },
			{ .base = J5_WDT6_BASE, .irq = J5_INTCSYS_WDT6 },
			{ .base = J5_WDT7_BASE, .irq = J5_INTCSYS_WDT7 },
		};
		for (i = 0; i < NUM_ELTS(timer_dev); i++) {
			HWIATTR_TIMER_SET_LOCATION(&timer_attr,
										 timer_dev[i].base,
										 J5_WDT_SIZE,
										 0,
										 hwi_find_as(timer_dev[i].base, 1));
			hwi_off = hwidev_add_timer(J5_HWI_WDT, &timer_attr, HWI_NULL_OFF);
			ASSERT(hwi_off != HWI_NULL_OFF);
			hwitag_set_ivec(hwi_off, 0, timer_dev[i].irq);
			hwitag_set_inputclk(hwi_off, 0, &clksrc_kick);
		}
	}

	/* apbtimer */
	 {
		unsigned i, hwi_off;
		hwiattr_timer_t apbtimer_attr = HWIATTR_TIMER_T_INITIALIZER;
		const struct hwi_inputclk clksrc_kick = {.clk = 24000000, .div = 1};
		HWIATTR_TIMER_SET_NUM_IRQ(&apbtimer_attr, 1);
		HWIATTR_TIMER_SET_NUM_CLK(&apbtimer_attr, 1);
		dev_info_t apbtimer_dev[] = {
			{ .base = J5_APT0_BASE, .irq = J5_INTCSYS_APT0 },
			{ .base = J5_APT1_BASE, .irq = J5_INTCSYS_APT1 },
		};
		for (i = 0; i < NUM_ELTS(apbtimer_dev); i++) {
			HWIATTR_TIMER_SET_LOCATION(&apbtimer_attr,
						apbtimer_dev[i].base,
						J5_APT_SIZE,
						0,
						hwi_find_as(apbtimer_dev[i].base, 1));
			hwi_off = hwidev_add_timer(J5_HWI_APT, &apbtimer_attr, HWI_NULL_OFF);
			ASSERT(hwi_off != HWI_NULL_OFF);
			hwitag_set_ivec(hwi_off, 0, apbtimer_dev[i].irq);
			hwitag_set_inputclk(hwi_off, 0, &clksrc_kick);
		}
	}

	/* bpu */
	{
		unsigned i, hwi_off;
		hwiattr_bpu_t bpu_attr = HWIATTR_BPU_T_INITIALIZER;
		HWIATTR_BPU_SET_NUM_IRQ(&bpu_attr, 1);
		dev_info_t bpu_dev[] = {
			{.base = J5_BPU0_BASE, .irq = J5_INTCSYS_CNN0},
			{.base = J5_BPU1_BASE, .irq = J5_INTCSYS_CNN1},
		};
		for (i = 0; i < NUM_ELTS(bpu_dev); i++) {
			HWIATTR_BPU_SET_LOCATION(&bpu_attr,
						 bpu_dev[i].base,
						 J5_BPU_SIZE,
						 0,
						 hwi_find_as(bpu_dev[i].base , 1));
			hwi_off = hwidev_add_bpu(J5_HWI_BPU, &bpu_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
			hwitag_set_ivec(hwi_off, 0, bpu_dev[i].irq);
		}
	}

	/* sys dmac0 */
	{
		unsigned i, hwi_off;
		hwiattr_dma_t attr = HWIATTR_DMA_T_INITIALIZER;
		HWIATTR_DMA_SET_NUM_IRQ(&attr, 1);

		dev_info_t dmac0_dev[] = {
			{ .base = J5_SYSDMAC0_BASE, .irq = J5_INTCSYS_DMAC0_0 },
			{ .base = J5_SYSDMAC0_BASE, .irq = J5_INTCSYS_DMAC0_1 },
			{ .base = J5_SYSDMAC0_BASE, .irq = J5_INTCSYS_DMAC0_2 },
			{ .base = J5_SYSDMAC0_BASE, .irq = J5_INTCSYS_DMAC0_3 },
		};

		for (i = 0; i < NUM_ELTS(dmac0_dev); i++) {
			HWIATTR_DMA_SET_LOCATION(&attr, dmac0_dev[i].base, J5_SYSDMAC0_SIZE,
				0, hwi_find_as(dmac0_dev[i].base, 1));
			hwi_off = hwidev_add_dma(J5_HWI_SYSDMAC0, &attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_avail_ivec(hwi_off, 0, dmac0_dev[i].irq);
		}
	}

	/* sys dmac1 */
	{
		unsigned i, hwi_off;
		hwiattr_dma_t attr = HWIATTR_DMA_T_INITIALIZER;
		HWIATTR_DMA_SET_NUM_IRQ(&attr, 1);

		dev_info_t dmac1_dev[] = {
			{ .base = J5_SYSDMAC1_BASE, .irq = J5_INTCSYS_DMAC1 },
		};

		for (i = 0; i < NUM_ELTS(dmac1_dev); i++) {
			HWIATTR_DMA_SET_LOCATION(&attr, dmac1_dev[i].base, J5_SYSDMAC1_SIZE,
				0, hwi_find_as(dmac1_dev[i].base, 1));
			hwi_off = hwidev_add_dma(J5_HWI_SYSDMAC1, &attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_avail_ivec(hwi_off, 0, dmac1_dev[i].irq);
		}
	}

	/* camsys */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t camsys_attr = HWIATTR_CAMSYS_T_INITIALIZER;
			//HWIATTR_PYM_SET_NUM_IRQ(&cim_attr, 1);
			dev_info_t camsys_dev[] = {
					{.base = J5_CAMSYS_BASE, .irq = 0},
					{.base = J5_IPE0_BASE, .irq = 0},
					{.base = J5_IPE1_BASE, .irq = 0},
			};
			for (i = 0; i < NUM_ELTS(camsys_dev); i++) {
					HWIATTR_CAMSYS_SET_LOCATION(&camsys_attr,
											 camsys_dev[i].base,
											 J5_CAMSYS_SIZE,
											 0,
											 hwi_find_as(camsys_dev[i].base , 1));
					hwi_off = hwidev_add_camsys(J5_HWI_CAMSYS, &camsys_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					//hwitag_set_ivec(hwi_off, 0, cim_dev[i].irq);
			}
	}

	/* cim */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t cim_attr = HWIATTR_CIM_T_INITIALIZER;
			HWIATTR_PYM_SET_NUM_IRQ(&cim_attr, 1);
			dev_info_t cim_dev[] = {
					{.base = J5_CIM_BASE, .irq = J5_INTCSYS_CIM},
			};
			for (i = 0; i < NUM_ELTS(cim_dev); i++) {
					HWIATTR_PYM_SET_LOCATION(&cim_attr,
											 cim_dev[i].base,
											 J5_CIM_SIZE,
											 0,
											 hwi_find_as(cim_dev[i].base , 1));
					hwi_off = hwidev_add_pym(J5_HWI_CIM, &cim_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, cim_dev[i].irq);
			}
	}

	/* isp */
	{
			unsigned i, hwi_off;
			hwiattr_isp_t isp_attr = HWIATTR_ISP_T_INITIALIZER;
			HWIATTR_ISP_SET_NUM_IRQ(&isp_attr, 1);
			dev_info_t isp_dev[] = {
					{.base = J5_ISP0_BASE, .irq = J5_INTCSYS_ISP},
			};
			for (i = 0; i < NUM_ELTS(isp_dev); i++) {
					HWIATTR_PYM_SET_LOCATION(&isp_attr,
											 isp_dev[i].base,
											 J5_ISP0_SIZE,
											 0,
											 hwi_find_as(isp_dev[i].base , 1));
					hwi_off = hwidev_add_isp(J5_HWI_ISP0, &isp_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, isp_dev[i].irq);
			}
	}

	/* mipihost */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t mipihost_attr = HWIATTR_MIPIHOST_T_INITIALIZER;
			HWIATTR_MIPIHOST_SET_NUM_IRQ(&mipihost_attr, 1);
			HWIATTR_MIPIHOST_SET_OPTSTR(&mipihost_attr, "hw-mode=1");
			dev_info_t mipihost_dev[] = {
					{.base = J5_MIPIHOST0_BASE, .irq = J5_INTCSYS_MIPIHOST0},
					{.base = J5_MIPIHOST1_BASE, .irq = J5_INTCSYS_MIPIHOST1},
					{.base = J5_MIPIHOST2_BASE, .irq = J5_INTCSYS_MIPIHOST2},
					{.base = J5_MIPIHOST3_BASE, .irq = J5_INTCSYS_MIPIHOST3},
			};
			for (i = 0; i < NUM_ELTS(mipihost_dev); i++) {
					HWIATTR_MIPIHOST_SET_LOCATION(&mipihost_attr,
											 mipihost_dev[i].base,
											 J5_MIPIHOST_SIZE,
											 0,
											 hwi_find_as(mipihost_dev[i].base , 1));
					hwi_off = hwidev_add_mipihost(J5_HWI_MIPIHOST, &mipihost_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, mipihost_dev[i].irq);
			}
	}

	/* mipidev */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t mipidev_attr = HWIATTR_MIPIDEV_T_INITIALIZER;
			HWIATTR_MIPIDEV_SET_NUM_IRQ(&mipidev_attr, 1);
			dev_info_t mipidev_dev[] = {
					{.base = J5_MIPIDEV0_BASE, .irq = J5_INTCSYS_MIPIDEV0},
					{.base = J5_MIPIDEV1_BASE, .irq = J5_INTCSYS_MIPIDEV1},
			};
			for (i = 0; i < NUM_ELTS(mipidev_dev); i++) {
					HWIATTR_MIPIDEV_SET_LOCATION(&mipidev_attr,
											 mipidev_dev[i].base,
											 J5_MIPIDEV_SIZE,
											 0,
											 hwi_find_as(mipidev_dev[i].base , 1));
					hwi_off = hwidev_add_mipidev(J5_HWI_MIPIDEV, &mipidev_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, mipidev_dev[i].irq);
			}
	}

	/* mipidphy */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t mipidphy_attr = HWIATTR_MIPIDPHY_T_INITIALIZER;
			HWIATTR_MIPIHOST_SET_OPTSTR(&mipidphy_attr, "outclk=0x43900000");
			dev_info_t mipidphy_dphy[] = {
					{.base = J5_MIPIDPHY_BASE },
			};
			for (i = 0; i < NUM_ELTS(mipidphy_dphy); i++) {
					HWIATTR_MIPIDPHY_SET_LOCATION(&mipidphy_attr,
											 mipidphy_dphy[i].base,
											 J5_MIPIDPHY_SIZE,
											 0,
											 hwi_find_as(mipidphy_dphy[i].base , 1));
					hwi_off = hwidev_add_mipidphy(J5_HWI_MIPIDPHY, &mipidphy_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
			}
	}

	/* pym */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t pym_attr = HWIATTR_PYM_T_INITIALIZER;
			HWIATTR_PYM_SET_NUM_IRQ(&pym_attr, 1);
			dev_info_t pym_dev[] = {
					{.base = J5_PYM0_BASE, .irq = J5_INTCSYS_PYM0},
					{.base = J5_PYM1_BASE, .irq = J5_INTCSYS_PYM1},
					{.base = J5_PYM2_BASE, .irq = J5_INTCSYS_PYM2},
			};
			for (i = 0; i < NUM_ELTS(pym_dev); i++) {
					HWIATTR_PYM_SET_LOCATION(&pym_attr,
											 pym_dev[i].base,
											 J5_PYM_SIZE,
											 0,
											 hwi_find_as(pym_dev[i].base , 1));
					hwi_off = hwidev_add_pym(J5_HWI_PYM, &pym_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, pym_dev[i].irq);
			}
	}

	/* gdc */
	{
			unsigned i, hwi_off;
			hwiattr_vio_t gdc_attr = HWIATTR_GDC_T_INITIALIZER;
			HWIATTR_GDC_SET_NUM_IRQ(&gdc_attr, 1);
			dev_info_t gdc_dev[] = {
					{.base = J5_GDC_BASE, .irq = J5_INTCSYS_GDC},
			};
			for (i = 0; i < NUM_ELTS(gdc_dev); i++) {
					HWIATTR_GDC_SET_LOCATION(&gdc_attr,
											 gdc_dev[i].base,
											 J5_GDC_SIZE,
											 0,
											 hwi_find_as(gdc_dev[i].base , 1));
					hwi_off = hwidev_add_gdc(J5_HWI_GDC, &gdc_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, gdc_dev[i].irq);
			}
	}

	/* stitching */
    {
        unsigned i, hwi_off;
        hwiattr_stitching_t stitching_attr = HWIATTR_STITCHING_T_INITIALIZER;
        HWIATTR_STITCHING_SET_NUM_IRQ(&stitching_attr, 2);

        dev_info_t stitching_dev[] = {
            { .base = J5_STITCHING_BASE, .irq = J5_INTCSYS_STITCHING_DONE },
            { .base = J5_STITCHING_BASE, .irq = J5_INTCSYS_STITCHING_ERR },
        };

        for (i = 0; i < NUM_ELTS(stitching_dev); i++) {
            HWIATTR_STITCHING_SET_LOCATION(&stitching_attr, stitching_dev[i].base, J5_STITCHING_SIZE,
                0, hwi_find_as(stitching_dev[i].base, 1));
            hwi_off = hwidev_add_stitching(J5_HWI_STITCHING, &stitching_attr, HWI_NULL_OFF);
            ASSERT(hwi_find_unit(hwi_off) == i);
            hwitag_set_ivec(hwi_off, 0, stitching_dev[i].irq);
        }
    }

	/* lkof */
	{
			unsigned i, hwi_off;
			hwiattr_lkof_t lkof_attr = HWIATTR_LKOF_T_INITIALIZER;
			HWIATTR_LKOF_SET_NUM_IRQ(&lkof_attr, 1);
			dev_info_t lkof_dev[] = {
					{.base = J5_LKOF0_BASE, .irq = J5_INTCSYS_LKOF0},
			};
			for (i = 0; i < NUM_ELTS(lkof_dev); i++) {
					HWIATTR_LKOF_SET_LOCATION(&lkof_attr,
											 lkof_dev[i].base,
											 J5_LKOF_SIZE,
											 0,
											 hwi_find_as(lkof_dev[i].base , 1));
					hwi_off = hwidev_add_lkof(J5_HWI_LKOF, &lkof_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, lkof_dev[i].irq);
			}
	}

	/* pwm */
	{
			unsigned i, hwi_off;
			hwiattr_pwm_t pwm_attr = HWIATTR_PWM_T_INITIALIZER;
			HWIATTR_PWM_SET_NUM_IRQ(&pwm_attr, 1);
			dev_info_t pwm_dev[] = {
					{.base = J5_PWM0_BASE, .irq = J5_INTCSYS_PWM0},
					{.base = J5_PWM1_BASE, .irq = J5_INTCSYS_PWM1},
			};
			for (i = 0; i < NUM_ELTS(pwm_dev); i++) {
					HWIATTR_PWM_SET_LOCATION(&pwm_attr,
											 pwm_dev[i].base,
											 J5_PWM_SIZE,
											 0,
											 hwi_find_as(pwm_dev[i].base , 1));
					hwi_off = hwidev_add_pwm(J5_HWI_PWM, &pwm_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, pwm_dev[i].irq);
			}
	}

	/* lpwm */
	{
			unsigned i, hwi_off;
			hwiattr_pwm_t lpwm_attr = HWIATTR_PWM_T_INITIALIZER;
			HWIATTR_PWM_SET_NUM_IRQ(&lpwm_attr, 1);
			dev_info_t lpwm_dev[] = {
					{.base = J5_LPWM0_BASE, .irq = J5_INTCSYS_LPWM0},
					{.base = J5_LPWM1_BASE, .irq = J5_INTCSYS_LPWM1},
					{.base = J5_LPWM2_BASE, .irq = J5_INTCSYS_LPWM2},
					{.base = J5_LPWM3_BASE, .irq = J5_INTCSYS_LPWM3},
			};
			for (i = 0; i < NUM_ELTS(lpwm_dev); i++) {
					HWIATTR_PWM_SET_LOCATION(&lpwm_attr,
											 lpwm_dev[i].base,
											 J5_LPWM_SIZE,
											 0,
											 hwi_find_as(lpwm_dev[i].base , 1));
					hwi_off = hwidev_add_pwm(J5_HWI_LPWM, &lpwm_attr, HWI_NULL_OFF);
					ASSERT(hwi_find_unit(hwi_off) == i);
					//hwitag_set_inputclk(hwi_off, 0, &uart_clk);
					hwitag_set_ivec(hwi_off, 0, lpwm_dev[i].irq);
			}
	}

	/* sdio */
	{
		unsigned i, hwi_off;
		hwiattr_sdio_t sdio_attr = HWIATTR_SDIO_T_INITIALIZER;
		struct hwi_inputclk sdio_clk = { .clk = J5_SDIO_CLOCK, .div = 1 };

		HWIATTR_SDIO_SET_NUM_IRQ(&sdio_attr, 1);
		HWIATTR_SDIO_SET_NUM_CLK(&sdio_attr, 1);
		HWIATTR_SDIO_SET_DLL(&sdio_attr, "j5_emmc");

		/* TODO: sdio power setting */
//		sd_info_t sd[] = {};

		dev_info_t dev[] = {
			{ .base = J5_SDIO0_BASE, .irq = J5_INTCSYS_SD0 },
			{ .base = J5_SDIO1_BASE, .irq = J5_INTCSYS_SD1 },
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_SDIO_SET_LOCATION(&sdio_attr, dev[i].base, J5_SDIO_SIZE, 0,
				hwi_find_as(dev[i].base, 1));
			hwi_off = hwibus_add_sdio(HWI_NULL_OFF, &sdio_attr);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &sdio_clk);
			hwitag_set_avail_ivec(hwi_find_bus(HWI_ITEM_BUS_SDIO, i), -1,
				dev[i].irq);

			hwi_off = hwidev_add(J5_HWI_SDHI_PWR, hwi_devclass_NONE,
				HWI_NULL_OFF);
			/*
			if(sd[i].pwr_base != 0) {
				hwitag_add_location(hwi_off, sd[i].pwr_base, J5_GPIO_SIZE, 0,
					hwi_find_as(sd[i].pwr_base, 1));
				hwitag_add_regname(hwi_off, J5_HWI_SDHI_PWR_REG,
					sd[i].pwr_offset);
				hwitag_add_regname(hwi_off, J5_HWI_SDHI_PWR_VDD,
				sd[i].pwr_vdd);
				hwitag_add_regname(hwi_off, J5_HWI_SDHI_PWR_IF, sd[i].pwr_if);
			}
			*/
		}
	}

	/* I2C */
	{
		unsigned i, hwi_off;

		hwiattr_i2c_t i2c_attr = HWIATTR_I2C_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		//struct hwi_inputclk i2c_clk = {.clk = 100000, .div = 1};

		/* each I2C has an interrupt */
		HWIATTR_I2C_SET_NUM_IRQ(&i2c_attr, 1);
		//HWIATTR_I2C_SET_NUM_CLK(&i2c_attr, 1);

		dev_info_t i2c_dev[] = {
			{.base = J5_I2C0_BASE, .irq = J5_INTCSYS_I2C0},
			{.base = J5_I2C1_BASE, .irq = J5_INTCSYS_I2C1},
			{.base = J5_I2C2_BASE, .irq = J5_INTCSYS_I2C2},
			{.base = J5_I2C3_BASE, .irq = J5_INTCSYS_I2C3},
			{.base = J5_I2C4_BASE, .irq = J5_INTCSYS_I2C4},
			{.base = J5_I2C5_BASE, .irq = J5_INTCSYS_I2C5},
			{.base = J5_I2C6_BASE, .irq = J5_INTCSYS_I2C6},
			{.base = J5_I2C7_BASE, .irq = J5_INTCSYS_I2C7},
		};

		for (i = 0; i < NUM_ELTS(i2c_dev); i++) {
			HWIATTR_I2C_SET_LOCATION(&i2c_attr, i2c_dev[i].base, J5_I2C_SIZE,
					0, hwi_find_as(i2c_dev[i].base, 1));
			hwi_off = hwibus_add_i2c(HWI_NULL_OFF, &i2c_attr);
			ASSERT(hwi_find_unit(hwi_off) == i);
			//hwitag_set_inputclk(hwi_off, 0, &i2c_clk);
			hwitag_set_ivec(hwi_off, 0, i2c_dev[i].irq);
		}
	}

	/* GPIO */
	{
		unsigned i, hwi_off;
		hwiattr_gpio_t gpio_attr = HWIATTR_GPIO_T_INITIALIZER;

		HWIATTR_GPIO_SET_NUM_IRQ(&gpio_attr, 1);

		dev_info_t dev[] = {
			{.base = 0x438c0000, .irq = J5_INTCSYS_GPIO0},
			{.base = 0x438d0000, .irq = J5_INTCSYS_GPIO1},
			{.base = 0x430c0000, .irq = J5_INTCSYS_GPIO2},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_GPIO_SET_LOCATION(&gpio_attr, dev[i].base, J5_GPIO_SIZE, 0,
				hwi_find_as(dev[i].base, 1));
			hwi_off = hwibus_add(J5_HWI_GPIO, HWI_NULL_OFF);
			hwitag_add_common(hwi_off, &gpio_attr.common);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_ivec(hwi_off, 0, dev[i].irq);
		}
	}

	/* PINCTRL */
	{
		unsigned i, hwi_off;
		hwiattr_pinctrl_t pinctrl_attr = HWIATTR_PINCTRL_T_INITIALIZER;

		dev_info_t dev[] = {
				{.base = 0x43900000}, // mux base address
				{.base = 0x43910000}, // pin_reg_pg1 base address
				{.base = 0x43920000}, // pin_reg_pg2 base address
				{.base = 0x43930000}, // pin_reg_pg3 base address
				{.base = 0x43940000}, // pin_reg_pg4 base address
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
				HWIATTR_GPIO_SET_LOCATION(&pinctrl_attr, dev[i].base, J5_PINCTRL_SIZE, 0,
						hwi_find_as(dev[i].base, 1));
				hwi_off = hwibus_add(J5_HWI_PINCTRL, HWI_NULL_OFF);
				hwitag_add_common(hwi_off, &pinctrl_attr.common);
				ASSERT(hwi_find_unit(hwi_off) == i);
		}
	}

	/* SPI */
	{
		unsigned i, hwi_off;

		hwiattr_spi_t spi_attr = HWIATTR_SPI_T_INITIALIZER;
		//struct hwi_inputclk spi_clk = {.clk = 187500000, .div = 1};

		HWIATTR_SPI_SET_NUM_IRQ(&spi_attr, 1);
		HWIATTR_SPI_SET_NUM_CLK(&spi_attr, 1);

		dev_info_t spi_dev[] = {
			{ .base = J5_SPI0_BASE, .irq = J5_INTCSYS_SPI0 },
			{ .base = J5_SPI1_BASE, .irq = J5_INTCSYS_SPI1 },
			{ .base = J5_SPI2_BASE, .irq = J5_INTCSYS_SPI2},
			{ .base = J5_SPI3_BASE, .irq = J5_INTCSYS_SPI3 },
		};

		for (i = 0; i < NUM_ELTS(spi_dev); i++) {
			HWIATTR_SPI_SET_LOCATION(&spi_attr, spi_dev[i].base, J5_SPI_SIZE,
				0, hwi_find_as(spi_dev[i].base, 1));
			hwi_off = hwibus_add_spi(HWI_NULL_OFF, &spi_attr);
			ASSERT(hwi_off != HWI_NULL_OFF);
			//hwitag_set_inputclk(hwi_off, 0, &spi_clk);
			hwitag_set_ivec(hwi_off, 0, spi_dev[i].irq);
		}
	}

	/* PCIe */
	{
		unsigned i, hwi_off;
		hwiattr_common_t attr = HWIATTR_COMMON_INITIALIZER;
		HWIATTR_SET_NUM_IRQ(&attr, 3);
		hwi_off = hwidev_add(J5_HWI_PCIE, hwi_devclass_NONE, HWI_NULL_OFF);
        hwitag_add_common(hwi_off, &attr);
        ASSERT(hwi_off != HWI_NULL_OFF);
		hwitag_set_ivec(hwi_off, 0, J5_INTCSYS_PCIE_INTB);
		hwitag_set_ivec(hwi_off, 1, J5_INTCSYS_PCIE_INTC);
		hwitag_set_ivec(hwi_off, 2, J5_INTCSYS_PCIE_EDMA);
	}
	/* Litemmu */
	{
		unsigned i, hwi_off;
		hwiattr_litemmu_t litemmu_attr = HWIATTR_LITEMMU_T_INITIALIZER;
		HWIATTR_LITEMMU_SET_NUM_IRQ(&litemmu_attr, 0);
		litemmu_dev_info_t litemmu_dev[] = {
				{.name = J5_HWI_LITEMMU_CIM,
				 .base = J5_LITEMMU_CIM_BASE,
				 .len = J5_LITEMMU_CIM_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_PYRAMID2,
				 .base = J5_LITEMMU_PYRAMID2_BASE,
				 .len = J5_LITEMMU_PYRAMID2_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=128, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_GDC,
				 .base = J5_LITEMMU_GDC_BASE,
				 .len = J5_LITEMMU_GDC_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=128, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_STITCH,
				 .base = J5_LITEMMU_STITCH_BASE,
				 .len = J5_LITEMMU_STITCH_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=128, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_ISP0,
				 .base = J5_LITEMMU_ISP0_BASE,
				 .len = J5_LITEMMU_ISP0_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_ISP1,
				 .base = J5_LITEMMU_ISP1_BASE,
				 .len = J5_LITEMMU_ISP1_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_PYRAMID0,
				 .base = J5_LITEMMU_PYRAMID0_BASE,
				 .len = J5_LITEMMU_PYRAMID0_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_PYRAMID1,
				 .base = J5_LITEMMU_PYRAMID1_BASE,
				 .len = J5_LITEMMU_PYRAMID1_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_IDU0,
				 .base = J5_LITEMMU_IDU0_BASE,
				 .len = J5_LITEMMU_IDU0_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=128, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_IDU1,
				 .base = J5_LITEMMU_IDU1_BASE,
				 .len = J5_LITEMMU_IDU1_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=128, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_OPTICALFLOW,
				 .base = J5_LITEMMU_OPTICALFLOW_BASE,
				 .len = J5_LITEMMU_OPTICALFLOW_SIZE,
				 .irq = 0,
				 .opt = "dataline=1, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_VPU,
				 .base = J5_LITEMMU_VPU_BASE,
				 .len = J5_LITEMMU_VPU_SIZE,
				 .irq = 0,
				 .opt = "dataline=0, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_JPU,
				 .base = J5_LITEMMU_JPU_BASE,
				 .len = J5_LITEMMU_JPU_SIZE,
				 .irq = 0,
				 .opt = "dataline=0, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_BPU0,
				 .base = J5_LITEMMU_BPU0_BASE,
				 .len = J5_LITEMMU_BPU0_SIZE,
				 .irq = 0,
				 .opt = "dataline=0, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_BPU1,
				 .base = J5_LITEMMU_BPU1_BASE,
				 .len = J5_LITEMMU_BPU1_SIZE,
				 .irq = 0,
				 .opt = "dataline=0, default-dataline=0, litemmu-rpm-on=0"
				},
				{.name = J5_HWI_LITEMMU_SPACC,
				 .base = J5_LITEMMU_SPACC_BASE,
				 .len = J5_LITEMMU_SPACC_SIZE,
				 .irq = 0,
				 .opt = "dataline=0, default-dataline=0, litemmu-rpm-on=0"
				},
		};
		for (i = 0; i < NUM_ELTS(litemmu_dev); i++) {
			HWIATTR_LITEMMU_SET_LOCATION(&litemmu_attr,
									litemmu_dev[i].base,
									litemmu_dev[i].len,
									0,
									hwi_find_as(litemmu_dev[i].base , 1));

			HWIATTR_LITEMMU_SET_OPTSTR(&litemmu_attr, litemmu_dev[i].opt);
			hwi_off = hwidev_add_litemmu(litemmu_dev[i].name, &litemmu_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == 0);
		}
	}
	/* hwspinlock */
	{
		unsigned i, hwi_off;
		hwiattr_common_t hwspinlock_attr = HWIATTR_COMMON_INITIALIZER;
		dev_info_t hwspinlock_dev[] = {
				{.base = J5_HWSPINLOCK_BASE},
		};
		for (i = 0; i < NUM_ELTS(hwspinlock_dev); i++) {
			HWIATTR_SET_LOCATION(&hwspinlock_attr,
						hwspinlock_dev[i].base,
						J5_HWSPINLOCK_SIZE,
						0,
						hwi_find_as(hwspinlock_dev[i].base , 1));
			hwi_off = hwidev_add(J5_HWI_HWSPINLOCK, hwi_devclass_HWSPINLOCK, HWI_NULL_OFF);
			hwitag_add_common(hwi_off, &hwspinlock_attr);
			ASSERT(hwi_off != HWI_NULL_OFF);
		}
	}
	/* remoteproc */
	{
		unsigned i, hwi_off;
		char *hwi_remoteproc[] = {J5_HWI_REMOTEPROC0, J5_HWI_REMOTEPROC1, J5_HWI_REMOTEPROC2};
		hwiattr_common_t remoteproc_attr = HWIATTR_COMMON_INITIALIZER;
		struct reserve_mem {
			uint64_t start;
			uint32_t length;
		};
		struct reserve_mem rmem[] = {
			{0, 0},
			{0x90400000, 0x04000000},
			{0xA0400000, 0x04000000}
		};

		HWIATTR_SET_NUM_IRQ(&remoteproc_attr, 1);
		for(i = 0; i < NUM_ELTS(hwi_remoteproc); i++) {
			hwi_off = hwidev_add(hwi_remoteproc[i], hwi_devclass_REMOTEPROC, HWI_NULL_OFF);
			hwitag_add_location(hwi_off, rmem[i].start, rmem[i].length, 0, 0);
			hwitag_add_common(hwi_off, &remoteproc_attr);
			ASSERT(hwi_off != HWI_NULL_OFF);
			hwitag_set_ivec(hwi_off, 0, J5_INTCSYS_REMOTEPROC);
		}
	}
#if 0
	/* MIPI Host */
	{
		unsigned i, hwi_off;
		unsigned hwi_bus_internal = 0;

		hwiattr_vio_t mipi_host_attr = HWIATTR_VIO_T_INITIALIZER;

		struct hwi_inputclk mipi_host_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_IRQ(&mipi_host_attr, 1);
		HWIATTR_VIO_SET_NUM_CLK(&mipi_host_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_MIPI_HOST_BASE, .irq = X2_INTCSYS_MIPIHOST},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&mipi_host_attr, dev[i].base,
					X2_MIPI_HOST_SIZE, 0, hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_MIPI_HOST, &mipi_host_attr,
					hwi_bus_internal);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &mipi_host_clk);
			hwitag_set_ivec(hwi_off, 0, dev[i].irq);
		}
	}

	/* MIPI Dev */
	{
		unsigned i, hwi_off;

		hwiattr_vio_t mipi_dev_attr = HWIATTR_VIO_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		struct hwi_inputclk mipi_dev_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_IRQ(&mipi_dev_attr, 1);
		HWIATTR_VIO_SET_NUM_CLK(&mipi_dev_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_MIPI_DEV_BASE, .irq = X2_INTCSYS_MIPIDEV},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&mipi_dev_attr, dev[i].base,
					X2_MIPI_DEV_SIZE, 0, hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_MIPI_DEV, &mipi_dev_attr,
					HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &mipi_dev_clk);
			hwitag_set_ivec(hwi_off, 0, dev[i].irq);
		}
	}

	/* IPS */
	{
		unsigned i, hwi_off;
//		unsigned hwi_bus_internal = 0;
		hwiattr_vio_t ips_attr = HWIATTR_VIO_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		struct hwi_inputclk ips_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_IRQ(&ips_attr, 1);
		HWIATTR_VIO_SET_NUM_CLK(&ips_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_IPS_BASE, .irq = X2_INTCSYS_IPS},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&ips_attr, dev[i].base, X2_IPS_SIZE, 0,
					hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_IPS, &ips_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &ips_clk);
			hwitag_set_ivec(hwi_off, 0, dev[i].irq);
		}
	}

	/* SIF */
	{
		unsigned i, hwi_off;

		hwiattr_vio_t sif_attr = HWIATTR_VIO_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		struct hwi_inputclk sif_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_CLK(&sif_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_SIF_BASE, .irq = 0},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&sif_attr, dev[i].base, X2_SIF_SIZE, 0,
					hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_SIF, &sif_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &sif_clk);
		}
	}

	/* IPU */
	{
		unsigned i, hwi_off;

		hwiattr_vio_t ipu_attr = HWIATTR_VIO_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		struct hwi_inputclk ipu_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_CLK(&ipu_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_IPU_BASE, .irq = 0},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&ipu_attr, dev[i].base, X2_IPU_SIZE, 0,
					hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_IPU, &ipu_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &ipu_clk);
		}
	}

	/* ISP */
	{
		unsigned i, hwi_off;

		hwiattr_vio_t isp_attr = HWIATTR_VIO_T_INITIALIZER;
		/* .clk is used as bus_clk_rate*/
		struct hwi_inputclk isp_clk = {.clk = 24000000, .div = 1};

		HWIATTR_VIO_SET_NUM_CLK(&isp_attr, 1);

		dev_info_t dev[] = {
			{.base = X2_ISP_BASE, .irq = 0},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_VIO_SET_LOCATION(&isp_attr, dev[i].base, X2_ISP_SIZE, 0,
					hwi_find_as(dev[i].base, 1));
			hwi_off = hwidev_add_vio(X2_HWI_ISP, &isp_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &isp_clk);
		}
	}
	#endif
}
#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
