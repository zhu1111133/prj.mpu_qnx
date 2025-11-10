/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */


#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/gpio/consumer.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/property.h>
#include <linux/pwm.h>
#include <linux/errno.h>
#include <linux/err.h>
#include <linux/device.h>
#include <linux/hrtimer.h>
#include <linux/ktime.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/sched/clock.h>
#include "acore_pwm_heart.h"

#define DRV_NAME "hobot,pwm-gpio"

static unsigned int flag_pwm_on = 1;
static unsigned int flag_pwm_off = 1;
static atomic_t g_acore_hardlockup_flag;  // WDT use to notify diag hang up

#define ACORE_HARDLOCKUP_FLAG 1
#define ACORE_NO_HARDLOCKUP_FLAG 0
void pwm_hardlockup_notice(void)
{
	atomic_set(&g_acore_hardlockup_flag, ACORE_HARDLOCKUP_FLAG);
}

static void gpio_pwm_off(struct gpio_pwm_data *gpio_data)
{
    gpiod_set_value_cansleep(gpio_data->gpiod, gpio_data->polarity ? 0 : 1);
    if (flag_pwm_off)
    {
        pr_warn("It's the first time that PWM is pulled down\n");
        flag_pwm_off = 0;
    }
}

static void gpio_pwm_on(struct gpio_pwm_data *gpio_data)
{
    static u64 ts;
    u64 now_ns;
    u64 diff_ns;

    gpiod_set_value_cansleep(gpio_data->gpiod, gpio_data->polarity ? 1 : 0);
    if (flag_pwm_on)
    {
        pr_warn("It's the first time that PWM is pulled up\n");
        flag_pwm_on = 0;
    }
    now_ns = local_clock();
    diff_ns = now_ns - ts;
    ts = now_ns;
    if (((diff_ns >> 20) > 25))
        pr_err("PWM>25ms: %lldms\n", diff_ns >> 20);

    if (((diff_ns >> 20) < 15))
        pr_err("PWM<15ms: %lldms\n", diff_ns >> 20);
}

enum hrtimer_restart gpio_pwm_timer(struct hrtimer *timer)
{
	struct gpio_pwm_data *gpio_data = container_of(timer,
						      struct gpio_pwm_data,
						      timer);
    if (!gpio_data->run) {
		gpio_pwm_off(gpio_data);
		gpio_data->pin_on = false;
		return HRTIMER_NORESTART;
	}

	if (atomic_read(&g_acore_hardlockup_flag) == ACORE_HARDLOCKUP_FLAG) {
		pr_err("[%s, %d] WDT find hardlockup! Now don't to write heartbeat!\n",
			__func__, __LINE__);
		gpio_pwm_off(gpio_data);
		gpio_data->pin_on = false;
		return HRTIMER_NORESTART;
	}

	if (!gpio_data->pin_on) {
		hrtimer_forward_now(&gpio_data->timer,
				    ns_to_ktime(gpio_data->on_time));
		gpio_pwm_on(gpio_data);
		gpio_data->pin_on = true;
	} else {
		hrtimer_forward_now(&gpio_data->timer,
				    ns_to_ktime(gpio_data->off_time));
		gpio_pwm_off(gpio_data);
		gpio_data->pin_on = false;
	}

	if (time_is_before_eq_jiffies(
		gpio_data->prev_jiffies + nsecs_to_jiffies(gpio_data->period))) {
		atomic_inc(&gpio_data->pwm_loss_cnt);
	}
	gpio_data->prev_jiffies = jiffies;

	return HRTIMER_RESTART;
}

static int gpio_pwm_config(struct pwm_chip *chip, struct pwm_device *pwm,
			    int duty_ns, int period_ns)
{
	struct gpio_pwm_data *gpio_data = pwm_get_chip_data(pwm);

	gpio_data->period = period_ns;
	gpio_data->on_time = duty_ns;
	gpio_data->off_time = period_ns - duty_ns;

	return 0;
}

static int gpio_pwm_set_polarity(struct pwm_chip *chip, struct pwm_device *pwm,
				 enum pwm_polarity polarity)
{
	struct gpio_pwm_data *gpio_data = pwm_get_chip_data(pwm);

	gpio_data->polarity = (polarity != PWM_POLARITY_NORMAL) ? true : false;

	return 0;
}

static int gpio_pwm_enable(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct gpio_pwm_data *gpio_data = pwm_get_chip_data(pwm);

	if (gpio_data->run)
		return -EBUSY;
	if (atomic_read(&g_acore_hardlockup_flag) == ACORE_HARDLOCKUP_FLAG) {
        pr_warn("watchdog find acore hardlockup!\n");
		return -2;
	}
	atomic_set(&g_acore_hardlockup_flag, ACORE_NO_HARDLOCKUP_FLAG);
	gpio_data->run = true;
	gpio_data->prev_jiffies = jiffies;
	if (gpio_data->off_time) {
		hrtimer_start(&gpio_data->timer, ktime_set(0, 0),
			      HRTIMER_MODE_REL_PINNED_HARD);
	} else {
		if (gpio_data->on_time)
			gpio_pwm_on(gpio_data);
		else
			gpio_pwm_off(gpio_data);
	}

	return 0;
}

static void gpio_pwm_disable(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct gpio_pwm_data *gpio_data = pwm_get_chip_data(pwm);

	gpio_data->run = false;
	atomic_set(&gpio_data->pwm_loss_cnt, 0);
	if (!gpio_data->off_time)
		gpio_pwm_off(gpio_data);
	hrtimer_cancel(&gpio_data->timer);
}

