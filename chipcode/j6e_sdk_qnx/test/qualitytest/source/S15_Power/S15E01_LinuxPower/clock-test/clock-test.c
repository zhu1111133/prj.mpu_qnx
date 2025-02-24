/*************************************************************************
 *
 * Copyright(C) 2023-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/clk.h>
#include <linux/slab.h>
#include <linux/delay.h>

struct clk_test_data {
	struct device *dev;
	struct clk *clk;
	uint32_t nrate;
	void __iomem	*base;
	uint32_t ratelist[];
};

static int clk_set_rate_test(struct clk_test_data *clk)
{
	int i;
	int ret;
	int err_count = 0;
	unsigned long rate;

	dev_info(clk->dev, "%s started", __func__);
	ret = clk_prepare_enable(clk->clk);
	if (ret) {
		dev_err(clk->dev, "Could not enable clock\n");
		return ret;
	}
	for (i = 0; i < clk->nrate; i++) {
		ret = clk_set_rate(clk->clk, clk->ratelist[i]);
		if (ret) {
			dev_err(clk->dev, "setting clock to %u failed with status %d", clk->ratelist[i], ret);
			err_count++;
			continue;
		}

		if (clk->base) {
			(void) readl(clk->base);
		}
		rate = clk_get_rate(clk->clk);
		dev_info(clk->dev, "setting clock to %u success with rate = %lu", clk->ratelist[i], rate);

	}
	clk_disable_unprepare(clk->clk);
	dev_info(clk->dev, "%s end with status %d", __func__, ret);

	return err_count;
}

static int clk_gate_test(struct clk_test_data *clk)
{
	int ret;

	dev_info(clk->dev, "%s started", __func__);
	ret = clk_prepare_enable(clk->clk);
	if (ret) {
		dev_err(clk->dev, "Could not enable clock\n");
		return ret;
	}
	if (clk->base) {
		(void) readl(clk->base);
	}

	usleep_range(10, 15);
	clk_disable_unprepare(clk->clk);
	dev_info(clk->dev, "%s end with status %d", __func__, ret);

	return 0;
}

struct {
	int (*test_func)(struct clk_test_data *clk);
	const char *name;
} test_vector[] = {
	{ clk_set_rate_test, "set_rate_test" },
	{ clk_gate_test, "clk_gate_test" },
};

static ssize_t available_test_store(struct device *dev,
				    struct device_attribute *attr,
				    const char *buf, size_t count)
{
	struct clk_test_data *clk = dev_get_drvdata(dev);
	int i = 0;
	int ret;

	dev_info(clk->dev, "TEST: clk %p\n", clk);
	for (i = 0; i < ARRAY_SIZE(test_vector); i++) {
		if (strncasecmp(buf, test_vector[i].name, count - 1))
			continue;

		dev_info(clk->dev, "TEST: %s\n", test_vector[i].name);
		ret = test_vector[i].test_func(clk);
		dev_info(clk->dev, "TEST: %s %s with status %d\n",
			test_vector[i].name, ret ? "failed": "success", ret);
		if (ret) {
			return ret;
		} else {
			return count;
		}
	}

	return -EINVAL;
}

static ssize_t available_test_show(struct device *dev,
					      struct device_attribute *attr,
					      char *buf)
{
	ssize_t count = 0;
	int i = 0;

	for (i = 0; i < ARRAY_SIZE(test_vector); i++) {
		count += scnprintf(&buf[count], (PAGE_SIZE - count - 2), "%s\n",
				test_vector[i].name);
		if (count >= PAGE_SIZE)
			break;
	}

	/* Truncate the trailing space */
	if (count)
		count--;

	return count;
}
static DEVICE_ATTR_RW(available_test);

static struct attribute *clk_test_attrs[] = {
	&dev_attr_available_test.attr,
	NULL,
};
ATTRIBUTE_GROUPS(clk_test);

static int clk_test_probe(struct platform_device *pdev)
{
	struct clk_test_data *clk;
	struct device_node *dev_np = NULL;
	int len;

        dev_np = pdev->dev.of_node;
	len = of_property_count_u32_elems(dev_np, "ratelist");
	if (len <= 0) {
		/* do not support ratelist */
		len = 0;
	}

	clk = devm_kzalloc(&pdev->dev, sizeof(*clk) + (sizeof(u32) * len),
			GFP_KERNEL);
	if (!clk)
		return -ENOMEM;

	clk->dev = &pdev->dev;
	clk->clk = devm_clk_get(&pdev->dev, "testclk");
	if (IS_ERR_OR_NULL(clk->clk)) {
		dev_err(&pdev->dev, "Failed to get clk clock\n");
		return PTR_ERR(clk->clk);
	}
	clk->nrate = len;
	of_property_read_u32_array(dev_np, "ratelist",
				clk->ratelist, len);
	platform_set_drvdata(pdev, clk);

	clk->base = devm_platform_ioremap_resource_byname(pdev, "testreg");
	if (IS_ERR(clk->base)) {
		clk->base = NULL;
	}

	dev_info(&pdev->dev, "device registered.\n");

	return devm_device_add_groups(clk->dev, clk_test_groups);
}

static int clk_test_remove(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "device removed.\n");
	return 0;
}

static const struct of_device_id clk_of_match[] = {
	{ .compatible = "hobot,clk-test" },
	{ },
};
MODULE_DEVICE_TABLE(of, clk_of_match);

static struct platform_driver clk_test_driver = {
	.probe = clk_test_probe,
	.remove = clk_test_remove,
	.driver = {
		.name = "hobot-clk-test",
		.of_match_table = clk_of_match,
	},
};

static int __init clk_test_driver_init(void)
{
	return platform_driver_register(&clk_test_driver);
}

static void __exit clk_test_driver_exit(void)
{
	platform_driver_unregister(&clk_test_driver);
}

module_init(clk_test_driver_init);
module_exit(clk_test_driver_exit);

MODULE_DESCRIPTION("clk-test");
MODULE_AUTHOR("Zhaohui.Shi <zhaohui.shi@horizon.cc");
MODULE_LICENSE("GPL");
