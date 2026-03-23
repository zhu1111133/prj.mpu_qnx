/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdlib.h>
#include "gpio_resmgr.h"
#include <libgpio.h>
#include <sys/neutrino.h>
#include "gpio_interface.h"
#include "hobot_diag.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t irq_index = 0;

static struct gpio_reg io_regs[4] = {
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
	value = readl(reg) >> bit & 0x1U;
	pthread_spin_unlock(&dev->bank_lock);
	return value;
}

static void reg_bit_set(gpio_res_t *gpio_res, uintptr_t reg, uint32_t bit)
{
	uint32_t value = 0;
	gpio_res_t *dev = gpio_res;

	pthread_spin_lock(&dev->bank_lock);
	value = readl(reg);
	value |= ((uint32_t)0x1U << bit); // The original bit can be changed to 1 whether it is 1 or 0
	writel(value, reg);
	pthread_spin_unlock(&dev->bank_lock);
}

static void reg_bit_clr(gpio_res_t *gpio_res, uintptr_t reg, uint32_t bit)
{
	uint32_t value = 0;
	gpio_res_t *dev = gpio_res;

	pthread_spin_lock(&dev->bank_lock);
	value = readl(reg);
	value &= (~((uint32_t)0x1U << bit));
	writel(value, reg);
	pthread_spin_unlock(&dev->bank_lock);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t j6_gpio_request(void *gpio_res, uint32_t gpio, void *gpio_request_head)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_head_t *gpio_head = (gpio_head_t *)gpio_request_head;
	gpio_requested_t *gpio_request_partial;

	pthread_spin_lock(&gpio_head->lock);
	if(dev->gpio_requested_flag[gpio] == 0u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
		gpio_request_partial = (gpio_requested_t *)malloc(sizeof(gpio_requested_t));
		if (NULL == gpio_request_partial) {
			pthread_spin_unlock(&gpio_head->lock);
			GPIO_ALOGE("fail to malloc gpio node");
			return -ENOMEM;
		}
		memset(gpio_request_partial, 0, sizeof(gpio_requested_t));
		dev->gpio_requested_flag[gpio]++;
		dev->gpio = gpio;
		gpio_request_partial->gpio = gpio;
		gpio_request_partial->res = dev;
		osal_list_add(&gpio_request_partial->list, gpio_head->gpio_requested_head);
		pthread_spin_unlock(&gpio_head->lock);
		return EOK;
	} else if (dev->gpio_requested_flag[gpio] > 0U) {
		dev->gpio_requested_flag[gpio]++;
		pthread_spin_unlock(&gpio_head->lock);
		GPIO_ALOGI("The GPIO have been requested.\n");
		return -EBUSY;
    } else {
		GPIO_ALOGE("Gpio request flag < 0\n");
		pthread_spin_unlock(&gpio_head->lock);
		return -EFAULT;
    }
}

