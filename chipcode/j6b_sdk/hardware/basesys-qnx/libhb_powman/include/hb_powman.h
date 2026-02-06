#ifndef HB_POWMAN_H
#define HB_POWMAN_H

#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <osal.h>

#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define HB_POWMAN_REGISTER 1
#define HB_POWMAN_CONNECT 2
#define HB_POWMAN_CHANGE_ALLOWED_MODES 3
#define HB_POWMAN_GET_ALLOWED_MODES 4
#define HB_POWMAN_SET_CUR_MODE 5
#define HB_POWMAN_REQUEST_ALLOWED_MODES_EVENT 6
#define HB_POWMAN_UNREGISTER 7

#define NAME_MAX_LEN 32

#define MAX_PM_MODES  4

#define HB_POWMAN_SERVER_NAME "pm_server"
#define HB_POWMAN_SERVER_INFO_NAME "/pm_server_info"

#define HB_PM_DEFINE_STATE(_domain, _value, _desc) \
	{ .domain = _domain, .value = _value, .desc = _desc }

#define HB_PM_STATE_ON		HB_PM_DEFINE_STATE( "p_state", 1, "on" )
#define HB_PM_STATE_SUSPEND	HB_PM_DEFINE_STATE( "p_state", 0, "suspend" )
#define HB_PM_STATE_ERROR	HB_PM_DEFINE_STATE( "p_state", 2, "error" )

#define HB_POWMAN_LOG_DBG (0U)
#define HB_POWMAN_LOG_INFO (1U)
#define HB_POWMAN_LOG_ERR (2U)

#define HB_PM_PRIORITY_LOWEST (0U)
#define HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST (100U)
#define HB_PM_PRIORITY_DEVICE_DRIVER_HIGHEST (999U)
#define HB_PM_PRIORITY_USER_LOWEST (1000U)
#define HB_PM_PRIORITY_USER_HIGHEST (9999U)
#define HB_PM_PRIORITY_HIGHEST (UINT32_MAX)


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define HB_PM_PRINTF(level, fmt, ...) \
    do { \
        if (level >= HB_POWMAN_LOG_ERR) { \
            osal_pr_err("E: HB_PM: [%s:%d] " fmt "\n", \
                    __func__, __LINE__, ##__VA_ARGS__); \
	} else if (level == HB_POWMAN_LOG_INFO) { \
            osal_pr_info("I: HB_PM: [%s:%d] " fmt "\n", \
                    __func__, __LINE__, ##__VA_ARGS__); \
	} else { \
            osal_pr_debug("D: HB_PM: [%s:%d] " fmt "\n", \
                    __func__, __LINE__, ##__VA_ARGS__); \
	} \
    } while (0)

typedef struct {
	char domain[NAME_MAX_LEN];
	uint32_t value;
	char desc[NAME_MAX_LEN];
} hb_pm_state_t;


typedef struct {
    int num_pm_states;
    hb_pm_state_t pm_states[MAX_PM_MODES];
} hb_powman_states_t;

typedef struct {
	int32_t type;	// msg type
	int32_t chid;   // client channel id
	int32_t priority;
	char name[NAME_MAX_LEN];
	hb_powman_states_t powman_states;
	struct sigevent event;
} hb_powman_msg_t;

typedef struct {
    int32_t pid;
    int32_t chid;
} server_info_t;

struct hb_powman_pm_ops {
	int (*suspend)(struct device *dev);
	int (*resume)(struct device *dev);
};

struct hb_powman {
	char name[NAME_MAX_LEN];
	char *locale;
	char *generic;
	name_attach_t *attach;
	int32_t coid;
	int32_t priority;
	hb_pm_state_t **powman_states;
	struct hb_powman_pm_ops *pm_ops;
	osal_thread_t thread;
	struct device *dev;
};

//coverity[misra_c_2012_rule_18_5_violation:SUPPRESS], ## violation reason SYSSW_V_18.5_01
struct hb_powman *hb_powman_create(char *name, char* locale, char* generic, void ***modes, int initial_alive_status, void *initial_mode);
int32_t hb_powman_connect(struct hb_powman *powman);
//coverity[misra_c_2012_rule_18_5_violation:SUPPRESS], ## violation reason SYSSW_V_18.5_01
int32_t hb_powman_get_allowed_modes(struct hb_powman *powman, uint32_t *num_modes, void ***modes);
int32_t hb_powman_set_current_mode(struct hb_powman *powman, uint32_t num_modes, void **modes);
int32_t hb_powman_request_allowed_modes_event(struct hb_powman *powman, struct sigevent *event);
int32_t hb_powman_disconnect(struct hb_powman *powman);
int32_t hb_powman_destroy(struct hb_powman *powman);
struct hb_powman *hb_powman_register(struct device *dev, char *name, int32_t priority, struct hb_powman_pm_ops* pm_ops);
int32_t hb_powman_unregister(struct hb_powman *powman);

#endif /* HB_POWMAN_H */
