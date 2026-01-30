/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_MUXER_PARAMS_H
#define HB_MEDIA_MUXER_PARAMS_H

#include "hb_media_muxer.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	hb_s32 mx_check_muxer_context(const media_muxer_context_t * ctx);
	hb_s32 mx_check_stream_params(const mx_stream_params_t * params);
	hb_s32 mx_check_muxer_stream_buffer(const mx_stream_t * buf);
	hb_s32 mx_check_static_muxer_context(const media_muxer_context_t * ctx,
			hb_string output_file_name,
			mx_output_format_t ouput_format);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_MUXER_PARAMS_H */
