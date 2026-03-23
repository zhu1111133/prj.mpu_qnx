/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <pthread.h>
#include "hb_media_error.h"
#include "media_recorder_app.h"
#include "vdi_osal.h"

#define FILE_TAG "[MRAPP]"

/**
 * Purpose: Mutex for recorder app context
 * Value:
 * Range: media_recorder_app.c
 * Attention: NA
 */
static pthread_mutex_t s_recorder_mutex = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */
/**
 * Purpose: Recorder app context to store multiple contexts
 * Value:
 * Range: media_recorder_app.c
 * Attention: NA
 */
static MRAppContext s_recorder_appCtx;

hb_s32 MRAppInitLocked(void)
{
	(void)pthread_mutex_lock(&s_recorder_mutex);
	if (s_recorder_appCtx.inited == FALSE) {
		(void)osal_memset((void *)&s_recorder_appCtx, 0x00, (int32_t)sizeof(MRAppContext));
		s_recorder_appCtx.taskSize = MAX_MEDIA_RECORDER_TASK;
		s_recorder_appCtx.inited = TRUE;
	}
	VLOG(INFO, "%s Success to initialize recorder application(task size = %d).\n",
		FILE_TAG, s_recorder_appCtx.taskSize);
	(void)pthread_mutex_unlock(&s_recorder_mutex);

	return 0;
}

hb_s32 MRAppAddTaskLocked(MRTaskContext * taskCtx)
{
	int32_t idx;
	void *key;

	if (taskCtx == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid recorder task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	key = taskCtx->key;

	(void)pthread_mutex_lock(&s_recorder_mutex);
	if (s_recorder_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The recorder app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_recorder_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	if (s_recorder_appCtx.numTasks >= s_recorder_appCtx.taskSize) {
		VLOG(ERR, "%s The recorder task list is full.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_recorder_mutex);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}
	for (idx = 0; idx < MAX_MEDIA_RECORDER_TASK; idx++) {
		if((s_recorder_appCtx.taskListKey[idx] == NULL)
			&& (s_recorder_appCtx.taskList[idx] == NULL)) {
			break;
		}
	}
	if (idx == MAX_MEDIA_RECORDER_TASK) {
		VLOG(ERR, "%s Fail to allocate recorder task instance.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_recorder_mutex);
		return HB_MEDIA_ERR_NO_FREE_INSTANCE;
	}
	taskCtx->instIdx = idx;
	taskCtx->appCtx = &s_recorder_appCtx;
	s_recorder_appCtx.taskList[idx] = taskCtx;
	s_recorder_appCtx.taskListKey[idx] = key;
	s_recorder_appCtx.numTasks++;
	VLOG(INFO, "%s Success to add recorder task(task=%p, id=%d) to app(total task=%d).\n",
		FILE_TAG, taskCtx, idx, s_recorder_appCtx.numTasks);
	(void)pthread_mutex_unlock(&s_recorder_mutex);

	MRTaskIncRef(taskCtx);

	return 0;
}

hb_s32 MRAppDeleteTaskLocked(MRTaskContext * taskCtx)
{
	int32_t id;

	if (taskCtx == NULL || taskCtx->instIdx < 0) {
		VLOG(ERR, "%s <%s:%d> Invalid recorder task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}
	id = taskCtx->instIdx;

	(void)pthread_mutex_lock(&s_recorder_mutex);
	if (s_recorder_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The recorder app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_recorder_mutex);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	s_recorder_appCtx.taskList[id] = NULL;
	s_recorder_appCtx.taskListKey[id] = NULL;
	s_recorder_appCtx.numTasks--;
	(void)pthread_mutex_unlock(&s_recorder_mutex);

	MRTaskDecRef(taskCtx);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
MRTaskQueryError MRAPPGetTaskLocked(const media_recorder_context_t *context,
					MRTaskContext ** pTask)
{
	MRTaskQueryError ret = MR_TASK_EXIST;

	if ((context == NULL) || (pTask == NULL)) {
		VLOG(ERR, "%s <%s:%d> Invalid context(%p) or pTask(%p).\n",
			FILE_TAG, __FUNCTION__, __LINE__, context, pTask);
		return MR_TASK_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&s_recorder_mutex);
	if (s_recorder_appCtx.inited == FALSE) {
		VLOG(ERR, "%s The recorder app isn't initialized.\n", FILE_TAG);
		(void)pthread_mutex_unlock(&s_recorder_mutex);
		return MR_TASK_NOT_EXIST;
	}

	*pTask = NULL;
	//case 1 old context and old instIdx
	if ((context->instance_index >= 0) &&
		(context->instance_index < (int32_t)s_recorder_appCtx.taskSize) &&
		(s_recorder_appCtx.taskListKey[context->instance_index] == context)) {
		*pTask = s_recorder_appCtx.taskList[context->instance_index];
		if (*pTask == NULL) {
			ret = MR_TASK_NOT_EXIST;
		} else {
			ret = MR_TASK_EXIST;
			MRTaskIncRef(*pTask);
		}
	} else {
		uint32_t j;
		for (j = 0; j < s_recorder_appCtx.taskSize; j++) {
			if ((s_recorder_appCtx.taskListKey[j] == context) &&
				(s_recorder_appCtx.taskList[j] != NULL)) {
				//case 2 old context and wrong instIdx
				ret = MR_TASK_WRONG_INST_IDX; 
				break;
			}
		}
		//case 3 new context
		if (j == s_recorder_appCtx.taskSize) {
			ret = MR_TASK_NOT_EXIST;
		}
	}
	(void)pthread_mutex_unlock(&s_recorder_mutex);

	return ret;
}
