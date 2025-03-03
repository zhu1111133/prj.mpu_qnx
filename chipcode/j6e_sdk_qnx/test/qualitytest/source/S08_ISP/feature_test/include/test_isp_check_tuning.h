#ifndef __TEST_ISP_CHECK_TUNING_H__
#define __TEST_ISP_CHECK_TUNING_H__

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
#include "vio_log.h"

#include "isp_test_utils.h"
#include "test_isp_common_data.h"

static inline unsigned long BITFIELD(const size_t x)
{
	return (x >= sizeof(unsigned long) * 8) ? (unsigned long)-1 :
						  (BIT(x)) - 1;
}

#define BF_GET(y, start, len) (((y) >> (start)) & BITFIELD(len))

#define BF_PREP(x, start, len) (((x) & BITFIELD(len)) << (start))

void dbg_ae_info(uint32_t pipe_id, ae_info_t *ae_info);

void dbg_awb_info(uint32_t pipe_id, awb_info_t *awb_info);

void dbg_ae_stat(uint32_t pipe_id, isp_statistics_t *ae_statistics);

void dbg_awb_stat(uint32_t pipe_id, isp_statistics_t *awb_statistics);

void dbg_cmd_api(uint32_t pipe_id, isp_cmd_api_t *cmd_api);

void dbg_buf_info(uint32_t pipe_id, hb_vio_buffer_t *buf);

void dbg_pym_info(uint32_t pipe_id, pym_buffer_v3_t *pym_buf);

void dbg_isp_info(uint32_t pipe_id, isp_info_t *isp_info);

int32_t cmp_ae_info(ae_info_t *ae_src, ae_info_t *ae_dst);

int32_t cmp_awb_info(awb_info_t *awb_src, awb_info_t *awb_dst);

int32_t check_awb_statistics(uint32_t pipe_id, void *awb_ptr,
			     const char *func_mode);

int32_t check_context_info(isp_context_t *ctx_src, uint32_t pipe_id);

int32_t check_ae_info(ae_info_t *ae_src);

int32_t check_awb_info(awb_info_t *awb_src);

int32_t check_ae5bin(uint32_t pipe_id, isp_ae5bin_stats_t *ae5bin_stats);

int32_t check_frameid(uint32_t pipe_id, uint32_t frame_id,
		      uint32_t previous_frame_id, uint32_t *frame_drop_counter);

void check_time_stamp(uint32_t pipe_id, uint64_t time_stamp,
		      uint64_t previous_time_stamp, uint32_t frame_id);

void dbg_check_tuning_all(uint32_t pipe_id, ae_info_t *ae_info,
			  awb_info_t *awb_info, isp_statistics_t *ae_statistics,
			  isp_statistics_t   *awb_statistics,
			  isp_ae5bin_stats_t *ae5bin_stats,
			  isp_info_t	     *isp_info);
	
void dbg_check_tuning_all_1(uint32_t pipe_id, ae_info_t *ae_info,
			  awb_info_t *awb_info, isp_statistics_t *ae_statistics,
			  isp_statistics_t   *awb_statistics,
			  isp_ae5bin_stats_t *ae5bin_stats,
			  isp_info_t	     *isp_info);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_CHECK_TUNING_H__