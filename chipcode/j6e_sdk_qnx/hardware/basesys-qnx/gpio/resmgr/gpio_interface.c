/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdlib.h>
#include "./gpio_resmgr.h"
#include <libgpio.h>
#include <sys/neutrino.h>

static struct gpio_reg io_regs[] = {
	[0] = {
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
	},
	[1] = {
		.dr = 0xc,
		.ddr = 0x10,
	},
	[2] = {
		.dr = 0x18,
		.ddr = 0x1c,
	},
	[3] = {
		.dr = 0x24,
		.ddr = 0x28,
	},
};


static uint32_t reg_bit_reg(gpio_res_t *gpio_res, uintptr_t reg, uint32_t bit)
{
	uint32_t value = 0;
	gpio_res_t *dev = gpio_res;

	pthread_spin_lock(&dev->bank_lock);
	value = readl(reg) >> bit & 0x1;
	pthread_spin_unlock(&dev->bank_lock);
	return value;
}

static void reg_bit_set(gpio_res_t *gpio_res, uintptr_t reg, uint32_t bit)
{
	uint32_t value = 0;
	gpio_res_t *dev = gpio_res;

	pthread_spin_lock(&dev->bank_lock);
	value = readl(reg);
	value |= (0x1 << bit); // The original bit can be changed to 1 whether it is 1 or 0
	writel(value, reg);
	pthread_spin_unlock(&dev->bank_lock);
}

static void reg_bit_clr(gpio_res_t *gpio_res, uintptr_t reg, uint32_t bit)
{
	uint32_t value = 0;
	gpio_res_t *dev = gpio_res;

	pthread_spin_lock(&dev->bank_lock);
	value = readl(reg);
	value &= ~(0x1 << bit);
	writel(value, reg);
	pthread_spin_unlock(&dev->bank_lock);
}

int32_t j6_gpio_request(void *gpio_res, uint32_t gpio, void *gpio_request_head)
{

	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	gpio_head_t *gpio_head = (gpio_head_t *)gpio_request_head;
	gpio_requested_t *gpio_request;

	gpio_request = (gpio_requested_t *)malloc(sizeof(gpio_requested_t));
	if (NULL == gpio_request) {
		GPIO_ALOGE("fail to malloc gpio node");
		return -ENOMEM;
	}
	memset(gpio_request, 0, sizeof(gpio_requested_t));

	pthread_spin_lock(&gpio_head->lock);

	if (dev->gpio_requested_flag[gpio] != 0) {
		pthread_spin_unlock(&gpio_head->lock);
		free(gpio_request);
		GPIO_ALOGE("The GPIO to be requested is in use.\n");
		return -EBUSY;
	}
	dev->gpio_requested_flag[gpio] = 1;
	dev->gpio = gpio;
	gpio_request->gpio = gpio;
	gpio_request->res = gpio_res;
	osal_list_add(&gpio_request->list, gpio_head->gpio_requested_head);
	pthread_spin_unlock(&gpio_head->lock);
	return EOK;
}

/*
 * return -EINVAL, @gpio is not requested or @gpio is requested by other module.
 */
int32_t j6_gpio_free(void *gpio_res, uint32_t gpio, void *gpio_request_head)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	gpio_head_t *gpio_head = (gpio_head_t *)gpio_request_head;
	gpio_requested_t *gpio_request, *n;

	pthread_spin_lock(&gpio_head->lock);
	// If the GPIO to be released is not requested, it is returned directly without iterating the list.
	// If it is currently requested, try to find it and release it if it can be found.
	if (dev->gpio_requested_flag[gpio] == 0) {
		pthread_spin_unlock(&gpio_head->lock);
		GPIO_ALOGE("The GPIO to be released has not been requested");
		return -ENODEV;
	}
	osal_list_for_each_entry_safe(gpio_request, n, gpio_head->gpio_requested_head, list) {
		if(gpio_request->res != NULL) {
			if (gpio_request->gpio == gpio) {
				osal_list_del(&gpio_request->list);
				dev->gpio_requested_flag[gpio] = 0;
				pthread_spin_unlock(&gpio_head->lock);
				free(gpio_request);
				gpio_request = NULL;
				return 0;
			}
		}
	}
	pthread_spin_unlock(&gpio_head->lock);
	GPIO_ALOGE("It is forbidden to release the GPIO requested by other module.\n");
	return -EBUSY;
}

