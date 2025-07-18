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
#include "aarch64/aarch64_tlb.h"
#include "board.h"
/*
 * Enable/disable the various system controls.
 * This code is hardware dependant and may have to be changed
 * changed by end users.
 */

uint32_t aarch64_midr(void)
{
    return aa64_sr_rd32(midr_el1);
}

uint32_t aarch64_mpidr(void)
{
    return aa64_sr_rd32(mpidr_el1);
}

void board_mmu_enable(void)
{
    uint64_t hobot_tlb[TLB_SIZE] __attribute__ ((aligned(64 * 1024)));

    aarch64_tlb_t board_tlb[] = {
        {
            .start = HOBOT_SDRAM_BASE,
            .len   = HOBOT_STARTUP_SDRAM_SIZE,
            .attr  = (0x4 << 2),
        },
        {
            .start = -1,
            .len   = -1,
            .attr  = 0,
        },
    };
    aarch64_setup_tlb(board_tlb, hobot_tlb);
    aarch64_enable_mmu((uint64_t)hobot_tlb);
}

void board_mmu_disable(void)
{
    aarch64_disable_mmu();
}

void board_alignment_check_enable(void)
{
    aarch64_alignment_check_enable();
}

void board_alignment_check_disable(void)
{
    aarch64_alignment_check_disable();
}

void board_dcache_enable(void)
{
    aarch64_dcache_enable();
}

void board_dcache_disable(void)
{
    aarch64_dcache_disable();
}

void board_icache_enable(void)
{
    aarch64_icache_enable();
}

void board_icache_disable(void)
{
    aarch64_icache_disable();
}

void board_enable_caches(void)
{
    board_icache_enable();
    board_dcache_enable();
}

void board_disable_caches(void)
{
    board_icache_disable();
    board_dcache_disable();
}
