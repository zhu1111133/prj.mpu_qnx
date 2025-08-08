/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_apbtimer_qnx.c
 *	> Author: bian.wu
 *	> Mail: bian.wu@horizon.cc
 *	> Created Time: 2024-10-04
 *	> Func: HOBOT apbtimer driver
 **************************************************************************/
/**
 * @file hb_apbtimer_qnx.c
 *
 * @NO{S17E04C02}
 * @ASIL{B}
 */

#include "hb_apbtimer.h"

/* device g_major number */
static int32_t g_major;
static struct class *g_apbtimer_class;
module_param(g_major, int, 0644);
MODULE_PARM_DESC(g_major, "hobot-apbtimer g_major num");

/************************************ Power Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief power function:suspend
 * @param[in] dev: potiner to struct device
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_suspend(struct device *dev)
{
	int32_t ret;
	counter_t* counter = (counter_t* )dev_get_drvdata(dev);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* disable irq, counter and clock */
	disable_irq(counter->irq);

	ret = enable_counter(counter->counter_index, 0, DISABLE);
	if (ret != 0) {
		DEBUG("Enable counter failed!\n");
		return -1;
	}

	if (counter->clk_counter != NULL)
		clk_disable_unprepare(counter->clk_counter);

	DEBUG("Enter apbtimer suspend\n");
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief power function:resume
 * @param[in] dev: potiner to struct device
 * @param[out] None
 * @retval 0:success 1:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_apbtimer_resume(struct device *dev)
{
	counter_t* counter = (counter_t*)dev_get_drvdata(dev);

	if (IS_ERR_OR_NULL((void*)counter)) {
		DEBUG("Invalid counter");
		return -EINVAL;
	}

	/* enable irq and clock, but don't restore the counter */
	if (counter->clk_counter != NULL)
		clk_prepare_enable(counter->clk_counter);
	enable_irq(counter->irq);

	DEBUG("Enter apbtimer resume\n");
	return 0;
}

static SIMPLE_DEV_PM_OPS(hb_apbtimer_pm_ops, hb_apbtimer_suspend, hb_apbtimer_resume);

/************************************ Sysfs Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer resource store function
 * @param[in] dev: pointer to device
 * @param[in] attr: pointer to device_attribute
 * @param[in] buf: pointer to buf
 * @param[in] size: buf size
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hb_timer_resource_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t size)
{
	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief timer resource show function
 * @param[in] dev: pointer to device
 * @param[in] attr: pointer to device_attribute
 * @param[in] buf: pointer to buf
 * @param[in] size: buf size
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hb_timer_resource_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int ret = 0;
	uint32_t counter_index;
	counter_t* counter;

	ret = sprintf(buf, "********************************\n");
	ret +=  sprintf(buf + ret, "*****counter_index*****use******\n");

	/* we will only show the device in device tree */
	for (counter_index = 0; counter_index < g_counter_num; counter_index++) {
		counter = get_counter(counter_index);
		if (IS_ERR_OR_NULL((void*)counter)) {
			DEBUG("Invalid counter");
			return -EINVAL;
		}
		ret += sprintf(buf + ret, "*          %u            ", counter_index);
		if ((counter->status & INITIALIZED) == UNINITIALIZED)
			ret += sprintf(buf + ret, "yes    *\n");
		else
			ret += sprintf(buf + ret, "no     *\n");
	}

	ret += sprintf(buf + ret, "********************************\n");
	return ret;
}

static DEVICE_ATTR(resource_show, 0664, hb_timer_resource_show, hb_timer_resource_store);

