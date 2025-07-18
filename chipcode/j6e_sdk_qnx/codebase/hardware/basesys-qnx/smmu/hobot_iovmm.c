/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_iovmm.c
 *
 * @NO{S17E08C01U}
 * @ASIL{B}
 */
#ifndef __QNX__
#define pr_fmt(fmt)    "hobot_iovmm: " fmt

#include <linux/slab.h>
#include <linux/debugfs.h>
#include <linux/dma-mapping.h>
#include <linux/pm_runtime.h>
#include <linux/dma-map-ops.h>

#include "kernel_smmu/arm-smmu-v3.h"
#include "kernel_smmu/dma-iommu.h"
#include "hobot_iovmm.h"
#include "hobot_smmu_v3.h"

#else

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>

#include "osal.h"
#include "hobot_iovmm.h"
#include "sizes.h"
#include "linux/kernel.h"
#endif

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief add the mapping information into vmm
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] start: the IO virtual address
 * @param[in] phys: the physical address
 * @param[in] size: the mapping size
 *
 * @retval "=0": failed
 * @retval "!=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
dma_addr_t add_iovm_region(struct hobot_iovmm *vmm,
					dma_addr_t start, phys_addr_t phys, size_t size)
{
	struct hobot_vm_region *region;
	phys_addr_t offset, start_phys;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		osal_pr_err("%s: IOVMM/IOVMM domain not found or invalid sg.\n", __func__);
		return 0;
	}

	/* code review D6: Dynamic alloc memory to record mapped iovm region */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	region = (struct hobot_vm_region *)osal_kzalloc(sizeof(*region), GFP_ATOMIC);
	if (region == NULL)
		return 0;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	start_phys = ALIGN_DOWN(phys, SZ_4K);
	offset = phys - start_phys;
	osal_list_head_init(&region->list);
	region->start = start;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	region->size = PAGE_ALIGN(size + offset);
	region->dummy_size = region->size - size;
	region->phys = phys;

	osal_list_add(&region->list, &vmm->vm_list);

	return start;
}

/* code review E1: No need to return value */
// call this with lock
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief remove the mapping information from vmm
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] in_iova: the IO virtual address
 * @param[in] size: the mapping size
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void remove_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t in_iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == in_iova) && (region->size == size)) {
			osal_list_del(&region->list);
			osal_kfree((void *)region);
			return;
		}
	}
}

// call this with lock
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief find the mapping information in vmm by iova and size
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] in_iova: the IO virtual address
 * @param[in] size: the mapping size
 *
 * @retval region: mapping information struct
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct hobot_vm_region *find_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t in_iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == in_iova) &&
			((region->size - region->dummy_size) == size)) {
			return region;
		}
	}

	return NULL;
}

/* code review E1: No need to return value */
// call this with lock
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief clear all the mapping information in vmm
 *
 * @param[in] vmm: the struct for store mapping information
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __maybe_unused clear_iovm_region(const struct hobot_iovmm *vmm)
{
	struct hobot_vm_region *region, *tmp_region;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
			osal_list_del(&region->list);
			osal_kfree((void *)region);
	}
}

#ifdef HOBOT_IOVMM_ACTIVATE
int32_t hobot_iovmm_activate(struct device *dev)
{
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if (vmm == NULL) {
		dev_err(dev, "%s: IOVMM not found\n", __func__);
		return -EINVAL;
	}

	return iommu_attach_device(vmm->domain, dev);
}

void hobot_iovmm_deactivate(struct device *dev)
{
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if (vmm == NULL) {
		dev_err(dev, "%s: IOVMM not found\n", __func__);
		return;
	}

	iommu_detach_device(vmm->domain, dev);
}
#endif

#ifndef __QNX__
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief get the iommu domain from device
 *
 * @param[in] dev: the master device structure
 *
 * @retval iommu_domain: the iommu domain
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct iommu_domain *hobot_iovmm_get_domain_from_dev(struct device *dev)
{
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if (vmm == NULL) {
		dev_err(dev, "%s: IOVMM not found\n", __func__);
		return NULL;
	}

	return vmm->domain;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_get_domain_from_dev);

