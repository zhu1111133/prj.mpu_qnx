#ifndef _QNX_MODULE_PARAMS_H
#define _QNX_MODULE_PARAMS_H
#include "osal_moduleparam.h"

// TODO: need implement follow functions
#define module_param_show_uint module_param_show_int
#define module_param_store_uint module_param_store_int
#define module_param_show_charp module_param_show_int
#define module_param_store_charp module_param_store_int



int32_t qnx_param_create_group(struct sysfs *sfs, struct qnx_param **grp, char *module_name);
int32_t module_param_show_int(struct sysfs *sys, const char *name, char *buf, uint32_t len);
int32_t module_param_store_int(struct sysfs *sys, const char *name, char *buf, uint32_t len);

#endif


