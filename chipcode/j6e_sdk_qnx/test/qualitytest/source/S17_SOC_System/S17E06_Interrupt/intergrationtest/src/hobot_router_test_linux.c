/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/debugfs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/fdtable.h>
#include <uapi/asm-generic/mman-common.h>
#include <linux/export.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/delay.h>
#include <linux/time.h>
#include <linux/timex.h>
#include <linux/dma-mapping.h>
#include <linux/iommu.h>
#include <linux/kthread.h>
#include <linux/jiffies.h>
#include <linux/irq.h>
#include <linux/interrupt.h>
#include "hobot-irq-router.h"
#include <linux/ktime.h>
#include <linux/timekeeping.h>

/*

		router_test: router_test {
			status = "okay";
			compatible = "hobot,hobot-router-test";
			interrupts = <  GIC_SPI CPUSYS_SW0_TRIG_INTR_0 CPUSYS_SW0_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW1_TRIG_INTR_0 CPUSYS_SW1_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW2_TRIG_INTR_0 CPUSYS_SW2_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW3_TRIG_INTR_0 CPUSYS_SW3_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW4_TRIG_INTR_0 CPUSYS_SW4_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW5_TRIG_INTR_0 CPUSYS_SW5_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW6_TRIG_INTR_0 CPUSYS_SW6_TRIG_INTR_0_TRIG_TYPE
					GIC_SPI CPUSYS_SW7_TRIG_INTR_0 CPUSYS_SW7_TRIG_INTR_0_TRIG_TYPE>;
			// router_idx, group_id, irq_idx
			send-interrupts = <11 1 0
					   11 1 1
					   11 1 2
					   11 1 3>;
			receive-interrupts = <11 0 0
					      11 0 1
					      11 0 2
					      11 0 3
					      11 0 4
					      11 0 5
					      11 0 6
					      11 0 7>;
		};
*/

/**
 * 1. In probe function, get irq info from dts, and request irq;
 * 2. Use debug fs to send all "send-interrupts" to mcu, use hobot_irq_router_trig_sw_interrupt to send it.
 *    After send one, sleep 0.5s, use "hobot_irq_router_check_sw_interrupt_status" to see if mcu will clear interrupt;
 *    if mcu clear interrupt, then send next interrupt;
 *    if mcu not clear interrupt, then print error and return;
 *    After send all interrupts, print success and return;
 * 3. When send all interrupts, mcu will send all "interrupts" to me, when receive
 *    irq, call hobot_irq_router_clear_sw_interrupt to clear interrupt;
*/
struct router_irq {
	uint32_t router_idx;
	uint32_t group_id;
	uint32_t irq_idx;
	struct router_test_device* router_dev;
	int32_t kernel_irq_idx;
};

struct router_test_device {
	struct device* dev;
	struct dentry *debugfs_dir;
	uint32_t send_irqs_num;
	uint32_t receive_irqs_num;
	struct router_irq* send_irqs;
	struct router_irq* receive_irqs;
};

u64 send_time_ns;
u64 receive_time_ns;

static irqreturn_t router_irq_handler(int irq, void *dev_id)
{
	struct router_irq* router_irq = (struct router_irq*)dev_id;
	struct router_test_device* router_dev = NULL;
	int32_t ret;

	receive_time_ns = ktime_get_real_ns();
	if (router_irq == NULL) {
		return IRQ_HANDLED;
	}

	router_dev = router_irq->router_dev;

	ret = hobot_irq_router_clear_sw_interrupt(router_irq->router_idx, router_irq->group_id, router_irq->irq_idx);
	if (ret) {
		dev_err(router_dev->dev, "clear interrupt failed\n");
		return IRQ_HANDLED;
	}
	dev_info(router_dev->dev, "elpase time: %llu ns\n", receive_time_ns - send_time_ns);

	return IRQ_HANDLED;
}

