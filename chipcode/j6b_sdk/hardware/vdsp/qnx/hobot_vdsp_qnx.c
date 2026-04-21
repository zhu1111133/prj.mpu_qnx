/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2024-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_vdsp_qnx.c
 *
 * @NO{S05E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2025 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sysfs_api.h>
#include "hobot_vdsp.h"
#include "hobot_vdsp_qnx.h"

#define VDSP_RM_ATTR_MAX_MSG_SIZE  (4120)

#define VDSP_THREAD_STACK_SIZE (32 * 1024)

#if defined pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "%s:%d " fmt, __func__, __LINE__
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB

#define J6E_VDSP_BASE	0x22230000
#define J6E_VDSP_SIZE	0x10000
#define J6E_VDSP_RSV_ADDR_REG1	0x25005000 // MCU_UART0 +NA
#define J6E_VDSP_RSV_ADDR_REG2	0x25005000 // MCU_UART0 +NA
#define J6E_VDSP_RSV_ADDR_REG3	0x25005000 // CPU_UART0
#define J6E_VDSP_RSV_ADDR_REG4	0x25005000 // CPU_UART1 +NA
#define J6E_VDSP_RSV_ADDR_REG5	0x25880000 // CPU_MBOX1
#define J6E_VDSP_RSV_ADDR_REG6	0x25860000 // CPU_HWSPINLOCK_INS0
#define J6E_VDSP_RSV_ADDR_REG7	0x25860000 // CPU_HWSPINLOCK_INS1 +NA
#define J6E_VDSP_RSV_ADDR_REG8	0x25830000 // CPUSYS_ROUTER
#define J6E_VDSP_RSV_ADDR_REG9	0x20147000 // CPU_RTC
#define J6E_VDSP_RSV_REG_LEN	0x10000

#define J6E_VDSP_RSV_PADDR_MEM1	0x23000000 // TCM
#define J6E_VDSP_RSV_VADDR_MEM1	0x23000000
#define J6E_VDSP_RSV_LEN_MEM1	0x90000
#define J6E_VDSP_RSV_PADDR_MEM2	0xB2400000 // DDR
#define J6E_VDSP_RSV_VADDR_MEM2	0xF0000000
#define J6E_VDSP_RSV_LEN_MEM2	0x01C00000
#define J6E_VDSP_RSV_PADDR_MEM3	0xB5600000 // IPC
#define J6E_VDSP_RSV_VADDR_MEM3	0xB5600000
#define J6E_VDSP_RSV_LEN_MEM3	0x00A00000

#else

#define J6E_VDSP_BASE	0x35010000
#define J6E_VDSP_SIZE	0x10000
#define J6E_VDSP_RSV_ADDR_REG1	0x23400000
#define J6E_VDSP_RSV_ADDR_REG2	0x23410000
#define J6E_VDSP_RSV_ADDR_REG3	0x394A0000
#define J6E_VDSP_RSV_ADDR_REG4	0x394B0000
#define J6E_VDSP_RSV_ADDR_REG5	0x29f00000
#define J6E_VDSP_RSV_ADDR_REG6	0x290c0000
#define J6E_VDSP_RSV_ADDR_REG7	0x290d0000
#define J6E_VDSP_RSV_ADDR_REG8	0x290F0000
#define J6E_VDSP_RSV_ADDR_REG9	0x2a830000
#define J6E_VDSP_RSV_REG_LEN	0x10000

#define J6E_VDSP_RSV_PADDR_MEM1	0x08000000
#define J6E_VDSP_RSV_VADDR_MEM1	0x08000000
#define J6E_VDSP_RSV_LEN_MEM1	0x90000
#define J6E_VDSP_RSV_PADDR_MEM2	0xB0000000
#define J6E_VDSP_RSV_VADDR_MEM2	0xF0000000
#define J6E_VDSP_RSV_LEN_MEM2	0x04000000
#define J6E_VDSP_RSV_PADDR_MEM3	0xB5600000
#define J6E_VDSP_RSV_VADDR_MEM3	0xB5600000
#define J6E_VDSP_RSV_LEN_MEM3	0x00A00000

#endif

struct vdsp_dev {
	int32_t id;
	struct sysfs sysfs;
	struct sysfs sysfs_alias;
	/* compat struct */
	struct platform_device *vdsp_pdev;

	// resmgr
	int32_t resmgr_id;
	dispatch_t *dpp;
	thread_pool_t *tpp;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	iofunc_notify_t notify[3];
	iofunc_attr_t attr_base;
};

struct vdsp_ocb_data {
	struct file filp;
	struct vdsp_dev *vdsp_dev;
};

struct vdsp_file_open_pdata;

extern uint32_t vdsp_get_cid_from_open_pdata(struct vdsp_file_open_pdata *open_pdata);

static struct smmu_client* vdsp_smmu_client_create()
{
	static uint64_t vdsp_smmu_client_dev_info[][2] = {
		{J6E_VDSP_BASE, J6E_VDSP_SIZE},
	};
	static struct smmu_fixed_map_entry vdsp_fixed_entry[] = {
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG3,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG3,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG4,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG4,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG5,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG5,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG6,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG6,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG7,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG7,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG8,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG8,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_ADDR_REG9,
			.fixed_paddr = J6E_VDSP_RSV_ADDR_REG9,
			.mapping_len = J6E_VDSP_RSV_REG_LEN,
			.iommu_port = IOMMU_READ | IOMMU_WRITE | IOMMU_MMIO,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_VADDR_MEM1,
			.fixed_paddr = J6E_VDSP_RSV_PADDR_MEM1,
			.mapping_len = J6E_VDSP_RSV_LEN_MEM1,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_VADDR_MEM2,
			.fixed_paddr = J6E_VDSP_RSV_PADDR_MEM2,
			.mapping_len = J6E_VDSP_RSV_LEN_MEM2,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = J6E_VDSP_RSV_VADDR_MEM3,
			.fixed_paddr = J6E_VDSP_RSV_PADDR_MEM3,
			.mapping_len = J6E_VDSP_RSV_LEN_MEM3,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
	};

	struct smmu_client* smmu_cli;
	smmu_cli = smmu_client_create(vdsp_smmu_client_dev_info,
		ARRAY_SIZE(vdsp_smmu_client_dev_info), HOBOT_SMMU_DYNAMIC_MAPPING);
	if (IS_ERR((void *)smmu_cli)) {
		pr_info("vdsp smmu client create failed\n");
		return NULL;
	}

	int32_t ret = smmu_cli->smmu_fixed_map(smmu_cli, vdsp_fixed_entry,
		sizeof(vdsp_fixed_entry) / sizeof(vdsp_fixed_entry[0]));
	if (ret < 0) {
		pr_err("vdsp smmu fixed map failed ret:%d\n", ret);
		smmu_client_destroy(smmu_cli);
		return NULL;
	}
	return smmu_cli;
}

static int32_t vdsp_reserve_iova_as(int32_t fd, uint64_t va, uint32_t len)
{
	uint64_t mapped_va;
	mapped_va = (uint64_t)mmap((void *)va, len, PROT_READ, MAP_SHARED | MAP_FIXED, fd, 0);
	if (mapped_va != va) {
		pr_err("fail to reserve va:0x%lx, mapped_va:0x%lx\n", va, mapped_va);
		return -1;
	}
	pr_info("fixed mapping va:0x%lx len:0x%x\n", va, len);
	return 0;
}

static int32_t vdsp_reserve_iova_all()
{
	int32_t ret;
	int32_t fd;

	ret = procmgr_ability(0, PROCMGR_AID_MAP_FIXED | PROCMGR_AOP_ALLOW | PROCMGR_ADN_ROOT | PROCMGR_AID_EOL);
	if (ret != 0) {
		pr_err("set PROCMGR_AID_MAP_FIXED failed, ret:%d\n", ret);
		return ret;
	}

	fd = open("/dev/zero", O_RDONLY);
	if (fd < 0) {
		pr_err("fail to open /dev/zero\n");
		return -1;
	}

	(void)vdsp_reserve_iova_as(fd, J6E_VDSP_RSV_ADDR_REG1, J6E_VDSP_RSV_REG_LEN);
	(void)vdsp_reserve_iova_as(fd, J6E_VDSP_RSV_ADDR_REG2, J6E_VDSP_RSV_REG_LEN);

	(void)close(fd);

	return 0;
}

static int32_t vdsp_smmu_client_register(struct hobot_vdsp_dev_data *vdev)
{
	int32_t ret = 0;
	struct device *dev = vdev->dev;

	ret = vdsp_reserve_iova_all();
	if (ret != 0) {
		dev_err(vdev->dev, "vdsp reserve iova failed ret:%d\n", ret);
		return -EFAULT;
	}

	dev->iommu = osal_kzalloc(sizeof(struct dev_iommu), 0);
	if (dev->iommu == NULL) {
		pr_err("no memory left\n");
		return -EFAULT;
	}

	struct smmu_client* smmu_cli = vdsp_smmu_client_create();
	if (smmu_cli == NULL) {
		dev_err(dev, "no vdsp ion smmu handle found\n");
		osal_kfree(dev->iommu);
		dev->iommu = NULL;
		return -EFAULT;
	}
	dev->iommu->priv = vdev->vdsp_ion_client->smmu = smmu_cli;

	return ret;
}

static int32_t vdsp_smmu_client_unregister(struct device *dev)
{
	if(dev->iommu != NULL) {
		if (dev->iommu->priv != NULL) {
			smmu_client_destroy((struct smmu_client *)dev->iommu->priv);
		}
		osal_kfree(dev->iommu);
		dev->iommu = NULL;
	}

	return 0;
}

static int32_t hobot_vdsp_probe_warpper(struct platform_device *pdev)
{
	int32_t ret = hobot_vdsp_driver.probe(pdev);
	if (0 == ret) {
		ret = vdsp_smmu_client_register(platform_get_drvdata(pdev));
	}

	return ret;
}

static int32_t hobot_vdsp_remove_warpper(struct platform_device *pdev)
{
	(void)vdsp_smmu_client_unregister(platform_get_drvdata(pdev));
	return hobot_vdsp_driver.remove(pdev);
}

static const struct file_operations* vdsp_fops_get(RESMGR_OCB_T *ocb)
{
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	struct hobot_vdsp_dev_data *vdev = ocb_data->vdsp_dev->vdsp_pdev->dev.driver_data;
	const struct miscdevice *miscdev = &vdev->miscdev;
	return miscdev->fops;
}

static int32_t vdsp_cdev_open(
	resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
	int32_t ret;
	struct vdsp_dev *vdsp_dev = NULL;
	iofunc_ocb_t *ocb;

	vdsp_dev = (struct vdsp_dev *)container_of(handle, struct vdsp_dev, attr_base);

	pr_debug("vdsp%d open begin\n", vdsp_dev->id);

	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		pr_err("vdsp%d alloc ocb error\n", vdsp_dev->id);
		return -ENOMEM;
	}

	iofunc_attr_lock(&vdsp_dev->attr_base);
	ret = iofunc_open(ctp, msg, &vdsp_dev->attr_base, 0, 0);
	if (ret != 0) {
		free(ocb);
		pr_err("vdsp%d iofunc_open error ret:%d\n", vdsp_dev->id, ret);
		iofunc_attr_unlock(&vdsp_dev->attr_base);
		return ret;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	iofunc_attr_unlock(&vdsp_dev->attr_base);
	if (ret != 0) {
		free(ocb);
		pr_err("vdsp%d ocb attach error ret:%d\n", vdsp_dev->id, ret);
		return ret;
	}

	struct hobot_vdsp_dev_data *p = vdsp_dev->vdsp_pdev->dev.driver_data;
	struct vdsp_ocb_data *ocb_data = osal_calloc(1, sizeof(struct vdsp_ocb_data));
	if (ocb_data == NULL) {
		iofunc_ocb_detach(ctp, ocb);
		free(ocb);
		pr_err("vdsp%d alloc vdsp_ocb_data error\n", vdsp_dev->id);
		return -ENOMEM;
	}
	ocb_data->vdsp_dev = vdsp_dev;
	ocb_data->filp.private_data = &p->miscdev;
	ocb->reserved = ocb_data;

	ret = vdsp_fops_get(ocb)->open(NULL, &ocb_data->filp);
	if (ret != 0) {
		pr_err("vdsp%d open drv failed with ret:%d\n", vdsp_dev->id, ret);
		free(ocb_data);
		iofunc_ocb_detach(ctp, ocb);
		osal_free(ocb);
	}

	pr_debug("vdsp%d open end\n", vdsp_dev->id);

	return ret;
}

static int32_t vdsp_cdev_release(
	resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	struct vdsp_dev *vdsp_dev = ocb_data->vdsp_dev;

	pr_debug("vdsp%d release begin\n", vdsp_dev->id);

	vdsp_fops_get(ocb)->release(NULL, &ocb_data->filp);

	iofunc_attr_lock(&vdsp_dev->attr_base);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&vdsp_dev->attr_base);
	osal_free(ocb->reserved);
	osal_free(ocb);

	pr_debug("vdsp%d release end\n", vdsp_dev->id);

	return 0;
}

