#ifndef __TEST_ISP_DUMP_H__
#define __TEST_ISP_DUMP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#include "hb_vin_data_info.h"

#include "log.h"
#include "common_log.h"
#include "pr_comp.h"
#include "vio_log.h"
#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_collect_fb.h"
#include "hb_tool_server.h"



int32_t read_raw_file(char *filename, char *buf, int32_t size);

void dump_rgb_data(hb_vio_buffer_t *buf);

void dump_pym_data(pym_buffer_v3_t *pym_buf, uint32_t pipeline_id,
		   char *output_dir, uint32_t frame_count, uint32_t dynamic_num,
		   int32_t layer);

void dump_isp_data(hb_vio_buffer_t *buf, uint32_t pipe_id, char *output_dir,
		   uint32_t frame_count, uint32_t dynamic_num);

void pym_data_psnr(pym_buffer_v3_t *pym_buf_src, pym_buffer_v3_t *pym_buf_re,
		   test_isp_context_t *isp_ctx, uint32_t frame_count,
		   uint32_t dynamic_num, int32_t layer);

void isp_data_psnr(hb_vio_buffer_t *buf_src, hb_vio_buffer_t *buf_re,
		   test_isp_context_t *isp_ctx, uint32_t frame_count,
		   uint32_t dynamic_num);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_DUMP_H__