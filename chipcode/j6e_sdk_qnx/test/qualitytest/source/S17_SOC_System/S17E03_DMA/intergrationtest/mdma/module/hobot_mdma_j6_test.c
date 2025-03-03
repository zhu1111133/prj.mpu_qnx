/* Copyright (c) 2020, Horizon Robotics, Inc. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/slab.h>
#include <linux/dma-mapping.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/completion.h>
#include <linux/dmaengine.h>
#include <sound/soc.h>
#include <linux/dma-mapping.h>
#include <linux/platform_device.h>
#include <linux/miscdevice.h>

#define HOBOT_DMA_TEST_DEV_NAME "hobot_dma_test"

#define DMAC_MAX_NUMBER		(8)

struct hobot_dma_test_dev {
    struct device *dev;
	uint32_t dmac_num;
	uint32_t channels[DMAC_MAX_NUMBER];
	struct device_node *of_node[DMAC_MAX_NUMBER];
};

static struct hobot_dma_test_dev g_dma_test;

/**********************************************************************
 * User-space testing of the DMA driver.
 * Intended to be loaded as a module.  We have a bunch of static
 * buffers that the user-side can refer to.  The main DMA is simply
 * used memory-to-memory.  Device DMA is best tested with the specific
 * device driver in question.
 */

#define USE_DMA_COHERENT_MALLOC 1

/* The testing driver can manage a series of buffers.  These are
 * allocated and freed using these calls. */
struct j6_dma_alloc_req {
	int size;		/* Size of this request, in bytes. */
	int bufnum;		/* OUT: Number of buffer allocated. */
};

/* Read/write data into kernel buffer. */
struct j6_dma_bufxfer {
	void *data;
	int size;
	int bufnum;
};

/* Use the data mover to copy from one buffer to another. */
struct j6_dma_scopy {
	int32_t srcbuf;
	int32_t destbuf;
	int32_t size;
	int32_t dev_id;
	int32_t chan_id;
	uint64_t timecost;
};

struct dma_test_priv {
	int32_t srcbuf;
	int32_t destbuf;
	int32_t size;
	int32_t dev_id;
	int32_t chan_id;
	/* Indicates completion with pending request. */
	struct completion done;
	uint64_t timecost;
};

struct dma_test_buffer {
	void *addr;
	dma_addr_t phy;
	int32_t size;
};

#define MAX_TEST_BUFFERS 40
#define MAX_TEST_BUFFER_SIZE 0x4000000 // 64M
/* Anything that allocates or deallocates buffers must lock with this
 * mutex. */
static DEFINE_SEMAPHORE(buffer_lock);

/* Each buffer has a semaphore associated with it that will be held
 * for the duration of any operations on that buffer.  It also must be
 * available to free the given buffer. */
static struct semaphore buffer_sems[MAX_TEST_BUFFERS];
static struct dma_test_buffer g_buffers[MAX_TEST_BUFFERS];

#define buffer_up(num)  up(&buffer_sems[num])
#define buffer_down(num)  down(&buffer_sems[num])


#define J6_DMA_IOC_MAGIC     0x83

#define J6_DMA_IOALLOC _IOWR(J6_DMA_IOC_MAGIC, 2, struct j6_dma_alloc_req)
#define J6_DMA_IOFREE _IOW(J6_DMA_IOC_MAGIC, 3, int)
#define J6_DMA_IOWBUF _IOW(J6_DMA_IOC_MAGIC, 4, struct j6_dma_bufxfer)
#define J6_DMA_IORBUF _IOW(J6_DMA_IOC_MAGIC, 5, struct j6_dma_bufxfer)
#define J6_DMA_IOSCOPY _IOWR(J6_DMA_IOC_MAGIC, 6, struct j6_dma_scopy)


static void free_buffers(void)
{
	int i;

	for (i = 0; i < MAX_TEST_BUFFERS; i++) {
		if (g_buffers[i].size > 0) {
			if (USE_DMA_COHERENT_MALLOC == 1)
				dma_free_coherent(g_dma_test.dev, g_buffers[i].size,
				g_buffers[i].addr, g_buffers[i].phy);
			else
				kfree(g_buffers[i].addr);
			g_buffers[i].size = 0;
			g_buffers[i].addr = NULL;
			g_buffers[i].phy = 0;
		}
	}
}

