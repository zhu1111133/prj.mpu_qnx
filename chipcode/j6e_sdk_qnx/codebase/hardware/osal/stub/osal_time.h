#ifndef __OSAL_TIME_H__
#define __OSAL_TIME_H__

#define OSAL_TIMER_NORESTART (u32)0
#define OSAL_TIMER_RESTART   (u32)1

typedef struct {
	int64_t tv_sec;
	uint64_t tv_nsec;
} osal_time_t;

typedef int osal_timer_t;
typedef int osal_timer_fn_ret_t;

static inline uint64_t osal_time_get_ns(void) {return 0;}
static inline void osal_time_get(osal_time_t *t) {return;}
static inline uint64_t osal_time_get_real_ns(void) {return 0;}
static inline void osal_time_get_real(osal_time_t *t) {return;}
static inline void osal_usleep(uint32_t us) {return;}
static inline void osal_msleep(uint32_t ms) {return;}
static inline void osal_udelay(uint32_t us) {return;}
static inline void osal_mdelay(uint32_t ms) {return;}

static inline int32_t osal_timer_init(osal_timer_t *timer, osal_timer_fn_ret_t (*func)(void *), void *data) {return 0;}
static inline void osal_timer_start(osal_timer_t *timer, uint64_t interval_us) {return;}
static inline osal_timer_fn_ret_t osal_timer_restart(osal_timer_t *timer, uint64_t interval_us) {return 0;}
static inline int32_t osal_timer_stop(osal_timer_t *timer) {return 0;}

#endif //__OSAL_TIME_H__
