/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <dlfcn.h>
#include <string.h>
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_component.h"
#include "media_codec/component/media_codec_component_list.h"
#include "misc/debug.h"
#define FILE_TAG "[AudioDecoder]"

typedef enum {
	AUDIO_DEC_STATE_NONE,
	AUDIO_DEC_STATE_OPEN_DECODER,
	AUDIO_DEC_STATE_INIT_SEQ,
	AUDIO_DEC_STATE_DECODING,
	DEC_STATE_CLOSE,
} AudioDecDecoderState;

typedef struct {
	Int32 instIdx;
	void *handle;
	mc_audio_decode_param_t ffParam;
	mc_audio_codec_dec_params_t decParam;
	ParamDecFB fbBuf;
	Int32 frameSize;
	Uint32 frameIdx;
	Queue *decOutQ;
	AudioDecDecoderState state;
	BOOL stateDoing;
	Uint64 decodedAddr;
	Uint32 cyclePerTick;
	media_codec_id_t codecId;
	ff_media_audio_func_t audioFunc;
	void *ff_audio_dec_handle;
} AudioDecDecoderCtx;

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL decodeAudioStream(ComponentImpl * com, PortContainerAudio * in,
				PortContainerAudioDec * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	Int32 ret = 0;
	Int32 outlen = 0;
	ctx->stateDoing = TRUE;
	mc_audio_frame_buffer_info_t frame = {0};

	if ((out != NULL) && (out->buf.virt_addr != 0U)) {
		Queue_Enqueue(ctx->decOutQ, (void *)&out->buf);
		osal_memset(&out->buf, 0x00, sizeof(vpu_buffer_t));
	}

	if ((in != NULL) && (out != NULL) && Queue_Get_Cnt(ctx->decOutQ) > 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		vpu_buffer_t *buf = (vpu_buffer_t *) Queue_Peek(ctx->decOutQ);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		frame.vir_ptr = (uint8_t *)buf->virt_addr;
		frame.phy_ptr = buf->phys_addr;
		frame.size = buf->size;
		frame.pts = in->pts;
		frame.frame_end = in->last;
		// TODO do decoding and get output info
		if (in->size > 0U) {
			ret = ctx->ffParam.ff_audio_decode_frame(ctx->handle,
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					(uint8_t *)in->buf.virt_addr, (Int32)in->size,
					&frame, &outlen);
		}
		if (ret == 0) {
			Queue_Dequeue(ctx->decOutQ);
			frame.size = (uint32_t)outlen;
			out->buf = *buf;
			out->outInfo = frame;
			out->outInfo.pts = frame.pts;
			ctx->frameIdx++;
			in->reuse = FALSE;
			out->reuse = FALSE;
			if (in->last) {
				out->last = in->last;
				com->terminate = TRUE;
			}
			ctx->decodedAddr = in->buf.virt_addr;
			VLOG(INFO, "%s%02d Component %s InstIdx %d FrameIdx %d Pts %ld Size %u "
				"SampleRate %d SampleFmt %d ChannelLayout %s.\n", FILE_TAG,
				ctx->instIdx,
				com->name, com->instIdx, ctx->frameIdx, out->outInfo.pts,
				out->outInfo.size,
				out->outInfo.sample_rate, out->outInfo.sample_fmt,
				out->outInfo.channel_layout == MC_AV_CHANNEL_LAYOUT_MONO ?
				"mono" :
				(out->outInfo.channel_layout == MC_AV_CHANNEL_LAYOUT_STEREO ?
					"stereo" : "none"));
		} else {
			return FALSE; // TODO retry?
		}
	}

	return TRUE;
}