static ssize_t send_router_irq(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct router_test_device* router_dev = file->private_data;
	uint32_t i, j;
	int32_t ret;
	uint32_t wait_ms = 500;
	u64 args[16] = {0};
	char buf[128] = {0};

	if (copy_from_user((void *)buf, (const void *)user_buf, count) != 0u) {
		return -EFAULT;
	}

	i = j = 0;

	while ((i < 128) && (buf[i] != (char)0)) {
		args[j] = simple_strtol(buf + i, NULL, 16);
		j++;
		if (j >= 16) {
			break;
		}
		while ((i < 128) && (i < (int32_t)count) && (buf[i] != ' ')) {
			i++;
		}
		i++;
	}

	switch (args[0]) {
	case 0x0:
		/* do test send irq & receive irq */
		for (i = 0; i < router_dev->send_irqs_num; i++) {
			send_time_ns = ktime_get_real_ns();
			ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx, router_dev->send_irqs[i].group_id, router_dev->send_irqs[i].irq_idx);
			if (ret) {
				dev_err(router_dev->dev, "send interrupt failed\n");
				return -EINVAL;
			}

			wait_ms = 5;
			while (1) {
				wait_ms--;
				if (wait_ms == 0)
					break;
				ret = hobot_irq_router_check_sw_interrupt_status(router_dev->send_irqs[i].router_idx, router_dev->send_irqs[i].group_id, router_dev->send_irqs[i].irq_idx);
				if (ret < 0) {
					dev_err(router_dev->dev, "check interrupt status failed\n");
					return -EINVAL;
				}
				if (ret == 0)
					break;
				msleep(1);
			}
			if (wait_ms <= 0) {
				dev_err(router_dev->dev, "check interrupt status timeout\n");
				return -EINVAL;
			}
		}
		dev_info(router_dev->dev, "send all interrupts success\n");

		break;
	case 1:
		/* test parameter wrong */
		i = 0;
		ret = hobot_irq_router_trig_sw_interrupt(100, router_dev->send_irqs[i].group_id, router_dev->send_irqs[i].irq_idx);
		if (ret) {
			dev_info(router_dev->dev, "test trig sw interrupt wrong sys success\n");
		}
		ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx, 5, router_dev->send_irqs[i].irq_idx);
		if (ret) {
			dev_info(router_dev->dev, "test trig sw interrupt wrong group success\n");
		}
		ret = hobot_irq_router_trig_sw_interrupt(router_dev->send_irqs[i].router_idx, router_dev->send_irqs[i].group_id, 100);
		if (ret) {
			dev_info(router_dev->dev, "test trig sw interrupt wrong idx success\n");
		}
		break;
	case 2:
		/* disable all receive irq */
		for (i = 0; i < router_dev->receive_irqs_num; i++) {
			disable_irq(router_dev->receive_irqs[i].kernel_irq_idx);
		}
		dev_info(router_dev->dev, "disable all receive irq done\n");
		break;
	case 3:
		/* enable all receive irq */
		for (i = 0; i < router_dev->receive_irqs_num; i++) {
			enable_irq(router_dev->receive_irqs[i].kernel_irq_idx);
		}
		dev_info(router_dev->dev, "enable all receive irq done\n");
		break;

	default:
		break;

	}

	return count;

}

static int32_t get_send_irqs_info(struct device* dev, struct router_test_device* router_dev)
{
	int32_t ret;
	int32_t i;

	router_dev->send_irqs_num = of_property_count_u32_elems(dev->of_node, "send-interrupts");
	if (router_dev->send_irqs_num < 0) {
		dev_err(dev, "get send interrupts num failed\n");
		ret = router_dev->send_irqs_num;
		goto failed;
	}
	router_dev->send_irqs_num /= 3;

	router_dev->send_irqs = devm_kzalloc(dev, router_dev->send_irqs_num * sizeof(struct router_irq), GFP_KERNEL);
	if (router_dev->send_irqs == NULL) {
		dev_err(dev, "alloc send irqs failed\n");
		ret = -ENOMEM;
		goto failed;
	}

	for (i = 0; i < router_dev->send_irqs_num; i++) {
		ret = of_property_read_u32_index(dev->of_node, "send-interrupts", i * 3, &router_dev->send_irqs[i].router_idx);
		if (ret) {
			dev_err(dev, "get router idx failed\n");
			goto failed;
		}

		ret = of_property_read_u32_index(dev->of_node, "send-interrupts", i * 3 + 1, &router_dev->send_irqs[i].group_id);
		if (ret) {
			dev_err(dev, "get group id failed\n");
			goto failed;
		}

		ret = of_property_read_u32_index(dev->of_node, "send-interrupts", i * 3 + 2, &router_dev->send_irqs[i].irq_idx);
		if (ret) {
			dev_err(dev, "get irq idx failed\n");
			goto failed;
		}

		router_dev->send_irqs[i].router_dev = router_dev;
	}

failed:
	return ret;
}

static int32_t get_receive_irqs_info(struct device* dev, struct router_test_device* router_dev)
{
	int32_t ret;
	int32_t i;

	router_dev->receive_irqs_num = of_property_count_u32_elems(dev->of_node, "receive-interrupts");
	if (router_dev->receive_irqs_num < 0) {
		dev_err(dev, "get receive interrupts num failed\n");
		ret = router_dev->receive_irqs_num;
		goto failed;
	}
	router_dev->receive_irqs_num /= 3;

	router_dev->receive_irqs = devm_kzalloc(dev, router_dev->receive_irqs_num * sizeof(struct router_irq), GFP_KERNEL);
	if (router_dev->receive_irqs == NULL) {
		dev_err(dev, "alloc receive irqs failed\n");
		ret = -ENOMEM;
		goto failed;
	}

	for (i = 0; i < router_dev->receive_irqs_num; i++) {
		ret = of_property_read_u32_index(dev->of_node, "receive-interrupts", i * 3, &router_dev->receive_irqs[i].router_idx);
		if (ret) {
			dev_err(dev, "get router idx failed\n");
			goto failed;
		}

		ret = of_property_read_u32_index(dev->of_node, "receive-interrupts", i * 3 + 1, &router_dev->receive_irqs[i].group_id);
		if (ret) {
			dev_err(dev, "get group id failed\n");
			goto failed;
		}

		ret = of_property_read_u32_index(dev->of_node, "receive-interrupts", i * 3 + 2, &router_dev->receive_irqs[i].irq_idx);
		if (ret) {
			dev_err(dev, "get irq idx failed\n");
			goto failed;
		}

		router_dev->receive_irqs[i].router_dev = router_dev;
	}

failed:
	return ret;
}

