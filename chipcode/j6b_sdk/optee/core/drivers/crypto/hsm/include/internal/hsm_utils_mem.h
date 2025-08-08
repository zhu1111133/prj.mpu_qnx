// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018, Linaro Limited
 */
/**
 * @file hb_km_pta.h
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#ifndef __HSM_UTILS_MEM_H__
#define __HSM_UTILS_MEM_H__

#include <kernel/user_access.h>
#include <crypto/crypto.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/cache.h>

#define HSM_MEM_TYPE_NORMAL      0      /* Normal allocation */
#define HSM_MEM_TYPE_ZEROED 	 BIT(0) /* Buffer filled with 0's */
#define HSM_MEM_TYPE_ALIGN	     BIT(1) /* Address and size aligned on a cache line */


void hsm_mem_free(void *ptr);
void *hsm_mem_alloc(size_t size, uint8_t type);
uint32_t hsm_mem_virt2phy(void *va);
uint32_t hsm_mem_bit32_trans(void *vaddr);
void reverse_byte_array(uint8_t *in, uint8_t *out, uint32_t byte_len);
TEE_Result hsm_mem_check_dma_addr(paddr_t addr1, paddr_t addr2);
#endif /* __HSM_UTILS_MEM_H__ */
