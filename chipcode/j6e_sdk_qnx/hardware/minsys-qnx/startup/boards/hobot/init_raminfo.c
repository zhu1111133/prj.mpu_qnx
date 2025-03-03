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
#include "startup.h"
#include "board.h"
#include "hobot_j6e.h"

struct mem_region ram_rgns[MAX_RAM_REGIONS];
struct mem_region carveout_rgns[MAX_CARVEOUT_REGIONS];

//判断在只使用低4G内存情况下，留给ion的内存区间
int carveout_memory_check_valid(int region_id)
{
	struct mem_region *p_ion = &carveout_rgns[region_id];
	uint64_t start = p_ion->paddr;
	uint64_t end = p_ion->paddr + p_ion->size - 1;
	uint64_t rsv_start = 0;
	uint64_t rsv_end = 0;
	uint32_t i = 0;

	if (p_ion->size == 0) {
		return 0;
	}

	for (i = 0; i < HOBOT_RESERVE_RAM_SIZE; i++) {
		if (mem_rsvd[i].size == 0) {
			continue;
		}
		rsv_start = mem_rsvd[i].paddr;
		rsv_end = mem_rsvd[i].paddr + mem_rsvd[i].size - 1;
		if ((start >= rsv_start && start <= rsv_end) || (end >= rsv_start && end <= rsv_end)) {
			kprintf("[ERROR]: ion belongs [0x%l, 0x%l], conflicts with mem [0x%l, 0x%l]\n", start, end, rsv_start, rsv_end);
			return 1;
		}
	}

	for (i = 0; i < sizeof(carveout_rgns) / sizeof(struct mem_region); i++) {
		if ((carveout_rgns[i].size == 0) || (i == region_id)) {
			continue;
		}
		rsv_start = carveout_rgns[i].paddr;
		rsv_end = carveout_rgns[i].paddr + carveout_rgns[i].size - 1;
		if ((start >= rsv_start && start <= rsv_end) || (end >= rsv_start && end <= rsv_end)) {
			kprintf("[ERROR]: ion belongs [0x%l, 0x%l], conflicts with other ion [0x%l, 0x%l]\n", start, end, rsv_start, rsv_end);
			return 1;
		}
	}

	return 0;
}

void alloc_carveout_memory(unsigned mem, paddr_t addr, size_t size, char *name) {
	alloc_ram(addr, size, 1);
	//hwi_add_device(HWI_ITEM_BUS_UNKNOWN, HWI_ITEM_DEVCLASS_DMA, "misc", 0);
	//hwi_add_location(addr, size, 0, hwi_find_as(addr, 0));
	//as_add_containing(addr, addr + size - 1, AS_ATTR_RAM, name, "memory");
	as_add(addr, addr + size - 1, AS_ATTR_RAM, name, mem);
}

void init_raminfo(void)
{
    int i = 0;
    unsigned mem;

//     add_ram(HOBOT_SDRAM_BASE, HOBOT_STARTUP_SDRAM_SIZE);

#ifdef  HOBOT_RESERVE_RAM
	for (i = 0; i < sizeof(ram_rgns) / sizeof(*ram_rgns); i++) {
		if (ram_rgns[i].size == 0)
			break;
		kprintf("Add mem region addr:0x%L, size:0x%L\n", ram_rgns[i].paddr, ram_rgns[i].size);
		//if (i == 0) {
			add_ram(ram_rgns[i].paddr, ram_rgns[i].size);
		//} else {
		//	as_add_containing(ram_rgns[i].paddr, ram_rgns[i].paddr + ram_rgns[i].size - 1, AS_ATTR_RAM, ram_rgns[i].name, "ram");
			//as_add(ram_rgns[i].paddr, ram_rgns[i].size, AS_ATTR_RAM, "above4G", as_find(AS_NULL_OFF, "memory", NULL));
		//}
	}

	/*Add sram region*/
	as_add_containing(SRAM_START_ADDR, SRAM_START_ADDR + SRAM_SIZE - 1, AS_ATTR_RAM, "sram", "memory");

    struct mem_region *rsv = NULL;
    for (int i = 0; i < HOBOT_RESERVE_RAM_SIZE ; i++) {
        rsv = &mem_rsvd[i];
        if (rsv->size == 0) break;

        kprintf("Reserve mem:%d, paddr:0x%x, size:0x%x, name:%s\n", i, rsv->paddr, rsv->size, rsv->name);
        alloc_ram(rsv->paddr, rsv->size, 4096);
        as_add_containing(rsv->paddr, rsv->paddr + rsv->size - 1, AS_ATTR_DEV, rsv->name, "ram");
    }

	/* FIXME: how to set fdt memory to readonly? */
	alloc_ram(fdt_paddr, fdt_size, 4096);
	as_add_containing(fdt_paddr, fdt_paddr + fdt_size - 1, AS_ATTR_DEV, "fdt", "ram");

	mem = as_find(AS_NULL_OFF, "memory", NULL);
	for (i = 0; i < MAX_CARVEOUT_REGIONS; i++) {
		if (carveout_rgns[i].size == 0) {
			continue;
		}
		kprintf("ION reserve mem:%s, paddr:0x%l, size:0x%l\n", carveout_rgns[i].name, carveout_rgns[i].paddr, carveout_rgns[i].size);
		if (carveout_memory_check_valid(i)) {
			return;
		}
		alloc_carveout_memory(mem, carveout_rgns[i].paddr, carveout_rgns[i].size, carveout_rgns[i].name);
	}
#endif
}
