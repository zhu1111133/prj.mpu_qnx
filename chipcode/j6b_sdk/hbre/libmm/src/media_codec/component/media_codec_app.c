/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include "hb_media_error.h"
#include "media_codec_app.h"
#include "vdi/vdi_osal.h"

#define FILE_TAG "[MCAPP]"

#define NUM_CONCURRENT_COMPONENTS       3
#define DEFAULT_CORE_IDX                    0

/**
 * Purpose: Media Codec app context
 * Value:
 * Range: media_codec_app.c
 * Attention: NA
 */
static MCAppContext s_appCtx[MC_APP_TYPE_TOTAL];
/**
 * Purpose: Error status of media Codec app context
 * Value:
 * Range: media_codec_app.c
 * Attention: NA
 */
static Int32 MCErrorStatus = 0;
/**
 * Purpose: Mutex for media Codec app context
 * Value:
 * Range: media_codec_app.c
 * Attention: NA
 */
static pthread_mutex_t s_mutex = PTHREAD_MUTEX_INITIALIZER;
#ifdef X3
static hb_bool soc_is_x3e(char *chip_id)
{
	char p;
	uint32_t chipid3 = 0;
	hb_s32 size = 0;
	hb_s32 is_x3e = 0;

	size = (int32_t)strlen(chip_id);
	if (size > 6) {
		p = chip_id[size - HW_VERSION_BIT_FIELD];
		if ((p >= '0') && (p <= '9')) {
			chipid3 = (uint32_t)p - (uint32_t)'0';
		} else if ((p >= MIN_HW_VERSION_ECO_LOWER) && (p <= MAX_HW_VERSION_ECO_LOWER)) {
			chipid3 = (uint32_t)p - (uint32_t)MIN_HW_VERSION_ECO_LOWER + 0x0AU;
		} else if ((p >= MIN_HW_VERSION_ECO) && (p <= MAX_HW_VERSION_ECO)) {
			chipid3 = (uint32_t)p - (uint32_t)MIN_HW_VERSION_ECO + 0x0AU;
		}
		if (chipid3 == 0x7U) {
			is_x3e = 1;
		}
	}

	return (is_x3e != 0 ? TRUE : FALSE);
}
#endif
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCAppInitLocked(media_codec_id_t codecId)
{
	uint32_t taskSize = 0U;
	MCAppType type = MC_APP_NONE;
	type = MCTaskGetAppType(codecId);
	char *fmName = NULL;
	const char *fmPath = NULL;
	int32_t fd = -1;
	hb_s32 size = 0;
	void *tmp_enc_handle = NULL;
	void *tmp_dec_handle = NULL;
	int32_t core_idx;

/**
 * Purpose: Default firmware path
 * Value:
 * Range: media_codec_app.c
 * Attention: NA
 */
#ifdef __linux__
#ifdef J5
	char *s_fmPath = "/system/lib/firmware/libmm/";
#else
	char *s_fmPath = "/usr/hobot/lib/firmware/libmm/";
#endif
#elif defined(__QNX__)
	char *s_fmPath = "/system/lib/";
#else
#endif	/* end of __linux__ */
/**
 * Purpose: Default system env for firmware path
 * Value:
 * Range: media_codec_app.c
 * Attention: NA
 */
	const char *s_systemEnv = ENV_LIBMM_FM_PATH;

	if ((type <= MC_APP_NONE) || (type >= MC_APP_TYPE_TOTAL)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec type %d.\n",
			FILE_TAG, __FUNCTION__, __LINE__, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	core_idx = MCTaskGetCoreIdxFromCodecId(codecId);

	pthread_mutex_lock(&s_mutex);
	if (!s_appCtx[type].inited) {
		if (MCTaskGetAppTypeBase(codecId) == MC_APP_VIDEO) {
			taskSize = MAX_NUM_VPU_INSTANCE;
		} else if (MCTaskGetAppTypeBase(codecId) == MC_APP_JPEG) {
			taskSize = MAX_NUM_JPU_INSTANCE;
		} else {
			taskSize = MAX_NUM_AUDIO_INSTANCE;
			tmp_enc_handle = s_appCtx[type].ff_audio_enc_handle;
			tmp_dec_handle = s_appCtx[type].ff_audio_dec_handle;
		}

		osal_memset((void *)&s_appCtx[type], 0x00, (int32_t)sizeof(MCAppContext));
		osal_memset(s_appCtx[type].taskList, 0x00,
			(int32_t)sizeof(s_appCtx[type].taskList));
		osal_memset(s_appCtx[type].taskListKey, 0x00,
			(int32_t)sizeof(s_appCtx[type].taskListKey));

		s_appCtx[type].taskSize = taskSize;

		if (type == MC_APP_AUDIO) {
			s_appCtx[type].ff_audio_enc_handle = tmp_enc_handle;
			s_appCtx[type].ff_audio_dec_handle = tmp_dec_handle;
		}

		if (MCTaskGetAppTypeBase(codecId) == MC_APP_VIDEO) {
			/* Load firmware */
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			s_appCtx[type].productId = VPU_GetProductId(core_idx);

			switch (s_appCtx[type].productId) {
			case PRODUCT_ID_420:
				fmName = CORE_0_BIT_CODE_FILE_PATH;
				break;
			case PRODUCT_ID_521:
				fmName = CORE_6_BIT_CODE_FILE_PATH;
				break;
			default:
				VLOG(ERR, "%s <%s:%d> [core%02d] Unknown product id: %d\n", FILE_TAG, __FUNCTION__, __LINE__,
					core_idx, s_appCtx[type].productId);
				pthread_mutex_unlock(&s_mutex);
				return HB_MEDIA_ERR_UNKNOWN;
			}
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
			fmPath = osal_getenv(s_systemEnv);
			(void)snprintf(s_appCtx[type].fwPath, sizeof(s_appCtx[type].fwPath), "%s%s%s",
				fmPath, "/", fmName);
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			if (access(s_appCtx[type].fwPath, R_OK) != 0) {
				fmPath = s_fmPath;
				(void)snprintf(s_appCtx[type].fwPath, sizeof(s_appCtx[type].fwPath), "%s%s%s",
					fmPath, "/", fmName);
				if (access(s_appCtx[type].fwPath, R_OK) != 0) {
					VLOG(ERR, "%s <%s:%d> [HW%02d] No fimware %s in %s or env %s(%s)\n", FILE_TAG, __FUNCTION__, __LINE__,
						core_idx, fmName, s_fmPath, s_systemEnv, osal_getenv(s_systemEnv));
					pthread_mutex_unlock(&s_mutex);
					return HB_MEDIA_ERR_INVALID_PARAMS;
				}
			}
		}

		osal_memset(s_appCtx[type].chip_id_str, 0x00,
			sizeof(s_appCtx[type].chip_id_str));
		fd = open(CHIP_ID_PATH, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
		if (fd >= 0) {
			size = (int32_t)read(fd, s_appCtx[type].chip_id_str,
				sizeof(s_appCtx[type].chip_id_str));
			if (size > 0) {
				s_appCtx[type].chip_id_str[size - 1] = '\0';
			} else if (size == 0) {
				s_appCtx[type].chip_id_str[size] = '\0';
			} else {
				VLOG(ERR, "%s <%s:%d> Read failed\n", FILE_TAG, __FUNCTION__, __LINE__);
			}
			close(fd);
		}
		s_appCtx[type].inited = TRUE;
		VLOG(INFO, "%s Success to initialize codec application(core=%d, task size = %d).\n",
			FILE_TAG, core_idx, s_appCtx[type].taskSize);
	} else {
		VLOG(INFO, "%s Codec application has been initialized(core=%d, task size = %d).\n",
			FILE_TAG, core_idx, s_appCtx[type].taskSize);
	}
	pthread_mutex_unlock(&s_mutex);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCAppAddTaskLocked(MCTaskContext * taskCtx)
{
	uint32_t idx = 0;
	MCAppType type;
	int32_t id;
	void *key;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid codec task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	type = MCTaskGetAppType(taskCtx->id);
	id = taskCtx->instIdx;
	key = taskCtx->key;

	if (type <= MC_APP_NONE || type >= MC_APP_TYPE_TOTAL) {
		VLOG(ERR, "%s <%s:%d> Invalid app type %d.\n",
			FILE_TAG, __FUNCTION__, __LINE__, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((id < 0) || (id >= (int32_t)s_appCtx[type].taskSize) || (key == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec parameters(id=%d, key=%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, key);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&s_mutex);
	if (!s_appCtx[type].inited) {
		VLOG(ERR, "%s <%s:%d> The codec app isn't initialized.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	if (s_appCtx[type].numTasks >= s_appCtx[type].taskSize) {
		VLOG(ERR, "%s <%s:%d> The codec task list is full.\n", FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}

	// allocate instance id for audio type
	if (type == MC_APP_AUDIO) {
		for (idx = 0; idx < s_appCtx[type].taskSize; idx++) {
			if ((s_appCtx[type].taskListKey[idx] == NULL) &&
				(s_appCtx[type].taskList[idx] == NULL)) {
				break;
			}
		}
		if (idx == s_appCtx[type].taskSize) {
			VLOG(ERR, "%s <%s:%d> Fail to allocate codec task instance.\n", FILE_TAG, __FUNCTION__, __LINE__);
			pthread_mutex_unlock(&s_mutex);
			return HB_MEDIA_ERR_NO_FREE_INSTANCE;
		}
		taskCtx->instIdx = (int32_t)idx;
		id = taskCtx->instIdx;
	}

	taskCtx->oneTimeRun = TRUE;
	taskCtx->appCtx = &(s_appCtx[type]);
	taskCtx->product_id = s_appCtx[type].productId;
#ifdef X3
	if (soc_is_x3e(s_appCtx[type].chip_id_str)) {
		taskCtx->chip_id = CHIP_ID_X3E;
	} else {
		taskCtx->chip_id = CHIP_ID_NONE;
	}
#else
	taskCtx->chip_id = CHIP_ID_NONE;
#endif
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
	s_appCtx[type].taskList[id] = taskCtx;
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
	s_appCtx[type].taskListKey[id] = key;
	s_appCtx[type].numTasks++;
	VLOG(INFO, "%s Success to add codec task(task=%p, core=%d, inst=%d) to app(total task=%d).\n",
		FILE_TAG, taskCtx, taskCtx->coreIdx, id, s_appCtx[type].numTasks);
	pthread_mutex_unlock(&s_mutex);

	MCTaskIncRef(taskCtx);

	return 0;
}

Int32 MCAppDeleteTaskLocked(MCTaskContext * taskCtx)
{
	MCAppType type;
	int32_t id;
	void *key;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid codec task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	type = MCTaskGetAppType(taskCtx->id);
	id = taskCtx->instIdx;
	key = taskCtx->key;

	if (type <= MC_APP_NONE || type >= MC_APP_TYPE_TOTAL) {
		VLOG(ERR, "%s <%s:%d> Invalid codec type %d.\n",
			FILE_TAG, __FUNCTION__, __LINE__, type);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	if ((id < 0) || (id >= (int32_t)s_appCtx[type].taskSize) || (key == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec parameters(id=%d, key=%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, id, key);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	pthread_mutex_lock(&s_mutex);
	if (!s_appCtx[type].inited) {
		VLOG(ERR, "%s <%s:%d> The codec app isn't initialized.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	s_appCtx[type].taskList[id] = NULL;
	s_appCtx[type].taskListKey[id] = NULL;
	s_appCtx[type].numTasks--;
	VLOG(INFO, "%s Success to delete codec task(task=%p, core=%d, inst=%d) from app(total task=%d).\n",
		FILE_TAG, taskCtx, taskCtx->coreIdx, id, s_appCtx[type].numTasks);
	pthread_mutex_unlock(&s_mutex);

	MCTaskDecRef(taskCtx);

	return 0;
}

void MCAppStop(void)
{
	return;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void MCErrorSet(Int32 val)
{
	MCErrorStatus = val;
}

Int32 MCErrorGet(void)
{
	return MCErrorStatus;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
MCTaskQueryError MCAPPGetTaskLocked(media_codec_context_t * context,
				    MCTaskContext ** pTask)
{
	MCAppType type = MC_APP_NONE;
	MCTaskQueryError ret = MC_TASK_EXIST;

	if ((context == NULL) || (pTask == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid context(%p) or pTask(%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, context, pTask);
		return MC_TASK_INVALID_PARAMS;
	}

	if ((context->codec_id <= MEDIA_CODEC_ID_NONE) ||
		(context->codec_id >= MEDIA_CODEC_ID_TOTAL)) {
		VLOG(ERR, "%s <%s:%d> Invalid codec id(%d).\n",
			FILE_TAG, __FUNCTION__, __LINE__, context->codec_id);
		return MC_TASK_INVALID_PARAMS;
	}
	type = MCTaskGetAppType(context->codec_id);
	if (type <= MC_APP_NONE || type >= MC_APP_TYPE_TOTAL) {
		// slient
		return MC_TASK_WRONG_APP_TYPE;
	}

	pthread_mutex_lock(&s_mutex);
	if (!s_appCtx[type].inited) {
		// slient
		pthread_mutex_unlock(&s_mutex);
		return MC_TASK_NOT_EXIST;
	}

	*pTask = NULL;
	//case 1 old context and old instIdx
	if ((context->instance_index >= 0) &&
		(context->instance_index < (int32_t)s_appCtx[type].taskSize) &&
		(s_appCtx[type].taskListKey[context->instance_index] == context)) {
		*pTask = s_appCtx[type].taskList[context->instance_index];
		if (*pTask == NULL) {
			ret = MC_TASK_NOT_EXIST;
		} else {
			ret = MC_TASK_EXIST;
			MCTaskIncRef(*pTask);
		}
	} else {
		uint32_t i, j;
		for (i = (uint32_t)MC_APP_VIDEO; i < (uint32_t)MC_APP_TYPE_TOTAL; i++) {
			if (!s_appCtx[i].inited)
				continue;
			for (j = 0; j < s_appCtx[i].taskSize; j++) {
				if ((s_appCtx[i].taskListKey[j] == context) &&
					(s_appCtx[i].taskList[j] != NULL)) {
					if (i == (uint32_t)type) {
						ret = MC_TASK_WRONG_INST_IDX;
					} else {
						ret = MC_TASK_WRONG_APP_TYPE;
					}
					break;
				}
			}
			//case 2 old context and wrong instIdx or wrong app type
			if (j < s_appCtx[i].taskSize) {
				break;
			}
		}
		//case 3 new context
		if (i == (uint32_t)MC_APP_TYPE_TOTAL) {
			ret = MC_TASK_NOT_EXIST;
		}
	}
	pthread_mutex_unlock(&s_mutex);

	return ret;
}

void *MCAPPLoadSymbol(void *handle, const char *symbol_name)
{
	void *symbol_ptr = NULL;
	char *media_codec_error = NULL;

	if ((handle == NULL) || (symbol_name == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid symbol handle(%p) or symbol name(%p)!\n",
			FILE_TAG, __FUNCTION__, __LINE__, handle, symbol_name);
		return NULL;
	}
#ifdef __QNX__
	dlerror();	/* clear old error for safe. */
#endif
	symbol_ptr = dlsym(handle, symbol_name);
	media_codec_error = dlerror();
	if (media_codec_error != NULL) {
		VLOG(ERR, "%s <%s:%d> Fail to dlsym %s(media_codec_error %s)!\n",
			FILE_TAG, __FUNCTION__, __LINE__, symbol_name, media_codec_error);
		return NULL;
	}

	return symbol_ptr;
}

Int32 MCAPPRegisterAudioEncoder(hb_s32 *handle,
		mc_audio_encode_param_t *encoder) {
	Int32 ret = 0;
	MCAppType type = MC_APP_AUDIO;

	pthread_mutex_lock(&s_mutex);
	if (s_appCtx[type].ff_audio_enc_handle == NULL) {
		s_appCtx[type].ff_audio_enc_handle = dlopen(LIB_FF_MEDIA_PATH,
			RTLD_LAZY);
		if (s_appCtx[type].ff_audio_enc_handle == NULL) {
			VLOG(ERR, "%s <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			pthread_mutex_unlock(&s_mutex);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	s_appCtx[type].audioFunc.ff_register_audio_encoder =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(s_appCtx[type].ff_audio_enc_handle, MC_AUDIO_REGISTER_ENCODER);
	if (s_appCtx[type].audioFunc.ff_register_audio_encoder == NULL) {
		dlclose(s_appCtx[type].ff_audio_enc_handle);
		s_appCtx[type].ff_audio_enc_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	ret = s_appCtx[type].audioFunc.ff_register_audio_encoder(handle,
			encoder);
	if (ret < 0 && ret != HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
		dlclose(s_appCtx[type].ff_audio_enc_handle);
		s_appCtx[type].ff_audio_enc_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return ret;
	}

	pthread_mutex_unlock(&s_mutex);
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCAPPUnregisterAudioEncoder(hb_s32 handle) {
	Int32 ret = 0;
	MCAppType type = MC_APP_AUDIO;

	pthread_mutex_lock(&s_mutex);
	if (s_appCtx[type].ff_audio_enc_handle == NULL) {
		s_appCtx[type].ff_audio_enc_handle = dlopen(LIB_FF_MEDIA_PATH,
			RTLD_LAZY);
		if (s_appCtx[type].ff_audio_enc_handle == NULL) {
			VLOG(ERR, "%s <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			pthread_mutex_unlock(&s_mutex);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	s_appCtx[type].audioFunc.ff_unregister_audio_encoder =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		(int32_t (*)(int32_t))MCAPPLoadSymbol(s_appCtx[type].ff_audio_enc_handle,
		MC_AUDIO_UNREGISTER_ENCODER);
	if (s_appCtx[type].audioFunc.ff_unregister_audio_encoder == NULL) {
		dlclose(s_appCtx[type].ff_audio_enc_handle);
		s_appCtx[type].ff_audio_enc_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	ret = s_appCtx[type].audioFunc.ff_unregister_audio_encoder(handle);
	if (ret < 0) {
		dlclose(s_appCtx[type].ff_audio_enc_handle);
		s_appCtx[type].ff_audio_enc_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return ret;
	}

	if (s_appCtx[type].ff_audio_enc_handle != NULL) {
		dlclose(s_appCtx[type].ff_audio_enc_handle);
		s_appCtx[type].ff_audio_enc_handle = NULL;
	}

	pthread_mutex_unlock(&s_mutex);

	return 0;
}

Int32 MCAPPRegisterAudioDecoder(hb_s32 *handle,
		mc_audio_decode_param_t *decoder) {
	Int32 ret = 0;
	MCAppType type = MC_APP_AUDIO;

	pthread_mutex_lock(&s_mutex);
	if (s_appCtx[type].ff_audio_dec_handle == NULL) {
		s_appCtx[type].ff_audio_dec_handle = dlopen(LIB_FF_MEDIA_PATH,
			RTLD_LAZY);
		if (s_appCtx[type].ff_audio_dec_handle == NULL) {
			VLOG(ERR, "%s <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			pthread_mutex_unlock(&s_mutex);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	s_appCtx[type].audioFunc.ff_register_audio_decoder =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(s_appCtx[type].ff_audio_dec_handle, MC_AUDIO_REGISTER_DECODER);
	if (s_appCtx[type].audioFunc.ff_register_audio_decoder == NULL) {
		dlclose(s_appCtx[type].ff_audio_dec_handle);
		s_appCtx[type].ff_audio_dec_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	ret = s_appCtx[type].audioFunc.ff_register_audio_decoder(handle,
			decoder);
	if (ret < 0 && ret != HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
		dlclose(s_appCtx[type].ff_audio_dec_handle);
		s_appCtx[type].ff_audio_dec_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return ret;
	}

	pthread_mutex_unlock(&s_mutex);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 MCAPPUnregisterAudioDecoder(hb_s32 handle) {
	Int32 ret = 0;
	MCAppType type = MC_APP_AUDIO;

	pthread_mutex_lock(&s_mutex);
	if (s_appCtx[type].ff_audio_dec_handle == NULL) {
		s_appCtx[type].ff_audio_dec_handle = dlopen(LIB_FF_MEDIA_PATH,
			RTLD_LAZY);
		if (s_appCtx[type].ff_audio_dec_handle == NULL) {
			VLOG(ERR, "%s <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			pthread_mutex_unlock(&s_mutex);
			return HB_MEDIA_ERR_CODEC_NOT_FOUND;
		}
	}

	s_appCtx[type].audioFunc.ff_unregister_audio_decoder =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(s_appCtx[type].ff_audio_dec_handle,
			MC_AUDIO_UNREGISTER_DECODER);
	if (s_appCtx[type].audioFunc.ff_unregister_audio_decoder == NULL) {
		dlclose(s_appCtx[type].ff_audio_dec_handle);
		s_appCtx[type].ff_audio_dec_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return HB_MEDIA_ERR_CODEC_NOT_FOUND;
	}

	ret = s_appCtx[type].audioFunc.ff_unregister_audio_decoder(handle);
	if (ret < 0) {
		dlclose(s_appCtx[type].ff_audio_dec_handle);
		s_appCtx[type].ff_audio_dec_handle = NULL;
		pthread_mutex_unlock(&s_mutex);
		return ret;
	}

	if (s_appCtx[type].ff_audio_dec_handle != NULL) {
		dlclose(s_appCtx[type].ff_audio_dec_handle);
		s_appCtx[type].ff_audio_dec_handle = NULL;
	}

	pthread_mutex_unlock(&s_mutex);

	return 0;
}
