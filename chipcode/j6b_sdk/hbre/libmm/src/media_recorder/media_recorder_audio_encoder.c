/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <dlfcn.h>
#include "hb_media_error.h"
#include "media_recorder_audio_encoder.h"

#define FILE_TAG "[MRAENC]"
#define THREAD_SCHED_TIME 2

#ifndef TEST_RECORDER_AUDIO
#define PCM_CARD 0
#define PCM_DEVICE 0
#define DEFAULT_PCM_PERIOD_COUNT 4
#define BIT_TO_BYTE_SHIFT 3
#endif

#ifdef TEST_RECORDER_AUDIO
#define INPUT_AUDIO_FILE_NAME "/app/testcase/S07_Codec/testsuite/res/audio/input_8k_s16_1c.pcm"
static FILE *inputFp = NULL;
#endif

#ifndef TEST_RECORDER_AUDIO
static hb_s32 mr_audio_error(MRTaskContext *task)
{
	if (task->alsa_handle != NULL) {
		(void)dlclose(task->alsa_handle);
		task->alsa_handle = NULL;
	}

	return HB_MEDIA_ERR_INVALID_PARAMS;
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_audio_encoder_init(MRTaskContext *task)
{
	hb_s32 ret;
#ifndef TEST_RECORDER_AUDIO
	hb_s32 pcm_ready;
	char * error;
	pcm_open_t pcm_open_f;
	pcm_is_ready_t pcm_is_ready_f;
	pcm_get_error_t pcm_get_error_f;
	struct pcm_config config;
	uint32_t bytes_per_frame;
#endif

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->audio_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL audio_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

#ifndef TEST_RECORDER_AUDIO
	if (task->alsa_handle == NULL) {
		task->alsa_handle = dlopen(LIB_TINYALSA_PATH, RTLD_LAZY);
		if (task->alsa_handle == NULL) {
			VLOG(ERR, "%s%02d Fail to dlopen %s error %s!\n",
				FILE_TAG, task->instIdx, LIB_TINYALSA_PATH, dlerror());
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

#ifdef __QNX__
	dlerror();	/* clear old error for safe. */
#endif
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pcm_get_error_f = (const char *(*)(const struct pcm *))dlsym(task->alsa_handle, PCM_GET_ERR);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_GET_ERR, error);
		return mr_audio_error(task);;
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pcm_is_ready_f = (int (*)(const struct pcm *))dlsym(task->alsa_handle, PCM_IS_READY);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_IS_READY, error);
		return mr_audio_error(task);
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pcm_open_f = (struct pcm *(*)(unsigned int, unsigned int, unsigned int, const struct pcm_config *))
		dlsym(task->alsa_handle, PCM_OPEN);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_OPEN, error);
		return mr_audio_error(task);
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->pcm_format_to_bits = (unsigned int (*)(enum pcm_format))
		dlsym(task->alsa_handle, PCM_FORMAT_TO_BITS);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_FORMAT_TO_BITS, error);
		return mr_audio_error(task);
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->pcm_get_buffer_size = (unsigned int (*)(const struct pcm *))
		dlsym(task->alsa_handle, PCM_GET_BUFFER_SIZE);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_GET_BUFFER_SIZE, error);
		return mr_audio_error(task);
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->pcm_readi = (int (*)(struct pcm *, void *, unsigned int))
		dlsym(task->alsa_handle, PCM_READI);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_READI, error);
		return mr_audio_error(task);
	}

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	task->pcm_close = (int (*)(struct pcm *))
		dlsym(task->alsa_handle, PCM_CLOSE);
	error = dlerror();
	if (error != NULL) {
		VLOG(ERR, "%s%02d Fail to dlsym %s %s!\n", FILE_TAG, task->instIdx, PCM_CLOSE, error);
		return mr_audio_error(task);
	}
#endif

	ret = hb_mm_mc_initialize(&task->acodec_ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to initialize media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
#ifndef TEST_RECORDER_AUDIO
		(void)mr_audio_error(task);
#endif
		return ret;
	}

	ret = hb_mm_mc_configure(&task->acodec_ctx);
	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to configure media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		(void)hb_mm_mc_release(&task->acodec_ctx);
#ifndef TEST_RECORDER_AUDIO
		(void)mr_audio_error(task);
#endif
		return ret;
	}

#ifdef TEST_RECORDER_AUDIO
	inputFp = fopen(INPUT_AUDIO_FILE_NAME, "rb");
	if (inputFp == NULL) {
		VLOG(ERR, "%s Fail to open input file %s.\n", FILE_TAG, INPUT_AUDIO_FILE_NAME);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		(void)hb_mm_mc_release(&task->acodec_ctx);
		return ret;
	}