static CNMComponentParamRet AudioDecGetParamAudioDecoder(ComponentImpl * from,
			ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	PortContainerAudio *container = NULL;
	vpu_buffer_t vb;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (data == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL data.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (ctx->handle == NULL) {
		VLOG(INFO, "%s%02d <%s:%d> Invalid NULL handle.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	switch (commandType) {
	case GET_PARAM_COM_IS_CONTAINER_CONUSUMED:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		container = (PortContainerAudio *) data;
		vb = container->buf;
		if (((vb.virt_addr <= ctx->decodedAddr) &&
			(ctx->decodedAddr < (vb.virt_addr + vb.size))) ||
			(container->size == 0U)) {
			container->consumed = TRUE;
			ctx->decodedAddr = 0;
		}
		break;
	case GET_PARAM_DEC_FRAME_BUF_SIZE:
		if (ctx->frameSize == 0) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(Uint32 *) data = (Uint32)ctx->frameSize;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet AudioDecSetParamAudioDecoder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	CNMComponentParamRet paramRet = CNM_COMPONENT_PARAM_SUCCESS;

	switch (commandType) {
	default:
		VLOG(ERR, "%s%02d Unknown SetParameterCMD Type : %d\n", FILE_TAG, ctx->instIdx, commandType);
		paramRet = CNM_COMPONENT_PARAM_FAILURE;
		break;
	}

	return paramRet;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL openAudioDecoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;

	Int32 ret = 0;
	ctx->stateDoing = TRUE;

	ret = ctx->audioFunc.ff_get_audio_decoder((void *)&ctx->ffParam, ctx->codecId);
	if ((ret < 0) || (ctx->ffParam.ff_audio_open_decoder == NULL) ||
		(ctx->ffParam.ff_audio_decode_frame == NULL) ||
		(ctx->ffParam.ff_audio_close_decoder == NULL)) {
		VLOG(ERR, "%s%02d Fail to get audio decoder(ret=%d).\n", FILE_TAG, ctx->instIdx, ret);
		return FALSE;
	}
	ret = ctx->ffParam.ff_audio_open_decoder((void*)&ctx->decParam, &ctx->handle);

	if ((ret != 0) || (ctx->handle == NULL)) {
		VLOG(ERR, "%s%02d Fail to open audio decoder(ret=%d).\n", FILE_TAG, ctx->instIdx, ret);
		return FALSE;
	}

	if (ctx->decParam.internal_frame_size <= 0) {
		VLOG(ERR, "%s%02d Invalid audio frame size.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	ctx->frameSize = ctx->decParam.internal_frame_size;
	ctx->stateDoing = FALSE;

	return TRUE;
}

static BOOL AudioDecExecuteAudioDecoder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	BOOL ret = FALSE;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	switch (ctx->state) {
	case AUDIO_DEC_STATE_DECODING:
		ret = decodeAudioStream(com, (PortContainerAudio *) in,
				(PortContainerAudioDec *) out);
		break;
	default:
		ret = FALSE;
		break;
	}

	if ((ret == FALSE) || (com->terminate == TRUE)) {
		if (out != NULL) {
			out->reuse = FALSE;
			out->last = TRUE;
		}
	}

	return ret;
}

static BOOL AudioDecPrepareAudioDecoder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	CNMComponentParamRet ret;
	BOOL success;
	Uint32 i;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	if (done == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL done.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	*done = FALSE;

	ret = ComponentGetParameter(com, com->sinkPort.connectedComponent,
			GET_PARAM_RENDERER_FRAME_BUF, &ctx->fbBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	ctx->decOutQ = Queue_Create(ctx->fbBuf.num, (uint32_t)sizeof(vpu_buffer_t));
	if (ctx->decOutQ == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate dec output queue.\n",
			FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	for (i = 0; i < ctx->fbBuf.num; i++) {
		Queue_Enqueue(ctx->decOutQ, (void *)&ctx->fbBuf.bs[i]);
	}
	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioDecReleaseAudioDecoder(ComponentImpl * com)
{
	// Nothing to do
}

static BOOL AudioDecDestroyAudioDecoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	BOOL success = TRUE;

	if (ctx != NULL) {
		if (ctx->handle != NULL) {
			ctx->ffParam.ff_audio_close_decoder(ctx->handle);
		}

		if (ctx->decOutQ != NULL) {
			Queue_Destroy(ctx->decOutQ);
		}

		if (ctx->ff_audio_dec_handle != NULL) {
			dlclose(ctx->ff_audio_dec_handle);
		}

		VLOG(TRACE, "%s%02d Success to Destroy %s.\n", FILE_TAG, ctx->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return success;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component AudioDecCreateAudioDecoder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	AudioDecDecoderCtx *ctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioDecDecoderCtx *) osal_malloc(sizeof(AudioDecDecoderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioDecDecoderCtx.\n", FILE_TAG, com->instIdx);
		return NULL;
	}
	osal_memset(ctx, 0, sizeof(AudioDecDecoderCtx));

	ctx->cyclePerTick = 32768;
	if (ctx->ff_audio_dec_handle == NULL) {
		ctx->ff_audio_dec_handle = dlopen(LIB_FF_MEDIA_PATH, RTLD_LAZY);
		if (ctx->ff_audio_dec_handle == NULL) {
			VLOG(ERR, "%s%02d <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			osal_free(ctx);
			return NULL;
		}
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ctx->audioFunc.ff_get_audio_decoder =
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(ctx->ff_audio_dec_handle, "ff_get_audio_decoder");
	if (ctx->audioFunc.ff_get_audio_decoder == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to dlsym ff_get_audio_decoder error %s!\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__, dlerror());
		dlclose(ctx->ff_audio_dec_handle);
		osal_free(ctx);
		return NULL;
	}

	ctx->decParam = componentParam->audioDecParam;
	ctx->codecId = componentParam->codecId;
	ctx->state = AUDIO_DEC_STATE_OPEN_DECODER;

	com->context = ctx;
	if (ctx->state == AUDIO_DEC_STATE_OPEN_DECODER) {
		BOOL retV = openAudioDecoder(com);
		if (retV == TRUE) {
			ctx->state = AUDIO_DEC_STATE_DECODING;
			VLOG(INFO, "%s%02d Component %s enters into AUDIO_DEC_STATE_DECODING.\n",
				FILE_TAG, ctx->instIdx,	com->name);
		} else {
			dlclose(ctx->ff_audio_dec_handle);
			osal_free(ctx);
			com->context = NULL;
			return NULL;
		}
	}

	componentParam->audioDecParam.internal_frame_size = ctx->frameSize;
	com->numSinkPortQueue = (Uint32)ctx->decParam.frame_buf_count;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

static Uint32 AudioDecGetPortContainerSizeDecoder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioDecDecoderCtx *ctx = (AudioDecDecoderCtx *) com->context;
	PortContainerAudio *inPort = (PortContainerAudio *) data;
	PortContainerAudioDec *outPort = (PortContainerAudioDec *) data;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return 0;
	}

	if (data == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL inPort.\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__);
		return 0;
	}

	if (in != FALSE) {
		return inPort->size;
	}

	return outPort->buf.size;
}

ComponentImpl audioDecoderComponentImpl = {
	"audio_decoder",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudioDec),
	AUDIO_ENC_DEFAULT_FRAME_BUF_CNT,
	AudioDecCreateAudioDecoder,
	AudioDecGetParamAudioDecoder,
	AudioDecSetParamAudioDecoder,
	AudioDecPrepareAudioDecoder,
	AudioDecExecuteAudioDecoder,
	AudioDecReleaseAudioDecoder,
	AudioDecDestroyAudioDecoder,
	NULL,
	NULL,
	AudioDecGetPortContainerSizeDecoder,
};
