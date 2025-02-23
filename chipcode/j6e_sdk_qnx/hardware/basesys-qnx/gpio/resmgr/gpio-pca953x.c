
#include <errno.h>
#include "libgpio.h"
#include "gpio-i2c.h"
#include "gpio_resmgr.h"
#include "gpio_osdep.h"

#define PCA953X_INPUT           0
#define PCA953X_OUTPUT          1
#define PCA953X_INVERT          2
#define PCA953X_DIRECTION       3

#define PCA_GPIO_MASK           0x00FF
#define PCA_INT                 0x0100
#define PCA953X_TYPE            0x1000
#define PCA957X_TYPE            0x2000
#define PCA_TYPE_MASK           0xF000
#define PCA_CHIP_TYPE(x)        ((x) & PCA_TYPE_MASK)

enum {
	PCA953X_DIRECTION_IN,
	PCA953X_DIRECTION_OUT,
};



#define GPIO_COUNT_TCA9539 16
#define GPIO_COUNT_TCA6408 8


/*
 * struct pca953x_info - Data for pca953x
 *
 * @dev: udevice structure for the device
 * @addr: i2c slave address
 * @invert: Polarity inversion or not
 * @gpio_count: the number of gpio pins that the device supports
 * @chip_type: indicate the chip type,PCA953X or PCA957X
 * @bank_count: the number of banks that the device supports
 * @reg_output: array to hold the value of output registers
 * @reg_direction: array to hold the value of direction registers
 */
struct pca953x_info {
	struct i2c_dev *dev;
	int addr;
	int invert;
	int gpio_count;
	int chip_type;
	int bank_count;

	DECLARE_BITMAP(irq_mask, MAX_LINE);
	DECLARE_BITMAP(irq_stat, MAX_LINE);
	DECLARE_BITMAP(irq_trig_raise, MAX_LINE);
	DECLARE_BITMAP(irq_trig_fall, MAX_LINE);

	uint8_t reg_output[MAX_BANK];
	uint8_t reg_direction[MAX_BANK];
};

static int pca953x_write_single(struct pca953x_info *info, int reg, uint8_t val,
				int gpio)
{
	int bank_shift = fls((info->gpio_count - 1) / BANK_SZ);
	int off = gpio / BANK_SZ;
	int ret = 0;

	ret = gpio_i2c_write(info->dev, (reg << bank_shift) + off, &val, 1);
	if (ret) {
		GPIO_ALOGE("%s error\n", __func__);
		return ret;
	}

	return 0;
}

static int pca953x_read_single(struct pca953x_info *info, int reg, uint8_t *val,
			       int gpio)
{
	int bank_shift = fls((info->gpio_count - 1) / BANK_SZ);
	int off = gpio / BANK_SZ;
	int ret;
	uint8_t byte;

	ret = gpio_i2c_read(info->dev, (reg << bank_shift) + off, &byte, 1);
	if (ret) {
		GPIO_ALOGE("%s error\n", __func__);
		return ret;
	}

	*val = byte;

	return 0;
}

static int pca953x_read_regs(struct pca953x_info *info, int reg, uint8_t *val)
{
	int ret = 0;

	if (info->gpio_count <= 8) {
		ret = gpio_i2c_read(info->dev, reg, val, 1);
	} else if (info->gpio_count <= 16) {
		ret = gpio_i2c_read(info->dev, reg << 1, val, info->bank_count);
	} else if (info->gpio_count <= 24) {
		/* Auto increment */
		ret = gpio_i2c_read(info->dev, (reg << 2) | 0x80, val,
				  info->bank_count);
	} else if (info->gpio_count == 40) {
		/* Auto increment */
		ret = gpio_i2c_read(info->dev, (reg << 3) | 0x80, val,
				  info->bank_count);
	} else {
		GPIO_ALOGE("Unsupported now\n");
		return -EINVAL;
	}

	return ret;
}

