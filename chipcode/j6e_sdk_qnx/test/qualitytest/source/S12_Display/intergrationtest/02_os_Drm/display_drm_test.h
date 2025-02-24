#ifndef DISPLAY_DRM_TEST
#define DISPLAY_DRM_TEST
#include <sys/types.h>
#ifdef __cplusplus
extern "C" {
#endif

extern struct pipe_arg *pipe_args;
extern struct plane_arg *plane_args;
extern uint32_t pip_count;
extern uint32_t plane_count;
extern uint32_t time_ms;
extern uint32_t loop;

typedef struct disp_test_params_s {
	int32_t idu_id;
	uint32_t run_time;
	uint32_t loop_cnt;
} disp_test_params_t;

typedef struct _ArgConfig {
    char dev_name[20];

    char object_name[10];
    int32_t index;

    /* bool flags */
    bool bo_switch;
    bool simple_flush;
    bool use_atomic;

    struct drm_color_lut *gamma_lut;
    uint32_t count_gamma_lut;

    /* Iteration */
    /**
     * The unit of time is second.
    */
    uint32_t time;
    uint32_t count;

} ArgConfig, *ArgConfigPtr;

extern ArgConfigPtr arg_config_ptr;

#ifdef __cplusplus
}
#endif

#endif