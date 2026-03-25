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

#define FILE_TAG "[AudioEncoder]"

typedef enum {
	AUDIO_ENCODER_STATE_OPEN,
	AUDIO_ENCODER_STATE_ENCODE_HEADER,
	AUDIO_ENCODER_STATE_ENCODING,
} AudioEncEncoderState;

typedef struct {
	Int32 instIdx;
	void *handle;
	mc_audio_encode_param_t ffParam;
	Uint32 frameIdx;
	mc_audio_codec_enc_params_t encParam;
	ParamEncBitstreamBuffer bsBuf;
	AudioEncEncoderState state;
	Uint32 frameSize;
	BOOL stateDoing;
	Queue *encOutQ;
	Uint64 startTimeout;
	Uint32 cyclePerTick;
	Uint64 curPts;
	Uint64 encodedAddr;
	media_codec_id_t codecId;
	ff_media_audio_func_t audioFunc;
	void *ff_audio_enc_handle;
} AudioEncEncoderCtx;

static CNMComponentParamRet AudioEncGetParamAudioEncoder(ComponentImpl * from,
		ComponentImpl * com, GetParameterCMD commandType, void *data)
{
	CNMComponentParamRet ret = CNM_COMPONENT_PARAM_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	PortContainerAudio *container;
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
		if (((vb.virt_addr <= ctx->encodedAddr) &&
			(ctx->encodedAddr < (vb.virt_addr + vb.size))) ||
			(container->size == 0U)) {
			container->consumed = TRUE;
			ctx->encodedAddr = 0;
		}
		break;
	case GET_PARAM_ENC_FRAME_BUF_SIZE:
		if (ctx->frameSize == 0U) {
			return CNM_COMPONENT_PARAM_NOT_READY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		*(Uint32 *) data = ctx->frameSize;
		break;
	default:
		VLOG(INFO, "%s%02d CommandType not support:%d\n", FILE_TAG, ctx->instIdx, commandType);
		ret = CNM_COMPONENT_PARAM_NOT_FOUND;
		break;
	}

	return ret;
}

