/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_time_sync.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef HB_TIME_SYNC_H
#define HB_TIME_SYNC_H

#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @enum timestamp_source
 * Define the descriptor of time stamp source.
 * @NO{S05E03C01}
 */
enum timestamp_source
{
	TIMESTAMP_REMOTE_SYSTIME    = UINT32_C(0),	/**< from arm systime*/
	TIMESTAMP_REMOTE_BOOTTIME   = UINT32_C(1),	/**< from arm boot time */
	TIMESTAMP_RTC               = UINT32_C(2),	/**< from rtc register*/
	TIMESTAMP_PHC               = UINT32_C(3),	/**< from phc register*/
	MAX_TIMESTAMP               = UINT32_C(4),	/**< support max number*/
};

/**
 * @enum timesync_ctrl_type
 * Define the descriptor of timesync ctrl type.
 * @NO{S05E03C01}
 */
enum timesync_ctrl_type {
	TIMESYNC_FORCE_UPDATE	= 0,	/**< force update time*/
	TIMESYNC_WAIT_UPDATE	= 1,	/**< wait timesync update notify*/
	TIMESYNC_DONE_UPDATE	= 2,	/**< timesync update done*/
	TIMESYNC_NONE		= 3,	/**< no timesync*/
};

/**
 * Define the event struct of timesync
 */
typedef union timesync_event_u {
	uint32_t data[7];  // NUM_DATA=7
	struct {
		union {
			uint32_t enable_flag;
			struct {
				uint32_t systime_enable_flag :1;
				uint32_t boottime_enable_flag :1;
				uint32_t monotime_enable_flag :1;
				uint32_t timesync_ctrl_flag :2;
			};
		};
		uint32_t systime_sec;
		uint32_t systime_nsec;
		uint32_t systime_diff;
		uint32_t boottime_sec;
		uint32_t boottime_usec;
	};
}timesync_event;

#define CONST_32K				(32768U)

int32_t hb_get_timestamp_us(uint32_t *sec, uint32_t *usec, uint32_t flag);

void timesync_handler(timesync_event *);

/**
 * int time sub system
 */
int32_t init_subsys_time();

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
extern int32_t settimeofday(const struct timeval *tv , const struct timezone *tz);

#ifdef __cplusplus
}
#endif
#endif /* HB_TIME_SYNC_H */
