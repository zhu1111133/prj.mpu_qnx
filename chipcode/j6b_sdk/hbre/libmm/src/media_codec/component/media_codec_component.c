/**************************************************************************
 *			COPYRIGHT NOTICE
 *		Copyright 2019 Horizon Robotics, Inc.
 *			All rights reserved.
 **************************************************************************/
#include <string.h>
#include <unistd.h>
#include <poll.h>
#if defined(__linux__)
#include <sys/prctl.h>
#include <sys/eventfd.h>
#else
#include <fcntl.h>
#endif
#include "hb_media_error.h"
#include "media_codec_app.h"
#include "media_codec_component.h"
#include "media_codec_task.h"
#include "media_codec_component_list.h"

#define FILE_TAG "[COMPONENT]"
#define POLL_FD_SIZE 3

/**
 * Purpose: Hint whether it support threads
 * Value:
 * Range: media_codec_component.c
 * Attention: NA
 */
#ifdef PLATFORM_NON_OS
static BOOL supportThread = FALSE;
#else
static BOOL supportThread = TRUE;
#endif

/**
 * Purpose: Available component list
 * Value:
 * Range: media_codec_component.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static ComponentImpl *gCompList[] = {
	/* video */
	&yuvFeederComponentImpl,
	&waveEncoderComponentImpl,
	&streamReaderComponentImpl,
	&streamFeederComponentImpl,
	&waveDecoderComponentImpl,
	&yuvRendererComponentImpl,

#ifdef ENABLE_JPEG
	/* jpeg */
	&jpgStreamFeederComponentImpl,
	&codajDecoderComponentImpl,
	&jpgYuvRendererComponentImpl,
	&jpgYuvFeederComponentImpl,
	&codajEncoderComponentImpl,
	&jpgStreamReaderComponentImpl,
#endif

#ifdef ENABLE_AUDIO
	/* audio */
	&audioFrameFeederComponentImpl,
	&audioEncoderComponentImpl,
	&audioStreamReaderComponentImpl,
	&audioStreamFeederComponentImpl,
	&audioDecoderComponentImpl,
	&audioFrameReaderComponentImpl,
#endif
	NULL
};

/**
 * Purpose: Command names
 * Value:
 * Range: media_codec_component.c
 * Attention: NA
 */
 //coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
 //coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3.01
static char *gGetParamName[GET_PARAM_MAX] = {
	"GET_PARAM_COM_STATE",
	"GET_PARAM_FEEDER_BITSTREAM_BUF",
	"GET_PARAM_DEC_HANDLE",
	"GET_PARAM_DEC_CODEC_INFO",
	"GET_PARAM_DEC_BITSTREAM_BUF_POS",
	"GET_PARAM_DEC_FRAME_BUF_NUM",
	"GET_PARAM_VPU_STATUS",
	"GET_PARAM_RENDERER_FRAME_BUF",
	"GET_PARAM_ENC_HANDLE",
	"GET_PARAM_ENC_FRAME_BUF_NUM",
	"GET_PARAM_ENC_FRAME_BUF_REGISTERED",
	"GET_PARAM_YUVFEEDER_FRAME_BUF",
	"GET_PARAM_READER_BITSTREAM_BUF",
};

typedef struct ClockData {
	BOOL start;
	Uint64 lastClock;	/* in millisecond */
} ClockData;

#if defined(__linux__)
#define COMP_EVENT_FD(comp) ((comp)->eventFd)
#else
#define COMP_EVENT_FD(comp) ((comp)->eventFd[0])
#endif

static Int32 CreateEventFd(ComponentImpl * com)
{
#if defined(__linux__)
	com->eventFd = eventfd(0, EFD_CLOEXEC);
	return (com->eventFd > 0)? 0:-1;
#else
	Int32 ret = 0;
	Int32 i, fd, flags;
	ret = pipe(com->eventFd);
	if (ret < 0) {
		VLOG(ERR, "%s%02d create pipe fail\n", FILE_TAG, com->instIdx);
		return ret;
	}

	for (i = 0; i < 2; i++) {
		fd = com->eventFd[i];
		flags = fcntl(fd, F_GETFL);
		if ((flags < 0) || (fcntl(fd, F_SETFL, (Uint32)flags | (Uint32)O_NONBLOCK) < 0)) {
			ret = -1;
			break;
		}
	}
	if (ret < 0) {
		close(com->eventFd[0]);
		close(com->eventFd[1]);
		com->eventFd[0] = com->eventFd[1] = 0;
		VLOG(ERR, "%s%02d Failed to set pipe flags to O_NONBLOCK!\n", FILE_TAG, com->instIdx);
	}
	return ret;
#endif
}

static BOOL TestEventFdValid(ComponentImpl * com)
{
#if defined(__linux__)
	return (com->eventFd > 0);
#else
	return ((com->eventFd[0] > 0) && (com->eventFd[1] > 0));
#endif
}

/* code review E1: No need to return value */
static void WriteEventFd(ComponentImpl * com)
{
	int32_t comp_pollfd = 0;
	uint64_t count = 1;

#if defined(__linux__)
	comp_pollfd = com->eventFd;
	if (comp_pollfd > 0) {
		if (write(comp_pollfd, &count, sizeof(count)) < 0) {
			VLOG(WARN, "%s%02d Failed to set eventFd, com:%s.\n", FILE_TAG, com->instIdx, com->name);
		}
	}
#else
	comp_pollfd = com->eventFd[1];	// write fd.
	if (comp_pollfd > 0) {
		// VLOG(WARN, "%s%02d com:%s write +++++++++.\n", FILE_TAG, com->instIdx, com->name);
		if (write(comp_pollfd, &count, sizeof(count)) == -1) {
			if (errno == EAGAIN || errno == EWOULDBLOCK) {
				char buffer[1024];
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[CHECKED_RETURN:SUPPRESS]
				(void)read(com->eventFd[0], buffer, sizeof(buffer));
				if (write(comp_pollfd, &count, sizeof(count)) == -1) {	// write again after clear fifo.
					VLOG(ERR, "%s%02d Failed to set eventFd, com:%s.\n", FILE_TAG, com->instIdx, com->name);
					return ;
				}
			} else {
				VLOG(ERR, "%s%02d Failed to set eventFd, com:%s.\n", FILE_TAG, com->instIdx, com->name);
				return ;
			}
		}
		// VLOG(WARN, "%s%02d com:%s write --------.\n", FILE_TAG, com->instIdx, com->name);
	}
#endif
}

static void DestroyEventFd(ComponentImpl * com)
{
#if defined(__linux__)
	if (com->eventFd > 0) {
		close(com->eventFd);
		com->eventFd = 0;
	}
#else
	if (com->eventFd[0] > 0) {
		close(com->eventFd[0]);
		com->eventFd[0] = 0;
	}
	if (com->eventFd[1] > 0) {
		close(com->eventFd[1]);
		com->eventFd[1] = 0;
	}
#endif
}

static Uint32 GetCodecBufferSize(media_codec_buffer_t * buffer)
{
	Uint32 size = 0;

	if (buffer != NULL) {
		switch(buffer->type) {
		case MC_VIDEO_FRAME_BUFFER:
			size = buffer->vframe_buf.size;
			break;
		case MC_VIDEO_STREAM_BUFFER:
			size = buffer->vstream_buf.size;
			break;
		case MC_AUDIO_FRAME_BUFFER:
			size = buffer->aframe_buf.size;
			break;
		case MC_AUDIO_STREAM_BUFFER:
			size = buffer->astream_buf.size;
			break;
		default:
			VLOG(TRACE, "%s <%s:%d> Wrong buffer type.\n", FILE_TAG, __FUNCTION__, __LINE__);
			break;
		}
	}

	return size;
}

/* code review E1: No need to return value */
static void SetupSinkPort(ComponentImpl * component,
				ComponentImpl * connectedComponent)
{
	component->sinkPort.connectedComponent = (Component) connectedComponent;
}

