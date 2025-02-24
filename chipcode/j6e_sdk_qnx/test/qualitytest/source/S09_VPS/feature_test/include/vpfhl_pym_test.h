#ifndef __VPFHL_PYM_TEST_H__
#define __VPFHL_PYM_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <pthread.h>

#define DS_ROI_SEL_SRC 0
#define DS_ROI_SEL_BL 1
#define VPFHL_PYM_TEST_MODE_1 1      // 线程内每次处理的尺寸相同
#define VPFHL_PYM_TEST_MODE_2 2      // 线程内每次处理的尺寸不同
#define MAX_DS_ROI_EN 63
#define MAX_ROI_INFO_NUM 60

typedef enum vpfhl_pym_test_mode {
    VPFHL_PYM_SAME_SIZE = 0,
    VPFHL_PYM_DIFF_SIZE,
    VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD,
    VPFHL_PYM_DIFF_SIZE_INIT_IN_CHILD_THREAD
} vpfhl_pym_test_mode_e;

void vpfhl_pym_run(int thread_id);

#ifdef __cplusplus
}
#endif
#endif
