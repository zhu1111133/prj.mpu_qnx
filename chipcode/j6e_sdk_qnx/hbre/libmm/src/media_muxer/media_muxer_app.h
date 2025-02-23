/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_MUXER_APP_H
#define HB_MEDIA_MUXER_APP_H

#include "hb_media_muxer.h"
#include "media_muxer_task.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
	#define MAX_MEDIA_MUXER_TASK 32

	typedef enum {
		MX_TASK_EXIST,
		MX_TASK_INVALID_PARAMS,
		MX_TASK_WRONG_INST_IDX,
		MX_TASK_NOT_EXIST
	} MXTaskQueryError;

	typedef struct MXAppContext {
		hb_u32 numTasks;
		struct MXTaskContext *taskList[MAX_MEDIA_MUXER_TASK];
		void *taskListKey[MAX_MEDIA_MUXER_TASK];
		hb_u32 taskSize;
		hb_bool inited;
	} MXAppContext;

	hb_s32 MXAppInitLocked(void);
	hb_s32 MXAppAddTaskLocked(MXTaskContext * taskCtx);
	hb_s32 MXAppDeleteTaskLocked(MXTaskContext * taskCtx);
	MXTaskQueryError MXAPPGetTaskLocked(const media_muxer_context_t * context,
						MXTaskContext ** pTask);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_MUXER_APP_H */
