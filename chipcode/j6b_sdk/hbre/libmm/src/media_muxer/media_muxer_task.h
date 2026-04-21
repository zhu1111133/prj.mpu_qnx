/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_MUXER_TASK_H
#define HB_MEDIA_MUXER_TASK_H

#include "ffmpeg_media_muxer/ffmpeg_media_muxer.h"
#include "hb_media_muxer.h"
#include "vdi/vdi_osal.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
	typedef struct MXTaskContext {
		volatile hb_s32 refCount;
		//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
		struct MXAppContext *appCtx;
		void *key;
		int32_t instIdx;
		hb_bool terminate;
		hb_bool releasing;
		media_muxer_state_t taskState;
		osal_mutex_t mutexLock;
		void *ff_media_handle;
		ff_media_muxer_ctx_t muxerCtx;
		ff_media_muxer_func_t muxerFunc;
		hb_string output_file_name;
		mx_output_format_t output_format;
	} MXTaskContext;

	void MXTaskIncRef(MXTaskContext * task);
	MXTaskContext *MXTaskCreate(void);
	void MXTaskDecRef(MXTaskContext * task);
	hb_s32 MXTaskInitLocked(MXTaskContext * task,
				media_muxer_context_t * ctx);
	hb_s32 MXTaskAddStreamLocked(MXTaskContext * task,
				const mx_stream_params_t * params,
				const media_muxer_context_t * ctx);
	hb_s32 MXTaskStartLocked(MXTaskContext * task,
				const media_muxer_context_t * ctx);
	hb_s32 MXTaskStopLocked(MXTaskContext * task,
				const media_muxer_context_t * ctx);
	hb_s32 MXTaskGetStateLocked(const MXTaskContext * task,
				media_muxer_state_t * state,
				const media_muxer_context_t * ctx);
	hb_s32 MXTaskWriteStreamLocked(MXTaskContext * task,
				const mx_stream_t * buffer,
				const media_muxer_context_t * ctx);
	hb_s32 MXTaskCompareTSLocked(MXTaskContext * task,
				hb_s64 ts, hb_s64 ts2, hb_s32 solution);
	hb_s64 MXTaskGetFileSizeLocked(MXTaskContext * task);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_MUXER_TASK_H */