static uint32_t vdsp_cdev_get_cid_from_ocb(RESMGR_OCB_T *ocb)
{
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	return vdsp_get_cid_from_open_pdata((struct vdsp_file_open_pdata *)ocb_data->filp.private_data);
}

static int32_t vdsp_cdev_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
	int rc = 0;
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	struct vdsp_dev *vdsp_dev = ocb_data->vdsp_dev;
	uint32_t cid = vdsp_cdev_get_cid_from_ocb(ocb);

	rc = iofunc_unblock_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (rc != _RESMGR_DEFAULT) {
		return rc;
	}

	if (cid == VDSP_MSG_INVALID_CID) {
		return 0;
	}

	pr_info("vdsp%d cid:%d cdev unblock rc:%d\n", vdsp_dev->id, cid, rc);
	rc = vdsp_msg_recv_abort(vdsp_dev->id, cid);
	if (rc != 0) {
		pr_err("vdsp%d cid:%d recv abort fail with rc:%d\n", vdsp_dev->id, cid, rc);
	}
	pr_info("vdsp%d cid:%d abort recv done\n", vdsp_dev->id, cid);

	return EOK;
}

static int32_t vdsp_cdev_write(
	resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return 0;
}

static int32_t vdsp_cdev_read(
	resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	char *buf = NULL;
	int32_t nbytes = 0;
	int32_t ret = 0;
	ssize_t rc = 0;
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;

	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		return ret;
	}

	/* check if message buffer is too short */
	nbytes = msg->i.nbytes;
	if (nbytes > ctp->msg_max_size) {
		nbytes = ctp->msg_max_size;
	}
	buf = (char *)msg;

	rc = vdsp_fops_get(ocb)->read(&ocb_data->filp, buf, nbytes, (loff_t *)&ocb->offset);
	if (rc >= 0) {
		if ( rc == 0) {
			nbytes = 0;
		}
		_IO_SET_READ_NBYTES(ctp, nbytes);
		return _RESMGR_PTR(ctp, buf, nbytes);
	} else {
		// client read return -1 with errno(-rc)
		return -rc;
	}
}

