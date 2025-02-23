/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
#define LED_NUM_MSK(n)	1<<n

typedef enum led_value {
	LED_OFF = 0,
	LED_ON = 1
} led_value_t;

uint32_t led_request(uint32_t led_n);
uint32_t led_free(uint32_t led_n);
uint32_t led_setvalue(uint32_t led_n, led_value_t value);
uint32_t led_getvalue(uint32_t led_n);
uint32_t led_getstat();


#ifdef __cplusplus
}
#endif

