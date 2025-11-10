#include <common.h>
#include <command.h>
#include <errno.h>
#include <dm.h>
#include <log.h>
#include <malloc.h>
#include <linux/err.h>
#include <dm/pinctrl.h>

int pinctrl_test_func(char *name, char *state)
{
	struct udevice *dev;
	int ret;

	ret = uclass_get_device_by_name(UCLASS_FIRMWARE, name, &dev);
	if (ret) {
		printf("get %s device failed, ret=%d,"
		       "please setup properly!dad\n",
		       name, ret);

		return ret;
	}

	if (!strcmp(state, "default")) {
		pinctrl_select_state(dev, state);
		printf("set default state finished\n");
	} else if (!strcmp(state, "sleep")) {
		pinctrl_select_state(dev, state);
		printf("set sleep state finished\n");
	} else {
		return -EINVAL;
	}

	return 0;
}

static int pinctrl_test_probe(struct udevice *dev)
{
	printf("init pinctrl-test dev\n");

	return 0;
}

static const struct udevice_id pinctrl_test_ids[] = {
	{
		.compatible = "horizon, j6-pinctrl-test",
	},
	{},
};

U_BOOT_DRIVER(pinctrl_test) = {
	.name = "pinctrl-test",
	.id = UCLASS_FIRMWARE,
	.of_match = pinctrl_test_ids,
	.probe = pinctrl_test_probe,
	.priv_auto = sizeof(struct udevice),
};

static int do_pinctrl_test(struct cmd_tbl *cmdtp, int flag, int argc,
			   char *const argv[])
{
	int ret;
	char *state;

	if (argc != 2)
		return CMD_RET_FAILURE;

	state = (char *)argv[1];
	ret = pinctrl_test_func("pinctrl_test", state);
	if (ret) {
		printf("run pinctrl_test failed\n");
		return CMD_RET_FAILURE;
	}

	return CMD_RET_SUCCESS;
}

U_BOOT_CMD(pinctrl_test, 4, 0, do_pinctrl_test, "pinctrl test",
	   "hobot pinctrl test\n"
	   "pinctrl-test <state: defalut/sleep>");
