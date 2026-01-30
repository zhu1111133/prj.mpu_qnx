/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_TASK_H
#define HB_MEDIA_CODEC_TASK_H

#include "inc/hb_media_codec.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_video.h"
#include "media_codec/component/media_codec_jpeg.h"
#include "media_codec/component/media_codec_audio.h"
#include "video_component_encoder/video_encoder_listener.h"
#include "video_component_decoder/video_decoder_listener.h"
#include "jpeg_component_encoder/jpeg_encoder_listener.h"
#include "jpeg_component_decoder/jpeg_decoder_listener.h"
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"

#define CHIP_ID_PATH "/sys/class/socinfo/chip_id"

#define MAX_TASKS_IN_APP            64
#define MAX_COMPONENTS_IN_TASK      6U
#define DEFAULT_TASK_PRIORITY       19
#define HIGH_TASK_PRIORITY          20

typedef enum {
	CHIP_ID_NONE,
	CHIP_ID_X3E,
	CHIP_ID_TOTAL,
}MCChipID;

typedef enum {
	MC_APP_NONE = -1,
	MC_APP_VIDEO = 0,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	MC_APP_VIDEO_HW1,
	MC_APP_VIDEO_HW2,
#endif
	MC_APP_JPEG,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	MC_APP_JPEG_HW1,
	MC_APP_JPEG_HW2,
#endif
	MC_APP_AUDIO,
	MC_APP_TYPE_TOTAL
} MCAppType;

typedef enum {
	MC_TASK_EXIST,
	MC_TASK_INVALID_PARAMS,
	MC_TASK_WRONG_INST_IDX,
	MC_TASK_WRONG_APP_TYPE,
	MC_TASK_NOT_EXIST,
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	MC_TASK_WRONG_CMD_PRIO
#endif
} MCTaskQueryError;

typedef enum {
	MC_TASK_DONE,
	MC_TASK_RUNNING,
	MC_TASK_ERROR
} MCTaskWaitState;

typedef struct MCAppContext {
	Uint32 numTasks;
	struct MCTaskContext *taskList[MAX_TASKS_IN_APP];
	void *taskListKey[MAX_TASKS_IN_APP];
	Uint32 taskSize;
	ProductId productId;
	Uint8 *fmAddr;
	Uint32 fmSizeInWord;
	char fwPath[MAX_FILE_PATH];
	BOOL inited;
	void *ff_audio_enc_handle;
	void *ff_audio_dec_handle;
	ff_media_audio_func_t audioFunc;
	char chip_id_str[MAX_FILE_PATH];
} MCAppContext;

typedef struct MCAppConfig {
	char fwpath[MAX_FILE_PATH];
} MCAppConfig;

typedef struct MCTaskContext {
	volatile Int32 refCount;
	Uint32 numComponents;
	void *componentList[MAX_COMPONENTS_IN_TASK];
	MCAppContext *appCtx;
	MCAppType type;			// base app type
	media_codec_id_t id;
	void *key;
	BOOL isEncoder;
	int32_t instIdx;
	int32_t coreIdx;
	int32_t pollFd;
	BOOL stop;
	BOOL oneTimeRun;
	BOOL terminate;
	BOOL releasing;
	BOOL componentsConnected;
	osal_mutex_attr_t lockAttr;
	pthread_condattr_t cond_attr;
	osal_mutex_t stateLock;
	media_codec_state_t taskState;
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
	hb_s32 error;
	VideoEncListenerCtx videoEncLsnCtx;
	VideoDecListenerCtx videoDecLsnCtx;
	JpgEncListenerCtx jpgEncLsnCtx;
	JpgDecListenerCtx jpgDecLsnCtx;
	mc_component_config config;
	osal_mutex_t mutexLock;
	osal_mutex_t statusLock;
	osal_mutex_t inputMutexLock;
	osal_mutex_t outputMutexLock;
	mc_inter_status_t status;
	pthread_mutex_t dynamicParamsMutexLock;
	pthread_cond_t dynamicParamsConfiguredCond;
	pthread_cond_t inputDequeueCond;
	pthread_cond_t inputQueueCond;
	pthread_cond_t outputDequeueCond;
	pthread_cond_t outputQueueCond;
	pthread_cond_t userDataCond;
	media_codec_callback_t userCallback;
	void *userdata;
	media_codec_callback_t vlcBufCallback;
	void *vlcUserdata;
	mc_user_status_t userStatus;
	BOOL userStatusEnable;
	ProductId product_id;
	MCChipID chip_id;
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	mc_video_cmd_prio_t priority;
#endif
} MCTaskContext;

