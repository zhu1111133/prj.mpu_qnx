#ifndef DISPLAY_VNODE_TEST
#define DISPLAY_VNODE_TEST
#include "linux/types.h"
#include <string>
#include <sys/types.h>
#ifdef __cplusplus
extern "C" {
#endif

extern int32_t loop;
extern const char* vnode_cfg;
extern uint32_t time_ms;
extern uint32_t idu_idx;

typedef struct disp_test_params_s {
	int32_t idu_id;
	uint32_t run_time;
	uint32_t loop_cnt;
	char golden[10][200];
	const char *vnode_cfg;
} disp_test_params_t;

#ifdef __cplusplus
}
#endif

#endif