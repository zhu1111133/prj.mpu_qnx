/*
 * Hobot pin controller test
 *
 *      Copyright (C) 2020 Hobot
 * *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "osal.h"
#include "pinctrl-client.h"

struct pinctrl_test_data {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	char *current_state;
};

static int j6_pinctrl_test_probe(struct platform_device *pdev)
{
	struct pinctrl_test_data *pinctrl_test;
	struct device *dev = &pdev->dev;
	int ret;

	pinctrl_test =
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		(struct pinctrl_test_data *)osal_kzalloc(sizeof(struct pinctrl_test_data), OSAL_KMALLOC_KERNEL);
	if (NULL == pinctrl_test) {
		dev_err(dev, "alloc pinctrl test data failed\n");
		return -ENOMEM;
	}

	ret = devm_pinctrl_set(dev->of_node->index, "default");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (ret) {
		dev_err(&pdev->dev, "pinctrl get error\n");
		return ret;
	}

	return 0;
}



void *pinctrl_test_init(void *arg)
{
	struct platform_device *pdev = NULL;
	pdev = qnx_drv_register_device(NULL, "snps,dw-apb-gpio", j6_pinctrl_test_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find pinctrl_test\n");
	}
    return pdev;
}

int main(int argc, char *argv[])
{
	pthread_t pth;
   	pthread_create(&pth, NULL, pinctrl_test_init, NULL);
	pthread_join(pth, NULL);
    return 0;
}