static int32_t hobot_iovmm_map_params_check(struct device *dev, size_t size)
{
	int32_t ret = 0;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	struct iommu_domain *domain;

	if (size <= 0U) {
		dev_err(dev, "%s: input size is invalid, size:0x%lx\n", __func__, size);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found or invalid sg.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}
	domain = vmm->domain;

	cookie = domain->iova_cookie;
	if (cookie == NULL) {
		dev_err(dev, "%s: iommu dma cookie not found or invalid.\n",
			__func__);
		ret = -EINVAL;
		return ret;
	}

	iovad = &cookie->iovad;
	if(iovad == NULL) {
		dev_err(dev, "%s: iovad not found\n", __func__);
		ret = -EINVAL;
		return ret;
	}

	return ret;
}

static size_t hobot_iovmm_get_sg_size(struct device *dev, struct scatterlist *sg, struct iova_domain *iovad)
{
	size_t iova_len = 0;
	int32_t nents = 0, i = 0;
	struct scatterlist *s, *prev = NULL;
	unsigned long mask = dma_get_seg_boundary(dev);

	nents = sg_nents(sg);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(sg, s, nents, i) {
		size_t s_iova_off = iova_offset(iovad, s->offset);
		size_t s_length = s->length;
		size_t pad_len = (mask - iova_len + 1U) & mask;

		sg_dma_address(s) = s_iova_off;
		sg_dma_len(s) = (uint32_t)s_length;
		s->offset -= (uint32_t)s_iova_off;
		s_length = iova_align(iovad, s_length + s_iova_off);
		s->length = (uint32_t)s_length;

		if ((0UL != pad_len) && (pad_len < s_length - 1U) && (prev != NULL)) {
			prev->length += (uint32_t)pad_len;
			iova_len += pad_len;
		}

		iova_len += s_length;
		prev = s;
	}

	return iova_len;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static dma_addr_t hobot_iovmm_map_sg_internal(struct device *dev, struct scatterlist *sg, size_t iova_len,
			size_t input_size, dma_addr_t start, dma_addr_t offset, size_t size, int32_t iommu_prot)
{
	dma_addr_t hb_iova;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	struct iommu_dma_cookie *cookie;
	int32_t nents, new_nents;
	ssize_t mapped_size = 0;
	spinlock_t *sp_vmlist_lock;
	unsigned long flags;
	phys_addr_t mapped_phys;
	int32_t ret = 0;

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	hb_iova = iommu_dma_alloc_iova(domain, iova_len, dma_get_mask(dev), dev);
	if (hb_iova == 0UL) {
		ret = -ENOMEM;
		dev_err(dev, "%s(%d): alloc iova failed\n", __func__, __LINE__);
		return (dma_addr_t)ret;
	}

	nents = sg_nents(sg);
	mapped_size = iommu_map_sg(domain, hb_iova, sg, (uint32_t)nents, iommu_prot);
	if ((mapped_size < 0) || ((size_t)mapped_size < input_size)) {
		ret = -EINVAL;
		dev_err(dev,
			"%s: Failed(%d) to map IOVMM REGION 0x%llx (SIZE: %#zx, mapped: %#zx)\n",
			__func__, ret, start, input_size, mapped_size);
		iommu_dma_free_iova(cookie, hb_iova, iova_len, NULL);
		return (dma_addr_t)ret;
	}

	mapped_phys = iommu_iova_to_phys(domain, hb_iova);
	if (mapped_phys != start) {
		ret = -EINVAL;
		(void)iommu_unmap(domain, hb_iova, (size_t)mapped_size);
		dev_err(dev,
			"%s: Failed(%d) to map IOVMM REGION 0x%llx (SIZE: %#zx, mapped_phys: 0x%llx, phys: 0x%llx)\n",
			__func__, ret, hb_iova, input_size, mapped_phys, start);
		iommu_dma_free_iova(cookie, hb_iova, iova_len, NULL);
		return (dma_addr_t)ret;
	}

	sp_vmlist_lock = &vmm->vmlist_lock;
	spin_lock_irqsave(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	// Consider the sg list
	if (add_iovm_region(vmm, hb_iova + offset, sg_phys(sg), size) != (hb_iova + offset)) {
		spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		(void)iommu_unmap(domain, hb_iova, (size_t)mapped_size);
		dev_err(dev, "%s(%d): Failed to add iovm region!\n", __func__, __LINE__);
		ret = -EFAULT;
		iommu_dma_free_iova(cookie, hb_iova, iova_len, NULL);
		return (dma_addr_t)ret;
	}
	vmm->num_map++;
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	new_nents = __finalise_sg(dev, sg, nents, hb_iova);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s: IOVMM iova 0x%llx to phys 0x%llx, size (%#zx) bytes\n", __func__,/*PRQA S 0685, 1294*//*kernel function*/
		hb_iova, mapped_phys, input_size);

	return hb_iova;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief map the scatterlist
 *
 * @param[in] dev: corresponding device
 * @param[in] sg: the scatterlist
 * @param[in] size: the map size
 * @param[in] direction: dma data flow direction
 * @param[in] prot: map attributes
 *
 * @retval start: the IO virtual address
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
dma_addr_t hobot_iovmm_map_sg(struct device *dev, struct scatterlist *sg,
			size_t size, enum dma_data_direction direction, int32_t prot)
{
	dma_addr_t offset, start_phys, hb_iova = 0;
	phys_addr_t phys;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	size_t iova_len = 0, input_size = 0;
	int32_t nents, ret;
	bool coherent = dev_is_dma_coherent(dev);
	int32_t tmp_prot_m = 0, map_prot;
	uint32_t tmp_prot = 0U;

	ret = hobot_iovmm_map_params_check(dev, size);
	if (ret < 0) {
		dev_err(dev, "%s: Invalid parameters.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}

	if (sg == NULL) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found or invalid sg.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}

	if (coherent) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		tmp_prot_m = IOMMU_CACHE;
		tmp_prot = (uint32_t)prot | (uint32_t)tmp_prot_m;
		map_prot = (int32_t)tmp_prot;
	} else {
		map_prot = prot;
	}

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	iovad = &cookie->iovad;

	phys = sg_phys(sg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	start_phys = ALIGN_DOWN(phys, iovad->granule);
	offset = phys - start_phys;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	input_size = ALIGN(size + offset, iovad->granule);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s: the phys: 0x%llx, start phys: 0x%llx, offset: 0x%llx, size:0x%lx, input_size:0x%lx\n",
		__func__, phys, start_phys, offset, size, input_size);

	nents = sg_nents(sg);
	iova_len = hobot_iovmm_get_sg_size(dev, sg, iovad);
	if (iova_len != input_size) {
		dev_err(dev, "%s(%d): calculated iova size is different form input size, \
			iova size:0x%lx, sg size: 0x%lx\n", __func__, __LINE__, iova_len, input_size);
		ret = -EFAULT;
		__invalidate_sg(sg, nents);
		return (dma_addr_t)ret;
	}

	hb_iova = hobot_iovmm_map_sg_internal(dev, sg, iova_len, input_size, start_phys, offset, size, map_prot);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_VALUE(hb_iova)) {
		dev_err(dev, "%s(%d): hobot iommu map failed\n", __func__, __LINE__);
		__invalidate_sg(sg, nents);
		return (dma_addr_t)hb_iova;
	}

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "hobot_iovmm_map_sg done\n");

	return hb_iova + offset;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_map_sg);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_iovmm_unmap(struct device *dev, dma_addr_t hb_iova,
			dma_addr_t dma_addr, size_t size)
{
	spinlock_t *sp_vmlist_lock;
	unsigned long flags;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	size_t unmap_size;
	struct iommu_domain *domain;
	struct iommu_dma_cookie *cookie;
	struct hobot_vm_region *region;
	int32_t ret = 0;

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	sp_vmlist_lock = &vmm->vmlist_lock;
	spin_lock_irqsave(sp_vmlist_lock, flags); /* PRQA S 2996 *//*kernel function*/
	region = find_iovm_region(vmm, hb_iova, size);
	if (region == NULL) {
		spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		dev_err(dev, "%s: Can't find vmm region 0x%llx 0x%lx\n", __func__,
			hb_iova, size);
		return -EINVAL;
	}
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	unmap_size = iommu_unmap(domain, dma_addr, region->size);
	if (unlikely(unmap_size != region->size)) {
		dev_err(dev,
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %llx, unmapped: %zx)\n", __func__,
			region->size, dma_addr, unmap_size);
		//return -EINVAL;
	}

	spin_lock_irqsave(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_unmap++;
	remove_iovm_region(vmm, hb_iova, region->size);
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	iommu_dma_free_iova(cookie, dma_addr, unmap_size, NULL);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s:free iova 0x%llx done, size:0x%lx\n", __func__, dma_addr, unmap_size);

	return ret;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief unmap the scatterlist
 *
 * @param[in] dev: corresponding device
 * @param[in] hb_iova: the IO virtual address
 * @param[in] size: the struct for store mapping information
 *
 * @retval "=0": succeed
 * @retval "!=0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iovmm_unmap_sg(struct device *dev, dma_addr_t hb_iova, size_t size)
{
	int32_t ret = 0;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	dma_addr_t dma_addr = hb_iova;
	size_t iova_off;
	size_t iova_map_size;

	dev_dbg(dev, "%s: in hobot_iovmm_unmap_sg, unmap 0x%llx, size 0x%lx\n", __func__, hb_iova, size);
	ret = hobot_iovmm_map_params_check(dev, size);
	if (ret < 0) {
		dev_err(dev, "%s: Invalid parameters.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	iovad = &cookie->iovad;

	iova_off = iova_offset(iovad, hb_iova);
	dma_addr -= iova_off;
	iova_map_size = iova_align(iovad, size + iova_off);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev_dbg(dev, "%s:free input iova 0x%llx, align iova 0x%llx, size:0x%lx, \n",
		__func__, hb_iova, dma_addr, iova_map_size);

	ret = hobot_iovmm_unmap(dev, hb_iova, dma_addr, size);
	if (ret < 0) {
		dev_err(dev, "%s: hobot iommu unmap failed.\n",
			__func__);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_unmap_sg);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static dma_addr_t hobot_iovmm_map_page_internal(struct device *dev, struct iommu_domain *domain,
		dma_addr_t start_phys, size_t iova_map_size, phys_addr_t phys, phys_addr_t offset,
		size_t size, int32_t iommu_prot)
{
	dma_addr_t hb_iova, mapped_phys;
	int32_t ret = 0;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	spinlock_t *sp_vmlist_lock;
	struct iommu_dma_cookie *cookie;
	unsigned long flags;

	cookie = domain->iova_cookie;
	hb_iova = iommu_dma_alloc_iova(domain, iova_map_size, dma_get_mask(dev), dev);
	if (hb_iova == 0UL) {
		ret = -ENOMEM;
		dev_err(dev, "%s(%d): alloc iova failed\n", __func__, __LINE__);
		return (dma_addr_t)ret;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s: the iova: 0x%llx, iova size: 0x%lx\n", __func__, hb_iova, iova_map_size);

	ret = iommu_map(domain, hb_iova, start_phys, iova_map_size, iommu_prot);
	if (ret != 0) {
		dev_err(dev, "%s(%d): iommu_map failed w/ err: %d\n", __func__, __LINE__, ret);
		iommu_dma_free_iova(cookie, hb_iova, iova_map_size, NULL);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}

	mapped_phys = iommu_iova_to_phys(domain, hb_iova);
	if (mapped_phys != start_phys) {
		ret = -EINVAL;
		(void)iommu_unmap(domain, hb_iova, iova_map_size);
		dev_err(dev,
			"%s(%d): Failed(%d) to map IOVMM REGION 0x%llx (SIZE: %#zx, mapped_phys: 0x%llx, phys: 0x%llx)\n",
			__func__, __LINE__, ret, hb_iova, iova_map_size, mapped_phys, start_phys);
		iommu_dma_free_iova(cookie, hb_iova, iova_map_size, NULL);
		return (dma_addr_t)ret;/*PRQA S 2896*//*kernel macro*/
	}

	sp_vmlist_lock = &vmm->vmlist_lock;
	spin_lock_irqsave(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	if (add_iovm_region(vmm, hb_iova + offset, phys, size) != (hb_iova + offset)) {
		spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		(void)iommu_unmap(domain, hb_iova, iova_map_size);
		dev_err(dev, "%s(%d): Failed to add iovm region!\n", __func__, __LINE__);
		iommu_dma_free_iova(cookie, hb_iova, iova_map_size, NULL);
		ret = -EFAULT;
		return (dma_addr_t)ret;/*PRQA S 2890*//*kernel macro*/
	}
	vmm->num_map++;
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	return hb_iova;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief map the single page
 *
 * @param[in] dev: corresponding device
 * @param[in] phys_addr: the physical address
 * @param[in] size: the map size
 * @param[in] direction: dma data flow direction
 * @param[in] iommu_prot: iommu map attributes
 *
 * @retval start: the IO virtual address
 * @retval "<0": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
dma_addr_t hobot_iovmm_map_page(struct device *dev,
		phys_addr_t phys_addr, size_t size,
		enum dma_data_direction direction, int32_t iommu_prot)
{
	dma_addr_t start_phys;
	phys_addr_t offset;
	size_t len;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	int32_t ret;
	unsigned long shift;
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	size_t iova_off;
	dma_addr_t hb_iova;
	size_t iova_map_size;
	bool coherent = dev_is_dma_coherent(dev);
	int32_t tmp_prot_m = 0, map_prot;
	uint32_t tmp_prot = 0U;

	ret = hobot_iovmm_map_params_check(dev, size);
	if (ret < 0) {
		dev_err(dev, "%s: Invalid parameters.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}

	if (coherent) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		tmp_prot_m = IOMMU_CACHE;
		tmp_prot = (uint32_t)iommu_prot | (uint32_t)tmp_prot_m;
		map_prot = (int32_t)tmp_prot;
	} else {
		map_prot = iommu_prot;
	}

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	iovad = &cookie->iovad;
	iova_off = iova_offset(iovad, phys_addr);
	iova_map_size = iova_align(iovad, size + iova_off);
	shift = iova_shift(iovad);
	//hb_iova = alloc_iova_fast(iovad, iova_map_size >> shift, DMA_BIT_MASK(32) >> shift, true);

	//start = PAGE_ALIGN_DOWN(phys);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	start_phys = ALIGN_DOWN(phys_addr, iovad->granule);
	offset = phys_addr - start_phys;
	//len = PAGE_ALIGN(size + offset);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	len = ALIGN(size + offset, iovad->granule);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s: the phys: 0x%llx, start phys: 0x%llx, offset: 0x%llx, input size:0x%lx, align size:0x%lx\n",
		__func__, phys_addr, start_phys, offset, size, len);

	if (iova_map_size != len) {
		dev_err(dev, "%s(%d): calculated iova size is different form phys size, \
			iova size:0x%lx, phys size: 0x%lx\n", __func__, __LINE__, iova_map_size, len);
		ret = -EFAULT;
		return (dma_addr_t)ret;
	}

	hb_iova = hobot_iovmm_map_page_internal(dev, domain, start_phys, iova_map_size, phys_addr, offset, size, map_prot);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_VALUE(hb_iova)) {
		dev_err(dev, "%s(%d): hobot iommu map failed\n", __func__, __LINE__);
		return hb_iova;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s(%d): IOVMM iova 0x%llx to phys 0x%llx, size (%#zx) bytes\n", __func__, __LINE__,/*PRQA S 0685, 1294*//*kernel function*/
		hb_iova, start_phys, size);

	return hb_iova + offset;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_map_page);

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief unmap the scatterlist
 *
 * @param[in] dev: corresponding device
 * @param[in] hb_iova: the IO virtual address
 * @param[in] size: the struct for store mapping information
 *
 * @retval "=0": succeed
 * @retval "!=0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iovmm_unmap_page(struct device *dev,
		dma_addr_t hb_iova, size_t size)
{
	size_t unmap_size;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	struct hobot_vm_region *region;
	unsigned long flags;
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	dma_addr_t dma_addr = hb_iova;
	size_t iova_off;
	size_t iova_map_size = size;
	spinlock_t *sp_vmlist_lock;
	int32_t ret = 0;

	ret = hobot_iovmm_map_params_check(dev, size);
	if (ret < 0) {
		dev_err(dev, "%s: Invalid parameters.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	iovad = &cookie->iovad;

	iova_off = iova_offset(iovad, hb_iova);
	dma_addr -= iova_off;
	iova_map_size = iova_align(iovad, iova_map_size + iova_off);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s:free input iova 0x%llx, align iova 0x%llx, size:0x%lx, \n",
		__func__, hb_iova, dma_addr, iova_map_size);

	sp_vmlist_lock = &vmm->vmlist_lock;
	spin_lock_irqsave(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	region = find_iovm_region(vmm, hb_iova, size);
	if (region == NULL) {
		spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		dev_err(dev, "%s: Can't find vmm region 0x%llx %ld\n", __func__,
			hb_iova, size);
		return -EINVAL;
	}
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	unmap_size = iommu_unmap(domain, dma_addr, region->size);
	if (unlikely(unmap_size != region->size)) {
		dev_err(dev,
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %llx, unmapped: %zx)\n", __func__,
			region->size, dma_addr, unmap_size);
		//return -EINVAL;
	}

	spin_lock_irqsave(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_unmap++;
	remove_iovm_region(vmm, hb_iova, region->size);
	spin_unlock_irqrestore(sp_vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	iommu_dma_free_iova(cookie, dma_addr, unmap_size, NULL);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s:free iova 0x%llx done, size:0x%lx\n", __func__, dma_addr, unmap_size);

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_unmap_page);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iovmm_unmap_page_no_lock(struct device *dev,
		dma_addr_t hb_iova, size_t size)
{
	size_t unmap_size;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct iommu_domain *domain;
	struct iommu_dma_cookie *cookie;
	struct iova_domain *iovad;
	dma_addr_t dma_addr = hb_iova;
	size_t iova_off;
	size_t iova_map_size = size;
	int32_t ret = 0;

	ret = hobot_iovmm_map_params_check(dev, size);
	if (ret < 0) {
		dev_err(dev, "%s: Invalid parameters.\n",
			__func__);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}

	domain = vmm->domain;
	cookie = domain->iova_cookie;
	iovad = &cookie->iovad;
	iova_off = iova_offset(iovad, hb_iova);
	dma_addr -= iova_off;
	iova_map_size = iova_align(iovad, iova_map_size + iova_off);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s:free input iova 0x%llx, align iova 0x%llx, size:0x%lx, \n",
		__func__, hb_iova, dma_addr, iova_map_size);

	unmap_size = iommu_unmap(domain, dma_addr, iova_map_size);
	if (unlikely(unmap_size != iova_map_size)) {
		dev_err(dev,
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %llx, unmapped: %zx)\n", __func__,
			iova_map_size, dma_addr, unmap_size);
		//return -EINVAL;
	}
	iommu_dma_free_iova(cookie, dma_addr, unmap_size, NULL);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s:free iova 0x%llx done, size:0x%lx\n", __func__, dma_addr, unmap_size);

	vmm->num_unmap++;
	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_unmap_page_no_lock);
#endif
/**
 * Purpose: SMMU debug fs dirctory entry of IOVMM
 * Value: struct dentry
 * Range: NA
 * Attention: NA
 */
static struct dentry *g_hobot_iovmm_debugfs_root;

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief creat the hobot iovmm debugfs
 *
 * @retval "=0": succeed
 * @retval "=-EFAULT": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_iovmm_create_debugfs(void)
{
	int32_t ret = 0;
	g_hobot_iovmm_debugfs_root = debugfs_create_dir("iovmm", NULL);
	if (g_hobot_iovmm_debugfs_root == NULL) {
		osal_pr_err("%s: Failed to create debugfs entry\n", __func__);
		ret = -EFAULT;
	} else {
		osal_pr_info("%s: Created debugfs entry at debugfs/iovmm\n", __func__);
	}

	return ret;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief show the mapping information
 *
 * @param[in] s: string
 * @param[in] unused: reserved
 *
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_debug_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	struct hobot_vm_region *pos;
	struct arm_smmu_domain *domain;
	struct arm_smmu_device *smmu;
	struct arm_smmu_master *master;
	unsigned long flags;
	int32_t i = 0;

	if (vmm == NULL) {
		osal_pr_err("%s invalid paramters, vmm: 0%pK\n", __func__, vmm);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_02
#ifndef __QNX__
	master = (struct arm_smmu_master *)dev_iommu_priv_get(vmm->dev);
#else
	master = vmm->master;
#endif
	if (master == NULL) {
		osal_pr_err("%s invalid paramters, master: 0%pK\n", __func__, master);
		return -EINVAL;
	}

#ifndef __QNX__
	seq_printf(s, "%.6s  %10.s  %10.s  %10.u\n",
			"devname", dev_name(vmm->dev), "sid", master->streams[0].id);
	seq_printf(s, "%.6s  %10.s  %10.s  %10.s  %10.s\n",
			"REGION", "VASTART", "PHSTART", "SIZE", "DUMMYSIZE");
#else
	seq_printf(s, "%-6s  %-16s  %-16s  %-16u\n",
			"devname", master->device_name, "sid", master->streams[0].id);
	seq_printf(s, "%-6s  %-16s  %-16s  %-16s  %-16s\n",
			"REGION", "VASTART", "PHSTART", "SIZE", "DUMMYSIZE");
#endif

	seq_puts(s, "------------------------------------------------------\n");
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry(pos, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
#ifndef __QNX__
		seq_printf(s, "  %d:     %#llx     %#llx     %#zx      %#zx\n",
				i, pos->start, pos->phys, pos->size, pos->dummy_size);
#else
		seq_printf(s, "%-4d: 0x%-15llx 0x%-15llx 0x%-15zx 0x%-15zx\n",
				i, pos->start, pos->phys, pos->size, pos->dummy_size);
#endif
		i++;
	}
	seq_puts(s, "------------------------------------------------------\n");
	seq_printf(s, "Total number of mappings  : %d\n"
		"Total number of unmappings: %d\n",
		vmm->num_map, vmm->num_unmap);
	domain = to_smmu_domain(vmm->domain);
	smmu = domain->smmu;

	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/

	return 0;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief debug node open
 *
 * @param[in] hb_inode: device inode
 * @param[in] hb_file: file struct
 *
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_debug_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, hobot_iovmm_debug_show, hb_inode->i_private);
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief debug write
 *
 * @param[in] filp: file struct
 * @param[in] p: user pointer
 * @param[in] len: size
 * @param[in] off: offset
 *
 * @retval ">0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_iovmm_debug_write(struct file *filp, const char __user *p,
				size_t len, loff_t *off)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct seq_file *s = (struct seq_file *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	unsigned long flags;

	/* clears the map count in IOVMM */
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_map = 0;
	vmm->num_unmap = 0;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_iovmm_debug_fops = {
	.open = hobot_iovmm_debug_open,
	.read = seq_read,
	.write = hobot_iovmm_debug_write,
	.llseek = seq_lseek,
	.release = single_release,
};

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief create iovmm struct
 *
 * @param[in] dev: corresponding device
 * @param[in] name: domain name
 * @param[in] domain: iommu domian
 *
 * @retval 非Linux errno: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct hobot_iovmm *hobot_iovmm_create_single_iovmm(const char *name, struct iommu_domain *domain)
{
	struct hobot_iovmm *vmm;
	int32_t ret;

	if (name == NULL) {
		osal_pr_err("%s: Name is NULL.\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct hobot_iovmm *)ERR_PTR(-EINVAL);
	}
	if (domain == NULL) {
		osal_pr_err("%s: Domian is NULL.", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct hobot_iovmm *)ERR_PTR(-EINVAL);
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)osal_kzalloc(sizeof(*vmm), GFP_KERNEL);
	if (vmm == NULL) {
		ret = -ENOMEM;
		osal_pr_err("%s: IOVMM(%s): Failed to create IOVMM (%d)\n",
			__func__, name, ret);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct hobot_iovmm *)ERR_PTR(ret);
	}

	vmm->domain = domain;
	vmm->domain_name = name;
	osal_spin_init(&vmm->vmlist_lock);/*PRQA S 3334*//*kernel function*/

	osal_list_head_init(&vmm->vm_list);

	if (g_hobot_iovmm_debugfs_root != NULL) {
		vmm->vmm_dbg_fs = debugfs_create_file(vmm->domain_name, 0664,
				g_hobot_iovmm_debugfs_root, (void *)vmm, &hobot_iovmm_debug_fops);
		if (vmm->vmm_dbg_fs == NULL) {
			osal_kfree((void *)vmm);
			osal_pr_err("%s: Failed to create vmm debug fs.\n", __func__);
			ret = -EFAULT;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return (struct hobot_iovmm *)ERR_PTR(ret);
		}
	}

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_info("%s: IOVMM(%s): Created IOVMM\n", __func__, name);
	return vmm;
}
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief destroy iovmm struct 
 *
 * @param[in] dev: corresponding device
 * @param[in] vmm: iovmm struct
 *
 * @retval "=0": succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_destroy_single_iovmm(struct hobot_iovmm *vmm)
{
	if (vmm == NULL) {
		osal_pr_err("%s: vmm is NULL.\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_err("%s: IOVMM(%s): Destroy IOVMM\n", __func__, vmm->domain_name);
	debugfs_remove(vmm->vmm_dbg_fs);
	osal_kfree((void *)vmm);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_create_vmm(struct arm_smmu_master *master, struct iommu_domain *domain)
{
	struct hobot_iovmm *vmm;

	if ((master == NULL) || (domain == NULL)) {
		osal_pr_err("%s: invalid paramter master: %pK, domain: %pK\n", __func__, master, domain);
		return -EINVAL;
	}

	vmm = hobot_iovmm_create_single_iovmm(master->device_name, domain);
	if (IS_ERR_OR_NULL((const void *)vmm)) {
		osal_pr_err("%s: Failed to create IOVM space of %s\n",
			__func__, master->device_name);
		return -ENOMEM;
	}
	master->vmm_data = (void *)vmm;
#ifdef __QNX__
	vmm->master = master;
#endif

	osal_pr_info("%s: create IOVMM device node : %s\n",
		__func__, master->device_name);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_destroy_vmm(struct arm_smmu_master *master)
{
	int32_t ret;
	struct hobot_iovmm *vmm;
	struct arm_smmu_device *smmu;

	if (master == NULL) {
		osal_pr_err("%s: invalid paramter master: %pK\n", __func__, master);
		return -EINVAL;
	}

	smmu = master->smmu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)master->vmm_data;

	ret = hobot_iovmm_destroy_single_iovmm(vmm);
	if (ret != 0) {
		osal_pr_err("%s: Fail to destroy iovmm.\n", __func__);
	}
	master->vmm_data = NULL;

	osal_pr_info("%s: destroy IOVMM device node : %s\n",
		__func__, master->device_name);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_iommu_debug_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct arm_smmu_device *smmu = (struct arm_smmu_device *)s->private;
	struct rb_node *n = NULL;

	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "%-32s: %-32s\n", "SMMU", dev_name(smmu->dev));
	seq_puts(s, "-------------------------------------------------------------------------\n");

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_mutex_lock(&smmu->streams_mutex);
	for (n = rb_first(&smmu->streams); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		struct arm_smmu_stream *streams = rb_entry(n, struct arm_smmu_stream, node);

		if (streams == NULL) {
			dev_err(smmu->dev, "the streams in streams rbtree is null\n");
			break;
		}
		seq_puts(s, "-------------------------------------------------------------------------\n");
#ifndef __QNX__
		seq_printf(s, "%-32s: %-32s, sid: %-32d\n", "Master", (streams->master != NULL) ?
			   dev_name(streams->master->dev) : "NULL", streams->id);
#else
		seq_printf(s, "%-32s: %-32s, sid: %-32d\n", "Master", (streams->master != NULL) ?
			   streams->master->device_name : "NULL", streams->id);
#endif

		if (streams->master != NULL) {
			struct arm_smmu_master *master = streams->master;
			seq_printf(s, "%-32s: %-32d\n", "Master Sid", streams->id);
			seq_printf(s, "%-32s: 0x%-32x\n", "stream num", master->num_streams);
			seq_printf(s, "%-32s: 0x%-32llx\n", "L1 CD table base", master->domain->s1_cfg.cdcfg.cdtab_dma);
			//seq_printf(s, "%-32s: 0x%-32llx\n", "L2 CD table base", master->domain->s1_cfg.cdcfg.l1_desc->l2ptr_dma);
			seq_printf(s, "%-32s: 0x%-32llx\n", "Page table base", master->domain->s1_cfg.cd.ttbr);
			seq_puts(s, "-------------------------------------------------------------------------\n");
		} else {
			dev_err(smmu->dev, "the master in streams is null\n");
			break;
		}
	}
	osal_mutex_unlock(&smmu->streams_mutex);

	seq_puts(s, "\n-------------------------------------------------------------------------\n");
	seq_puts(s, "SMMU device information:\n\n");
	seq_printf(s, "%-32s: 0x%-32llx\n", "cmdq base addr", smmu->cmdq.q.base_dma);
	seq_printf(s, "%-32s: 0x%-32llx\n", "eventq base addr", smmu->evtq.q.base_dma);
	seq_printf(s, "%-32s: 0x%-32lx\n", "pgsize_bitmap", smmu->pgsize_bitmap);
	seq_printf(s, "%-32s: 0x%-32llx\n", "STE base addr", smmu->strtab_cfg.strtab_dma);

	seq_puts(s, "-------------------------------------------------------------------------\n");

	return 0;
}

#ifndef __QNX__
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hobot_iovmm_pm_suspend_sync(struct device *dev)
{
	int32_t ret;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct arm_smmu_domain *smmu_domain;
	struct arm_smmu_device *smmu;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;
	smmu_domain = to_smmu_domain(domain);
	smmu = smmu_domain->smmu;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "%s: IOVMM: pm sync.\n", __func__);
	ret = pm_runtime_put_sync_suspend(smmu->dev);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_iovmm_pm_suspend_sync);

MODULE_DESCRIPTION("IOMMU API for ARM architected SMMUv3 implementations");
MODULE_AUTHOR("jiahui.zhang#horizon.ai");
MODULE_LICENSE("GPL");
#endif