typedef void (*MCTaskListener) (MCTaskContext * task, void *context);

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	MCAppType MCTaskGetAppType(media_codec_id_t codec_id);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	MCAppType MCTaskGetAppTypeBase(media_codec_id_t codec_id);
	media_codec_id_t MCTaskGetCodecTypeBase(media_codec_id_t codec_id);
	int32_t MCTaskGetCoreIdxFromCodecId(media_codec_id_t codec_id);
#else
	#define MCTaskGetAppTypeBase	MCTaskGetAppType
	#define MCTaskGetCodecTypeBase(codec_id)		(codec_id)
	#define MCTaskGetCoreIdxFromCodecId(codec_id)	(DEFAULT_CORE_IDX)
#endif

	void MCTaskIncRef(MCTaskContext * task);
	MCTaskContext *MCTaskCreate(void);
	void MCTaskDecRef(MCTaskContext * task);
	Int32 MCTaskInitLocked(MCTaskContext * task, media_codec_id_t id,
			BOOL encoder, void *key);
	Int32 MCTaskConfigureLocked(MCTaskContext * task,
			media_codec_context_t * context);
	Int32 MCTaskRegisterListernerLocked(MCTaskContext * task,
			const media_codec_callback_t *userCallback, void *userdata,
			media_codec_context_t * context);
	Int32 MCTaskRegisterVLCBufListernerLocked(
			MCTaskContext * task,
			const media_codec_callback_t *userCallback, void *userdata,
			media_codec_context_t * context);
	Int32 MCTaskStartLocked(MCTaskContext * task,
			const mc_av_codec_startup_params_t * info);
	Int32 MCTaskStopLocked(MCTaskContext * task);
	Int32 MCTaskPauseLocked(MCTaskContext * task);
	Int32 MCTaskFlushLocked(MCTaskContext * task);
	Int32 MCTaskRelease(MCTaskContext * task);
	Int32 MCTaskGetStateLocked(MCTaskContext * task,
			media_codec_state_t * state);
	Int32 MCTaskGetStatusLocked(MCTaskContext * task,
			media_codec_context_t * context,
			mc_inter_status_t * state);
	Int32 MCTaskDequeueInputBufferLocked(MCTaskContext * task,
			media_codec_buffer_t * buffer, hb_s32 timeout);
	Int32 MCTaskQueueInputBufferLocked(MCTaskContext * task,
			media_codec_buffer_t * buffer, hb_s32 timeout);
	Int32 MCTaskDequeueOutputBufferLocked(MCTaskContext * task,
			media_codec_buffer_t * buffer,
			media_codec_output_buffer_info_t * info, hb_s32 timeout);
	Int32 MCTaskQueueOutputBufferLocked(MCTaskContext * task,
			media_codec_buffer_t * buffer, hb_s32 timeout);
	Int32 MCTaskGetConfig(MCTaskContext * task,
			media_codec_context_t * context,
			ENC_CONFIG_MESSAGE message, void *params);
	Int32 MCTaskSetConfig(MCTaskContext * task,
			media_codec_context_t * context,
			ENC_CONFIG_MESSAGE message, const void *params);
	hb_s32 MCTaskSetLongtermRefConfig(MCTaskContext * task,
			const mc_video_longterm_ref_mode_t * params, ComponentImpl * comp);
	hb_s32 MCTaskSetIntraRefreshConfig(MCTaskContext * task,
			const mc_video_intra_refresh_params_t * params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetRateControlConfig(MCTaskContext * task,
			const mc_rate_control_params_t * params,
			ComponentImpl * comp, Int32 width, Int32 height);
	hb_s32 MCTaskSetTransRateConfig(MCTaskContext * task,
			const hb_u32 * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetMjpegRateControlConfig(MCTaskContext * task,
			const mc_rate_control_params_t * params,
			ComponentImpl * comp, Int32 width, Int32 height);
	hb_s32 MCTaskSetDeblkFilterConfig(MCTaskContext * task,
			const mc_video_deblk_filter_params_t * params,
			ComponentImpl * comp,  media_codec_id_t id);
	hb_s32 MCTaskSetSAOConfig(MCTaskContext * task,
			const mc_h265_sao_params_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetEntropyConfig(MCTaskContext * task,
			const mc_h264_entropy_params_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetVUIConfig(MCTaskContext * task,
			const mc_video_vui_params_t * params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetVUITimingConfig(MCTaskContext * task,
			const mc_video_vui_timing_params_t * params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetSliceConfig(MCTaskContext * task,
			const mc_video_slice_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			int32_t width, int32_t height);
	hb_s32 MCTaskInsertUserData(MCTaskContext * task,
			const mc_external_user_data_info_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskInsertJpegUserData(MCTaskContext * task,
			const mc_external_user_data_info_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskRequestIdr(MCTaskContext * task, ComponentImpl * comp,
			media_codec_id_t id);
	hb_s32 MCTaskEnableIdr(MCTaskContext * task, const hb_s32 *params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskRequestIdrHeader(MCTaskContext * task,
			const hb_u32 *force_header, ComponentImpl * comp);
	hb_s32 MCTaskSkipPic(MCTaskContext * task, ComponentImpl * comp,
			const hb_s32 *index, hb_u32 fbcount);
	hb_s32 MCTaskSet3DNRConfig(MCTaskContext * task,
			const mc_video_3dnr_enc_params_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetSmartBgConfig(MCTaskContext * task,
			const mc_video_smart_bg_enc_params_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetMonochromaConfig(MCTaskContext * task,
			const mc_video_monochroma_params_t *params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetPredUnitConfig(MCTaskContext * task,
			const mc_video_pred_unit_params_t * params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetTransformConfig(MCTaskContext * task,
			const mc_video_transform_params_t * params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetROIConfig(MCTaskContext * task,
			const mc_video_roi_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height);
	hb_s32 MCTaskSetROIAvgQPConfig(MCTaskContext * task,
			const hb_u32 * params, ComponentImpl * comp);
	hb_s32 MCTaskSetROIConfigEx(MCTaskContext * task,
			const mc_video_roi_params_ex_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height);
	hb_s32 MCTaskSetModeDecisionConfig(MCTaskContext * task,
			const mc_video_mode_decision_params_t * params,
			ComponentImpl * comp);
	hb_s32 MCTaskSetEncodeModeConfig(MCTaskContext * task,
			hb_s32 params, ComponentImpl * comp);
	hb_s32 MCTaskSetMJPEGSliceConfig(MCTaskContext * task,
			const mc_video_slice_params_t * params,
			ComponentImpl * comp, media_codec_id_t id,
			Int32 width, Int32 height);
	hb_s32 MCTaskSetMJPEGConfig(MCTaskContext * task,
			const mc_mjpeg_enc_params_t * params,
			ComponentImpl * comp, Int32 width, Int32 height);
	hb_s32 MCTaskSetJPEGConfig(MCTaskContext * task,
			const mc_jpeg_enc_params_t * params,
			ComponentImpl * comp, mc_video_codec_enc_params_t *encParam);
	hb_s32 MCTaskSetCameraInfo(MCTaskContext * task,
			const mc_video_cam_info_t *params, ComponentImpl * comp);
	hb_s32 MCTaskOpenFdLocked(MCTaskContext * task, media_codec_id_t id,
			Int32 * fd);
	hb_s32 MCTaskCloseFdLocked(MCTaskContext * task, media_codec_id_t id,
			Int32 fd);
	hb_s32 MCTaskSetErrorStateLocked(MCTaskContext * task, hb_s32 err);
	hb_s32 MCTaskGetUserData(MCTaskContext * task,
			mc_user_data_buffer_t * params, hb_s32 timeout);
	hb_s32 MCTaskReleaseUserData(MCTaskContext * task,
			const mc_user_data_buffer_t * params);
	hb_s32 MCTaskEnableExpHeader(MCTaskContext * task, const hb_s32 *params,
			ComponentImpl * comp, media_codec_id_t id);
	hb_s32 MCTaskSetStatusLocked(MCTaskContext * task,
			media_codec_context_t * context,
			mc_user_status_t * status);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_TASK_H */
