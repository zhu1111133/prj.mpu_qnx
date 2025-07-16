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

struct hobot_board_info {
	char* code;
	char* soc_name;
	char* hw_name;
	char* pcie_mode;
	char* version;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_board_info board_of_id[] = {
	/* J6E Midtrim */
	{"0x42", "J6E", "MPC4", "rc", "A"},
	{"0x44", "J6E", "MPC4", "rc", "A"},
	{"0x45", "J6E", "MPC4", "rc", "A"},
	{"0x46", "J6E", "MPC4", "rc", "A"},
	{"0x47", "J6E", "MPC4", "rc", "A"},
	{"0x4C", "J6E", "MPC4", "rc", "B"},
	{"0x4D", "J6E", "MPC4", "rc", "B"},
};

#define J6X_BOOT_FLAGS_BASE 0xa0000000U
#define J6X_BOOT_FLAGS_ADC_CH0 0x214U
#define J6X_BOOT_FLAGS_ADC_CH1 0x218U
#define VAL_TO_CHAR(v) (((v) >= (uint8_t)0 && (v) <= (uint8_t)15) ? ((v) < (uint8_t)10 ? '0' + (v) : 'A' + ((v) - (uint8_t)10)) : '?')

#define CPUSYS0_CFG_BASE 0x30080000U
#define CGM_CORE_CFG 0x20U
#define CGM_CORE_MASK 0x7U
#define CGM_CORE_EN_BIT (1U << 15U)

/*
 * Calculate the core frequency (in MHz).
 *
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_04
uint32_t aarch64_cpuspeed(void)
{
	uint8_t ch0, ch1;
	char boardid[8];
	uint32_t arrsize = (uint32_t)(sizeof(board_of_id) / sizeof((board_of_id)[0]));
	uint32_t i;
	char *soc_name = "";
	uint32_t freq_MHZ = 0;
	uint32_t cgm_core_cfg = 0;
	uint32_t cgm_core = 0;

	cgm_core_cfg = in32(CPUSYS0_CFG_BASE + CGM_CORE_CFG);

	if ((CGM_CORE_EN_BIT & cgm_core_cfg) != 0U) {
		cgm_core = cgm_core_cfg & CGM_CORE_MASK;
	}

	switch (cgm_core) {
	case 0:
		freq_MHZ = 26;
		break;
	case 1:
	case 2:
		freq_MHZ = 1500;
		break;
	case 3:
		freq_MHZ = 1800;
		break;
	case 4:
		freq_MHZ = 2000;
		break;
	default:
		freq_MHZ = 1500;
		break;
	}

	ch0 = in8(J6X_BOOT_FLAGS_BASE + J6X_BOOT_FLAGS_ADC_CH0);
	ch1 = in8(J6X_BOOT_FLAGS_BASE + J6X_BOOT_FLAGS_ADC_CH1);

	boardid[0] = '0';
	boardid[1] = 'x';
	boardid[2] = VAL_TO_CHAR(ch0);
	boardid[3] = VAL_TO_CHAR(ch1);
	boardid[4] = '\0';

	for (i = 0U; i < arrsize; i++) {
		if (strcmp(board_of_id[i].code, boardid) == 0) {
			soc_name = board_of_id[i].soc_name;
			break;
		}
	}

	kprintf("boardid:%s, soc_name:%s, cpu_freq:%dMHz\n", boardid, soc_name, freq_MHZ);

	return freq_MHZ;
}
