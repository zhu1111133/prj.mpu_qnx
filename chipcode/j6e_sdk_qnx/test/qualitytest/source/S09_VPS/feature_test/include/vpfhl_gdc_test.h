#ifndef __VPFHL_GDC_TEST_H__
#define __VPFHL_GDC_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <pthread.h>

#define VPFHL_GDC_TEST_MODE_1 0      // 线程内每次处理的尺寸相同
#define VPFHL_GDC_TEST_MODE_2 1      // 线程内每次处理的尺寸不同

typedef enum vpfhl_gdc_test_mode {
    VPFHL_GDC_SAME_SIZE = 0,
    VPFHL_GDC_DIFF_SIZE,
} vpfhl_gdc_test_mode_e;

void vpfhl_gdc_run(int thread_id);

#ifdef __cplusplus
}
#endif
#endif
