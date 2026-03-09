/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <fcntl.h>
#include <unistd.h>
#include "jpeg_encoder_listener.h"
#include "media_codec/component/media_codec_app.h"
#include "misc/debug.h"
#include "hb_media_error.h"

#define FILE_TAG "[JPGEncoderListener]"

#ifdef CONFIG_HOBOT_CODEC_PAC
static const char JpgEncPfPath[MAX_FILE_PATH] =
			"/sys/module/hobot_ep_dev/parameters/jpu_pf_bw_debug";
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char JpgEncPfPath[MAX_FILE_PATH] =
			"/sys/module/hobot_jpu/parameters/jpu_pf_bw_debug";
#endif

static void HandleJpgEncCompleteSeqEvent(Component com,
		CNMComListenerEncCompleteSeq * param,
		JpgEncListenerCtx * ctx)
{
	Uint32 fps = 0;
	if (ctx->performance == TRUE) {
		fps = (ctx->fps == 0U) ? 30U : ctx->fps;
		ctx->pfCtx = PFMonitorSetup(0, (Uint32)param->jpgHandle->instIndex, ctx->pfClock, fps,
				NULL, TRUE);
	}
}

static void HandleJpgEncReadyFrameEvent(Component com,
				CNMComListenerDecReadyOneFrame *param,
				JpgEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_ENC_READY_ONE_FRAME);
	}
}

static void HandleJpgEncStartEncFrameEvent(Component com,
				CNMComListenerEncStartOneFrame *param,
				JpgEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_ENC_START_ONE_FRAME);
	}
}

static void HandleJpgEncHandlingIntEvent(Component com,
				CNMComListenerHandlingInt * param,
				JpgEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_ENC_HANDLING_INT);
	}
}

static void HandleJpgEncFullEvent(Component com,
				CNMComListenerEncFull * param,
				JpgEncListenerCtx * ctx)
{
}

static void HandleJpgEncGetOutputEvent(Component com,
				CNMComListenerEncDone * param,
				JpgEncListenerCtx * ctx)
{
	JpgEncOutputInfo *jpgOutput = param->jpgOutput;

	if (ctx->pfCtx != NULL) {
		PFMonitorUpdateTime(0, ctx->pfCtx, COMPONENT_EVENT_ENC_GET_OUTPUT_INFO);
		PFMonitorUpdate(0, ctx->pfCtx, jpgOutput->frameCycle,
			jpgOutput->frameCycle, jpgOutput->frameCycle,
			jpgOutput->frameCycle);
	}
}

static void HandleJpgEncGetEncCloseEvent(Component com,
				CNMComListenerEncClose * param,
				JpgEncListenerCtx * ctx)
{
	if (ctx->pfCtx != NULL) {
		PFMonitorRelease(ctx->pfCtx);
	}
}

void JpgEncoderListener(Component com, Uint64 event, void *data, void *context)
{
	switch (event) {
	case COMPONENT_EVENT_ENC_OPEN:
		break;
	case COMPONENT_EVENT_ENC_ISSUE_SEQ:
		break;
	case COMPONENT_EVENT_ENC_COMPLETE_SEQ:
		HandleJpgEncCompleteSeqEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(CNMComListenerEncCompleteSeq *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_REGISTER_FB:
		break;
	case COMPONENT_EVENT_ENC_READY_ONE_FRAME:
		HandleJpgEncReadyFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(CNMComListenerDecReadyOneFrame *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_START_ONE_FRAME:
		HandleJpgEncStartEncFrameEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(CNMComListenerEncStartOneFrame *)data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_HANDLING_INT:
		HandleJpgEncHandlingIntEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(CNMComListenerHandlingInt *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_GET_OUTPUT_INFO:
		HandleJpgEncGetOutputEvent(com,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(CNMComListenerEncDone *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_ENCODED_ALL:
		break;
	case COMPONENT_EVENT_ENC_CLOSE:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		HandleJpgEncGetEncCloseEvent(com, (CNMComListenerEncClose *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	case COMPONENT_EVENT_ENC_FULL_INTERRUPT:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		HandleJpgEncFullEvent(com, (CNMComListenerEncFull *) data,
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			(JpgEncListenerCtx *) context);
		break;
	default:
		JLOG(INFO, "%s <%s:%d> Unknown event %llu.\n", FILE_TAG,
				__FUNCTION__, __LINE__, event);
		break;
	}

	return;
}

BOOL JpgSetupEncListenerContext(JpgEncListenerCtx * ctx,
				mc_component_config * config)
{
	JpgEncConfig *encConfig = &config->jpgEncConfig;
	int32_t fd = 0, len = 0;
	char buf[MAX_FILE_PATH];
	char *endptr;

	osal_memset((void *)ctx, 0x00, sizeof(JpgEncListenerCtx));

	ctx->fps = 0;
	ctx->pfClock = encConfig->pfClock;
	ctx->performance = FALSE;
	memset(buf, 0x00, sizeof(buf));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	fd = open(JpgEncPfPath, O_RDONLY|O_CLOEXEC);
	if (fd >= 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		len = read(fd, buf, sizeof(buf));
		if (len > 0) {
			errno = 0;
			//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
			ctx->performance = strtol(buf, &endptr, 10) != 0;
			if (errno != 0) {
				JLOG(ERR, "%s [ERROR] String env is not an invalid integer.\n", FILE_TAG);
			}
		}
		close(fd);
	} else {
		JLOG(ERR, "%s <%s:%d> Fail to open %s.\n", FILE_TAG,
			__FUNCTION__, __LINE__, JpgEncPfPath);
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void JpgClearEncListenerContext(JpgEncListenerCtx * ctx)
{
	// Clear Encoder Listener Context
}
