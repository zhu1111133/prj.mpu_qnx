/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_INTERFACE_j6_H_
#define SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_INTERFACE_j6_H_

#include "gpio_resmgr.h"

struct gpio_reg {
	uint32_t dr;                // data register
	uint32_t ddr;               // data direction register, 0 Input, 1 Output
	uint32_t intr_en;           // Interrupt enable register, 0x30
	uint32_t intr_mask;         // Interrupt mask register, 0x34
	uint32_t intr_level;        // Interrupt level, 0x38, 0 level sensitive, 1 edge sensitive
	uint32_t intr_polar;        // Interrupt polarity, 0x3c, 0 active low , 1 active high
	uint32_t intr_status;       // Interrupt status, 0x40
	uint32_t intr_raw_status;   // Raw interrupt status, 0x44
	uint32_t ext;
	uint32_t eoi;
	uint32_t intr_bothedge;     // Interrupt Both Edge type, 0x68, 0 single edge, 1 both edge
};

enum {
	GPIO_IRQ_BANK0,
	GPIO_IRQ_BANK1,
	GPIO_IRQ_BANK2,
	GPIO_IRQ_BANK3,
	GPIO_IRQ_BANK_NUM,
};

enum {
	PORT_IDX1,
	PORT_IDX2,
	PORT_IDX3,
	PORT_NUM,
};

int32_t j6_gpio_get_direction(void *gpio_res, uint32_t gpio);
int32_t j6_gpio_get_value(void *gpio_res, uint32_t gpio);
int32_t j6_gpio_set_value(void *gpio_res, uint32_t gpio, uint32_t val);
int32_t j6_gpio_direction_input(void *gpio_res, uint32_t gpio);
int32_t j6_gpio_direction_output(void *gpio_res, uint32_t gpio, uint32_t val);
int32_t j6_gpio_intr_trigger_mode_cfg(void *gpio_res, uint32_t gpio, uint32_t val);
int32_t j6_gpio_intr_enable(void *gpio_res, uint32_t gpio, uint32_t enable);
int32_t j6_gpio_intrnum_get(void *gpio_res, uint32_t gpio);
int32_t j6_gpio_request(void *gpio_res, uint32_t gpio, void *gpio_request_head);
int32_t j6_gpio_free(void *gpio_res, uint32_t gpio, void *gpio_request_head);
int32_t j6_gpio_intr_clear(void *gpio_res, uint32_t gpio);
int32_t j6_gpio_irq_status(void *gpio_res, uint32_t gpio);
int32_t j6_attach_connect(void *gpio_res, uint32_t gpio, uint32_t gpio_num, uint32_t index,  gpio_file_t *gpio_file);
int32_t j6_attach_disconnect(void *gpio_res, uint32_t gpio, uint32_t index, gpio_file_t *pio_file);
#endif // SRC_HARDWARE_GPIO_j6_RESMGR_GPIO_INTERFACE_j6_H_

