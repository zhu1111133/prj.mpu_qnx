#ifndef __DWCEQOS_PINCTRL_H__
#define __DWCEQOS_PINCTRL_H__

int
dwceqos_set_pinctrl_by_index(int index);

int
dwceqos_gpio_rest_by_index(int index);

int
dwceqos_set_tx_clk(int index, unsigned long rate);
#endif
