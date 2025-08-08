/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef FFMPEG_MEDIA_MUXER_H
#define FFMPEG_MEDIA_MUXER_H

#include "hb_media_muxer.h"
#include <libavcodec/avcodec.h>
#include <libavcodec/bsf.h>
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>

#define MAX_MEDIA_MUXER_SUBTITLE_SIZE 1024U
#define DEFAULT_MEDIA_MUXER_PLAYRESX 384
#define DEFAULT_MEDIA_MUXER_PLAYRESY 288
#define DEFAULT_MEDIA_MUXER_FONT        "Arial"
#define DEFAULT_MEDIA_MUXER_FONT_SIZE   16
#define DEFAULT_MEDIA_MUXER_COLOR       0xffffff
#define DEFAULT_MEDIA_MUXER_BACK_COLOR  0
#define DEFAULT_MEDIA_MUXER_BOLD        0
#define DEFAULT_MEDIA_MUXER_ITALIC      0
#define DEFAULT_MEDIA_MUXER_UNDERLINE   0
#define DEFAULT_MEDIA_MUXER_ALIGNMENT   2
#define DEFAULT_MEDIA_MUXER_BORDERSTYLE 1
#define MAX_FILE_LEN                    256U

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
	#define LIB_FF_MEDIA_PATH "libffmedia.so.1"
	#define LIB_FF_MEDIA_MUXER_INITIALIZE "ff_media_muxer_initialize"
	#define LIB_FF_MEDIA_MUXER_ADD_STREAM "ff_media_muxer_add_stream"
	#define LIB_FF_MEDIA_MUXER_WRITE_FRAME "ff_media_muxer_write_frame"
	#define LIB_FF_MEDIA_MUXER_START "ff_media_muxer_start"
	#define LIB_FF_MEDIA_MUXER_STOP "ff_media_muxer_stop"
	#define LIB_FF_MEDIA_MUXER_COMPARE_PTS "ff_media_muxer_compare_pts"
	#define LIB_FF_MEDIA_MUXER_GET_FILE_SIZE "ff_media_muxer_get_file_size"
	#define LIB_FF_MEDIA_MUXER_PROBE_STREAM "ff_media_muxer_probe_stream"
	#define LIB_FF_MEDIA_MUXER_CLOSE_STREAM "ff_media_muxer_close_stream"
	#define LIB_FF_MEDIA_MUXER_REPAIR_STREAM "ff_media_muxer_repair_stream"

	typedef enum _ff_media_muxer_stream_type {
		FF_MEDIA_MUXER_STREAM_TYPE_VIDEO,
		FF_MEDIA_MUXER_STREAM_TYPE_AUDIO,
		FF_MEDIA_MUXER_STREAM_TYPE_SUBTITLE,
		FF_MEDIA_MUXER_STREAM_TYPE_TOTAL,
	} ff_media_muxer_stream_type_t;

	typedef struct _ff_media_muxer_ctx {
		AVFormatContext *avfmtCtx;
		AVStream *videoSt;
		AVCodecContext *videoCodecCtx;
		AVBSFContext *videoBSFCtx;
		hb_bool videoExtradataUpdated;
		hb_bool haveVideo;
		AVStream *audioSt;
		AVCodecContext *audioCodecCtx;
		AVBSFContext *audioBSFCtx;
		hb_bool audioExtradataUpdated;
		hb_bool haveAudio;
		AVSubtitle *subtitle;
		const AVCodec *subtitleCodec;
		AVStream *subtitleSt;
		AVCodecContext *subtitleCodecCtx;
		AVBSFContext *subtitleBSFCtx;
		char *subtitleText;
		char *encodedSubtitleText;
		hb_bool subtitleExtradataUpdated;
		hb_bool haveSubtitle;
		hb_bool started;
	} ff_media_muxer_ctx_t;

	typedef struct _ff_media_muxer_repair_ctx {
		AVFormatContext *avfmtCtx;
		AVStream *videoSt;
		int32_t videoIndex;
		hb_string inputFileName;
		char outputTSFile[MAX_FILE_LEN];
		hb_string outputFileName;
		hb_bool probed;
		hb_bool isValid;
		hb_bool isTS;

		media_muxer_context_t muxerCtx;
	} ff_media_muxer_repair_ctx_t;

	extern hb_s32 ff_media_muxer_initialize(ff_media_muxer_ctx_t * muxerCtx,
					 media_muxer_context_t * context);
	extern hb_s32 ff_media_muxer_add_stream(ff_media_muxer_ctx_t * muxerCtx,
					 const mx_stream_params_t * params);
	extern hb_s32 ff_media_muxer_write_frame(ff_media_muxer_ctx_t * muxerCtx,
					  const mx_stream_t * buffer);
	extern hb_s32 ff_media_muxer_start(ff_media_muxer_ctx_t * muxerCtx);
	extern hb_s32 ff_media_muxer_stop(ff_media_muxer_ctx_t * muxerCtx);
	extern hb_s32 ff_media_muxer_compare_pts(ff_media_muxer_ctx_t * muxerCtx,
				hb_s64 ts, hb_s64 ts2, hb_s32 solution);
	extern hb_s64 ff_media_muxer_get_file_size(ff_media_muxer_ctx_t * muxerCtx);
	extern char *ff_ass_get_dialog(int32_t readorder, int32_t layer, const char *style,
		const char *speaker, const char *text);
	extern hb_s32 ff_media_muxer_probe_stream(ff_media_muxer_repair_ctx_t *ctx);
	extern void ff_media_muxer_close_stream(ff_media_muxer_repair_ctx_t *ctx);
	extern hb_s32 ff_media_muxer_repair_stream(ff_media_muxer_repair_ctx_t *ctx);
	typedef struct _ff_media_muxer_func {
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_initialize)(ff_media_muxer_ctx_t * muxerCtx,
						 media_muxer_context_t * context);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_add_stream)(ff_media_muxer_ctx_t * muxerCtx,
						 const mx_stream_params_t * params);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_write_frame)(ff_media_muxer_ctx_t * muxerCtx,
						  const mx_stream_t * buffer);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_start)(ff_media_muxer_ctx_t * muxerCtx);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_stop)(ff_media_muxer_ctx_t * muxerCtx);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_compare_pts)(ff_media_muxer_ctx_t * muxerCtx,
					hb_s64 ts, hb_s64 ts2, hb_s32 solution);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s64 (*ff_media_muxer_get_file_size)(ff_media_muxer_ctx_t * muxerCtx);
		hb_s32 (*ff_media_muxer_probe_stream)(ff_media_muxer_repair_ctx_t *ctx);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		void (*ff_media_muxer_close_stream)(ff_media_muxer_repair_ctx_t *ctx);
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_s32 (*ff_media_muxer_repair_stream)(ff_media_muxer_repair_ctx_t *ctx);
	} ff_media_muxer_func_t;
#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* FFMPEG_MEDIA_MUXER_H */
