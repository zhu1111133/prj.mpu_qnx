/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: j6x_clk_pm_test.c
 * @NO{S15E01C01}
 * @ASIL{B}
 */
#include <linux/init.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <linux/pm_runtime.h>
#include <linux/reset.h>

typedef struct _clk_pm_test {
	struct clk *testclk;
	struct device *dev;
	struct reset_control *rstc;
	struct mutex pm_lock;
	int32_t pm_enabled; /* power on/off */
} clk_pm_test;

typedef struct _clk_pm_test_cmd_info {
	uint32_t cmd_id;
	char *cmd_name;
} clk_pm_test_cmd_info;

#define CLK_GET (0U)
#define CLK_GET_BYNAME (1U)
#define CLK_EN (2U)
#define CLK_DIS (3U)
#define CLK_IS_EN (4U)
#define CLK_GET_RATE (5U)
#define CLK_ROUND_RATE (6U)
#define CLK_SET_RATE (7U)
#define PM_ENABLE (8U)
#define PM_DISABLE (9U)
#define RESET (10U)
#define ASSERT (11U)
#define DEASSERT (12U)

/* coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02 */
static clk_pm_test_cmd_info volt_cmd_info[] = {
	{ CLK_GET, "CLK_GET" },
	{ CLK_GET_BYNAME, "CLK_GET_BYNAME" },
	{ CLK_EN, "CLK_EN" },
	{ CLK_DIS, "CLK_DIS" },
	{ CLK_IS_EN, "CLK_IS_EN" },
	{ CLK_GET_RATE, "CLK_GET_RATE" },
	{ CLK_ROUND_RATE, "CLK_ROUND_RATE" },
	{ CLK_SET_RATE, "CLK_SET_RATE" },
	{ PM_ENABLE, "PM_ENABLE" },
	{ PM_DISABLE, "PM_DISABLE" },
	{ RESET, "RESET" },
	{ ASSERT, "ASSERT" },
	{ DEASSERT, "DEASSERT" },
};

#define J6X_CLK_PM_TEST_NAME "j6x_clk_pm_test"

static clk_pm_test *g_clk_pm_test;

static int32_t clk_pm_test_open(struct inode *inodeptr, struct file *fileptr)
{
	fileptr->private_data = g_clk_pm_test;

	return 0;
}

static int32_t clk_round_rate_test(struct clk *clkptr)
{
	unsigned long rate;
	unsigned long target_rate;

	rate = clk_get_rate(clkptr);
	if (rate > 0U) {
		pr_info("%s: get current rate %lu\n", __func__, rate);
	} else {
		pr_info("%s: current rate invalid\n", __func__);
		return -EIO;
	}
	target_rate = rate / 2U;
	rate = (unsigned long)clk_round_rate(clkptr, target_rate);
	if (rate > 0U) {
		pr_info("%s: get round rate %lu\n", __func__, rate);
	} else {
		pr_info("%s: round rate invalid\n", __func__);
		return -ENXIO;
	}

	pr_info("%s: clk test done, pls check\n", __func__);
	return clk_set_rate(clkptr, rate);
}

static int32_t clk_set_rate_test(struct clk *clkptr)
{
	unsigned long rate, target_rate;
	int32_t ret;

	target_rate = 100000000U;
	ret = clk_set_rate(clkptr, target_rate);
	if (ret < 0) {
		pr_err("failed to set clk rate\n");
		return ret;
	}
	rate = clk_get_rate(clkptr);
	pr_info("%s: requset rate %ld, get rate %ld\n", __func__, target_rate,
		rate);

	pr_info("%s: clk set rate test done, pls check\n", __func__);
	return ret;
}

static void clk_pm_test_put(clk_pm_test *cp_ptr)
{
	/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
	if (cp_ptr->testclk != NULL && !IS_ERR((void *)cp_ptr->testclk)) {
		devm_clk_put(cp_ptr->dev, cp_ptr->testclk);
	}
}

static int32_t clk_pm_test_get(clk_pm_test *cp_ptr)
{
	int32_t ret = 0;

	/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
	if (cp_ptr->testclk == NULL || IS_ERR((void *)cp_ptr->testclk)) {
		cp_ptr->testclk = devm_clk_get(cp_ptr->dev, "testclk");
		/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
		if (IS_ERR((void *)cp_ptr->testclk)) {
			/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
			pr_err("%s: failed to get test clk:%ld\n", __func__,
			       PTR_ERR((void *)cp_ptr->testclk));
			/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
			ret = (int32_t)PTR_ERR((void *)cp_ptr->testclk);
		}
	}

	return ret;
}

