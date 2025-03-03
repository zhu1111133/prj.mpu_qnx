#ifndef J5_VIO_TEST_MULTI_MEDIA_PROCESS
#define J5_VIO_TEST_MULTI_MEDIA_PROCESS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "hb_vio_interface.h"
#include "common_utils.h"
//#include "ion.h"
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#ifdef __cplusplus
}
#endif /* __cplusplus */

#ifdef __cplusplus
extern "C" {
#endif

#define TAG "[Multi_Media]"

#define MAX_MEDIA_MUXER_TASK 32
#define MAX_VPU_INSTANCE 32
#define MAX_JPU_INSTANCE 64
#define MAX_FEEDING_SIZE 0x400000 /* 4MBytes */
#define MAX_CODEC_NUM 20

#define MAX_FILE_PATH 256
#define MD5_SIZE 16

extern char mGlobalCodecName[MAX_CODEC_NUM][MAX_FILE_PATH];

typedef int64_t ion_user_handle_t;

typedef enum codec_id {
	TEST_CODEC_ID_H265,
	TEST_CODEC_ID_H264,
	TEST_CODEC_ID_FLAC,
	TEST_CODEC_ID_AAC,
	TEST_CODEC_ID_ADPCM,
	TEST_CODEC_ID_ADPCM_G726,
	TEST_CODEC_ID_PCM_ALAW,
	TEST_CODEC_ID_PCM_MULAW,
	TEST_CODEC_ID_MJPEG,
	TEST_CODEC_ID_JPEG,
	TEST_CODEC_ID_TOTAL,
} codec_id;

typedef struct ion_buffer_t {
	int32_t size;
	uint64_t phys_addr;
	unsigned long virt_addr;
	int fd;
	ion_user_handle_t handle;
} ion_buffer_t;

typedef struct ExternalFrameBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
} ExternalFrameBuffer;

typedef struct ExternalStreamBuffer {
	ion_buffer_t buf;
	int32_t valid;
	int32_t src_idx;
} ExternalStreamBuffer;

typedef struct MRCameraBuffer {
	hb_vio_buffer_t buf;
	hb_bool valid;
	hb_s32 src_idx;
} MRCameraBuffer;

typedef struct MediaRecorderTestContext {
	int error;
	int terminate;
	int duration;
	uint32_t fps;
	int testCamera;
	int testCameraRotate;
	int testCodec;
	char *vioCfgFileName;
	char *camCFGFileName;
	FILE *fp;
	FILE *encoderfp;
	FILE *file_decoderfp;
	const char *video_output_prefix;
	const char *dispCfgFileName;
	const char *eMMCdecFileName;

	int use_post_buf;
	//buf_trans_controler *vpm_buf_ctl[HB_VIO_DATA_TYPE_MAX];//vpm buf ctl queue
	vpm_test_context *vpm_context;
	// video related H265
	media_recorder_context_t *recorderCtx;
	char mrOutputFileName[MAX_FILE_PATH];
	media_codec_context_t *encCtx;
	media_codec_context_t *decCtx;
	media_muxer_context_t *muxCtx;

	uint32_t pipeline;
	int channel_id;
	int pym_layer_id;
	MRCameraBuffer *camBuf;
	pthread_t video_encoder_thread;
	pthread_mutex_t cam_buf_lock;
	int encoder_thread_finished;
	pthread_t video_decoder_thread;
	int decoder_thread_finished;
	pthread_t video_display_thread;
	int display_thread_finished;
	pthread_t video_muxer_thread;
	int muxer_thread_finished;
	char mxOutputFileName[MAX_FILE_PATH];

	pthread_t video_sender_thread;
	int sender_thread_finished;

	// Input file decoding
	char decInputFileName[MAX_FILE_PATH];
	AVFormatContext *avContext;
	AVPacket avpacket;
	int32_t videoIndex;
	int32_t seqHeaderSize;
	int32_t eos;
	int32_t firstPacket;

	// Feedback related
	pthread_t feedback_vio_thread;
	int feedback_thread_finished;

	// capture related mJPEG
	media_codec_context_t *capEncCtx;
	media_codec_context_t *capDecCtx;
	uint32_t cap_pipeline;
	int cap_channel_id;
	int cap_pym_layer_id;
	MRCameraBuffer *capCamBuf;
	pthread_mutex_t cap_cam_buf_lock;
	pthread_t capture_encoder_thread;
	int cap_encoder_thread_finished;
	pthread_t capture_decoder_thread;
	int cap_decoder_thread_finished;
	pthread_t save_capture_thread;
	int save_capture_thread_finished;
	FILE *saveCapFp;
	FILE *capEncoderfp;
} MediaRecorderTestContext;

int allocate_ion_mem(int fd, ion_buffer_t *vb);
int release_ion_mem(int fd, ion_buffer_t *vb);

//MP4
int startRecorder(MediaRecorderTestContext *mr_ctx);
int stopRecorder(MediaRecorderTestContext *mr_ctx);

//JPEG
int startCaptureEncoder(MediaRecorderTestContext *mr_ctx);
int stopCaptureEncoder(MediaRecorderTestContext *mr_ctx);

int startSaveCapture(MediaRecorderTestContext *mr_ctx);
int stopSaveCapture(MediaRecorderTestContext *mr_ctx);

int startCaptureDecoder(MediaRecorderTestContext *mr_ctx);
int stopCaptureDecoder(MediaRecorderTestContext *mr_ctx);

//H246,265
int startEncoder(MediaRecorderTestContext *mr_ctx);
int stopEncoder(MediaRecorderTestContext *mr_ctx);

int startDecoder(MediaRecorderTestContext *mr_ctx);
int stopDecoder(MediaRecorderTestContext *mr_ctx);

//IDU display
int start_media_Display(MediaRecorderTestContext *mr_ctx);
int stop_media_Display(MediaRecorderTestContext *mr_ctx);

//Muxer
int startMuxer(MediaRecorderTestContext *mr_ctx);
int stopMuxer(MediaRecorderTestContext *mr_ctx);

//eth sender
int startSender(MediaRecorderTestContext *mr_ctx);
int stopSender(MediaRecorderTestContext *mr_ctx);

int startVIOFeedback(MediaRecorderTestContext *mr_ctx);
int stopVIOFeedback(MediaRecorderTestContext *mr_ctx);

int startFileDecoder(MediaRecorderTestContext *mr_ctx);
int stopFileDecoder(MediaRecorderTestContext *mr_ctx);

int startDisplay(MediaRecorderTestContext *mr_ctx);
int stopDisplay(MediaRecorderTestContext *mr_ctx);
int startEMMCDecoder(MediaRecorderTestContext *mr_ctx);
int stopEMMCDecoder(MediaRecorderTestContext *mr_ctx);

#ifdef __cplusplus
}
#endif

#endif //J5_VIO_TEST_MULTI_MEDIA_PROCESS
