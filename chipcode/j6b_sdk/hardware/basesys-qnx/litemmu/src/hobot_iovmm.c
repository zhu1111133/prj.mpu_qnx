/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_iovmm: " fmt

#include <linux/slab.h>
#include <linux/debugfs.h>
#include <linux/dma-mapping.h>
#include <linux/pm_runtime.h>

#include "hobot_iommu.h"

// call this with lock
static dma_addr_t add_iovm_region(struct hobot_iovmm *vmm,
					dma_addr_t start, phys_addr_t phys, size_t size)
{
	struct hobot_vm_region *region;

	/* code review D6: Dynamic alloc memory to record mapped iovm region */
	region = (struct hobot_vm_region *)kzalloc(sizeof(*region), GFP_ATOMIC);
	if (region == NULL)
		return 0;

	INIT_LIST_HEAD(&region->list);
	region->start = start;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	region->size = PAGE_ALIGN(size);
	region->dummy_size = region->size - size;
	region->phys = phys;

	list_add(&region->list, &vmm->vm_list);

	return start;
}

/* code review E1: No need to return value */
// call this with lock
static void remove_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == iova) && (region->size == size)) {
			list_del(&region->list);
			kfree((void *)region);
			return;
		}
	}
}

// call this with lock
static struct hobot_vm_region *find_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == iova) &&
			((region->size - region->dummy_size) == size)) {
			return region;
		}
	}

	return NULL;
}

/* code review E1: No need to return value */
// call this with lock
static void clear_iovm_region(const struct hobot_iovmm *vmm)
{
	struct hobot_vm_region *region, *tmp_region;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
			list_del(&region->list);
			kfree((void *)region);
	}
}

#if 0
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
struct iommu_domain *hobot_iovmm_get_domain_from_dev(struct device *dev)
{
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if (vmm == NULL) {
		dev_err(dev, "%s: IOVMM not found\n", __func__);
		return NULL;
	}

	return vmm->domain;
}

dma_addr_t hobot_iovmm_map_sg(struct device *dev, struct scatterlist *sg,
			size_t size, enum dma_data_direction direction, int32_t prot)
{
	dma_addr_t addr, start;
	phys_addr_t phys, mapped_phys;
	size_t mapped_size = 0;
	int32_t ret;
	size_t input_size;
	unsigned long flags;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	size_t len;

	if ((vmm == NULL) || (vmm->domain == NULL) || (sg == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found or invalid sg.\n",
			__func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		return -EINVAL;/*PRQA S 2890*//*kernel macro*/
	}

	domain = vmm->domain;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	input_size = PAGE_ALIGN(size);
	phys = sg_phys(sg);
	start = phys & dma_get_mask(dev);

	addr = start;

	// now we only support contiguous buffer, so ignore sg list
	len = sg->length;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	len = PAGE_ALIGN(len);

	if (len > (input_size - mapped_size))
		len = input_size - mapped_size;

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = iommu_map(domain, addr, phys, len, prot);
	if (ret != 0) {
		dev_err(dev, "%s: iommu_map failed w/ err: %d\n", __func__, ret);
	} else {
		mapped_size += len;
	}

	if (mapped_size < input_size) {
		if (ret == 0) {
			ret = -EINVAL;
		}
		(void)iommu_unmap(domain, start, mapped_size);

		dev_err(dev,
			"%s: Failed(%d) to map IOVMM REGION %pa (SIZE: %#zx, mapped: %#zx)\n",
			__func__, ret, &start, input_size, mapped_size);
		return (dma_addr_t)ret;/*PRQA S 2897*//*kernel macro*/
	}
#endif

	mapped_phys = iommu_iova_to_phys(vmm->domain, start);
	if (mapped_phys != phys) {
		ret = -EINVAL;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(void)iommu_unmap(domain, start, mapped_size);
#endif
		dev_err(dev,
			"%s: Failed(%d) to map same IOVMM REGION %pa (SIZE: %#zx, mapped_phys: 0x%llx, phys: 0x%llx)\n",
			__func__, ret, &start, input_size, mapped_phys, phys);
		return (dma_addr_t)ret;/*PRQA S 2896*//*kernel macro*/
	}
	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_map++;
	// Consider the sg list
	if (add_iovm_region(vmm, start, phys, size) != start) {
		spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(void)iommu_unmap(domain, start, mapped_size);
#endif
		dev_err(dev, "%s: Failed to add iovm region!\n", __func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		return -EFAULT;/*PRQA S 2890*//*kernel macro*/
	}
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
	dev_dbg(dev, "%s: IOVMM iova 0x%llx to phys 0x%llx, size (%#zx) bytes\n", __func__,/*PRQA S 0685, 1294*//*kernel function*/
		start, mapped_phys, input_size);
	return start;
}

int32_t hobot_iovmm_unmap_sg(struct device *dev, dma_addr_t iova, size_t size)
{
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	size_t unmap_size;
#endif
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct hobot_vm_region *region;
	unsigned long flags;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}

	spin_lock_irqsave(&vmm->vmlist_lock, flags); /* PRQA S 2996 *//*kernel function*/
	region = find_iovm_region(vmm, iova, size);
	if (region == NULL) {
		spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		dev_err(dev, "%s: Can't find vmm region 0x%llx %ld\n", __func__,
			iova, size);
		return -EINVAL;
	}
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	domain = vmm->domain;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	unmap_size = iommu_unmap(domain, iova, region->size);
	if (unlikely(unmap_size != size)) {
		dev_err(dev,
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %llx, unmapped: %zx)\n", __func__,
			region->size, iova, unmap_size);
		return -EINVAL;
	}
#endif

	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_unmap++;
	remove_iovm_region(vmm, iova, region->size);
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	return 0;
}

