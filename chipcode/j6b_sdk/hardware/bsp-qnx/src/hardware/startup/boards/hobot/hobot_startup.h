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

#ifndef __HOBOT_STARTUP_H_INCLUDED
#define __HOBOT_STARTUP_H_INCLUDED

/* Options flags */
#define HORIZON_WDT_ENABLE               (1U << 0)
#define HORIZON_WDT_USE_DEFAULT          (0xFFFFFFFFU)

#define CLUSTERS_NUM_MAX    8
#define MPIDR_CLUSTER_ID(x) (((x) >> 8) & 0xFF)
#define MIDR_CPU_ID(x)      (((x) >> 4) & 0xFFF)
#define MIDR_CPU_A53_ID     0xD03
#define MIDR_CPU_A57_ID     0xD07

void horizon_wdt_enable(const uint32_t timeout_value);
void init_board(void);
//void init_raminfo(void);
//void init_intrinfo(void);
//void init_hwinfo(void);

//uint32_t cpu_freq_get(uint32_t midr_cpu_id);
//void power_domain_on(uint8_t domain, uint8_t irq_bit, uint8_t pwroncr_bit);

//void init_pcie(void);

extern char *hobot_machine_string;
//extern unsigned long cpu_freq;
extern void init_board_early(void);

#endif //__HOBOT_STARTUP_H_INCLUDED
