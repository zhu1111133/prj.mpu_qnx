#ifndef HB_POWMAN_H
#define HB_POWMAN_H

#include <stdint.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <pthread.h>

#define NAME_MAX_LEN		(64U)

#define HB_PM_PRIORITY_LOWEST (0U)
#define HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST (100U)
#define HB_PM_PRIORITY_DEVICE_DRIVER_HIGHEST (999U)
#define HB_PM_PRIORITY_USER_LOWEST (1000U)
#define HB_PM_PRIORITY_USER_HIGHEST (9999U)
#define HB_PM_PRIORITY_HIGHEST (UINT32_MAX)

#define HB_POWMAN_LOG_DBG (0U)
#define HB_POWMAN_LOG_INFO (1U)
#define HB_POWMAN_LOG_ERR (2U)

#define HB_POWMAN_LOG_LEVEL HB_POWMAN_LOG_ERR

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define HB_PM_PRINTF(level, fmt, ...) \
    do { \
        if (level >= HB_POWMAN_LOG_LEVEL) { \
            printf("HB_PM: [%s:%d] " fmt "\n", \
                    __func__, __LINE__, ##__VA_ARGS__); \
	} \
    } while (0)

typedef enum {
	POWMAN_EVENT_NONE = 0,
	POWMAN_EVENT_SUSPEND,
	POWMAN_EVENT_RESUME
} PowmanEventType;

typedef enum {
	POWMAN_MSG_REGISTER = 1,
	POWMAN_MSG_NOTIFY,
	POWMAN_MSG_REG_ACK,
	POWMAN_MSG_EXEC_ACK
} PowmanMsgType;

typedef struct {
	char name[NAME_MAX_LEN];
	pid_t pid;
} PowmanClientID;

#ifdef __QNX__
struct device;
typedef int32_t (*PowmanSuspendCallback)(struct device *user_data);
typedef int32_t (*PowmanResumeCallback)(struct device *user_data);
#else
typedef int32_t (*PowmanSuspendCallback)(void *user_data);
typedef int32_t (*PowmanResumeCallback)(void *user_data);
#endif

struct hb_powman_pm_ops {
	PowmanSuspendCallback suspend;
	PowmanResumeCallback resume;
};

typedef struct {
	PowmanClientID client_id;
	int32_t priority;
} PowmanRegisterReq;

typedef struct {
	PowmanMsgType msg_type;
	union {
		PowmanRegisterReq reg_req;
		PowmanEventType event;
		int32_t ret_code;
	} data;
} PowmanMsg;

struct hb_powman {
	int32_t sock_fd;
	PowmanClientID client_id;
	PowmanSuspendCallback suspend_cb;
	PowmanResumeCallback resume_cb;
	void *user_data;
	pthread_t recv_thread;
	int32_t running;
	int32_t priority;
	int32_t epoll_fd;
};

typedef struct hb_powman hb_powman;

#ifdef __cplusplus
extern "C" {
#endif

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
hb_powman* hb_powman_register(void *user_data,
			const char *client_name,
			int32_t priority,
			struct hb_powman_pm_ops *ops);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t hb_powman_unregister(hb_powman *ctx);

#ifdef __cplusplus
}
#endif

#endif // HB_POWMAN_H
