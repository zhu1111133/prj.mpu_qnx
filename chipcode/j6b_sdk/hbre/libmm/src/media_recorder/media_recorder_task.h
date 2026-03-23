/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_TASK_H
#define HB_MEDIA_RECORDER_TASK_H

#include <pthread.h>
#include "hb_media_codec.h"
#include "hb_media_muxer.h"
#include "hb_media_recorder.h"
#include "vdi_osal.h"
#include "hb_vio_interface.h"
#define LIB_VIO_PATH "libvio.so.1"


#ifdef __QNX__
/* Notes: use pcm file to test audio encoding. */
#define TEST_RECORDER_AUDIO
#else
/* Notes: capture pcm data by tinyalsa to encoding. */
#include <tinyalsa/pcm.h>
#define LIB_TINYALSA_PATH "libtinyalsa.so"
#endif

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
	typedef struct MRCodecBuffer {
		media_codec_buffer_t buf;
		hb_s64 next_pts;
		hb_bool valid;
	} MRCodecBuffer;

	typedef struct MRCameraBuffer {
		hb_vio_buffer_t buf;
		hb_bool valid;
		hb_s32 src_idx;
		hb_bool released;
	} MRCameraBuffer;

	typedef int (*hb_vio_get_param_t)(uint32_t pipeline_id,
		VIO_INFO_TYPE_E info_type, void *info);
	typedef int (*hb_vio_get_data_t)(uint32_t pipeline_id,
		VIO_DATA_TYPE_E data_type, void *data);
	typedef int (*hb_vio_free_ipubuf_t)(uint32_t pipeline_id,
		hb_vio_buffer_t * dst_img_info);
	typedef int (*hb_vio_free_pymbuf_t)(uint32_t pipeline_id,
		VIO_DATA_TYPE_E data_type, void *img_info);

#ifndef TEST_RECORDER_AUDIO
	typedef struct pcm *(*pcm_open_t)(uint32_t card,
						 uint32_t device,
						 uint32_t flags,
						 const struct pcm_config *config);
	typedef int (*pcm_close_t)(struct pcm *pcm);
	typedef int (*pcm_is_ready_t)(const struct pcm *pcm);
	typedef unsigned int (*pcm_format_to_bits_t)(enum pcm_format format);
	typedef unsigned int (*pcm_frames_to_bytes_t)(const struct pcm *pcm,
		unsigned int frames);
	typedef int (*pcm_readi_t)(struct pcm *pcm, void *data,
		uint32_t frame_count);
	typedef const char *(*pcm_get_error_t)(const struct pcm *pcm);
	typedef uint32_t (*pcm_get_buffer_size_t)(const struct pcm *pcm);
#endif

	typedef struct MRTaskContext {
		volatile hb_s32 refCount;
		//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
		struct MRAppContext *appCtx;
		void *key;
		int32_t instIdx;
		volatile hb_bool terminate;
		volatile hb_bool releasing;
		volatile hb_bool stopping;
		volatile hb_bool finished; // it means muxer thread finished its work.
		volatile hb_bool video_thread_finished;
		volatile hb_bool audio_thread_finished;
		media_recorder_state_t taskState;
		osal_mutex_t mutexLock;
		osal_mutex_t cb_mutexLock;
		hb_s32 pipeline;
		hb_s32 channel_port_id;
		hb_s32 layer_idx;
		media_recorder_listener userCallback;
		void *userdata;
		media_recorder_context_t mr_ctx;
		mr_video_encoder_params_t video_params;
		hb_bool video_valid;
		mr_audio_encoder_params_t audio_params;
		hb_bool audio_valid;
		media_codec_context_t vcodec_ctx;
		hb_s32 video_pts_interval;
		media_codec_context_t acodec_ctx;
		void *alsa_pcm;
		hb_bool audio_source_finished;
		mc_aac_enc_config_t aac_config;
		mc_flac_enc_config_t flac_config;
		media_muxer_context_t mx_ctx;
		hb_s32 audio_pts_interval;
		mx_stream_params_t video_st;
		mx_stream_params_t audio_st;
		pthread_t video_encoder_thread;
		pthread_t audio_encoder_thread;
		pthread_t mux_thread;
		MRCodecBuffer video_buf;
		MRCodecBuffer audio_buf;
		MRCameraBuffer *cam_buf;
		pthread_mutex_t cam_buf_lock;
		void *vio_handle;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_vio_get_data_t hb_vio_get_data;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_vio_free_ipubuf_t hb_vio_free_ipubuf;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_vio_free_pymbuf_t hb_vio_free_pymbuf;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		hb_vio_get_param_t hb_vio_get_param;
#ifndef TEST_RECORDER_AUDIO
		void *alsa_handle;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		pcm_format_to_bits_t pcm_format_to_bits;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		pcm_get_buffer_size_t pcm_get_buffer_size;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		pcm_readi_t pcm_readi;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		pcm_close_t pcm_close;
#endif
	} MRTaskContext;

	void MRTaskIncRef(MRTaskContext * task);
	MRTaskContext *MRTaskCreate(void);
	void MRTaskDecRef(MRTaskContext * task);
	hb_s32 MRTaskInitLocked(MRTaskContext * task, media_recorder_context_t *ctx);
	hb_s32 MRTaskSetListenerLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			media_recorder_listener listener, void *userdata);
	hb_s32 MRTaskGetVideoSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			mr_video_encoder_params_t *params);
	hb_s32 MRTaskSetVideoSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			const mr_video_encoder_params_t *params);
	hb_s32 MRTaskGetVideoSourceExLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			mr_video_encoder_params_ex_t *params);
	hb_s32 MRTaskSetVideoSourceExLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			const mr_video_encoder_params_ex_t *params);
	hb_s32 MRTaskGetAudioSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			mr_audio_encoder_params_t *params);
	hb_s32 MRTaskSetAudioSourceLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			const mr_audio_encoder_params_t *params);
	hb_s32 MRTaskConfigureLocked(MRTaskContext * task, media_recorder_context_t *ctx);
	hb_s32 MRTaskPrepareLocked(MRTaskContext * task);
	hb_s32 MRTaskStartLocked(MRTaskContext * task);
	hb_s32 MRTaskStopLocked(MRTaskContext * task);
	hb_s32 MRTaskRelease(MRTaskContext * task);
	hb_s32 MRTaskGetStateLocked(const MRTaskContext *task, media_recorder_state_t *state);
	hb_s32 MRTaskCallUserCBLocked(const MRTaskContext * task,
			hb_s32 event_type, hb_s32 event, hb_s32 message);
	hb_s32 MRTaskSetCameraLocked(MRTaskContext * task, media_recorder_context_t *ctx,
			hb_s32 pipeline, hb_s32 channel_port_id, hb_s32 layer_idx);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_TASK_H */
