/**
 * @file hobot_vdsp_qnx.c
 *
 * @NO{S05E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <string.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <devctl.h>
#include <of_fdt.h>
#include <device.h>
#include <sysfs_api.h>
#include "hobot_vdsp.h"

#define VDSP_MAX_MSG_SIZE  (2048)

typedef struct os_dev {
	dispatch_t *dpp;
	thread_pool_t *tpp;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	iofunc_notify_t notify[3];
	int32_t device_id;
	iofunc_attr_t attr_base;
} os_dev_t;

struct vdsp_dev {
	int32_t id;
	struct os_dev os_dev;
	struct sysfs sysfs;
	struct sysfs sysfs_alias;
	/* compat struct */
	struct platform_device *vdsp_pdev;
	struct file filp;
};

// from hobot_vdsp_sys.c
extern struct attribute_group vdsp_ctrl_attr_group;

extern int32_t vdsp_char_open_warpper(struct file *filp);
extern long vdsp_char_ioctl_warpper(struct file *filp, unsigned int cmd, long unsigned int arg);
extern unsigned int vdsp_char_poll_warpper(struct file *filp, poll_table *wait);
extern int vdsp_char_release_warpper(struct inode *filinode, struct file *filp);
extern int32_t hobot_vdsp_probe_warpper(struct platform_device *pdev);

static int32_t vdsp_cdev_open(resmgr_context_t *ctp, io_open_t *msg,
			      RESMGR_HANDLE_T *handle, void *extra)
{
	int32_t ret;
	struct os_dev *os_dev = NULL;
	struct vdsp_dev *vdsp_dev = NULL;
	iofunc_ocb_t *ocb;

	os_dev = (struct os_dev *)container_of(handle, struct os_dev, attr_base);
	vdsp_dev = (struct vdsp_dev *)container_of(os_dev, struct vdsp_dev, os_dev);

	pr_debug("vdsp%d open begin\n", vdsp_dev->id);

	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		pr_err("alloc ocb error\n");
		return -ENOMEM;
	}

	iofunc_attr_lock(&os_dev->attr_base);
	ret = iofunc_open(ctp, msg, &os_dev->attr_base, 0, 0);
	if (ret != 0) {
		free(ocb);
		pr_err("iofunc_open error ret:%d\n", ret);
		iofunc_attr_unlock(&os_dev->attr_base);
		return ret;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	iofunc_attr_unlock(&os_dev->attr_base);
	if (ret != 0) {
		free(ocb);
		pr_err("ocb attach error ret:%d\n", ret);
		return ret;
	}

	ocb->reserved = vdsp_dev;

	ret = vdsp_char_open_warpper(&vdsp_dev->filp);
	if (ret != 0) {
		pr_err("open vdsp drv failed with ret:%d\n", ret);
		iofunc_ocb_detach(ctp, ocb);
		osal_free(ocb);
	}

	pr_debug("vdsp%d open end\n", vdsp_dev->id);

	return ret;
}

static int32_t vdsp_cdev_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	struct vdsp_dev *vdsp_dev = NULL;

	vdsp_dev = (struct vdsp_dev *)ocb->reserved;

	pr_debug("vdsp%d release begin\n", vdsp_dev->id);

	vdsp_char_release_warpper(NULL, &vdsp_dev->filp);

	iofunc_attr_lock(&vdsp_dev->os_dev.attr_base);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&vdsp_dev->os_dev.attr_base);
	osal_free(ocb);

	pr_debug("vdsp%d release end\n", vdsp_dev->id);

	return 0;
}

static int32_t vdsp_cdev_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	return 0;
}

static int32_t vdsp_cdev_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	return 0;
}

static int32_t vdsp_cdev_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t retval = 0;
	uint16_t d_size;
	struct vdsp_dev *vdsp_dev = (struct vdsp_dev *)ocb->reserved;

	retval = iofunc_devctl_default(ctp, msg, ocb);
	if (retval != _RESMGR_DEFAULT) {
		pr_err("iofunc devctrl failed\n");
		return retval;
	}

	retval = vdsp_char_ioctl_warpper(&vdsp_dev->filp, msg->i.dcmd, (uint64_t)_DEVCTL_DATA(msg->i));
	if (retval < 0) {
		return -retval;
	}

	d_size = _IOC_SIZE(msg->i.dcmd);
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = retval;
	msg->o.nbytes = d_size;
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

static int32_t vdsp_dev_notify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	struct vdsp_dev *vdsp_dev = (struct vdsp_dev *)ocb->reserved;
	struct poll_table_struct wait = {};

	int32_t mask = vdsp_char_poll_warpper(&vdsp_dev->filp, &wait);

	return iofunc_notify(ctp, msg, vdsp_dev->os_dev.notify, mask, NULL, NULL);
}

