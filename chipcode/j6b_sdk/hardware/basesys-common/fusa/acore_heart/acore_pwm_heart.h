#ifndef _ACORE_PWM_HEART_H_
#define _ACORE_PWM_HEART_H_

#include <linux/of_gpio.h>
#include <linux/property.h>
#include <linux/pwm.h>
#include <linux/hrtimer.h>

struct gpio_pwm_data {
	struct hrtimer timer;
	struct gpio_desc *gpiod;
	bool polarity;
	bool pin_on;
	int on_time;
	int off_time;
	bool run;
	int period;
	unsigned long prev_jiffies;
	atomic_t pwm_loss_cnt;
};

struct gpio_pwm_chip {
	struct pwm_chip chip;
};
#define ACORE_PWM_HEART_ID 999

#endif