/* Copy between two buffers, using the DMA. */

/* Allocate a buffer of a requested size. */
static int buffer_req(struct j6_dma_alloc_req *req)
{
	int i;

	if (req->size <= 0 || req->size > MAX_TEST_BUFFER_SIZE)
		return -EINVAL;

	down(&buffer_lock);

	/* Find a free buffer. */
	for (i = 0; i < MAX_TEST_BUFFERS; i++)
		if (g_buffers[i].size == 0)
			break;

	if (i >= MAX_TEST_BUFFERS)
		goto error;

	if (USE_DMA_COHERENT_MALLOC == 1)
		g_buffers[i].addr = dma_alloc_coherent(g_dma_test.dev, req->size,
					&g_buffers[i].phy, GFP_KERNEL | __GFP_ZERO | __GFP_DMA);
	else {
		g_buffers[i].addr = kmalloc(req->size, GFP_KERNEL | __GFP_DMA);
		g_buffers[i].phy = 0;
	}


	if (g_buffers[i].addr == 0)
		goto error;

	g_buffers[i].size = req->size;

	req->bufnum = i;

	pr_debug("alloc buf[%d] phy[0x%llx] size [%d]\n", i, (uint64_t)g_buffers[i].phy, g_buffers[i].size);

	up(&buffer_lock);
	return 0;

error:
	up(&buffer_lock);
	return -ENOSPC;
}

static bool dma_test_filter(struct dma_chan *chan, void *param)
{
	struct dma_test_priv *priv = (struct dma_test_priv *)param;

	if (priv == NULL)
		return (bool)(false);

	if (priv->dev_id >= g_dma_test.dmac_num)
		return (bool)(false);

	if (priv->chan_id >= g_dma_test.channels[priv->dev_id])
		return (bool)(false);

	// of_find_device_by_node
	if (g_dma_test.of_node[priv->dev_id] != chan->device->dev->of_node ||
		priv->chan_id != chan->chan_id) {
		pr_debug("%s compare failed, dma[%d/%d] node is [0x%llx/0x%llx], chan->chan_id = %d\n", __FUNCTION__, priv->dev_id, priv->chan_id,
				 (uint64_t)g_dma_test.of_node[priv->dev_id],(uint64_t) chan->device->dev->of_node, chan->chan_id);
		return (bool)(false);
	}

	pr_debug("%s find dma [%d/%d] node is [0x%llx/0x%llx], chan->chan_id = %d\n", __FUNCTION__, priv->dev_id, priv->chan_id,
				 (uint64_t)g_dma_test.of_node[priv->dev_id], (uint64_t)chan->device->dev->of_node, chan->chan_id);

	return (bool)(true);
}

static void dma_copy_callback(void *arg)
{
	struct dma_test_priv *priv = (struct dma_test_priv *)arg;
	complete(&priv->done);
	pr_debug("tran complete\n");
}

static struct dma_chan *hb_dma_test_request_chan(struct dma_test_priv *priv)
{
	dma_cap_mask_t mask;
	dma_cap_zero(mask);
	dma_cap_set(DMA_MEMCPY, mask);
	return dma_request_channel(mask, dma_test_filter, priv);

}