/*
 * return -EINVAL, @gpio is not requested or @gpio is requested by other module.
 */
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
int32_t j6_gpio_free(void *gpio_res, uint32_t gpio, void *gpio_request_head)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_head_t *gpio_head = (gpio_head_t *)gpio_request_head;
	gpio_requested_t *gpio_request_partial, *n;

	pthread_spin_lock(&gpio_head->lock);
	// If the GPIO to be released is not requested, it is returned directly without iterating the list.
	// If it is currently requested, try to find it and release it if it can be found.
	if (dev->gpio_requested_flag[gpio] == 0U) {
		pthread_spin_unlock(&gpio_head->lock);
		GPIO_ALOGI("The GPIO have been free.\n");
		return -ENODEV;
	}
	dev->gpio_requested_flag[gpio]--;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (dev->gpio_requested_flag[gpio] == 0U) {
		osal_list_for_each_entry_safe(gpio_request_partial, n, gpio_head->gpio_requested_head, list) {
			if(gpio_request_partial->res != NULL) {
				if (gpio_request_partial->gpio == gpio) {
					osal_list_del(&gpio_request_partial->list);
					pthread_spin_unlock(&gpio_head->lock);
					//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(gpio_request_partial);
					gpio_request_partial = NULL;
					return EOK;
				}
			}
		}
	} else {
		pthread_spin_unlock(&gpio_head->lock);
		return -ENODEV;
	}
	pthread_spin_unlock(&gpio_head->lock);
	GPIO_ALOGI("it shouldn't reach here.\n");
	return -ENODEV;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_get_direction(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ddr;
	value = readl(regaddr);
	if (value & ((uint32_t)0x1U << gpio)) {
		return 1;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_get_value(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].ext;
	value = readl(regaddr);

	if (value & ((uint32_t)0x1U << gpio)) {
		return 1;
	}
	return 0;
}


static int32_t j6_gpio_get_irq_mode(void *gpio_res, uint32_t gpio)
{
    uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
    int32_t level, polar, edge;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	uint32_t bothedge = IRQF_TRIGGER_BOTHEDGE;

    reg_intr_level = dev->base + io_regs[0].intr_level;
    reg_intr_polar =  dev->base + io_regs[0].intr_polar;
	reg_both_edge =  dev->base + io_regs[0].intr_bothedge;
    level = (int)reg_bit_reg(dev, reg_intr_level, gpio);
    polar = (int)reg_bit_reg(dev, reg_intr_polar, gpio);
    edge = (int)reg_bit_reg(dev, reg_both_edge, gpio);

    if (level == 1 && edge == 1) {
        return (int)bothedge;
    }
    if (level == 1 && edge == 0 && polar == 1) {
        return (int)IRQF_TRIGGER_RISING;
    }
    if (level == 1 && edge == 0 && polar == 0) {
        return (int)IRQF_TRIGGER_FALLING;
    }
    if (level == 0 && polar == 1) {
        return (int)IRQF_TRIGGER_HIGH;
    }
    if (level == 0 && polar == 0) {
        return (int)IRQF_TRIGGER_LOW;
    }
	return (int)IRQF_TRIGGER_NONE;
}


static int32_t j6_gpio_get_output_value(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].dr;
	value = readl(regaddr);

	if (value & ((uint32_t)0x1U << gpio)) {
		return 1;
	}
	return 0;
}

static int32_t j6_gpio_get_intr_enable(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = dev->base + io_regs[0].intr_en;
	value = readl(regaddr);

	if (value & ((uint32_t)0x1U << gpio)) {
		return 1;
	}
	return 0;
}

static uint32_t j6_gpio_irq_status_all(void *gpio_res)
{
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_status;
	return readl(regaddr);
}