static int pca953x_write_regs(struct pca953x_info *info, int reg, uint8_t *val)
{
	int ret = 0;

	if (info->gpio_count <= 8) {
		ret = gpio_i2c_write(info->dev, reg, val, 1);
	} else if (info->gpio_count <= 16) {
		ret = gpio_i2c_write(info->dev, reg << 1, val, info->bank_count);
	} else if (info->gpio_count <= 24) {
		/* Auto increment */
		ret = gpio_i2c_write(info->dev, (reg << 2) | 0x80, val,
				   info->bank_count);
	} else if (info->gpio_count == 40) {
		/* Auto increment */
		ret = gpio_i2c_write(info->dev, (reg << 3) | 0x80, val, info->bank_count);
	} else {
		return -EINVAL;
	}

	return ret;
}

static int pca953x_is_output(struct pca953x_info *info, int gpio)
{
	int bank = gpio / BANK_SZ;
	int off = gpio % BANK_SZ;
	int ret;
	uint8_t reg_direction[MAX_BANK];

	ret = pca953x_read_regs(info, PCA953X_DIRECTION, reg_direction);
	if (ret) {
		GPIO_ALOGE("Error reading direction register\n");
		return ret;
	}
	ret = !(reg_direction[bank] & (1 << off));
	/*0: output; 1: input */
	return ret;
}

static int pca953x_get_value(void *gpio_res, uint32_t gpio)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	int ret;
	uint8_t val = 0;

	int off = gpio % BANK_SZ;

	ret = pca953x_read_single(info, PCA953X_INPUT, &val, gpio);
	if (ret)
		return ret;

	return (val >> off) & 0x1;
}

static int pca953x_get_output_value(void *gpio_res, uint32_t gpio)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	int ret;
	uint8_t val = 0;

	int off = gpio % BANK_SZ;

	ret = pca953x_read_single(info, PCA953X_OUTPUT, &val, gpio);
	if (ret)
		return ret;

	return (val >> off) & 0x1;
}

static int32_t pca953x_set_value(void *gpio_res, uint gpio, uint value)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	int bank = gpio / BANK_SZ;
	int off = gpio % BANK_SZ;
	uint8_t val;
	int ret;

	if (value)
		val = info->reg_output[bank] | (1 << off);
	else
		val = info->reg_output[bank] & ~(1 << off);

	ret = pca953x_write_single(info, PCA953X_OUTPUT, val, gpio);
	if (ret)
		return ret;

	info->reg_output[bank] = val;

	return 0;
}

static int pca953x_set_direction(void *gpio_res, uint gpio, int dir)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	int bank = gpio / BANK_SZ;
	int off = gpio % BANK_SZ;
	uint8_t val;
	int ret;

	if (dir == PCA953X_DIRECTION_IN)
		val = info->reg_direction[bank] | (1 << off);
	else
		val = info->reg_direction[bank] & ~(1 << off);

	ret = pca953x_write_single(info, PCA953X_DIRECTION, val, gpio);
	if (ret)
		return ret;

	info->reg_direction[bank] = val;

	return 0;
}

static int pca953x_direction_input(void *gpio_res, uint32_t gpio)
{
	return pca953x_set_direction(gpio_res, gpio, PCA953X_DIRECTION_IN);
}

static int pca953x_direction_output(void *gpio_res, uint32_t gpio, uint32_t val)
{
	/* Configure output value. */
	pca953x_set_value(gpio_res, gpio, val);

	/* Configure direction as output. */
	pca953x_set_direction(gpio_res, gpio, PCA953X_DIRECTION_OUT);

	return 0;
}

static int pca953x_get_function(void *gpio_res, uint32_t gpio)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	if (pca953x_is_output(info, gpio))
		return GPIO_OUT;
	else
		return GPIO_IN;
}

// static int pca953x_xlate(struct i2c_dev *dev, struct gpio_desc *desc,
// 			 struct ofnode_phandle_args *args)
// {
// 	desc->gpio = args->args[0];
// 	desc->flags = args->args[1] & GPIO_ACTIVE_LOW ? GPIOD_ACTIVE_LOW : 0;

// 	return 0;
// }