dma_addr_t hobot_iovmm_map_page(struct device *dev,
		phys_addr_t pyhs_addr, size_t size,
		enum dma_data_direction direction, int32_t iommu_prot)
{
	dma_addr_t start;
	phys_addr_t phys, mapped_phys;
	size_t len;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	int32_t ret;
	unsigned long flags;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		return -EINVAL;/*PRQA S 2890*//*kernel macro*/
	}

	domain = vmm->domain;
	phys = pyhs_addr;
	start = phys & dma_get_mask(dev);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS]
	len = PAGE_ALIGN(size);

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = iommu_map(domain, start, phys, len, iommu_prot);
	if (ret != 0) {
		dev_err(dev, "%s: iommu_map failed w/ err: %d\n", __func__, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		return -EINVAL;/*PRQA S 2890*//*kernel macro*/
	}
#endif

	mapped_phys = iommu_iova_to_phys(vmm->domain, start);
	if (mapped_phys != phys) {
		ret = -EINVAL;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(void)iommu_unmap(domain, start, len);
#endif
		dev_err(dev,
			"%s: Failed(%d) to map same IOVMM REGION %pa (SIZE: %#zx, mapped_phys: 0x%llx, phys: 0x%llx)\n",
			__func__, ret, &start, len, mapped_phys, phys);
		return (dma_addr_t)ret;/*PRQA S 2896*//*kernel macro*/
	}

	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_map++;
	if (add_iovm_region(vmm, start, phys, size) != start) {
		spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
		(void)iommu_unmap(domain, start, len);
#endif
		dev_err(dev, "%s: Failed to add iovm region!\n", __func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
		return -EFAULT;/*PRQA S 2890*//*kernel macro*/
	}
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS]
	dev_dbg(dev, "%s: IOVMM iova 0x%llx to phys 0x%llx, size (%#zx) bytes\n", __func__,/*PRQA S 0685, 1294*//*kernel function*/
		start, iommu_iova_to_phys(vmm->domain, start), size);

	return start;
}

int32_t hobot_iovmm_unmap_page(struct device *dev,
		dma_addr_t iova, size_t size)
{
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	size_t unmap_size;
#endif
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct hobot_vm_region *region;
	unsigned long flags;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -EINVAL;
	}

	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	region = find_iovm_region(vmm, iova, size);
	if (region == NULL) {
		spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
		dev_err(dev, "%s: Can't find vmm region 0x%llx %ld\n", __func__,
			iova, size);
		return -EINVAL;
	}
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	domain = vmm->domain;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	unmap_size = iommu_unmap(domain, iova, region->size);
	if (unlikely(unmap_size != region->size)) {
		dev_err(dev,
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %llx, unmapped: %zx)\n", __func__,
			region->size, iova, unmap_size);
		return -EINVAL;
	}