static int dma_scopy(struct dma_test_priv *priv)
{
	int ret = 0;
	struct dma_chan *chan = NULL;
	struct dma_async_tx_descriptor *tx = NULL;
	dma_cookie_t		cookie;
	enum dma_status		status;
	size_t len = 0;
	dma_addr_t dest;
	dma_addr_t src;
	struct timespec64 start, end;
	enum dma_ctrl_flags dma_prep_flags = DMA_PREP_INTERRUPT | DMA_CTRL_ACK;

	buffer_down(priv->srcbuf);
	if (priv->srcbuf != priv->destbuf)
		buffer_down(priv->destbuf);

	chan = hb_dma_test_request_chan(priv);
	if (!chan) {
		ret = 1;
		goto err_requst_fail;
	}

	len = priv->size;

	if (g_buffers[priv->destbuf].phy == 0) {
		dest = dma_map_single(chan->device->dev, g_buffers[priv->destbuf].addr,
					len, DMA_FROM_DEVICE);
		if (dma_mapping_error(chan->device->dev, dest)) {
			pr_err("BUG: dma_mapping_error dest = 0x%llx\n", dest);
			goto err_release_chan;
		}
	} else {
		dest = g_buffers[priv->destbuf].phy;
	}
	
	if (g_buffers[priv->srcbuf].phy == 0) {
		src = dma_map_single(chan->device->dev, g_buffers[priv->srcbuf].addr,
					len, DMA_TO_DEVICE);
		if (dma_mapping_error(chan->device->dev, src)) {
			pr_err("BUG: dma_mapping_error src = 0x%llx\n", src);
			dma_unmap_single(chan->device->dev, dest, len, DMA_FROM_DEVICE);
			goto err_release_chan;
		}
	} else {
		src = g_buffers[priv->srcbuf].phy;
	}

	tx = dmaengine_prep_dma_memcpy(chan, dest, src, len, dma_prep_flags);
	if (tx == NULL) {
		pr_err("dmaengine_prep_dma_memcpy failed\n");
		goto err_unmap_data;
	}

	reinit_completion(&priv->done);
	tx->callback = dma_copy_callback;
	tx->callback_param = priv;
	cookie = tx->tx_submit(tx);

	if (dma_submit_error(cookie)) {
		ret = -1;
		pr_err("submit error\n");
		goto err_unmap_data;
	}

	init_completion(&priv->done);
	ktime_get_real_ts64(&start);
	priv->timecost = 0;
	dma_async_issue_pending(chan);

	if (!wait_for_completion_timeout(&priv->done,
			msecs_to_jiffies(3000))) {
		ret = -1;
		pr_err("dma copy timeout error\n");
		goto err_unmap_data;
	}
	ktime_get_real_ts64(&end);

	status = dma_async_is_tx_complete(chan, cookie, NULL, NULL);
	if (status != DMA_COMPLETE) {
		ret = -1;
		pr_err("dma completion error status:%d\n", status);
		goto err_unmap_data;
	}

	priv->timecost = (end.tv_sec - start.tv_sec) * 1000000000 + end.tv_nsec - start.tv_nsec;
	pr_debug("time cost %llu\n", priv->timecost);

err_unmap_data:
	dma_unmap_single(chan->device->dev, dest, len, DMA_FROM_DEVICE);
	dma_unmap_single(chan->device->dev, src, len, DMA_TO_DEVICE);
err_release_chan:
	dma_release_channel(chan);
err_requst_fail:
	buffer_up(priv->srcbuf);
	if (priv->srcbuf != priv->destbuf)
		buffer_up(priv->destbuf);

	return ret;
}

static int32_t dma_test_ioctl_alloc(unsigned long arg)
{
	int32_t ret;
	struct j6_dma_alloc_req alloc_req;
	if (!access_ok((void __user *)arg, sizeof(alloc_req)))
			return -EFAULT;
	if (__copy_from_user(&alloc_req, (void __user *)arg,
					sizeof(alloc_req)))
		return -EFAULT;
	ret = buffer_req(&alloc_req);
	if (ret < 0)
		return ret;
	if (__copy_to_user((void __user *)arg, &alloc_req,
				sizeof(alloc_req)))
		return -EFAULT;
	return 0;
}

static int32_t dma_test_ioctl_free(unsigned long arg)
{
	int tmp;
	tmp = (int32_t)arg;
	if (tmp < 0 || tmp >= MAX_TEST_BUFFERS) {
		return -EINVAL;
	}
	buffer_down(tmp);
	if (g_buffers[tmp].size > 0) {
		if (USE_DMA_COHERENT_MALLOC == 1)
			dma_free_coherent(g_dma_test.dev, g_buffers[tmp].size,
			g_buffers[tmp].addr, g_buffers[tmp].phy);
		else
			kfree(g_buffers[tmp].addr);
		g_buffers[tmp].size = 0;
		g_buffers[tmp].addr = NULL;
		g_buffers[tmp].phy = 0;
	}
	buffer_up(tmp);
	return 0;
}