int32_t j6_gpio_get_direction(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ddr;
	value = readl(regaddr);
	if (value & (0x1 << gpio)) {
		return 1;
	}
	return 0;
}

int32_t j6_gpio_get_value(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ext;
	value = readl(regaddr);

	if (value & (0x1 << gpio)) {
		return 1;
	}
	return 0;
}
int32_t j6_gpio_get_irq_mode(void *gpio_res, uint32_t gpio)
{
    uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
    int32_t level, polar, edge;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

    reg_intr_level = dev->base + io_regs[0].intr_level;
    reg_intr_polar =  dev->base + io_regs[0].intr_polar;
	reg_both_edge =  dev->base + io_regs[0].intr_bothedge;
    level = reg_bit_reg(dev, reg_intr_level, gpio);
    polar = reg_bit_reg(dev, reg_intr_polar, gpio);
    edge = reg_bit_reg(dev, reg_both_edge, gpio);

    if (level == 1 && edge == 1) {
        return IRQF_TRIGGER_BOTHEDGE;
    }
    if (level == 1 && edge == 0 && polar == 1) {
        return IRQF_TRIGGER_RISING;
    }
    if (level == 1 && edge == 0 && polar == 0) {
        return IRQF_TRIGGER_FALLING;
    }
    if (level == 0 && polar == 1) {
        return IRQF_TRIGGER_HIGH;
    }
    if (level == 0 && polar == 0) {
        return IRQF_TRIGGER_LOW;
    }
	return IRQF_TRIGGER_NONE;
}

int32_t j6_gpio_get_output_value(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].dr;
	value = readl(regaddr);

	if (value & (0x1 << gpio)) {
		return 1;
	}
	return 0;
}

int32_t j6_gpio_get_intr_enable(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].intr_en;
	value = readl(regaddr);

	if (value & (0x1 << gpio)) {
		return 1;
	}
	return 0;
}

static uint32_t j6_gpio_irq_status_all(void *gpio_res)
{
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].intr_status;
	return readl(regaddr);
}

int32_t j6_gpio_irq_status(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].intr_status;
	value = readl(regaddr);

	if (value & (0x1 << gpio)) {
		return 1;
	}
	return 0;
}

int32_t j6_gpio_set_value(void *gpio_res, uint32_t gpio, uint32_t val)
{
	uintptr_t regaddr = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	if (GPIO_IN == j6_gpio_get_direction(gpio_res, gpio)) {
		GPIO_ALOGE("The direction of GPIO is input, and it is forbidden to change the output value.");
		return -EACCES;
	}

	regaddr = dev->base + io_regs[0].dr;
	if (val == GPIO_LOW) {
		reg_bit_clr(dev, regaddr, gpio);
	} else {
		reg_bit_set(dev, regaddr, gpio);
	}
	return EOK;
}

int32_t j6_gpio_direction_input(void *gpio_res, uint32_t gpio)
{
	uintptr_t regaddr = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ddr;
	reg_bit_clr(dev, regaddr, gpio);
	return EOK;
}

int32_t j6_gpio_direction_output(void *gpio_res, uint32_t gpio, uint32_t val)
{
	uintptr_t regaddr = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ddr;
	reg_bit_set(dev, regaddr, gpio);

	regaddr = dev->base + io_regs[0].dr;
	if (val == GPIO_LOW) {
		reg_bit_clr(dev, regaddr, gpio);
	} else {
		reg_bit_set(dev, regaddr, gpio);
	}
	return EOK;
}

