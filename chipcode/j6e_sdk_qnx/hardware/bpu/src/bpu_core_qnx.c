/**
 * @file bpu_core_linux.c
 *
 * @NO{S04E02C02U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define pr_fmt(fmt) "bpu-core: " fmt

#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "bpu_ctrl.h"
#include "bpu_core.h"
#include "bpu_core_hp.h"
#include "hw_io/bpu_hw_io_j6/bpu_hw_io.h"
#include <of_fdt.h>
#include <sys/neutrino.h>
#include "reset.h"
#include "clk.h"
#include "osal_log_ctx.h"
/* Use for diagnose report payload code */
#define DIAG_ID	212

#define PATH_NAME_LEN 32
#ifdef ENABLE_QNX_SMMU
static struct smmu_client *g_bpu_smmu = NULL;
#endif


static void *bpu_core_irq_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct bpu_core *core = (struct bpu_core *)data;
    int32_t id;
	int32_t ret;
	struct sched_param param = {0};

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	id = InterruptAttachThread(core->irq, _NTO_INTR_FLAGS_NO_UNMASK);
    if (id == -1) {
        bpu_pr_err("Failed to InterruptAttachThread of irq:%d", core->irq);
		return NULL;
    }
	core->osdev.irq_id = id;
	InterruptMask(0, core->osdev.irq_id);

	param.sched_priority = 200;
	(void)sched_setscheduler(0, SCHED_FIFO, &param);

    for (;;) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
        ret = InterruptWait(_NTO_INTR_WAIT_FLAGS_UNMASK |
                                     _NTO_INTR_WAIT_FLAGS_FAST, NULL);
		if (ret == -1) {
			bpu_pr_err("InterruptWait error, rc:%d", ret);
			break;
        }

        bpu_core_irq_handler_impl(core->osdev.irq_id, (void *)core);
    }

	return NULL;
}


