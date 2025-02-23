#include <libgpio.h>
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <osal.h>
#include <string.h>
#include <gpio_interface.h>
#include "gpio_resmgr.h"
osal_mutex_t debugfs_mutex;

struct gpio_reg g_io_regs = {
    .dr = 0x0,
    .ddr = 0x4,
    .intr_en = 0x30,
    .intr_mask = 0x34,
    .intr_level = 0x38,
    .intr_polar = 0x3c,
    .intr_status = 0x40,
    .intr_raw_status = 0x44,
    .eoi = 0x4c,
    .ext = 0x50,
    .intr_bothedge = 0x68,
};

int32_t read_one_bit(uintptr_t addr, uint32_t bit_index)
{
    return readl(addr) >> bit_index & 0x1;
}

char *read_irq_mode(uintptr_t addr, uint32_t bit_index)
{
    uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
    int32_t level, polar, edge;

    reg_intr_level = addr + g_io_regs.intr_level;
    reg_intr_polar = addr + g_io_regs.intr_polar;
	reg_both_edge = addr + g_io_regs.intr_bothedge;
    level = read_one_bit(reg_intr_level, bit_index);
    polar = read_one_bit(reg_intr_polar, bit_index);
    edge = read_one_bit(reg_both_edge, bit_index);
    if (level == 1 && edge == 1) {
        return "both";
    }
    if (level == 1 && edge == 0 && polar == 1) {
        return "rising";
    }
    if (level == 1 && edge == 0 && polar == 0) {
        return "falling";
    }
    if (level == 0 && polar == 1) {
        return "high";
    }
    if (level == 0 && polar == 0) {
        return "low";
    }
    return "";
}

void show_gpio_status(struct seq_file *s, gpio_res_t *gpio_res, uint32_t offset)
{
    int32_t value;
	uint32_t dir = gpio_res->ops->get_direction(gpio_res, offset);
    seq_printf(s, ", Dir:[%s]", dir ? "out": "in");

    if (dir) {
        value = gpio_res->ops->get_value(gpio_res, offset);
        seq_printf(s, ", value:[%d]", value);
		goto iounmap;
	}
    else
        value = gpio_res->ops->get_output_value(gpio_res, offset);
    seq_printf(s, ", value:[%d]", value);

    uint32_t intr = gpio_res->ops->intr_enable_get(gpio_res, offset);
    seq_printf(s, ", irq:[%s]", intr ? "enable" : "disable");
    if (intr == 0)
        goto iounmap;
    uint32_t intr_mode = gpio_res->ops->intr_mode_get(gpio_res, offset);
    seq_printf(s, ", mode:[%s]", GET_TRIGGER_TYPE(intr_mode));
iounmap:
    seq_printf(s, "\n");
}

static int gpio_request_show(struct seq_file *s, void *what)
{
	osal_list_head_t *pos, *pos_n;
	osal_mutex_lock(&debugfs_mutex);
	gpio_res_t *gpio_res;
	int num_base = 512;

	osal_list_for_each_safe_reverse(pos, pos_n, &g_gpio_list) {
		gpio_res = (gpio_res_t *)osal_list_entry(pos, gpio_res_t, list);
		if (gpio_res != NULL) {
			num_base -= gpio_res->gpio_nr;
			for(int i = 0; i <ARRAY_SIZE(gpio_res->gpio_requested_flag); i++) {
				if( gpio_res->gpio_requested_flag[i] !=0) {
					seq_printf(s, "gpio[%d] request", num_base + i);
                    show_gpio_status(s, gpio_res, i);
                }
			}
		}
	}

	osal_mutex_unlock(&debugfs_mutex);

	return 0;
}
DEFINE_SHOW_ATTRIBUTE(gpio_request);

int32_t gpio_debugfs_init(struct dentry *dentry)
{
	osal_mutex_init(&debugfs_mutex);

	dentry = debugfs_create_dir("gpio", NULL);
	if (IS_ERR((const void *)dentry)) {
		GPIO_ALOGE("create gpio failed\n");
		return	-EINVAL;
	}
	debugfs_create_file("request", S_IFREG | S_IRUGO,
			dentry, NULL, &gpio_request_fops);
	return 0;

}

void gpio_debugfs_remove(struct dentry *dentry)
{
    debugfs_remove(dentry);
}