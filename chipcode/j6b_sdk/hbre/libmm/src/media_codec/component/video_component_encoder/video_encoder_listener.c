/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "misc/debug.h"
#include "media_codec/component/media_codec_app.h"
#include "video_encoder_listener.h"

#define FILE_TAG "[VideoEncoderListener]"

#ifdef CONFIG_HOBOT_CODEC_PAC
static const char g_pf_path[MAX_FILE_PATH] =
						"/sys/module/hobot_ep_dev/parameters/vpu_pf_bw_debug";
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char g_pf_path[MAX_FILE_PATH] =
						"/sys/module/hobot_vpu/parameters/vpu_pf_bw_debug";
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void HandleEncHandlingIntEvent(Component com,
		CNMComListenerHandlingInt * param,
		VideoEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(ctx->coreIdx, ctx->pfCtx,
			COMPONENT_EVENT_ENC_HANDLING_INT);
	}
	if (ctx->bwCtx != NULL) {
		BWMonitorUpdate(ctx->bwCtx, 1);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void HandleEncFullEvent(Component com, CNMComListenerEncFull * param,
		VideoEncListenerCtx * ctx)
{
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void HandleEncGetEncCloseEvent(Component com,
		CNMComListenerEncClose * param,
		VideoEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorRelease(ctx->pfCtx);
	}
	if (ctx->bwCtx != NULL) {
		BWMonitorRelease(ctx->bwCtx);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void HandleEncCompleteSeqEvent(Component com,
		CNMComListenerEncCompleteSeq * param,
		VideoEncListenerCtx * ctx)
{
	if (ctx->performance == TRUE) {
		Uint32 fps = (ctx->fps == 0U) ? 30U : ctx->fps;
		ctx->pfCtx = PFMonitorSetup(ctx->coreIdx, (uint32_t)param->handle->instIndex, ctx->pfClock, fps,
						GetBasename((const char *)ctx->cfgFileName), TRUE);
	}
	if (ctx->bandwidth != 0U) {
		ctx->bwCtx = BWMonitorSetup(param->handle, TRUE, (ctx->bandwidth-1U),
						GetBasename((const char *)ctx->cfgFileName));
	}
}

static void HandleEncReadyFrameEvent(Component com,
				CNMComListenerDecReadyOneFrame *param,
				VideoEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(ctx->coreIdx, ctx->pfCtx,
			COMPONENT_EVENT_ENC_READY_ONE_FRAME);
	}
}

static void HandleEncStartEncFrameEvent(Component com,
				CNMComListenerEncStartOneFrame *param,
				VideoEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(ctx->coreIdx, ctx->pfCtx,
			COMPONENT_EVENT_ENC_START_ONE_FRAME);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void HandleEncGetOutputEvent(Component com, CNMComListenerEncDone * param,
			     VideoEncListenerCtx * ctx)
{
	EncOutputInfo *output = param->output;
	if (output->reconFrameIndex == RECON_IDX_FLAG_ENC_END)
		return;

	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(ctx->coreIdx, ctx->pfCtx,
			COMPONENT_EVENT_ENC_GET_OUTPUT_INFO);
		PFMonitorUpdate(ctx->coreIdx, ctx->pfCtx, (uint32_t)output->frameCycle,
				output->encPrepareEndTick -
				output->encPrepareStartTick,
				output->encProcessingEndTick -
				output->encProcessingStartTick,
				output->encEncodeEndTick -
				output->encEncodeStartTick);
	}
	if (ctx->bwCtx != NULL) {
		BWMonitorUpdatePrint(ctx->bwCtx, (uint32_t)output->picType);
	}

	if (ctx->headerEncDone[param->handle->instIndex] == FALSE) {
		ctx->headerEncDone[param->handle->instIndex] = TRUE;
	}

	if (ctx->match == FALSE)
		MCAppStop();
}

void VideoEncoderListener(Component com, Uint64 event, void *data, void *context)
{
	int productId;
	EncHandle handle;
	switch (event) {
	case COMPONENT_EVENT_ENC_OPEN:
		break;
	case COMPONENT_EVENT_ENC_ISSUE_SEQ:
		break;
	case COMPONENT_EVENT_ENC_COMPLETE_SEQ:
		HandleEncCompleteSeqEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerEncCompleteSeq *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_REGISTER_FB:
		break;
	case COMPONENT_EVENT_ENC_READY_ONE_FRAME:
		HandleEncReadyFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerDecReadyOneFrame *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_START_ONE_FRAME:
		HandleEncStartEncFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerEncStartOneFrame *)data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_HANDLING_INT:
		HandleEncHandlingIntEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerHandlingInt *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_GET_OUTPUT_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		handle = ((CNMComListenerEncDone *) data)->handle;
		productId = VPU_GetProductId(VPU_HANDLE_CORE_INDEX(handle));
		if (TRUE == PRODUCT_ID_W_SERIES(productId)) {
			HandleEncGetOutputEvent(com,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				(CNMComListenerEncDone *) data,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				(VideoEncListenerCtx *) context);
		}
		break;
	case COMPONENT_EVENT_ENC_ENCODED_ALL:
		break;
	case COMPONENT_EVENT_ENC_CLOSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		HandleEncGetEncCloseEvent(com, (CNMComListenerEncClose *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_FULL_INTERRUPT:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		HandleEncFullEvent(com, (CNMComListenerEncFull *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(VideoEncListenerCtx *) context);
		break;
	default:
		VLOG(ERR, "%s %s:%d Invalid event.\n", FILE_TAG,
				__FUNCTION__, __LINE__);
		break;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
BOOL VideoSetupEncListenerCtx(VideoEncListenerCtx * ctx,
		mc_component_config * config)
{
	VideoEncConfig *encConfig = &config->videoEncConfig;
	int32_t fd = 0, len = 0, tmp = 0;
	char buf[10];
	char *endptr;

	osal_memset((void *)ctx, 0x00, sizeof(VideoEncListenerCtx));

#ifdef J5
#else
	if ((uint32_t)encConfig->compareType & (1U << (uint32_t)MODE_COMP_ENCODED)) {
		if ((ctx->es =
		     Comparator_Create(STREAM_COMPARE,
				       encConfig->ref_stream_path,
				       encConfig->cfgFileName)) == NULL) {
			VLOG(ERR, "%s %s:%d Failed to Comparator_Create(%s)\n", FILE_TAG,
			     __FUNCTION__, __LINE__,
			     encConfig->ref_stream_path);
			return FALSE;
		}
	}
#endif
	ctx->coreIdx = (uint32_t)encConfig->coreIdx;
	ctx->fps = encConfig->fps;
	ctx->streamEndian = encConfig->stream_endian;
	ctx->match = TRUE;
	ctx->matchOtherInfo = TRUE;
	ctx->pfClock = encConfig->pfClock;
	osal_memcpy(ctx->cfgFileName, encConfig->cfgFileName,
		    sizeof(ctx->cfgFileName));
	ctx->ringBufferEnable = encConfig->ringBufferEnable != 0 ? TRUE : FALSE;
	ctx->ringBufferWrapEnable = encConfig->ringBufferWrapEnable != 0 ?
		TRUE : FALSE;
	ctx->performance =  FALSE;
	ctx->bandwidth = 0U;
	memset(buf, 0x00, sizeof(buf));
	fd = open(g_pf_path, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
	if (fd >= 0) {
		len = (int32_t)read(fd, buf, sizeof(buf));
		if (len > 0) {
			errno = 0;
			//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
			tmp = (int32_t)strtol(buf, &endptr, 10);
			if (errno != 0) {
				VLOG(ERR, "%s [ERROR] String env is not an invalid integer.\n", FILE_TAG);
			}
			ctx->performance = tmp != 0 ? TRUE : FALSE;
			ctx->bandwidth = 0; // Hardware doesn't support this feature.
		}
		close(fd);
	} else {
		VLOG(ERR, "%s(%s) Fail to open %s.\n", FILE_TAG,
			__FUNCTION__, g_pf_path);
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void VideoClearEncListenerCtx(VideoEncListenerCtx * ctx)
{
#ifdef J5
#else
	if (ctx->es != NULL) {
		Comparator_Destroy(ctx->es);
	}
#endif
}