static int32_t vdsp_cdev_ioctl(
	resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t retval = 0;
	uint16_t d_size;
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	struct vdsp_dev *vdsp_dev = ocb_data->vdsp_dev;
	uint8_t stack_buf[VDSP_RM_ATTR_MAX_MSG_SIZE] = {0};
	void *arg = NULL;

	retval = iofunc_devctl_default(ctp, msg, ocb);
	if (retval != _RESMGR_DEFAULT) {
		pr_err("iofunc devctrl failed\n");
		return retval;
	}

	if (msg->i.nbytes > ctp->msg_max_size) {
		pr_err("%s cdev: iofunc data(size=%d) is larger than msg buffer(size=%ld)\n",
			__func__, msg->i.nbytes, ctp->msg_max_size);
		return ENOMEM;
	}

	arg = stack_buf;
	memcpy(arg, (void *)_DEVCTL_DATA(msg->i), msg->i.nbytes);
	iofunc_attr_unlock(&vdsp_dev->attr_base);
	retval = vdsp_fops_get(ocb)->unlocked_ioctl(&ocb_data->filp, msg->i.dcmd, (long unsigned int)arg);
	iofunc_attr_lock(&vdsp_dev->attr_base);
	if (retval < 0) {
		return -retval;
	}
	memcpy((void *)_DEVCTL_DATA(msg->i), arg, msg->i.nbytes);

	d_size = _IOC_SIZE(msg->i.dcmd);
	if (VDSP_IOCTL_MSG_RECV == msg->i.dcmd) {
		d_size += ((struct vdsp_msg_hdr*)_DEVCTL_DATA(msg->i))->payload_size;
	}
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = retval;
	msg->o.nbytes = d_size;
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

void vdsp_dev_notify_trigger(struct file *filp)
{
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)container_of(filp, struct vdsp_ocb_data, filp);
	iofunc_notify_trigger(ocb_data->vdsp_dev->notify, 1, IOFUNC_NOTIFY_INPUT);
}

