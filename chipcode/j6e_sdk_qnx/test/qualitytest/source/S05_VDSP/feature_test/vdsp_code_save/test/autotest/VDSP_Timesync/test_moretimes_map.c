#include <xtensa/xtutil.h>
#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/xos.h>
#include <string.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_time_sync.h"

uint64_t test_hb_vdsp_mmu_map_flow_func(uint64_t *param_map)
{
	uint64_t *ptr = (uint64_t *)param_map[0];
	if (!ptr) {
        DSP_INFO("Error: param_map[0] is NULL.\n");
        return 0;
    }
	DSP_INFO("%s: param_map 0x%llx.\n", __func__, param_map[0]);
	memset(ptr, 0xff, 0x1000);
	return 0;
} 

uint64_t test_hb_vdsp_mmu_map_4kb1(uint64_t *param_map)
{
    uint64_t *ptr = (uint64_t *)param_map[0];
	if (!ptr) {
        DSP_INFO("Error: param_map[0] is NULL.\n");
        return 0;
    }
    memset(ptr, 0xff, 0x2000);
    DSP_INFO("%s: param_map 0x%x.\n", __func__, param_map[0]);
    return 0;
}

uint64_t test_hb_vdsp_mmu_map_deviation_repeat(uint64_t *param_map)
{
    uint64_t *ptr = (uint64_t *)param_map[0];
	uint64_t *ptr1 = (uint64_t *)param_map[1];
	uint64_t *ptr2 = (uint64_t *)param_map[2];
	uintptr_t addr = (uintptr_t)param_map[0];
	uintptr_t addr1 = (uintptr_t)param_map[1];
	uintptr_t addr2 = (uintptr_t)param_map[2];
    memset(ptr, 0xff, 0x1000);
	memset(ptr1, 0xff, 0x1000);
	memset(ptr2, 0xff, 0x1000);
	if (((addr1 - addr) == 0x1000) && ((addr2 - addr1) == 0x1000))
	{
		DSP_INFO("test_hb_vdsp_mmu_map_deviation_repeat test pass\n");
	}
	else
	{
		DSP_ERR("test_hb_vdsp_mmu_map_deviation_repeat test error\n");
	}
    DSP_INFO("%s: param_map 0x%x 0x%x 0x%x.\n", __func__, param_map[0], param_map[1], param_map[2]);

    return 0;
}