/**
 * @file bpu_drv_linux.c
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
#include <linux/uaccess.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <asm/cacheflush.h>
#include <linux/interrupt.h>
#include <linux/of_address.h>
#include <linux/dma-map-ops.h>
#include <linux/random.h>
#include "../ion/ion.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core_hp.h"

/* Use for diagnose report payload code */
#define DIAG_ID	213

#define DFT_ID_INFO_MEM_SIZE (0x200000)
#define ION_ALLOC_ALIGN (0x20)

BLOCKING_NOTIFIER_HEAD(bpu_notifier_chain);

/**
 * @NO{S04E02C01I}
 * @brief register callback to notifier chain
 *
 * @param[in] nb: call back function
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_notifier_register(struct notifier_block *nb)
{
	return (int32_t)blocking_notifier_chain_register(&bpu_notifier_chain, nb);
}
EXPORT_SYMBOL(bpu_notifier_register);

/**
 * @NO{S04E02C01I}
 * @brief unregister callback from notifier chain
 *
 * @param[in] nb: call back function
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_notifier_unregister(struct notifier_block *nb)
{
	return (int32_t)blocking_notifier_chain_unregister(&bpu_notifier_chain, nb);
}
EXPORT_SYMBOL(bpu_notifier_unregister);

/**
 * @brief notifier functions in chain
 *
 * @param[in] val: params to callback function
 * @param[in] v: params to callback function
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_notifier_notify(uint64_t val, void *v)
{
	return (int32_t)blocking_notifier_call_chain(&bpu_notifier_chain,
			(unsigned long)val, v);
}

/**
 * @NO{S04E02C01I}
 * @brief alloc memory for bpu
 *
 * @param[in] size: memory size
 * @param[in] paddr: physical address
 * @param[in] vaddr: virtual address
 * @param[in] handle: ion handle
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_memory_allocate(size_t size, uint64_t *paddr,
		void **vaddr, uint64_t *handle)
{
	struct ion_handle *tmp_handle;
	int32_t ret = 0;
	size_t mem_size;

	if (g_bpu->mem_client == NULL) {
		bpu_pr_err("%s: NO BPU ION client found for allocate!!\n", __func__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	tmp_handle = ion_alloc(g_bpu->mem_client, size, (size_t)ION_ALLOC_ALIGN,
			(uint32_t)ION_HEAP_CARVEOUT_MASK, (uint32_t)12 << 16u);
	if (IS_ERR_OR_NULL((void *)tmp_handle)) {
		bpu_pr_err("%s: Create bpu ion alloc failed size[%d]!!\n", __func__, size);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ret = ion_phys(g_bpu->mem_client, tmp_handle->id, paddr, &mem_size);
	if (ret != 0) {
		bpu_pr_err("%s: bpu ion get phys failed!!\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		ion_free(g_bpu->mem_client, tmp_handle);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	*vaddr = ion_map_kernel(g_bpu->mem_client, tmp_handle);
	if (IS_ERR((void *)vaddr)) {
		bpu_pr_err("%s: bpu ion map kernel failed!!\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		ion_free(g_bpu->mem_client, tmp_handle);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	*handle = (uint64_t)tmp_handle;

	return 0;
}
EXPORT_SYMBOL(bpu_memory_allocate);


/**
 * @NO{S04E02C01I}
 * @brief free memory alloced by bpu_memory_allocate
 *
 * @param[in] size: memory size
 * @param[in] paddr: physical address
 * @param[in] vaddr: virtual address
 * @param[in] handle: ion handle
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_memory_free(size_t size, uint64_t paddr,
		void *vaddr, uint64_t handle)
{
	struct ion_handle *tmp_handle;

	if (g_bpu->mem_client == NULL) {
		bpu_pr_err("%s: NO BPU ION client found for free!!\n", __func__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_handle = (struct ion_handle *)handle;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_unmap_kernel(g_bpu->mem_client, tmp_handle);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_free(g_bpu->mem_client, tmp_handle);

	return 0;
}
EXPORT_SYMBOL(bpu_memory_free);



/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @return the VFS ioctl callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static long bpu_ioctl(struct file *filp,
		uint32_t cmd, unsigned long arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *tmp_user = (struct bpu_user *)filp->private_data;
	int ret;

	ret = bpu_ioctl_impl(tmp_user, cmd, arg);

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops poll callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] wait: linux vps poll table pointer
 *
 * @return the VFS poll callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	uint32_t mask = 0;

	poll_wait(filp, &buser->poll_wait, wait);
	osal_mutex_lock(&buser->m_lock);

	if (buser->update > 0) {
		mask |= (u32)POLLIN | (u32)POLLRDNORM;
		buser->update = 0;
	}

	mutex_unlock(&buser->m_lock);

	return mask;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_read(struct file *filp,
		char __user *buf, size_t len, loff_t *f_pos)
{
	//struct bpu_user *user = (struct bpu_user *)filp->private_data;

	//return bpu_read_with_user(NULL, user, buf, len);
	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *f_pos)
{
	//struct bpu_user *user = (struct bpu_user *)filp->private_data;

	//return bpu_write_with_user(NULL, user, buf, len);
	return 0;
}

/**
 * @brief bpu framework id info memory map to user
 *
 * @param[in] bpu: bpu framework pointer
 * @param[in] vma: linux vm map vm area struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_ids_info_mmap(struct bpu *bpu, struct vm_area_struct *vma)
{
	int32_t ret;

	if (bpu == NULL) {
		bpu_pr_err("BPU invalid mmap bpu\n");
		return -EINVAL;
	}

	if ((bpu->id_info_mem.size == 0u) || (bpu->id_info_mem.phy_addr) == 0u) {
		return -ENXIO;
	}

	if (vma == NULL) {
		bpu_pr_err("BPU invalid mmap vma\n");
		return -EINVAL;
	}

	if (vma->vm_end - vma->vm_start != bpu->id_info_mem.size) {
		bpu_pr_err("BPU invalid mmap size\n");
		return -EINVAL;
	}

	vma->vm_flags |= (u64)VM_LOCKED;
	vma->vm_flags |= (u64)VM_DONTEXPAND;
	vma->vm_flags |= (u64)VM_PFNMAP;
	vma->vm_flags |= (u64)VM_WRITE;
	vma->vm_flags |= (u64)VM_DONTCOPY;

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);

	ret = remap_pfn_range(vma, vma->vm_start, bpu->id_info_mem.phy_addr >> PAGE_SHIFT,
			vma->vm_end - vma->vm_start, vma->vm_page_prot);
	if (ret != 0) {
		bpu_pr_err("BPU mmap pfn range failed\n");
		return ret;
	}

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief bpu framework deivce fops mmap callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] vma: linux vm map vm area struct pointer
 *
 * @return the VFS mmap callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_mmap(struct file *filp, struct vm_area_struct *vma)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;

	if (buser == NULL) {
		bpu_pr_err("BPU invalid mmap user\n");
		return -EINVAL;
	}

	if (buser->version != 0xabcdefau) {
		return -EPERM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	return bpu_ids_info_mmap((struct bpu *)buser->host, vma);
}

/**
 * @NO{S04E02C01I}
 * @brief  bpu framework deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_open(struct inode *ind, struct file *filp)
{
	struct bpu *bpu_dev = (struct bpu *)container_of(filp->private_data, struct bpu, miscdev);
	struct bpu_user *buser;
	uint64_t flags;
	int32_t ret;

	mutex_lock(&bpu_dev->m_lock);
	if (atomic_read(&bpu_dev->open_counter) == 0) {

	osal_mutex_lock(&bpu_dev->m_lock);
	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* first open init something files */
		ret = bpu_sched_start(bpu_dev);
		if (ret != 0) {
			osal_mutex_unlock(&bpu_dev->m_lock);
			bpu_pr_err("BPU sched start failed\n");
			return -EFAULT;
		}
	}

	buser = bpu_user_data_init(bpu_dev);
	if (buser == NULL) {
		osal_mutex_unlock(&bpu_dev->m_lock);
		return -ENOMEM;
	}

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	spin_lock(&bpu_dev->user_spin_lock);
	osal_list_add(&buser->list, &g_bpu->user_list);
	osal_spin_unlock(&bpu_dev->user_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);

	/* replace user the private to store user */
	filp->private_data = buser;

	osal_atomic_inc(&bpu_dev->open_counter);
	osal_mutex_unlock(&bpu_dev->m_lock);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief bpu framework deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_release(struct inode *ind, struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu *bpu_dev = (struct bpu *)buser->host;

	osal_mutex_lock(&bpu_dev->m_lock);
	buser->is_alive = 0;

	osal_atomic_dec(&bpu_dev->open_counter);

	if (osal_atomic_read(&bpu_dev->open_counter) == 0) {
		/* release the real bpu*/
		release_real_bpu(bpu_dev);
	} else {
		/* delete the user special group*/
		release_user_resource(bpu_dev, buser);
	}

	bpu_user_data_deinit(bpu_dev, buser);

	filp->private_data = NULL;

	osal_mutex_unlock(&bpu_dev->m_lock);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief register bpu core extend operation
 * 			registed operations will be used when bpu hw operations
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops)
{
	int32_t ret;

	if (g_bpu == NULL) {
		return -ENODEV;
	}

	if (g_bpu->extra_ops != NULL) {
		return -EBUSY;
	}

	if (ops->driver != NULL) {
		ret = platform_driver_register(ops->driver);
		if (ret != 0) {
			bpu_pr_err("bpu stl driver register failed: %d\n", ret);
			return ret;
		}
	}

	g_bpu->extra_ops = ops;

	return 0;
}
EXPORT_SYMBOL(bpu_extra_ops_register);

