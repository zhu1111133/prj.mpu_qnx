/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hobot_smmu_mem.c
 *
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E08C02-00027}
 */

#include <debugfs.h>

#include "osal.h"
#include "genalloc.h"
#include "sizes.h"
#include <ion_client.h>
#include <arm-smmu-v3.h>
#include <ion.h>

#define HOBOT_SMMU_MEMORY_TOTAL_SIZE	0x8000000UL
#define HOBOT_SMMU_QUEUE_MEMORY_SIZE	0x4000000UL

struct smmu_mgr {
	struct gen_pool *pool;
	phys_addr_t phys_base;
	size_t size;
	void *vaddr_base;
	osal_spinlock_t mem_lock;
};

static struct smmu_mgr *g_smmu_mem_mgr = NULL;
static struct smmu_mgr *g_smmu_mem_mgr_queue = NULL;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_smmu_mem_mgr_init(int32_t flags)
{
	int32_t ret = 0;
	void *ptr;
	uint64_t phys;
    size_t size;
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		size = HOBOT_SMMU_QUEUE_MEMORY_SIZE;
	} else {
		size = HOBOT_SMMU_MEMORY_TOTAL_SIZE;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	smmu_mem_mgr = osal_kzalloc(sizeof(struct smmu_mgr), OSAL_KMALLOC_KERNEL);
	if (smmu_mem_mgr == NULL) {
		osal_pr_err("%s(%d): alloc smmu memory manager memory failed\n", __func__, __LINE__);
		return -ENOMEM;
	}

#if 1
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ptr = mmap(NULL, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_ANON | MAP_PHYS | MAP_SHARED, NOFD, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	if (ptr == MAP_FAILED) {
		osal_pr_err("mmap failed, %s\n", strerror(errno));
		osal_kfree(smmu_mem_mgr);
		return -ENOMEM;
	}

	ret = mem_offset64((void *)ptr, NOFD, 1, (off64_t *)&phys, NULL);
	if (ret != 0) {
		ret = errno;
		munmap((void *)ptr, size);
		osal_kfree(smmu_mem_mgr);
		osal_pr_err("<%s:%d> Fail to do mem_offset64(%s).\n", __FUNCTION__, __LINE__, strerror(ret));
		return -ENOMEM;
	}
#else
	struct ion_client *client = NULL;
	struct ion_handle *handle1 = NULL;
	struct ion_device *hb_ion_dev = hobot_ion_get_ion_device();
	uint32_t ion_flags = ((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT) | ION_FLAG_CACHED;

	client  = ion_client_create(hb_ion_dev, "smmu");
	handle1 = ion_alloc(client, size, 0, 0, ion_flags);
	ion_phys(client, handle1->id, &phys, &size);
	ptr = ion_map_kernel(client, handle1);
#endif

	//osal_pr_info("alloc memory:0x%lx, phys:0x%lx , vaddr:0x%lx success\n", size, phys, (uint64_t)ptr);

	smmu_mem_mgr->pool = gen_pool_create(PAGE_SHIFT, -1);
	if (smmu_mem_mgr->pool == NULL) {
		munmap((void *)ptr, size);
		osal_kfree(smmu_mem_mgr);
		osal_pr_err("<%s:%d> Fail to create gen pool.\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return -ENOMEM;
	}
	smmu_mem_mgr->phys_base = phys;
	smmu_mem_mgr->size = size;
	ret = gen_pool_add(smmu_mem_mgr->pool, smmu_mem_mgr->phys_base,
					smmu_mem_mgr->size, -1);
	if (ret != 0) {
		gen_pool_destroy(smmu_mem_mgr->pool);
		munmap((void *)ptr, size);
		osal_kfree(smmu_mem_mgr);
		osal_pr_err("<%s:%d> Fail to create gen pool.ret:%d\n", __FUNCTION__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return -ENOMEM;
	}
	smmu_mem_mgr->vaddr_base = ptr;
	osal_spin_init(&smmu_mem_mgr->mem_lock);
	if (flags != 0) {
		g_smmu_mem_mgr_queue = smmu_mem_mgr;
	} else {
		g_smmu_mem_mgr = smmu_mem_mgr;
	}

    return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void hobot_smmu_mem_mgr_deinit(int32_t flags)
{
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		smmu_mem_mgr = g_smmu_mem_mgr_queue;
	} else {
		smmu_mem_mgr = g_smmu_mem_mgr;
	}
	gen_pool_destroy(smmu_mem_mgr->pool);
	munmap(smmu_mem_mgr->vaddr_base, smmu_mem_mgr->size);
	osal_kfree(smmu_mem_mgr);
	smmu_mem_mgr = NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void* hobot_smmu_mem_alloc(size_t size, dma_addr_t *phys_addr, int32_t flags)
{
    unsigned long offset = 0UL;
    void *vaddr = NULL;
	size_t align_size = 0UL;
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		smmu_mem_mgr = g_smmu_mem_mgr_queue;
	} else {
		smmu_mem_mgr = g_smmu_mem_mgr;
	}

	align_size = ALIGN(size, SZ_4K);
	//osal_pr_info("%s(%d) ready to alloc size:0x%lx, align size:0x%lx\n", __func__, __LINE__, size, align_size);
	osal_spin_lock(&smmu_mem_mgr->mem_lock);
    offset = gen_pool_alloc(smmu_mem_mgr->pool, align_size);
	if (offset == 0UL) {
		osal_spin_unlock(&smmu_mem_mgr->mem_lock);
		osal_pr_err("%s: alloc buffer from pool failed\n", __func__);
		return NULL;
	}
	osal_spin_unlock(&smmu_mem_mgr->mem_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    vaddr = offset - smmu_mem_mgr->phys_base + smmu_mem_mgr->vaddr_base;
	memset(vaddr, 0, size);
	*phys_addr = offset;
	//osal_pr_info("memory alloc done, virt:0x%lx, phys:0x%lx, size:0x%lx\n", (uint64_t)vaddr, offset, size);

    return vaddr;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void hobot_smmu_mem_free(void *vaddr, size_t size, int32_t flags)
{
    dma_addr_t addr = 0UL;
	size_t align_size = 0UL;
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		smmu_mem_mgr = g_smmu_mem_mgr_queue;
	} else {
		smmu_mem_mgr = g_smmu_mem_mgr;
	}

	align_size = ALIGN(size, SZ_4K);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	addr = (dma_addr_t)vaddr - (dma_addr_t)smmu_mem_mgr->vaddr_base + smmu_mem_mgr->phys_base;
	/* osal_pr_info("%s(%d) ready to free size:0x%lx, align size:0x%lx, addr:0x%lx\n",
			__func__, __LINE__, size, align_size, addr); */
	osal_spin_lock(&smmu_mem_mgr->mem_lock);
	gen_pool_free(smmu_mem_mgr->pool, addr, align_size);
	osal_spin_unlock(&smmu_mem_mgr->mem_lock);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
dma_addr_t hobot_smmu_va_to_pa(void *va, int32_t flags)
{
    dma_addr_t addr = 0UL;
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		smmu_mem_mgr = g_smmu_mem_mgr_queue;
	} else {
		smmu_mem_mgr = g_smmu_mem_mgr;
	}

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	addr = (dma_addr_t)va - (dma_addr_t)smmu_mem_mgr->vaddr_base + smmu_mem_mgr->phys_base;

    return addr;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void* hobot_smmu_pa_to_va(dma_addr_t pa, int32_t flags)
{
    void *va = NULL;
	static struct smmu_mgr *smmu_mem_mgr = NULL;

	if (flags != 0) {
		smmu_mem_mgr = g_smmu_mem_mgr_queue;
	} else {
		smmu_mem_mgr = g_smmu_mem_mgr;
	}

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	va = (void *)(pa - smmu_mem_mgr->phys_base + (dma_addr_t)smmu_mem_mgr->vaddr_base);

    return va;
}