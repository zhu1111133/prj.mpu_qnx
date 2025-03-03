#ifndef __STITCH_TEST_H__
#define __STITCH_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <pthread.h>
#include <sys/stat.h>
#include "vps_test.h"
#include "stitch_test_utilities.h"

typedef enum stitch_test_case{
	PROCESS_ONE_TIME = 0,
	PROCESS_THREE_TIME,
	PROCESS_ONE_TIME_SET_CFG_EVERY_FRAME,
	PROCESS_ONE_TIME_LEGACY,
	PROCESS_THREE_TIME_NOLOCK
}stitch_test_case_e;

#define MAX_SRC_PIC_NUM 4
extern stitch_resource_t sth_res[MAX_PIPE];

void fb_stitch(int thread_id);
void* stitch_process_thread(void* arg);
void stitch_test_cfg_parse(void);

#ifdef __cplusplus
}
#endif
#endif
