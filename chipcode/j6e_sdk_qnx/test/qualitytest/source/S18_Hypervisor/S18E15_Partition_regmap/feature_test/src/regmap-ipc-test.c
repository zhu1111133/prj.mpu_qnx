/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *                  normal regmap driver
 *************************************************************************/
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kthread.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/spinlock.h>
#include <linux/platform_device.h>
#include <linux/ktime.h>
#include "regmap-common.h"

#define PROC_DIR "driver/regmap"

static int32_t hobot_regmap_ipc_test_probe(struct platform_device *pdev)
{
	hobot_regmap_ipc_test_dev_t *regmap_ipc_test_dev;
	struct device_node *np = pdev->dev.of_node;
	int32_t ret;
	int32_t i;

	regmap_ipc_test_dev = devm_kzalloc(&pdev->dev, sizeof(hobot_regmap_ipc_test_dev_t), GFP_KERNEL);
	if (regmap_ipc_test_dev == NULL) {
		dev_err(&pdev->dev, "kzalloc for regmap_ipc_test_dev failed\n");
		return -1;
	}

	regmap_ipc_test_dev->map_count = of_property_count_elems_of_size(np, "regmap-reg", sizeof(uint32_t));
	if (regmap_ipc_test_dev->map_count <= 0) {
		dev_err(&pdev->dev, "regmap-ipc-reg len %d error\n", regmap_ipc_test_dev->map_count);
		return -1;
	}

	regmap_ipc_test_dev->map_arry = devm_kzalloc(&pdev->dev, sizeof(struct regmap *) * regmap_ipc_test_dev->map_count, GFP_KERNEL);
	if (regmap_ipc_test_dev->map_arry == NULL) {
		dev_err(&pdev->dev, "kzalloc for map_arry failed\n");
		return -1;
	}

	for (i = 0; i < regmap_ipc_test_dev->map_count; i++) {
		regmap_ipc_test_dev->map_arry[i] = syscon_ipc_node_to_regmap(np, i);
		if (IS_ERR(regmap_ipc_test_dev->map_arry[i])) {
			dev_err(&pdev->dev, "regmap %u failed, ret is %d\n", i, (int32_t)PTR_ERR(regmap_ipc_test_dev->map_arry[i]));
			return -1;
		}

	}
	dev_warn(&pdev->dev, "regmap handle is 0x%x\n", (int32_t)PTR_ERR(regmap_ipc_test_dev->map_arry[0]));

	regmap_ipc_test_dev->info_count = of_property_count_elems_of_size(np, "test_region", sizeof(hobot_regmap_ipc_test_single_info_t));
	if (regmap_ipc_test_dev->info_count <= 0) {
		dev_err(&pdev->dev, "regmap-ipc-reg len %d error\n", regmap_ipc_test_dev->info_count);
		return -1;
	}

	regmap_ipc_test_dev->test_info_array = devm_kzalloc(&pdev->dev, sizeof(hobot_regmap_ipc_test_single_info_t) * regmap_ipc_test_dev->info_count, GFP_KERNEL);
	if (regmap_ipc_test_dev->test_info_array == NULL) {
		dev_err(&pdev->dev, "kzalloc for test_info_array failed\n");
		return -1;
	}

	for (i = 0; i < regmap_ipc_test_dev->info_count; i++) {
		ret = of_property_read_u32_index(np, "test_region", 0 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].addr);
		ret |= of_property_read_u32_index(np, "test_region", 1 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].len);
		ret |= of_property_read_u32_index(np, "test_region", 2 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].map_idx);
		ret |= of_property_read_u32_index(np, "test_region", 3 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].test_mode);
		ret |= of_property_read_u32_index(np, "test_region", 4 + i * sizeof(hobot_regmap_ipc_test_single_info_t) / 4,
						 &regmap_ipc_test_dev->test_info_array[i].mask);
		if (ret) {
			dev_err(&pdev->dev, "get test regin %u failed\n", i);
			return -1;
		}

		ret = hobot_regmap_ipc_test_info_sanity_check(regmap_ipc_test_dev, &regmap_ipc_test_dev->test_info_array[i]);
		if (ret) {
			dev_err(&pdev->dev, "test regin %u not valid\n", i);
			return -1;
		}
	}

	regmap_ipc_test_dev->pdev = pdev;

	#ifdef CONFIG_PROC_FS
	ret = gic_register_procfs(regmap_ipc_test_dev);
	if (0 != ret) {
		pr_err("GIC stl register procfs failed.\n");
		return ret;
	}
	#endif

	platform_set_drvdata(pdev, regmap_ipc_test_dev);

	dev_info(&pdev->dev, "regmap init success\n");
	return 0;
}

static int32_t hobot_regmap_ipc_test_remove(struct platform_device *pdev)
{
	struct hobot_regmap_ipc_test_dev *regmap_ipc_test_dev = platform_get_drvdata(pdev);
	char name[32];
	const char *idx;
	int32_t ret;

	ret = of_property_read_string(pdev->dev.of_node, "idx", &idx);
	if (ret) {
		dev_err(&pdev->dev, "read idx failed\n");
		return -1;
	}

	snprintf(name, sizeof(name), "test_%s", idx);
	if (root_irq_dir != NULL) {
		remove_proc_entry(name, root_irq_dir);
	}
	hobot_regmap_deinit_threads(regmap_ipc_test_dev);

	return 0;
}

static const struct of_device_id hobot_regmap_ipc_test_of_match[] = {
	{ .compatible = "regmap_guest_test" },
	{}
};
MODULE_DEVICE_TABLE(of, hobot_regmap_ipc_test_of_match);

static struct platform_driver hobot_regmap_ipc_test_driver = {
	.probe = hobot_regmap_ipc_test_probe,
	.remove = hobot_regmap_ipc_test_remove,
	.driver =
		{
			.name = KBUILD_MODNAME,
			.of_match_table = hobot_regmap_ipc_test_of_match,
		},
};

static int __init hobot_regmap_ipc_test_init(void)
{
	int32_t ret;

	if (NULL == root_irq_dir) {
		root_irq_dir = proc_mkdir(PROC_DIR, NULL);
		if (NULL == root_irq_dir) {
			return -EINVAL;
		}
	}

	ret = platform_driver_register(&hobot_regmap_ipc_test_driver);
	if (ret != 0) {
		pr_err("regmap driver register failed\n");
	}

	return ret;
}

static void __exit hobot_regmap_ipc_test_exit(void)
{
	platform_driver_unregister(&hobot_regmap_ipc_test_driver);
	if (NULL != root_irq_dir) {
		remove_proc_entry(PROC_DIR, NULL);
	}
}

module_init(hobot_regmap_ipc_test_init);
module_exit(hobot_regmap_ipc_test_exit);
MODULE_DESCRIPTION("Driver for hobot Partition Regmap Test");
MODULE_AUTHOR("Lei zhang<lei10.zhang@horizon.cc>");
MODULE_LICENSE("GPL");
