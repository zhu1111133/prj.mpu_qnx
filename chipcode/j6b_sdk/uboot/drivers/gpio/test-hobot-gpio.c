#include <common.h>
#include <command.h>
#include <syscon.h>
#include <dm/device_compat.h>
#include <dm.h>
#include <errno.h>
#include <asm/io.h>
#include <dm/device.h>
#include <linux/err.h>
#include <linux/delay.h>
#include <reset-uclass.h>
#include <dm/lists.h>
#include <dm/of_access.h>
#include <asm/gpio.h>

#define MAX_GPIOS 10
struct gpio_data {
	char *devname;
	u32 num_outgpios;
	struct gpio_desc in_gpio[MAX_GPIOS];
	u32 num_ingpios;
	struct gpio_desc out_gpio[MAX_GPIOS];
	u32 pairs;
	u32 delay;
	u32 test_times;
};

static int gpio_test_get_dt_data(struct udevice *dev)
{
	struct gpio_data *gpio;
	int ret = 0;

	gpio = dev_get_priv(dev);

	ret = dev_read_u32u(dev, "test-times", &gpio->test_times);
	if (ret) {
		dev_err(dev, "of_read_u32  test-times failed %d\n", ret);
		return ret;
	}
	ret = dev_read_u32u(dev, "pairs", &gpio->pairs);
	if (ret) {
		dev_err(dev, "of_read_u32  pairs failed %d\n", ret);
		return ret;
	}
	ret = dev_read_u32u(dev, "test-delay", &gpio->delay);
	if (ret) {
		dev_err(dev, "of_read_u32  delay failed %d\n", ret);
		return ret;
	}
	printf("times %d, delay %d, pairs %d\n", gpio->test_times, gpio->delay,
	       gpio->pairs);

	ret = gpio_get_list_count(dev, "in-gpios");
	if (ret < 0) {
		dev_err(dev, "gpio_get_list_count failed %d\n", ret);
		return ret;
	}
	gpio->num_ingpios = ret;
	printf("get of in gpio count %d\n", gpio->num_ingpios);

	ret = gpio_get_list_count(dev, "out-gpios");
	if (ret < 0) {
		dev_err(dev, "gpio_get_list_count failed %d\n", ret);
		return ret;
	}
	gpio->num_outgpios = ret;
	printf("get of out gpio count %d\n", gpio->num_outgpios);
	return 0;
}

int gpio_test_request_gpio(struct udevice *dev)
{
	int i;
	int ret;
	struct gpio_data *gpio;

	gpio = dev_get_priv(dev);
	for (i = 0; i < gpio->num_ingpios; i++) {
		ret = gpio_request_by_name(dev, "in-gpios", i,
					   &gpio->in_gpio[i], GPIOD_IS_IN);
		if (ret) {
			dev_err(dev, "request in-gpio[%d] failed\n", i);
			return ret;
		}
		ret = dm_gpio_set_dir_flags(&gpio->in_gpio[i], GPIOD_IS_IN);
		if (ret) {
			dev_err(dev,
				"in-gpio[%d] set input "
				"direction failed\n",
				i);
			return ret;
		}
		printf("request in-gpio %s-%d\n", gpio->in_gpio[i].dev->name,
		       gpio->in_gpio[i].offset);
	}

	for (i = 0; i < gpio->num_outgpios; i++) {
		ret = gpio_request_by_name(dev, "out-gpios", i,
					   &gpio->out_gpio[i], GPIOD_IS_OUT);
		if (ret) {
			dev_err(dev, "request out-gpio[%d] failed\n", i);
			return ret;
		}
		ret = dm_gpio_set_dir_flags(&gpio->out_gpio[i], GPIOD_IS_OUT);
		if (ret) {
			dev_err(dev,
				"out-gpio[%d] set output "
				"direction failed\n",
				i);
			return ret;
		}
		printf("request out-gpio %s-%d\n", gpio->out_gpio[i].dev->name,
		       gpio->out_gpio[i].offset);
	}
	return 0;
}

