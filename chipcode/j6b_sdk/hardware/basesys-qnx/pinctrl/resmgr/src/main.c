#include <stdint.h>
#include "osal.h"
#include "pinctrl.h"
#include "pinctrl-hobot.h"
#include "core.h"
#include "osal_log_ctx.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
uint32_t gpio_num = 512;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int gpio_dts_parse(struct platform_device *pdev)
{
	struct device_node *np, *sub_np;
	np = pdev->dev.of_node;
	struct resource *res;
	int ret;
	struct pinctrl_gpio_range *range;
	char buffer[64];
	struct pinctrl_dev *pctrl;
	struct device_node *p;
	phandle parent;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	range = osal_kzalloc(sizeof(*range), OSAL_KMALLOC_KERNEL);
	if (range == NULL) {
		osal_pr_err("failed to allocate pin ranges\n");
		return -ENOMEM;
	}

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		osal_pr_err("Can't get gpio resource error\n");
		ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}
	sprintf(buffer, "%lx.gpio", res->start);
	sub_np = np->child;
	if (sub_np == NULL) {
        osal_pr_err("Failed to find gpio-controller node\n");
        ret = -ENODEV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }

	ret = of_property_read_u32(sub_np, "snps,nr-gpios", &range->npins);
    if (ret) {
        osal_pr_err("Failed to read snps,nr-gpios property\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }
	ret = of_property_read_u32_index(sub_np, "gpio-ranges", 2, &range->pin_base);
	if (ret) {
        osal_pr_err("Failed to read snps,nr-gpios property\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
    }
	osal_pr_info("buffer %s\n", buffer);
	osal_pr_info("range->npins %d\n", range->npins);
	osal_pr_info("range->pin_base %d\n", range->pin_base);

	if((of_property_read_u32_index(sub_np, "gpio-ranges", 0, &parent))) {
		osal_pr_err("of_property_read_u32_index 0 failed\n");
		ret = -ENOTSUP;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}
	p = of_find_node_by_phandle(parent);
	if (!((p != NULL) && (p->dev != NULL))) {
		osal_pr_err("of_find_node_by_phandle failed\n");
		ret = -ENOTSUP;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	range->id = 0;
	range->name = strdup(buffer);
	range->base = gpio_num - range->npins;
	gpio_num = gpio_num - range->npins;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	pctrl = (struct pinctrl_dev *)dev_get_drvdata(p->dev);
	pinctrl_add_gpio_range(pctrl, range);
	return 0;
error:
	osal_kfree(range);
	return ret;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int main(int argc, char *argv[])
{
    int32_t ret;
	struct platform_device *pdev = NULL;
    (void)pinctrl_init();
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	ret = j6e_pinctrl_init();
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = j6b_pinctrl_init();
#endif
    if (ret != 0) {
        osal_pr_err("pinctrl pthread create failed, ret = %d\n", ret);
        return 0;
    }
	ret = pinctrl_cdev_create();
	if (ret) {
		osal_pr_err("pinctrl cdev create failed, ret = %d \n", ret);
		return ret;
	}
	pdev = qnx_drv_register_device("gpio", "snps,dw-apb-gpio", gpio_dts_parse);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio device\n");
		return 0;
	}
    while(1) {
        osal_msleep(10000);
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
