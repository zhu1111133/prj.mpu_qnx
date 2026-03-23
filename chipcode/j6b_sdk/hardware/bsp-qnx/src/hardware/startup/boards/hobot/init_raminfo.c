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
 * Update syspage RAM section
 */
#include <string.h>
#include <sys/libfdt_private.h>
#include "startup.h"
#include "board.h"

#define FDT_EXTRA_SIZE (0x80000UL)
#define ARRAY_SIZE(x)                   (sizeof(x) / sizeof((x)[0]))

static struct mem_region mem_rsvd[HOBOT_RESERVE_RAM_SIZE];
struct mem_region ram_rgns[MAX_RAM_REGIONS];

static void board_fdt_get_reserved(int node, const char *name, struct mem_region *p_mem_rsv)
{
	static int heap_id = 0;
	const char *status = NULL;
	char *str = NULL;
	uint32_t name_len = 0;

	fdt_get_str(fdt, node, "status", &status);
	if ((status != NULL) && (strcmp(status, "disabled") == 0)) {
		// kprintf("status of %s is disabled\n", p_mem_region_rsv->name);
		return;
	}

	if (fdt_get_reg64_cells(fdt, node, 0, 1, &p_mem_rsv[heap_id].paddr,
						&p_mem_rsv[heap_id].size, 2, 2) >= 0) {
		str = strchr(name, (int)'@');
		if (str != NULL) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			name_len = (uint32_t)(str - name);
		} else {
			name_len = MEM_REGION_NAME_SIZE - 1;
		}

		strncpy(p_mem_rsv[heap_id].name, name, name_len);
		heap_id++;
	}
}

static int board_fdt_reserved_prepare(void)
{
	int32_t fdt_offset = 0;
	int32_t child = 0;
	const char *child_name = NULL;
	struct mem_region *p_mem_rsv = &mem_rsvd[0];

	memset(p_mem_rsv, 0, sizeof(struct mem_region) * HOBOT_RESERVE_RAM_SIZE);

	fdt_offset = fdt_node_offset_by_nodename(fdt, -1, "reserved-memory");
	if (fdt_offset < 0) {
		kprintf("Can't find %s in fdt\n", "reserved-memory");
		return 0;
	}

	fdt_for_each_subnode((child), (fdt), (fdt_offset)) {
		child_name = fdt_get_name(fdt, child, NULL);
		if (child_name == NULL) {
			continue;
		}

		board_fdt_get_reserved(child, child_name, p_mem_rsv);
	}

	init_raminfo_fdt();

	return 0;
}

void init_raminfo(void)
{
	int i = 0;

#ifdef  HOBOT_RESERVE_RAM
	for (i = 0; i < (int)(sizeof(ram_rgns) / sizeof(*ram_rgns)); i++) {
		if (ram_rgns[i].size == 0U)
			break;

		kprintf("Add mem region addr:0x%L, size:0x%L\n", ram_rgns[i].paddr, ram_rgns[i].size);

		add_ram(ram_rgns[i].paddr, ram_rgns[i].size);
	}
#if 0
	/*Add sram region*/
	as_add_containing(SRAM_START_ADDR, SRAM_START_ADDR + SRAM_SIZE - 1U, AS_ATTR_RAM, "sram", "memory");

	/*Add vdsp tcm region*/
	as_add_containing(VDSP_TCM_ADDR, VDSP_TCM_ADDR + VDSP_TCM_SIZE - 1U, AS_ATTR_RAM, "vdsp_tcm", "memory");
#endif
	/* Get reserved memory from fdt */
	board_fdt_reserved_prepare();

	/* reserved memory */
	struct mem_region *rsv = NULL;
	for (i = 0; i < (int)ARRAY_SIZE(mem_rsvd) ; i++) {
		rsv = &mem_rsvd[i];
		if (rsv->size == 0U) break;

		kprintf("Reserve mem:%d, paddr:0x%x, size:0x%x, name:%s\n", i, rsv->paddr, rsv->size, rsv->name);
		alloc_ram(rsv->paddr, rsv->size, 4096);
		as_add_containing(rsv->paddr, rsv->paddr + rsv->size - 1U, AS_ATTR_DEV, rsv->name, "ram");
	}

	/* fdt memory */
	alloc_ram(fdt_paddr, fdt_size + FDT_EXTRA_SIZE, 4096);
	as_add_containing(fdt_paddr, fdt_paddr + fdt_size + FDT_EXTRA_SIZE - 1U, AS_ATTR_DEV, "fdt", "ram");
	memset((void*)(fdt_paddr + fdt_size), 0, FDT_EXTRA_SIZE);
	fdt_size += FDT_EXTRA_SIZE;
#endif
}