int gpio_test_free_gpio(struct udevice *dev)
{
	int i;
	int ret;
	struct gpio_data *gpio;

	gpio = dev_get_priv(dev);
	for (i = 0; i < gpio->num_ingpios; i++) {
		ret = dm_gpio_free(dev, &gpio->in_gpio[i]);
		if (ret) {
			dev_err(dev, "free gpio->in_gpio[%d] failed\n", i);
			return ret;
		}
	}
	for (i = 0; i < gpio->num_outgpios; i++) {
		ret = dm_gpio_free(dev, &gpio->out_gpio[i]);
		if (ret) {
			dev_err(dev, "free gpio->out_gpio[%d] failed\n", i);
			return ret;
		}
	}
	return 0;
}

int gpio_test_func(char *name)
{
	struct udevice *dev;
	struct gpio_data *gpio;
	int ret;
	int i;
	int value;

	ret = uclass_get_device_by_name(UCLASS_GPIO, name, &dev);
	if (ret) {
		printf("get %s device faild, ret=%d, "
		       "please setup properly!\n",
		       name, ret);

		return ret;
	}
	gpio = dev_get_priv(dev);
	ret = gpio_test_get_dt_data(dev);
	if (ret) {
		printf("get device tree data %d\n", ret);
		return ret;
	}
	ret = gpio_test_request_gpio(dev);
	if (ret) {
		printf("request gpio %d\n", ret);
		return ret;
	}

	while (gpio->test_times--) {
		printf("########### times %d\n", gpio->test_times);
		for (i = 0; i < gpio->pairs; i++) {
			dm_gpio_set_value(&gpio->out_gpio[i], 0);
			printf("gpio %s-%d set value 0\n",
			       gpio->out_gpio[i].dev->name,
			       gpio->out_gpio[i].offset);
			mdelay(gpio->delay);
			value = dm_gpio_get_value(&gpio->in_gpio[i]);
			printf("gpio %s-%d get value %d\n",
			       gpio->in_gpio[i].dev->name,
			       gpio->in_gpio[i].offset, value);
			mdelay(gpio->delay);

			dm_gpio_set_value(&gpio->out_gpio[i], 1);
			printf("gpio %s-%d set value 1\n",
			       gpio->out_gpio[i].dev->name,
			       gpio->out_gpio[i].offset);
			mdelay(gpio->delay);
			value = dm_gpio_get_value(&gpio->in_gpio[i]);
			printf("gpio %s-%d get value %d\n",
			       gpio->in_gpio[i].dev->name,
			       gpio->in_gpio[i].offset, value);
			mdelay(gpio->delay);
		}
	}
	ret = gpio_test_free_gpio(dev);
	if (ret) {
		printf("free gpio %d\n", ret);
		return ret;
	}
	return 0;
}

static int gpio_test_probe(struct udevice *dev)
{
	printf("init gpio-test dev\n");

	return 0;
}

static const struct udevice_id gpio_test_ids[] = {
	{
		.compatible = "hobot, test-gpio",
	},
	{},
};

U_BOOT_DRIVER(gpio_test) = {
	.name = "gpio_test",
	.id = UCLASS_GPIO,
	.of_match = gpio_test_ids,
	.probe = gpio_test_probe,
	.priv_auto = sizeof(struct gpio_data),
};

static int do_gpio_test_cmd(struct cmd_tbl *cmdtp, int flag, int argc,
			    char *const argv[])
{
	int ret;
	ret = gpio_test_func("gpio_test");
	if (ret) {
		printf("run gpio_test failed\n");
		return CMD_RET_FAILURE;
	}

	return 0;
}

U_BOOT_CMD(gpio_test, 2, 0, do_gpio_test_cmd, "test gpio standard interface.",
	   "gpio_test <value>");