#else
	(void)osal_memset((void *)&config, 0, (int32_t)sizeof(config));
	config.channels = (uint32_t)task->audio_params.channels;
	config.rate = (uint32_t)task->audio_params.sample_rate;
	switch(task->audio_params.sample_fmt) {
	case MC_AV_SAMPLE_FMT_U8:
		config.format = PCM_FORMAT_S8;
		break;
	case MC_AV_SAMPLE_FMT_S16:
		config.format = PCM_FORMAT_S16_LE;
		break;
	default:
		config.format = PCM_FORMAT_MAX;
		break;
	}

	if ((config.format != PCM_FORMAT_S8) &&
		(config.format != PCM_FORMAT_S16_LE)) {
		VLOG(ERR, "%s%02d Unsupported sample format(%d).\n",
			FILE_TAG, task->instIdx, config.format);
		(void)hb_mm_mc_release(&task->acodec_ctx);
		return mr_audio_error(task);
	}

	config.period_count = DEFAULT_PCM_PERIOD_COUNT;
	bytes_per_frame = config.channels *
			((*task->pcm_format_to_bits)(config.format) >> BIT_TO_BYTE_SHIFT);
	config.period_size = (uint32_t)task->acodec_ctx.audio_enc_params.frame_size/
				(bytes_per_frame*config.period_count);
	config.start_threshold = 0;
	config.stop_threshold = 0;
	config.silence_threshold = 0;
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	task->alsa_pcm = (void *)(*pcm_open_f)(PCM_CARD, PCM_DEVICE, PCM_IN, &config);
	
	if (task->alsa_pcm != NULL) {
		pcm_ready = (*pcm_is_ready_f)((struct pcm *)task->alsa_pcm);
	}
	if ((task->alsa_pcm == NULL) || (pcm_ready == 0)) {
		VLOG(ERR, "%s%02d Unable to open PCM device (%s)\n", FILE_TAG, task->instIdx,
			(*pcm_get_error_f)((struct pcm *)task->alsa_pcm));
		(void)hb_mm_mc_release(&task->acodec_ctx);
		ret = mr_audio_error(task);
	}
#endif

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 mr_read_audio_frame(MRTaskContext *task)
{
	hb_s32 ret = 0;
	media_codec_buffer_t inputBuffer;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

#ifndef TEST_RECORDER_AUDIO
	if ((task->pcm_format_to_bits == NULL) || (task->pcm_readi == NULL) ||
		(task->pcm_get_buffer_size == NULL)) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid task pcm_format_to_bits %p or pcm_readi %p or "
			"pcm_get_buffer_size %p.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__,
			task->pcm_format_to_bits, task->hb_vio_free_pymbuf, task->pcm_get_buffer_size);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
#endif

	(void)osal_memset((void *)&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(&task->acodec_ctx, &inputBuffer, -1);
	if (ret == 0) {
#ifndef TEST_RECORDER_AUDIO
		hb_s32 frames_read = (*task->pcm_readi)((struct pcm *)task->alsa_pcm,
			(void *)inputBuffer.aframe_buf.vir_ptr,
			(*task->pcm_get_buffer_size)((struct pcm *)task->alsa_pcm));
		enum pcm_format format;
		switch(task->audio_params.sample_fmt) {
		case MC_AV_SAMPLE_FMT_U8:
			format = PCM_FORMAT_S8;
			break;
		case MC_AV_SAMPLE_FMT_S16:
			format = PCM_FORMAT_S16_LE;
			break;
		default:
			format = PCM_FORMAT_MAX;
			break;
		}
		if ((format != PCM_FORMAT_S8) &&
			(format != PCM_FORMAT_S16_LE)) {
			VLOG(ERR, "%s%02d Unsupported sample format(%d).\n",
				FILE_TAG, task->instIdx, format);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}

		if (frames_read <= 0) {
			VLOG(INFO, "%s%02d There is no more input data!\n", FILE_TAG, task->instIdx);
			inputBuffer.aframe_buf.size = 0;
			inputBuffer.aframe_buf.frame_end = TRUE;
			task->audio_source_finished = TRUE;
		} else {
			inputBuffer.aframe_buf.size = (uint32_t)frames_read *
				(hb_u32)task->audio_params.channels *
				((*task->pcm_format_to_bits)(format) >> BIT_TO_BYTE_SHIFT);
		}
#else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		int32_t count = fread((void *)inputBuffer.aframe_buf.vir_ptr,
			(size_t)inputBuffer.aframe_buf.size, (size_t)1, inputFp);
		if (count == 0) {
			VLOG(INFO, "%s%02d There is no more input data!\n", FILE_TAG, task->instIdx);
			inputBuffer.aframe_buf.frame_end = TRUE;
			task->audio_source_finished = TRUE;
			task->audio_thread_finished = TRUE;
		}
#endif
		if (task->stopping != FALSE) {
			VLOG(INFO, "%s%02d Stopping audio stream!\n", FILE_TAG, task->instIdx);
			inputBuffer.aframe_buf.frame_end = TRUE;
			task->audio_thread_finished = TRUE;
		}

		ret = hb_mm_mc_queue_input_buffer(&task->acodec_ctx, &inputBuffer, -1);
		if (ret != 0) {
			VLOG(WARN, "%s%02d Fail to queue audio input frame buffer: %d.\n",
				FILE_TAG, task->instIdx, ret);
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	} else {
		VLOG(ERR, "%s%02d Fail to dequeue audio input frame buffer: %d.\n",
			FILE_TAG, task->instIdx, ret);
	}

	return ret;
}