static ssize_t loss_cnt_show(struct device *dev,
		               struct device_attribute *attr, char *buf)
{
	struct gpio_pwm_chip *gpio_chip = dev_get_drvdata(dev);
	struct gpio_pwm_data *gpio_data;
	int loss_cnt;

	/* default only use index 0 */
	gpio_data = pwm_get_chip_data(&gpio_chip->chip.pwms[0]);
	loss_cnt = atomic_read(&gpio_data->pwm_loss_cnt);

	/* read clear */
	atomic_set(&gpio_data->pwm_loss_cnt, 0);

	return sprintf(buf, "%d\n", loss_cnt);//NOLINT
}

static DEVICE_ATTR(pwm_loss_cnt, 0664, loss_cnt_show, NULL);

static const struct pwm_ops gpio_pwm_ops = {
	.config = gpio_pwm_config,
	.set_polarity = gpio_pwm_set_polarity,
	.enable = gpio_pwm_enable,
	.disable = gpio_pwm_disable,
	.owner = THIS_MODULE,
};

static int gpio_pwm_probe(struct platform_device *pdev)
{
	int ret;
	struct gpio_pwm_chip *gpio_chip;
	int npwm, i;
	int hrtimer = 0;

	npwm = of_gpio_named_count(pdev->dev.of_node, "pwm-gpios");
	if (npwm < 1)
		return -ENODEV;

	gpio_chip = devm_kzalloc(&pdev->dev, sizeof(*gpio_chip), GFP_KERNEL);
	if (!gpio_chip)
		return -ENOMEM;

	gpio_chip->chip.dev = &pdev->dev;
	gpio_chip->chip.ops = &gpio_pwm_ops;
	gpio_chip->chip.base = ACORE_PWM_HEART_ID;
	gpio_chip->chip.npwm = npwm;
	gpio_chip->chip.of_xlate = of_pwm_xlate_with_flags;
	gpio_chip->chip.of_pwm_n_cells = 3;
	/* gpio_chip->chip.can_sleep = true; */

	ret = pwmchip_add(&gpio_chip->chip);
	if (ret < 0) {
		dev_err(&pdev->dev, "failed to add PWM chip: %d\n", ret);
		return ret;
	}

	for (i = 0; i < npwm; i++) {
		struct gpio_desc *gpiod;
		struct gpio_pwm_data *gpio_data;

		gpiod = devm_gpiod_get_index(&pdev->dev, "pwm", i,
					     GPIOD_OUT_LOW);
		if (IS_ERR(gpiod)) {
			int error;

			error = PTR_ERR(gpiod);
			if (error != -EPROBE_DEFER)
				dev_err(&pdev->dev,
					"failed to get gpio flags, error: %d\n",
					error);
			return error;
		}

		gpio_data = devm_kzalloc(&pdev->dev, sizeof(*gpio_data),
					 GFP_KERNEL);

		hrtimer_init(&gpio_data->timer,
			     CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED_HARD);
		gpio_data->timer.function = &gpio_pwm_timer;
		gpio_data->gpiod = gpiod;
		gpio_data->pin_on = false;
		gpio_data->run = false;
		atomic_set(&gpio_data->pwm_loss_cnt, 0);

		if (hrtimer_is_hres_active(&gpio_data->timer))
			hrtimer++;

		pwm_set_chip_data(&gpio_chip->chip.pwms[i], gpio_data);
	}
	if (!hrtimer) {
		dev_warn(&pdev->dev, "unable to use High-Resolution timer,");
		dev_warn(&pdev->dev, "%s is restricted to low resolution.", DRV_NAME);
	}

	ret = sysfs_create_file(&pdev->dev.kobj, &dev_attr_pwm_loss_cnt.attr);
	if (ret) {
		dev_warn(&pdev->dev, "sysfs create file error\n");
	}

	platform_set_drvdata(pdev, gpio_chip);

	dev_info(&pdev->dev, "%d gpio pwms loaded\n", npwm);

	return 0;
}

static int gpio_pwm_remove(struct platform_device *pdev)
{
	struct gpio_pwm_chip *gpio_chip;
	int i;

	gpio_chip = platform_get_drvdata(pdev);
	for (i = 0; i < gpio_chip->chip.npwm; i++) {
		struct gpio_pwm_data *gpio_data;
		gpio_data = pwm_get_chip_data(&gpio_chip->chip.pwms[i]);
		hrtimer_cancel(&gpio_data->timer);
	}

	return pwmchip_remove(&gpio_chip->chip);
}

static const struct of_device_id gpio_pwm_of_match[] = {
	{ .compatible = DRV_NAME, },
	{/* sentinel */},
};
MODULE_DEVICE_TABLE(of, gpio_pwm_of_match);

static struct platform_driver gpio_pwm_driver = {
	.probe = gpio_pwm_probe,
	.remove = gpio_pwm_remove,
	.driver = {
		.name = DRV_NAME,
		.of_match_table = of_match_ptr(gpio_pwm_of_match),
	},
};
module_platform_driver(gpio_pwm_driver);
MODULE_AUTHOR("zhe01.zhang@horizon.ai");
MODULE_DESCRIPTION("Generic GPIO bit-banged PWM driver");
MODULE_LICENSE("GPL");