extern const struct file_operations fops;
/************************************ Driver Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief alloc char device
 * @param[in] counter: potiner to struct counter
 * @param[in] name: device name
 * @param[out] None
 * @retval 0:success, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_apbtimer_alloc_chardev(counter_t* counter, const char *name)
{
	int32_t ret;
	dev_t devno;
	static int32_t i = 1;
	if (g_major != 0) {
		/* when we have g_major num, just alloc a dev num */
		devno = (dev_t)MKDEV(g_major, i++);
		ret = register_chrdev_region(devno, 1, name);
	} else {
		/* first time, we dont have g_major, so we need alloc a g_major num */
		ret = alloc_chrdev_region(&devno, 0, 1, name);
		g_major = MAJOR(devno);
	}
	if (ret < 0) {
		DEBUG("Failed Register char device %s", name);
		return -1;
	}

	/* char device */
	cdev_init(&(counter->cdev), &fops);
	counter->cdev.owner = THIS_MODULE;

	ret = cdev_add(&counter->cdev, devno, 1);
	if (ret < 0) {
		DEBUG("Failed cdev add");
		goto failed_cdev;
	}

	/* create sysfs */
	counter->device = device_create(g_apbtimer_class, NULL, devno, (void*)counter, name);
	if (IS_ERR_OR_NULL((void*)counter->device)) {
		DEBUG("Failed device create");
		goto failed_device;
	}

	counter->devno = devno;
	return 0;

failed_device:
	cdev_del(&counter->cdev);
failed_cdev:
	unregister_chrdev_region(devno, 1);
	return -1;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief free char device
 * @param[in] counter: potiner to struct counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void hb_apbtimer_free_chardev(counter_t* counter)
{
	/* free the resources we register last time */
	dev_t devno = counter->devno;
	device_destroy(g_apbtimer_class, devno);
	cdev_del(&counter->cdev);
	unregister_chrdev_region(devno, 1);
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief interrupt tasklet
 * @param[in] data: pointer to counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void hb_counter_tasklet(ulong data)
{
	int32_t ret;
	unsigned long flags;

	counter_t* counter = (counter_t*)data;

	DEBUG("Counter%d occured\n", counter->counter_index);

	/* wake up irq queue */
	spin_lock_irqsave(&(counter->irq_queue.lock), flags);
	counter->irq_flag = 1;
	wake_up_locked(&counter->irq_queue);
	spin_unlock_irqrestore(&(counter->irq_queue.lock), flags);
}

static const struct of_device_id hb_apbtimer_of_match[] = {
	{
		.compatible = "hobot,hb-timer",
	},
	{/* sentinel */}
};

MODULE_DEVICE_TABLE(of, hb_apbtimer_of_match);

extern int32_t hb_apbtimer_probe(struct platform_device *pdev);
extern int32_t hb_apbtimer_remove(struct platform_device *pdev);
static struct platform_driver hb_apbtimer_driver = {
	.driver = {
		.name = "hb-timer",
		.of_match_table = hb_apbtimer_of_match,
#ifdef CONFIG_PM_SLEEP
		.pm = &hb_apbtimer_pm_ops,
#endif
	},
	.probe = hb_apbtimer_probe,
	.remove = hb_apbtimer_remove,
};

/************************************ Module Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief init function when module init
 * @param[in] None
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hb_apbtimer_init(void)
{
	int32_t ret;
	struct device_node *node;

	for_each_node_with_property(node, "compatible") {
		if (of_node_name_eq(node, "counter"))
			g_counter_num++;
	}

	g_apbtimer_class = class_create(THIS_MODULE, "apbtimer");
	if (IS_ERR_OR_NULL((void*)g_apbtimer_class)) {
		DEBUG("Failed class create");
		goto failed_class;
	}

	/* Register the platform driver */
	ret = platform_driver_register(&hb_apbtimer_driver);
	if (ret != 0) {
		DEBUG("Apbtimer driver init failed");
		return ret;
	}

	DEBUG("Apbtimer driver init successfully, g_counter_num:%d", g_counter_num);
	return 0;

failed_class:
	class_destroy(g_apbtimer_class);
	return -1;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief exit function when module exit
 * @param[in] None
 * @param[out] None
 * @retval 0:succeses, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hb_apbtimer_exit(void)
{
	/* unregister the platform driver */
	g_counter_num = 0;
	platform_driver_unregister(&hb_apbtimer_driver);
	class_destroy(g_apbtimer_class);
	DEBUG("Apbtimer driver exit successfully");
}

module_init(hb_apbtimer_init);
module_exit(hb_apbtimer_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("ping.li@horizon.cc");
MODULE_DESCRIPTION("Driver for the HobotRobotics Apb-timer Driver");
MODULE_VERSION("V0.1");