#endif
	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_unmap++;
	remove_iovm_region(vmm, iova, region->size);
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	return 0;
}

int32_t hobot_iovmm_reset_mapping(struct device *dev)
{
	int32_t ret;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	unsigned long flags;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;
	dev_info(dev, "%s: IOVMM: Reset all mapping.\n", __func__);
	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	ret = hobot_iommu_reset_mapping(domain);
	if (ret == 0) {
		clear_iovm_region(vmm);
	}
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	return ret;
}

int32_t hobot_iovmm_save_mapping(struct device *dev)
{
	int32_t ret;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;
	dev_info(dev, "%s: IOVMM: save all mapping.\n", __func__);
	ret = hobot_iommu_save_mapping(domain);

	return ret;
}

int32_t hobot_iovmm_restore_mapping(struct device *dev)
{
	int32_t ret;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;
	dev_info(dev, "%s: IOVMM: Restore all mapping.\n", __func__);
	ret = hobot_iommu_restore_mapping(domain);

	return ret;
}

/**
 * Purpose: LiteMMU debug fs dirctory entry of IOVMM
 * Value: struct dentry
 * Range: NA
 * Attention: NA
 */
static struct dentry *hobot_iovmm_debugfs_root;

int32_t hobot_iovmm_create_debugfs(void)
{
	int32_t ret = 0;
	hobot_iovmm_debugfs_root = debugfs_create_dir("iovmm", NULL);
	if (hobot_iovmm_debugfs_root == NULL) {
		(void)pr_err("%s: Failed to create debugfs entry\n", __func__);
		ret = -1;
	} else {
		(void)pr_info("%s: Created debugfs entry at debugfs/iovmm\n", __func__);
	}

	return ret;
}

static int32_t hobot_iovmm_debug_show(struct seq_file *s, void *unused)
{
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	struct hobot_vm_region *pos;
	struct hobot_iommu_domain *hobot_domain;
	struct hobot_iommu *iommu;
	unsigned long flags;
	int32_t i = 0;

	seq_printf(s, "%.6s  %10.s  %10.s  %10.s  %10.s\n",
			"REGION", "VASTART", "PHSTART", "SIZE", "DUMMYSIZE");
	seq_puts(s, "------------------------------------------------------\n");
	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS]
	list_for_each_entry(pos, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		seq_printf(s, "  %d:     %#llx     %#llx     %#zx      %#zx\n",
				i, pos->start, pos->phys, pos->size, pos->dummy_size);
		i++;
	}
	seq_puts(s, "------------------------------------------------------\n");
	seq_printf(s, "Total number of mappings  : %d\n"
		"Total number of unmappings: %d\n",
		vmm->num_map, vmm->num_unmap);
	hobot_domain = hobot_iommu_to_hobot_domain(vmm->domain);
	iommu = hobot_domain->hobot_iommu;
	if (iommu != NULL) {
		hobot_iommu_dump_reg(s, iommu);
	}

	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/

	return 0;
}

static int32_t hobot_iovmm_debug_open(struct inode *inode, struct file *file)
{
	return single_open(file, hobot_iovmm_debug_show, inode->i_private);
}

