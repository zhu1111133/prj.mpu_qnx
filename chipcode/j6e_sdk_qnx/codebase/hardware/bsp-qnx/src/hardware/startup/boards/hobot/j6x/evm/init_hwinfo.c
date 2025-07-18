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

void init_hwinfo(void)
{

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
}
