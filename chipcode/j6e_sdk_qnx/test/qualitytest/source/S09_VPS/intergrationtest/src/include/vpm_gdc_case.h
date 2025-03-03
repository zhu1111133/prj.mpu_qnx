#ifndef __VPM_GDC_CASE__
#define __VPM_GDC_CASE__

#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif

int gdc_cfg_bin_gen(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size);
int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file);
int gdc_feedback_func(vpm_test_context *context);
int gdc_cfg_bin_opt_update(uint32_t pipe_id, int32_t gdc_id, const char *layout_file);
int gdc_feedback_opt_func(vpm_test_context *context);
void *gdc_feedback_differ_pipe_custom_thread(void *arg);
void *gdc_feedback_differ_pipe_differ_size_thread(void *arg);

#ifdef __cplusplus
}
#endif

#endif