/* code review E1: No need to return value */
static void SetupSrcPort(ComponentImpl * component,
				ComponentImpl * connectedComponent, Port sinkPort)
{
	Port *srcPort;

	if (component == NULL) {
		// silent error
		return;
	}

	srcPort = &component->srcPort;

	srcPort->inputQ = sinkPort.outputQ;
	srcPort->outputQ = sinkPort.inputQ;
	srcPort->owner = component;
	srcPort->connectedComponent = connectedComponent;
	component->usingQ = Queue_Create_With_Lock(srcPort->inputQ->size,
							srcPort->inputQ->itemSize);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
ComponentImpl *ComponentCreate(const char *componentName,
				mc_component_config * componentParam)
{
	ComponentImpl *instance = NULL;
	ComponentImpl *com;
	MCTaskContext *taskCtx;
	Uint32 i = 0;
	int32_t tmp;
	const char *env = NULL;
	char *endptr;
	Port *port;
	Uint32 size;
	void *data;

	if ((componentName == NULL) || (componentParam == NULL) ||
		(componentParam->context == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid componentName %p or componentParam %p or componentParam context %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, componentName, componentParam,
			componentParam != NULL ? componentParam->context : NULL);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *)componentParam->context;

	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
	while ((com = gCompList[i++]) != NULL) {
		if (strcmp(componentName, com->name) == 0) {
			break;
		}
	}
	if (com == NULL) {
		VLOG(ERR, "%s[core%02d]%02d %s:%d Can't find %s component.\n",
			FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx, __FUNCTION__, __LINE__, componentName);
		return instance;
	}

	// Create an instance.
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	instance = (ComponentImpl *) osal_malloc(sizeof(ComponentImpl));
	if (instance == NULL) {
		VLOG(ERR, "%s[core%02d]%02d Fail to allocate %s component\n",
			FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx, componentName);
		return instance;
	}
	osal_memset(instance, 0x00, sizeof(*instance));
	osal_memcpy(instance, com, sizeof(ComponentImpl));
	instance->taskCtx = taskCtx;
	instance->coreIdx = taskCtx->coreIdx;
	instance->instIdx = taskCtx->instIdx;
	if (instance->Create(instance, componentParam) == NULL) {
		osal_free(instance);
		instance = NULL;
		return instance;
	}

	port = &instance->sinkPort;
	size = instance->containerSize;
	data = osal_malloc(size);
	if (data == NULL) {
		instance->Destroy(instance);
		osal_free(instance);
		instance = NULL;
		return instance;
	}

	// TODO check the date and the following clockdata
	osal_memset((void *)data, 0x00, size);
	ComponentPortCreate(port, instance, instance->numSinkPortQueue, size);
	// Fill input queue
	for (i = 0; i < instance->numSinkPortQueue; i++) {
		Queue_Enqueue(port->inputQ, data);
	}
	osal_free(data);

	instance->state = COMPONENT_STATE_CREATED;
	instance->type = CNM_COMPONENT_TYPE_ISOLATION;
	if (instance->Hz != 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ClockData *component_clk = (ClockData *)osal_malloc(sizeof(ClockData));
		if (component_clk == NULL) {
			ComponentPortDestroy(port);
			instance->Destroy(instance);
			osal_free(instance);
			instance = NULL;
			return instance;
		}
		component_clk->start = FALSE;
		component_clk->lastClock = 0ULL;
		instance->internalData = (void *)component_clk;
	}
	env = osal_getenv(ENV_HB_MM_COM_WORK_MODE);
	if (env != NULL && strlen(env) != 0U) {
		errno = 0;
		//coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
		tmp = (int32_t)strtol(env, &endptr, 10);
		if (errno != 0) {
			VLOG(ERR, "%s [ERROR] String env is not an invalid integer.\n", FILE_TAG);
		}
		instance->workMode = tmp == COMP_SELECT_WORK_MODE ?
			COMP_SELECT_WORK_MODE : COMP_POLL_WORK_MODE;
	} else {
		instance->workMode = COMP_SELECT_WORK_MODE;
	}

	if ((instance->workMode == COMP_SELECT_WORK_MODE) &&
		((taskCtx->type == MC_APP_VIDEO) ||
		(taskCtx->type == MC_APP_JPEG))) {
		if (CreateEventFd(instance) < 0) {
			VLOG(ERR, "%s%02d Component %s fails to create eventfd(errno=%d).\n",
				FILE_TAG, taskCtx->instIdx, instance->name, errno);
			osal_free(instance->internalData);
			ComponentPortDestroy(port);
			instance->Destroy(instance);
			osal_free(instance);
			instance = NULL;
			return instance;
		}
	}

	VLOG(INFO, "%s[core%02d]%02d Component %s has %d ports, context=%p.\n",
		FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx, com->name,
		instance->numSinkPortQueue, instance->taskCtx);

	return instance;
}

BOOL ComponentSetupTunnel(Component fromComponent, Component toComponent)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *src = (ComponentImpl *) fromComponent;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *sink = (ComponentImpl *) toComponent;
	BOOL hasComponent;

	if (fromComponent == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL fromComponent.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (toComponent == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL toComponent.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	SetupSinkPort(src, sink);
	SetupSrcPort(sink, src, src->sinkPort);

	hasComponent = (BOOL) (src->srcPort.connectedComponent != NULL);
	src->type = (hasComponent == FALSE) ? CNM_COMPONENT_TYPE_SOURCE : CNM_COMPONENT_TYPE_FILTER;

	hasComponent = (BOOL) (sink->sinkPort.connectedComponent != NULL);
	sink->type = (hasComponent == FALSE) ? CNM_COMPONENT_TYPE_SINK : CNM_COMPONENT_TYPE_FILTER;

	return TRUE;
}

BOOL ComponentSetupInternalTunnel(ComponentImpl * component, Int32 instIdx)
{
	Port *port;
	Uint32 size;
	BOOL ret = TRUE;

	if (component == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	switch (component->type) {
	case CNM_COMPONENT_TYPE_SOURCE:
		port = &component->srcPort;
		size = component->containerSize;
		ComponentPortCreate(port, component, component->numSinkPortQueue, size);
		component->usingQ = Queue_Create_With_Lock(port->inputQ->size,
								port->inputQ->itemSize);
		break;
	default:
		ret = FALSE;
		break;
	}

	return ret;
}

BOOL ComponentWaitFlushFinished(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	MCTaskContext *taskCtx;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *) com->taskCtx;

	do {
		if ((com->type == CNM_COMPONENT_TYPE_SOURCE) && (taskCtx != NULL)) {
			pthread_cond_signal(&taskCtx->inputQueueCond);
		} else if ((com->type == CNM_COMPONENT_TYPE_SINK) && (taskCtx != NULL)) {
			pthread_cond_signal(&taskCtx->outputQueueCond);
		} else {
			VLOG(TRACE, "%s <%s:%d> Wrong component type of taskCtx is NULL .\n",
				FILE_TAG, __FUNCTION__, __LINE__);
		}
		WriteEventFd(com);
		osal_msleep(1);
	} while ((com->portFlush == TRUE) && (com->terminate == FALSE));

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void WaitReturningPortData(ComponentImpl * com)
{
	PortContainer *container;

	if (com->type == CNM_COMPONENT_TYPE_SOURCE) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->usingQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->sinkPort.inputQ, (void *)container);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->srcPort.outputQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->sinkPort.inputQ, (void *)container);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->srcPort.inputQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->sinkPort.inputQ, (void *)container);
		}
	} else if (com->type == CNM_COMPONENT_TYPE_SINK) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->usingQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->srcPort.outputQ, (void *)container);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->sinkPort.outputQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->srcPort.outputQ, (void *)container);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->sinkPort.inputQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->srcPort.outputQ, (void *)container);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->srcPort.inputQ)) != NULL) {
			container->consumed = FALSE;
			Queue_Enqueue(com->srcPort.outputQ, (void *)container);
		}
	} else {
		// TODO check this during encoding
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		while ((container = (PortContainer *) Queue_Dequeue(com->usingQ)) != NULL) {
			ComponentPortSetData(&com->srcPort, container);
		}
		while ((container = ComponentPortGetData(&com->srcPort)) != NULL) {
			ComponentPortSetData(&com->srcPort, container);
		}
	}
}

Int32 ComponentWait(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	Int32 ret;
	Int64 retval;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	if ((supportThread == FALSE) || (com->thread == NULL)) {
		return (com->state != COMPONENT_STATE_TERMINATED) ? 2 : 0;
	}

	ret = osal_thread_timedjoin(com->thread, (void **)&retval, 100);
	if (ret == 0) {
		com->thread = NULL;
		WaitReturningPortData(com);
	}
	return ret;
}

