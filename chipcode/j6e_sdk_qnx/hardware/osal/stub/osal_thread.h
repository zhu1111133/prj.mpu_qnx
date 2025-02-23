#ifndef __OSAL_THREAD_H__
#define __OSAL_THREAD_H__

typedef int osal_thread_t;
typedef int32_t osal_thread_entry_t(void* data);
typedef int32_t osal_threadfn_t(void *data);


#define OSAL_THREAD_DEFAULT_NAME "osal_thread"
#define OSAL_THREAD_NAME_MAX_LEN 16

#define OSAL_THREAD_PRI_LOWEST 1
#define OSAL_THREAD_PRI_IRQ 50
#define OSAL_THREAD_PRI_HIGHEST 99
#define OSAL_THREAD_AFFINITY_NONE 0xff

#define OSAL_SCHED_NORMAL 0
#define OSAL_SCHED_FIFO   1
#define OSAL_SCHED_RR     2

typedef struct {
	uint32_t stack_size;
	uint8_t sched_policy;
	uint8_t priority;
	uint8_t affinity;
	char name[OSAL_THREAD_NAME_MAX_LEN];
} osal_thread_attr_t;

static inline int32_t osal_thread_init(osal_thread_t *thread,  osal_thread_attr_t *attr, osal_threadfn_t threadfn, void *data) {return 0;}
static inline int32_t osal_thread_start(osal_thread_t *p) {return 0;}
static inline bool osal_thread_should_stop(osal_thread_t *p) {return 0;}
static inline int32_t osal_thread_destory(osal_thread_t *p) {return 0;}
static inline uint32_t osal_thread_id(osal_thread_t *p) {return 0;}

#endif //__OSAL_THREAD_H__