/**
 * @brief get bpu freq
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: power level
 *
 * @return bpu freq level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int16_t bpu_core_ioctl_get_freq_level(struct bpu_core *core)
{
	int16_t level = 0;

	return level;
}


/**
 * @brief check if the bpu_core has attached the iommu
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

bool bpu_ion_iommu_attached(struct bpu_core *core)
{
#if CONFIG_SMMU_READY
	return (core->osdev.dev->iommu != NULL);
#else
	return 0;
#endif
}

/**
 * @brief iommu map API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_ion_iommu_map_ion_phys(struct bpu_core *core, uint64_t phy_addr,
		size_t size, dma_addr_t *hb_iova)
{
#if CONFIG_SMMU_READY
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return ion_iommu_map_ion_phys(core->osdev.dev, phy_addr,
							size, hb_iova, IOMMU_READ | IOMMU_WRITE);
#else
	return 0;
#endif
}

/**
 * @brief iommu unmap API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_ion_iommu_unmap_ion_phys(struct bpu_core *core, dma_addr_t hb_iova, size_t size)
{
#if CONFIG_SMMU_READY
	ion_iommu_unmap_ion_phys(core->osdev.dev, hb_iova, size);
#endif
}

int16_t bpu_core_dvfs_get_level_num(struct bpu_core *core)
{
	int32_t ret = -1;
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	if (core->osdev.dvfs != NULL) {
		ret = (int16_t)core->osdev.dvfs->level_num;
	}
#endif

	return (int16_t)ret;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @return the VFS ioctl callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint16_t d_size = 0;
	int ret;

	if(ocb->reserved == NULL)
		return 0;

	ret = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (ret != _RESMGR_DEFAULT) {
		bpu_pr_err("iofunc devctrl failed\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (IOCGROUP(msg->i.dcmd) != BPU_IOC_MAGIC)
		return -ENOTTY;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = bpu_core_ioctl_impl(buser, (uint32_t)msg->i.dcmd, (uint64_t)_DEVCTL_DATA(msg->i));
	d_size = (uint16_t)msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));

}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops poll callback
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
static int bpu_core_poll(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint32_t mask = 0;
	osal_pr_debug("bpu_core_poll\n");
	if(ocb->reserved == NULL)
		return 0;
	osal_mutex_lock(&buser->m_lock);

	if (osal_fifo_len(&buser->done_task_fifo)) {
		
		mask |= (uint32_t)_NOTIFY_COND_INPUT;
	}

	osal_mutex_unlock(&buser->m_lock);
	osal_pr_debug("bpu_core_poll mask %lx\n", mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return iofunc_notify(ctp, msg, buser->notify, mask, NULL, NULL);
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops read callback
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
static int bpu_core_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;
	char *buf;
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	size_t len = msg->i.nbytes;
	osal_pr_debug("bpu_core_read\n");
	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		bpu_pr_err("iofunc_read_verify failed\n");
		return ret;
	}
	osal_pr_debug("nbytes %d\n",len);
	buf = (char *)msg;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	len = len / (sizeof(struct user_bpu_task));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_read_with_user(core, buser, buf, len);
	if (ret < 0) {
		bpu_pr_err("bpu core read %d bytes failed\n", len);
		return -EIO;
	} else {
		//os_mutex_unlock(&log->mutex);
		_IO_SET_READ_NBYTES(ctp, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		return _RESMGR_PTR(ctp, buf, ret);
	}

}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops write callback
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
static int bpu_core_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)buser->host;
	char *buf;
	int status;
	size_t nbytes;

	if ((status = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK)
		return (status);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((msg->i.xtype & (uint32_t)_IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return(ENOSYS);

	/* Extract the length of the client's message. */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	nbytes = _IO_WRITE_GET_NBYTES(msg);

	/* Filter out malicious write requests that attempt to write more
	data than they provide in the message. */
	if(nbytes > (size_t)ctp->info.srcmsglen - (size_t)ctp->offset - sizeof(io_write_t)) {
		return EBADMSG;
	}

	/* set up the number of bytes (returned by client's write()) */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	_IO_SET_WRITE_NBYTES (ctp, nbytes);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	buf = (char *) osal_malloc(nbytes + 1u);
	if (buf == NULL)
		return(-ENOMEM);

    /*
     *  Read the data from the sender's message.
     *  We're not assuming that all of the data fit into the
     *  resource manager library's receive buffer.
     */
    resmgr_msgget(ctp, buf, nbytes, sizeof(msg->i));


	status = bpu_write_with_user(core, buser, buf, nbytes);
	if (status != (int)nbytes) {
		bpu_pr_err("%s %d bytes not fully wrote!\n", __func__, nbytes);
	}
	osal_free(buf);

	return (_RESMGR_NPARTS (0));

}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_open(resmgr_context_t *ctp, io_open_t *msg,
			RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core_osdev *osdev = container_of(handle, struct bpu_core_osdev, iofunc_attr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = container_of(osdev, struct bpu_core, osdev);
	struct bpu_user *buser;
	iofunc_ocb_t *ocb = NULL;
	int32_t ret;


	ThreadCtl(_NTO_TCTL_IO_PRIV, NULL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		bpu_pr_err("%s:alloc ocb mem failed\n", __func__);
		return -ENOMEM;
	}
	iofunc_attr_lock(&core->osdev.iofunc_attr);
	ret = iofunc_ocb_attach(ctp, msg, ocb, &core->osdev.iofunc_attr, NULL);
	iofunc_attr_unlock(&core->osdev.iofunc_attr);
	if (ret != 0) {
		osal_free(ocb);
		bpu_pr_err("attach ocb failed\n");
		return ret;
	}


	osal_mutex_lock(&core->m_lock);
	ret = bpu_core_check_to_open(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		return ret;
	}

	buser = bpu_core_create_user(core);
	if (buser == NULL) {
		osal_mutex_unlock(&core->m_lock);
		return -ENOMEM;
	}
	ocb->reserved = (void *)buser;

	buser->is_alive = 1;
	buser->running_task_num = 0;

	osal_atomic_inc(&core->open_counter);
	osal_mutex_unlock(&core->m_lock);

	osal_pr_debug("bpu_core_open success\n");
	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief bpu core deivce fops release callback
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
static int32_t bpu_core_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	struct bpu_core *core;
	uint64_t flags;

	if (buser == NULL) {
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	core = (struct bpu_core *)buser->host;
	osal_pr_debug("bpu_core_release \n");
	osal_mutex_lock(&core->m_lock);
	bpu_core_wait_user_tasks(core, buser);
	osal_mutex_unlock(&core->m_lock);

	osal_mutex_lock(&core->m_lock);
	osal_atomic_dec(&core->open_counter);

	bpu_core_release_fw_mem(core);

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	bpu_core_discard_user(buser);
	ocb->reserved = NULL;
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
	osal_mutex_unlock(&core->m_lock);
	iofunc_attr_lock(&core->osdev.iofunc_attr);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&core->osdev.iofunc_attr);
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(ocb);
	return 0;
}



/**
 * @brief parse bpu clock dts
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_parse_clk_dts(struct platform_device *pdev, struct bpu_core *core)
{
	int32_t i;
	int32_t ret;
	struct clk *clock;
	static struct bpu_clocks bpu_clks = {
		.clks = {NULL},
		.names = {
			"bpu_clk0",
			"bpu_clk1",
			"bpu_clk2",
			"bpu_clk3",
			"bpu_clk4",
			"bpu_clk5",
		}
	};

	core->osdev.clks = &bpu_clks;

	for (i = 0; i < 6; i++) {
		clock = devm_clk_get(&pdev->dev, bpu_clks.names[i]);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
		if (IS_ERR(clock)) {
			osal_pr_debug("Can't get bpu clk: %s\n", bpu_clks.names[i]);
			clock = NULL;
		} else {
			ret = clk_prepare_enable(clock);
			if (ret != 0) {
				osal_pr_debug("bpu core[%d] clk enable failed\n",core->index);
			}

			clk_disable_unprepare(clock);
		}
		bpu_clks.clks[i] = clock;
	}
}

/**
 * @brief parse bpu core power related device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_parse_power_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct device *dev = &pdev->dev;
	// struct regulator *regu;
	struct reset_control *rst;

#if CONFIG_PM_READY
	regu = devm_regulator_get_optional(dev, "bpu_regu");
	if (IS_ERR(regu)) {
		/* some platform not has regulator, so just report error info */
		regu = NULL;
		osal_pr_debug("Can't get bpu core regulator\n");
	}
	core->osdev.regu = regu;
