/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_RECORDER_APP_H
#define HB_MEDIA_RECORDER_APP_H

#include "hb_media_recorder.h"
#include "media_recorder_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

#define MAX_MEDIA_RECORDER_TASK 32

	typedef enum {
		MR_TASK_EXIST,
		MR_TASK_INVALID_PARAMS,
		MR_TASK_WRONG_INST_IDX,
		MR_TASK_NOT_EXIST
	} MRTaskQueryError;

	typedef struct MRAppContext {
		hb_u32 numTasks;
		struct MRTaskContext *taskList[MAX_MEDIA_RECORDER_TASK];
		void *taskListKey[MAX_MEDIA_RECORDER_TASK];
		hb_u32 taskSize;
		hb_bool inited;
	} MRAppContext;

	hb_s32 MRAppInitLocked(void);
	hb_s32 MRAppAddTaskLocked(MRTaskContext * taskCtx);
	hb_s32 MRAppDeleteTaskLocked(MRTaskContext * taskCtx);
	MRTaskQueryError MRAPPGetTaskLocked(const media_recorder_context_t *context,
						MRTaskContext ** pTask);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_RECORDER_APP_H */
