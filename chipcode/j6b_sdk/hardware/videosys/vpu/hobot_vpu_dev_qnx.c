/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_vpu_dev: " fmt

#include "osal.h"
#include <stddef.h>
#include <sys/iofunc.h>
#include "inc/ion.h"
#include "qnx/osal_misc.h"
#include "qnx/osal_waitqueue.h"
#include "hobot_vpu_dev.h"
#include "hb_powman.h"

static struct hb_powman *vpu_powman;
#define VPU_CDEV_POOL_ATTR_MAX	192U	/* max instance * thread num */

#define vb_flags_to_mem_type(flags) ( ((flags) >> MEM_TYPE_OFFSET) & MEM_TYPE_MASK )
#define vb_flags_to_inst_idx(flags) ( ((flags) >> INST_IDX_OFFSET) & INST_IDX_MASK )
static inline bool check_vb_flags_is_work_buffer(uint32_t flags)
{
	uint32_t memtypes = vb_flags_to_mem_type(flags);
	return ( (memtypes == (uint32_t)ENC_WORK) || (memtypes == (uint32_t)DEC_WORK) );
}
static int32_t vpu_reserved_work_buffer_get(hb_vpu_dev_t *dev,
	hb_vpu_drv_buffer_t *vb, uint32_t inst_idx, uint32_t memtypes);
static int32_t vpu_reserved_work_buffer_put(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t *vb);