Int32 ComponentSignalUserFd(ComponentImpl * com, Int32 fd)
{
	MCTaskContext *taskCtx;
	Uint32 i;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *) com->taskCtx;
	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL taskCtx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	osal_mutex_lock(taskCtx->statusLock);
	taskCtx->pollFd = fd;
	if ((com->SignalWaitQueue != NULL) && (taskCtx->pollFd > 0)) {
		for(i = 0; i < taskCtx->status.cur_output_buf_cnt; i++) {
			com->SignalWaitQueue(com, taskCtx->instIdx,
				COMPONENT_PROCESS_STATE_PIC_DONE);
			VLOG(INFO, "%s Signal remain output buffer(%d).\n", FILE_TAG, i);
		}
	}
	osal_mutex_unlock(taskCtx->statusLock);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static BOOL HasPortData(ComponentImpl * com, PortContainer ** in,
				PortContainer ** out)
{
	BOOL success = FALSE;
	Int32 pthreadRet = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	*in = NULL;
	*out = NULL;

	switch (com->type) {
	case CNM_COMPONENT_TYPE_SOURCE:
		osal_mutex_lock(taskCtx->inputMutexLock);
		do {
			*out = ComponentPortPeekData(&com->sinkPort);
			if (*out == NULL) {
				ComponentImpl *sinkComponent;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				sinkComponent = (ComponentImpl *) com->sinkPort.connectedComponent;
				if ((sinkComponent != NULL) && (sinkComponent->terminate == TRUE)) {
					/* I can't live without you */
					com->terminate = TRUE;
				}
				pthreadRet = pthread_cond_wait(&taskCtx->inputQueueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) taskCtx->inputMutexLock);
				if (pthreadRet != 0) {
					break;
				}
			}
		} while ((*out == NULL) && (com->terminate == FALSE) && (com->portFlush == FALSE));
		osal_mutex_unlock(taskCtx->inputMutexLock);
		if (*out != NULL) {
			success = TRUE;
		}
		if (com->debugLevel >= DEBUG_LEVEL3) {
			VLOG(INFO, "%s[core%02d]%02d Component %s out %p, sink port input queue count %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, *out, com->sinkPort.inputQ->count);
		}
		break;
	case CNM_COMPONENT_TYPE_FILTER:
		*in = ComponentPortPeekData(&com->srcPort);
		*out = ComponentPortPeekData(&com->sinkPort);
		if (com->debugLevel >= DEBUG_LEVEL3) {
			VLOG(INFO, "%s[core%02d]%02d Component %s in %p out %p, source port input queue count %d, sink port input queue count %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, *in, *out,
				com->srcPort.inputQ->count, com->sinkPort.inputQ->count);
		}
		/* A filter component needs an container for output */
		success = (BOOL) (*out != NULL);
		break;
	case CNM_COMPONENT_TYPE_SINK:
		osal_mutex_lock(taskCtx->outputMutexLock);
		do {
			*in = ComponentPortPeekData(&com->srcPort);
			if (*in == NULL) {
				pthreadRet = pthread_cond_wait(&taskCtx->outputQueueCond,
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
								(pthread_mutex_t *) taskCtx->outputMutexLock);
				if (pthreadRet != 0) {
					break;
				}
			}
		} while ((*in == NULL) && (com->terminate == FALSE) && (com->portFlush == FALSE));
		osal_mutex_unlock(taskCtx->outputMutexLock);
		if (*in != NULL) {
			success = TRUE;
		}
		if (com->debugLevel >= DEBUG_LEVEL3) {
			VLOG(INFO, "%s[core%02d]%02d Component %s in %p, source port input queue count %d\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, *in, com->srcPort.inputQ->count);
		}
		break;
	default:
		/* SINGLE COMPONENT */
		success = TRUE;
		break;
	}
	
	if (*in != NULL) {
		(*in)->reuse = TRUE;
	}
	if (*out != NULL) {
		(*out)->reuse = TRUE;
	}

	return success;
}

static BOOL ReturnPortContainer(ComponentImpl * com, BOOL inputConsumed,
				BOOL hasOutput)
{
	BOOL doReturn = FALSE;
	BOOL returned = FALSE;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	switch (com->type) {
	case CNM_COMPONENT_TYPE_FILTER:
		doReturn = (BOOL) (hasOutput || inputConsumed);
		break;
	case CNM_COMPONENT_TYPE_SINK:
		doReturn = inputConsumed;
		break;
	default:
		doReturn = FALSE;
		break;
	}

	if (doReturn) {
		PortContainer *container;
		Uint32 i, numItems = Queue_Get_Cnt(com->usingQ);
		for (i = 0; i < numItems; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			container = (PortContainer *) Queue_Dequeue(com->usingQ);
			if (container == NULL) {
				break;
			}
			// Intentionally infinite loop to debug easily
			ComponentGetParameter(NULL, com, GET_PARAM_COM_IS_CONTAINER_CONUSUMED,
				(void *)container);
			if (container->consumed == TRUE) {
				osal_mutex_lock(taskCtx->inputMutexLock);
				ComponentPortSetData(&com->srcPort, container);
				pthread_cond_signal(&taskCtx->inputQueueCond);
				osal_mutex_unlock(taskCtx->inputMutexLock);
				if (com->debugLevel >= DEBUG_LEVEL3) {
					VLOG(INFO, "%s[core%02d]%02d Component %s return buffer.\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name);
				}
				// Return the used source data
				returned = TRUE;
				break;
			} else {
				Queue_Enqueue(com->usingQ, container);
			}
		}
	}

	return returned;
}

/* code review E1: No need to return value */
static void SendClockSignal(ComponentImpl * com)
{
	if (com->Hz) {
		PortContainerClock data;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ClockData *com_clk = (ClockData *) com->internalData;
		//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
		BOOL send = FALSE;

		if (com_clk->start == FALSE) {
			com_clk->start = TRUE;
			com_clk->lastClock = osal_gettime();
			send = TRUE;
		} else {
			Uint32 diff = (Uint32)osal_gettime() - (Uint32)com_clk->lastClock;
			send = (diff >= com->Hz);
		}

		if (send == TRUE) {
			data.type = (uint32_t)CNM_PORT_CONTAINER_TYPE_CLOCK;
			com->Execute(com, (PortContainer *) & data, NULL);
		}
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void DoSourceExecute(ComponentImpl * com, PortContainer * in,
					PortContainer *out)
{
	Int32 ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if ((out == NULL) || (out->reuse == TRUE)) {
		return;
	}

	if (out->ownedByClient == TRUE) {
		if ((taskCtx->userCallback.on_input_buffer_available != NULL) &&
			(com->CheckBufferValid != NULL) && (com->GetBufferInfo != NULL)) {
			InputBufferCallbackFunc func =
				taskCtx->userCallback.on_input_buffer_available;
			media_codec_buffer_t buf;

			osal_memset(&buf, 0x00, sizeof(media_codec_buffer_t));
			com->GetBufferInfo(com, out, &buf, NULL);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			func(taskCtx->userdata, (void *)&buf);
			if (com->CheckBufferValid(com, out, &buf) == FALSE) {
				VLOG(ERR, "%s[core%02d]%02d Component %s invalid input buffer!\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name);
				out->reuse = TRUE;
			} else {
				osal_mutex_lock(taskCtx->statusLock);
				out->ownedByClient = FALSE;
				ComponentPortGetData(&com->sinkPort);
				// Send data to the sink component
				ComponentPortSetData(&com->sinkPort, out);
				taskCtx->status.cur_input_buf_cnt++;
				taskCtx->status.cur_input_buf_size += GetCodecBufferSize(&buf);
				taskCtx->status.total_input_buf_cnt++;
				WriteEventFd(com);
				osal_mutex_unlock(taskCtx->statusLock);
			}
		} else {
			do {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = pthread_mutex_trylock(taskCtx->mutexLock);
				if ((ret == 0) || (com->terminate == TRUE) ||
					(com->portFlush == TRUE)) {
					// Process source port output queue
					ComponentPortGetData(&com->sinkPort);
					// Send data to the source port input queue
					ComponentPortSetData(&com->srcPort, out);
					pthread_cond_signal(&taskCtx->inputDequeueCond);
					if (ret == 0) {
						//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						pthread_mutex_unlock(taskCtx->mutexLock);
					}
					break;
				} else {
					usleep(SLEEP_TIME);
				}
			} while (ret != 0);
			if (com->debugLevel >= DEBUG_LEVEL4) {
				VLOG(INFO, "%s[core%02d]%02d Component %s source port set %d %d %d\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name,
					com->srcPort.outputQ->count,
					com->srcPort.inputQ->count,
					com->usingQ->count);
			}
		}
	} else if (out->consumed == TRUE) {
		// in this case we can't use using queue, user may be using it.
		// here it must insert the out to the src inputQ to insert after
		// input
		osal_mutex_lock(taskCtx->statusLock);
		ComponentPortGetData(&com->sinkPort);
		ComponentPortSetData(&com->sinkPort, out);
		WriteEventFd(com);
		osal_mutex_unlock(taskCtx->statusLock);
	} else {
		VLOG(TRACE, "%s <%s:%d> ownedByClient and consumed flag is FALSE.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
	}
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void DoFilterExecute(ComponentImpl * com, PortContainer * in,
					PortContainer *out)
{
	BOOL ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if (taskCtx->taskState == MEDIA_CODEC_STATE_FLUSHING) {
		return;
	}

	if ((in != NULL) && (in->reuse == FALSE)) {
		Queue_Enqueue(com->usingQ, (void *)in);
		// The "in" container still exists in a source port.
		// It removes the container from the source port.
		ComponentPortGetData(&com->srcPort);
		if (com->debugLevel >= DEBUG_LEVEL4) {
			VLOG(INFO, "%s[core%02d]%02d Component %s set enqueue using queue size %d.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, com->usingQ->count);
		}
	}
	osal_mutex_lock(taskCtx->statusLock);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((out != NULL) && (out->reuse == FALSE)) {
		// The "out" container still exists in a sink port.
		// It removes the container from the the sink port.
		// If the container has no content, it has to be reused.
		osal_mutex_lock(taskCtx->outputMutexLock);
		ComponentPortGetData(&com->sinkPort);
		// Send data to the sink component
		if (com->debugLevel >= DEBUG_LEVEL4) {
			VLOG(INFO, "%s[core%02d]%02d Component %s set data into sink port.\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
		ComponentPortSetData(&com->sinkPort, out);
		pthread_cond_signal(&taskCtx->outputQueueCond);
		osal_mutex_unlock(taskCtx->outputMutexLock);
		taskCtx->status.cur_output_buf_cnt++;
		taskCtx->status.cur_output_buf_size +=
			(com->GetPortContainerSize != NULL ? com->GetPortContainerSize(com, out, FALSE)
			: 0U);
		taskCtx->status.total_output_buf_cnt++;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	} else if ((out != NULL) && (out->reuse == (BOOL)PORT_CONTAINER_REUSE_WITHOUT_READER)) {
		osal_mutex_lock(taskCtx->outputMutexLock);
		ComponentPortGetData(&com->sinkPort);
		Queue_Enqueue(com->sinkPort.inputQ, out);
		osal_mutex_unlock(taskCtx->outputMutexLock);
	}

	// Return a consumed container to the source port.
	ret = ReturnPortContainer(com, ((in != NULL) && (in->consumed == TRUE)),
				((out != NULL) && (out->reuse == FALSE)));
	if (ret != FALSE) {
		if (taskCtx->status.cur_input_buf_cnt > 0U) {
			taskCtx->status.cur_input_buf_cnt--;
		}
		if (taskCtx->status.cur_input_buf_size > 0U) {
			taskCtx->status.cur_input_buf_size -=
				(com->GetPortContainerSize != NULL ? com->GetPortContainerSize(com, in, TRUE)
				: 0U);
		}
	}
	if ((out != NULL) && (out->reuse == FALSE)) {
		if ((com->SignalWaitQueue != NULL) && (taskCtx->pollFd > 0)) {
			com->SignalWaitQueue(com, taskCtx->instIdx,
				COMPONENT_PROCESS_STATE_PIC_DONE);
		}
		if (com->SetComStatus != NULL) {
			mc_inter_status_t tmpStatus = taskCtx->status;
			if (taskCtx->userStatusEnable == TRUE) {
				tmpStatus.cur_output_buf_cnt =
					taskCtx->userStatus.cur_user_output_buf_cnt;
				tmpStatus.cur_output_buf_size =
					taskCtx->userStatus.cur_user_output_buf_size;
				tmpStatus.total_output_buf_cnt =
					taskCtx->userStatus.total_user_output_buf_cnt;
			}
			com->SetComStatus(com, out, taskCtx->instIdx, &tmpStatus);
		}
	}
	osal_mutex_unlock(taskCtx->statusLock);
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void DoSinkExecute(ComponentImpl * com, PortContainer * in,
					PortContainer *out)
{
	Int32 ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;

	if ((in == NULL) || (in->reuse == TRUE)) {
		return;
	}

	if (in->ownedByClient == TRUE) {
		if ((taskCtx->userCallback.on_output_buffer_available != NULL) &&
			(com->CheckBufferValid != NULL) && (com->GetBufferInfo != NULL)) {
			OutputBufferCallbackFunc func =
				taskCtx->userCallback.on_output_buffer_available;
			media_codec_buffer_t buf;
			media_codec_output_buffer_info_t bufInfo;

			osal_memset(&buf, 0x00, sizeof(media_codec_buffer_t));
			com->GetBufferInfo(com, in, &buf, (void *)&bufInfo);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			func(taskCtx->userdata, (void *)&buf, &bufInfo);
			if (com->CheckBufferValid(com, in, &buf) == FALSE) {
				VLOG(ERR, "%s[core%02d]%02d Component %s invalid output buffer!\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name);
				in->reuse = TRUE;
			} else {
				osal_mutex_lock(taskCtx->statusLock);
				in->ownedByClient = FALSE;
				in->consumed = TRUE;
				ComponentPortGetData(&com->srcPort);
				// Send data to the sink component
				ComponentPortSetData(&com->srcPort, in);
				taskCtx->status.cur_output_buf_cnt--;
				taskCtx->status.cur_output_buf_size -= GetCodecBufferSize(&buf);
				WriteEventFd(com);
				osal_mutex_unlock(taskCtx->statusLock);
			}
		} else {
			do {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				ret = pthread_mutex_trylock(taskCtx->mutexLock);
				if ((ret == 0) || (com->terminate == TRUE) ||
					(com->portFlush == TRUE)) {
					// Process source port output queue
					ComponentPortGetData(&com->srcPort);
					// Send data to the sink port output queue
					ComponentPortSetData(&com->sinkPort, in);
					pthread_cond_signal(&taskCtx->outputDequeueCond);
					if (ret == 0) {
						//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
						pthread_mutex_unlock(taskCtx->mutexLock);
					}
					break;
				} else {
					usleep(SLEEP_TIME);
				}
			} while (ret != 0);
			if (com->debugLevel >= DEBUG_LEVEL4) {
				VLOG(INFO, "%s[core%02d]%02d Component %s sink port set %d %d %d\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name,
					com->sinkPort.outputQ->count,
					com->sinkPort.inputQ->count,
					com->usingQ->count);
			}
		}
	} else if (in->consumed == TRUE) {
		// in this case we can't use using queue, user may be using it.
		osal_mutex_lock(taskCtx->statusLock);
		ComponentPortGetData(&com->srcPort);
		ComponentPortSetData(&com->srcPort, in);
		taskCtx->status.cur_output_buf_cnt--;
		taskCtx->status.cur_output_buf_size -=
			(com->GetPortContainerSize != NULL ? com->GetPortContainerSize(com, in, FALSE) : 0U);
		taskCtx->status.total_output_buf_cnt--;
		WriteEventFd(com);
		osal_mutex_unlock(taskCtx->statusLock);
	} else {
		VLOG(TRACE, "%s <%s:%d> ownedByClient and consumed flag is FALSE.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
	}
}

static BOOL Execute(ComponentImpl * com)
{
	PortContainer *in = NULL;
	PortContainer *out = NULL;
	BOOL success = TRUE;

	SendClockSignal(com);

	if ((com->pause == FALSE) && (HasPortData(com, &in, &out) == TRUE)) {
		success = com->Execute(com, in, out);
		if (success == FALSE) {
			VLOG(ERR, "%s[core%02d]%02d Component %s will be terminated.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
			com->terminate = TRUE;
		}

		if (com->type == CNM_COMPONENT_TYPE_SINK) {
			DoSinkExecute(com, in, out);
		}
		if (com->type == CNM_COMPONENT_TYPE_SOURCE) {
			DoSourceExecute(com, in, out);
		}
		if (com->type == CNM_COMPONENT_TYPE_FILTER) {
			DoFilterExecute(com, in, out);
		}
	}

	if (com->portFlush == TRUE) {
		// Flush all data in the source port
		WaitReturningPortData(com);
		com->portFlush = FALSE;
	}

	return success;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void DoYourJob(ComponentImpl * com)
{
	BOOL success;
	BOOL done = FALSE;
	ComponentImpl *sinkComponent;

	if (MCErrorGet() == MC_ERROR_HANGUP) {
		VLOG(ERR, "%s[core%02d]%02d The task(%s) hangs up!", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		com->terminate = TRUE;
	} else {
		switch (com->state) {
		case COMPONENT_STATE_CREATED:
			success = com->Prepare(com, &done);
			if ((success == TRUE) && (done == TRUE)) {
				com->state = COMPONENT_STATE_PREPARED;
			}
			break;
		case COMPONENT_STATE_PREPARED:
			success = Execute(com);
			if (success == TRUE) {
				com->state = COMPONENT_STATE_EXECUTED;
			}
			break;
		case COMPONENT_STATE_EXECUTED:
			success = Execute(com);
			break;
		default:
			success = FALSE;
			break;
		}
		com->success = success;
		if (success == FALSE) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			MCTaskContext *taskCtx = (MCTaskContext *) com->taskCtx;
			Int32 mediaError = HB_MEDIA_ERR_UNKNOWN;
			if (com->GetMediaError != NULL) {
				mediaError = com->GetMediaError(com);
			}
			MCTaskSetErrorStateLocked(taskCtx, mediaError);
			if (taskCtx->userCallback.on_media_codec_message != NULL) {
				MessageCallbackFunc func =
					taskCtx->userCallback.on_media_codec_message;
				func(taskCtx->userdata, HB_MEDIA_ERR_CODING_FAILED);
			}
			com->terminate = TRUE;
		}
	}

	/* Check if connected components are terminated */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sinkComponent = (ComponentImpl *) com->sinkPort.connectedComponent;
	if ((sinkComponent != NULL) && (sinkComponent->terminate == TRUE)) {
		/* I can't live without you */
		com->terminate = TRUE;
	}

	if (com->terminate == TRUE) {
		if (com->success != TRUE) {
			VLOG(ERR, "%s[core%02d]%02d The component(%s) abnormal quit!",
				FILE_TAG, com->coreIdx, com->instIdx, com->name);
			(void)com->Destroy(com);
		}
		com->state = COMPONENT_STATE_TERMINATED;
	}
}

static Int32 SetupFilterFd(ComponentImpl * component) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	MCTaskContext *taskCtx = (MCTaskContext *) component->taskCtx;
	BOOL ret;

	if ((component->type != CNM_COMPONENT_TYPE_FILTER) ||
		(component->workMode == COMP_POLL_WORK_MODE) ||
		((taskCtx->type != MC_APP_VIDEO) &&
		(taskCtx->type != MC_APP_JPEG))) {
		return 0;
	}

	// filer comp don't need event fd
	DestroyEventFd(component);

	if (component->GetPollIntFd != NULL) {
		ret = component->GetPollIntFd(component, &component->pollIntFd);
		if ((ret != TRUE) || (component->pollIntFd <= 0)) {
			VLOG(ERR, "%s[core%02d]%02d Component %s fails to get poll intFd(%d).\n",
				FILE_TAG, component->coreIdx, component->instIdx, component->name, component->pollIntFd);
			return -1;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d Component %s has no GetPollIntFd.\n",
			FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx, component->name);
		return -1;
	}

	return 0;
}

/* code review E1: No need to return value */
static void ReleaseFilterFd(ComponentImpl * component)
{
	if (component->pollIntFd > 0) {
		close(component->pollIntFd);
		component->pollIntFd = 0;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int SelectFd(ComponentImpl * component) {
	ComponentImpl *filterCom = component;
	ComponentImpl *srcCom, *sinkCom;
	PortContainer *in = NULL;
	PortContainer *out = NULL;
	Int32 stateDoing = 0;
	Int32 ret;

#ifdef COMP_USE_POLL_FUNC
	Int32 idx = 0;
	struct pollfd fds[POLL_FD_SIZE];
#else
	fd_set readFds;
	struct timeval tv = {SELECT_TIMEOUT, 0};
#endif
	Int32 tmp_in_eventfd = 0, tmp_out_eventfd = 0;

	uint64_t lastTime = 0;
	uint16_t tmp = 0;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (filterCom->type != CNM_COMPONENT_TYPE_FILTER) {
		VLOG(ERR, "%s[core%02d]%02d Invalid com(%s) type %d.\n",
			FILE_TAG, filterCom->coreIdx, filterCom->instIdx, filterCom->name, filterCom->type);
		return -1;
	} else if (filterCom->state == COMPONENT_STATE_TERMINATED) {
		return 0;
	}
	HasPortData(filterCom, &in, &out);

	if ((filterCom->IsExecutable != NULL) &&
		(filterCom->IsExecutable(filterCom, in, out, &stateDoing) == TRUE)) {
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	srcCom = filterCom->srcPort.connectedComponent;
	sinkCom = filterCom->sinkPort.connectedComponent;
	if ((srcCom == NULL) || !TestEventFdValid(srcCom) ||
		(sinkCom == NULL) || !TestEventFdValid(sinkCom) ||
		(filterCom->pollIntFd <= 0)) {
		VLOG(ERR, "%s[core%02d]%02d Invalid connected com(%p or %p) or evenfd(%d or %d).\n",
			FILE_TAG, filterCom->coreIdx, filterCom->instIdx, srcCom, sinkCom,
			srcCom != NULL ? COMP_EVENT_FD(srcCom) : 0, sinkCom != NULL ? COMP_EVENT_FD(sinkCom) : 0);
		return -1;
	}
#ifdef COMP_USE_POLL_FUNC
	osal_memset(fds, 0x00, sizeof(fds));
	tmp_in_eventfd = COMP_EVENT_FD(srcCom);
	tmp_out_eventfd = COMP_EVENT_FD(sinkCom);

	if (in == NULL) {
		fds[idx].fd = tmp_in_eventfd;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		tmp = (uint16_t)POLLIN | (uint16_t)POLLHUP | (uint16_t)POLLERR;
		fds[idx].events = (int16_t)tmp;
		fds[idx].revents = 0;
		idx++;
	}
	if (out == NULL) {
		fds[idx].fd = tmp_out_eventfd;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		tmp = (uint16_t)POLLIN | (uint16_t)POLLHUP | (uint16_t)POLLERR;
		fds[idx].events = (int16_t)tmp;
		fds[idx].revents = 0;
		idx++;
	}
	if (stateDoing != 0) {
		fds[idx].fd = filterCom->pollIntFd;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		tmp = (uint16_t)POLLIN | (uint16_t)POLLHUP | (uint16_t)POLLERR;
		fds[idx].events = (int16_t)tmp;
		fds[idx].revents = 0;
		idx++;
	}

	if (component->debugLevel >= DEBUG_LEVEL3) {
		lastTime = osal_gettime_us();
		VLOG(INFO, "%s[core%02d]%02d Start select in=%p, out=%p, fd0=%d, fd1=%d, fd2=%d.\n",
			FILE_TAG, filterCom->coreIdx, filterCom->instIdx, in, out, fds[0].fd, fds[1].fd, fds[2].fd);
	}

	ret = poll(fds, (nfds_t)idx, SELECT_TIMEOUT * ONE_SEC_TO_MS);

	if (component->debugLevel >= DEBUG_LEVEL3) {
		VLOG(INFO, "%s[core%02d]%02d Select cost: %lld\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, osal_gettime_us()- lastTime);
	}
	if (ret < 0) {
		int32_t tmp_loglevel = ERR;
#ifdef __QNX__
		if (errno == EINTR)
			tmp_loglevel = INFO;
#endif
		VLOG(tmp_loglevel, "%s[core%02d]%02d poll fd = %d abort.(err %s)\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx,
			idx, strerror(errno));
	} else if (ret == 0) {
		HasPortData(filterCom, &in, &out);
		VLOG(INFO, "%s[core%02d]%02d Time out to select fd = %d in = %p out = %p.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx,
			idx, in, out);
	} else {
		uint64_t val = 0;
		int i = 0;

		for (i = 0; i < idx; i ++) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			if ((((uint32_t)fds[i].revents & (uint32_t)POLLIN) != 0U) ||
				(((uint32_t)fds[i].revents & (uint32_t)POLLHUP) != 0U) ||
				(((uint32_t)fds[i].revents & (uint32_t)POLLERR) != 0U)) {
				if (fds[i].fd == tmp_in_eventfd) {
					if ((uint64_t)read(tmp_in_eventfd, &val, sizeof(val)) < sizeof(val)) {
						VLOG(WARN, "%s%02d Failed to get eventFd.\n", FILE_TAG, filterCom->instIdx);
					}
					if (component->debugLevel >= DEBUG_LEVEL3) {
						VLOG(INFO, "%s[core%02d]%02d Get Info from source comp %llu event %d.\n",
							FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val, fds[i].revents);
					}
				} else if (fds[i].fd == tmp_out_eventfd) {
					if ((uint64_t)read(tmp_out_eventfd, &val, sizeof(val)) < sizeof(val)) {
						VLOG(WARN, "%s%02d Failed to get eventFd.\n", FILE_TAG, filterCom->instIdx);
					}
					if (component->debugLevel >= DEBUG_LEVEL3) {
						VLOG(INFO, "%s[core%02d]%02d Get Info from sink comp %llu event %d.\n",
							FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val, fds[i].revents);
					}
				} else if (fds[i].fd == filterCom->pollIntFd) {
					if (component->debugLevel >= DEBUG_LEVEL3) {
						VLOG(INFO, "%s[core%02d]%02d Get Info from filter comp %llu event %d.\n",
							FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val, fds[i].revents);
					}
				} else {
					VLOG(INFO, "%s[core%02d]%02d NO FD????.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx);
				}
			}
		}
	}
#else
	FD_ZERO(&readFds);
	if (in == NULL) {
		FD_SET(tmp_in_eventfd, &readFds);
	}
	if (out == NULL) {
		FD_SET(tmp_out_eventfd, &readFds);
	}
	FD_SET(filterCom->pollIntFd, &readFds);

	if (component->debugLevel >= DEBUG_LEVEL3) {
		lastTime = osal_gettime_us();
		VLOG(INFO, "%s[core%02d]%02d Start select in = %p out = %p.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, in, out);
	}
	ret = select(FD_SETSIZE, &readFds, NULL, NULL, &tv);
	if (component->debugLevel >= DEBUG_LEVEL3) {
		VLOG(INFO, "%s[core%02d]%02d Select cost: %lld\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, osal_gettime_us()- lastTime);
	}

	if (ret < 0) {
		VLOG(ERR, "%s[core%02d]%02d Fail to select fd = %d.(err %s)\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx,
			FD_SETSIZE, strerror(errno));
	} else if (ret == 0) {
		HasPortData(filterCom, &in, &out);
		VLOG(INFO, "%s[core%02d]%02d Time out to select fd = %d in = %p out = %p.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx,
			FD_SETSIZE, in, out);
	} else {
		uint64_t val = 0;
		if (FD_ISSET(tmp_in_eventfd, &readFds)) {
			if (read(tmp_in_eventfd, &val, sizeof(val)) < sizeof(val)) {
				VLOG(WARN, "%s%02d Failed to get eventFd.\n", FILE_TAG, filterCom->instIdx);
			}
			if (component->debugLevel >= DEBUG_LEVEL3) {
				VLOG(INFO, "%s[core%02d]%02d Get Info from source comp %d.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val);
			}
		} else if (FD_ISSET(tmp_out_eventfd, &readFds)) {
			if (read(tmp_out_eventfd, &val, sizeof(val)) < sizeof(val)) {
				VLOG(WARN, "%s%02d Failed to get eventFd.\n", FILE_TAG, filterCom->instIdx);
			}
			if (component->debugLevel >= DEBUG_LEVEL3) {
				VLOG(INFO, "%s[core%02d]%02d Get Info from sink comp %d.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val);
			}
		} else if (FD_ISSET(filterCom->pollIntFd, &readFds)) {
			if (component->debugLevel >= DEBUG_LEVEL3) {
				VLOG(INFO, "%s[core%02d]%02d Get Info from filter comp %d.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx, val);
			}
		} else {
			VLOG(INFO, "%s[core%02d]%02d NO FD????.\n", FILE_TAG, filterCom->coreIdx, filterCom->instIdx);
		}
	}
#endif
	if ((component->debugLevel >= DEBUG_LEVEL1) &&
		(component->type == CNM_COMPONENT_TYPE_FILTER) &&
		(component->SetComStatus != NULL)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		MCTaskContext *taskCtx = (MCTaskContext *) component->taskCtx;
		mc_inter_status_t tmpStatus = taskCtx->status;
		osal_mutex_lock(taskCtx->statusLock);
		if (taskCtx->userStatusEnable == TRUE) {
			tmpStatus.cur_output_buf_cnt =
				taskCtx->userStatus.cur_user_output_buf_cnt;
			tmpStatus.cur_output_buf_size =
				taskCtx->userStatus.cur_user_output_buf_size;
			tmpStatus.total_output_buf_cnt =
				taskCtx->userStatus.total_user_output_buf_cnt;
		}
		component->SetComStatus(component, NULL, taskCtx->instIdx, &tmpStatus);
		osal_mutex_unlock(taskCtx->statusLock);
	}

	return 0;
}

/* code review E1: No need to return value */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void DoThreadWork(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) arg;
	MCTaskContext *taskCtx;
	char name[MAX_FILE_PATH]={0};
	Uint64 curTime = 0, lastTime = 0;

	if ((com == NULL) || (com->taskCtx == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid com %p or taskCtx %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, com,
			com != NULL? com->taskCtx : NULL);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *) com->taskCtx;
	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL taskCtx!\n",
			FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	(void)snprintf(name, sizeof(name), "%s-%d", com->name, com->instIdx);
#if defined(__linux__)
	prctl(PR_SET_NAME, name);
#else
	pthread_setname_np(0, name);
#endif
	if (SetupFilterFd(com) != 0) {
		com->terminate = TRUE;
	} else {
		if (TestEventFdValid(com) || (com->pollIntFd > 0)) {
			VLOG(INFO, "%s%02d Thread(%s) works in select Mode!\n", FILE_TAG, com->instIdx, com->name);
		} else {
			VLOG(INFO, "%s[core%02d]%02d Thread(%s) works in polling Mode!\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
		}
	}

	while (com->terminate == FALSE) {
		lastTime = osal_gettime_us();
		DoYourJob(com);
		curTime = osal_gettime_us();
		if (TestEventFdValid(com) || (com->pollIntFd > 0)) {
			Int32 ret = 0;
			if (com->type == CNM_COMPONENT_TYPE_FILTER) {
				ret = SelectFd(com);
			} else {
				ret = -1;
			}
			if (ret != 0) {
				if (curTime - lastTime < (uint64_t)SLEEP_TIME) {
					usleep(SLEEP_TIME);
				}
			}
		} else {
			if (curTime - lastTime < (uint64_t)SLEEP_TIME) {
					usleep(SLEEP_TIME);
			}
			//osal_msleep(2);	// To yield schedule
		}
	}

	// signal all waiting queue
	if (com->type == CNM_COMPONENT_TYPE_SOURCE) {
		VLOG(INFO, "%s[core%02d]%02d Signal input dequeue.\n", FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx);
		pthread_cond_signal(&taskCtx->inputDequeueCond);
	}
	// TODO(lei.zhu) Try to do this only in video decoder
	if (com->type == CNM_COMPONENT_TYPE_FILTER) {
		VLOG(INFO, "%s[core%02d]%02d Signal userdata dequeue.\n", FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx);
		pthread_cond_signal(&taskCtx->userDataCond);
		if ((taskCtx->pollFd > 0) && (com->SignalWaitQueue != NULL)) {
			VLOG(INFO, "%s[core%02d]%02d Signal Wait queue.\n", FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx);
			com->SignalWaitQueue(com, taskCtx->instIdx,
				COMPONENT_PROCESS_STATE_TEMINATE);
		}
		// here we should signal internal input/output queue
		osal_mutex_lock(taskCtx->inputMutexLock);
		pthread_cond_signal(&taskCtx->inputQueueCond);
		osal_mutex_unlock(taskCtx->inputMutexLock);
		osal_mutex_lock(taskCtx->outputMutexLock);
		pthread_cond_signal(&taskCtx->outputQueueCond);
		osal_mutex_unlock(taskCtx->outputMutexLock);
	}
	if (com->type == CNM_COMPONENT_TYPE_SINK) {
		VLOG(INFO, "%s[core%02d]%02d Signal output dequeue.\n", FILE_TAG, taskCtx->coreIdx, taskCtx->instIdx);
		pthread_cond_signal(&taskCtx->outputDequeueCond);
	}

	ReleaseFilterFd(com);
	VLOG(INFO, "%s[core%02d]%02d Component %s has been terminated.\n", FILE_TAG, com->coreIdx, com->instIdx, com->name);
	com->state = COMPONENT_STATE_TERMINATED;
}

ComponentState ComponentExecute(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return COMPONENT_STATE_TERMINATED;
	}
	if (supportThread) {
		com->thread = osal_thread_create(DoThreadWork, (void *)com);
	} else {
		DoYourJob(com);
	}

	return com->state;
}

BOOL ComponentStop(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	MCTaskContext *taskCtx;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *) com->taskCtx;

	if (com->terminate == FALSE) {
		com->terminate = TRUE;
		if (supportThread == FALSE) {
			com->state = COMPONENT_STATE_TERMINATED;
			WaitReturningPortData(com);
		}
	}
	if (com->type == CNM_COMPONENT_TYPE_SOURCE && taskCtx != NULL) {
		pthread_cond_signal(&taskCtx->inputQueueCond);
	} else if (com->type == CNM_COMPONENT_TYPE_SINK && taskCtx != NULL) {
		pthread_cond_signal(&taskCtx->outputQueueCond);
	} else if (com->type == CNM_COMPONENT_TYPE_FILTER) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		WriteEventFd((ComponentImpl *)com->srcPort.connectedComponent);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		WriteEventFd((ComponentImpl *)com->sinkPort.connectedComponent);
	} else {
		VLOG(ERR, "%s <%s:%d> Wrong component type or taskCtx is NULL.\n",
			FILE_TAG, __FUNCTION__, __LINE__);
	}

	return TRUE;
}

BOOL ComponentPause(Component component, BOOL doPause)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if ((com->terminate == FALSE) && (com->pause != doPause)) {
		com->pause = doPause;
	}

	return TRUE;
}

BOOL ComponentRelease(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (com->Release != NULL) {
		com->Release(com);
	}

	return TRUE;
}

BOOL ComponentDestroy(Component component, BOOL * ret)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	BOOL success;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (com->Destroy == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid destroy ptr.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (ret != NULL) {
		*ret = com->success;
	}

	if (com->type == CNM_COMPONENT_TYPE_SOURCE) {
		ComponentPortDestroy(&com->srcPort);
	}
	ComponentPortDestroy(&com->sinkPort);

	DestroyEventFd(com);
	success = com->Destroy(com);
	Queue_Destroy(com->usingQ);
	if (com->internalData != NULL) {
		osal_free(com->internalData);
		com->internalData = NULL;
	}

	osal_memset(com, 0x00, sizeof(ComponentImpl));
	osal_free(com);

	return success;
}

//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
CNMComponentParamRet ComponentGetParameter(Component from, Component to,
						GetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) to;
	CNMComponentParamRet ret;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if ((com->terminate == TRUE) && (com->state == COMPONENT_STATE_NONE)) {
		return CNM_COMPONENT_PARAM_TERMINATED;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = com->GetParameter((ComponentImpl *) from, com, commandType, data);
		if (ret == CNM_COMPONENT_PARAM_NOT_FOUND) {
			// Redirect a command.
			// Send a command other connected components.
			if (com->srcPort.connectedComponent == from) {
				// source component ----> current component -----> sink component
				to = com->sinkPort.connectedComponent;
			} else {
				// source component <---- current component <----- sink component
				to = com->srcPort.connectedComponent;
			}

			if (to == NULL) {
				VLOG(ERR, "%s <%s:%d> The command(%s) is not supported\n",
					FILE_TAG, __FUNCTION__, __LINE__,
					//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
					gGetParamName[commandType]);
				return CNM_COMPONENT_PARAM_FAILURE;
			}
			from = com;
			return ComponentGetParameter((Component *) from, to, commandType, data);
		}
	}

	return ret;
}

BOOL ComponentNotifyListeners(Component component, Uint64 event, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	Uint32 i = 0;
	Uint64 listeningEvents;
	void *context;
	ComponentListenerFunc update = NULL;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	for (i = 0; i < com->numListeners; i++) {
		listeningEvents = com->listeners[i].events;
		update = com->listeners[i].update;
		context = com->listeners[i].context;
		if (listeningEvents & event) {
			update(component, event, data, context);
		}
	}

	return TRUE;
}

BOOL ComponentRegisterListener(Component component, Uint64 events,
		ComponentListenerFunc func, void *context)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	Uint32 num;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	num = com->numListeners;

	if (num == (uint32_t)MAX_NUM_LISTENERS) {
		VLOG(ERR, "%s[core%02d]%02d %s:%d Fail to ComponentRegisterListener\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	com->listeners[num].events = events;
	com->listeners[num].update = func;
	com->listeners[num].context = context;
	com->numListeners = num + 1U;

	return TRUE;
}

BOOL ComponentUnregisterListener(Component component,
		ComponentListenerFunc func)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	Uint32 i = 0;
	Uint32 num;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	num = com->numListeners;

	if ((num == 0U) || (num >= (uint32_t)MAX_NUM_LISTENERS)) {
		VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to ComponentUnregisterListener\n",
			FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__);
		return FALSE;
	}

	for (i = 0; i < num; i++) {
		if (com->listeners[i].update == func) {
			com->listeners[i].events = 0ll;
			com->listeners[i].update = NULL;
			com->listeners[i].context = NULL;
			com->numListeners -= 1U;
			break;
		}
	}
	if (i == num) {
		return FALSE;
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
CNMComponentParamRet ComponentSetParameter(Component from, Component to,
						SetParameterCMD commandType, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) to;
	CNMComponentParamRet ret;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return CNM_COMPONENT_PARAM_FAILURE;
	}

	if (com->terminate == TRUE) {
		return CNM_COMPONENT_PARAM_FAILURE;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = com->SetParameter((ComponentImpl *) from, com, commandType, data);
		if (ret == CNM_COMPONENT_PARAM_NOT_FOUND) {
			if (from == NULL) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> NULL from component(%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, commandType);
				return CNM_COMPONENT_PARAM_FAILURE;
			}
			// Redirect a command.
			// Send a command other connected components.
			if (com->srcPort.connectedComponent == from) {
				// source component ----> current component -----> sink component
				to = com->sinkPort.connectedComponent;
			} else {
				// source component <---- current component <----- sink component
				to = com->srcPort.connectedComponent;
			}

			if (to == NULL) {
				VLOG(ERR, "%s[core%02d]%02d <%s:%d> Fail to set the command(%d).\n",
					FILE_TAG, com->coreIdx, com->instIdx, __FUNCTION__, __LINE__, commandType);
				return CNM_COMPONENT_PARAM_FAILURE;
			}
			from = com;
			return ComponentSetParameter((Component *) from, to, commandType, data);
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
BOOL ComponentPortCreate(Port * port, Component owner, Uint32 depth,
		Uint32 size)
{
	// Release the queues which are created previously.
	port->inputQ = Queue_Create_With_Lock(depth, size);
	port->outputQ = Queue_Create_With_Lock(depth, size);
	port->owner = owner;
	port->sequenceNo = 0;

	return TRUE;
}

BOOL ComponentPortSetData(Port * port, PortContainer * data)
{
	ComponentImpl *owner;

	if (data == NULL) {
		// Silent error
		return FALSE;
	}
	owner = (ComponentImpl *) &port->owner;
	data->consumed = FALSE;
	if (Queue_Enqueue(port->outputQ, (void *)data) == FALSE) {
		VLOG(INFO, "%s[core%02d]%02d %s %s FAILURE %d\n",
			FILE_TAG, owner->coreIdx, owner->instIdx,
			owner->name, __FUNCTION__, data->ownedByClient);
		return FALSE;
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
PortContainer *ComponentPortPeekData(Port * port)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	PortContainer *c = Queue_Peek(port->inputQ);

	if (c != NULL) {
		c->packetNo = port->sequenceNo;
	}

	return c;
}

PortContainer *ComponentPortGetData(Port * port)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	PortContainer *c = Queue_Dequeue(port->inputQ);

	if (c != NULL) {
		port->sequenceNo++;
	}

	return c;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void *ComponentWaitBeforePortGetData(Port * port)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	BOOL loop = TRUE;
	void *portData = NULL;

	while (loop == TRUE) {
		if (Queue_Get_Cnt(port->inputQ) > 0U) {
			portData = Queue_Dequeue(port->inputQ);
			loop = FALSE;
		}
	}

	return portData;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
BOOL ComponentPortDestroy(Port * port)
{
	Queue_Destroy(port->inputQ);
	Queue_Destroy(port->outputQ);
	port->connectedComponent = NULL;

	return TRUE;
}

/* code review E1: No need to return value */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void ComponentPortWaitReadyStatus(Port * port)
{
	while ((port->outputQ != NULL) && (Queue_Get_Cnt(port->outputQ) > 0U)) {
		osal_msleep(1);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
BOOL ComponentPortHasInputData(Port * port)
{
	return (Queue_Get_Cnt(port->inputQ) > 0U);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Uint32 ComponentPortGetSize(Port * port)
{
	return port->inputQ->size;
}

BOOL ComponentPortFlush(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (com->state == COMPONENT_STATE_EXECUTED) {
		com->portFlush = TRUE;
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
ComponentState ComponentGetState(Component component)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return COMPONENT_STATE_NONE;
	}

	return com->state;
}

BOOL ComponentChangeState(Component component, Uint32 state)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;

	if (com == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL component.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return FALSE;
	}

	if (((uint32_t)COMPONENT_STATE_NONE < state) && ((uint32_t)COMPONENT_STATE_MAX > state)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		com->state = state;
		return TRUE;
	}

	return FALSE;
}

/* return TRUE  - Go next step
 *        FALSE - Retry
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
BOOL ComponentParamReturnTest(CNMComponentParamRet ret, BOOL * success)
{
	BOOL retry = TRUE;

	switch (ret) {
	case CNM_COMPONENT_PARAM_FAILURE:
		retry = FALSE;
		*success = FALSE;
		break;
	case CNM_COMPONENT_PARAM_SUCCESS:
		retry = TRUE;
		*success = TRUE;
		break;
	case CNM_COMPONENT_PARAM_NOT_READY:
		retry = FALSE;
		*success = TRUE;
		break;
	case CNM_COMPONENT_PARAM_NOT_FOUND:
		retry = FALSE;
		*success = FALSE;
		break;
	case CNM_COMPONENT_PARAM_TERMINATED:
		retry = FALSE;
		*success = FALSE;
		break;
	default:
		retry = FALSE;
		*success = FALSE;
		break;
	}

	return retry;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
PortContainer *ComponentSourcePortGetData(Component component,
					media_codec_buffer_t * buffer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	Port *srcPort;
	PortContainer *c;

	if ((com == NULL) || (com->GetBufferInfo == NULL) ||
		(buffer == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid com %p or GetBufferInfo %p or buffer %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, com,
			com != NULL ? com->GetBufferInfo : NULL, buffer);
		return NULL;
	}

	srcPort = &com->srcPort;
	if (com->debugLevel >= DEBUG_LEVEL4) {
		VLOG(INFO, "%s[core%02d]%02d %s %s Dequeue source port(output queue size %d).\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__, srcPort->outputQ->count);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = Queue_Dequeue(srcPort->outputQ);
	if (c != NULL) {
		c->packetNo = srcPort->sequenceNo;
		srcPort->sequenceNo++;
		Queue_Enqueue(com->usingQ, (void *)c);
		com->GetBufferInfo(com, c, buffer, NULL);
		if (com->debugLevel >= DEBUG_LEVEL4) {
			VLOG(INFO, "%s[core%02d]%02d %s %s buffer addr 0x%llx\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ?
				buffer->vframe_buf.phy_ptr[0] : buffer->vstream_buf.phy_ptr));
		}
	}

	return c;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 ComponentSourcePortSetData(Component component,
			media_codec_buffer_t * buffer)
{
	Int32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	MCTaskContext *taskCtx = NULL;
	PortContainer *container;
	Uint32 i;
	Uint32 numItems;

	if ((com == NULL) || (com->CheckBufferValid == NULL) || (com->taskCtx == NULL) ||
		(buffer == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid com %p or CheckBufferValid %p or taskCtx %p or buffer %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, com,
			com != NULL ? com->CheckBufferValid : NULL,
			com != NULL ? com->taskCtx : NULL, buffer);
		return -1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = com->taskCtx;

	// case 1 codec allocated the input buffers
	numItems = Queue_Get_Cnt(com->usingQ);
	if (numItems > 0U) {
		// to protect the ctx->last
		osal_mutex_lock(taskCtx->statusLock);
		for (i = 0; i < numItems; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			container = (PortContainer *) Queue_Dequeue(com->usingQ);
			if (container == NULL) {
				VLOG(ERR, "%s[core%02d]%02d %s %s There is NULL container.\n",
					FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__);
				ret = -1;
				break;
			}
			if (com->CheckBufferValid(com, container, buffer) != FALSE) {
				container->ownedByClient = FALSE;
				Queue_Enqueue(com->sinkPort.outputQ, (void *)container);
				taskCtx->status.cur_input_buf_cnt++;
				taskCtx->status.cur_input_buf_size += GetCodecBufferSize(buffer);
				taskCtx->status.total_input_buf_cnt++;
				WriteEventFd(com);
				if (com->debugLevel >= DEBUG_LEVEL4) {
					VLOG(INFO, "%s[core%02d]%02d %s %s Queue source port (input queue size %d.)\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
						com->sinkPort.outputQ->count);
				}
				break;
			} else {
				Queue_Enqueue(com->usingQ, container);
			}
		}
		osal_mutex_unlock(taskCtx->statusLock);
		if (i == numItems) {
			VLOG(ERR, "%s[core%02d]%02d %s %s Invalid input buffer(phyaddr=0x%llx, size=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ? buffer->vframe_buf.phy_ptr[0] :
				buffer->vstream_buf.phy_ptr),
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ? buffer->vframe_buf.size :
				buffer->vstream_buf.size));
			container = NULL;
			ret = -1;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d %s %s There is no container.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__);
		ret = -1;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
PortContainer *ComponentSinkPortGetData(Component component,
					media_codec_buffer_t * buffer,
					media_codec_output_buffer_info_t * extraInfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	MCTaskContext *taskCtx = NULL;
	Port *sinkPort;
	PortContainer *c;

	if ((com == NULL) || (com->GetBufferInfo == NULL) || (com->taskCtx == NULL) ||
		(buffer == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid com %p or GetBufferInfo %p or taskCtx %p or buffer %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, com,
			com != NULL ? com->GetBufferInfo : NULL,
			com != NULL ? com->taskCtx : NULL, buffer);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = com->taskCtx;
	sinkPort = &com->sinkPort;
	if (com->debugLevel >= DEBUG_LEVEL4) {
		VLOG(INFO, "%s[core%02d]%02d %s %s Dequeue sink port (output queue size %d.)\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__, sinkPort->outputQ->count);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	c = Queue_Dequeue(sinkPort->outputQ);
	if (c != NULL) {
		c->packetNo = sinkPort->sequenceNo;
		sinkPort->sequenceNo++;
		Queue_Enqueue(com->usingQ, (void *)c);
		com->GetBufferInfo(com, c, buffer, (void *)extraInfo);
		osal_mutex_lock(taskCtx->statusLock);
		taskCtx->status.cur_output_buf_cnt--;
		taskCtx->status.cur_output_buf_size -= GetCodecBufferSize(buffer);
		osal_mutex_unlock(taskCtx->statusLock);
		if (com->debugLevel >= DEBUG_LEVEL4) {
			VLOG(INFO, "%s[core%02d]%02d %s %s buffer addr 0x%llx\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ?
				buffer->vframe_buf.phy_ptr[0] : buffer->vstream_buf.phy_ptr));
		}
	}

	return c;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 ComponentSinkPortSetData(Component component,
		media_codec_buffer_t * buffer)
{
	Int32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *com = (ComponentImpl *) component;
	PortContainer *container;
	Uint32 i;
	Uint32 numItems;

	if ((com == NULL) || (com->CheckBufferValid == NULL) ||
		(buffer == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid com %p or CheckBufferValid %p or buffer %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, com,
			com != NULL ? com->CheckBufferValid : NULL, buffer);
		return -1;
	}

	// case 1 codec allocated the output buffers
	numItems = Queue_Get_Cnt(com->usingQ);
	if (numItems > 0U) {
		for (i = 0; i < numItems; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			container = (PortContainer *) Queue_Dequeue(com->usingQ);
			if (container == NULL) {
				ret = -1;
				break;
			}
			if (com->CheckBufferValid(com, container, buffer) != FALSE) {
				container->ownedByClient = FALSE;
				container->consumed = TRUE;
				Queue_Enqueue(com->srcPort.outputQ, (void *)container);
				WriteEventFd(com);
				if (com->debugLevel >= DEBUG_LEVEL4) {
					VLOG(INFO, "%s[core%02d]%02d %s %s Queue sink port (input queue size %d(total %d)).\n",
						FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
						com->srcPort.outputQ->count,
						com->srcPort.outputQ->size);
				}
				break;
			} else {
				Queue_Enqueue(com->usingQ, container);
			}
		}
		if (i == numItems) {
			VLOG(ERR, "%s[core%02d]%02d %s %s Invalid output buffer(phyaddr=0x%llx, size=%d).\n",
				FILE_TAG, com->coreIdx, com->instIdx, com->name, __FUNCTION__,
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ? buffer->vframe_buf.phy_ptr[0] :
				buffer->vstream_buf.phy_ptr),
				((buffer->type == MC_VIDEO_FRAME_BUFFER) ? buffer->vframe_buf.size :
				buffer->vstream_buf.size));
			container = NULL;
			ret = -1;
		}
	} else {
		VLOG(ERR, "%s[core%02d]%02d %s There is no space in the queue.\n",
			FILE_TAG, com->coreIdx, com->instIdx, com->name);
		ret = -1;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
Int32 ComponentGetStatus(Component inputComp,
		Component processComp, Component outputComp,
		mc_inter_status_t *status)
{
	Int32 ret = -1;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *inputImpl = (ComponentImpl *) inputComp;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *processImpl = (ComponentImpl *) processComp;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ComponentImpl *outputImpl = (ComponentImpl *) outputComp;
	MCTaskContext *taskCtx;

	if ((inputImpl == NULL) || (processImpl == NULL) ||
		(outputImpl == NULL) || (status == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid inputImpl %p or processImpl %p or outputImpl %p status %p!\n",
			FILE_TAG, __FUNCTION__, __LINE__, inputImpl, processImpl,
			outputImpl, status);
		return -1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	taskCtx = (MCTaskContext *) inputImpl->taskCtx;
	if (taskCtx != NULL) {
		osal_mutex_lock(taskCtx->statusLock);
		status->cur_input_buf_cnt = taskCtx->status.cur_input_buf_cnt;
		status->cur_input_buf_size = taskCtx->status.cur_input_buf_size;
		status->cur_output_buf_cnt = taskCtx->status.cur_output_buf_cnt;
		status->cur_output_buf_size = taskCtx->status.cur_output_buf_size;
		status->total_input_buf_cnt = taskCtx->status.total_input_buf_cnt;
		status->total_output_buf_cnt = taskCtx->status.total_output_buf_cnt;
		osal_mutex_unlock(taskCtx->statusLock);
		ret = 0;
	}

	return ret;
}