static void *mr_audio_encoder_thread(void *arg)
{
	hb_s32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	MRTaskContext *ctx = (MRTaskContext *)arg;

	if (ctx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	while ((ret == 0) && (ctx->audio_thread_finished == FALSE) &&
		(ctx->finished == FALSE) &&
		(ctx->audio_valid != FALSE)) {
		ret = mr_read_audio_frame(ctx);
		if ((ret != 0) && (ctx->stopping == FALSE)) {
			VLOG(ERR, "%s%02d Fail to encode audio frame:%d.\n", FILE_TAG, ctx->instIdx, ret);
			(void)MRTaskCallUserCBLocked(ctx, (hb_s32)MR_EVENT_ERROR,
				(hb_s32)MR_ERROR_AUDIO_CODEC, 0);
			break;
		}
		osal_msleep(THREAD_SCHED_TIME);	// To yield schedule
	}

	VLOG(INFO, "%s%02d Exit %s(ret=%d, stopping=%d, video finished=%d, "
		"finished=%d)!\n",
		FILE_TAG, ctx->instIdx, __FUNCTION__, ret, ctx->stopping,
		ctx->audio_thread_finished, ctx->finished);

	return NULL;
}

hb_s32 mr_audio_encoder_start(MRTaskContext *task)
{
	hb_s32 ret, thread_ret;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->audio_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL audio_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	ret = hb_mm_mc_start(&task->acodec_ctx, NULL);

	if (ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to start media codec(ret=%d).\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	thread_ret = pthread_create(&task->audio_encoder_thread, NULL,
			mr_audio_encoder_thread, (void *)task);
	if (thread_ret != 0) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_create ret(%d)\n",
			FILE_TAG, task->instIdx,
			__FUNCTION__, __LINE__, thread_ret);
		ret = HB_MEDIA_ERR_UNKNOWN;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 mr_audio_encoder_release(MRTaskContext *task)
{
	hb_s32 ret;
	void *status;
	media_codec_state_t codec_state = MEDIA_CODEC_STATE_UNINITIALIZED;

	if (task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	if (task->audio_valid == FALSE) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL audio_valid.\n",
			FILE_TAG, task->instIdx, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if (task->audio_encoder_thread != (pthread_t)0) {
		ret = pthread_join(task->audio_encoder_thread, &status);
		if (ret == 0) {
			task->audio_thread_finished = FALSE;
			task->audio_encoder_thread = 0;
		} else {
			VLOG(ERR, "%s%02d <%s:%d> Fail to pthread_join ret(%d)\n", FILE_TAG, task->instIdx,
				__FUNCTION__, __LINE__, ret);
		}
	}

	ret = hb_mm_mc_get_state(&task->acodec_ctx, &codec_state);
	if ((ret == 0) && (codec_state != MEDIA_CODEC_STATE_UNINITIALIZED)) {
		(void)hb_mm_mc_stop(&task->acodec_ctx);
		ret = hb_mm_mc_release(&task->acodec_ctx);
	}

#ifndef TEST_RECORDER_AUDIO
	if ((task->alsa_pcm != NULL) && (task->pcm_close != NULL)) {
		(*task->pcm_close)((struct pcm *)task->alsa_pcm);
		task->alsa_pcm = NULL;
	}
#else
	if (inputFp != NULL) {
		(void)fclose(inputFp);
		inputFp = NULL;
	}
#endif

	return ret;
}
