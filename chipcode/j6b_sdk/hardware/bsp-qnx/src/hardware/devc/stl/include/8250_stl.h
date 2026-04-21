#ifndef UART_DESIGNWARE_STL_H_
#define UART_DESIGNWARE_STL_H_

#include "proto.h"
#include "hobot_diag.h"

int32_t hobot_dw8250_periodic_check_cb(void *dw8250_dev,struct diag_cb_info* cb_info);
void hobot_8250_stl_init(DEV_8250 *data);
void hobot_dw8250_stl_deinit(DEV_8250 *data);
void hobot_dw8250_stl_disable(DEV_8250 *data,bool disable);

#endif