static int32_t vdsp_dev_notify(
	resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	struct vdsp_ocb_data *ocb_data = (struct vdsp_ocb_data *)ocb->reserved;
	struct poll_table_struct wait = {};

	int32_t mask = vdsp_fops_get(ocb)->poll(&ocb_data->filp, &wait);
	if (0 != mask) {
		mask = _NOTIFY_COND_INPUT;
	}

	return iofunc_notify(ctp, msg, ocb_data->vdsp_dev->notify, mask, NULL, NULL);
}

static int32_t vdsp_dev_init(struct vdsp_dev *vdsp_dev)
{
	char dev_name[16];
	char dev_path[64];
	thread_pool_attr_t pool_attr;
	pthread_attr_t pattr;

	(void)snprintf(dev_name, sizeof(dev_name), "vdsp%d", vdsp_dev->id);

	if (name_attach(NULL, dev_name, 0) == NULL) {
		pr_err("vdsp%d device '%s' attach error\n", vdsp_dev->id, dev_name);
		return -EIO;
	}

	vdsp_dev->dpp = dispatch_create();
	if (vdsp_dev->dpp == NULL) {
		pr_err("vdsp%d dispatch_create error\n", vdsp_dev->id);
		return -EINVAL;
	}

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &vdsp_dev->connect_funcs,
			 _RESMGR_IO_NFUNCS, &vdsp_dev->io_funcs);

	vdsp_dev->connect_funcs.open = vdsp_cdev_open;
	vdsp_dev->io_funcs.read = vdsp_cdev_read;
	vdsp_dev->io_funcs.write = vdsp_cdev_write;
	vdsp_dev->io_funcs.devctl = vdsp_cdev_ioctl;
	vdsp_dev->io_funcs.notify = vdsp_dev_notify;
	vdsp_dev->io_funcs.close_ocb = vdsp_cdev_release;
	vdsp_dev->io_funcs.unblock = vdsp_cdev_unblock;

	snprintf(dev_path, sizeof(dev_path), "/dev/%s", dev_name);

	memset(&vdsp_dev->resmgr_attr, 0, sizeof(vdsp_dev->resmgr_attr));
	vdsp_dev->resmgr_attr.nparts_max = 1;
	vdsp_dev->resmgr_attr.msg_max_size = VDSP_RM_ATTR_MAX_MSG_SIZE;

	iofunc_attr_init(&vdsp_dev->attr_base, S_IFCHR | 0666, 0, 0);

	vdsp_dev->resmgr_id = resmgr_attach(vdsp_dev->dpp, &vdsp_dev->resmgr_attr, dev_path, _FTYPE_ANY, 0,
					  &vdsp_dev->connect_funcs, &vdsp_dev->io_funcs, &vdsp_dev->attr_base);
	if (vdsp_dev->resmgr_id < 0) {
		dispatch_destroy(vdsp_dev->dpp);
		(void)pr_err("vdsp%d resmgr_attach %s error:%d\n", vdsp_dev->id, dev_path, vdsp_dev->resmgr_id);
		return -EACCES;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = vdsp_dev->dpp;
	pool_attr.context_alloc = (void *)dispatch_context_alloc;
	pool_attr.block_func = (void *)dispatch_block;
	pool_attr.unblock_func = (void *)dispatch_unblock;
	pool_attr.handler_func = (void *)dispatch_handler;
	pool_attr.context_free = (void *)dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 10;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;
	pool_attr.tid_name = "vdsp_rm_pool";
	pool_attr.attr = &pattr;

	pthread_attr_init(pool_attr.attr);
	pthread_attr_setstacksize(pool_attr.attr, VDSP_THREAD_STACK_SIZE);

	/* allocate a thread pool handle */
	if ((vdsp_dev->tpp = thread_pool_create(&pool_attr, POOL_FLAG_USE_SELF)) == NULL) {
		pr_err("vdsp%d unable to initialize thread pool\n", vdsp_dev->id);
		dispatch_destroy(vdsp_dev->dpp);
		return -EINVAL;
	}

	return 0;
}