static int32_t pca953x_irq_pending(struct pca953x_info *info, unsigned long *pending)
{
	int32_t ret;

	DECLARE_BITMAP(reg_direction, MAX_LINE);
	DECLARE_BITMAP(old_stat, MAX_LINE);
	DECLARE_BITMAP(cur_stat, MAX_LINE);
	DECLARE_BITMAP(new_stat, MAX_LINE);
	DECLARE_BITMAP(trigger, MAX_LINE);

	ret = pca953x_read_regs(info, PCA953X_INPUT, (uint8_t *)cur_stat);
	if (ret) {
		GPIO_ALOGE(" read PCA953X_INPUT fialed ret =  %d\n", ret);
		return false;
	}
	GPIO_ALOGD("cur_stat %lx\n", cur_stat[0]);

	/* Remove output pins from the equation */
	ret = pca953x_read_regs(info, PCA953X_DIRECTION, (uint8_t *)reg_direction);
	if (ret) {
		GPIO_ALOGE(" read PCA953X_DIRECTION fialed ret =  %d\n", ret);
		return false;
	}
	GPIO_ALOGD("reg_direction %lx\n", reg_direction[0]);
	bitmap_copy(old_stat, info->irq_stat, info->gpio_count);

	bitmap_and(new_stat, cur_stat, reg_direction, info->gpio_count);
	bitmap_xor(cur_stat, new_stat, old_stat, info->gpio_count);
	bitmap_and(trigger, cur_stat, info->irq_mask, info->gpio_count);

	bitmap_copy(info->irq_stat, new_stat, info->gpio_count);
	GPIO_ALOGD("trigger %lx\n", trigger[0]);
	if (bitmap_empty(trigger, info->gpio_count))
		return false;

	bitmap_and(cur_stat, info->irq_trig_fall, old_stat, info->gpio_count);
	bitmap_and(old_stat, info->irq_trig_raise, new_stat, info->gpio_count);
	bitmap_or(new_stat, old_stat, cur_stat, info->gpio_count);
	bitmap_and(pending, new_stat, trigger, info->gpio_count);
	GPIO_ALOGD("pending %lx\n", pending[0]);
	return !bitmap_empty(pending, info->gpio_count);
}

static int32_t pca953x_irq_set_type(void *gpio_res, uint32_t gpio, uint32_t val)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;

	if (!(val & IRQF_TRIGGER_BOTHEDGE)) {
		GPIO_ALOGE(" unsupported type %d\n", val);
		return -EINVAL;
	}

	assign_bit(gpio, info->irq_trig_fall, val & IRQF_TRIGGER_FALLING);
	assign_bit(gpio, info->irq_trig_raise, val & IRQF_TRIGGER_RISING);
	return 0;
}

static int32_t pca953x_irq_enable(void *gpio_res, uint32_t gpio, uint32_t enable)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	struct pca953x_info *info = dev->reserved;
	DECLARE_BITMAP(reg_direction, MAX_LINE);
	DECLARE_BITMAP(irq_stat, MAX_LINE);
	int ret;
	gpio_res_t *parent;
	if (0 == enable) {
		info->irq_mask[0] &= (~(1U << gpio));
		osal_atomic_dec(&dev->enable_cnt);
	} else {
		info->irq_mask[0] = (1U << info->gpio_count) - 1;
		osal_atomic_inc(&dev->enable_cnt);
	}
	GPIO_ALOGD("enable_cnt %d\n", osal_atomic_read(&dev->enable_cnt));
	parent = (gpio_res_t *)dev->parent_gpio_res;
	if (parent != NULL){
		if (osal_atomic_read(&dev->enable_cnt) <= 0) {
			parent->ops->intr_enable(parent, parent->child_irq->gpio_num, INTR_DISABLE);
		} else {
			parent->ops->intr_enable(parent, parent->child_irq->gpio_num, INTR_ENABLE);
		}
	}

	ret = pca953x_read_regs(info, PCA953X_INPUT, (uint8_t *)irq_stat);
	if (ret)
		return ret;

	ret = pca953x_read_regs(info, PCA953X_DIRECTION, (uint8_t *)reg_direction);
	if (ret)
		return ret;

	bitmap_and(info->irq_stat, irq_stat, reg_direction, info->gpio_count);

	return 0;
}