/**
 * @NO{S04E02C01I}
 * @brief unregister bpu core extend operation
 * 			unregisted operations which not need by bpu hw operations.
 *
 * @param[in] ops: bpu core extend operation struct
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointerd
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_extra_ops_unregister(const struct bpu_extra_ops *ops)
{
	if (g_bpu != NULL) {
		if (g_bpu->extra_ops == ops) {
			if (g_bpu->extra_ops->driver != NULL) {
				platform_driver_unregister(g_bpu->extra_ops->driver);
			}
			g_bpu->extra_ops = NULL;
		}
	}
}
EXPORT_SYMBOL(bpu_extra_ops_unregister);

/**
 * @NO{S04E02C01I}
 * @brief report bpu error to extra callback
 *
 * @param[in] hw_core: bpu core hardware instances
 * @param[in] info: error info
 * @param[in] data: error data
 * @param[in] error: error number
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t error)
{
	int32_t ret;
	struct bpu_core *core;

	if (hw_core == NULL) {
		return;
	}

	if (g_bpu == NULL) {
		return;
	}

	if (g_bpu->extra_ops == NULL) {
		return;
	}

	if (g_bpu->extra_ops->report == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	core = (struct bpu_core *)hw_core->host;
	if (core == NULL) {
		return;
	}

	ret = g_bpu->extra_ops->report(core->osdev.stl_dev, info, data, error);
	if (ret < 0) {
		bpu_pr_err("bpu report extra info failed\n");
	}
}
EXPORT_SYMBOL(bpu_extra_ops_report);


/**
 * @NO{S04E02C01I}
 * @brief register bpu misc dev to kernel
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_misc_dev_init(struct bpu *bpu_dev)
{
	int32_t ret;
	static const struct file_operations bpu_fops = {
		.owner		= THIS_MODULE,
		.open		= bpu_open,
		.release	= bpu_release,
		.read		= bpu_read,
		.write		= bpu_write,
		.poll		= bpu_poll,
		.unlocked_ioctl = bpu_ioctl,
		.compat_ioctl = bpu_ioctl,
		.mmap		= bpu_mmap,
	};

	bpu_dev->miscdev.minor = MISC_DYNAMIC_MINOR;
	bpu_dev->miscdev.name = "bpu";
	bpu_dev->miscdev.fops = &bpu_fops;

	ret = misc_register(&bpu_dev->miscdev);
	if (ret != 0) {
		bpu_pr_err("Register bpu device failed\n");
		return ret;
	}

	return 0;
}

/**
 * @brief init bpu firmware range
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_fw_range_init(struct bpu *bpu_dev)
{
	struct device_node *cnode, *rnode;
	struct resource reserved_mem;

	rnode = of_find_node_by_path("/reserved-memory");
	if (rnode == NULL) {
		return;
	}

	cnode = of_find_node_by_name(rnode, "bpu_region");
	if (cnode != NULL) {
		if (of_address_to_resource(cnode, 0, &reserved_mem) == 0) {
			bpu_dev->fw_range.phy_addr = reserved_mem.start;
			bpu_dev->fw_range.size = resource_size(&reserved_mem);
		}
	}
}
/**
 * @brief init bpu fusa
 *
 * @param[in] host: bpu struct pointer
 * @param[in] stl_dev: bpu stl device
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_fusa_init(struct bpu *host, struct bpu_core *core)
{
	int32_t ret = 0;

	if (host->extra_ops != NULL) {
		if (host->extra_ops->init != NULL) {
			ret = host->extra_ops->init(core->osdev.stl_dev);
			if (ret < 0) {
				return ret;
			}
		}
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_fusa_init);

/**
 * @brief release bpu fusa device
 *
 * @param[in] host: bpu struct pointer
 * @param[in] stl_dev: bpu fuas device pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_fusa_deinit(struct bpu *host, struct bpu_core *core)
{
	struct bpu_extra_ops *host_extra_ops = host->extra_ops;

	if (host_extra_ops != NULL) {
		if (host_extra_ops->deinit != NULL) {
			host_extra_ops->deinit(core->osdev.stl_dev);
		}
	}
}
EXPORT_SYMBOL(bpu_core_fusa_deinit);

/**
 * @NO{S04E02C01I}
 * @brief Linux module init function
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init bpu_init(void)
{
	int32_t ret;
	struct bpu *bpu_dev;
	struct bpu_core_mem *id_info_mem;
	struct ion_device *hb_ion_dev;

	bpu_dev = bpu_dev_alloc();
	if (bpu_dev == NULL) {
		return -1;
	}

	bpu_dev->id_bitmap = kmalloc_array(BPU_BITS_TO_U64(BPU_MAX_ID_NUM),
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			sizeof(unsigned long), GFP_KERNEL | __GFP_ZERO);
	if (bpu_dev->id_bitmap == NULL) {
		bpu_pr_err("BPU: Can't alloc bpu id bitmap\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_dev;
	}

	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev != NULL) {
		bpu_dev->mem_client = ion_client_create(hb_ion_dev, "bpu");
		if (IS_ERR((void *)bpu_dev->mem_client)) {
			bpu_pr_err("%s: Create bpu ion client failed!!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
	}

	id_info_mem = &bpu_dev->id_info_mem;
	id_info_mem->size = DFT_ID_INFO_MEM_SIZE;
	ret = bpu_memory_allocate(id_info_mem->size, &id_info_mem->phy_addr,
			&id_info_mem->addr, &id_info_mem->reserved);
	if (ret < 0) {
		bpu_pr_err("%s: Get bpu id info memory failed!!\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_destroy_ion;
	}

	ret = bpu_misc_dev_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu device failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_mem;
	}

	ret = bpu_sys_system_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu sub system failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_misc_dev;
	}

	return 0;

err_free_bpu_misc_dev:
	g_bpu = NULL;
	misc_deregister(&bpu_dev->miscdev);
err_free_bpu_mem:
	(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
			id_info_mem->addr, id_info_mem->reserved);
err_destroy_ion:
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_client_destroy(bpu_dev->mem_client);
err_free_bpu_bitmap:
	kfree((void *)bpu_dev->id_bitmap);
err_free_bpu_dev:
	kfree((void *)bpu_dev);

	return -1;
}

/**
 * @NO{S04E02C01I}
 * @brief Linux module exit function
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit bpu_exit(void)
{
	struct bpu *bpu_dev = g_bpu;
	struct bpu_core_mem *id_info_mem = &bpu_dev->id_info_mem;

	if (bpu_dev != NULL) {
		bpu_sys_system_exit(bpu_dev);
		misc_deregister(&bpu_dev->miscdev);
		(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
				id_info_mem->addr, id_info_mem->reserved);
		if (bpu_dev->mem_client != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			ion_client_destroy(bpu_dev->mem_client);
		}
		kfree((void *)bpu_dev->id_bitmap);
		kfree((void *)bpu_dev);

		g_bpu = NULL;
	}
}


module_init(bpu_init);
module_exit(bpu_exit);

MODULE_DESCRIPTION("Driver for Horizon BPU");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");