static int32_t dma_test_ioctl_write(unsigned long arg)
{
	struct j6_dma_bufxfer xfer;
	int32_t ret = 0;
	if (copy_from_user(&xfer, (void __user *)arg, sizeof(xfer)))
		return -EFAULT;
	if (xfer.bufnum < 0 || xfer.bufnum >= MAX_TEST_BUFFERS)
		return -EINVAL;
	buffer_down(xfer.bufnum);
	if (g_buffers[xfer.bufnum].size == 0 ||
		xfer.size <= 0 || xfer.size > g_buffers[xfer.bufnum].size) {
		buffer_up(xfer.bufnum);
		return -EINVAL;
	}
	if (copy_from_user(g_buffers[xfer.bufnum].addr,
				(void __user *)xfer.data, xfer.size))
		ret = -EFAULT;
	buffer_up(xfer.bufnum);
	return ret;
}

static int32_t dma_test_ioctl_read(unsigned long arg)
{
	struct j6_dma_bufxfer xfer;
	int32_t ret = 0;
	if (copy_from_user(&xfer, (void __user *)arg, sizeof(xfer)))
		return -EFAULT;
	if (xfer.bufnum < 0 || xfer.bufnum >= MAX_TEST_BUFFERS)
		return -EINVAL;
	buffer_down(xfer.bufnum);
	if (g_buffers[xfer.bufnum].size == 0 ||
		xfer.size <= 0 || xfer.size > g_buffers[xfer.bufnum].size) {
		buffer_up(xfer.bufnum);
		return -EINVAL;
	}
	if (copy_to_user((void __user *)xfer.data, g_buffers[xfer.bufnum].addr,
				xfer.size))
		ret = -EFAULT;
	buffer_up(xfer.bufnum);
	return ret;
}

static int32_t dma_test_ioctl_scopy(unsigned long arg)
{
	struct j6_dma_scopy scopy;
	struct dma_test_priv priv;
	int32_t ret = 0;
	if (copy_from_user(&scopy, (void __user *)arg, sizeof(scopy)))
		return -EFAULT;
	if (scopy.srcbuf < 0 || scopy.srcbuf >= MAX_TEST_BUFFERS ||
		g_buffers[scopy.srcbuf].size == 0 ||
		scopy.destbuf < 0 || scopy.destbuf >= MAX_TEST_BUFFERS ||
		g_buffers[scopy.destbuf].size == 0 ||
		scopy.size > g_buffers[scopy.destbuf].size ||
		scopy.size > g_buffers[scopy.srcbuf].size)
		return -EINVAL;

	priv.srcbuf = scopy.srcbuf;
	priv.destbuf = scopy.destbuf;
	priv.size = scopy.size;
	priv.dev_id = scopy.dev_id;
	priv.chan_id = scopy.chan_id;
	ret = dma_scopy(&priv);
	if (ret < 0)
		return ret;
	scopy.timecost = priv.timecost;
	if (copy_to_user((void __user *)arg, &scopy, sizeof(scopy)))
		return -EFAULT;
	return 0;
}

static long dma_test_ioctl(struct file *file, unsigned cmd, unsigned long arg)
{
	int ret = 0;

	/* Verify user arguments. */
	if (_IOC_TYPE(cmd) != J6_DMA_IOC_MAGIC)
		return -ENOTTY;

	switch (cmd) {
	case J6_DMA_IOALLOC:
		ret = dma_test_ioctl_alloc(arg);
		break;
	case J6_DMA_IOFREE:
		ret = dma_test_ioctl_free(arg);
		break;
	case J6_DMA_IOWBUF:
		ret = dma_test_ioctl_write(arg);
		break;
	case J6_DMA_IORBUF:
		ret = dma_test_ioctl_read(arg);
		break;
	case J6_DMA_IOSCOPY:
		ret = dma_test_ioctl_scopy(arg);
		break;
	default:
		pr_err("%s unknown ioctl %d\n", __FUNCTION__, cmd);
		return -ENOTTY;
	}
	return ret;
}

/**********************************************************************
 * Register ourselves as a misc device to be able to test the DMA code
 * from userspace. */

