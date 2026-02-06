#ifndef DIAG_QNX_H
#define DIAG_QNX_H

#include "hobot_diag.h"
#include "diag_dev.h"
#include <ipc_os.h>
#include <hb_ipc_interface.h>

#ifndef BIT
#define BIT(n)				(1u << n)
#endif /*BIT*/

#define current 0

#define FUNC_FUSA_HANDLE_CB_BIT         BIT(1)
#define FUNC_INJECT_CB_BIT              BIT(2)
#define FUNC_SLEFCHECK_CB_BIT           BIT(3)
#define FUNC_CLEAR_CB_BIT               BIT(4)
#define FUNC_PERIODIC_NOTIFY_BIT        BIT(5)

#define memcpy_fromio(a,c,l)	__memcpy_fromio((a),(c),(l))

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


#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "DIAG"
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_printk_ratelimited(_rs, fmt, ...)                    \
({                                    \
    if (__ratelimit(&_rs))                        \
        printf(fmt, ##__VA_ARGS__);                \
})


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_err(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_warn(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_info(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_debug(con, fmt, ...) \
    do { \
        if (con) { \
            osal_pr_info("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define diag_debug_info(fmt, ...) \
    do { \
        if (debug_switch) { \
            osal_pr_info("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

extern osal_waitqueue_t stl_service_call;
extern osal_atomic_t stl_service_num;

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
	uint32_t vm_id;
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

static inline ktime_t ktime_get_boottime(void)
{
	ktime_t kt = 0;

	struct timespec tp = {0};
	int ret = 0;

	ret = clock_gettime(CLOCK_MONOTONIC, &tp);
	if (ret) {
		osal_pr_err("%s: clock_gettime error:%d\n", __func__, ret);
		return 0;
	}

	kt = tp.tv_sec * NSEC_PER_SEC + tp.tv_nsec;

	return kt;
}
static inline s64 ktime_to_ms(const ktime_t kt)
{
	return kt/NSEC_PER_MSEC;
}
static inline s64 ktime_to_us(const ktime_t kt)
{
	return kt/NSEC_PER_USEC;
}

int32_t diag_dev_res_init(void);
void diag_notify_stl_period_info(void);
void diag_wake_up_peiodic_notify(uint16_t module_id);
int32_t diag_set_stl_service_period(struct diaglib_period_permit *period_permit);

void diag_polling_check_service_deinit(void);
void diag_rt_handle_thread_deinit(void);
void diag_handle_resource_init(void);
int32_t diag_rt_handle_thread_init(void);
void diag_ncf_thread_handle_and_move(void);
int32_t diag_polling_check_service_init(void);

int32_t diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status);
int32_t diag_send_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE]);
int32_t diag_qnx_handle_set_permit_ops(unsigned long arg);
int32_t diag_qnx_handle_get_restart_status(unsigned long arg);
#endif