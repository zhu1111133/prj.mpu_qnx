/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef SRC_HBRE_LIBGPIO_PUBLIC_LIBGPIO_J5_H_
#define SRC_HBRE_LIBGPIO_PUBLIC_LIBGPIO_J5_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
/**
 * gpio_get_direction() - get @gpio direction
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 * @return: success see gpio_direction_t in this document
 */
int32_t gpio_get_direction(uint32_t gpio);

/**
 * gpio_get_value() - get @gpio value
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 * @return: success see gpio_value_t in this document
 */
int32_t gpio_get_value(uint32_t gpio);

/**
 * gpio_set_value() - set @gpio value
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio direction is input, return -EACCES
 *         If the @gpio is invalid, return -EINVAL
 * @return: success 0
 */
int32_t gpio_set_value(uint32_t gpio, int32_t value);

/**
 * gpio_direction_input() - set @gpio direction as input
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 * @return: success 0
 */
int32_t gpio_direction_input(uint32_t gpio);

/**
 * gpio_direction_output() - set @gpio output @value
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio's number or @value is invalid, return -EINVAL
 * @return: success 0
 */
int32_t gpio_direction_output(uint32_t gpio, int32_t value);

/**
 * gpio_config_intr_trigger_mode() - Set interrupt trigger mode
 * @gpio: gpio number, legal value: PORT0_A_0 ~ PORT0_A_31 and PORT1_A_0 ~ PORT1_A_31
 * @mode: see gpio_intr_trig_mode_t in this document
 *
 * @return: fail <0
 *         If the @gpio's number or @mode is invalid, return -EINVAL
 * @return: success 0
 */
int32_t gpio_config_intr_trigger_mode(uint32_t gpio, int32_t mode);

/**
 * gpio_enable_intr() - enable interrupt
 * @gpio: gpio number, legal value: PORT0_A_0 ~ PORT0_A_31 and PORT1_A_0 ~ PORT1_A_31
 * @enable_flag: enable flag, see gpio_intr_enable_flag_t in this document
 *
 * @return: fail <0
 *         If the @gpio or @enable_flag is invalid, return -EINVAL
 * @return: success 0
 */
int32_t gpio_enable_intr(uint32_t gpio, uint32_t enable_flag);

/**
 * gpio_to_irq() - get gpio's interrupt number
 * @gpio: gpio number, legal value: PORT0_A_0 ~ PORT0_A_31 and PORT1_A_0 ~ PORT1_A_31
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 * @return: success
 *         see gpio_intr_number_t in this document
 */
int32_t gpio_to_irq(uint32_t gpio);

/**
 * gpio_request() - request a gpio
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 *         If the @gpio to be requested is already requested by other module, return -EBUSY
 * @return: success 0
 */
int32_t gpio_request(uint32_t gpio);

/**
 * gpio_free() - release a gpio
 * @gpio: gpio number, see gpio_number_t in this document
 *
 * @return: fail <0
 *         If the @gpio is invalid, return -EINVAL
 *         If the @gpio to be released is not requested, return -ENODEV
 *         If the @gpio to be released is requested by other module, return -EBUSY
 * @return: success 0
 */
int32_t gpio_free(uint32_t gpio);

int32_t gpio_clear_interrupt(uint32_t gpio);

int32_t gpio_irq_status(uint32_t gpio);

int32_t gpio_irq_register(uint32_t gpio_num, int mode, void (*handle)(void *), void *__arg);

void gpio_irq_unregister(uint32_t gpio_num, uint32_t index);


#ifndef IRQF_TRIGGER_NONE
#define IRQF_TRIGGER_NONE 		0x00000000U
#define	IRQF_TRIGGER_RISING		0x00000001U
#define IRQF_TRIGGER_FALLING	0x00000002U
#define IRQF_TRIGGER_BOTHEDGE   (IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING)
#define	IRQF_TRIGGER_HIGH		0x00000004U
#define	IRQF_TRIGGER_LOW		0x00000008U
#define	IRQF_TRIGGER_MASK		(IRQF_TRIGGER_HIGH | IRQF_TRIGGER_LOW | \
								IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING)
#endif

#define GET_TRIGGER_TYPE(trigger) \
    ((trigger) == IRQF_TRIGGER_NONE ? "IRQF_TRIGGER_NONE" : \
    (trigger) == IRQF_TRIGGER_RISING ? "IRQF_TRIGGER_RISING" : \
    (trigger) == IRQF_TRIGGER_FALLING ? "IRQF_TRIGGER_FALLING" : \
    (trigger) == IRQF_TRIGGER_BOTHEDGE ? "IRQF_TRIGGER_BOTHEDGE" : \
    (trigger) == IRQF_TRIGGER_HIGH ? "IRQF_TRIGGER_HIGH" : \
    (trigger) == IRQF_TRIGGER_LOW ? "IRQF_TRIGGER_LOW" : \
    "UNKNOWN_TRIGGER")

typedef enum gpio_intr_enable_flag {
	INTR_DISABLE = 0,
	INTR_ENABLE = 1
} gpio_intr_enable_flag_t;

typedef enum gpio_value {
	GPIO_LOW = 0,
	GPIO_HIGH = 1
} gpio_value_t;

typedef enum gpio_direction {
	GPIO_IN = 0,
	GPIO_OUT = 1,
} gpio_direction_t;

#define GPIO_MAX 512
#define PERI_PORT0	32
#define PERI_PORT1	6
#define CAM_PORT0	18
#define VIDEO_PORT0	17
#define EXT_PORT 24
#define GPIO_MIN (GPIO_MAX - PERI_PORT0 - PERI_PORT1 - CAM_PORT0 - VIDEO_PORT0 - EXT_PORT)
#ifdef __cplusplus
}
#endif
#endif // SRC_HBRE_LIBGPIO_PUBLIC_LIBGPIO_J5_H_

