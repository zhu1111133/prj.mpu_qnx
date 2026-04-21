/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <fcntl.h>
#include <unistd.h>
#include "jpeg_decoder_listener.h"
#include "media_codec/component/media_codec_app.h"
#include "misc/debug.h"
#include "misc/bw_monitor.h"
#include "hb_media_error.h"

#define FILE_TAG "[JPGDecoderListener]"

#ifdef CONFIG_HOBOT_CODEC_PAC
static const char JpgDecPfPath[MAX_FILE_PATH] =
			"/sys/module/hobot_ep_dev/parameters/jpu_pf_bw_debug";
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char JpgDecPfPath[MAX_FILE_PATH] =
			"/sys/module/hobot_jpu/parameters/jpu_pf_bw_debug";
#endif

static void HandleJpgDecCompleteSeqEvent(Component com,
				CNMComListenerDecCompleteSeq * param,
				JpgDecListenerCtx * ctx)
{
}

static void HandleJpgDecRegisterFbEvent(Component com,
				CNMComListenerDecRegisterFb * param,
				JpgDecListenerCtx * ctx)
{
	Uint32 fps = 0;
	if (ctx->performance) {
		fps = (ctx->fps == 0U) ? 60U : ctx->fps;
		ctx->pfCtx = PFMonitorSetup(0, (Uint32)param->jpgHandle->instIndex,
						ctx->pfClock, fps, NULL, FALSE);
	}
}

static void HandleJpgDecReadyFrameEvent(Component com,
				CNMComListenerDecReadyOneFrame *param,
				JpgDecListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_DEC_READY_ONE_FRAME);
	}
}

static void HandleJpgDecStartDecFrameEvent(Component com,
				CNMComListenerStartDecOneFrame * param,
				JpgDecListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_DEC_START_ONE_FRAME);
	}
}

static void HandleJpgDecInterruptEvent(Component com,
				CNMComListenerDecInt * param,
				JpgDecListenerCtx * ctx)
{
	if ((1U << INT_WAVE_DEC_PIC) == (uint32_t)param->flag) {
		if (ctx->pfCtx != NULL) {
			PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_DEC_INTERRUPT);
		}
	}
}

static void HandleJpgDecGetOutputEvent(Component com,
				CNMComListenerDecDone * param,
				JpgDecListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		JpgDecOutputInfo *jpgOutput = param->jpgOutput;
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_DEC_GET_OUTPUT_INFO);
		PFMonitorUpdate(0, ctx->pfCtx,
				jpgOutput->frameCycle, jpgOutput->frameCycle,
				jpgOutput->frameCycle, jpgOutput->frameCycle);
	}
}

static void HandleJpgDecCloseEvent(Component com,
				CNMComListenerDecClose * param,
				JpgDecListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorRelease(ctx->pfCtx);
	}
}

void JpgDecoderListener(Component com, Uint64 event, void *data, void *context)
{
	switch (event) {
	case COMPONENT_EVENT_DEC_OPEN:
		break;
	case COMPONENT_EVENT_DEC_ISSUE_SEQ:
		break;
	case COMPONENT_EVENT_DEC_COMPLETE_SEQ:
		HandleJpgDecCompleteSeqEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerDecCompleteSeq *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_REGISTER_FB:
		HandleJpgDecRegisterFbEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerDecRegisterFb *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_READY_ONE_FRAME:
		HandleJpgDecReadyFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerDecReadyOneFrame*) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_START_ONE_FRAME:
		HandleJpgDecStartDecFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(CNMComListenerStartDecOneFrame *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_INTERRUPT:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		HandleJpgDecInterruptEvent(com, (CNMComListenerDecInt *) data,
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_GET_OUTPUT_INFO:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		HandleJpgDecGetOutputEvent(com, (CNMComListenerDecDone *) data,
			(JpgDecListenerCtx *) context);
		break;
	case COMPONENT_EVENT_DEC_DECODED_ALL:
		break;
	case COMPONENT_EVENT_DEC_CLOSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		HandleJpgDecCloseEvent(com, (CNMComListenerDecClose *) data,
			(JpgDecListenerCtx *) context);
		break;
	default:
		JLOG(ERR, "%s<%s:%d> Invalid event %ld.\n",
			FILE_TAG,  __FUNCTION__, __LINE__, event);
		break;
	}
}

BOOL JpgSetupDecListenerContext(JpgDecListenerCtx * ctx,
				mc_component_config * config,
				media_codec_callback_t * callback)
{
	JpgDecConfig *decConfig = &config->jpgDecConfig;
	int32_t fd = 0, len = 0, tmp = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;

	osal_memset((void *)ctx, 0x00, sizeof(JpgDecListenerCtx));

	ctx->fps = 0;
	ctx->pfClock = decConfig->pfClock;
	ctx->performance = FALSE;
	memset(buf, 0x00, sizeof(buf));
	fd = open(JpgDecPfPath, (int32_t)((uint32_t)O_RDONLY | (uint32_t)O_CLOEXEC));
	if (fd >= 0) {
		len = (int32_t)read(fd, buf, sizeof(buf));
		if (len > 0) {
			errno = 0;
			//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
			tmp = (int32_t)strtol(buf, &endptr, 10);
			if (errno != 0) {
				JLOG(ERR, "%s [ERROR] String is not an invalid integer.\n", FILE_TAG);
			}
			ctx->performance = tmp != 0 ? TRUE : FALSE;
		}
		close(fd);
	} else {
		JLOG(ERR, "%s <%s:%d> Fail to open %s.\n", FILE_TAG,
			__FUNCTION__, __LINE__, JpgDecPfPath);
	}


	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void JpgClearDecListenerContext(JpgDecListenerCtx * ctx)
{
	// Clear Decoder Listener Context
}
