
#ifndef __HB_DRIVER_SCMI_CONTROL_H__
#define __HB_DRIVER_SCMI_CONTROL_H__
#include <stdint.h>

int32_t hb_scmi_variable_set(char *variable, uint32_t value);
int32_t hb_scmi_variable_get(char *variable, uint32_t *value);



#endif