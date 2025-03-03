#ifndef __VPFHL_STH_TEST_H__
#define __VPFHL_STH_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <pthread.h>
#include <sys/stat.h>
#include "vps_test.h"
#include "stitch_test_utilities.h"

typedef enum vpfhl_stitch_test_mode {
    VPFHL_STH_SAME_PROCESS = 0,
    VPFHL_STH_DIFF_PROCESS,
    VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD,
    VPFHL_STH_DIFF_PROCESS_INIT_IN_CHILD_THREAD
} vpfhl_stitch_test_mode_e;

#define MAX_SRC_PIC_NUM 4
#define MAX_INIT_NUM 5
#define DIFF_PROCESS_FILE_NUM 4
extern stitch_resource_t sth_cfgs[MAX_PIPE];

void vpfhl_stitch_run(int thread_id);
void vpfhl_stitch_cfg_parse(void);

#ifdef __cplusplus
}
#endif
#endif
