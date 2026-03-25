#include "dwceqos_pinctrl.h"
#include "osal.h"
#include "pinctrl-client.h"
#include <libgpio.h>

int
dwceqos_set_pinctrl_by_index(int index)
{
	int ret = 0;
	struct device_node *dev_node = NULL;
	struct resource res;

	int alias;

	if (index == -1) {
		printf("Eth not set index\n");
	}

	ret = libfdt_init_once();
	if (ret) {
		printf("libfdt_init_once error\n");
		return -1;
	}

	while ((dev_node = of_find_compatible_node(dev_node, NULL, "hobot,hobot_gmac")) != NULL) {
		ret = of_address_to_resource(dev_node, 0, &res);
		if (ret) {
			printf("Eth of_address_to_resource error\n");
			return -1;
		}
		alias = of_alias_get_id(dev_node, "ethernet");
		if (alias == index) {
			printf("Eth index %d matched, begin set pinctrl\n", alias);

			ret = devm_pinctrl_set(dev_node->index, "default");
			if (ret < 0) {
				printf("Eth devm_pinctrl_set error: %d\n", ret);
				return -1;
			}
			printf("Eth set eth %d pinctrl successed", alias);
			return 0;
		}
	}

	return 0;
}

static int
dwceqos_gpio_reset(uint32_t gpio, uint32_t delay_ms)
{
	int ret = 0;
	ret = gpio_request(gpio);
	if (ret) {
		printf("gpio_request error ret = %d \n", ret);
		return -1;
	}
	ret = gpio_direction_output(gpio, GPIO_LOW);
	if (ret) {
		printf("gpio_direction_output low error\n");
		return -1;
	}

	osal_mdelay(delay_ms);

	ret = gpio_direction_output(gpio, GPIO_HIGH);
	if (ret) {
		printf("gpio_direction_output high error\n");
		return -1;
	}
	ret = gpio_free(gpio);
	if (ret) {
		printf("gpio free error\n");
		return -1;
	}
	return 0;
}

int
dwceqos_gpio_rest_by_index(int index)
{
	int ret = 0;
	struct device_node *dev_node = NULL;
	struct resource res;
	uint32_t gpio;
	uint32_t delay_ms;
	int alias;

	if (index == -1) {
		printf("Eth not set index\n");
	}

	ret = libfdt_init_once();
	if (ret) {
		printf("libfdt_init_once error\n");
		return -1;
	}

	while ((dev_node = of_find_compatible_node(dev_node, NULL, "hobot,hobot_gmac")) != NULL) {
		ret = of_address_to_resource(dev_node, 0, &res);
		if (ret) {
			printf("Eth of_address_to_resource error\n");
			return -1;
		}
		alias = of_alias_get_id(dev_node, "ethernet");
		if (alias == index) {
			printf("Eth index %d matched, begin gpio reset\n", alias);
			ret = of_property_read_u32(dev_node, "phy-reset", &gpio);
			if (ret == 0) {
				ret = of_property_read_u32(dev_node, "phy-reset-delay", &delay_ms);
				if (ret == 0) {
					ret = dwceqos_gpio_reset(gpio, delay_ms);
					if (ret == 0) {
						printf("Eth %d phy gpio reset successed", alias);
						return 0;
					}
				}
			}
			return -1;
		}
	}

	return 0;
}

int
dwceqos_set_tx_clk(int index, unsigned long rate)
{
	int ret = 0;
	struct device_node *dev_node = NULL;
	struct resource res;
	int alias;
	struct clk *eth_tx_clk = NULL;

	if (index == -1) {
		printf("Eth not set index\n");
	}

	ret = libfdt_init_once();
	if (ret) {
		printf("libfdt_init_once error\n");
		return -1;
	}

	while ((dev_node = of_find_compatible_node(dev_node, NULL, "hobot,hobot_gmac")) != NULL) {
		ret = of_address_to_resource(dev_node, 0, &res);
		if (ret) {
			printf("Eth of_address_to_resource error\n");
			return -1;
		}
		alias = of_alias_get_id(dev_node, "ethernet");
		if (alias == index) {
			printf("Eth index %d matched, begin set eth tx clk\n", alias);
			eth_tx_clk = of_clk_get(dev_node, "eth_tx_clk");
			if (IS_ERR_OR_NULL(eth_tx_clk)) {
				printf("Eth get tx clk failed\n");
			} else {
				ret = clk_set_rate(eth_tx_clk, rate);
				if (ret < 0) {
					printf("Eth set tx clk failed\n");
				} else {
					printf("Eth set tx clk success\n");
				}
			}
			return 0;
		}
	}

	return 0;
}
