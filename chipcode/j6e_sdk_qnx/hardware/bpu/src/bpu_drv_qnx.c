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

#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core_hp.h"

#include "hw_io/bpu_hw_io_j6/bpu_hw_io.h"
/* Use for diagnose report payload code */
#define DIAG_ID	213

#define DFT_ID_INFO_MEM_SIZE (0x200000)
#define ION_ALLOC_ALIGN (0x20)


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
#if CONFIG_ION_READY
	struct ion_handle *tmp_handle;
	int32_t ret = 0;
	size_t mem_size;

	if (g_bpu->mem_client == NULL) {
		bpu_pr_err("%s: NO BPU ION client found for allocate!!\n", __func__);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	tmp_handle = ion_alloc(g_bpu->mem_client, size, (size_t)ION_ALLOC_ALIGN,
			(uint32_t)ION_HEAP_TYPE_CARVEOUT, (uint32_t)12 << 16u);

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
#endif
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
#if CONFIG_ION_READY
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
#endif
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
static int bpu_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *tmp_user = (struct bpu_user *)ocb->reserved;
	uint16_t d_size = 0;
	int ret;

	ret = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (ret != _RESMGR_DEFAULT) {
		bpu_pr_err("iofunc devctrl failed\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((uint32_t)IOCGROUP(msg->i.dcmd) != BPU_IOC_MAGIC)
		return -ENOTTY;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = bpu_ioctl_impl(tmp_user, (uint32_t)msg->i.dcmd, (uint64_t)_DEVCTL_DATA(msg->i));
	// if (ret == 0) {
	// 	bpu_pr_err("bpu iofunc devctrl failed, cmd %x\n", msg->i.dcmd);
	// 	return ret;
	// }
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	d_size = msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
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
static int bpu_poll(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint32_t mask = 0;
	if(ocb->reserved == NULL)
		return 0;
	osal_pr_debug("bpu_poll \n");
	osal_mutex_lock(&buser->m_lock);

	if (buser->update > 0) {
		mask |= (uint32_t)_NOTIFY_COND_INPUT;
		buser->update = 0;
	}

	osal_mutex_unlock(&buser->m_lock);
	osal_pr_debug("bpu_poll mask %d\n",mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return iofunc_notify(ctp, msg, buser->notify, mask, NULL, NULL);
;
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
static int bpu_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *user = (struct bpu_user *)ocb->reserved;/*PRQA S ALL*/
	// struct bpu *bpu = (struct bpu *)user->host;/*PRQA S ALL*/
	int32_t ret;
	char *buf;
	int nbytes = 0;

	osal_pr_debug("bpu_read\n");
	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		bpu_pr_err("iofunc_read_verify failed\n");
		return ret;
	}

	// if (msg->i.nbytes < sizeof(struct user_bpu_fc)) {
	// 	bpu_pr_err("Read buf too small (%d). Read buf need at least %d bytes!",
	// 			msg->i.nbytes, sizeof(struct user_bpu_fc));
	// 			return ERANGE;
	// }

    /* check if message buffer is too short */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	nbytes = msg->i.nbytes;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if ((uint32_t)nbytes > ctp->msg_max_size) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		nbytes = ctp->msg_max_size;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	buf = (char *)(&msg->i + 1);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_read_with_user(NULL, user, buf, nbytes);
	if (ret < 0) {
		bpu_pr_err("bpu core read %d bytes failed\n", nbytes);
		return -EIO;
	} else {
		_IO_SET_READ_NBYTES(ctp, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		return _RESMGR_PTR(ctp, buf, ret);
	}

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
static int bpu_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *user = (struct bpu_user *)ocb->reserved;
	int32_t ret;
	char *buf, *tmp_buf = NULL;
	int32_t nbytes;

	ret = iofunc_write_verify(ctp, msg, (iofunc_ocb_t*)ocb, NULL);
	if (ret != EOK) {
        return ret;
    }
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if ((msg->i.xtype & (uint32_t)_IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
        return ENOSYS;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	nbytes = msg->i.nbytes;
    if (nbytes <= 0) {
        _IO_SET_WRITE_NBYTES(ctp, 0);
        return _RESMGR_NPARTS(0);
    }
    /* check if message buffer is too short */
    if ((sizeof(msg->i) + (uint32_t)nbytes) > ctp->msg_max_size) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_buf = (char *)osal_malloc(nbytes);
		if (tmp_buf == NULL) {
                return ENOMEM;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
        ret = resmgr_msgread(ctp, tmp_buf, nbytes, sizeof(msg->i));
        if (ret < 0) {
			osal_free(tmp_buf);
            return ret;
		}

        buf = tmp_buf;
    } else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        buf = ((char *)msg) + sizeof(msg->i);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_write_with_user(NULL, user, buf, nbytes);
	if (tmp_buf != NULL) {
		osal_free(tmp_buf);
	}

	if (ret == 0) {
		return EAGAIN;
	}

	if (ret > 0) {
		_IO_SET_WRITE_NBYTES(ctp, ret);
		return _RESMGR_NPARTS(0);
	}

	return EIO;
}
#if 0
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

static void *bpu_ids_info_mmap(struct bpu *bpu, off_t offset, size_t length)
{
	int32_t ret;
	void *vaddr;

	if (bpu == NULL) {
		bpu_pr_err("BPU invalid mmap bpu\n");
		return NULL;
	}

	if ((bpu->id_info_mem.size == 0u) || (bpu->id_info_mem.phy_addr) == 0u) {
		return NULL;
	}

	if (length != bpu->id_info_mem.size) {
		bpu_pr_err("BPU invalid mmap size\n");
		return NULL;
	}

    vaddr = mmap_device_memory(NULL, length, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, bpu->id_info_mem.phy_addr + offset);
    if (vaddr == MAP_FAILED) {
        return NULL;
    }

	return vaddr;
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
static int32_t bpu_mmap(resmgr_context_t *ctp, io_mmap_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	int32_t ret;
	void *vaddr;
	if (buser == NULL) {
		bpu_pr_err("BPU invalid mmap user.\n");
		return -EINVAL;
	}
	ret = iofunc_devctl_default(ctp, msg, ocb);
	if (ret != _RESMGR_DEFAULT) {
		bpu_pr_err("iofunc devctrl failed.\n");
		return ret;
	}
	if (buser->version != 0xabcdefau) {
		return -EPERM;
	}
	vaddr = bpu_ids_info_mmap((struct bpu *)buser->host, msg->i.offset, msg->i.requested_len);
	if (vaddr == NULL) {
		bpu_pr_err("bpu_ids_info_mmap error.\n");
		return -EINVAL;
	}
	msg->o.offset = vaddr;
	return ret;
}
#endif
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
static int32_t bpu_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct bpu_osdev *bpu_osdevp = container_of(handle, struct bpu_osdev, iofunc_attr);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct bpu *bpu_dev = container_of(bpu_osdevp, struct bpu, osdev);
	struct bpu_user *buser;
	iofunc_ocb_t *ocb;
	uint64_t flags;
	int32_t ret;

	ThreadCtl(_NTO_TCTL_IO_PRIV, NULL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		bpu_pr_err("%s:alloc ocb mem failed\n", __func__);
		return -ENOMEM;
	}
	iofunc_attr_lock(&bpu_dev->osdev.iofunc_attr);
	ret = iofunc_ocb_attach(ctp, msg, ocb, &bpu_dev->osdev.iofunc_attr, NULL);
	iofunc_attr_unlock(&bpu_dev->osdev.iofunc_attr);
	if (ret != 0) {
		osal_free(ocb);
		bpu_pr_err("attach ocb failed\n");
		return ret;
	}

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
	osal_spin_lock(&bpu_dev->user_spin_lock);
	osal_list_add(&buser->list, &g_bpu->user_list);
	osal_spin_unlock(&bpu_dev->user_spin_lock);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);

	/* replace user the private to store user */
	ocb->reserved = buser;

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
static int32_t bpu_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu *bpu_dev;

	if (buser == NULL) {
		bpu_pr_err("buser is null \n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	bpu_dev = (struct bpu *)buser->host;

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

	ocb->reserved = NULL;

	osal_mutex_unlock(&bpu_dev->m_lock);
	iofunc_attr_lock(&bpu_dev->osdev.iofunc_attr);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&bpu_dev->osdev.iofunc_attr);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ocb);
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

int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops, int (*probe)(struct platform_device *pdev))
{
	struct platform_device *pdev = NULL;

	if (g_bpu == NULL) {
		return -ENODEV;
	}

	if (g_bpu->extra_ops != NULL) {
		return -EBUSY;
	}

	if (ops->init != NULL) {
		pdev = qnx_drv_register_device("bpu-stl", "hobot,hobot-bpu-stl", probe);
		if (pdev == NULL) {
			bpu_pr_err("bpu stl driver register failed\n");
			return -EFAULT;
		}
	}

	g_bpu->extra_ops = ops;
	ops->device = pdev;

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
			// if (g_bpu->extra_ops->driver != NULL) {
			// 	platform_driver_unregister(g_bpu->extra_ops->driver);
			// }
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

void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t bpu_error)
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

	ret = g_bpu->extra_ops->report(core->osdev.stl_dev, info, data, bpu_error);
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t bpu_create_resmgr(struct bpu *bpu_dev)
{
	static pthread_attr_t pthread_default_attr;
	thread_pool_attr_t pool_attr;
	// static const struct file_operations bpu_fops = {
	// 	.owner		= THIS_MODULE,
	// 	.open		= bpu_open,
	// 	.release	= bpu_release,
	// 	.read		= bpu_read,
	// 	.write		= bpu_write,
	// 	.poll		= bpu_poll,
	// 	.unlocked_ioctl = bpu_ioctl,
	// 	.compat_ioctl = bpu_ioctl,
	// 	.mmap		= bpu_mmap,
	// };

	// bpu_dev->osdev.miscdev.minor = MISC_DYNAMIC_MINOR;
	// bpu_dev->osdev.miscdev.name = "bpu";
	// bpu_dev->osdev.miscdev.fops = &bpu_fops;

	// ret = misc_register(&bpu_dev->osdev.miscdev);
	// if (ret != 0) {
	// 	bpu_pr_err("Register bpu device failed\n");
	// 	return ret;
	// }
	ThreadCtl(_NTO_TCTL_IO, NULL);
	bpu_dev->osdev.dpp = dispatch_create();
	if (bpu_dev->osdev.dpp == NULL) {
		bpu_pr_err("Unable to allocate dispatch handle.\n");
		return -EFAULT;
	}
	memset(&bpu_dev->osdev.resmgr_attr, 0, sizeof(bpu_dev->osdev.resmgr_attr));
	bpu_dev->osdev.resmgr_attr.nparts_max = 1;
	bpu_dev->osdev.resmgr_attr.msg_max_size = 2048;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &bpu_dev->osdev.connect_funcs,
					_RESMGR_IO_NFUNCS, &bpu_dev->osdev.io_funcs);
	bpu_dev->osdev.connect_funcs.open = bpu_open;
	bpu_dev->osdev.io_funcs.devctl = bpu_ioctl;
	bpu_dev->osdev.io_funcs.notify = bpu_poll;
	bpu_dev->osdev.io_funcs.read = bpu_read;
	bpu_dev->osdev.io_funcs.write = bpu_write;
	bpu_dev->osdev.io_funcs.mmap = iofunc_mmap_default;
	bpu_dev->osdev.io_funcs.close_ocb = bpu_release;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	iofunc_attr_init(&bpu_dev->osdev.iofunc_attr, S_IFNAM | 0666, NULL, NULL);
	bpu_dev->osdev.iofunc_attr.nbytes = 2048;

	bpu_dev->osdev.link_id = resmgr_attach(bpu_dev->osdev.dpp, &bpu_dev->osdev.resmgr_attr, "/dev/bpu", _FTYPE_ANY, 0,
				&bpu_dev->osdev.connect_funcs, &bpu_dev->osdev.io_funcs, &bpu_dev->osdev.iofunc_attr);
	if (bpu_dev->osdev.link_id < 0) {
		dispatch_destroy(bpu_dev->osdev.dpp);
		bpu_pr_err("Unable to attach name.\n");
		return -EFAULT;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = bpu_dev->osdev.dpp;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (resmgr_context_t *(*)(dispatch_t *))dispatch_context_alloc;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (resmgr_context_t *(*)(resmgr_context_t *))dispatch_block;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func =  (void (*)(resmgr_context_t *))dispatch_unblock;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (int (*)(resmgr_context_t *))dispatch_handler;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_free =  (void (*)(resmgr_context_t *))dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 10;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "bpu_drv_pool";
	if(pool_attr.attr == NULL) {
		init_default_attr(&pthread_default_attr);
		pool_attr.attr = &pthread_default_attr;
	}

	bpu_dev->osdev.tpp = (thread_pool_create(&pool_attr,
	                             POOL_FLAG_USE_SELF));
	if(bpu_dev->osdev.tpp == NULL) {
		bpu_pr_err("Unable to initialize thread pool.\n");
		dispatch_destroy(bpu_dev->osdev.dpp);
		return -EIO;
	}

	// /* start the threads, will not return */
	//thread_pool_start(tpp);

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
	// struct device_node *cnode, *rnode;
	// struct resource reserved_mem;

	// rnode = of_find_node_by_path("/reserved-memory");
	// if (rnode == NULL) {
	// 	return;
	// }

	// cnode = of_find_node_by_name(rnode, "bpu_region");
	// if (cnode != NULL) {
	// 	if (of_address_to_resource(cnode, 0, &reserved_mem) == 0) {
	// 		bpu_dev->fw_range.phy_addr = reserved_mem.start;
	// 		bpu_dev->fw_range.size = resource_size(&reserved_mem);
	// 	}
	// }
	bpu_dev->fw_range.phy_addr = 0x9A000000;
	bpu_dev->fw_range.size = 0x06000000;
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

static int32_t bpu_creat_shm_object(struct bpu_core_mem *id_info_mem)
{
	char shm_name[32];
	int32_t fd;
	int32_t ret;

	snprintf(shm_name, sizeof(shm_name), "bpu_ion_shm_%d", id_info_mem->share_id);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	shm_unlink(shm_name);
	fd = shm_open(shm_name, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        osal_pr_err("Open failed:%s\n", shm_name);
        return -ENOMEM;
    }
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	id_info_mem->fd = fd;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = shm_ctl(fd, SHMCTL_PHYS, (uint64_t)id_info_mem->phy_addr, (uint64_t)id_info_mem->size);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		close(fd);
		osal_pr_err("<%s:%d> Fail to do shm_ctl.\n", __func__, __LINE__);
		return ret;
	}
	osal_pr_debug("--ion_create_shm_object green green shm_ctl for share_id:%d, size:0x%lx\n", id_info_mem->share_id, id_info_mem->size);
	return 0;

}

static int32_t bpu_destory_shm_object(struct bpu_core_mem *id_info_mem)
{
	char shm_name[32];
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	close(id_info_mem->fd);
	snprintf(shm_name, sizeof(shm_name), "bpu_ion_shm_%d", id_info_mem->share_id);
	shm_unlink(shm_name);
	return 0;
}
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
static struct bpu *bpu_init(void)
{
	int32_t ret;
	struct bpu *bpu_dev;
	struct bpu_core_mem *id_info_mem;
	struct ion_device *hb_ion_dev;

#ifdef ENABLE_QNX_SMMU
	struct ion_client *mem_ion_client;
#endif
	bpu_dev = bpu_dev_alloc();
	if (bpu_dev == NULL) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_dev->id_bitmap = (uint64_t *)osal_kmalloc(BPU_BITS_TO_U64(BPU_MAX_ID_NUM)*sizeof(unsigned long),
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
			OSAL_KMALLOC_KERNEL);
	if (bpu_dev->id_bitmap == NULL) {
		bpu_pr_err("BPU: Can't alloc bpu id bitmap\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_dev;
	}
#if CONFIG_ION_READY
	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev != NULL) {
		bpu_dev->mem_client = ion_client_create(hb_ion_dev, "bpu");
		if (IS_ERR((void *)bpu_dev->mem_client)) {
			bpu_pr_err("%s: Create bpu ion client failed!!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
#ifdef ENABLE_QNX_SMMU
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		mem_ion_client = (struct ion_client *)bpu_dev->mem_client;
		mem_ion_client->smmu = bpu_get_smmu_handle();
		if (mem_ion_client->smmu == NULL) {
			bpu_pr_err("%s: No bpu ion smmu handle found!\n", __func__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free_bpu_bitmap;
		}
#endif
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

	id_info_mem->share_id = 1;
	ret = bpu_creat_shm_object(id_info_mem);
	if (ret < 0) {
		bpu_pr_err("%s: creat shm object failed!!\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_destroy_ion;
	}
#endif
	ret = bpu_create_resmgr(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("bpu create resmger failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_mem;
	}

	ret = bpu_sys_system_init(bpu_dev);
	if (ret != 0) {
		bpu_pr_err("Register bpu sub system failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_free_bpu_misc_dev;
	}

	return bpu_dev;

err_free_bpu_misc_dev:
	g_bpu = NULL;
//	misc_deregister(&bpu_dev->osdev.miscdev);
err_free_bpu_mem:
	bpu_destory_shm_object(id_info_mem);
#if CONFIG_ION_READY
	(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
			id_info_mem->addr, id_info_mem->reserved);
err_destroy_ion:
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ion_client_destroy(bpu_dev->mem_client);
#endif
err_free_bpu_bitmap:
	osal_kfree((void *)bpu_dev->id_bitmap);
err_free_bpu_dev:
	osal_kfree((void *)bpu_dev);

	return NULL;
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
static void bpu_exit(void)
{
	struct bpu *bpu_dev = g_bpu;
	struct bpu_core_mem *id_info_mem = &bpu_dev->id_info_mem;

	if (bpu_dev != NULL) {
		bpu_sys_system_exit(bpu_dev);
#if CONFIG_ION_READY
		bpu_destory_shm_object(id_info_mem);
		(void)bpu_memory_free(id_info_mem->size, id_info_mem->phy_addr,
				id_info_mem->addr, id_info_mem->reserved);
		if (bpu_dev->mem_client != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			ion_client_destroy(bpu_dev->mem_client);
		}
#endif
		osal_kfree((void *)bpu_dev->id_bitmap);
		osal_kfree((void *)bpu_dev);

		g_bpu = NULL;
	}
}

void *bpu_drv_thread(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	sem_t *sem = (sem_t *)arg;
	struct bpu *bpu_ptr;

	bpu_ptr = bpu_init();
	if (bpu_ptr == NULL) {
		bpu_pr_err("bpu core Init Failed, ret %x\n", bpu_ptr);
		return NULL;
	}
	sem_post(sem);
	thread_pool_start(bpu_ptr->osdev.tpp);

	osal_pr_debug("bpu_drv_thread destory\n");
	thread_pool_destroy(bpu_ptr->osdev.tpp);
	sem_destroy(sem);
	bpu_exit();
	return NULL;
}