static int32_t vdsp_dev_run(struct vdsp_dev *vdsp_dev)
{
	pr_info("vdsp%d thread pool start...\n", vdsp_dev->id);

	/* start the threads, will not return */
	thread_pool_start(vdsp_dev->tpp);

	pr_info("vdsp%d thread pool return\n", vdsp_dev->id);

	return 0;
}

static void vdsp_dev_deinit(struct vdsp_dev *vdsp_dev)
{
	thread_pool_destroy(vdsp_dev->tpp);
	dispatch_destroy(vdsp_dev->dpp);
}

static ssize_t get_cnt_from_attribute_group(const struct attribute_group *attr_grp)
{
	ssize_t ret = 0;
	struct attribute **pattr = attr_grp->attrs;

	for (; NULL != *pattr; pattr++) {
		ret++;
	}

	return ret;
}

static struct device_attribute* get_dev_attr_by_name(const char *name)
{
	struct attribute **pattr = vdsp_ctrl_attr_group.attrs;

	for (; NULL != *pattr; pattr++) {
		struct device_attribute *dev_attr = container_of(*pattr, struct device_attribute, attr);
		if (strcmp(name, dev_attr->attr.name) == 0) {
			return dev_attr;
		}
	}

	pr_err("can not get dev attr by name:%s\n", name);
	return NULL;
}