static CNMComponentParamRet AudioEncSetParamAudioEncoder(ComponentImpl * from,
			ComponentImpl * com, SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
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
static BOOL encodeAudioFrame(ComponentImpl * com, PortContainerAudio * in,
				PortContainerAudio * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	Int32 ret  = 0;
	Int32 outSize = 0;
	ctx->stateDoing = TRUE;
	mc_audio_frame_buffer_info_t frame = {0};

	if ((out != NULL) && (out->buf.virt_addr != 0U)) {
		Queue_Enqueue(ctx->encOutQ, (void *)&out->buf);
		osal_memset(&out->buf, 0x00, sizeof(vpu_buffer_t));
	}

	if ((in != NULL) && (out != NULL) && Queue_Get_Cnt(ctx->encOutQ) > 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		vpu_buffer_t *buf = (vpu_buffer_t *) Queue_Peek(ctx->encOutQ);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		frame.vir_ptr = (uint8_t *)in->buf.virt_addr;
		frame.phy_ptr = in->buf.phys_addr;
		frame.size = in->size;
		frame.sample_fmt = ctx->encParam.sample_fmt;
		frame.sample_rate = ctx->encParam.sample_rate;
		frame.channel_layout = ctx->encParam.channel_layout;
		frame.pts = 0;
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		outSize = (int32_t)buf->size;
		ret = ctx->ffParam.ff_audio_encode_frame(ctx->handle,
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				&frame, (uint8_t *)buf->virt_addr, &outSize);
		if (ret == 0) {
			in->reuse = FALSE;
			if ((outSize > 0) || (frame.frame_end)) {
				Queue_Dequeue(ctx->encOutQ);
				out->buf = *buf;
				out->size = (uint32_t)outSize;
				out->pts = frame.pts;
				ctx->frameIdx++;
				//ctx->curPts += frame.size;
				out->reuse = FALSE;
				if (frame.frame_end) {
					out->last = in->last;
					com->terminate = TRUE;
				}
				VLOG(INFO, "%s%02d Component %s InstIdx %d FrameIdx %d Pts %ld Size %u.\n",
					FILE_TAG, ctx->instIdx, com->name, com->instIdx, ctx->frameIdx,
					out->pts, out->size);
			}
			ctx->encodedAddr = in->buf.virt_addr;
		} else {
			VLOG(ERR, "%s%02d Fail to encode audio frame.\n", FILE_TAG, ctx->instIdx);
			return FALSE; // TODO retry?
		}
	}

	return TRUE;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL openAudioEncoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	Int32 ret = 0;

	ctx->stateDoing = TRUE;
	ret = ctx->audioFunc.ff_get_audio_encoder((void *)&ctx->ffParam, ctx->codecId);
	if ((ret < 0) || (ctx->ffParam.ff_audio_open_encoder == NULL) ||
		(ctx->ffParam.ff_audio_encode_frame == NULL) ||
		(ctx->ffParam.ff_audio_close_encoder == NULL)) {
		VLOG(ERR, "%s%02d Fail to get audio encoder(ret=%d).\n", FILE_TAG, ctx->instIdx, ret);
		return FALSE;
	}
	ret = ctx->ffParam.ff_audio_open_encoder((void*)&ctx->encParam, &ctx->handle);

	if ((ret < 0) || (ctx->handle == NULL)) {
		VLOG(ERR, "%s%02d Fail to open audio encoder(ret=%d).\n", FILE_TAG, ctx->instIdx, ret);
		return FALSE;
	}

	if (ctx->encParam.frame_size <= 0) {
		VLOG(ERR, "%s%02d Invalid audio frame size.\n", FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	ctx->frameSize = (Uint32)ctx->encParam.frame_size;
	ctx->stateDoing = FALSE;

	return TRUE;
}

static BOOL AudioEncExecuteAudioEncoder(ComponentImpl * com, PortContainer * in,
				PortContainer * out)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	BOOL ret = FALSE;

	if (ctx == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Component %s context isn't ready.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__, com->name);
		return FALSE;
	}

	switch (ctx->state) {
	case AUDIO_ENCODER_STATE_ENCODE_HEADER:
		break;
	case AUDIO_ENCODER_STATE_ENCODING:
		ret = encodeAudioFrame(com, (PortContainerAudio *) in, (PortContainerAudio *) out);
		break;
	default:
		ret = FALSE;
		break;
	}

	if ((ret == FALSE) || (com->terminate == TRUE)) {
		if (out != NULL) {
			out->reuse = FALSE;	// TODO check this 
			out->last = TRUE;
		}
	}

	return ret;
}

static BOOL AudioEncPrepareAudioEncoder(ComponentImpl * com, BOOL * done)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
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
			GET_PARAM_READER_BITSTREAM_BUF, &ctx->bsBuf);
	if (ComponentParamReturnTest(ret, &success) == FALSE) {
		return success;
	}

	ctx->encOutQ = Queue_Create(ctx->bsBuf.num, (uint32_t)sizeof(vpu_buffer_t));
	if (ctx->encOutQ == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate enc output queue.\n",
			FILE_TAG, ctx->instIdx);
		return FALSE;
	}
	for (i = 0; i < ctx->bsBuf.num; i++) {
		Queue_Enqueue(ctx->encOutQ, (void *)&ctx->bsBuf.bs[i]);
	}
	*done = TRUE;

	VLOG(TRACE, "%s%02d Success to prepare %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return TRUE;
}

/* code review E1: No need to return value */
static void AudioEncReleaseAudioEncoder(ComponentImpl * com)
{
	// Nothing to do
}

