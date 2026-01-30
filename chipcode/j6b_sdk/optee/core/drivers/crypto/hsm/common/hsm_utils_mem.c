// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018-2019, Linaro Limited
 * Copyright (c) 2020, Arm Limited.
 * Copyright (c) 2020, Open Mobile Platform LLC
 */
/**
 * @file hb_km_format.c
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_defines.h>
#include <tee/tee_obj.h>
#include <utee_defines.h>
#include <kernel/mutex.h>
#include <kernel/cache_helpers.h>
#include "hsm_utils_mem.h"

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/*
 * Allocate an area of given size in bytes. Add the memory allocator
 * information in the newly allocated area.
 *
 * @size   Size in bytes to allocate
 * @type   Type of area to allocate (refer to MEM_TYPE_*)
 */
void *hsm_mem_alloc(size_t size, uint8_t type)
{
	void *ptr = NULL;
	size_t alloc_size = size;
	size_t cacheline_size;

	DMSG("alloc %zu bytes of type %" PRIu8, size, type);

	if (type & HSM_MEM_TYPE_ALIGN) {
		cacheline_size = (size_t)dcache_get_line_size();
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		ptr = memalign(cacheline_size, alloc_size);
	} else {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		ptr = malloc(alloc_size);
	}

	if (ptr == NULL) {
		EMSG("alloc Error - NULL");
		return NULL;
	}

	if (type & HSM_MEM_TYPE_ZEROED)
		memset(ptr, 0, alloc_size);

	DMSG("alloc returned %p", ptr);
	return ptr;
}

void hsm_mem_free(void *ptr)
{
	if (ptr != NULL) {
		DMSG("free %p", ptr);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(ptr);
	}
}
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hsm_mem_virt2phy(void *va)
{
	paddr_t  phy_addr = 0;
	uint32_t hsm_addr = 0;
	if (va == NULL) 
	{
		EMSG("va=NULL fail");
		return 0;
	}

	phy_addr = virt_to_phys(va);
	if(phy_addr == (paddr_t)0)
	{
		DMSG("fail!");
		return 0;
	}

	if ((phy_addr>>32) & 0xffffffff)
	{
		EMSG("need litemmu!");
		return 0;
	}
	hsm_addr = (uint32_t)phy_addr;
	DMSG("va=0x%x;pa=0x%x;hsm=0x%x!",va,phy_addr,hsm_addr);
	return hsm_addr;
}

uint32_t hsm_mem_bit32_trans(void *vaddr)
{
	uint32_t va_addr_bit32 = 0;

	if (vaddr == NULL) 
	{
		EMSG("vaddr=NULL fail");
		return 0;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (((vaddr_t)vaddr>>32) & 0xffffffff)
	{
		EMSG("addr must be smaller than 4G!");
		return 0;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	va_addr_bit32 = (uint32_t)(vaddr_t)vaddr;
	DMSG("vaddr=0x%x;bit32_addr=0x%x!",vaddr,va_addr_bit32);

	return va_addr_bit32;
}

void reverse_byte_array(uint8_t *in, uint8_t *out, uint32_t byte_len)
{
    uint32_t idx, round = byte_len >> 1;
    uint8_t tmp;

    for (idx = 0; idx < round; idx++) {
        tmp = in[idx];
        out[idx] = in[byte_len - 1U - idx];
        out[byte_len - 1U - idx] = tmp;
    }

    if ((0U != (byte_len & 0x1U)) && (in != out)) {
        out[round] = in[round];
    }
    else {
		;
	}
}

TEE_Result hsm_mem_check_dma_addr(paddr_t addr1, paddr_t addr2)
{
	if ((addr1 % 4U) != 0U || (addr2 % 4U) != 0U) {
		EMSG("check dma addr fail addr1 0x%lx addr2 0x%lx", addr1, addr2);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	return TEE_SUCCESS;
}

