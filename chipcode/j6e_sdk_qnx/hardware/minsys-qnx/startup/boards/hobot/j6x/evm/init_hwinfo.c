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

#include "startup.h"
#include <hw/hwinfo_private.h>
#include <drvr/hwinfo.h>
#include "board.h"

#include "hobot_board.h"

#include "../hobot_j6e.h"
#include "hw/hwinfo_j6e.h"
#include "aarch64/hobot_j6e.h"

#define PSP_SYSPAGE			lsp.syspage.p


unsigned hwidev_add_gdc(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
	unsigned hwi_off = hwidev_add(device_name, hwi_devclass_GDC, bus_hwi_off);

	if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
		hwitag_add_common(hwi_off, &attr->common);
	}
	return hwi_off;
}

unsigned hwidev_add_cim(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
	unsigned hwi_off = hwidev_add(device_name, hwi_devclass_CIM, bus_hwi_off);

	if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
		hwitag_add_common(hwi_off, &attr->common);
	}
	return hwi_off;
}

unsigned hwidev_add_lpwm(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
    unsigned hwi_off = hwidev_add(device_name, hwi_devclass_LPWM, bus_hwi_off);

    if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
        hwitag_add_common(hwi_off, &attr->common);
    }
    return hwi_off;
}

unsigned hwidev_add_mipihost(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
        unsigned hwi_off = hwidev_add(device_name,
                      hwi_devclass_MIPIHOST,
                      bus_hwi_off);

        if ((hwi_off != HWI_NULL_OFF) && (attr != NULL))
        {
                hwitag_add_common(hwi_off, &attr->common);
#if 0
                unsigned i;
                for (i=0; i < attr->num_clks; i++)
                        hwitag_add_inputclk(hwi_off, 0, 1);
#endif
        }
        return hwi_off;
}

unsigned hwidev_add_mipidphy(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
        unsigned hwi_off = hwidev_add(device_name,
                      hwi_devclass_MIPIDPHY,
                      bus_hwi_off);

        if ((hwi_off != HWI_NULL_OFF) && (attr != NULL))
        {
                hwitag_add_common(hwi_off, &attr->common);
#if 0
                unsigned i;
                for (i=0; i < attr->num_clks; i++)
                        hwitag_add_inputclk(hwi_off, 0, 1);
#endif
        }
        return hwi_off;
}