#if defined(ENABLE_QNX_SMMU)
static struct smmu_client *g_vpu_smmu;
static int32_t vpu_smmu_client_create(void)
{
	#define J6E_VPU_BASE	0x36020000
	#define J6E_VPU_SIZE	0x10000
	int ret = 0;
	uint64_t vpu_smmu_client_dev_info[][2] = {
		{J6E_VPU_BASE, J6E_VPU_SIZE},
	};

	g_vpu_smmu = smmu_client_create(vpu_smmu_client_dev_info, \
			(u32)sizeof(vpu_smmu_client_dev_info) / (u32)sizeof(vpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_STATIC_MAPPING);
	if (IS_ERR((void *)g_vpu_smmu)) {
		VPU_INFO("%s: vpu smmu client create failed.\n", __func__);
		return -EFAULT;
	}

	struct smmu_fixed_map_entry fixed_entry[] = {
		{
			.fixed_vaddr = 0xFE000000,
			.fixed_paddr = 0xFE000000,
			.mapping_len = 0x2000000,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0x20000000,
			.fixed_paddr = 0x400000000,
			.mapping_len = 0x68000000,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0x90000000,
			.fixed_paddr = 0x800000000,
			.mapping_len = 0x50000000,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
	};

	ret = g_vpu_smmu->smmu_fixed_map(g_vpu_smmu, fixed_entry, sizeof(fixed_entry) / sizeof(fixed_entry[0]));
	if (ret < 0) {
		VPU_ERR("%s: vpu smmu fixed map failed, %d.\n", __func__, ret);
		smmu_client_destroy(g_vpu_smmu);
		return -EFAULT;
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t vpu_smmu_client_register(struct device *dev, struct ion_client *client)
{
	if (dev == NULL || client == NULL) {
		VPU_ERR(" %s invalid param.\n", __func__);
		return -1;
	}

	if (g_vpu_smmu == NULL) {
		vpu_smmu_client_create();
		if (g_vpu_smmu == NULL) {
			VPU_ERR(" %s no smmu handle.\n", __func__);
			return -1;
		}
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->iommu = osal_kzalloc(sizeof(struct dev_iommu), 0);
	if (dev->iommu == NULL) {
		VPU_ERR(" %s no memory left\n", __func__);
		return -1;
	}

	dev->iommu->priv = g_vpu_smmu;
	client->smmu = g_vpu_smmu;
	return 0;
}

void vpu_smmu_client_unregister(struct device *dev, struct ion_client *client)
{
	if(dev->iommu != NULL) {
		dev->iommu->priv = NULL;
		osal_kfree(dev->iommu);
		dev->iommu = NULL;
	}
	if (client != NULL) {
		client->smmu = NULL;
	}
	if (g_vpu_smmu != NULL) {
		smmu_client_destroy(g_vpu_smmu);
		g_vpu_smmu = NULL;
	}
}
#endif /* end of ENABLE_QNX_SMMU */

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t vpu_instance_pool_init(hb_vpu_dev_t *dev)
{
	errno = 0;
	uint32_t tmp_flag = (uint32_t)O_RDWR | (uint32_t)O_CREAT | (uint32_t)O_TRUNC;
	dev->instance_pool.fd = shm_open("/tmp/vpu_inst_pool_shm", (int32_t)tmp_flag, 0600);
	if (dev->instance_pool.fd < 0) {
		VPU_ERR_DEV(dev->device, "shm_open error %s\n", strerror(errno));
		return -EBADFD;
	}
	ftruncate(dev->instance_pool.fd, (off_t)dev->instance_pool.size);
	uint32_t tmp_prot = (uint32_t)PROT_READ | (uint32_t)PROT_WRITE;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	dev->instance_pool.base =  (uint64_t)mmap((void *)0, (size_t)dev->instance_pool.size,
				(int32_t)tmp_prot, MAP_SHARED, dev->instance_pool.fd, (off_t)0);
	if (dev->instance_pool.base == 0UL) {
		VPU_ERR_DEV(dev->device, "shm_mmap error\n");
		close(dev->instance_pool.fd);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)memset((void *)dev->instance_pool.base, 0x0, dev->instance_pool.size);
	dev->instance_pool.phys_addr = dev->instance_pool.base;
	VPU_DBG_DEV(dev->device, "Shm buffer: fd = %d", dev->instance_pool.fd);
	return 0;
}

void vpu_instance_pool_deinit(hb_vpu_dev_t *dev)
{
	if (dev->instance_pool.base != 0UL) {
		VPU_DBG_DEV(dev->device, "free instance pool(address=0x%llx)\n", dev->instance_pool.base);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		munmap((void *)dev->instance_pool.base, dev->instance_pool.size);
	}
	if (dev->instance_pool.fd != 0) {
		close(dev->instance_pool.fd);
		dev->instance_pool.fd = 0;
	}
	dev->instance_pool.base = 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
uint32_t vpu_poll(struct file *filp, struct poll_table_struct *wait) /* PRQA S 5209 */
{
	hb_vpu_dev_t *dev;
	hb_vpu_priv_t *priv;
	uint32_t mask = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv = (hb_vpu_priv_t *)filp->private_data;
	dev = priv->vpu_dev;
	if (priv->inst_index >= MAX_NUM_VPU_INSTANCE) {
		VPU_ERR_DEV(dev->device, "Invalid instance index %d\n", priv->inst_index);
		return EINVAL;
	}
	uint32_t trig_flag = 0U;
	int64_t remain_event = 0;
	if (priv->is_irq_poll == 0U) {
		osal_spin_lock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		if (dev->poll_event[priv->inst_index] > 0) {
			trig_flag |= (uint32_t)_NOTIFY_COND_INPUT;
		}
		osal_spin_unlock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		VPU_DBG_DEV(dev->device, "[+]user trig_flag[%02d] = %d\n", priv->inst_index, trig_flag);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mask = (uint32_t)iofunc_notify(wait->ctp, wait->msg, 
			dev->poll_wait_q[priv->inst_index].notify, (int32_t)trig_flag, NULL, NULL);
		if (mask != (uint32_t)-1) {
			VPU_ERR("inst[%02d]: poll_wait_notify fail(%d).\n",
				priv->inst_index, mask);
			return mask;
		}
		osal_spin_lock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (dev->poll_event[priv->inst_index] > 0) {
			dev->poll_event[priv->inst_index]--;
		} else if (dev->poll_event[priv->inst_index] == LLONG_MIN) {
			dev->poll_event[priv->inst_index] = 0;
		}
		remain_event = dev->poll_event[priv->inst_index];
		osal_spin_unlock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		VPU_DBG_DEV(dev->device, "[-]user poll_wait[%02d] success, remain %d.\n", priv->inst_index, remain_event);
	} else {
		if (dev->poll_int_event[priv->inst_index] > 0) {
			trig_flag |= (uint32_t)_NOTIFY_COND_INPUT;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mask = (uint32_t)iofunc_notify(wait->ctp, wait->msg, 
			dev->poll_int_wait_q[priv->inst_index].notify, (int32_t)trig_flag, NULL, NULL);
		if (mask != (uint32_t)-1) {
			VPU_ERR("inst[%02d]: poll_wait_notify fail(%d).\n",
				priv->inst_index, mask);
			return mask;
		}
	}
	return mask;
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_alloc_dma_buffer(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t * vb)
{
	struct ion_handle * handle = NULL;
	struct ion_handle * pre_handle[MAX_RETRY_ALLOC] = {NULL, NULL, NULL, NULL, NULL};
	int32_t ret, i = 0, j;
	size_t size;
	void * vaddr;
	uint32_t memtypes;
	if ((vb == NULL) || (dev == NULL)) {
		VPU_ERR("Invalid parameters.(dev=%pK, vb=%pK)\n", dev, vb);
		return -EINVAL;
	}

	if (dev->vpu_ion_client == NULL) {
		VPU_ERR_DEV(dev->device, "VPU ion client is NULL.\n");
		return -EINVAL;
	}

	memtypes = (vb->flags >> MEM_TYPE_OFFSET) & MEM_TYPE_MASK;
	if ((memtypes == (uint32_t)DEC_BS) || (memtypes == (uint32_t)ENC_BS) ||
		(memtypes == (uint32_t)ENC_SRC) || (memtypes == (uint32_t)DEC_FB_LINEAR)) {
		vb->flags |= ((uint32_t)ION_FLAG_CACHED | (uint32_t)ION_FLAG_CACHED_NEEDS_SYNC);
	}

	do {
		handle = ion_alloc(dev->vpu_ion_client, vb->size, 0,
			ION_HEAP_CMA_RESERVED_MASK, vb->flags);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (IS_ERR_OR_NULL(handle)) {
			VPU_ERR_DEV(dev->device, "failed to allocate ion memory, ret = %pK.\n", handle);
			ret = (int32_t)PTR_ERR(handle);
			break;
		}

		ret = ion_phys(dev->vpu_ion_client, handle->id,
			(phys_addr_t *)&vb->phys_addr, &size);
		if (ret != 0) {
			VPU_ERR_DEV(dev->device, "failed to get ion phys address(ret=%d).\n", ret);
			ion_free(dev->vpu_ion_client, handle);
			break;
		}

		ret = vpu_check_physical_address(dev, vb->phys_addr, size);
		if (ret == 0) {
			break;
		}
		pre_handle[i] = handle;
		i++;
	} while (i < MAX_RETRY_ALLOC);

	for (j = 0; j < i; j++) {
		if (pre_handle[j] != NULL) {
			ion_free(dev->vpu_ion_client, pre_handle[j]);
		}
	}
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to allocate ion memory after %d times, ret = %d.\n",
			i, ret);
		return ret;
	}

	vaddr = ion_map_kernel(dev->vpu_ion_client, handle);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL(vaddr)) {
		VPU_ERR_DEV(dev->device, "failed to get ion virt address(ret=%d).\n", (int32_t)PTR_ERR(vaddr));
		ion_free(dev->vpu_ion_client, handle);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	vb->base = (uint64_t)vaddr;
	vb->virt_addr = (uint64_t)vaddr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	vb->handle = (int64_t)handle;
	vb->fd = 0;
	vb->share_id = handle->share_id;
	VPU_INFO_DEV(dev->device, "phys:0x%llx, vaddr:0x%llx, size:%u.\n", vb->phys_addr, vb->virt_addr, vb->size);
	return 0;
}

int32_t vpu_free_dma_buffer(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t * vb)
{
	struct ion_handle *handle;
	if ((vb == NULL) || (dev == NULL)) {
		VPU_ERR("Invalid parameters.(dev=%pK, vb=%pK)\n", dev, vb);
		return -EINVAL;
	}

	if (vb->base != 0UL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		handle = (struct ion_handle *)vb->handle;
		ion_unmap_kernel(dev->vpu_ion_client, handle);
		ion_free(dev->vpu_ion_client, handle);
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_alloc_physical_memory(struct file *filp,
				hb_vpu_dev_t *dev, u_long arg)
{
	hb_vpu_drv_buffer_pool_t *vbp;
	hb_vpu_drv_buffer_t tmp;
	int32_t ret;
	uint32_t inst_idx, memtypes;
	bool is_reserved_work_buffer;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = (int32_t)osal_copy_from_app((void *)&tmp,
			(const void __user*)arg,
			sizeof(hb_vpu_drv_buffer_t));
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to copy from user.\n");
		return -EFAULT;
	}

	ret = osal_sema_down_interruptible(&dev->vpu_sem);
	if (ret != 0) {
		return ret;
	}
	/* code review D6: Dynamic alloc memory to record allocated physical memory */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	vbp = (hb_vpu_drv_buffer_pool_t *)osal_kzalloc(sizeof(*vbp), OSAL_KMALLOC_ATOMIC);
	if (vbp == NULL) {
		osal_sema_up(&dev->vpu_sem);
		VPU_ERR_DEV(dev->device, "failed to allocate memory.\n");
		return -ENOMEM;
	}
	vbp->vb = tmp;

	is_reserved_work_buffer = check_vb_flags_is_work_buffer(vbp->vb.flags);
	// VPU_DBG_DEV(dev->device, "inst[%02d] Try to Get buffer(type=%d).\n", inst_idx, memtypes);
	if (!is_reserved_work_buffer) {
		ret = vpu_alloc_dma_buffer(dev, &(vbp->vb));
	} else {
		inst_idx = vb_flags_to_inst_idx(vbp->vb.flags);
		memtypes = vb_flags_to_mem_type(vbp->vb.flags);
		ret = vpu_reserved_work_buffer_get(dev, &(vbp->vb), inst_idx, memtypes);
	}
	if (ret != 0) {
		osal_kfree((void *)vbp);
		osal_sema_up(&dev->vpu_sem);
		VPU_ERR_DEV(dev->device, "failed to allocate dma buffer.\n");
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = (int32_t)osal_copy_to_app((void __user *)arg, (void *)&(vbp->vb),
			sizeof(hb_vpu_drv_buffer_t));
	if (ret != 0) {
		if (!is_reserved_work_buffer) {
			(void)vpu_free_dma_buffer(dev, &(vbp->vb));
		} else {
			(void)vpu_reserved_work_buffer_put(dev, &(vbp->vb));
		}
		osal_kfree((void *)vbp);
		osal_sema_up(&dev->vpu_sem);
		VPU_ERR_DEV(dev->device, "failed to copy to user.\n");
		return -EFAULT;
	}

	if (!is_reserved_work_buffer) {
		vbp->filp = filp;
		osal_spin_lock(&dev->vpu_spinlock);
		osal_list_add(&vbp->list, &dev->vbp_head);
		osal_spin_unlock(&dev->vpu_spinlock);
	} else {
		osal_kfree((void *)vbp);
		vbp = NULL;
	}

	osal_sema_up(&dev->vpu_sem);

	return ret;
}

int32_t vpu_free_physical_memory(
				hb_vpu_dev_t *dev, u_long arg)
{
	hb_vpu_drv_buffer_pool_t *vbp, *n;
	hb_vpu_drv_buffer_t vb;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = (int32_t)osal_copy_from_app((void *)&vb,
			(const void __user *) arg,
			sizeof(hb_vpu_drv_buffer_t));
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to copy from user.\n");
		return -EACCES;
	}

	ret = osal_sema_down_interruptible(&dev->vpu_sem);
	if (ret != 0) {
		return ret;
	}

	if (check_vb_flags_is_work_buffer(vb.flags)) {
		(void)vpu_reserved_work_buffer_put(dev, &vb);
		osal_sema_up(&dev->vpu_sem);
		return 0;
	}

	(void)vpu_free_dma_buffer(dev, &vb);

	osal_spin_lock(&dev->vpu_spinlock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_list_for_each_entry_safe(vbp, n, &dev->vbp_head, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
		list) {
		if (vbp->vb.base == vb.base) {
			osal_list_del(&vbp->list);
			osal_kfree((void *)vbp);
			break;
		}
	}
	osal_spin_unlock(&dev->vpu_spinlock);

	osal_sema_up(&dev->vpu_sem);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_reserved_work_buffer_init(const struct platform_device *pdev, hb_vpu_dev_t *dev)
{
	int32_t ret = 0;
	uint64_t i, vpu_instance_limit, tmp_offset = 0;

	hb_vpu_drv_buffer_t *vbwork = &dev->codec_mem_reserved3;
	(void)memset((void *)vbwork, 0x00, sizeof(*vbwork));
	// vbwork->size = (uint32_t)SIZE_WORK;
	vpu_instance_limit = (uint64_t)dev->instance_limit;
	vbwork->size = (uint32_t)(vpu_instance_limit*(WAVE521DEC_WORKBUF_SIZE+WAVE521ENC_WORKBUF_SIZE));
	vbwork->flags = (VPU_ION_TYPE << VPU_ION_TYPE_BIT_OFFSET) | 0U;
	ret = vpu_alloc_dma_buffer(dev, vbwork);
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to alloc work memory.\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = ion_iommu_map_ion_phys(dev->device, vbwork->phys_addr,
			vbwork->size, &vbwork->iova, IOMMU_READ | IOMMU_WRITE);
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to map work phys.\n");
		(void)vpu_free_dma_buffer(dev, vbwork);
		return ret;
	}

	for (i = 0; i < vpu_instance_limit; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tmp_offset = (uint64_t)i * (uint64_t)WAVE521DEC_WORKBUF_SIZE;
		dev->dec_work_memory[i].base = vbwork->base + tmp_offset;
		dev->dec_work_memory[i].phys_addr = vbwork->phys_addr + tmp_offset;
		dev->dec_work_memory[i].iova = vbwork->iova + tmp_offset;
		dev->dec_work_memory[i].size = WAVE521DEC_WORKBUF_SIZE;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		// VPU_INFO_DEV(&pdev->dev, "Reserverd Codec Dec MEM[%02d] phys 0x%llx, iova 0x%llx, size %d\n",
		// 	i, dev->dec_work_memory[i].phys_addr, dev->dec_work_memory[i].iova, dev->dec_work_memory[i].size);
	}
	for (i = 0; i < vpu_instance_limit; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tmp_offset = (uint64_t)vpu_instance_limit * (uint64_t)WAVE521DEC_WORKBUF_SIZE + (uint64_t)i * (uint64_t)WAVE521ENC_WORKBUF_SIZE;
		dev->enc_work_memory[i].base = vbwork->base + tmp_offset;
		dev->enc_work_memory[i].phys_addr = vbwork->phys_addr + tmp_offset;
		dev->enc_work_memory[i].iova = vbwork->iova + tmp_offset;
		dev->enc_work_memory[i].size = WAVE521ENC_WORKBUF_SIZE;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		// VPU_INFO_DEV(&pdev->dev, "Reserverd Codec Enc MEM[%02d] phys 0x%llx, iova 0x%llx, size %d\n",
		// 	i, dev->enc_work_memory[i].phys_addr, dev->enc_work_memory[i].iova, dev->enc_work_memory[i].size);
	}

	VPU_DEBUG("Init Work memory physaddr=0x%llx, virt=size=0x%llx, success.\n", vbwork->phys_addr, vbwork->virt_addr, vbwork->size);
	return ret;
}

void vpu_reserved_work_buffer_deinit(hb_vpu_dev_t *dev)
{
	hb_vpu_drv_buffer_t *vbwork = &dev->codec_mem_reserved3;
	if (vbwork->iova != 0U) {
		ion_iommu_unmap_ion_phys(dev->device,
			(dma_addr_t)vbwork->iova, vbwork->size);
	}
	if ((vbwork->base != 0UL) && (vbwork->phys_addr != 0UL)) {
		(void)vpu_free_dma_buffer(dev, vbwork);
	}
	(void)memset((void *)vbwork, 0x00, sizeof(*vbwork));
}

// Notes: can't operate other instance work buffer
static void vpu_reset_work_buffer_memory(hb_vpu_drv_buffer_t *reserved, hb_vpu_drv_buffer_t *work_buf)
{
	uint64_t offset = work_buf->phys_addr - reserved->phys_addr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memset((void *)reserved->virt_addr + (uint32_t)offset, 0, work_buf->size);
}

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t vpu_reserved_work_buffer_get(hb_vpu_dev_t *dev,
	hb_vpu_drv_buffer_t *vb, uint32_t inst_idx, uint32_t memtypes)
{
	if (memtypes == (uint32_t)DEC_WORK) {
		if (vb->size == dev->dec_work_memory[inst_idx].size) {
			vb->phys_addr = dev->dec_work_memory[inst_idx].phys_addr;
			vb->iova = dev->dec_work_memory[inst_idx].iova;
			/* reset work buffer memory to zero */
			vpu_reset_work_buffer_memory(&dev->codec_mem_reserved3, &dev->dec_work_memory[inst_idx]);
			VPU_DBG_DEV(dev->device, "inst[%02d] DEC_WORK memory reset.\n", inst_idx);
		} else {
			VPU_ERR_DEV(dev->device, "Invalid DEC_WORK size, size = %d.\n", vb->size);
			return -EINVAL;
		}
	} else {
		if (vb->size == dev->enc_work_memory[inst_idx].size) {
			vb->phys_addr = dev->enc_work_memory[inst_idx].phys_addr;
			vb->iova = dev->enc_work_memory[inst_idx].iova;
			/* reset work buffer memory to zero */
			vpu_reset_work_buffer_memory(&dev->codec_mem_reserved3, &dev->enc_work_memory[inst_idx]);
			VPU_DBG_DEV(dev->device, "inst[%02d] ENC_WORK memory reset.\n", inst_idx);
		} else {
			VPU_ERR_DEV(dev->device, "Invalid ENC_WORK size, size = %d.\n", vb->size);
			return -EINVAL;
		}
	}
	return 0;
}

static int32_t vpu_reserved_work_buffer_put(hb_vpu_dev_t *dev, hb_vpu_drv_buffer_t *vb)
{
	return 0;
}

bool test_phys_addr_is_reserved(hb_vpu_dev_t *dev, uint64_t phys_addr)
{
	return false;	/* work buffer allocated by ion_alloc. */
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_init_system_mem(struct platform_device *pdev,
						hb_vpu_dev_t *dev)
{
	dev->vpu_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (dev->vpu_mem == NULL) {
		VPU_ERR_DEV(&pdev->dev, "failed to get memory resource\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->regs_base = (void *)mmap_device_io(resource_size(dev->vpu_mem), dev->vpu_mem->start);
	if (dev->regs_base == NULL) {		// check return val.
		VPU_ERR_DEV(&pdev->dev, "failed to ioremap address region\n");
		return -ENOENT;
	}

	// PRQA S 3432,4543,4403,4558,4542,1861,3344 ++
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	VPU_DBG_DEV(&pdev->dev,
		"vpu IO memory resource: physical base addr = 0x%llx,"
		"virtual base addr = %pK\n", dev->vpu_mem->start,
		dev->regs_base);
	// PRQA S 3432,4543,4403,4558,4542,1861,3344 --
	return 0;
}

void vpu_deinit_system_mem(hb_vpu_dev_t *dev)
{
	if (dev->regs_base != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		munmap_device_io((_Uintptrt)dev->regs_base, resource_size(dev->vpu_mem));
		dev->regs_base = NULL;
	}
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hb_powman_pm_ops vpu_pm_ops  = {
   .suspend = vpu_suspend,
   .resume = vpu_resume,
};

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_init_system_device(const struct platform_device *pdev,
						hb_vpu_dev_t *dev, struct file_operations *fops)
{
	int32_t err;

	(void)snprintf(dev->dev_name, sizeof(dev->dev_name), "%s", VPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (dev->hw_idx > 0) {
		(void)snprintf(dev->dev_name, sizeof(dev->dev_name), "%s%d", VPU_DEV_NAME, dev->hw_idx);
	}
#endif

	dev->vpu_cdev.io_size = 4096;
	dev->vpu_cdev.pool_attr.maximum = VPU_CDEV_POOL_ATTR_MAX;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->major = (uint32_t)MAJOR(dev->vpu_dev_num);
	// dev->minor = (uint32_t)MINOR(dev->jpu_dev_num);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	err = qnx_drv_register_ops_unlocked(&dev->vpu_cdev, dev->dev_name, MKDEV(dev->major, 1), fops);
	if (err != 0) {
		VPU_ERR("%s: add %s cdev failed, ret(%d)\n", __func__, dev->dev_name, err);
		return err;
	}
	dev->cdev_allocted = 1U;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	vpu_powman = hb_powman_register((struct device *)&pdev->dev, "vpu", 100 + (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST, &vpu_pm_ops);
	if (vpu_powman == NULL) {
		VPU_ERR("%s: hb_powman_register fail\n", __func__);
	}

	VPU_INFO("%s done.\n", __func__);

	return err;
}

void vpu_deinit_system_device(hb_vpu_dev_t *dev)
{
	if (vpu_powman != NULL) {
		hb_powman_unregister(vpu_powman);
		vpu_powman = NULL;
	}

	if (dev->cdev_allocted != 0U) {
		qnx_drv_unregister(&dev->vpu_cdev);
		dev->cdev_allocted = 0;
	}
}