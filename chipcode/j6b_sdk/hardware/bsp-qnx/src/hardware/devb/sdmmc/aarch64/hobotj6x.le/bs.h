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

#ifndef _BS_H_INCLUDED
#define _BS_H_INCLUDED

// Add new chipset externs here
#define SDIO_HC_SDHCI


#define sdhci_in8       (hobot_in8)
#define sdhci_in16      (hobot_in16)
#define sdhci_out8      (hobot_out8)
#define sdhci_out16     (hobot_out16)

#define REG_OFFSET_IN_BITS(reg)     (((reg) << 3) & 0x18ul)

static inline uint8_t __attribute__((__unused__))
hobot_in8(uintptr_t const __addr)
{
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    const uint32_t  val = *(volatile uint32_t *)(__addr & ~3ul);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    const uint8_t  byteval = (uint8_t)((val >> REG_OFFSET_IN_BITS(__addr)) & 0xffu);
    return(byteval);
}

static inline uint16_t __attribute__((__unused__))
hobot_in16(uintptr_t const __addr)
{
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    const uint32_t  __val = *(volatile uint32_t *)(__addr & ~3ul);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    const uint16_t  __word = (uint16_t)((__val >> REG_OFFSET_IN_BITS(__addr)) & 0xffffu);
    return(__word);
}

static inline void __attribute__((__unused__))
hobot_out8(uintptr_t const __addr, const uint8_t __data) {
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    const uint32_t    __oldval = *(volatile uint32_t *)(__addr & ~3ul);
    const uint32_t    __byte_shift = (uint32_t)REG_OFFSET_IN_BITS(__addr);
    //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
    const uint32_t    __mask = 0xffu << __byte_shift;
    const uint32_t    __newval = (__oldval & ~__mask) | (__data << __byte_shift);

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    *(volatile uint32_t *)(__addr & ~3ul) = (__newval);
}

static inline void __attribute__((__unused__))
hobot_out16(uintptr_t const __addr, const uint16_t __data) {
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    const uint32_t    __oldval = *(volatile uint32_t *)(__addr & ~3ul);
    const uint32_t    __word_shift = (uint32_t)REG_OFFSET_IN_BITS(__addr);
    //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
    const uint32_t    __mask = 0xffffu << __word_shift;
    const uint32_t    __newval = (__oldval & ~__mask) | (__data << __word_shift);

    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
    *(volatile uint32_t *)(__addr & ~3ul) = (__newval);
}

struct _sdio_hc;

/* Structure describing board specific configuration */
typedef struct _hobot_ext {
    int     (*timing)(struct _sdio_hc *, uint32_t);
} hobot_ext_t;

#endif
