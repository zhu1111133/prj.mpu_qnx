#ifndef RTC_CLOCK__H
#define RTC_CLOCK__H
#include "osal_time.h"

int32_t hobot_rtc_time_init(void);
int32_t hobot_rtc_time_deinit(void);
int32_t hobot_get_rtc_time(osal_time_t *ts);
#endif