static int32_t pca953x_get_intr_enable(void *gpio_res, uint32_t gpio)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	struct pca953x_info *info = dev->reserved;

	return info->irq_mask[0] >> gpio & 0x1;
}

static int32_t pca953x_get_intr_mode(void *gpio_res, uint32_t gpio)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	struct pca953x_info *info = dev->reserved;
	uint32_t fall = info->irq_trig_fall[0] >> gpio & 0x1;
	uint32_t rise = info->irq_trig_raise[0] >> gpio & 0x1;
	if (fall && rise)
		return IRQF_TRIGGER_BOTHEDGE;
	else if (fall)
		return IRQF_TRIGGER_FALLING;
	else if (rise)
		return IRQF_TRIGGER_RISING;
	else
		return IRQF_TRIGGER_NONE;
}

static int32_t irq_wake_handler(gpio_res_t *gpio_res, uint32_t gpio)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	int32_t num = 1;
	MsgSend(dev->gpio_coid[gpio], &num, sizeof(num), NULL, 0);
	return 0;
}

static int32_t pca953x_irq_handle(void *data)
{
	struct pca953x_info *info = ((gpio_res_t *)data)->reserved;
	DECLARE_BITMAP(pending, MAX_LINE);
	int32_t bit;
	bool ret;
	bitmap_zero(pending, MAX_LINE);

	ret = pca953x_irq_pending(info, pending);
	if (ret) {
		for_each_set_bit(bit, pending, info->gpio_count) {
			irq_wake_handler(data, bit);
		}
	}

	return 0;

}

static int32_t pca953x_irq_init(gpio_res_t *gpio_res, struct device_node *np)
{
	struct pca953x_info *info = (gpio_res)->reserved;
	uint32_t gpio_num, gpio_type;
	int32_t ret;
	struct device_node *p;
	phandle parent;
	gpio_res_t *parent_gpio_res;
	child_irq_t *child_irq;
	DECLARE_BITMAP(reg_direction, MAX_LINE);
	DECLARE_BITMAP(irq_stat, MAX_LINE);

	// set irq status
	ret = pca953x_read_regs(info, PCA953X_INPUT, (uint8_t *)irq_stat);
	if (ret)
		return ret;

	ret = pca953x_read_regs(info, PCA953X_DIRECTION, (uint8_t *)reg_direction);
	if (ret)
		return ret;

	bitmap_and(info->irq_stat, irq_stat, reg_direction, info->gpio_count);
	info->irq_mask[0] = (1U << info->gpio_count) -1;
	// set parent gpio_res->handle
	if((of_property_read_u32(np, "interrupt-parent", &parent))) {
		return -ENOTSUP;
	}
	p = of_find_node_by_phandle(parent);
	if (!(p && p->dev)) {
		GPIO_ALOGE("of_find_node_by_phandle \n");
		return -ENOTSUP;
	}

	GPIO_ALOGD("%s dev %p\n", p->full_name, p->dev);

	ret = of_property_read_u32_index(np, "interrupts", 0, &gpio_num);
	if (ret) {
		GPIO_ALOGE("Failed to read gpio_type property\n");
		return ret;
	}
	ret = of_property_read_u32_index(np, "interrupts", 1, &gpio_type);
	if (ret) {
		GPIO_ALOGE("Failed to read gpio_type property\n");
		return ret;
	}
	GPIO_ALOGI("gpio_num %d gpio_type %d \n", gpio_num, gpio_type);
	child_irq = osal_malloc(sizeof(child_irq_t));
	if (child_irq == NULL) {
		return -ENOMEM;
	}
	child_irq->handle = pca953x_irq_handle;
	child_irq->data = gpio_res;
	child_irq->gpio_num = gpio_num;
	parent_gpio_res = (gpio_res_t *)dev_get_drvdata(p->dev);
	if (parent_gpio_res == NULL) {
		GPIO_ALOGE("parent_gpio_res is NULL\n");
		free(child_irq);
		return -ENOENT;
	}
	gpio_res->parent_gpio_res = parent_gpio_res;
	parent_gpio_res->child_irq = child_irq;

	parent_gpio_res->ops->direction_input(parent_gpio_res, gpio_num);
	parent_gpio_res->ops->intr_trigger_mode_cfg(parent_gpio_res, gpio_num, gpio_type);
	// parent_gpio_res->ops->intr_enable(parent_gpio_res, gpio_num, INTR_ENABLE);
	return 0;
}