static const struct file_operations hobot_dma_test_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = dma_test_ioctl,
};

static void prepare_test_buffer(uint32_t bufnum,uint32_t size)
{
	int32_t i = 0;
	uint16_t *val = NULL;
	uint32_t t = 0x13a235c4;
	memset(g_buffers[bufnum].addr, 0x55, size);
	for (i = 0; i < size / 2; i++) {
		val = g_buffers[bufnum].addr + i * 2;
		t = (t * 1481765933 + 1) % 0xFFFFFFFF;
		*val = (uint32_t)(t >> 16);
	}
}

static ssize_t store_test_cmd(struct device *dev,/*PRQA S ALL*/
	struct device_attribute *attr, const char *buf, size_t count)/*PRQA S ALL*/
{
	int32_t ret = 0, i = 0, j = 0, k = 0;
	uint32_t size = 16*1024;
	struct j6_dma_alloc_req tx_buf, rx_buf;
	struct dma_test_priv priv;
	char *val = NULL;
	char *ref = NULL;
	uint64_t speed = 0;

	ret = kstrtouint(buf, 10, &size);
	if (ret) {
		pr_info("%s Invalid Injection. %d\n", __FUNCTION__, ret);
		return -1;
	}
	if (size > 0) {
		tx_buf.size = size;
		tx_buf.bufnum = 0;
		ret = buffer_req(&tx_buf);
		if (ret) {
			pr_err("%s buffer_req tx failed\n", __FUNCTION__);
			return -1;
		}
		rx_buf.size = size;
		rx_buf.bufnum = 0;
		ret = buffer_req(&rx_buf);
		if (ret) {
			pr_err("%s buffer_req rx failed\n", __FUNCTION__);
			return -1;
		}
		if (rx_buf.bufnum == tx_buf.bufnum) {
			pr_err("%s x_buf.bufnum == tx_buf.bufnum == %d\n", __FUNCTION__, rx_buf.bufnum);
			return -1;
		}

		prepare_test_buffer(tx_buf.bufnum, size);
		for (i = 0; i < g_dma_test.dmac_num; i++) {
			for (j = 0; j < g_dma_test.channels[i]; j++) {
				memset(g_buffers[rx_buf.bufnum].addr, 0, size);
				priv.dev_id = i;
				priv.chan_id = j;
				priv.srcbuf = tx_buf.bufnum;
				priv.destbuf = rx_buf.bufnum;
				priv.size = size;
				ret = dma_scopy(&priv);
				if (ret) {
					pr_err("%s dma_scopy failed\n", __FUNCTION__);
					break;
				}
				speed = ((uint64_t)size * 1000000 ) / priv.timecost; // KB/sec
				pr_info("==============================================\n");
				pr_info("Mdma[%d/%d] test: time cost %llu, data size = %u\n", priv.dev_id, priv.chan_id, priv.timecost, size);
				pr_info("Mdma[%d/%d] test: speed =  %llu.%llu MB/s\n", priv.dev_id, priv.chan_id, speed / 1000, speed - (speed / 1000) * 1000);
				pr_info("==============================================\n");
				ret = 0;
				for (k = 0; k < size; k++) {
					val = g_buffers[tx_buf.bufnum].addr + k;
					ref = g_buffers[rx_buf.bufnum].addr + k;
					if ((*val) != (*ref)) {
						pr_err("%s data[%d] tx[%u] != rx[%u]\n", __FUNCTION__, k, (*val), (*ref));
						ret = -1;
						break;
					}
				}
				if (ret == 0)
					pr_info("%s mdma verify succeed\n", __FUNCTION__);
			}
		}
	} else if (size == 0) {
		pr_info("%s Not right command of %d\n", __FUNCTION__, size);
	} else {
		pr_info("%s Not right command of %d\n", __FUNCTION__, size);
	}
	return count;
}

static ssize_t show_test_cmd(struct device *dev,/*PRQA S ALL*/
	struct device_attribute *attr, char *buf)/*PRQA S ALL*/
{
	return 0;
}
static DEVICE_ATTR(test_cmd, 0644, show_test_cmd, store_test_cmd); /*PRQA S ALL*/

