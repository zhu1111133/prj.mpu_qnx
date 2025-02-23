#ifndef DIAG_QNX_H
#define DIAG_QNX_H

#include "hobot_diag.h"

struct diag_qnx_stl_callback
{
    uint16_t module_id;
    osal_mutex_t lock;
	iofunc_notify_t     notify[3]; /*notification list only used by iofunc_notify*()*/
    osal_list_head_t    ops_info_list;
    struct diag_qnx_stl_register *stl_register;
};

struct diag_qnx_module_list {
    uint16_t module_id;
    osal_list_head_t list;
};

struct diag_qnx_file_private
{
    osal_list_head_t module_id_list;
    struct diag_qnx_stl_callback stl_callback;
};


struct set_vm_fchm_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
	int8_t vm_id;
};

struct diag_qnx_stl_register {
    int32_t ops;
    struct diag_cb_info cb_info;
    osal_list_head_t list;
};

struct get_moduleid_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
	uint16_t module_id;
};

int32_t diag_init(void);
int32_t diag_dev(void);
#endif