#endif
	rst = devm_reset_control_get(dev, "bpu_rst");
	if (rst == NULL) {
		/* some platform not has rst, so just report error info */
		rst = NULL;
		osal_pr_debug("Can't get bpu core rst\n");
	}
	core->osdev.rst = rst;

	bpu_core_parse_clk_dts(pdev, core);


}

/**
 * @brief parse bpu memory dts
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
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
static int32_t bpu_core_parse_mem_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct resource *res;
	struct device *dev = &pdev->dev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		bpu_dev_err(core, "Can't get bpu core resource error\n");
		return -ENODEV;
	}

	core->inst.base = devm_ioremap_resource(dev, res);
	if (IS_ERR(core->inst.base)) {
		bpu_dev_err(core, "Can't get bpu core resource failed\n");
		return (int32_t)PTR_ERR(core->inst.base);
	}


	return 0;
}

/**
 * @brief parse bpu core device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS],## violation reason SYSSW_V_VOCF_04
static int32_t bpu_core_parse_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct device_node *np;
	bpu_core_hw_inst_t *inst;
	struct device *dev, *stl_dev;
	uint32_t tmp_val;
	int32_t ret;

	inst = &core->inst;
	np = pdev->dev.of_node;
	dev = &pdev->dev;
	core->osdev.dev = dev;

	ret = bpu_core_bind_hp(bpu_core_hp_init(), core);
	if (ret < 0) {
		core->hyper = NULL;
		bpu_dev_err(core, "Can't get bpu core hp resource error\n");
	}

	stl_dev = bpu_stl_so_init();
	if(stl_dev != NULL)
		core->osdev.stl_dev = stl_dev;
	else
		core->osdev.stl_dev = NULL;

	ret = bpu_core_parse_mem_dts(pdev, core);
	if (ret != 0) {
		return ret;
	}

	ret = of_property_read_u32(np, "vm_thres", &inst->vm_thres);
	if (ret < 0) {
		inst->vm_thres = PERSENT;
	} else {
		if (inst->vm_thres > PERSENT) {
			inst->vm_thres = PERSENT;
		}
	}

	inst->is_sim = 0;
	ret = of_property_read_u32(np, "simulator", &tmp_val);
	if ( ret == 0) {
		if (tmp_val > 0u) {
			inst->is_sim = 1;
		}
	}

	ret = of_property_read_u32(np, "mem-heap-size", &inst->mem_heap_size);
	if (ret < 0) {
		inst->mem_heap_size = 0x1000000;
	}

	ret = of_property_read_u32(np, "cnn-id", &tmp_val);
	if (ret < 0) {
		ret = of_property_read_u32(np, "id", &tmp_val);
		if (ret < 0) {
			bpu_dev_err(core, "Can't get bpu core index\n");
			return ret;
		}
	}
	core->index = (int32_t)tmp_val;

	ret = of_property_read_u32(np, "power_delay", &core->power_delay);
	if (ret < 0) {
		core->power_delay = 600;
	}

	bpu_core_parse_power_dts(pdev, core);

	// core->irq = 23;
	core->irq = irq_of_parse_and_map(np, 0);
	if (core->irq <= 0u) {
		bpu_dev_err(core, "Can't find bpu core irq\n");
		return -EFAULT;
	}

#if CONFIG_SMMU_READY
	if (dev->iommu != NULL) {
		core->use_iommu = 1u;
	} else {
		core->use_iommu = 0u;
	}
#endif

	/* BPU IP support 36bit address */