void init_hwinfo(void)
{
#if 0
    /* uart0-3 */
    {
        unsigned i, hwi_off;
        char name[6] = {0};

        memcpy(name, "uart", 4);

        hwiattr_uart_t uart_attr = HWIATTR_UART_T_INITIALIZER;
        /* All the UARTs operate from a fixed functional clock of 200 MHz */

        struct hwi_inputclk uart_clk = {.clk = 200000000, .div = 16};

        /* each UART has an interrupt */
        HWIATTR_UART_SET_NUM_IRQ(&uart_attr, 1);
        HWIATTR_UART_SET_NUM_CLK(&uart_attr, 1);

        dev_info_t uart_dev[] = {
                { .base = HOBOT_J6X_UART0_BASE, .irq = HOBOT_J6X_UART0_IRQ },
                { .base = HOBOT_J6X_UART1_BASE, .irq = HOBOT_J6X_UART1_IRQ },
                { .base = HOBOT_J6X_UART2_BASE, .irq = HOBOT_J6X_UART2_IRQ },
                { .base = HOBOT_J6X_UART3_BASE, .irq = HOBOT_J6X_UART3_IRQ },
        };

        for (i = 0; i < NUM_ELTS(uart_dev); i++) {
            HWIATTR_UART_SET_LOCATION(&uart_attr, uart_dev[i].base, HOBOT_J6X_UART_SIZE, 0, (uint16_t)hwi_find_as(uart_dev[i].base, 1));
            hwi_off = hwidev_add_uart("uart", &uart_attr, HWI_NULL_OFF);
            ASSERT((hwi_find_unit(hwi_off) == i));
            hwitag_set_inputclk(hwi_off, 0, &uart_clk);
            hwitag_set_ivec(hwi_off, 0, uart_dev[i].irq);
            name[4] =(char)('0' + i);
            hwi_add_synonym(hwi_find_device("uart", i), name);
        }
    }

	/* sdio */
	{
		unsigned i, hwi_off;
		hwiattr_sdio_t sdio_attr = HWIATTR_SDIO_T_INITIALIZER;
		struct hwi_inputclk sdio_clk = { .clk = J6E_SDIO_CLOCK, .div = 1 };

		HWIATTR_SDIO_SET_NUM_IRQ(&sdio_attr, 1);
		HWIATTR_SDIO_SET_NUM_CLK(&sdio_attr, 1);
		HWIATTR_SDIO_SET_DLL(&sdio_attr, "j6e");

		/* TODO: sdio power setting */
//		sd_info_t sd[] = {};

		dev_info_t dev[] = {
			{ .base = J6E_SDIO0_BASE, .irq = J6E_INTCSYS_SD0 },
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
			HWIATTR_SDIO_SET_LOCATION(&sdio_attr, dev[i].base, J6E_SDIO_SIZE, 0,
				hwi_find_as(dev[i].base, 1));
			hwi_off = hwibus_add_sdio(HWI_NULL_OFF, &sdio_attr);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_inputclk(hwi_off, 0, &sdio_clk);
			hwitag_set_avail_ivec(hwi_find_bus(HWI_ITEM_BUS_SDIO, i), -1,
				dev[i].irq);

			hwi_off = hwidev_add(J6E_HWI_SDHI_PWR, hwi_devclass_NONE,
				HWI_NULL_OFF);
			/*
			if(sd[i].pwr_base != 0) {
				hwitag_add_location(hwi_off, sd[i].pwr_base, J6E_GPIO_SIZE, 0,
					hwi_find_as(sd[i].pwr_base, 1));
				hwitag_add_regname(hwi_off, J6E_HWI_SDHI_PWR_REG,
					sd[i].pwr_offset);
				hwitag_add_regname(hwi_off, J6E_HWI_SDHI_PWR_VDD,
				sd[i].pwr_vdd);
				hwitag_add_regname(hwi_off, J6E_HWI_SDHI_PWR_IF, sd[i].pwr_if);
			}
			*/
		}
	}
    /* i2c */
	{
        unsigned i, hwi_off;

        hwiattr_i2c_t i2c_attr = HWIATTR_I2C_T_INITIALIZER;
        /* .clk is used as bus_clk_rate*/
        //struct hwi_inputclk i2c_clk = {.clk = 100000, .div = 1};

        /* each I2C has an interrupt */
        HWIATTR_I2C_SET_NUM_IRQ(&i2c_attr, 1);
        //HWIATTR_I2C_SET_NUM_CLK(&i2c_attr, 1);

        dev_info_t i2c_dev[] = {
            {.base = J6E_I2C0_BASE, .irq = J6E_INTCSYS_I2C0},
            {.base = J6E_I2C1_BASE, .irq = J6E_INTCSYS_I2C1},
            {.base = J6E_I2C2_BASE, .irq = J6E_INTCSYS_I2C2},
            {.base = J6E_I2C3_BASE, .irq = J6E_INTCSYS_I2C3},
            {.base = J6E_I2C4_BASE, .irq = J6E_INTCSYS_I2C4},
            {.base = J6E_I2C5_BASE, .irq = J6E_INTCSYS_I2C5},
        };

        for (i = 0; i < NUM_ELTS(i2c_dev); i++) {
            HWIATTR_I2C_SET_LOCATION(&i2c_attr, i2c_dev[i].base, J6E_I2C_SIZE,
                    0, hwi_find_as(i2c_dev[i].base, 1));
            hwi_off = hwibus_add_i2c(HWI_NULL_OFF, &i2c_attr);
            ASSERT(hwi_find_unit(hwi_off) == i);
            //hwitag_set_inputclk(hwi_off, 0, &i2c_clk);
            hwitag_set_ivec(hwi_off, 0, i2c_dev[i].irq);
        }
    }
	/* gdc */
	{
		unsigned i, hwi_off;
		hwiattr_vio_t gdc_attr = HWIATTR_GDC_T_INITIALIZER;
		HWIATTR_GDC_SET_NUM_IRQ(&gdc_attr, 1);
		dev_info_t gdc_dev[] = {
			{.base = 0x37C80000, .irq = 134 + 32},
		};
		for (i = 0; i < NUM_ELTS(gdc_dev); i++) {
			HWIATTR_GDC_SET_LOCATION(&gdc_attr,
									 gdc_dev[i].base,
									 0x10000,
									 0,
									 hwi_find_as(gdc_dev[i].base , 1));
			hwi_off = hwidev_add_gdc("gdc", &gdc_attr, HWI_NULL_OFF);
			ASSERT(hwi_find_unit(hwi_off) == i);
			hwitag_set_ivec(hwi_off, 0, gdc_dev[i].irq);
		}
	}

	/* irq-router */
	{
		unsigned i, hwi_off;
		hwiattr_irq_router_t irq_router_attr = HWIATTR_IRQROUTER_T_INITIALIZER;

		dev_info_t dev[] = {
				{.base = 0x26C70000}, // idx0, gpusys_router base address
				{.base = 0x28200000}, // idx1, bpusys_router base address
				{.base = 0x33050000}, // idx2, hsisys_router base address
				{.base = 0x35070000}, // idx3, vdspsys_router base address
				{.base = 0x36070000}, // idx4, videosys_router base address
				{.base = 0x37100000}, // idx5, camerasys_router base address
				{.base = 0x39060000}, // idx6, perisys_router base address
				{.base = 0x3B080000}, // idx7, ddr0sys_router base address
				{.base = 0x3D080000}, // idx8, ddr1sys_router base address
				{.base = 0x3F080000}, // idx9, ddr2sys_router base address
				{.base = 0x23150000}, // idx10, mcusys_router base address
				{.base = 0x290F0000}, // idx11, cpusys_router base address
				{.base = 0x2B030000}, // idx12, cmnsys_router base address
				{.base = 0x29070000}, // idx13, mediatopsys_router base address
				{.base = 0x2A2C0000}, // idx14, mediabotsys_router base address
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
				HWIATTR_IRQROUTER_SET_LOCATION(&irq_router_attr, dev[i].base, 0x8000, 0,
						hwi_find_as(dev[i].base, 1));
				hwi_off = hwidev_add("irq_router", hwi_devclass_IRQROUTER, HWI_NULL_OFF);
				ASSERT(hwi_find_unit(hwi_off) == i);
				hwitag_add_common(hwi_off, &irq_router_attr.common);
		}
	}

	/* vrtc */
	{
		unsigned i, j, hwi_off;
		hwiattr_vrtc_t vrtc_attr = HWIATTR_VRTC_T_INITIALIZER;
		struct hwi_inputclk vrtc_clk = {.clk = 32768, .div = 1};
		HWIATTR_VRTC_SET_NUM_IRQ(&vrtc_attr, 1);
		HWIATTR_VRTC_SET_NUM_CLK(&vrtc_attr, 1);

		dev_info_t dev[] = {
				{.base = 0x2a830000, .irq = 284 + 32},
		};

		for (i = 0; i < NUM_ELTS(dev); i++) {
				HWIATTR_VRTC_SET_LOCATION(&vrtc_attr, dev[i].base, 0x1000, 0,
						hwi_find_as(dev[i].base, 1));
				hwi_off = hwidev_add("vrtc", hwi_devclass_VRTC, HWI_NULL_OFF);
				ASSERT(hwi_find_unit(hwi_off) == i);
				hwitag_add_common(hwi_off, &vrtc_attr.common);
				for (j = 0; j < vrtc_attr.num_clks; j++)
					hwitag_add_inputclk(hwi_off, 0, 1);
				hwitag_set_inputclk(hwi_off, 0, &vrtc_clk);
				hwitag_set_ivec(hwi_off, 0, dev[i].irq);
		}
	}
	    /* cim */
    {
            unsigned i, hwi_off;
            hwiattr_vio_t cim_attr = HWIATTR_CIM_T_INITIALIZER;
            HWIATTR_PYM_SET_NUM_IRQ(&cim_attr, 1);
            dev_info_t cim_dev[] = {
                    {.base = J6E_CIM0_BASE, .irq = J6E_INTCSYS_CIM0},
                    {.base = J6E_CIM1_BASE, .irq = J6E_INTCSYS_CIM1},
                    {.base = J6E_CIM4_BASE, .irq = J6E_INTCSYS_CIM4},
            };
            for (i = 0; i < NUM_ELTS(cim_dev); i++) {
                    HWIATTR_PYM_SET_LOCATION(&cim_attr,
                                             cim_dev[i].base,
                                             J6E_CIM_SIZE,
                                             0,
                                             hwi_find_as(cim_dev[i].base , 1));
                    hwi_off = hwidev_add_cim(J6E_HWI_CIM, &cim_attr, HWI_NULL_OFF);
                    ASSERT(hwi_find_unit(hwi_off) == i);
                    //hwitag_set_inputclk(hwi_off, 0, &uart_clk);
                    hwitag_set_ivec(hwi_off, 0, cim_dev[i].irq);
            }
    }
        /* lpwm */
    {
            unsigned i, hwi_off;
            hwiattr_pwm_t lpwm_attr = HWIATTR_PWM_T_INITIALIZER;
            HWIATTR_PWM_SET_NUM_IRQ(&lpwm_attr, 1);
            dev_info_t lpwm_dev[] = {
                    {.base = J6E_LPWM0_BASE, .irq = J6E_INTCSYS_LPWM0},
                    {.base = J6E_LPWM1_BASE, .irq = J6E_INTCSYS_LPWM1},
                    {.base = J6E_LPWM2_BASE, .irq = J6E_INTCSYS_LPWM2},
            };
            for (i = 0; i < NUM_ELTS(lpwm_dev); i++) {
                    HWIATTR_PWM_SET_LOCATION(&lpwm_attr,
                                             lpwm_dev[i].base,
                                             J6E_LPWM_SIZE,
                                             0,
                                             hwi_find_as(lpwm_dev[i].base , 1));
                    hwi_off = hwidev_add_lpwm(J6E_HWI_LPWM, &lpwm_attr, HWI_NULL_OFF);
                    ASSERT(hwi_find_unit(hwi_off) == i);
                    //hwitag_set_inputclk(hwi_off, 0, &uart_clk);
                    hwitag_set_ivec(hwi_off, 0, lpwm_dev[i].irq);
            }
    }
	    /* mipihost */
    {
            unsigned i, hwi_off;
            hwiattr_vio_t mipihost_attr = HWIATTR_MIPIHOST_T_INITIALIZER;
            HWIATTR_MIPIHOST_SET_NUM_IRQ(&mipihost_attr, 1);
            HWIATTR_MIPIHOST_SET_OPTSTR(&mipihost_attr, "hw-mode=1");
            dev_info_t mipihost_dev[] = {
                    {.base = J6E_MIPIHOST0_BASE0, .irq = J6E_INTCSYS_MIPIHOST0},
                    {.base = J6E_MIPIHOST0_BASE1, .irq = J6E_INTCSYS_MIPIHOST0},
                    {.base = J6E_MIPIHOST1_BASE0, .irq = J6E_INTCSYS_MIPIHOST1},
                    {.base = J6E_MIPIHOST1_BASE1, .irq = J6E_INTCSYS_MIPIHOST1},
                    {.base = J6E_MIPIHOST4_BASE0, .irq = J6E_INTCSYS_MIPIHOST4},
                    {.base = J6E_MIPIHOST4_BASE1, .irq = J6E_INTCSYS_MIPIHOST4},
            };
            for (i = 0; i < NUM_ELTS(mipihost_dev); i++) {
                if (i & 0x1) {
                    HWIATTR_MIPIHOST_SET_LOCATION(&mipihost_attr,
                                             mipihost_dev[i].base,
                                             J6E_MIPIHOST_SIZE1,
                                             0,
                                             hwi_find_as(mipihost_dev[i].base , 1));
                } else {
                    HWIATTR_MIPIHOST_SET_LOCATION(&mipihost_attr,
                                             mipihost_dev[i].base,
                                             J6E_MIPIHOST_SIZE0,
                                             0,
                                             hwi_find_as(mipihost_dev[i].base , 1));

                }
                    hwi_off = hwidev_add_mipihost(J6E_HWI_MIPIHOST, &mipihost_attr, HWI_NULL_OFF);
                    ASSERT(hwi_find_unit(hwi_off) == i);
                    //hwitag_set_inputclk(hwi_off, 0, &uart_clk);
                    hwitag_set_ivec(hwi_off, 0, mipihost_dev[i].irq);
            }
    }
	/* mipidphy */
    {
            unsigned i, hwi_off;
            hwiattr_vio_t mipidphy_attr = HWIATTR_MIPIDPHY_T_INITIALIZER;
            HWIATTR_MIPIHOST_SET_OPTSTR(&mipidphy_attr, "outclk=0x43900000");
            dev_info_t mipidphy_dphy[] = {
                    {.base = J6E_MIPIDPHY_BASE },
            };
            for (i = 0; i < NUM_ELTS(mipidphy_dphy); i++) {
                    HWIATTR_MIPIDPHY_SET_LOCATION(&mipidphy_attr,
                                             mipidphy_dphy[i].base,
                                             J6E_MIPIDPHY_SIZE,
                                             0,
                                             hwi_find_as(mipidphy_dphy[i].base , 1));
                    hwi_off = hwidev_add_mipidphy(J6E_HWI_MIPIDPHY, &mipidphy_attr, HWI_NULL_OFF);
                    ASSERT(hwi_find_unit(hwi_off) == i);
                    //hwitag_set_inputclk(hwi_off, 0, &uart_clk);
            }
    }

#endif
}
