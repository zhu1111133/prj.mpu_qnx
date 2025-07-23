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

/*
 * init_board.c
 *  Board specific configuration
 */
#include <string.h>
#include "startup.h"
#include "board.h"
#include "aarch64/hobot_j6b.h"


static int hb_ddr_bank_get(struct mem_region *ram_region)
{
	uint32_t i = 0;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;

	if (ram_region == NULL) {
		return -1;
	}

	for (i = 0; i < MAX_RAM_REGIONS; i++) {
		if (boot_flags_p->ddr_bank[i].size == 0UL)
			break;

		ram_region[i].paddr = boot_flags_p->ddr_bank[i].start;
		ram_region[i].size  = boot_flags_p->ddr_bank[i].size;
		strcpy(ram_region[i].name, "ram_bank");
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS]## violation reason SYSSW_V_VOCF_04
void init_board_early()
{
    ram_rgns[0].paddr = HBT_SDRAM0_BASE;
    ram_rgns[0].size = HBT_SDRAM0_SIZE;
    strncpy(ram_rgns[0].name, "ram0", MEM_REGION_NAME_SIZE);
    // ram_rgns[1].paddr = HBT_SDRAM1_BASE;
    // ram_rgns[1].size = HBT_SDRAM1_SIZE;
    // strncpy(ram_rgns[1].name, "ram1", MEM_REGION_NAME_SIZE);
	hobot_machine_string = "hobot_j6b_fpga";
}

void init_board(void)
{
}
