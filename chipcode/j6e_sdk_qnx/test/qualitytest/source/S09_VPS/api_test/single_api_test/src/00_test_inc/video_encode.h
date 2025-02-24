#ifndef __VIDEO_ENCODE__
#define __VIDEO_ENCODE__

#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include "hb_vio_interface.h"
#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "buf_queue.h"
#include "vio_test_utilities.h"

#define TAG "[VideoRecorder]"
#define TEST_SLEEP_TIME 500

typedef struct MRCameraBuffer {
	hb_vio_buffer_t buf;
	hb_bool valid;
	hb_s32 src_idx;
} MRCameraBuffer;

typedef struct MediaRecorderTestContext {
	media_recorder_context_t *recorderCtx;
	media_codec_context_t *encCtx;
	const char *video_output_prefix;
	int error;
	int terminate;
	uint32_t fps;
	int pipeline;
	int channel_id;
	MRCameraBuffer *camBuf;
	pthread_t video_encoder_thread;
	pthread_mutex_t cam_buf_lock;
	int encoder_thread_finished;
	pthread_t video_process_thread;
	int video_process_thread_finished;
	int duration;
	int testCameraRotate;
	int testCodec;
	int layer_idx;
	int debugWriteEncoderFile;
	int use_post_buf;
	int pym_layer_id;
	work_info_t *worker;
	FILE *encoderfp;
} MediaRecorderTestContext;

extern int startEncodec(MediaRecorderTestContext *mr_ctx);

extern int startEncoder(MediaRecorderTestContext *mr_ctx);

extern int stopEncoder(MediaRecorderTestContext *mr_ctx);

extern int startVideoProcess(MediaRecorderTestContext *mr_ctx);

extern int stopVideoProcess(MediaRecorderTestContext *mr_ctx);

void print_fps_info(int pid, int pipeline_id, VIO_DATA_TYPE_E data_type, struct timeval *time_last,
		    struct timeval *time_start_fps, int *fps_cnt);

static void vpm_test_calculate_fps(int32_t startFlag, int32_t stopFlag, uint32_t pipe_id);

int time_cost_mss(struct timeval *start, struct timeval *end);

#endif