#ifdef CONFIG_DMA_READY
	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(36));
	if (ret != 0) {
		dev_err(dev, "Set iommu address mask width failed\n");
	}
#endif
	return 0;
}


static int32_t bpu_core_irq_init(struct bpu_core *core)
{
	pthread_t pth_bpu;
	if (pthread_create(&pth_bpu, NULL, bpu_core_irq_thread, core) != 0) {
		bpu_pr_err("Create bpu thread error\n");
		return -1;
	}
	(void)pthread_setname_np(pth_bpu, "bpu_core_irq_thread");
	pthread_join(pth_bpu, NULL);

	InterruptMask(0, core->osdev.irq_id);

	return 0;
}
#if 0
/**
 * @brief release irq
 *
 * @param[in] pdev: bpu core platform device pointer
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_irq_deinit(struct platform_device *pdev, struct bpu_core *core)
{
	// devm_free_irq(&pdev->dev, core->irq, core);
}
#endif

static void *bpu_device_io_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)data;
	dispatch_context_t *ctp;

	ctp = dispatch_context_alloc(core->osdev.dpp);

	/* start the resource manager message loop */
	while(1) {
		if(dispatch_block(ctp) == NULL) {
			bpu_pr_err("%s block error\n", __func__);
			break;
		}

		dispatch_handler(ctp);
	}

	return NULL;

}


