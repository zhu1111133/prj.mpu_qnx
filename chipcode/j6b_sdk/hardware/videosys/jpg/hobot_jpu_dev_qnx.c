/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_jpu_dev: " fmt

#include "osal.h"
#include <stddef.h>
#include <sys/iofunc.h>
#include "inc/ion.h"
#include "qnx/osal_misc.h"
#include "qnx/osal_waitqueue.h"
#include "hobot_jpu_dev.h"
#include "hb_powman.h"

static struct hb_powman *jpu_powman;
#define JPU_CDEV_POOL_ATTR_MAX	192U	/* max instance * thread num */

#if defined(ENABLE_QNX_SMMU)
static struct smmu_client *g_jpu_smmu;
static int32_t jpu_smmu_client_create()
{
	#define J6E_JPU_BASE	0x36030000
	#define J6E_JPU_SIZE	0x1000
	int ret = 0;
	uint64_t jpu_smmu_client_dev_info[][2] = {
		{J6E_JPU_BASE, J6E_JPU_SIZE},
	};

	g_jpu_smmu = smmu_client_create(jpu_smmu_client_dev_info, \
			(u32)sizeof(jpu_smmu_client_dev_info) / (u32)sizeof(jpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_STATIC_MAPPING);
	if (IS_ERR((void *)g_jpu_smmu)) {
		JPU_ERR("%s: jpu smmu client create failed.\n", __func__);
		ret = -EFAULT;
		return ret;
	}

	struct smmu_fixed_map_entry fixed_entry[] = {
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

	ret = g_jpu_smmu->smmu_fixed_map(g_jpu_smmu, fixed_entry, sizeof(fixed_entry) / sizeof(fixed_entry[0]));
	if (ret < 0) {
		JPU_ERR("%s: jpu smmu fixed map failed, %d.\n", __func__, ret);
		smmu_client_destroy(g_jpu_smmu);
		return -EFAULT;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t jpu_smmu_client_register(struct device *dev, struct ion_client *client)
{
	if (dev == NULL || client == NULL) {
		JPU_ERR(" %s invalid param.\n", __func__);
		return -1;
	}

	if (g_jpu_smmu == NULL) {
		jpu_smmu_client_create();
		if (g_jpu_smmu == NULL) {
			JPU_ERR(" %s no smmu handle.\n", __func__);
			return -1;
		}
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->iommu = osal_kzalloc(sizeof(struct dev_iommu), 0);
	if (dev->iommu == NULL) {
		JPU_ERR(" %s no memory left\n", __func__);
		return -1;
	}

	dev->iommu->priv = g_jpu_smmu;
	client->smmu = g_jpu_smmu;
	return 0;
}

void jpu_smmu_client_unregister(struct device *dev, struct ion_client *client)
{
	if(dev->iommu != NULL) {
		dev->iommu->priv = NULL;
		osal_kfree(dev->iommu);
		dev->iommu = NULL;
	}
	if (client != NULL) {
		client->smmu = NULL;
	}
	if (g_jpu_smmu != NULL) {
		smmu_client_destroy(g_jpu_smmu);
		g_jpu_smmu = NULL;
	}
}
#endif

//coverity[HIS_metric_violation:SUPPRESS]
unsigned int jpu_poll(struct file *filp, struct poll_table_struct *wait) /* PRQA S 5209 */
{
	hb_jpu_dev_t *dev;
	hb_jpu_priv_t *priv;
	uint32_t mask = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	priv = (hb_jpu_priv_t *)filp->private_data;
	dev = priv->jpu_dev;
	if (priv->inst_index >= MAX_NUM_JPU_INSTANCE) {
		JPU_ERR_DEV(dev->device, "Invalid instance index %d\n", priv->inst_index);
		return EINVAL;
	}

	uint32_t trig_flag = 0U;
	if (priv->is_irq_poll == 0U) {
		osal_spin_lock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		if (dev->poll_event[priv->inst_index] > 0) {
			trig_flag |= (uint32_t)_NOTIFY_COND_INPUT;
		}
		osal_spin_unlock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mask = (uint32_t)iofunc_notify(wait->ctp, wait->msg, 
			dev->poll_wait_q[priv->inst_index].notify, (int32_t)trig_flag, NULL, NULL);
		if (mask != (uint32_t)-1) {
			JPU_ERR("inst[%02d]: poll_wait_q.notify fail(%d).\n", priv->inst_index, mask);
			return mask;
		}
		osal_spin_lock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (dev->poll_event[priv->inst_index] > 0) {
			dev->poll_event[priv->inst_index]--;
		} else if (dev->poll_event[priv->inst_index] == LLONG_MIN) {
			dev->poll_event[priv->inst_index] = 0;
		}
		osal_spin_unlock((osal_spinlock_t *)&dev->poll_wait_q[priv->inst_index].lock);
	} else {
		if (dev->poll_int_event > 0) {
			trig_flag |= (uint32_t)_NOTIFY_COND_INPUT;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mask = (uint32_t)iofunc_notify(wait->ctp, wait->msg,
			dev->poll_int_wait.notify, (int32_t)trig_flag, NULL, NULL);
		if (mask != (uint32_t)-1) {
			JPU_ERR("inst[%02d]: poll_int_wait.notify fail(%d).\n", priv->inst_index, mask);
			return mask;
		}
	}

	return mask;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t jpu_instance_pool_init(hb_jpu_dev_t *dev)
{
	errno = 0;
	uint32_t tmp_flag = (uint32_t)O_RDWR | (uint32_t)O_CREAT | (uint32_t)O_TRUNC;
	dev->instance_pool.fd = shm_open("/tmp/jpu_inst_pool_shm", (int32_t)tmp_flag, 0600);
	if (dev->instance_pool.fd < 0) {
		JPU_ERR_DEV(dev->device, "shm_open error %s\n", strerror(errno));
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
		JPU_ERR_DEV(dev->device, "shm_mmap error\n");
		close(dev->instance_pool.fd);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)memset((void *)dev->instance_pool.base, 0x0, dev->instance_pool.size);
	dev->instance_pool.phys_addr = dev->instance_pool.base;
	JPU_DBG_DEV(dev->device, "Shm buffer: fd = %d, size = %d", dev->instance_pool.fd, dev->instance_pool.size);
	return 0;
}

void jpu_instance_pool_deinit(hb_jpu_dev_t *dev)
{
	if (dev->instance_pool.base != 0UL) {
		JPU_DBG_DEV(dev->device, "free instance pool(address=0x%llx)\n", dev->instance_pool.base);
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
int32_t jpu_init_system_mem(struct platform_device *pdev,
					hb_jpu_dev_t *dev)
{
	dev->jpu_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (dev->jpu_mem == NULL) {
		JPU_ERR_DEV(&pdev->dev, "failed to get memory resource\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->regs_base = (void *)mmap_device_io(resource_size(dev->jpu_mem), dev->jpu_mem->start);
	if (dev->regs_base == NULL) {
		JPU_ERR_DEV(&pdev->dev, "failed to ioremap address region\n");
		return -ENOENT;
	}
	// PRQA S 3432,4543,4403,4558,4542,1861,3344 ++
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	JPU_DBG_DEV(&pdev->dev,
		"jpu IO memory resource: physical base addr = 0x%llx,"
		"virtual base addr = %pK\n", dev->jpu_mem->start,
		dev->regs_base);
	// PRQA S 3432,4543,4403,4558,4542,1861,3344 --

	return 0;
}

void jpu_deinit_system_mem(hb_jpu_dev_t *dev)
{
	if (dev->regs_base != NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		munmap_device_io((_Uintptrt)dev->regs_base, resource_size(dev->jpu_mem));
		dev->regs_base = NULL;
	}
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct hb_powman_pm_ops jpu_pm_ops  = {
   .suspend = jpu_suspend,
   .resume = jpu_resume,
};

//coverity[HIS_metric_violation:SUPPRESS]
int32_t jpu_init_system_device(const struct platform_device *pdev,
					hb_jpu_dev_t *dev, struct file_operations *fops)
{
	int32_t err;

	(void)snprintf(dev->dev_name, sizeof(dev->dev_name), "%s", JPU_DEV_NAME);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (dev->hw_idx > 0) {
		(void)snprintf(dev->dev_name, sizeof(dev->dev_name), "%s%d", JPU_DEV_NAME, dev->hw_idx);
	}
#endif
	dev->jpu_cdev.io_size = 2048;
	dev->jpu_cdev.pool_attr.maximum = JPU_CDEV_POOL_ATTR_MAX;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev->major = (uint32_t)MAJOR(dev->jpu_dev_num);
	// dev->minor = (uint32_t)MINOR(dev->jpu_dev_num);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	err = qnx_drv_register_ops_unlocked(&dev->jpu_cdev, dev->dev_name, MKDEV(dev->major, 1), fops);
	if (err != 0) {
		JPU_ERR("%s: add %s cdev failed, ret(%d)\n", __func__, dev->dev_name, err);
		return err;
	}
	dev->cdev_allocted = 1U;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	jpu_powman = hb_powman_register((struct device *)&pdev->dev, "jpu", 100 + (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST, &jpu_pm_ops);
	if (jpu_powman == NULL) {
		JPU_ERR("%s: hb_powman_register fail\n", __func__);
	}

	return err;
}

void jpu_deinit_system_device(hb_jpu_dev_t *dev)
{
	if (jpu_powman != NULL) {
		hb_powman_unregister(jpu_powman);
		jpu_powman = NULL;
	}

	if (dev->cdev_allocted != 0U) {
		qnx_drv_unregister(&dev->jpu_cdev);
		dev->cdev_allocted = 0;
	}
}

static hb_user_handle_t *jpu_user_handle_lookup(hb_jpu_dev_t *dev, int32_t tgid)
{
	struct rb_node *n = dev->user_handles.rb_node;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		hb_user_handle_t *entry = rb_entry(n, hb_user_handle_t, hb_node);

		if (tgid < entry->tgid)
			n = n->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if (tgid > entry->tgid)
			n = n->rb_right;
		else
			return entry;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return (hb_user_handle_t *)ERR_PTR(-EINVAL);
}

static hb_user_handle_t *jpu_user_handle_create(hb_jpu_dev_t *dev, int32_t tgid)
{
	hb_user_handle_t *handle;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	handle = (hb_user_handle_t *)osal_kzalloc(sizeof(*handle), OSAL_KMALLOC_ATOMIC);
	if (handle == NULL) {
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (hb_user_handle_t *)ERR_PTR(-ENOMEM);
	}
	handle->ref_cnt = 1;
	handle->tgid = tgid;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	RB_CLEAR_NODE(&handle->hb_node);

	return handle;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t jpu_user_handle_add(hb_jpu_dev_t *dev, hb_user_handle_t *handle)
{
	struct rb_node **p = &dev->user_handles.rb_node;
	struct rb_node *parent = NULL;
	hb_user_handle_t *entry;

	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		entry = rb_entry(parent, hb_user_handle_t, hb_node);

		if (handle->tgid < entry->tgid) {
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		} else if (handle->tgid > entry->tgid) {
			p = &(*p)->rb_right;
		} else {
			JPU_ERR("buffer already found.");
			return -1;
		}
	}

	rb_link_node(&handle->hb_node, parent, p);
	rb_insert_color(&handle->hb_node, &dev->user_handles);
#ifdef __QNX__
	if (hb_jpu_register_client(handle->tgid) < 0) {
		JPU_ERR("failed to register the client process\n");
		return -1;
	}
#endif

	return 0;
}

static void jpu_user_handle_destroy(hb_jpu_dev_t *dev, hb_user_handle_t *handle)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!RB_EMPTY_NODE(&handle->hb_node))
		rb_erase(&handle->hb_node, &dev->user_handles);

#ifdef __QNX__
	hb_jpu_unregister_client(handle->tgid);
#endif

	osal_kfree(handle);
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t jpu_user_handle_test_add(hb_jpu_dev_t *dev, struct file *filp)
{
	int32_t ret = 0;
	hb_user_handle_t *handle = NULL;
	if (dev == NULL || filp == NULL) {
		JPU_ERR_DEV(dev->device, "Invalid param\n");
		return -EINVAL;
	}

	osal_mutex_lock(&dev->user_handle_lock);
	handle = jpu_user_handle_lookup(dev, osal_jpu_get_tgid());
	if (!IS_ERR_OR_NULL(handle)) {
		handle->ref_cnt++;
	} else {
		handle = jpu_user_handle_create(dev, osal_jpu_get_tgid());
		if (IS_ERR_OR_NULL(handle)) {
			osal_mutex_unlock(&dev->user_handle_lock);
			JPU_ERR_DEV(dev->device, "failed to create handle(tgid %d).\n", osal_jpu_get_tgid());
			return -ENOMEM;
		}
		ret = jpu_user_handle_add(dev, handle);
		if (ret != 0) {
			jpu_user_handle_destroy(dev, handle);
			osal_mutex_unlock(&dev->user_handle_lock);
			JPU_ERR_DEV(dev->device, "failed to add handle %d(tgid %d).\n", ret, osal_jpu_get_tgid());
			return -EINVAL;
		}
	}
	JPU_DEBUG("handle(tgid=%d)->ref_cnt=%d\n", handle->tgid, handle->ref_cnt);
	osal_mutex_unlock(&dev->user_handle_lock);
	return ret;
}

/* @retval: <0 fail, >=0 ref_cnt, it decides jdi_lock free */
//coverity[HIS_metric_violation:SUPPRESS]
int32_t jpu_user_handle_test_del(hb_jpu_dev_t *dev, const struct file *filp)
{
	int32_t ret = 0;
	hb_user_handle_t *handle = NULL;
	osal_mutex_lock(&dev->user_handle_lock);
	handle = jpu_user_handle_lookup(dev, osal_jpu_get_tgid());
	if (IS_ERR_OR_NULL(handle)) {
		JPU_ERR_DEV(dev->device, "failed to find user handle(tgid %d).\n", osal_jpu_get_tgid());
		osal_mutex_unlock(&dev->user_handle_lock);
		return -EINVAL;
	}

	if (handle->ref_cnt <= 0) {
		ret = handle->ref_cnt;
		JPU_INFO_DEV(dev->device, "Warning: Handle ref count should not be 0(tgid %d).\n", osal_jpu_get_tgid());
	} else {
		handle->ref_cnt--;
		ret = handle->ref_cnt;
		JPU_DEBUG("handle(tgid=%d)->ref_cnt=%d\n", handle->tgid, handle->ref_cnt);
		if (handle->ref_cnt == 0) {
			jpu_user_handle_destroy(dev, handle);
		}
	}
	osal_mutex_unlock(&dev->user_handle_lock);
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int jpu_unblock(struct inode *pinode, struct file *filp)
{
	hb_jpu_priv_t *priv;
	hb_jpu_dev_t *dev;

	JPU_DEBUG_ENTER();

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	priv = (hb_jpu_priv_t *)filp->private_data;
	dev = priv->jpu_dev;

	if (__sync_add_and_fetch(&priv->unblock_wakeup, 1) == 1U) {
		JPU_INFO("Unblock tgid=%d, filp=%pK.\n", osal_jpu_get_tgid(), filp);
		/* Try reset INST_CTRL status and release the lock. */
		(void)jpu_free_lock(filp, dev, NULL, 0);
	}

	JPU_DEBUG_LEAVE();

	return 0;
}