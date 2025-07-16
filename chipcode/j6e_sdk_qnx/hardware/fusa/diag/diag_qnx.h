#ifndef DIAG_QNX_H
#define DIAG_QNX_H

#include "hobot_diag.h"
#include "diag_dev.h"

#ifndef BIT
#define BIT(n)				(1u << n)
#endif /*BIT*/

#define FUNC_FUSA_HANDLE_CB_BIT         BIT(1)
#define FUNC_INJECT_CB_BIT              BIT(2)
#define FUNC_SLEFCHECK_CB_BIT           BIT(3)
#define FUNC_CLEAR_CB_BIT               BIT(4)
#define FUNC_PERIODIC_NOTIFY_BIT        BIT(5)


#if defined(__linux__)
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#elif defined(__QNX__)
#define osal_ioctl(handle, cmd, data, size)					\
	({																															\
		int __ret, __ret_value = -1;                       					\
		__ret = devctl((handle), (cmd), (data), (size), &__ret_value);  \
		(__ret == EOK) ? __ret_value : __ret;							\
	})
#else
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#endif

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


struct func_register_qnx {
    uint16_t module_id;
    uint32_t func_null_sign;
};

int32_t diag_init(void);
int32_t diag_dev(void);
void diag_notify_stl_period_info(void);
void diag_wake_up_peiodic_notify(uint16_t module_id);
int32_t diag_set_stl_service_period(struct diaglib_period_permit *period_permit);
#endif