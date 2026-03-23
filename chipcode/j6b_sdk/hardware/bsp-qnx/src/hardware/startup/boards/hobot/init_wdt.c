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
#include "board.h"

#define BIT(x)                           (1U << (x))

#define WDT_CR_RMOD_BIT                  (1)
#define WDT_CR_WDT_EN                    (BIT(0))
#define WDT_CRR_KEY_RESTART              (0x76)

#define WWDT_CLK_FREQ                    (26000000U)
#define WWDT_MIN_TOP                     (1U)
#define WWDT_MAX_TOP                     (16U)

static uint32_t wdt_top_to_ms(const uint32_t top)
{
    uint32_t val = 0;
    /*
     * There are 16 possible timeout values in 0..15 where the number of
     * cycles is 2 ^ (16 + i) and the watchdog counts down.
     * counter/rate *1000 = mseconds
     */
    val = (uint32_t)((1UL << (WWDT_MAX_TOP + top)) / (WWDT_CLK_FREQ / 1000U));
    return val;
}

void horizon_wdt_enable(const uint32_t timeout_value)
{
    uint32_t val = 0;
    uint32_t i = 0;

    /* Set response mode as countdown mode that first timeout to do reset. */
    val = in32(J6X_WWDT0_BASE + WDT_REG_CR);
    val &= ~BIT(WDT_CR_RMOD_BIT);
    out32(J6X_WWDT0_BASE + WDT_REG_CR, val);

    /* Iterate over the timeout values until we find the closest match.
     * We always look for >=. */
    for (i = WWDT_MIN_TOP; i <= WWDT_MAX_TOP; i++) {
        if (wdt_top_to_ms(i) >= timeout_value) {
            val = i;
            break;
        }
    }

    /* val == 0, means max timeout */
    if (val == WWDT_MAX_TOP) {
        val = 0;
    }
    out32(J6X_WWDT0_BASE + WDT_REG_TORR, val);

    /* Restart the counter */
    out32(J6X_WWDT0_BASE + WDT_REG_CRR, WDT_CRR_KEY_RESTART);

    /* Enable watchdog */
    val = in32(J6X_WWDT0_BASE + WDT_REG_CR);
    val |= WDT_CR_WDT_EN;
    out32(J6X_WWDT0_BASE + WDT_REG_CR, val);
}
