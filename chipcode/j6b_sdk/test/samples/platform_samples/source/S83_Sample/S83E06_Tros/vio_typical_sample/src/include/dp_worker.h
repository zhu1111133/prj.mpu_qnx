/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __DP_WORKER__
#define __DP_WORKER__

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "hb_vpm_data_info.h"

#define DUMP_PATH "."
#define MAX_PLANE_SIZE 3840 * 2160 * 2

typedef enum {
	NORMAL_BUF_DUMP,
	PYM_BUF_DUMP,
	PYM_BUF_FOR_CODEC_DUMP,
} dump_opt;

typedef struct dp_info_s {
	uint32_t pipe_id;
	uint32_t pym_id;
	dump_opt enable;
	hb_vio_buffer_t buf;
	pym_buffer_v3_t pym_buf;
} dp_info_t;

void dp_worker_init();
void dp_worker_deinit();
void dp_worker_data_dump(dp_info_t *di);
int32_t dp_worker_data_process(dp_info_t *const in);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