static int32_t vdsp_dev_init(struct vdsp_dev *vdsp_dev)
{
	char dev_name[16];
	char dev_path[64];
	thread_pool_attr_t pool_attr;
	struct os_dev *os_dev = &vdsp_dev->os_dev;

	(void)snprintf(dev_name, sizeof(dev_name), "vdsp%d", vdsp_dev->id);

	if (name_attach(NULL, dev_name, 0) == NULL) {
		(void)pr_err("[%s] device '%s' attach error\n", __func__, dev_name);
		return -EIO;
	}

	os_dev->dpp = dispatch_create();
	if (os_dev->dpp == NULL) {
		(void)pr_err("[%s] dispatch_create error", __func__);
		return -EINVAL;
	}

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &os_dev->connect_funcs,
			 _RESMGR_IO_NFUNCS, &os_dev->io_funcs);

	os_dev->connect_funcs.open = vdsp_cdev_open;
	os_dev->io_funcs.read = vdsp_cdev_read;
	os_dev->io_funcs.write = vdsp_cdev_write;
	os_dev->io_funcs.devctl = vdsp_cdev_ioctl;
	os_dev->io_funcs.notify = vdsp_dev_notify;
	os_dev->io_funcs.close_ocb = vdsp_cdev_release;

	snprintf(dev_path, sizeof(dev_path), "/dev/%s", dev_name);

	memset(&os_dev->resmgr_attr, 0, sizeof(os_dev->resmgr_attr));
	os_dev->resmgr_attr.nparts_max = 1;
	os_dev->resmgr_attr.msg_max_size = VDSP_MAX_MSG_SIZE;

	iofunc_attr_init(&os_dev->attr_base, S_IFCHR | 0666, 0, 0);

	os_dev->device_id = resmgr_attach(os_dev->dpp, &os_dev->resmgr_attr, dev_path, _FTYPE_ANY, 0,
					  &os_dev->connect_funcs, &os_dev->io_funcs, &os_dev->attr_base);
	if (os_dev->device_id < 0) {
		dispatch_destroy(os_dev->dpp);
		(void)pr_err("[%s] resmgr_attach %s error: %d\n", __func__, dev_path, os_dev->device_id);
		return -EACCES;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = os_dev->dpp;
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

	struct hobot_vdsp_dev_data *p = vdsp_dev->vdsp_pdev->dev.driver_data;
	vdsp_dev->filp.private_data = &p->miscdev;

	/* allocate a thread pool handle */
	if ((os_dev->tpp = thread_pool_create(&pool_attr, POOL_FLAG_USE_SELF)) == NULL) {
		pr_err("Unable to initialize thread pool.\n");
		dispatch_destroy(os_dev->dpp);
		return -EINVAL;
	}

	return 0;
}

static int32_t vdsp_dev_run(struct vdsp_dev *vdsp_dev)
{
	pr_info("vdsp%d thread pool start...\n", vdsp_dev->id);

	/* start the threads, will not return */
	thread_pool_start(vdsp_dev->os_dev.tpp);

	pr_info("vdsp%d thread pool return\n", vdsp_dev->id);

	return 0;
}

static void vdsp_dev_deinit(struct vdsp_dev *vdsp_dev)
{
	thread_pool_destroy(vdsp_dev->os_dev.tpp);
	dispatch_destroy(vdsp_dev->os_dev.dpp);
}

static ssize_t get_cnt_from_attribute_group(struct attribute_group *attr_grp)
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

static
int32_t sysfs_linux_adapter_show(struct sysfs *sysfs, const char *name, char* buf, uint32_t)
{
	struct device *dev = sysfs_to_device(sysfs);
	struct device_attribute *dev_attr = get_dev_attr_by_name(name);
	return dev_attr->show(dev, dev_attr, buf);
}

static
int32_t sysfs_linux_adapter_store(struct sysfs *sysfs, const char *name, char *buf, uint32_t len)
{
	struct device *dev = sysfs_to_device(sysfs);
	struct device_attribute *dev_attr = get_dev_attr_by_name(name);
	return dev_attr->store(dev, dev_attr, buf, len);
}

static struct sysfs_node* create_sysfs_node_from_attr_grp(struct attribute_group *attr_grp)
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

static void destroy_sysfs_node(const struct sysfs_node* sysfs_node)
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
	sysfs->nbytes = 4096;
	sysfs->exit = 0;
	sysfs->root = create_sysfs_node_from_attr_grp(&vdsp_ctrl_attr_group);
	sysfs->priv = dev;

	ret = os_sysfs_init(sysfs);
	if (0 != ret) {
		destroy_sysfs_node(sysfs->root);
		return -1;
	}

	return ret;
}

static int32_t vdsp_sysfs_init(struct vdsp_dev *vdsp_dev)
{
	(void)vdsp_sysfs_init_internal(vdsp_dev, &vdsp_dev->sysfs, "/sys/class/misc/vdsp%d/vdsp_ctrl");
	(void)vdsp_sysfs_init_internal(vdsp_dev, &vdsp_dev->sysfs_alias, "/sys/devices/virtual/misc/vdsp%d/vdsp_ctrl");

	return 0;
}

static int32_t vdsp_sysfs_deinit(struct vdsp_dev *vdsp_dev)
{
	struct sysfs* sysfs = &vdsp_dev->sysfs;
	struct sysfs* sysfs_alias = &vdsp_dev->sysfs_alias;

	os_sysfs_exit(sysfs);
	destroy_sysfs_node(sysfs->root);

	os_sysfs_exit(sysfs_alias);
	destroy_sysfs_node(sysfs_alias->root);

	return 0;
}

int vdsp_resmgr_main()
{
	int32_t ret = 0;

	struct vdsp_dev vdsp_dev = {
		.id = 0,
	};

	char vdsp_name[16];
	char compatible[32];

	(void)snprintf(vdsp_name, sizeof(vdsp_name), "vdsp%d", vdsp_dev.id);
	(void)snprintf(compatible, sizeof(compatible), "hobot,vdsp%d", vdsp_dev.id);

	pr_info("vdsp%d resmgr begin\n", vdsp_dev.id);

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

	vdsp_sysfs_deinit(&vdsp_dev);

	// qnx_drv_unregister_device

	pr_info("vdsp%d resmgr end\n", vdsp_dev.id);

	return ret;
}