/**
 * @brief alloc misc device
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_create_resmgr(struct bpu_core *core)
{
	char pathname[PATH_NAME_LEN];
	int32_t ret = 0;
	int core_id = 0;
	static pthread_attr_t pthread_default_attr;

	ThreadCtl(_NTO_TCTL_IO, NULL);
	core->osdev.dpp = dispatch_create();
	if (core->osdev.dpp == NULL) {
		bpu_pr_err("Unable to allocate dispatch handle\n");
		return -ENOMEM;
	}

	memset(&core->osdev.resmgr_attr, 0, sizeof(core->osdev.resmgr_attr));
	core->osdev.resmgr_attr.nparts_max = 1;
	core->osdev.resmgr_attr.msg_max_size = 2048;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &core->osdev.connect_funcs,
					_RESMGR_IO_NFUNCS, &core->osdev.io_funcs);
	core->osdev.connect_funcs.open = bpu_core_open;
	core->osdev.io_funcs.devctl = bpu_core_ioctl;
	core->osdev.io_funcs.notify = bpu_core_poll;
	core->osdev.io_funcs.close_ocb = bpu_core_release;
	core->osdev.io_funcs.read = bpu_core_read;
	core->osdev.io_funcs.write = bpu_core_write;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	iofunc_attr_init(&core->osdev.iofunc_attr, S_IFNAM | 0666, NULL, NULL);
	core->osdev.iofunc_attr.nbytes = 2048;
	// core->osdev.iofunc_attr.reserved = ;

	ret = snprintf(pathname, PATH_NAME_LEN, "/dev/bpu_core%d", core_id);
	if (ret <= 0) {
		bpu_pr_err("%s create failed\n", pathname);
		return ret;
	}

	core->osdev.link_id = resmgr_attach(core->osdev.dpp, &core->osdev.resmgr_attr, pathname, _FTYPE_ANY, 0,
				&core->osdev.connect_funcs, &core->osdev.io_funcs, &core->osdev.iofunc_attr);
	if (core->osdev.link_id < 0) {
		dispatch_destroy(core->osdev.dpp);
		bpu_pr_err("Unable to attach %s.\n", pathname);
		return -ENODEV;
	}
	init_default_attr(&pthread_default_attr);
	ret = pthread_create(&core->osdev.io_thd, &pthread_default_attr, bpu_device_io_thread, core);
	if (ret != 0) {
		bpu_pr_err("failed to create io thread for %s \n", pathname);
		return ret;
	}
	(void)pthread_setname_np(core->osdev.io_thd, "bpu_device_io_thread");

	return 0;
}

#ifdef ENABLE_QNX_SMMU
static int32_t bpu_smmu_client_create()
{
	#define J6E_BPU_HP_BASE		0x28100000
	#define J6E_BPU_HP_SIZE		0x6000
	#define J6E_BPU_VM0_BASE	0x28108000
	#define J6E_BPU_VM0_SIZE	0x1000
	#define J6E_BPU_RESERVED_PADDR	0x9A000000
	#define J6E_BPU_RESERVED_VADDR	0x9A000000
	#define J6E_BPU_RESERVED_LEN	0x6000000
	int ret = 0;
	uint64_t bpu_smmu_client_dev_info[][2] = {
#ifdef ENABLE_QNX_SMMU_HP
		{J6E_BPU_HP_BASE, J6E_BPU_HP_SIZE},
#endif
		{J6E_BPU_VM0_BASE, J6E_BPU_VM0_SIZE},
	};
#ifdef ENABLE_QNX_SMMU_HP
	struct smmu_fixed_map_entry bpu_fixed_entry[1] = {
		[0] = {
			.fixed_vaddr = J6E_BPU_RESERVED_VADDR,
			.fixed_paddr = J6E_BPU_RESERVED_PADDR,
			.mapping_len = J6E_BPU_RESERVED_LEN
		}
	};
#endif

#ifdef ENABLE_QNX_SMMU_STATIC_MAPPING
	struct smmu_fixed_map_entry bpu_fixed_entry_static[] = {
		{
			.fixed_vaddr = 0x18000000,
			.fixed_paddr = 0x468000000,
			.mapping_len = 0x68000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0xF0000000,
			.fixed_paddr = 0x800000000,
			.mapping_len = 0x50000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0x80000000,
			.fixed_paddr = 0x400000000,
			.mapping_len = 0x68000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
	};

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	g_bpu_smmu = smmu_client_create(bpu_smmu_client_dev_info, \
			sizeof(bpu_smmu_client_dev_info) / sizeof(bpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_STATIC_MAPPING);
	if (IS_ERR((void *)g_bpu_smmu)) {
		osal_pr_info("%s: bpu smmu client create failed.\n", __func__);
		return -EFAULT;
	}
	ret = g_bpu_smmu->smmu_fixed_map(g_bpu_smmu, bpu_fixed_entry_static, sizeof(bpu_fixed_entry_static)/ sizeof(bpu_fixed_entry_static[0]));
	if (ret < 0) {
		osal_pr_err("%s: bpu smmu fixed map failed, %d.\n", __func__, ret);
		smmu_client_destroy(g_bpu_smmu);
		return -EFAULT;
	}
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	g_bpu_smmu = smmu_client_create(bpu_smmu_client_dev_info, \
			sizeof(bpu_smmu_client_dev_info) / sizeof(bpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_DYNAMIC_MAPPING);
	if (IS_ERR((void *)g_bpu_smmu)) {
		osal_pr_info("%s: bpu smmu client create failed.\n", __func__);
		return -EFAULT;
	}
#endif

#ifdef ENABLE_QNX_SMMU_HP
	ret = g_bpu_smmu->smmu_fixed_map(g_bpu_smmu, bpu_fixed_entry, 1);
#endif
	return ret;
}

struct smmu_client * bpu_get_smmu_handle(void)
{
	if (g_bpu_smmu == NULL) {
		if (bpu_smmu_client_create()) {
			return NULL;
		}
	}
	return g_bpu_smmu;
}

static int32_t bpu_smmu_client_register(struct device *dev)
{
	if(dev->iommu == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		dev->iommu = (struct dev_iommu *)osal_kzalloc(sizeof(struct dev_iommu), 0);
		if (dev->iommu == NULL) {
			osal_pr_err(" %s no memory left\n", __func__);
			return -1;
		}
	}

	dev->iommu->priv = bpu_get_smmu_handle();
	if (dev->iommu->priv == NULL) {
		osal_pr_err(" %s no smmu handle found\n", __func__);
		return -1;
	}

	return 0;
}

static int32_t bpu_smmu_client_unregister(struct device *dev)
{
	struct smmu_client *p_bpu_smmu_client;

	if(dev->iommu != NULL) {
		if (dev->iommu->priv != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			p_bpu_smmu_client = (struct smmu_client *)dev->iommu->priv;
			smmu_client_destroy(p_bpu_smmu_client);
		}
		osal_kfree(dev->iommu);
	}

	return 0;
}
#endif
/**
 * @NO{S04E02C02I}
 * @brief Linux driver probe function
 *
 * @param[in] pdev: bpu core platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_probe(struct platform_device *pdev)
{
	struct bpu_core *core;
	struct bpu_core_mem *log_mem;
	int32_t ret;

	osal_pr_info(" %s pdev->name:%s, node_name:%s\n", __func__, pdev->name, pdev->dev.of_node->name);
	core = bpu_core_dev_alloc();
	if (core == NULL) {
		return -ENOMEM;
	}
	core->osdev.dev = &pdev->dev;
	dev_set_drvdata(&pdev->dev, core);

	log_mem = &core->log_mem;

#ifdef ENABLE_QNX_SMMU
	ret = bpu_smmu_client_register(core->osdev.dev);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core register smmu client failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}
#endif

	ret = bpu_core_parse_dts(pdev, core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core parse dts failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_pm_ctrl(core, 1, 1);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core PM enable failed when probe!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_mem_alloc(core, LOG_MEM_SIZE, log_mem);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core log mem alloc failed[0x%llx]\n", LOG_MEM_SIZE);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_create_resmgr(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_create_sys(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe sys failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_msg_init(core); //proc
	if (ret != 0) {
		bpu_dev_err(core,"BPU proc msg create fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_discard_sys;
	}

	ret = bpu_core_dvfs_register(core, NULL);
	if (ret != 0) {
		osal_pr_warn("BPU core dvfs register fail\n");
	}

	ret = bpu_core_register(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_dvfs;
	}

	bpu_core_hw_inst_data_init(core);

	ret = bpu_ipc_probe();
	if (ret) {
		bpu_dev_err(core, "no bpu ipc channel find\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unregister_core;
	}

	osal_pr_debug("bpu_core_init success\n");
	return 0;

err_unregister_core:
	bpu_core_unregister(core);
err_unregister_dvfs:
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
err_discard_sys:
	bpu_core_discard_sys(core);
err_log_mem_free:
	(void)bpu_core_mem_free(core, log_mem);
#ifdef ENABLE_QNX_SMMU
	bpu_smmu_client_unregister(core->osdev.dev);
#endif
err_bpu_dev_free:
	osal_free((void *)core->run_task_buf);
	osal_kfree((void *)core);

	return -1;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux driver remove function
 *
 * @param[in] pdev: bpu core platform device pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_exit(struct bpu_core *core)
{
	//bpu_core_irq_deinit(pdev, core);
	bpu_core_unregister(core);
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
	bpu_core_discard_sys(core);
//	bpu_core_free_misc_dev(core);
	bpu_core_free_fifos(core);
	(void)bpu_core_mem_free(core, &core->log_mem);
	(void)bpu_core_pm_ctrl(core, 1, 0);
	osal_free((void *)core->run_task_buf);
	osal_kfree((void *)core);

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief Qnx init function
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct bpu_core *bpu_core_init(void)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("bpu", "hobot,hobot-bpu", bpu_core_probe);
	if (pdev == NULL) {
		bpu_pr_err("Can not find bpu device\n");
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return (struct bpu_core *)dev_get_drvdata(&pdev->dev);
}

void *bpu_core_thread(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	sem_t *sem = (sem_t *)arg;
	struct bpu_core *core;
	int ret;

	sem_wait(sem);
	core = bpu_core_init();
	if (core == NULL) {
		bpu_pr_err("bpu core Init Failed, ret %x\n", core);
		return NULL;
	}

	ret = bpu_hw_io_init();
	if (ret != 0) {
		bpu_pr_err("bpu hw Init Failed, ret %x\n", ret);
		return NULL;
	}

	ret = bpu_core_irq_init(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core irq init failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		return NULL;
	}
	bpu_pr_err("bpu_core_thread destory.\n");
	bpu_hw_io_exit();
	bpu_core_exit(core);
	return NULL;
}