static inline int32_t parse_dmac_info(struct platform_device *pdev)
{
	int32_t ret = 0;
	uint32_t i = 0;
	ret = device_property_read_u32(&pdev->dev, "dma-num", &g_dma_test.dmac_num);
	if (ret != 0) {
		dev_err(&pdev->dev, "BUG: Failed to parse dma-num in DTB");
		return ret;
	}
	pr_info("g_dma_test.dmac_num = %d\n", g_dma_test.dmac_num);

	if (g_dma_test.dmac_num > DMAC_MAX_NUMBER) {
		dev_err(&pdev->dev, "BUG: dma-num %d is too big", g_dma_test.dmac_num);
		return -1;
	}

	ret = device_property_read_u32_array(&pdev->dev, "dma-channels", g_dma_test.channels, g_dma_test.dmac_num);
	if (ret != 0) {
		dev_err(&pdev->dev, "BUG: Failed to parse dma-channels in DTB, %d", ret);
		return ret;
	}
	pr_info("g_dma_test.channels = %d/%d\n", g_dma_test.channels[0], g_dma_test.channels[1]);

	for (i = 0; i < g_dma_test.dmac_num; i++) {
		g_dma_test.of_node[i] = of_parse_phandle(pdev->dev.of_node, "dma-node", i);
		if (g_dma_test.of_node[i] == NULL) {
			dev_err(&pdev->dev, "BUG: Get dma-node failed");
			return -1;
		}
	}
	pr_debug("g_dma_test.of_node[] = 0x%llx/0x%llx\n", (uint64_t)g_dma_test.of_node[0], (uint64_t)g_dma_test.of_node[1]);

	return 0;
}

static struct miscdevice dma_test_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = HOBOT_DMA_TEST_DEV_NAME,
	.fops = &hobot_dma_test_fops,
};

static int32_t mdma_probe(struct platform_device *pdev)
{
	int ret, i;

	ret = parse_dmac_info(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "BUG: %s Can not parse dmac info form dts\n", __FUNCTION__);
		return ret;
	}

	for (i = 0; i < MAX_TEST_BUFFERS; i++)
		sema_init(&buffer_sems[i], 1);
	
	ret = misc_register(&dma_test_dev);
	if (ret < 0) {
		dev_err(&pdev->dev, "BUG: %s Can not creat test device\n", __FUNCTION__);
		return ret;
	}
	g_dma_test.dev = dma_test_dev.this_device;

	ret = device_create_file(g_dma_test.dev, &dev_attr_test_cmd);
	if (ret != 0) {
		dev_err(&pdev->dev, "BUG: %s Can not creat test kobject\n", __FUNCTION__);
		goto err_release_dev;
	}

	dma_coerce_mask_and_coherent(g_dma_test.dev, DMA_BIT_MASK(36));
	dev_info(&pdev->dev, "dma_test_init\n");
	return 0;

err_release_dev:
	misc_deregister(&dma_test_dev);
	return ret;
}

static int32_t mdma_remove(struct platform_device *pdev)
{
	free_buffers();
	device_remove_file(g_dma_test.dev, &dev_attr_test_cmd);
	misc_deregister(&dma_test_dev);
	return 0;
}

static const struct of_device_id hobot_mdma_of_id_table[] = {
	{ .compatible = "hobot,hb-mdma-test"},
	{}
};
MODULE_DEVICE_TABLE(of, hobot_mdma_of_id_table);

static struct platform_driver mdma_driver = {
	.probe		= mdma_probe,
	.remove		= mdma_remove,
	.driver = {
		.name	= KBUILD_MODNAME,
		.of_match_table = of_match_ptr(hobot_mdma_of_id_table),
	},
};

static int32_t __init mdma_axi_damc_test_init(void)
{
	return platform_driver_register(&mdma_driver);
}
rootfs_initcall(mdma_axi_damc_test_init);

static void __exit mdma_axi_damc_test_exit(void)
{
	platform_driver_unregister(&mdma_driver);
}
module_exit(mdma_axi_damc_test_exit);


MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hobot Memory DMA Controller test driver");
MODULE_AUTHOR("Zhen Zhang <zhen01.zhang@hobot.cc>");
