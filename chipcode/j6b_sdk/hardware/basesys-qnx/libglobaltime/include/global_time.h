#ifndef GLOBAL_TIME__H
#define GLOBAL_TIME__H

#include <stdint.h>

enum global_time_sel {
	GLOBAL_TIME_SYSTIME = 0,
	GLOBAL_TIME_PHC,
	GLOBAL_TIME_RTC,
	GLOBAL_TIME_NUM,	/*global time sel number*/
};

#define GLOBALTIME_IOC_MAGIC 'G'
#define GLOBALTIME_IOC_GET_TIME_TYPE  _IOR(GLOBALTIME_IOC_MAGIC, 0u, uint32_t)
#define GLOBALTIME_IOC_GET_PHC_INDEX  _IOR(GLOBALTIME_IOC_MAGIC, 1u, uint32_t)
#define GLOBALTIME_IOC_MAP_SHARED     _IOR(GLOBALTIME_IOC_MAGIC, 3u, uint64_t)

int32_t hobot_global_time_init(void);
int32_t hobot_global_time_deinit(void);
int32_t hobot_get_phc_index(uint32_t *phc_index);
int32_t hobot_get_global_time_type(uint32_t *global_time_type);

#endif
