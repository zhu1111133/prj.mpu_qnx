#include <libgpio.h>
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <osal.h>
#include <string.h>
#include <gpio_interface.h>
#include "gpio_resmgr.h"

static osal_mutex_t debugfs_mutex;

static void show_gpio_status(struct seq_file *s, gpio_res_t *gpio_res, uint32_t offset)
{
    int32_t value;
	uint32_t dir = (unsigned int)gpio_res->ops->get_direction(gpio_res, offset);
    seq_printf(s, ", Dir:[%s]", dir>0U ? "out": "in");

    if (dir) {
        value = gpio_res->ops->get_value(gpio_res, offset);
        seq_printf(s, ", value:[%d]", value);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto iounmap;
	}
    else
        value = gpio_res->ops->get_output_value(gpio_res, offset);
    seq_printf(s, ", value:[%d]", value);

    uint32_t intr = (unsigned int)gpio_res->ops->intr_enable_get(gpio_res, offset);
    seq_printf(s, ", irq:[%s]", intr>0U ? "enable" : "disable");
    if (intr == 0U)
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto iounmap;
    uint32_t intr_mode = (unsigned int)gpio_res->ops->intr_mode_get(gpio_res, offset);
    seq_printf(s, ", mode:[%s]", GET_TRIGGER_TYPE(intr_mode));
iounmap:
    seq_printf(s, "\n");
}

static int gpio_request_debug_show(struct seq_file *s, void *what)
{
	osal_list_head_t *pos, *pos_n;
	osal_mutex_lock(&debugfs_mutex);
	gpio_res_t *gpio_res;
	int num_base = 512;

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_safe_reverse(pos, pos_n, &g_gpio_list) {
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		gpio_res = (gpio_res_t *)osal_list_entry(pos, gpio_res_t, list);
		if (gpio_res != NULL) {
			num_base -= (int)gpio_res->gpio_nr;
			for(int i = 0; i <(int)ARRAY_SIZE(gpio_res->gpio_requested_flag); i++) {
				if( gpio_res->gpio_requested_flag[i] != 0U) {
					seq_printf(s, "gpio[%d] request", num_base + i);
                    show_gpio_status(s, gpio_res, (unsigned int)i);
                }
			}
		}
	}

	osal_mutex_unlock(&debugfs_mutex);

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
DEFINE_SHOW_ATTRIBUTE(gpio_request_debug);

int32_t gpio_debugfs_init(struct dentry *dentryp)
{
	osal_mutex_init(&debugfs_mutex);

	dentryp = debugfs_create_dir("gpio", NULL);
	if (IS_ERR((const void *)dentryp)) {
		GPIO_ALOGE("create gpio failed\n");
		return	-EINVAL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	debugfs_create_file("request", (unsigned int)S_IFREG | (unsigned int)S_IRUGO,
			dentryp, NULL, &gpio_request_debug_fops);
	return 0;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void gpio_debugfs_remove(struct dentry *dentryp)
{
    debugfs_remove(dentryp);
}