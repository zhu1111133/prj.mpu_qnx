/**
 * @file bpu_iova.c
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu: " fmt
#include "bpu.h"
#include "bpu_core.h"

#ifdef __linux__
#include <linux/iommu.h>
#include "../smmu/hobot_ion_iommu.h"
#elif __QNX__
#endif

#include "hw_io/bpu_hw_io_j6/utils/mempool.h"

/* Use for diagnose report payload code */
#define DIAG_ID	208

static int32_t _bpu_iommu_map(struct bpu_core *core, struct bpu_iova *_iova, size_t orig_size, int32_t prot)
{
	int32_t index = core->index;
#ifdef __linux__
	struct iommu_domain *_iommu_domain;
#endif
	struct device *dev = core->dev;
	struct bpu_iova_map *map;
	struct bpu *bpu_dev = (struct bpu*)core->host;
	struct bpu_iova_domain *_iova_domain = bpu_dev->domain;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	map = osal_kzalloc(sizeof(*map), OSAL_KMALLOC_KERNEL);
	if (map == NULL) {
		return -ENOMEM;
	}

	map->size = orig_size;
	map->_iova = _iova;

#ifdef __linux__
	/* default domain was created when bpu-core probe, associated with smmu driver */
	_iommu_domain = iommu_get_domain_for_dev(dev);

	/* this function will finally call to smmu ops->map_pages */
	ret = iommu_map(_iommu_domain, _iova->map_addr, _iova->phy_addr, _iova->map_size, prot);
	if (ret < 0) {
		osal_kfree(map);
		return ret;
	}
#else

#ifdef ENABLE_QNX_SMMU
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(dev, _iova->phy_addr,
			_iova->map_size, (dma_addr_t *)_iova->map_addr, prot);
#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = ion_iommu_map_ion_phys(NULL, _iova->phy_addr,
			_iova->map_size, (dma_addr_t *)_iova->map_addr, prot);
#endif

	if(ret < 0) {
		bpu_dev_err(core, "BPU core hp map iommu failed %d [0x%llx, 0x%llx]\n",
				ret, _iova->phy_addr, _iova->map_size);
		osal_kfree(map);
		return ret;
	}

#endif

	osal_list_head_init(&map->list);
	osal_list_add(&map->list, &_iova_domain->iova_maps[index]);

	osal_pr_debug("map phys: %llx iova: %llx size: %lx map size: %lx\n", \
		_iova->phy_addr, _iova->map_addr, orig_size, _iova->map_size);

	return 0;
}

static void _bpu_iommu_unmap(struct bpu_core *core, struct bpu_iova_map *iova_map)
{
	struct device *dev = core->dev;
	struct bpu_iova *_iova = iova_map->_iova;
#ifdef __linux__
	struct iommu_domain *domain;

	domain = iommu_get_domain_for_dev(dev);

	iommu_unmap(domain, _iova->map_addr, _iova->map_size);
#elif __QNX__
	ion_iommu_unmap_ion_phys(dev, (dma_addr_t)_iova->map_addr, _iova->map_size);

#endif

	osal_list_del(&iova_map->list);

	osal_pr_debug("unmap phys: %llx iova: %llx size: %lx map size: %lx\n", \
		_iova->phy_addr, _iova->map_addr, iova_map->size, _iova->map_size);

	osal_kfree(iova_map);
}

static struct bpu_iova* bpu_iova_find_by_phys(struct bpu_iova_domain *domain, uint64_t raw_addr)
{
	struct bpu_iova *_iova;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry(_iova, &domain->iova_list, list) {
		if (raw_addr == _iova->phy_addr) {
			return _iova;
		}
	}

	return NULL;
}

