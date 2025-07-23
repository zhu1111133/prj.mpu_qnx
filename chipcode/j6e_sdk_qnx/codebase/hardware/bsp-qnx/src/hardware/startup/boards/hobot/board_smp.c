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
#include "aarch64/psci.h"
#include "board.h"

unsigned board_smp_num_cpu(void)
{
    return HOBOT_NUM_CPUS;
}

/*
 * psci calls are supported if the board boots first into the Arm Trusted firmware, which sets up the
 * PSCI lib. When booting without ATF, no support for PSCI is available.
 */
void board_smp_init(struct smp_entry *smp, const unsigned num_cpus)
{
    /* get psci version */
    (void) psci_version();
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]: the third one offer the function and struct 
    smp->send_ipi = (void *)&sendipi_gic_v3_sr;
}

int board_smp_start(const unsigned cpu, void (*start)(void))
{
    int32_t rval = 0;

    if (debug_flag) {
        kprintf("board_smp_start: cpu%d @ %v\n", cpu, start);
    }

    board_mmu_disable();
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS]: ## violation reason SYSSW_V_11.1_01
    rval = psci_cpu_on(cpu, (uint64_t)start, 0);

    if (rval != PSCI_SUCCESS) {
        crash("psci_cpu_on returned %x, cpu: %x\n", rval, cpu);
    }

    return 1;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04
unsigned board_smp_adjust_num(const unsigned cpu)
{
    return cpu;
}