static int32_t request_router_irqs(struct platform_device *pdev, struct router_test_device* router_dev)
{
	int32_t ret;
	int32_t i;
	int32_t irqnum;
	struct device* dev = &pdev->dev;
	uint32_t irqcount = 0;

	/* get irq count */
	irqcount = platform_irq_count(pdev);
	if (irqcount < 0) {
		dev_err(dev, "get irq count failed\n");
		ret = irqcount;
		goto failed;
	}

	/* check irq count */
	if (irqcount != router_dev->receive_irqs_num) {
		dev_err(dev, "irq count not match\n");
		ret = -EINVAL;
		goto failed;
	}

	/* request irq */
	for (i = 0; i < irqcount; i++) {
		irqnum = platform_get_irq(pdev, i);
		if (irqnum < 0) {
			dev_err(dev, "get irq num failed\n");
			ret = irqnum;
			goto failed;
		}

		router_dev->receive_irqs[i].kernel_irq_idx = irqnum;

		ret = devm_request_irq(dev, irqnum, router_irq_handler, IRQF_TRIGGER_HIGH, "router_irq", &router_dev->receive_irqs[i]);
		if (ret) {
			dev_err(dev, "request irq failed\n");
			goto failed;
		}
	}

failed:
	return ret;
}

static const struct file_operations router_debugfs_ops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = NULL,
	.write = send_router_irq,
	.llseek = default_llseek,
};

static int32_t create_router_test_debugfs(struct router_test_device* router_dev)
{
	struct dentry *debug_dir;
	struct dentry *debug_file;

	debug_dir = debugfs_create_dir("router_test", NULL);
	if (debug_dir == NULL) {
		dev_err(router_dev->dev, "create debug dir failed\n");
		return -EINVAL;
	}

	debug_file = debugfs_create_file("send_router_irq", 0644, debug_dir, router_dev, &router_debugfs_ops);
	if (debug_file == NULL) {
		dev_err(router_dev->dev, "create debug file failed\n");
		return -EINVAL;
	}

	router_dev->debugfs_dir = debug_dir;

	return 0;
}

static void remove_router_test_debugfs(struct router_test_device* router_dev)
{
	debugfs_remove_recursive(router_dev->debugfs_dir);
}

static int hobot_router_test_probe(struct platform_device *pdev)
{
	struct router_test_device *router_dev = NULL;
	struct device*	dev;
	int32_t ret;

	dev = &pdev->dev;

	router_dev = devm_kzalloc(dev, sizeof(struct router_test_device), GFP_KERNEL);
	if (router_dev == NULL) {
		dev_err(dev, "alloc router device failed\n");
		ret = -ENOMEM;
		goto failed;
	}

	ret = get_send_irqs_info(dev, router_dev);
	if (ret) {
		dev_err(dev, "get send irqs info failed\n");
		goto failed;
	}

	ret = get_receive_irqs_info(dev, router_dev);
	if (ret) {
		dev_err(dev, "get receive irqs info failed\n");
		goto failed;
	}

	ret = request_router_irqs(pdev, router_dev);
	if (ret) {
		dev_err(dev, "request router irqs failed\n");
		goto failed;
	}

	ret = create_router_test_debugfs(router_dev);
	if (ret) {
		dev_err(dev, "create debugfs failed\n");
		goto failed;
	}

	router_dev->dev = dev;
	platform_set_drvdata(pdev, router_dev);

failed:
	return ret;
}

static int hobot_router_test_remove(struct platform_device *pdev)
{
	struct router_test_device *router_dev = platform_get_drvdata(pdev);

	remove_router_test_debugfs(router_dev);

	return 0;
}

static struct of_device_id hobot_router_test_of_match[] = {
    { .compatible = "hobot,hobot-router-test" },
    {},
};
MODULE_DEVICE_TABLE(of, hobot_router_test_of_match);

static struct platform_driver hobot_router_test_driver = {
    .driver = {
        .name = "hobot-router-test",
        .of_match_table = hobot_router_test_of_match,
    },
    .probe = hobot_router_test_probe,
    .remove = hobot_router_test_remove,
};

module_platform_driver(hobot_router_test_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("zhipeng.shi");
MODULE_DESCRIPTION("hobot router test driver");
MODULE_VERSION("1.0");