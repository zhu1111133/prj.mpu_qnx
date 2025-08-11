#ifndef __PINCTRL_CLIENT_H__
#define __PINCTRL_CLIENT_H__

#include <stdint.h>

int32_t devm_pinctrl_set(int32_t index, const char *state);
int32_t gpio_pinctrl_request(uint32_t gpio);
void gpio_pinctrl_free(uint32_t gpio);
#endif