int32_t bpu_shared_iova_map_phys(struct bpu_core *core, uint64_t raw_addr,
		size_t size, uint64_t *map_addr, int32_t prot)
{
	int32_t ret;
	mem_pool_t *mp;
	struct bpu_iova *_iova;
	void *addr;
	size_t map_size;
	struct device *dev = core->dev;
	struct bpu *bpu_dev = (struct bpu*)core->host;
	struct bpu_iova_domain *domain = bpu_dev->domain;

	/* shared iova not supported, use ion iommu default */
	if (domain == NULL) {
		ret = ion_iommu_map_ion_phys(dev, raw_addr, size, (dma_addr_t *)map_addr, prot);
		if (ret < 0) {
			bpu_pr_err("shared iova not supported, use default ion iommu map but failed\n");
		}
		return ret;
	}

	osal_mutex_lock(&domain->lock);

	/* mapped before? */
	_iova = bpu_iova_find_by_phys(domain, raw_addr);
	if (_iova != NULL) {
		if (size > _iova->map_size) {
			/* can not guarantee the same iova for a larager size */
			bpu_pr_err("iommu map addr: %llx failed, already exist\n", raw_addr);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_lock;
		}
		/* map exists iova to target bpu core */
		ret = _bpu_iommu_map(core, _iova, size, prot);
		if (ret != 0) {
			bpu_pr_err("iommu map addr %llx map failed(%d)\n", raw_addr, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_lock;
		}
		_iova->ref_cnt++;
		*map_addr = _iova->map_addr;
		osal_mutex_unlock(&domain->lock);
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	_iova = osal_kzalloc(sizeof(*_iova), OSAL_KMALLOC_KERNEL);
	if (_iova == NULL) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_lock;
	}

	/* alloc iova from mempool, must be aligned to PAGE_SIZE */
	mp = domain->mp;
	map_size = ALIGN(size, PAGE_SIZE);
	addr = mem_pool_alloc(mp, map_size);
	if (addr == NULL) {
		bpu_pr_err("iommu map addr %llx alloc iova failed\n", raw_addr);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_iova;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	*map_addr = (uint64_t)addr;
	_iova->phy_addr = raw_addr;
	_iova->map_size = map_size;
	_iova->map_addr = *map_addr;

	/* map phys to device iova for the target bpu core */
	ret = _bpu_iommu_map(core, _iova, size, prot);
	if (ret != 0) {
		bpu_pr_err("iommu map addr %llx map iova failed\n", raw_addr);
		mem_pool_free(mp, addr);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_iova;
	}

	_iova->ref_cnt = 1;
	osal_list_head_init(&_iova->list);
	osal_list_add(&_iova->list, &domain->iova_list);
	osal_mutex_unlock(&domain->lock);

	return 0;

err_free_iova:
	osal_kfree(_iova);
err_free_lock:
	osal_mutex_unlock(&domain->lock);
	*map_addr = 0;
	return -1;
}
EXPORT_SYMBOL(bpu_shared_iova_map_phys);

void bpu_shared_iova_unmap_phys(struct bpu_core *core, uint64_t map_addr, size_t size)
{
	mem_pool_t *mp;
	int32_t find = 0;
	struct bpu_iova *_iova;
	int32_t index = core->index;
	struct bpu_iova_map *iova_map, *iova_map_next;
	struct device *dev = core->dev;
	struct bpu *bpu_dev = (struct bpu*)core->host;
	struct bpu_iova_domain *domain = bpu_dev->domain;

	/* shared iova not supported, use ion iommu default */
	if (domain == NULL) {
		ion_iommu_unmap_ion_phys(dev, map_addr, size);
		return;
	}

	osal_mutex_lock(&domain->lock);

	/* unmap iova for bpu core */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(iova_map, iova_map_next, &domain->iova_maps[index], list) {
		_iova = iova_map->_iova;
		if (_iova->map_addr == map_addr && iova_map->size == size) {
			_bpu_iommu_unmap(core, iova_map);
			_iova->ref_cnt--;
			find = 1;
			break;
		}
	}

	if (find == 0) {
		bpu_pr_err("unmap iova not found, map addr: %llx size: %lx\n", map_addr, size);
		osal_mutex_unlock(&domain->lock);
		return;
	}

	/* check if iova should be free */
	mp = domain->mp;
	if (_iova->ref_cnt <= 0) {
		osal_list_del(&_iova->list);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		mem_pool_free(mp, (void*)_iova->map_addr);
		osal_pr_debug("free iova: %llx\n", _iova->map_addr);
		osal_kfree(_iova);
	}

	osal_mutex_unlock(&domain->lock);
}
EXPORT_SYMBOL(bpu_shared_iova_unmap_phys);

static mem_pool_t *bpu_iova_mempool_create(uint64_t iova_start, size_t size, uint32_t align)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	return mem_pool_init_restrict_space((void*)iova_start, (m_size_t)size, align);
}

static void bpu_iova_mempool_destory(mem_pool_t *mp)
{
	(void)mem_pool_destroy(mp);
}

int32_t bpu_iova_domain_create(struct bpu *bpu_dev, uint64_t iova_start, size_t size)
{
	uint32_t i;
	struct bpu_iova_domain *domain;
	mem_pool_t *mp;

	/* maybe a larger granularity than PAGE_SIZE */
	if ((iova_start % PAGE_SIZE != 0U) || (size % PAGE_SIZE != 0U)) {
		bpu_pr_err("iova not align to page size\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	domain = osal_kzalloc(sizeof(*domain), OSAL_KMALLOC_KERNEL);
	if (domain == NULL) {
		return -ENOMEM;
	}

	mp = bpu_iova_mempool_create(iova_start, size, (uint32_t)PAGE_SIZE);
	if (mp == NULL) {
		bpu_pr_err("create iova poll failed\n");
		osal_kfree(domain);
		return -EINVAL;
	}

	domain->mp = mp;
	osal_mutex_init(&domain->lock);

	osal_list_head_init(&domain->iova_list);
	for(i = 0U; i < BPU_MAX_IOVA_MAPS; i++) {
		osal_list_head_init(&domain->iova_maps[i]);
	}

	bpu_dev->domain = domain;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_iova_domain_destory(struct bpu *bpu_dev)
{
	uint32_t i;
	struct bpu_iova_domain *domain = bpu_dev->domain;
	mem_pool_t *mp = domain->mp;

	for(i = 0U; i < BPU_MAX_IOVA_MAPS; i++) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		WARN_ON(!osal_list_empty(&domain->iova_maps[i]));
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	WARN_ON(!osal_list_empty(&domain->iova_list));

	bpu_iova_mempool_destory(mp);

	osal_mutex_unlock(&domain->lock);

	osal_kfree(domain);

	bpu_dev->domain = NULL;
}
