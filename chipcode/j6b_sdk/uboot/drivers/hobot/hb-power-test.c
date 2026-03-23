
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <command.h>
#include <reset.h>
#include <clk.h>
#include <power-domain.h>
#include <dm/device_compat.h>
#include <dm/device-internal.h>
#include <dm/devres.h>
#include <linux/compat.h>

static const struct udevice_id power_test_ids[] = {
	{ .compatible = "hb,power-test", 0 },
	{ .compatible = "j6x,power-test", 0 },
	{ }
};

U_BOOT_DRIVER(hb_power_test) = {
	.name = "hb-power-test",
	.id = UCLASS_MISC,
	.of_match = power_test_ids,
};

static int32_t do_cmd_power_test_power(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	struct power_domain power_domain;
	struct udevice *dev;

	ret = uclass_get_device_by_name(UCLASS_MISC, "hb_power_test",
					      &dev);
	if (ret) {
		pr_err("## Error: get devcie failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	ret = power_domain_get(dev, &power_domain);
	if (ret) {
		pr_err("## Error: %s get power domain failed with %d\n",
			__func__, ret);
		return ret;
	}

	ret = power_domain_on(&power_domain);
	if (ret) {
		pr_err("## Error: %s power domain on failed with %d\n",
			__func__, ret);
		return ret;
	}

	ret = power_domain_off(&power_domain);
	if (ret) {
		pr_err("## Error: %s power domain off failed with %d\n",
			__func__, ret);
		return ret;
	}

	ret = power_domain_free(&power_domain);
	if (ret) {
		pr_err("## Error: %s free power domain failed with %d\n",
			__func__, ret);
		return ret;
	}


	printf("test power success\n");

	return CMD_RET_SUCCESS;
}

static int32_t do_cmd_power_test_clock(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	struct clk clk;
	struct udevice *dev;
	ulong rate;

	ret = uclass_get_device_by_name(UCLASS_MISC, "hb_power_test",
					      &dev);
	if (ret) {
		pr_err("## Error: get devcie failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	ret = clk_get_by_index(dev, 0, &clk);
	if (ret) {
		pr_err("## Error: %s get clock failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = clk_enable(&clk);
	if (ret) {
		pr_err("## Error: %s enable clock failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	rate = clk_get_rate(&clk);
	if (IS_ERR_VALUE(rate)) {
		pr_err("## Error: %s get clock rate failed with %ld\n",
			__func__, rate);
		return CMD_RET_FAILURE;
	}

	ret = clk_set_rate(&clk, rate);
	if (ret < 0) {
		pr_err("## Error: %s get clock rate failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = clk_disable(&clk);
	if (ret) {
		pr_err("## Error: %s disable clock failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	printf("test clk success\n");

	return CMD_RET_SUCCESS;
}

static int32_t do_cmd_power_test_reset(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	int32_t ret;
	struct reset_ctl reset_ctl;
	struct udevice *dev;

	ret = uclass_get_device_by_name(UCLASS_MISC, "hb_power_test",
					      &dev);
	if (ret) {
		pr_err("## Error: get devcie failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}

	ret = reset_get_by_index(dev, 0, &reset_ctl);
	if (ret) {
		pr_err("## Error: %s get reset ctl failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = reset_request(&reset_ctl);
	if (ret) {
		pr_err("## Error: %s request reset ctl failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = reset_assert(&reset_ctl);
	if (ret) {
		pr_err("## Error: %s assert reset ctl failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = reset_deassert(&reset_ctl);
	if (ret) {
		pr_err("## Error: %s deassert reset ctl failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	ret = reset_free(&reset_ctl);
	if (ret) {
		pr_err("## Error: %s free reset ctl failed with %d\n",
			__func__, ret);
		return CMD_RET_FAILURE;
	}

	printf("test reset success\n");

	return CMD_RET_SUCCESS;
}

static struct cmd_tbl cmdtbl_power_test[] = {
	U_BOOT_CMD_MKENT(power, 1, 1, do_cmd_power_test_power, "", ""),
	U_BOOT_CMD_MKENT(clock, 1, 1, do_cmd_power_test_clock, "", ""),
	U_BOOT_CMD_MKENT(reset, 1, 1, do_cmd_power_test_reset, "", ""),
};

static int32_t do_cmd_power_test(struct cmd_tbl *cmdtp, int32_t flag, int32_t argc, char *const argv[])
{
	struct cmd_tbl *ct;

	if (argc < 2)
		return CMD_RET_USAGE;

	ct = find_cmd_tbl(argv[1], cmdtbl_power_test, ARRAY_SIZE(cmdtbl_power_test));
	argc --;
	argv ++;

	if (ct == NULL || argc > ct->maxargs)
		return CMD_RET_USAGE;

	return ct->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD(
	power_test, 3, 0, do_cmd_power_test,
	"power_test utility commands",
	"power_test \n"
	" Example usage:\n"
	" power_test <target> - \n"
	" <target> - power clock reset\n"
	);

