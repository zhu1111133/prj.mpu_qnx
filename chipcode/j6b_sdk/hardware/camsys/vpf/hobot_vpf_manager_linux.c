/**
 * @file: hobot_vpf_manager_linux.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>
#include <linux/poll.h>
#include <linux/platform_device.h>

#include "hobot_vpf_manager.h"
#include "hobot_vpf_ops.h"
#include "vio_debug_dev.h"

#define VPS_NAME  "vps"

/**
 * Purpose: multi-process flag for vio service; User set this sys paramater
 * to use vio service or not;
 * Value: 1~
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static int vio_mp_en = 0;
module_param(vio_mp_en, int, 0644);/*PRQA S 0605,0636,4501*/

static int g_debug_en = 1;
module_param(g_debug_en, int, 0644);/*PRQA S 0605,0636,4501*/

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int g_metadate_en = 0;
module_param(g_metadate_en, int, 0644);/*PRQA S 0605,0636,4501*/
/**
 * Purpose: point to hobot_vpf_dev struct, for extern interface
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static struct hobot_vpf_dev *g_vpf_dev;

s32 vpf_get_debug_en(void)
{
	return g_debug_en;
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief save vpf device piont;
 * @param[in] *vpf_dev: piont to struct hobot_vpf_dev;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_set_drvdata(struct hobot_vpf_dev *vpf_dev)
{
	g_vpf_dev = vpf_dev;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief get vpf device piont;
 * @param[in] None
 * @retval NULL or piont to struct hobot_vpf_dev instance;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
struct hobot_vpf_dev *vpf_get_drvdata(void)
{
	return g_vpf_dev;
}
EXPORT_SYMBOL(vpf_get_drvdata);

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief VPF ioctl function of device node;
 * @param[in] *devfile: point to struct file instance;
 * @param[in] cmd: Interactive command that device driver performs the corresponding operation according to the cmd.
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static long hobot_vpf_manager_ioctl(struct file *devfile, unsigned int cmd, unsigned long arg)
{
	s32 ret;
	struct vio_video_ctx *vctx;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	vctx = (struct vio_video_ctx *)devfile->private_data;
	if (vctx == NULL) {
		vio_err("%s: vctx = NULL\n", __func__);
		return -EFAULT;
	}

	if (_IOC_TYPE(cmd) != (u32)VIO_IOC_MAGIC)
		return -ENOTTY;

	ret = vpf_manager_ioctl(vctx, cmd, arg);

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief VPF open function, create vctx instane and call open function of ip driver;
 * @param[in] *inode: point to struct inode instance;
 * @param[in] *devfile: point to struct file instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_vpf_manager_open(struct inode *devinode, struct file *devfile)
{
	s32 ret = 0;
	u32 minor;
	struct vio_video_ctx *vctx;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	minor = MINOR(devinode->i_rdev);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_03
	vctx = (struct vio_video_ctx *)osal_kzalloc(sizeof(struct vio_video_ctx), OSAL_KMALLOC_ATOMIC);
	if (vctx == NULL) {
		vio_err("%s: kzalloc is fail", __func__);
		return -ENOMEM;
	}

	vpf_dev = vpf_get_drvdata();
	vctx->file = devfile;
	devfile->private_data = (void *)vctx;
	vdevice = vpf_dev->vdevice[minor];
	ret = vpf_device_open(vctx, vdevice);
	if (ret < 0) {
		osal_kfree(vctx);
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E05C01I}
 * @ASIL{B}
 * @brief Poll notify function of device node;
 * Multi threads could get the same poll event, but we don't care;
 * we suggest only one thread get frame for one context;
 * @param[in] *file: point to struct file instance;
 * @param[in] *wait: point to struct poll_table_struct instance;
 * @retval "= 0": sleep in wait table
 * @retval "> 0": event occur
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
static u32 hobot_vpf_manager_poll(struct file *devfile, struct poll_table_struct *wait)
{
	u32 ret = 0;
	u64 flags = 0;
	struct vio_video_ctx *vctx;
	struct vio_framemgr *framemgr;
	osal_list_head_t *done_list;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	vctx = (struct vio_video_ctx *)devfile->private_data;
	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_warn("%s: invalid POLL is requested(%llX), please ignore", __func__, vctx->state);
		return POLLHUP;
	}

	poll_wait(devfile, &vctx->done_wq, wait);
	vio_dbg("[S%d][%s] %s: event = %d\n", vctx->flow_id, vctx->name, __func__, vctx->event);

	framemgr = vctx->framemgr;
	done_list = &framemgr->queued_list[FS_COMPLETE];
	vio_e_barrier_irqs(framemgr, flags);
	if (vctx->event == VIO_FRAME_PREINT)
		ret = POLLIN;

	if (osal_list_empty(done_list) == 0 || vctx->event == VIO_FRAME_DONE)
		ret = POLLIN;

	vio_x_barrier_irqr(framemgr, flags);

	if (vctx->event == VIO_FRAME_NDONE) {
		vctx->event = VIO_FRAME_NONE;
		ret = POLLERR;
	}
	if (vctx->event == VIO_FRAME_HUP) {
		vctx->event = VIO_FRAME_NONE;
		ret = POLLHUP;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief VPF close function, destroy vctx instane and call close function of ip driver; 
 * @param[in] *devinode: point to struct inode instance;
 * @param[in] *devfile: point to struct file instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_vpf_manager_close(struct inode *devinode, struct file *devfile)
{
	s32 ret = 0;
	struct vio_video_ctx *vctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_01
	vctx = (struct vio_video_ctx *)devfile->private_data;
	vpf_device_close(vctx);
	osal_kfree(vctx);
	devfile->private_data = NULL;

	return ret;
}

/**
 * Purpose: vflow file operation functions
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct file_operations hobot_vpf_manager_fops = {
	.owner = THIS_MODULE,
	.open = hobot_vpf_manager_open,
	.poll = hobot_vpf_manager_poll,
	.release = hobot_vpf_manager_close,
	.unlocked_ioctl = hobot_vpf_manager_ioctl,
	.compat_ioctl = hobot_vpf_manager_ioctl,
};

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc free minor number of device node;
 * @param[in] *vpf_dev: point to struct hobot_vpf_dev instance
 * @retval ">= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u32 vpf_alloc_minor_number(struct hobot_vpf_dev *vpf_dev)
{
	u32 i, j;
	u32 minor_num = MAXIMUM_DEVICE;

	osal_mutex_lock(&vpf_dev->mlock);
	for (i = 0; i < MINOR_NUM; i++) {
		for (j = 0; j < MINOR_BITS; j++) {
			if ((vpf_dev->minor[i] & ((u32)1u << j)) == 0u) {
				minor_num = i * MINOR_BITS + j;
				vpf_dev->minor[i] |= ((u32)1u << j);
				vio_info("%s: minor[%d] bit%d is used", __func__, i, j);
				break;
			}
		}
		if (minor_num != MAXIMUM_DEVICE)
			break;
	}
	osal_mutex_unlock(&vpf_dev->mlock);

	return minor_num;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free minor number of device node;
 * @param[in] *vpf_dev: point to struct hobot_vpf_dev instance
 * @param[in] minor_num: minor number of device node;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_free_minor_number(struct hobot_vpf_dev *vpf_dev, u32 minor_num)
{
	osal_mutex_lock(&vpf_dev->mlock);
	if (minor_num < MAXIMUM_DEVICE) {
		vpf_dev->minor[minor_num / 32u] &= ~((u32)1u << minor_num % MINOR_BITS);
		vio_info("%s: minor[%d] bit%d is free", __func__,
			minor_num / MINOR_BITS, minor_num % MINOR_BITS);
	}
	osal_mutex_unlock(&vpf_dev->mlock);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Parse reset information from dts;
 * @param[in] *vresource: point to struct vio_hw_resource instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_reset_control_get(struct vio_hw_resource *vresource)
{
	s32 ret = 0;
	s32 count, i;
	const char *strings[MAX_RESET_NUM];
	struct device_node *dp = NULL;
	struct device *dev;
	struct vio_reset *vreset;

	dev = vresource->dev;
	dp = dev->of_node;
	count = of_property_count_strings(dp, "reset-names");
	if (count < 0) {
		dev_warn(dev, "%s: reset not support\n", __func__);
		return 0;
	}

	if (count >= MAX_RESET_NUM) {
		dev_err(dev, "%s: reset-names count %d beyond [1,8]\n",
			__func__, count);
		return -EINVAL;;
	}

	ret = of_property_read_string_array(dp, "reset-names",
			strings, (size_t)count);
	if (ret < 0) {
		dev_err(dev, "%s: of_property_read_string_array failed, ret = %d\n",
			__func__, ret);
		return ret;
	}

	for (i = 0; i < count; i++) {
		vreset = &vresource->vreset[i];

		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS],  ## violation reason SYSSW_V_11.2_02
		vreset->rstc = devm_reset_control_get(vresource->dev, strings[i]);
		if (IS_ERR_OR_NULL(vreset->rstc)) {
			dev_err(dev, "%s: could not lookup rstc : %s, ret = %ld\n",
				__func__, strings[i], PTR_ERR(vreset->rstc));
			return -EINVAL;
		}
		vreset->name = strings[i];
	}
	vresource->nresets = count;

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Request hw resource, ex: clock, power domain and reset;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_request_hw_resource(struct vpf_device *vdevice)
{
	s32 ret = 0;
	u32 module_id;
	u32 hw_id;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_hw_resource *vresource;
	struct device *dev;
	struct vio_node *vnode;

	vnode = &vdevice->vnode[0];
	module_id = vnode->id;
	hw_id = vnode->hw_id;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	dev = vdevice->iommu_dev;
	vpf_dev = vpf_get_drvdata();

	vresource = vpf_dev->vresource[module_id][hw_id];
	if (vresource == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_03
		vresource = osal_kzalloc(sizeof(struct vio_hw_resource), GFP_ATOMIC);

		pm_runtime_use_autosuspend(dev);
		pm_runtime_set_autosuspend_delay(dev, 500);
		ret = pm_runtime_set_active(dev);
		if (ret < 0) {
			dev_warn(dev, "no power domain to set runtime active, ret = %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		pm_runtime_enable(dev);

		ret = devm_clk_bulk_get_all(dev, &vresource->clocks);
		if (ret < 0) {
			dev_err(dev, "%s: failed to parse clocks, ret = %d\n", __func__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err_exit1;
		}
		vresource->nclocks = ret;

		vresource->dev = dev;
		ret = vpf_reset_control_get(vresource);
		if (ret < 0) {
			dev_err(dev, "%s: failed to parse reset, ret = %d\n", __func__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
			goto err_exit1;
		}

		vpf_dev->vresource[module_id][hw_id] = vresource;
		dev_info(dev, "%s done\n", __func__);
	}
	vdevice->vresource = vresource;

	return 0;
err_exit1:
	pm_runtime_set_suspended(dev);
	pm_runtime_disable(dev);
err_exit:
	osal_kfree(vresource);
	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free hw resource, ex: clock, power domain and reset;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_free_hw_resource(struct vpf_device *vdevice)
{
	u32 module_id;
	u32 hw_id;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_hw_resource *vresource;
	struct device *dev;
	struct vio_node *vnode;

	vnode = &vdevice->vnode[0];
	module_id = vnode->id;
	hw_id = vnode->hw_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	dev = vdevice->iommu_dev;
	vpf_dev = vpf_get_drvdata();

	vresource = vpf_dev->vresource[module_id][hw_id];
	if (vresource != NULL) {
		osal_kfree(vresource);

		pm_runtime_set_suspended(dev);
		pm_runtime_disable(dev);
	}
	vpf_dev->vresource[module_id][hw_id] = NULL;
	vdevice->vresource = NULL;

	dev_info(dev, "%s done\n", __func__);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Null function, only for cdev_del;
 * @param[in] *vdevice: point to struct device instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_device_release(struct device *dev)
{
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Create cdev device;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @param[in] devno: char device number;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 create_cdev(struct vpf_device *vdevice, const dev_t devno)
{
	s32 ret = 0;

	vdevice->osdev.vpf_cdev = cdev_alloc();
	if (vdevice->osdev.vpf_cdev == NULL) {
		return -ENOMEM;
	}

	cdev_init(vdevice->osdev.vpf_cdev, &hobot_vpf_manager_fops);
	vdevice->osdev.vpf_cdev->owner = THIS_MODULE;
	if (vdevice->osdev.owner != NULL)
		vdevice->osdev.vpf_cdev->owner = vdevice->osdev.owner;

	ret = cdev_add(vdevice->osdev.vpf_cdev, devno, 1);
	if (ret != 0) {
		vio_err("%s: add vpf_device cdev error, ret(%d)", __func__, ret);
		osal_kfree(vdevice->osdev.vpf_cdev);
		vdevice->osdev.vpf_cdev = NULL;
	}
	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Create vpf sys node;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @param[in] vpf_dev: point to struct hobot_vpf_dev instance;
 * @param[in] devno: char device number;
 * @param[in] node_name: node name;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 register_vpf_device(struct vpf_device *vdevice, struct hobot_vpf_dev *vpf_dev,
	const dev_t devno, const char* node_name)
{
	int ret = 0;
	// create sys node;
	vdevice->osdev.dev.class = vpf_dev->osdev.vpfclass;
	vdevice->osdev.dev.devt = devno;
	vdevice->osdev.dev.parent = vpf_dev->osdev.dev;
	dev_set_name(&vdevice->osdev.dev, node_name);
	ret = device_register(&vdevice->osdev.dev);
	if (ret < 0) {
		vio_err("%s: device_register failed, ret(%d)\n", __func__, ret);
		return ret;
	}
	vdevice->osdev.dev.release = vpf_device_release;
	(void)memcpy(vdevice->name, node_name, NODE_NAME_SIZE);
	vpf_dev->vdevice[vdevice->osdev.minor] = vdevice;
	dev_set_drvdata(&vdevice->osdev.dev, vdevice->ip_dev);
	osal_atomic_set(&vdevice->rsccount, 0);
	osal_mutex_init(&vdevice->mlock);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Common function to register device node of vpf device;
 * @param[in] *node_name: device node name;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],  ## violation reason SYSSW_V_8.5_00
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],  ## violation reason SYSSW_V_8.6_00
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
s32 vio_register_device_node(const char *node_name, struct vpf_device *vdevice)
{
	s32 ret;
	dev_t devno;
	struct hobot_vpf_dev *vpf_dev;

	if (vdevice == NULL || node_name == NULL) {
		vio_err("%s: vpf device is NULL or node_name is NULL\n", __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	ret = vpf_device_probe(vdevice);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;

	vpf_dev = vpf_get_drvdata();
	vdevice->osdev.minor = vpf_alloc_minor_number(vpf_dev);
	if (vdevice->osdev.minor == MAXIMUM_DEVICE) {
		vio_err("%s: can not alloc minor id", __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	devno = MKDEV(MAJOR(vpf_dev->osdev.devno), vdevice->osdev.minor);

	ret = create_cdev(vdevice, devno);
	if (ret < 0 ) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err_cleanup;
	}

	ret = register_vpf_device(vdevice, vpf_dev, devno, node_name);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err_cleanup;
	}
	vpf_request_hw_resource(vdevice);

	return 0;
err_cleanup:
	if (vdevice->osdev.vpf_cdev != NULL) {
		cdev_del(vdevice->osdev.vpf_cdev);
		osal_kfree(vdevice->osdev.vpf_cdev);
		vdevice->osdev.vpf_cdev = NULL;
	}

	vpf_free_minor_number(vpf_dev, vdevice->osdev.minor);
	vpf_dev->vdevice[vdevice->osdev.minor] = NULL;
err:
	return ret;
}
EXPORT_SYMBOL(vio_register_device_node);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Common function to unregister device node of vpf device;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @designd
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],  ## violation reason SYSSW_V_8.5_00
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],  ## violation reason SYSSW_V_8.6_00
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
s32 vio_unregister_device_node(struct vpf_device *vdevice)
{
	struct hobot_vpf_dev *vpf_dev;
	dev_t devno;

	if (vdevice == NULL) {
		vio_err("%s: vdevice is NULL\n", __func__);
		return -EFAULT;
	}

	vpf_dev = vpf_get_drvdata();
	devno = MKDEV(MAJOR(vpf_dev->osdev.devno), (u32)vdevice->osdev.minor);

	if (vdevice->osdev.vpf_cdev != NULL) {
		cdev_del(vdevice->osdev.vpf_cdev);
		osal_kfree(vdevice->osdev.vpf_cdev);
		vdevice->osdev.vpf_cdev = NULL;
	}

	vpf_free_minor_number(vpf_dev, vdevice->osdev.minor);
	vpf_dev->vdevice[vdevice->osdev.minor] = NULL;
	device_unregister(&vdevice->osdev.dev);
	dev_set_drvdata(&vdevice->osdev.dev, NULL);
	vpf_free_hw_resource(vdevice);

	return 0;
}
EXPORT_SYMBOL(vio_unregister_device_node);

/**
 * Purpose: vflow callback functions
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct vio_common_ops vflow_vops = {
	.open = vpf_subdev_open,
	.close = vpf_subdev_close,
	.video_get_version = vpf_subdev_get_version,
};

static void empty_get_frame_id(struct vio_node *vnode, struct frame_id_desc *frameid)
{
	vio_info("%s: empty function", __func__);
}

static s32 empty_camsys_reset(u32 vpf_module, u32 rst_flag)
{
	vio_info("%s: empty function", __func__);
	return 0;
}

static s32 empty_camsys_clk_enable(const char *name)
{
	vio_info("%s: empty function", __func__);
	return 0;
}

static s32 empty_camsys_clk_disable(const char *name)
{
	vio_info("%s: empty function", __func__);
	return 0;
}

static u64 empty_camsys_clk_get_rate(const char *name)
{
	vio_info("%s: empty function", __func__);
	return 0;
}

static s32 empty_camsys_clk_set_rate(const char *name, u64 frequency)
{
	vio_info("%s: empty function", __func__);
	return 0;
}

/**
 * Purpose: cim interface
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct cim_interface_ops g_cim_cops = {
	.get_frame_id = empty_get_frame_id,
};

/**
 * Purpose: camsys interface
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct camsys_interface_ops g_camsys_cops = {
	.ip_reset_func = empty_camsys_reset,
	.cam_clk_enable = empty_camsys_clk_enable,
	.cam_clk_disable = empty_camsys_clk_disable,
	.cam_clk_get_rate = empty_camsys_clk_get_rate,
	.cam_clk_set_rate = empty_camsys_clk_set_rate,
	.cam_get_hw_id = NULL,
	.cam_get_alias_id = NULL,
};

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initialize vpf device;
 * @param[in] *vdevice: point to struct vpf_device instance;
 * @param[in] vpf_dev: point to struct hobot_vpf_dev instance;
 * @param[in] name: node name;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void init_vpf_device(struct vpf_device *vdevice, struct hobot_vpf_dev *vpf_dev, const char* name)
{
	vdevice->osdev.minor = 0;
	vdevice->ip_dev = vpf_dev;
	vdevice->vps_ops = &vflow_vops;
	vpf_dev->vdevice[0] = vdevice;
	memcpy(vdevice->name, name, sizeof(vdevice->name));
	dev_set_drvdata(vpf_dev->osdev.dev, vdevice);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Register device node;
 * @param[in] *vpf_dev: point to struct hobot_vpf_dev instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_vpf_device_node_init(struct hobot_vpf_dev *vpf_dev)
{
	s32 ret;
	char name[32];
	struct device *dev;
	struct vpf_device *vdevice;

	(void)snprintf(name, sizeof(name), "flow");
	ret = alloc_chrdev_region(&vpf_dev->osdev.devno, 0, MAXIMUM_DEVICE, name);
	if (ret < 0) {
		vio_err("%s: alloc chrdev flow failed, ret(%d)\n", __func__, ret);
		return ret;
	}

	cdev_init(&vpf_dev->osdev.vpf_cdev, &hobot_vpf_manager_fops);
	vpf_dev->osdev.vpf_cdev.owner = THIS_MODULE;
	ret = cdev_add(&vpf_dev->osdev.vpf_cdev, vpf_dev->osdev.devno, MAXIMUM_DEVICE);
	if (ret != 0) {
		vio_err("%s: add vpf cdev failed, ret(%d)\n", __func__, ret);
		unregister_chrdev_region(vpf_dev->osdev.devno, MAXIMUM_DEVICE);
		return ret;
	}

	vpf_dev->osdev.vpfclass = class_create(THIS_MODULE, VPS_NAME);
	dev = device_create(vpf_dev->osdev.vpfclass, NULL, MKDEV(MAJOR(vpf_dev->osdev.devno), 0u), NULL, name);
	if (IS_ERR((void *)dev)) {
		class_destroy(vpf_dev->osdev.vpfclass);
		unregister_chrdev_region(vpf_dev->osdev.devno, MAXIMUM_DEVICE);
		return -EINVAL;
	}
	vpf_dev->osdev.dev = dev;
	vpf_dev->minor[0] = 1;
	vdevice = &vpf_dev->vflow_dev;
	init_vpf_device(vdevice, vpf_dev, name);

	ret = vio_debug_create(dev);
	if (ret < 0)
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);

	return ret;
}

/**
* @NO{S09E05C01}
* @ASIL{B}
* @brief GDC platform driver probe interface
* @param[in] None
* @retval "= 0": success
* @retval "< 0": failure
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04  used by other module
s32 hobot_vpf_manager_probe(void)
{
	s32 ret = 0;
	struct hobot_vpf_dev *vpf_dev;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_03
	vpf_dev = (struct hobot_vpf_dev *)osal_kzalloc(sizeof(struct hobot_vpf_dev), OSAL_KMALLOC_ATOMIC);
	if (vpf_dev == NULL) {
		vio_err("%s: vpf_dev is NULL\n", __func__);
		return -ENOMEM;
	}
	ret = vio_ion_create();
	if (ret < 0) {
		osal_kfree(vpf_dev);
		return ret;
	}

	ret = vpf_create_debug_file(vpf_dev);
	if (ret < 0) {
		osal_kfree(vpf_dev);
		vio_ion_destroy();
		return ret;
	}

	ret = hobot_vpf_device_node_init(vpf_dev);
	if (ret < 0) {
		vpf_destroy_debug_file(vpf_dev);
		osal_kfree(vpf_dev);
		vio_ion_destroy();
		return ret;
	}

	osal_mutex_init(&vpf_dev->mlock);
	osal_mutex_init(&vpf_dev->vcore.mlock);
	osal_atomic_set(&vpf_dev->vcore.rsccount, 0);
	osal_atomic_set(&vpf_dev->open_cnt, 0);
	vpf_set_drvdata(vpf_dev);
	vio_get_callback_ops(&g_cim_cops, VIN_MODULE, COPS_0);
	vio_get_callback_ops(&g_camsys_cops, CAMSYS_MODULE, COPS_1);
	vpf_dev->flowid_mask = VIO_STREAM_MASK;

	return ret;
}

/**
* @NO{S09E05C01}
* @ASIL{B}
* @brief GDC platform driver remove interface
* @param[in] None
* @retval None
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_04  used by other module
void hobot_vpf_manager_remove(void)
{
	u32 i;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	vpf_destroy_debug_file(vpf_dev);
	vio_debug_destroy(vpf_dev->osdev.dev);
	device_destroy(vpf_dev->osdev.vpfclass, vpf_dev->osdev.devno);
	class_destroy(vpf_dev->osdev.vpfclass);
	cdev_del(&vpf_dev->osdev.vpf_cdev);
	unregister_chrdev_region(vpf_dev->osdev.devno, MAXIMUM_DEVICE);

	for (i = 0; i < VIO_MAX_STREAM; i++)
		vio_chain_deinit(&vpf_dev->vcore.vchain[i]);
	osal_kfree(vpf_dev);
	vpf_set_drvdata(NULL);
	vio_ion_destroy();
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief VPF manager device intialization function;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int __init hobot_vpf_manager_init(void)
{
	s32 ret = 0;

	ret = hobot_vpf_manager_probe();

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief VPF manager device deintialization function;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_vpf_manager_exit(void)
{
	hobot_vpf_manager_remove();
}

#ifndef CONFIG_PCIE_HOBOT_EP_DEV_AI
module_init(hobot_vpf_manager_init);
module_exit(hobot_vpf_manager_exit);

MODULE_AUTHOR("Sun Kaikai<kaikai.sun@horizon.ai>");
MODULE_DESCRIPTION("hobot VPF Manager driver");
MODULE_LICENSE("GPL");
#endif