int32_t j6_gpio_irq_status(void *gpio_res, uint32_t gpio)
{
	uint32_t value = 0;
	uintptr_t regaddr = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_status;
	value = readl(regaddr);

	if (value & ((uint32_t)0x1U << gpio)) {
		return 1;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_set_value(void *gpio_res, uint32_t gpio, uint32_t val)
{
	uintptr_t regaddr = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	if (GPIO_IN == (gpio_direction_t)j6_gpio_get_direction(gpio_res, gpio)) {
		GPIO_ALOGE("The direction of GPIO is input, and it is forbidden to change the output value.");
		return -EACCES;
	}

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].dr;
	if (val == (unsigned int)GPIO_LOW) {
		reg_bit_clr(dev, regaddr, gpio);
	} else {
		reg_bit_set(dev, regaddr, gpio);
	}
	return EOK;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_direction_input(void *gpio_res, uint32_t gpio)
{
	uintptr_t regaddr = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].ddr;
	reg_bit_clr(dev, regaddr, gpio);
	return EOK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_direction_output(void *gpio_res, uint32_t gpio, uint32_t val)
{
	uintptr_t regaddr = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].ddr;
	reg_bit_set(dev, regaddr, gpio);

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].dr;
	if (val == (unsigned int)GPIO_LOW) {
		reg_bit_clr(dev, regaddr, gpio);
	} else {
		reg_bit_set(dev, regaddr, gpio);
	}
	return EOK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_intr_trigger_mode_cfg(void *gpio_res, uint32_t gpio, uint32_t val)
{

	uintptr_t reg_intr_level = 0;
	uintptr_t reg_intr_polar = 0;
	uintptr_t reg_both_edge = 0;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;


	reg_intr_level = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_level;
	reg_intr_polar = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_polar;
	reg_both_edge = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_bothedge;

	j6_gpio_direction_input(dev, gpio);

	if (((val & IRQF_TRIGGER_RISING) != 0U) && ((val & IRQF_TRIGGER_FALLING) != 0U))  {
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
	} else {
		GPIO_ALOGI("Do nothing\n");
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_intr_enable(void *gpio_res, uint32_t gpio, uint32_t enable)
{
	uintptr_t reg_intr_mask = 0;
	uintptr_t reg_intr_en = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	reg_intr_mask = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_mask;
	reg_intr_en = (unsigned long)dev->base + (unsigned long)io_regs[0].intr_en;
	if (enable == 1U) {
		reg_bit_clr(dev, reg_intr_mask, gpio);
		reg_bit_set(dev, reg_intr_en, gpio);
	} else {
		reg_bit_clr(dev, reg_intr_en, gpio);
	}
	return EOK;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t j6_gpio_intrnum_get(void *gpio_res, uint32_t gpio)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	return (int)dev->irq;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t j6_gpio_intr_clear_all(void *gpio_res)
{
	uintptr_t regaddr = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].eoi;
	writel(0xffffffffu, regaddr);
	return EOK;
}


int32_t j6_gpio_intr_clear(void *gpio_res, uint32_t gpio)
{
	uintptr_t regaddr = 0;

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;

	regaddr = (unsigned long)dev->base + (unsigned long)io_regs[0].eoi;
	reg_bit_set(dev, regaddr, gpio);
	return EOK;
}


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t j6_attach_connect(void *gpio_res, uint32_t gpio, uint32_t gpio_num, uint32_t index, gpio_file_t *gpio_file)
{
	int32_t coid;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	gpio_cdev_t *gpio_cdev = (gpio_cdev_t *)gpio_file->cdev;
	uint32_t msg;
	char name[MAX_NAME_LEN];
	gpio_irq_t *gpio_irq_p;

	if (-1 == ThreadCtl(_NTO_TCTL_IO, NULL)) {
		GPIO_ALOGE("[%s]: ThreadCtl failed\n", __func__);
		return -EIO;
	}
	(void)sprintf(name, "gpio%d_%d_irq", gpio_num, index);
	coid = name_open(name, 0);
	if (coid == -1) {
		GPIO_ALOGE("Connect_Attach %s failed\n", name);
		return -EACCES;
	}
	GPIO_ALOGI("gpio attach %s success\n", name);
	dev->gpio_coid[gpio][index] = coid;
	msg = SELF_CHECK_RECEIVE;
	if (MsgSend(coid, &msg, sizeof(msg), &msg, sizeof(msg)) == -1) {
		GPIO_ALOGE("MsgSend failed\n");
		return -EIO;
	}

	if (msg != (unsigned int)SELF_CHECK_REPLY) {
		GPIO_ALOGE("self check connect failed\n");
		return -EIO;
	}
	GPIO_ALOGI("self check %s success\n", name);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## SYSSW_V_21.3_01
	gpio_irq_p = (gpio_irq_t *)malloc(sizeof(gpio_irq_t));
	if (NULL == gpio_irq_p) {
		GPIO_ALOGE("fail to malloc gpio node");
		return -ENOMEM;
	}
	memset(gpio_irq_p, 0, sizeof(gpio_irq_t));
	gpio_irq_p->res = dev;
	gpio_irq_p->index = index;
	gpio_irq_p->gpio_num = gpio;
	osal_mutex_lock(&gpio_cdev->irq_list_lock);
	osal_list_add_tail(&gpio_irq_p->list, &gpio_cdev->irq_list_h);
	osal_mutex_unlock(&gpio_cdev->irq_list_lock);
	return EOK;
}


int32_t j6_attach_disconnect(void *gpio_res, uint32_t gpio, uint32_t index, gpio_file_t *gpio_file)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	gpio_cdev_t *gpio_cdev = (gpio_cdev_t *)gpio_file->cdev;
	gpio_irq_t *gpio_irq, *gpio_irq_next;
	int32_t i;
	if (dev->gpio_coid[gpio][index] > 0) {
		name_close(dev->gpio_coid[gpio][index]);
		dev->gpio_coid[gpio][index] = -1;
	}
	osal_mutex_lock(&gpio_cdev->irq_list_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry_safe(gpio_irq, gpio_irq_next, &gpio_cdev->irq_list_h, list) {
		if (gpio_irq->gpio_num == gpio && gpio_irq->index == index) {
			osal_list_del(&gpio_irq->list);

			for (i = 0; i < MAX_RETRIES; i++) {
				if (gpio_irq->res->gpio_coid[gpio_irq->gpio_num][i] > 0) {
					break;
				}
			}
			if (i == MAX_RETRIES) {
				GPIO_ALOGI("close gpio_request->gpio %d\n",gpio_irq->gpio_num);
				gpio_irq->res->ops->intr_enable(gpio_irq->res, gpio_irq->gpio_num, INTR_DISABLE);
			}
			break;
		}

	}
	osal_mutex_unlock(&gpio_cdev->irq_list_lock);
	return EOK;
}


static int32_t irq_wake_handler(void *gpio_res, uint32_t gpio)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *dev = (gpio_res_t *)gpio_res;
	int32_t num = 1;
	for (int i = 0; i < MAX_RETRIES; i++)
	{
		if (dev->gpio_coid[gpio][i] > 0) {
			MsgSend(dev->gpio_coid[gpio][i], &num, sizeof(num), NULL, 0);
		}
	}

	return 0;
}

static irqreturn_t j6_gpio_irq_handler(int32_t irq, void *data)
{

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	gpio_res_t *gpio_res = (gpio_res_t *)data;
	int32_t bit;
	DECLARE_BITMAP(value, MAX_LINE);
	child_irq_t *child_irq = NULL;

	*value = j6_gpio_irq_status_all(gpio_res);
	if (*value == 0U) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)diag_send_event_software(ModuleId_Gpio0 + gpio_res->index, EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
		return IRQ_NONE;
	}

	if(gpio_res->child_irq != NULL)
		child_irq = gpio_res->child_irq;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	for_each_set_bit(bit, value, (int)gpio_res->gpio_nr) {
		if(child_irq != NULL) {
			if(child_irq->gpio_num == bit) {
				child_irq->handle(child_irq->data);
			}
		}
		irq_wake_handler(gpio_res, (unsigned int)bit);

	}
	j6_gpio_intr_clear_all(gpio_res);
	return IRQ_HANDLED;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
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

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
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

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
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
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
	}
	gpio_res->index = irq_index;
	irq_index = (irq_index + 1U) % 4U;
	GPIO_ALOGI("gpio_res->pbase %lx\n", res->start);
//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	gpio_res->base = (uintptr_t)devm_ioremap_resource(dev, res);
	if (gpio_res->base == 0U) {
		GPIO_ALOGE("Can't get gpio resource failed\n");
		ret = -EIO;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
	}
	sub_np = np->child;
	if (sub_np == NULL) {
        GPIO_ALOGE("Failed to find gpio-controller node\n");
        ret = -ENODEV;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
    }

	ret = of_property_read_u32(sub_np, "snps,nr-gpios", &gpio_res->gpio_nr);
    if (ret) {
        GPIO_ALOGE("Failed to read snps,nr-gpios property\n");
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
    }

	gpio_res->irq= irq_of_parse_and_map(sub_np, 0);
	if (gpio_res->irq <= 0u) {
		GPIO_ALOGE("Can't find gpio irq\n");
		ret = -EFAULT;
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
	}
	dev_set_drvdata(dev, gpio_res);
	ret = qnx_drv_start_irqthread(gpio_res->irq, sub_np->name, j6_gpio_irq_handler, gpio_res);
	if (ret != 0) {
		GPIO_ALOGE("unable to request IRQ %d\n", gpio_res->irq);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto error;
	}

	gpio_res->ops = &j6_io_gpio_ops;
	osal_spin_init(&gpio_res->bank_lock);
	osal_list_add(&gpio_res->list, &g_gpio_list);
	sub_np = sub_np->child;
	if (sub_np != NULL) {
		ret = of_property_read_u32(sub_np, "gpios", &reset);
		if (ret) {
			GPIO_ALOGE("Failed to read gpios property\n");
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto error;
		}
		GPIO_ALOGI("reset %d\n", reset);
		gpio_res->ops->direction_output(gpio_res, reset, 1);

    }
	GPIO_ALOGI("gpio_res->base %lx\n", (uintptr_t)gpio_res->base);
	GPIO_ALOGI("gpio_res->gpio_nr %x\n", gpio_res->gpio_nr);
	GPIO_ALOGI("gpio_res->irq %x\n", gpio_res->irq);
	GPIO_ALOGI("gpio_res->index %d\n", gpio_res->index);

	return 0;
error:
//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(gpio_res);
	return ret;
}

