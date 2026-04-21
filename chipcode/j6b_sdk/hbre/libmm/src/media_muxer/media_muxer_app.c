/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <pthread.h>
#include "hb_media_error.h"
#include "media_muxer_app.h"
#include "vdi_osal.h"

#define FILE_TAG "[MXAPP]"

/**
 * Purpose: Mutex for muxer app context
 * Value:
 * Range: media_muxer_app.c
 * Attention: NA
 */
static pthread_mutex_t s_muxer_mutex = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */
/**
 * Purpose: Muxer app context to store multiple contexts
 * Value:
 * Range: media_muxer_app.c
 * Attention: NA
 */
static MXAppContext s_muxer_appCtx;

hb_s32 MXAppInitLocked(void)
{
	(void)pthread_mutex_lock(&s_muxer_mutex);
	if (s_muxer_appCtx.inited == FALSE) {
		(void)osal_memset((void *)&s_muxer_appCtx, 0x00,
				(int32_t)sizeof(MXAppContext));
		s_muxer_appCtx.taskSize = MAX_MEDIA_MUXER_TASK;
		s_muxer_appCtx.inited = TRUE;
	}
	VLOG(INFO, "%s Success to initialize muxer application(task size = %d).\n",
		FILE_TAG, s_muxer_appCtx.taskSize);
	(void)pthread_mutex_unlock(&s_muxer_mutex);

	return 0;
}

hb_s32 MXAppAddTaskLocked(MXTaskContext * taskCtx)
{
	int32_t idx;
	void *key;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid muxer task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	key = taskCtx->key;

	(void)pthread_mutex_lock(&s_muxer_mutex);
	if (s_muxer_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The muxer app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_muxer_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	if (s_muxer_appCtx.numTasks >= s_muxer_appCtx.taskSize) {
		VLOG(ERR, "%s The muxer task list is full.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_muxer_mutex);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}
	for (idx = 0; idx < MAX_MEDIA_MUXER_TASK; idx++) {
		if ((s_muxer_appCtx.taskListKey[idx] == NULL) &&
			(s_muxer_appCtx.taskList[idx] == NULL)) {
			break;
		}
	}
	if (idx == MAX_MEDIA_MUXER_TASK) {
		VLOG(ERR, "%s Fail to allocate muxer task instance.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_muxer_mutex);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}
	taskCtx->instIdx = idx;
	taskCtx->appCtx = &s_muxer_appCtx;
	s_muxer_appCtx.taskList[idx] = taskCtx;
	s_muxer_appCtx.taskListKey[idx] = key;
	s_muxer_appCtx.numTasks++;
	VLOG(INFO, "%s Success to add muxer task(task=%p, id=%d) to app(total task=%d).\n",
		FILE_TAG, taskCtx, idx, s_muxer_appCtx.numTasks);
	(void)pthread_mutex_unlock(&s_muxer_mutex);

	MXTaskIncRef(taskCtx);

	return 0;
}

hb_s32 MXAppDeleteTaskLocked(MXTaskContext * taskCtx)
{
	int32_t id;

	if (taskCtx == NULL || taskCtx->instIdx < 0) {
		VLOG(ERR, "%s <%s:%d> Invalid muxer task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	id = taskCtx->instIdx;

	(void)pthread_mutex_lock(&s_muxer_mutex);
	if (s_muxer_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The muxer app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_muxer_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	s_muxer_appCtx.taskList[id] = NULL;
	s_muxer_appCtx.taskListKey[id] = NULL;
	s_muxer_appCtx.numTasks--;
	(void)pthread_mutex_unlock(&s_muxer_mutex);

	MXTaskDecRef(taskCtx);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
MXTaskQueryError MXAPPGetTaskLocked(const media_muxer_context_t * context,
					MXTaskContext ** pTask)
{
	MXTaskQueryError ret = MX_TASK_EXIST;

	if ((context == NULL) || (pTask == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid context(%p) or pTask(%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, context, pTask);
		return MX_TASK_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&s_muxer_mutex);
	if (s_muxer_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The muxer app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_muxer_mutex);
		return MX_TASK_NOT_EXIST;
	}

	*pTask = NULL;
	//case 1 old context and old instIdx
	if ((context->instance_index >= 0) &&
		((uint32_t)context->instance_index < s_muxer_appCtx.taskSize) &&
		(s_muxer_appCtx.taskListKey[context->instance_index] == context)) {
		*pTask = s_muxer_appCtx.taskList[context->instance_index];
		if ((*pTask) == NULL) {
			ret = MX_TASK_NOT_EXIST;
		} else {
			ret = MX_TASK_EXIST;
			MXTaskIncRef(*pTask);
		}
	} else {
		uint32_t j;
		for (j = 0; j < s_muxer_appCtx.taskSize; j++) {
			if ((s_muxer_appCtx.taskListKey[j] == context) &&
				(s_muxer_appCtx.taskList[j] != NULL)) {
				//case 2 old context and wrong instIdx
				ret = MX_TASK_WRONG_INST_IDX;
				break;
			}
		}
		//case 3 new context
		if (j == s_muxer_appCtx.taskSize) {
			ret = MX_TASK_NOT_EXIST;
		}
	}
	(void)pthread_mutex_unlock(&s_muxer_mutex);

	return ret;
}