static BOOL AudioEncDestroyAudioEncoder(ComponentImpl * com)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	BOOL success = TRUE;

	if (ctx != NULL) {
		if (ctx->handle != NULL) {
			ctx->ffParam.ff_audio_close_encoder(ctx->handle);
		}

		if (ctx->encOutQ != NULL) {
			Queue_Destroy(ctx->encOutQ);
		}

		if (ctx->ff_audio_enc_handle != NULL) {
			dlclose(ctx->ff_audio_enc_handle);
		}

		VLOG(TRACE, "%s%02d Success to Destroy %s.\n", FILE_TAG, ctx->instIdx, com->name);
		osal_free(ctx);
		com->context = NULL;
	}

	return success;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static Component AudioEncCreateAudioEncoder(ComponentImpl * com,
					mc_component_config * componentParam)
{
	AudioEncEncoderCtx *ctx;

	if (componentParam == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Invalid NULL componentParam.\n",
			FILE_TAG, com->instIdx, __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ctx = (AudioEncEncoderCtx *) osal_malloc(sizeof(AudioEncEncoderCtx));
	if (ctx == NULL) {
		VLOG(ERR, "%s%02d Fail to allocate AudioEncEncoderCtx.\n", FILE_TAG, com->instIdx);
		return NULL;
	}

	osal_memset((void *)ctx, 0x00, sizeof(AudioEncEncoderCtx));
	ctx->encParam = componentParam->audioEncParam;
	ctx->codecId = componentParam->codecId;
	ctx->cyclePerTick = 32768;
	ctx->state = AUDIO_ENCODER_STATE_OPEN;

	if (ctx->ff_audio_enc_handle == NULL) {
		ctx->ff_audio_enc_handle = dlopen(LIB_FF_MEDIA_PATH, RTLD_LAZY);
		if (ctx->ff_audio_enc_handle == NULL) {
			VLOG(ERR, "%s%02d <%s:%d> Fail to dlopen %s error %s!\n",
				FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__, LIB_FF_MEDIA_PATH, dlerror());
			osal_free(ctx);
			return NULL;
		}
	}

	ctx->audioFunc.ff_get_audio_encoder = 
		//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
		MCAPPLoadSymbol(ctx->ff_audio_enc_handle, "ff_get_audio_encoder");
	if (ctx->audioFunc.ff_get_audio_encoder == NULL) {
		VLOG(ERR, "%s%02d <%s:%d> Fail to dlsym ff_get_audio_encoder error %s!\n",
			FILE_TAG, ctx->instIdx, __FUNCTION__, __LINE__, dlerror());
		dlclose(ctx->ff_audio_enc_handle);
		osal_free(ctx);
		return NULL;
	}

	com->context = ctx;
	com->numSinkPortQueue = (Uint32)componentParam->audioEncParam.packet_count;

	if (ctx->state == AUDIO_ENCODER_STATE_OPEN) {
		BOOL retV = openAudioEncoder(com);
		if (retV == TRUE) {
			ctx->state = AUDIO_ENCODER_STATE_ENCODING;
			VLOG(INFO, "%s%02d Component %s enters into AUDIO_ENCODER_STATE_ENCODING.\n",
				FILE_TAG, ctx->instIdx,  com->name);
		} else {
			dlclose(ctx->ff_audio_enc_handle);
			osal_free(ctx);
			com->context = NULL;
			return NULL;
		}
	}

	componentParam->audioEncParam.frame_size = (hb_s32)ctx->frameSize;

	VLOG(TRACE, "%s%02d Success to create %s.\n", FILE_TAG, ctx->instIdx, com->name);

	return (Component) com;
}

static Uint32 AudioEncGetPortContainerSizeEncoder(struct ComponentImpl *com,
				PortContainer *data, BOOL in)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	AudioEncEncoderCtx *ctx = (AudioEncEncoderCtx *) com->context;
	PortContainerAudio *port = (PortContainerAudio *) data;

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

	return port->size;
}

ComponentImpl audioEncoderComponentImpl = {
	"audio_encoder",
	NULL,
	{0,},
	{0,},
	(uint32_t)sizeof(PortContainerAudio),
	AUDIO_ENC_DEFAULT_PACKET_BUF_CNT, /* encoder's numSinkPortQueue(relates to streambufcount) */
	AudioEncCreateAudioEncoder,
	AudioEncGetParamAudioEncoder,
	AudioEncSetParamAudioEncoder,
	AudioEncPrepareAudioEncoder,
	AudioEncExecuteAudioEncoder,
	AudioEncReleaseAudioEncoder,
	AudioEncDestroyAudioEncoder,
	NULL,
	NULL,
	AudioEncGetPortContainerSizeEncoder,
};