static int32_t clk_pm_test_clk(clk_pm_test *cp_ptr, uint32_t cmd)
{
	int32_t ret = 0;

	switch (cmd) {
		case CLK_GET:
		clk_pm_test_put(cp_ptr);
		ret = clk_pm_test_get(cp_ptr);
		break;
	case CLK_GET_BYNAME:
		clk_pm_test_put(cp_ptr);
		cp_ptr->testclk = of_clk_get_by_name(cp_ptr->dev->of_node, "testclk");
		/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
		if (IS_ERR((void *)cp_ptr->testclk)) {
			/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
			pr_err("%s: failed to get test clk:%ld\n", __func__,
			       PTR_ERR((void *)cp_ptr->testclk));
			/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
			ret = (int32_t)PTR_ERR((void *)cp_ptr->testclk);
		}
		break;
	case CLK_EN:
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0)
			break;
		ret = clk_prepare_enable(cp_ptr->testclk);
		if (ret != 0) {
			pr_err("clk_prepare_enable failed\n");
		}
		break;
	case CLK_DIS:
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0) {
			break;
		}
		clk_disable_unprepare(cp_ptr->testclk);
		break;
	case CLK_IS_EN: {
		bool is;
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0){
			break;
		}
		is = __clk_is_enabled(cp_ptr->testclk);
		pr_info("clk is %s\n", is ? "enable" : "disable");
		break;
	}
	case CLK_GET_RATE: {
		unsigned long rate;
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0)
			break;
		rate = clk_get_rate(cp_ptr->testclk);
		pr_info("get rate:0x%lx\n", rate);
		break;
	}
	case CLK_ROUND_RATE:
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0)
			break;
		ret = clk_round_rate_test(cp_ptr->testclk);
		break;
	case CLK_SET_RATE:
		ret = clk_pm_test_get(cp_ptr);
		if (ret != 0)
			break;
		ret = clk_set_rate_test(cp_ptr->testclk);
		break;
	default:
		pr_info("%s: command not supported\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static int32_t clk_pm_test_pm(clk_pm_test *cp_ptr, uint32_t cmd)
{
	int32_t ret = 0;

	switch (cmd) {
	case PM_ENABLE:
		pm_runtime_get_sync(cp_ptr->dev);
		cp_ptr->pm_enabled = 1;
		break;
	case PM_DISABLE:
		pm_runtime_put_sync(cp_ptr->dev);
		cp_ptr->pm_enabled = 0;
		break;
	default:
		pr_info("%s: command not supported\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static int32_t clk_pm_test_reset(clk_pm_test *cp_ptr, uint32_t cmd)
{
	int32_t ret = 0;

	switch (cmd) {
	case RESET:
		ret = reset_control_reset(cp_ptr->rstc);
		break;
	case ASSERT:
		ret = reset_control_assert(cp_ptr->rstc);
		break;
	case DEASSERT:
		ret = reset_control_deassert(cp_ptr->rstc);
		break;
	default:
		pr_info("%s: command not supported\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static ssize_t clk_pm_test_write(struct file *fileptr, const char *data,
				 size_t len, loff_t *ppos)
{
	clk_pm_test *cp_ptr;
	char userbuf[512];
	int32_t err;
	uint32_t cmd;
	ssize_t ret;

	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	cp_ptr = fileptr->private_data;

	memset(userbuf, 0x00, sizeof(userbuf));
	err = (int32_t)copy_from_user(userbuf, data, len);
	if (err != 0)
		return -EFAULT;
	err = kstrtou32(userbuf, 10, &cmd);
	if (err != 0)
		return -EINVAL;
	pr_info("%s: valid cmd %d\n", __func__, cmd);

	mutex_lock(&cp_ptr->pm_lock);
	if (cp_ptr->pm_enabled == 0) {
		if (PM_ENABLE != cmd && PM_DISABLE != cmd) {
			err = -EBADFD;
			goto exit_write;
		}
	}

	if (cmd <= CLK_SET_RATE) {
		err = clk_pm_test_clk(cp_ptr, cmd);
	} else if (cmd <= PM_DISABLE) {
		err = clk_pm_test_pm(cp_ptr, cmd);
	} else {
		err = clk_pm_test_reset(cp_ptr, cmd);
	}

exit_write:
	mutex_unlock(&cp_ptr->pm_lock);
	pr_info("test for cmd:%d %s:%d\n", cmd, (err != 0) ? "failed" : "success",
		err);
	if (err != 0)
		ret = (ssize_t)err;
	else
		ret = (ssize_t)len;

	return ret;
}

static ssize_t clk_pm_test_read(struct file *fileptr, char __user *user_buf,
				size_t count, loff_t *ppos)
{
	ssize_t len;
	int32_t ret;
	char *buf;
	uint32_t i;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	buf = kmalloc(PAGE_SIZE, GFP_KERNEL);
	if (buf == NULL) {
		pr_err("kmalloc failed\n");
		return -ENOMEM;
	}

	ret = scnprintf(buf, PAGE_SIZE, "J6X clk test case:\n");
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret, "%8s%30s\n", "cmd_id",
			 "cmd_name");

	for (i = 0; i < ARRAY_SIZE(volt_cmd_info); i++) {
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret, "%6s%2d%30s\n", "",
				 volt_cmd_info[i].cmd_id,
				 volt_cmd_info[i].cmd_name);
	}
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret,
			 "usage: echo [cmd_id] > /dev/%s\n",
			 J6X_CLK_PM_TEST_NAME);
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	ret += scnprintf(buf + ret, PAGE_SIZE - (uint32_t)ret,
			 "ex: echo 1 > /dev/%s "
			 "# test CLK_GET_BYNAME\n",
			 J6X_CLK_PM_TEST_NAME);

	len = simple_read_from_buffer(user_buf, count, ppos, buf, (size_t)ret);

	kfree(buf);

	return len;
}

static const struct file_operations clk_pm_test_fops = {
	.owner = THIS_MODULE,
	.open = clk_pm_test_open,
	.write = clk_pm_test_write,
	.read = clk_pm_test_read,
};

static struct miscdevice clk_pm_test_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = J6X_CLK_PM_TEST_NAME,
	.fops = &clk_pm_test_fops,
};

static int32_t clk_pm_test_probe(struct platform_device *pdev)
{
	int32_t ret;
	clk_pm_test *cp_ptr;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	cp_ptr = devm_kzalloc(&pdev->dev, sizeof(clk_pm_test), GFP_KERNEL);
	if (cp_ptr == NULL) {
		pr_err("%s: failed to alloc clk structure\n", __func__);
		return -ENOMEM;
	}
	dev_set_drvdata(&pdev->dev, cp_ptr);

	cp_ptr->dev = &pdev->dev;
	pm_runtime_set_active(&pdev->dev);
	cp_ptr->rstc = devm_reset_control_get(&pdev->dev, NULL);
	/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
	if (IS_ERR((void *)cp_ptr->rstc)) {
		/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
		pr_err("Failed to get reset control %ld\n", PTR_ERR((void *)cp_ptr->rstc));
		/* coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01 */
		ret = (int32_t)PTR_ERR((void *)cp_ptr->rstc);

		return ret;
	}

	mutex_init(&cp_ptr->pm_lock);
	cp_ptr->pm_enabled = 1;
	g_clk_pm_test = cp_ptr;

	ret = misc_register(&clk_pm_test_miscdev);
	if (ret < 0) {
		pr_err("%s: failed to register clk_pm_test device\n", __func__);
		return -1;
	}

	mutex_lock(&cp_ptr->pm_lock);
	pm_runtime_set_suspended(&pdev->dev);
	pm_runtime_enable(&pdev->dev);
	cp_ptr->pm_enabled = 0;
	mutex_unlock(&cp_ptr->pm_lock);

	pr_info("%s: probe done\n", __func__);
	return 0;
}

static int32_t clk_pm_test_remove(struct platform_device *pdev)
{
	if (g_clk_pm_test->pm_enabled != 0) {
		pm_runtime_put_sync(g_clk_pm_test->dev);
		g_clk_pm_test->pm_enabled = 0;
	}
	pm_runtime_disable(&pdev->dev);
	misc_deregister(&clk_pm_test_miscdev);

	return 0;
}

static const struct of_device_id j6x_clk_pm_test_dt_ids[] = {
	{
		.compatible = "hobot,j6x-clk-pm-test",
	},
	{},
};

MODULE_DEVICE_TABLE(of, j6x_clk_pm_test_dt_ids);

static struct platform_driver j6x_clk_pm_test_driver = {
	.probe	= clk_pm_test_probe,
	.remove = clk_pm_test_remove,
	.driver = {
		.name  = J6X_CLK_PM_TEST_NAME,
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(j6x_clk_pm_test_dt_ids),
	},
};

static int32_t __init clk_pm_test_init(void)
{
	int32_t ret;

	ret = platform_driver_register(&j6x_clk_pm_test_driver);
	if (ret != 0)
		pr_err("%s: clk test probe failed: %d\n", __func__, ret);

	return ret;
}
/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
module_init(clk_pm_test_init);

static void __exit clk_pm_test_exit(void)
{
	platform_driver_unregister(&j6x_clk_pm_test_driver);
}
/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
module_exit(clk_pm_test_exit);

MODULE_LICENSE("GPL");