static gpio_ops_t pca953x_ops = {
	.direction_input	= pca953x_direction_input,
	.direction_output	= pca953x_direction_output,
	.get_value		= pca953x_get_value,
	.get_output_value = pca953x_get_output_value,
	.set_value		= pca953x_set_value,
	.get_direction		= pca953x_get_function,
	.intr_trigger_mode_cfg = pca953x_irq_set_type,
	.intr_enable = pca953x_irq_enable,
	.intr_enable_get = pca953x_get_intr_enable,
	.intr_mode_get = pca953x_get_intr_mode,
	// .xlate			= pca953x_xlate,
};
int pca953x_probe(struct platform_device *pdev)
{
	struct pca953x_info *info;
	char name[32];
	uint32_t addr;
	int ret;
	uint8_t val[MAX_BANK];
	struct device_node *np = pdev->dev.of_node;
	gpio_res_t *gpio_res;
	struct i2c_dev *dev;
	const char *compatible;

	info = osal_malloc(sizeof(struct pca953x_info));
	if(info == NULL) {
		GPIO_ALOGE("pca953x_info malloc failed.\n");
		return -ENOMEM;
	}

	ret = of_property_read_u32(np, "reg", &addr);
	if (ret) {
		ret = -ENODEV;
		goto err_info;
	}

	info->addr = addr;
	osal_pr_debug("info->addr %x\n", info->addr);

	compatible = of_get_property(np, "compatible", NULL);
	if (compatible) {
		GPIO_ALOGI("Device compatible: %s\n", compatible);
	} else {
		GPIO_ALOGE("Failed to get compatible property\n");
	}


	if (strcmp(compatible, "ti,tca9539") == 0) {
       info->gpio_count = GPIO_COUNT_TCA9539;
    } else if (strcmp(compatible, "ti,tca6408") == 0) {
        info->gpio_count = GPIO_COUNT_TCA6408;
    } else {
        GPIO_ALOGE("Unknown compatible: %s\n", compatible);
		ret = -EINVAL;
		goto err_info;
    }
	GPIO_ALOGD("info->gpio_count %d\n", info->gpio_count);
	if (info->gpio_count > MAX_BANK * BANK_SZ) {
		GPIO_ALOGE("Max support %d pins now\n", MAX_BANK * BANK_SZ);
		ret = -EINVAL;
		goto err_info;
	}

	info->bank_count = DIV_ROUND_UP(info->gpio_count, BANK_SZ);
	GPIO_ALOGD("info->bank_count %x\n", info->bank_count);
	if(np->parent == NULL) {
		GPIO_ALOGE("np->parent is null\n");
		ret = -ENODEV;
		goto err_info;
	}

	dev = osal_malloc(sizeof(struct i2c_dev));
	if(dev == NULL) {
		GPIO_ALOGE("i2c dev malloc failed.\n");
		ret = -ENOMEM;
		goto err_info;
	}
	// set i2c dev information
	dev->slave_addr = info->addr;
	dev->bus = of_alias_get_id(np->parent, "i2c");
	GPIO_ALOGD("info->dev->bus %x\n", dev->bus);

	ret = gpio_i2c_init(dev);
	info->dev = dev;

	ret = pca953x_read_regs(info, PCA953X_OUTPUT, info->reg_output);
	if (ret) {
		GPIO_ALOGE("Error reading output register\n");
		goto err_dev;
	}

	ret = pca953x_read_regs(info, PCA953X_DIRECTION, info->reg_direction);
	if (ret) {
		GPIO_ALOGE("Error reading direction register\n");
		goto err_dev;
	}

	snprintf(name, sizeof(name), "gpio@%x", info->addr);

	/* Clear the polarity registers to no invert */
	memset(val, 0, MAX_BANK);
	ret = pca953x_write_regs(info, PCA953X_INVERT, val);
	if (ret < 0) {
		dev_err(dev, "Error writing invert register\n");
		goto err_dev;
	}

	gpio_res = osal_malloc(sizeof(gpio_res_t));
	if (gpio_res == NULL) {
		GPIO_ALOGE("gpio_res malloc failed.\n");
		goto err_dev;
	}
	memset(gpio_res, 0, sizeof(gpio_res_t));
	gpio_res->gpio_nr = info->gpio_count;
	gpio_res->ops = &pca953x_ops;
	gpio_res->reserved = info;
	osal_spin_init(&gpio_res->bank_lock);
	osal_list_add(&gpio_res->list, &g_gpio_list);
	osal_atomic_set(&gpio_res->enable_cnt, 0);

	ret = pca953x_irq_init(gpio_res, np);
	if (ret) {
		GPIO_ALOGI("no pca953x irq init\n");
	}

	return 0;

err_dev:
	osal_free(dev);
err_info:
	osal_free(info);
	return ret;

}
int pca953x_release(gpio_res_t *gpio_res)
{
	struct pca953x_info *info = ((gpio_res_t *)gpio_res)->reserved;
	if(info->dev != NULL)
		free(info->dev);
	free(gpio_res->reserved);
	return 0;
}

