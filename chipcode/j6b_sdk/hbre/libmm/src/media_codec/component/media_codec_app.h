/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_APP_H
#define HB_MEDIA_CODEC_APP_H

#include "media_codec_task.h"
#include "vputypes.h"

#define HW_VERSION_BIT_FIELD 5
#define HW_VERSION_ECO_A 0xA
#define HW_VERSION_ECO_B 0xB
#define MIN_HW_VERSION_ECO 'A'
#define MAX_HW_VERSION_ECO 'F'
#define MIN_HW_VERSION_ECO_LOWER 'a'
#define MAX_HW_VERSION_ECO_LOWER 'f'

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	Int32 MCAppInitLocked(media_codec_id_t codecId);
	Int32 MCAppAddTaskLocked(MCTaskContext * task);
	Int32 MCAppDeleteTaskLocked(MCTaskContext * ask);
	void MCAppStop(void);
	MCTaskQueryError MCAPPGetTaskLocked(media_codec_context_t * context,
						MCTaskContext ** pTask);

	enum {
		MC_ERROR_NONE,
		MC_ERROR_FAILURE,
		MC_ERROR_HANGUP,
	};
	void MCErrorSet(Int32 val);
	Int32 MCErrorGet();

	Int32 MCAPPRegisterAudioEncoder(hb_s32 *handle,
			mc_audio_encode_param_t *encoder);
	Int32 MCAPPUnregisterAudioEncoder(hb_s32 handle);
	Int32 MCAPPRegisterAudioDecoder(hb_s32 *handle,
			mc_audio_decode_param_t *decoder);
	Int32 MCAPPUnregisterAudioDecoder(hb_s32 handle);
	void *MCAPPLoadSymbol(void *handle, const char *symbolName);
	Int32 codec_vpf_task_start(media_codec_context_t *context, MCTaskContext *task);
	Int32 codec_vpf_task_stop(media_codec_context_t *context, MCTaskContext *task);
#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_APP_H */
