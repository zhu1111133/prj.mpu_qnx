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
        {"0x42", "J6E", "Midtrim", "rc", "A"},
        {"0x44", "J6E", "Midtrim", "rc", "A"},
        {"0x45", "J6E", "Midtrim", "rc", "A"},
        {"0x46", "J6E", "Midtrim", "rc", "A"},
        {"0x47", "J6E", "Midtrim", "rc", "A"},
        {"0x4C", "J6E", "Midtrim", "rc", "B"},
        {"0x4D", "J6E", "Midtrim", "rc", "B"},
        /* J6M Midtrim */
        {"0x4E", "J6M", "Midtrim", "rc", "A"},
        {"0x4F", "J6M", "Midtrim", "rc", "B"},
        {"0x52", "J6M", "Midtrim", "rc", "A"},
        {"0x53", "J6M", "Midtrim", "rc", "B"},
        {"0x54", "J6M", "Midtrim", "rc", "B"},
};

#define J6X_BOOT_FLAGS_BASE 0xa0000000
#define J6X_BOOT_FLAGS_ADC_CH0 0x214
#define J6X_BOOT_FLAGS_ADC_CH1 0x218
#define VAL_TO_CHAR(v) (((v) >= 0 && (v) <= 15) ? ((v) < 10 ? '0' + (v) : 'A' + ((v) - 10)) : '?')

/*
 * Calculate the core frequency (in MHz).
 *
 */
uint32_t aarch64_cpuspeed(void)
{
	uint8_t ch0, ch1;
	char boardid[8];
	int arrsize = (sizeof(board_of_id) / sizeof((board_of_id)[0]));
	int i;
	char *soc_name = "";
	uint32_t freq_MHZ = 0;

	ch0 = in8(J6X_BOOT_FLAGS_BASE + J6X_BOOT_FLAGS_ADC_CH0);
	ch1 = in8(J6X_BOOT_FLAGS_BASE + J6X_BOOT_FLAGS_ADC_CH1);

	boardid[0] = '0';
	boardid[1] = 'x';
	boardid[2] = VAL_TO_CHAR(ch0);
	boardid[3] = VAL_TO_CHAR(ch1);
	boardid[4] = 0;

	for (i = 0; i < arrsize; i++) {
		if (!strcmp(board_of_id[i].code, boardid)) {
			soc_name = board_of_id[i].soc_name;
			break;
		}
	}

	kprintf("boardid:%s, soc_name:%s\n", boardid, soc_name);

	if (!strcmp(soc_name, "J6E")) {
		freq_MHZ = 1500;
	} else if (!strcmp(soc_name, "J6M")) {
		freq_MHZ = 2000;
	} else {
		kprintf("warning: failed to get boardid, set cpuseepd to 1.5GHZ, maybe incorrect!\n");
		freq_MHZ = 1500;
	}

	return freq_MHZ;
}
