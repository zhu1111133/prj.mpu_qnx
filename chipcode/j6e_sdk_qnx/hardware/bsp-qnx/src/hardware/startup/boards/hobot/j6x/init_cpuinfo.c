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
	/* J6M EVM */
	{"0x30", "J6M", "EVM", "ep", "V1.0"},
	{"0x39", "J6M", "EVM", "rc", "V1.0"},
	/* J6E EVM */
	{"0x3A", "J6E", "EVM", "rc", "V1.0"},
	{"0x3B", "J6E", "EVM", "ep", "V1.0"},
	/* J6E Matrix */
	{"0x40", "J6E", "Matrix", "rc", "V1.0"},
	{"0x41", "J6E", "Matrix", "ep", "V1.0"},
	{"0x42", "J6E", "Matrix", "rc", "V1.1"},
	{"0x43", "J6E", "Matrix", "ep", "V1.1"},
	/* J6E Matrix B*/
	{"0x44", "J6E", "Matrix", "rc", "V2.0"},
	{"0x45", "J6E", "Matrix", "ep", "V2.0"},
	/* J6M Matrix */
	{"0x48", "J6M", "Matrix", "rc", "V1.0"},
	{"0x49", "J6M", "Matrix", "ep", "V1.0"},
	{"0x4A", "J6M", "Matrix", "rc", "V1.1"},
	{"0x4B", "J6M", "Matrix", "ep", "V1.1"},
	/* J6M Matrix B*/
	{"0x4C", "J6M", "Matrix", "rc", "V2.0"},
	{"0x4D", "J6M", "Matrix", "ep", "V2.0"},
	/* J6E/M EMC */
	{"0x50", "J6E", "EMC", "", "V1.0"},
	{"0x51", "J6M", "EMC", "", "V1.0"},
	/* J6M SIP Matrix */
	{"0x60", "J6M", "SIP_Matrix", "rc", "V1.0"},
	{"0x61", "J6M", "SIP_Matrix", "ep", "V1.0"},
	{"0x62", "J6M", "SIP_Matrix", "rc", "V1.1"},
	{"0x63", "J6M", "SIP_Matrix", "ep", "V1.1"},
	{"0x64", "J6M", "SIP_Matrix", "rc", "V2.0"},
	{"0x65", "J6M", "SIP_Matrix", "ep", "V2.0"},
	/* J6E SIP Matrix */
	{"0x68", "J6E", "SIP_Matrix", "rc", "V1.1"},
	{"0x69", "J6E", "SIP_Matrix", "ep", "V1.1"},
	{"0x6A", "J6E", "SIP_Matrix", "rc", "V2.0"},
	{"0x6B", "J6E", "SIP_Matrix", "ep", "V2.0"},
	/* J6M PAC */
	{"0x80", "J6M", "PAC", "", "V1.0"},
	{"0x81", "J6M", "PAC", "", "V1.0"},
	/* J6E SLT */
	{"0x90", "J6E", "SLT", "", "V1.0"},
	/* J6E SIP EMC */
	{"0xA0", "J6E", "SIP_EMC", "", "V1.0"},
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