int32_t j6_gpio_intr_trigger_mode_cfg(void *gpio_res, uint32_t gpio, uint32_t val)
{

	uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;


	reg_intr_level = dev->base + io_regs[0].intr_level;
	reg_intr_polar = dev->base + io_regs[0].intr_polar;
	reg_both_edge = dev->base + io_regs[0].intr_bothedge;

	j6_gpio_direction_input(dev, gpio);

	if ((val & IRQF_TRIGGER_RISING) && (val & IRQF_TRIGGER_FALLING))  {
		reg_bit_set(dev, reg_intr_level, gpio);
		reg_bit_set(dev, reg_both_edge, gpio);
	} else if (val & IRQF_TRIGGER_RISING) {
		reg_bit_set(dev, reg_intr_level, gpio);
		reg_bit_clr(dev, reg_both_edge, gpio);
		reg_bit_set(dev, reg_intr_polar, gpio);
	} else if (val & IRQF_TRIGGER_FALLING) {
		reg_bit_set(dev, reg_intr_level, gpio);
		reg_bit_clr(dev, reg_both_edge, gpio);
		reg_bit_clr(dev, reg_intr_polar, gpio);
	}

	if (val & IRQF_TRIGGER_HIGH) {
		reg_bit_clr(dev, reg_intr_level, gpio);
		reg_bit_set(dev, reg_intr_polar, gpio);
	}

	if (val & IRQF_TRIGGER_LOW) {
		reg_bit_clr(dev, reg_intr_level, gpio);
		reg_bit_clr(dev, reg_intr_polar, gpio);
	}
	return EOK;
}

/*
 * @enable if 1, unmask interrupt and enable; if 0, disable interrupt
 */
int32_t j6_gpio_intr_enable(void *gpio_res, uint32_t gpio, uint32_t enable)
{
	uintptr_t reg_intr_mask = 0;
	uintptr_t reg_intr_en = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	reg_intr_mask = dev->base + io_regs[0].intr_mask;
	reg_intr_en = dev->base + io_regs[0].intr_en;
	if (1 == enable) {
		reg_bit_clr(dev, reg_intr_mask, gpio);
		reg_bit_set(dev, reg_intr_en, gpio);
	} else {
		reg_bit_clr(dev, reg_intr_en, gpio);
	}
	return EOK;
}

int32_t j6_gpio_intrnum_get(void *gpio_res, uint32_t gpio)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	return dev->irq;
}

int32_t j6_gpio_intr_clear_all(void *gpio_res)
{
	uintptr_t regaddr = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].eoi;
	writel(0xffffffffu, regaddr);
	return EOK;
}

int32_t j6_gpio_intr_clear(void *gpio_res, uint32_t gpio)
{
	uintptr_t regaddr = 0;

	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].eoi;
	reg_bit_set(dev, regaddr, gpio);
	return EOK;
}

int32_t j6_attach_connect(void *gpio_res, uint32_t gpio, uint32_t gpio_num)
{
	int32_t coid;
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	uint32_t msg;
	char name[16];

	if (-1 == ThreadCtl(_NTO_TCTL_IO, 0)) {
		GPIO_ALOGE("[%s]: ThreadCtl failed\n", __func__);
		return -EIO;
	}
	sprintf(name, "gpio%d_irq", gpio_num);
	coid = name_open(name, 0);
	if (coid == -1) {
		GPIO_ALOGE("Connect_Attach %s failed\n", name);
		return -EACCES;
	}
	GPIO_ALOGI("gpio attach %s success\n", name);
	dev->gpio_coid[gpio] = coid;
	msg = SELF_CHECK_RECEIVE;
	if (MsgSend(coid, &msg, sizeof(msg), &msg, sizeof(msg)) == -1) {
		GPIO_ALOGE("MsgSend failed\n");
		return -EIO;
	}

	if (msg != SELF_CHECK_REPLY) {
		GPIO_ALOGE("self check connect failed\n");
		return -EIO;
	}
	GPIO_ALOGI("self check %s success\n", name);
	return EOK;
}

static int32_t irq_wake_handler(void *gpio_res, uint32_t gpio)
{
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	int32_t num = 1;
	MsgSend(dev->gpio_coid[gpio], &num, sizeof(num), NULL, 0);
	return 0;
}

