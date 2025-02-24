#ifndef __VPM_PYM_CASE__
#define __VPM_PYM_CASE__

#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

int pym_feedback_worker_func(vpm_test_context *context);
int pym_data_worker_func(vpm_test_context *context);
int pym_data_cond_worker_func(vpm_test_context *context);
void *pym_feedback_worker_thread(void *arg);
void *pym_feedback_mix_worker_thread(void *arg);

void *pym_data_worker_thread(void *arg);
void *pym_data_service_worker_thread(void *arg);

void *pym_data_cond_worker_thread(void *arg);
void *cim_data_worker_thread(void *arg);
void *pym_gdc_data_worker_thread(void *arg);
void *pym_gdc_data_rotate_worker_thread(void *arg);
void *pym_gdc_data_differ_size_worker_thread(void *arg);
void *pym_gdc_diff_data_worker_thread(void *arg);
void *pym_gdc_custom_worker_thread(void *arg);

void *pym_gdc_2a_data_worker_thread(void *arg);

void *isp_data_gdc_pym2_worker_thread(void *arg);

void *isp_data_condition_worker_thread(void *arg);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