static ssize_t hobot_iovmm_debug_write(struct file *filp, const char __user *p,
				size_t len, loff_t *off)
{
	struct seq_file *s = (struct seq_file *)filp->private_data;
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	unsigned long flags;

	/* clears the map count in IOVMM */
	spin_lock_irqsave(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_map = 0;
	vmm->num_unmap = 0;
	spin_unlock_irqrestore(&vmm->vmlist_lock, flags);/*PRQA S 2996*//*kernel function*/
	return (ssize_t)len;
}

static const struct file_operations hobot_iovmm_debug_fops = {
	.open = hobot_iovmm_debug_open,
	.read = seq_read,
	.write = hobot_iovmm_debug_write,
	.llseek = seq_lseek,
	.release = single_release,
};

struct hobot_iovmm *hobot_iovmm_create_single_iovmm(struct device *dev,
		const char *name, struct iommu_domain *domain)
{
	struct hobot_iovmm *vmm;
	int32_t ret;

	if (dev == NULL) {
		//coverity[misra_c_2012_rule_17_7_violation:SUPPRESS]
		pr_err("%s: Dev is NULL.\n", __func__);
		return ERR_PTR(-EINVAL);
	}
	if (name == NULL) {
		//coverity[misra_c_2012_rule_17_7_violation:SUPPRESS]
		pr_err("%s: Name is NULL.\n", __func__);
		return ERR_PTR(-EINVAL);
	}
	if (domain == NULL) {
		//coverity[misra_c_2012_rule_17_7_violation:SUPPRESS]
		dev_err(dev, "%s: Domian is NULL.", __func__);
		return ERR_PTR(-EINVAL);
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS]
	vmm = (struct hobot_iovmm *)kzalloc(sizeof(*vmm), GFP_KERNEL);
	if (vmm == NULL) {
		ret = -ENOMEM;
		dev_err(dev, "%s: IOVMM(%s): Failed to create IOVMM (%d)\n",
			__func__, name, ret);
		return (struct hobot_iovmm *)ERR_PTR(ret);
	}

	vmm->domain = domain;
	vmm->domain_name = name;
	spin_lock_init(&vmm->vmlist_lock);/*PRQA S 3334*//*kernel function*/

	INIT_LIST_HEAD(&vmm->vm_list);

	if (hobot_iovmm_debugfs_root != NULL) {
		vmm->vmm_dbg_fs = debugfs_create_file(vmm->domain_name, 0664,
				hobot_iovmm_debugfs_root, (void *)vmm, &hobot_iovmm_debug_fops);
		if (vmm->vmm_dbg_fs == NULL) {
			kfree((void *)vmm);
			dev_err(dev, "%s: Failed to create vmm debug fs.\n", __func__);
			ret = -EFAULT;
			return (struct hobot_iovmm *)ERR_PTR(ret);
		}
	}

	dev_info(dev, "%s: IOVMM(%s): Created IOVMM\n", __func__, name);
	return vmm;
}

int32_t hobot_iovmm_destroy_single_iovmm(struct device *dev,
		struct hobot_iovmm *vmm)
{
	if (dev == NULL) {
		//coverity[misra_c_2012_rule_17_7_violation:SUPPRESS]
		pr_err("%s: Dev is NULL.\n", __func__);
		return -EINVAL;
	}
	if (vmm == NULL) {
		//coverity[misra_c_2012_rule_17_7_violation:SUPPRESS]
		pr_err("%s: vmm is NULL.\n", __func__);
		return -EINVAL;
	}

	dev_info(dev, "%s: IOVMM(%s): Destroy IOVMM\n", __func__, vmm->domain_name);
	debugfs_remove(vmm->vmm_dbg_fs);
	kfree((void *)vmm);

	return 0;
}

int32_t hobot_iovmm_pm_suspend_sync(struct device *dev)
{
	int32_t ret;
	struct iommu_domain *domain;
	struct hobot_iovmm *vmm = hobot_iommu_get_iovmm(dev);
	struct hobot_iommu_domain *hobot_domain;
	struct hobot_iommu *iommu;

	if ((vmm == NULL) || (vmm->domain == NULL)) {
		dev_err(dev, "%s: IOVMM/IOVMM domain not found\n", __func__);
		return -ENODEV;
	}
	domain = vmm->domain;
	hobot_domain = hobot_iommu_to_hobot_domain(domain);
	iommu = hobot_domain->hobot_iommu;
	dev_info(dev, "%s: IOVMM: pm sync.\n", __func__);
	ret = pm_runtime_put_sync_suspend(iommu->dev);

	return ret;
}
//coverity[misra_c_2012_rule_8_3_violation:SUPPRESS]
EXPORT_SYMBOL(hobot_iovmm_pm_suspend_sync);