static irqreturn_t j6_gpio_irq_handler(int32_t irq, void *data)
{
	gpio_res_t *gpio_res = (gpio_res_t *)data;
	int32_t bit;
	DECLARE_BITMAP(value, MAX_LINE);
	child_irq_t *child_irq = NULL;

	*value = j6_gpio_irq_status_all(gpio_res);
	if (*value == 0)
		return IRQ_NONE;
	if(gpio_res->child_irq)
		child_irq = gpio_res->child_irq;
	for_each_set_bit(bit, value, gpio_res->gpio_nr) {
		if(child_irq) {
			if(child_irq->gpio_num == bit) {
				child_irq->handle(child_irq->data);
			}
		}
		irq_wake_handler(gpio_res, bit);

	}
	j6_gpio_intr_clear_all(gpio_res);
	return IRQ_HANDLED;
}

static gpio_ops_t j6_io_gpio_ops = {
	.get_direction = j6_gpio_get_direction,
	.get_value = j6_gpio_get_value,
	.get_output_value = j6_gpio_get_output_value,
	.set_value = j6_gpio_set_value,
	.direction_input = j6_gpio_direction_input,
	.direction_output = j6_gpio_direction_output,
	.intr_trigger_mode_cfg = j6_gpio_intr_trigger_mode_cfg,
	.intr_enable = j6_gpio_intr_enable,
	.intr_enable_get = j6_gpio_get_intr_enable,
	.intrnum_get = j6_gpio_intrnum_get,
	.intr_mode_get =j6_gpio_get_irq_mode,
	.request = j6_gpio_request,
	.free = j6_gpio_free,
};

int gpio_probe(struct platform_device *pdev)
{
	struct device_node *np, *sub_np;
	struct device *dev;
	np = pdev->dev.of_node;
	dev = &pdev->dev;
	gpio_res_t *gpio_res;
	struct resource *res;
	uint32_t reset = 0;
	int ret;

	gpio_res = osal_malloc(sizeof(gpio_res_t));
	if (gpio_res == NULL) {
		GPIO_ALOGE("gpio_res malloc failed.\n");
		return -ENOMEM;
	}
	memset(gpio_res, 0, sizeof(gpio_res_t));
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		GPIO_ALOGE("Can't get gpio resource error\n");
		ret = -ENODEV;
		goto error;
	}
	GPIO_ALOGI("gpio_res->pbase %lx\n", res->start);
	gpio_res->base = (uint64_t)devm_ioremap_resource(dev, res);
	if (gpio_res->base == 0) {
		GPIO_ALOGE("Can't get gpio resource failed\n");
		ret = gpio_res->base;
		goto error;
	}
	sub_np = np->child;
	if (!sub_np) {
        GPIO_ALOGE("Failed to find gpio-controller node\n");
        ret = -ENODEV;
		goto error;
    }

	ret = of_property_read_u32(sub_np, "snps,nr-gpios", &gpio_res->gpio_nr);
    if (ret) {
        GPIO_ALOGE("Failed to read snps,nr-gpios property\n");
		goto error;
    }

	gpio_res->irq= irq_of_parse_and_map(sub_np, 0);
	if (gpio_res->irq <= 0u) {
		GPIO_ALOGE("Can't find gpio irq\n");
		ret = -EFAULT;
		goto error;
	}
	dev_set_drvdata(dev, gpio_res);
	ret = qnx_drv_start_irqthread(gpio_res->irq, sub_np->name, j6_gpio_irq_handler, gpio_res);
	if (ret != 0) {
		GPIO_ALOGE("unable to request IRQ %d\n", gpio_res->irq);
		goto error;
	}

	sub_np = sub_np->child;
	if (sub_np) {
		ret = of_property_read_u32(sub_np, "gpios", &reset);
		if (ret) {
			GPIO_ALOGE("Failed to read gpios property\n");
			goto error;
		}
		GPIO_ALOGI("reset %d\n", reset);
    }
	GPIO_ALOGI("gpio_res->base %x\n", gpio_res->base);
	GPIO_ALOGI("gpio_res->gpio_nr %x\n", gpio_res->gpio_nr);
	GPIO_ALOGI("gpio_res->irq %x\n", gpio_res->irq);

	gpio_res->ops = &j6_io_gpio_ops;
	osal_spin_init(&gpio_res->bank_lock);
	osal_list_add(&gpio_res->list, &g_gpio_list);

	gpio_res->ops->direction_output(gpio_res, reset, 1);
	return 0;
error:
	free(gpio_res);
	return ret;
}

