#include <stdint.h>
#include <xtensa/xos.h>
#include <hb_rpmsg_interface.h>
#include <hb_vdsp_log.h>
#include "vdsp_sample.h"

#define max(a, b) ((a) > (b) ? (a) : (b))

// from: devcontrol.c
extern uint32_t get_sys_loading();
// from: flip_stress_test.c
extern int32_t flip_stress_test(rpmsg_handle *handle_test, int32_t *param);
// from:　fpMatrixMultiply128x128_F32_Q8_main.c
extern int32_t fpMatrixMultiply128x128_F32_Q8_test(rpmsg_handle *handle_test, int32_t *param);

static void vdsp_loading_ctrl(int32_t *params)
{
    static int32_t step_ms = 1000;
    static int32_t sleep_ms = 0;
    static int32_t dirction_changed = 0;
    static int32_t dirction_last = 1;

    int32_t testtime = params[0];
    int32_t tgt_loading = params[2];
    int32_t cur_loading = get_sys_loading();
    int32_t cur_direction = tgt_loading - cur_loading;

    if (dirction_changed) {
        dirction_changed = 0;
        step_ms /= 2;
        step_ms = max(step_ms, 1);
    }
    if (cur_direction * dirction_last < 0) {
        dirction_changed = 1;
        dirction_last = cur_direction;
    }

    if (tgt_loading > cur_loading) {
        sleep_ms -= step_ms;
    } else if (tgt_loading < cur_loading) {
        sleep_ms += step_ms;
    }

    if (sleep_ms < 0) {
        sleep_ms = 0;
    }

    if (sleep_ms != 0) {
        xos_thread_sleep_msec(sleep_ms);
    }
}

int32_t vdsp_handle_call_flip_stress(struct vdsp_call_params *params)
{
    return flip_stress_test(NULL, params->flip_stress.arr);
}

int32_t vdsp_handle_call_flops_stress(struct vdsp_call_params *params)
{
    int32_t test_params[] = {
        params->flops_stress.testtime*1000,
        (int32_t)vdsp_loading_ctrl,
        params->flops_stress.loading,
    };
    return fpMatrixMultiply128x128_F32_Q8_test(NULL, test_params);
}