// #define OF_953X(__nrgpio, __int) (ulong)(__nrgpio | PCA953X_TYPE | __int)
// #define OF_957X(__nrgpio, __int) (ulong)(__nrgpio | PCA957X_TYPE | __int)

// static const struct udevice_id pca953x_ids[] = {
// 	{ .compatible = "nxp,pca9505", .data = OF_953X(40, PCA_INT), },
// 	{ .compatible = "nxp,pca9534", .data = OF_953X(8, PCA_INT), },
// 	{ .compatible = "nxp,pca9535", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "nxp,pca9536", .data = OF_953X(4, 0), },
// 	{ .compatible = "nxp,pca9537", .data = OF_953X(4, PCA_INT), },
// 	{ .compatible = "nxp,pca9538", .data = OF_953X(8, PCA_INT), },
// 	{ .compatible = "nxp,pca9539", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "nxp,pca9554", .data = OF_953X(8, PCA_INT), },
// 	{ .compatible = "nxp,pca9555", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "nxp,pca9556", .data = OF_953X(8, 0), },
// 	{ .compatible = "nxp,pca9557", .data = OF_953X(8, 0), },
// 	{ .compatible = "nxp,pca9574", .data = OF_957X(8, PCA_INT), },
// 	{ .compatible = "nxp,pca9575", .data = OF_957X(16, PCA_INT), },
// 	{ .compatible = "nxp,pca9698", .data = OF_953X(40, 0), },

// 	{ .compatible = "maxim,max7310", .data = OF_953X(8, 0), },
// 	{ .compatible = "maxim,max7312", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "maxim,max7313", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "maxim,max7315", .data = OF_953X(8, PCA_INT), },

// 	{ .compatible = "ti,pca6107", .data = OF_953X(8, PCA_INT), },
// 	{ .compatible = "ti,tca6408", .data = OF_953X(8, PCA_INT), },
// 	{ .compatible = "ti,tca6416", .data = OF_953X(16, PCA_INT), },
// 	{ .compatible = "ti,tca6424", .data = OF_953X(24, PCA_INT), },
// 	{ .compatible = "ti,tca9539", .data = OF_953X(16, PCA_INT), },

// 	{ .compatible = "onsemi,pca9654", .data = OF_953X(8, PCA_INT), },

// 	{ .compatible = "exar,xra1202", .data = OF_953X(8, 0), },
// 	{ }
// };
