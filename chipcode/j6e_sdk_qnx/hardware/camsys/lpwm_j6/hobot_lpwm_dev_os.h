
#ifndef LPWM_DEV_OS_H
#define LPWM_DEV_OS_H

#ifdef __linux__
#include <linux/pwm.h>
#endif

struct osctx {
#ifdef __linux__
	struct pwm_chip		chip;			/**< Struct of pwm chip dev */
	struct clk		*lpwm_clk;			/**< Pointer of lpwm clock */
	struct pinctrl		*lpwm_pinctrl;		/**< Pointer of pinctrl */
	struct pinctrl_state	*pins_default;		/**< Pointer of pinctrl state */
	struct lpwm_chip_cdev	*lpwm_cdev;		/**< Pointer of char dev */
#else
	struct lpwm_chip_cdev	*lpwm_cdev;		/**< Pointer of char dev */
    uint32_t unused;
#endif
};

#endif