// return linux compat device struct
static struct device* sysfs_to_device(struct sysfs *sysfs)
{
	return (struct device*)sysfs->priv;
}

static int32_t sysfs_linux_adapter_show(
	struct sysfs *sysfs, const char *name, char* buf, uint32_t)
{
	struct device *dev = sysfs_to_device(sysfs);
	struct device_attribute *dev_attr = get_dev_attr_by_name(name);
	return dev_attr->show(dev, dev_attr, buf);
}

static int32_t sysfs_linux_adapter_store(
	struct sysfs *sysfs, const char *name, char *buf, uint32_t len)
{
	struct device *dev = sysfs_to_device(sysfs);
	struct device_attribute *dev_attr = get_dev_attr_by_name(name);
	return dev_attr->store(dev, dev_attr, buf, len);
}

static struct sysfs_node* vdsp_create_sysfs_node_from_attr_grp(
	const struct attribute_group *attr_grp)
{
	struct attribute **pattr = attr_grp->attrs;
	ssize_t attr_cnt = get_cnt_from_attribute_group(attr_grp);

	// place NULL at the END as terminate
	struct sysfs_node *sysfs_node = calloc((attr_cnt + 1), sizeof(struct sysfs_node));

	for (int32_t offset = 0; NULL != *pattr; pattr++, offset++) {
		struct device_attribute *dev_attr = container_of(*pattr, struct device_attribute, attr);
		struct sysfs_node *sysfs_node_n = sysfs_node + offset;
		sysfs_node_n->name = dev_attr->attr.name;
		if (NULL != dev_attr->show) {
			sysfs_node_n->func.show = sysfs_linux_adapter_show;
		}
		if (NULL != dev_attr->store) {
			sysfs_node_n->func.store = sysfs_linux_adapter_store;
		}
	}

	return sysfs_node;
}

static void vdsp_destroy_sysfs_node(const struct sysfs_node* sysfs_node)
{
	free((void *)sysfs_node);
}

static int32_t vdsp_sysfs_init_internal(
	struct vdsp_dev *vdsp_dev, struct sysfs *sysfs, const char *vdsp_ctrl_dir)
{
	int32_t ret = 0;
	struct device *dev = &vdsp_dev->vdsp_pdev->dev;

	memset(sysfs, 0, sizeof(*sysfs));

	(void)snprintf(sysfs->path, sizeof(sysfs->path), vdsp_ctrl_dir, vdsp_dev->id);
	sysfs->nbytes = VDSP_SYSFS_BUF_SIZE;
	sysfs->exit = 0;
	sysfs->root = vdsp_create_sysfs_node_from_attr_grp(&vdsp_ctrl_attr_group);
	sysfs->priv = dev;

	ret = os_sysfs_init(sysfs);
	if (0 != ret) {
		vdsp_destroy_sysfs_node(sysfs->root);
		return -1;
	}

	return ret;
}

static int32_t vdsp_sysfs_init(struct vdsp_dev *vdsp_dev)
{
	(void)vdsp_sysfs_init_internal(vdsp_dev, &vdsp_dev->sysfs,
		"/sys/class/misc/vdsp%d/vdsp_ctrl");
	(void)vdsp_sysfs_init_internal(vdsp_dev, &vdsp_dev->sysfs_alias,
		"/sys/devices/virtual/misc/vdsp%d/vdsp_ctrl");

	return 0;
}

static int32_t vdsp_sysfs_deinit(struct vdsp_dev *vdsp_dev)
{
	struct sysfs* sysfs = &vdsp_dev->sysfs;
	struct sysfs* sysfs_alias = &vdsp_dev->sysfs_alias;

	os_sysfs_exit(sysfs);
	vdsp_destroy_sysfs_node(sysfs->root);

	os_sysfs_exit(sysfs_alias);
	vdsp_destroy_sysfs_node(sysfs_alias->root);

	return 0;
}

int32_t vdsp_resmgr_main()
{
	int32_t ret = 0;

	struct vdsp_dev vdsp_dev = {
		.id = 0,
	};

	char vdsp_name[16];
	char compatible[32];

	pr_info("vdsp resmgr begin\n");

	(void)snprintf(vdsp_name, sizeof(vdsp_name), "vdsp%d", vdsp_dev.id);
	(void)snprintf(compatible, sizeof(compatible), "hobot,vdsp%d", vdsp_dev.id);

	vdsp_dev.vdsp_pdev = qnx_drv_register_device(vdsp_name, compatible, hobot_vdsp_probe_warpper);
	if (!vdsp_dev.vdsp_pdev) {
		pr_err("vdsp%d probe_warpper error\n", vdsp_dev.id);
		return -1;
	}

	ret = vdsp_sysfs_init(&vdsp_dev);
	if (0 != ret) {
		pr_warn("vdsp%d init sysfs fail with ret:%d\n", vdsp_dev.id, ret);
		return -2;
	}

	do {
		ret = vdsp_dev_init(&vdsp_dev);
		if (ret != EOK) {
			pr_err("vdsp%d dev init fail with ret:%d\n", vdsp_dev.id, ret);
			break;
		}

		ret = vdsp_dev_run(&vdsp_dev);
		if (ret != EOK) {
			pr_err("vdsp%d dev run fail with ret:%d\n", vdsp_dev.id, ret);
		}

		vdsp_dev_deinit(&vdsp_dev);
	} while(0);

	hobot_vdsp_remove_warpper(vdsp_dev.vdsp_pdev);

	vdsp_sysfs_deinit(&vdsp_dev);

	pr_info("vdsp resmgr end\n");

	return ret;
}
