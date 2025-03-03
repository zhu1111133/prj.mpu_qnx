//
// Created by shengnan.jiang on 11/02/20.
//

//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "hb_media_muxer.h"
#include "common.h"

#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[MediaMuxerTest]"

using namespace ::testing;

namespace mediaMuxer {
namespace test {

static char SutitleText[] = "Subtite must be in ass format and only the text is valid.";
static char SutitleText2[] = "Subtite time is related with time base.";

typedef struct MediaMuxerTestContext {
    media_muxer_context_t *muxerCtx;
    media_codec_context_t *codecCtx;
    mx_stream_params_t *videoStream;
    mx_stream_params_t *audioStream;
    mx_stream_params_t *subtitleStream;
    char *inputFileName;
    char *outputFileName;
    int stabilityTest;
    int32_t duration; // s
    int32_t logOn;
} MediaMuxerTestContext;

class MediaMuxerTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MediaMuxerTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MediaMuxerTest test case"<<std::endl;
}

virtual void SetUp() {
    mOutputPrefix = G_OUTPUT_PREFIX;
    mVideoOutputSpecPrefix = G_OUTPUT_PREFIX;
    mVideoInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
    mAudioOutputSpecPrefix = G_AUDIO_OUTPUT_SPEC_PREFIX;
    mAudioInputSpecPrefix = G_AUDIO_INPUT_PREFIX;
    mGlobalWidth = mGlobalUserWidth;
    mGlobalHeight = mGlobalUserHeight;
    mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
    mTestCodec = mGlobalCodecId;
    mTestLog = mGlobalLog;
    mTestTime = mGlobalTestTime;
}

virtual void TearDown()
{
}

public:
    uint32_t mCoreIdx;
    const char *mOutputPrefix;
    const char *mVideoOutputSpecPrefix;
    const char *mVideoInputSpecPrefix;
    const char *mAudioOutputSpecPrefix;
    const char *mAudioInputSpecPrefix;
    int32_t mGlobalWidth;
    int32_t mGlobalHeight;
    mc_pixel_format_t mGlobalPixFmt;
    int32_t mTestCodec;
    int32_t mTestLog;
    int32_t mTestTime;
    int32_t mTestThreadNum;
};

TEST_F(MediaMuxerTest, test_hb_mm_mx_get_default_context) {
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));

	//Test get_default_context before initialize
	printf("Test get_default_context before initialize ......\n");
    EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
	printf("default muxerCtx.output_file_name=%s, output_format=%d, instance_index=%d\n",
	muxerCtx.output_file_name, muxerCtx.output_format, muxerCtx.instance_index);

	//Test get_default_context again
	printf("Test get_default_context again ......\n");
    EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
	printf("default muxerCtx.output_file_name=%s, output_format=%d, instance_index=%d\n",
	muxerCtx.output_file_name, muxerCtx.output_format, muxerCtx.instance_index);

    // Test NULL parameters
	printf("Test get_default_context with NULL parameters ......\n");
    EXPECT_EQ(hb_mm_mx_get_default_context(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test after init
	printf("Test get_default_context after initialize ......\n");
	media_muxer_context_t muxerCtx_test;
    memset(&muxerCtx_test, 0x00, sizeof(media_muxer_context_t));
	muxerCtx_test.output_file_name = (char*)"h265.mp4";
	muxerCtx_test.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx_test), 0);
	EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
	printf("after init default muxerCtx.output_file_name=%s, output_format=%d, instance_index=%d\n",
	muxerCtx.output_file_name, muxerCtx.output_format, muxerCtx.instance_index);

	// Test after stop
	printf("Test get_default_context after stop ......\n");
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx_test), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
	printf("after stop default muxerCtx.output_file_name=%s, output_format=%d, instance_index=%d\n",
	muxerCtx.output_file_name, muxerCtx.output_format, muxerCtx.instance_index);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_initialize) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    // Test NULL parameters
	printf("Test init with null params ......\n");
    EXPECT_EQ(hb_mm_mx_initialize(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    // Test invalid parameters
	printf("Test init with invalid params ......\n");
    muxerCtx.output_file_name = NULL;
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    muxerCtx.output_file_name = outputFileName;
    muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;

    // Test normal case
	printf("Test init normal case ......\n");
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), 0);
    EXPECT_NE(muxerCtx.instance_index, HB_MEDIA_ERR_INVALID_PARAMS);
	printf("muxerCtx.instance_index=%d\n", muxerCtx.instance_index);

    // Test reinitialize
	printf("Test init again ......\n");
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test modified instance_index
	printf("Test modified instance_index ......\n");
    int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);

    muxerCtx.instance_index = tmp;
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);

	// Test after stop
	printf("Test init after stop ......\n");
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), 0);
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);

}
static void do_muxer_init_stop(void *arg) {
	MediaMuxerTestContext *ctx = (MediaMuxerTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_muxer_context_t muxerCtx;
	memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
	EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
	//ASSERT_NE(muxerCtx, nullptr);
	muxerCtx.output_file_name = ctx->outputFileName;
	ASSERT_NE(muxerCtx.output_file_name, nullptr);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), 0);
	EXPECT_NE(muxerCtx.instance_index, HB_MEDIA_ERR_INVALID_PARAMS);
	printf("muxerCtx.instance_index=%d\n", muxerCtx.instance_index);

	sleep(10);
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);

}
TEST_F(MediaMuxerTest, test_hb_mm_mx_initialize_thread) {
	int i , ret = 0;
	int thream_num = 32;
    char outputFileName[thream_num][MAX_FILE_PATH * 2];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
	pthread_t thread_id[thream_num];
	void* retVal[thream_num];
	MediaMuxerTestContext ctx[thream_num];

	//Test multi thread
	printf("Test init in multi thread ......\n");
	for (i = 0; i < thream_num; i++) {
		memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
		snprintf(outputFileName[i], MAX_FILE_PATH * 2, "%s%d%s%s",
			mVideoOutputSpecPrefix, i, "_", outputSuffix);
		ctx[i].outputFileName = outputFileName[i];
		//ctx[i].muxerCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
		ret = pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_muxer_init_stop, &ctx[i]);
        ASSERT_EQ(ret, 0);
		printf("Start init multi thread[%d](%ld)!\n", i, thread_id[i]);
	}
    sleep(1);
	printf("start init multi thread[32] .....\n");
	media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
	muxerCtx.output_file_name = (char*)"32_h265.mp4";
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)HB_MEDIA_ERR_NO_FREE_INSTANCE);

	for (i = 0; i < thream_num; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("Thread[%d] (%ld) return = %ld\n", i, thread_id[i],
			(intptr_t)retVal[i]);
	}
}
TEST_F(MediaMuxerTest, test_hb_mm_mx_initialize_instance) {
	int i;
	int thream_num = 32;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
	media_muxer_context_t muxerCtx[33];

	//Test multi instance
	printf("Test init in multi instance ......\n");
	for (i = 0; i < thream_num; i++) {
		memset(&muxerCtx[i], 0x00, sizeof(media_muxer_context_t));
		muxerCtx[i].output_file_name = outputFileName;
		muxerCtx[i].output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
		printf("Start init multi instance[%d]!\n", i);
		EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx[i]), 0);
	}

	printf("start init multi instance[33] .....\n");
	memset(&muxerCtx[32], 0x00, sizeof(media_muxer_context_t));
	muxerCtx[32].output_file_name = outputFileName;
	muxerCtx[32].output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx[32]), (int32_t)HB_MEDIA_ERR_NO_FREE_INSTANCE);

	for (i = 0; i < thream_num; i++) {
		printf("stop multi instance[%d]!\n", i);
		EXPECT_EQ(hb_mm_mx_stop(&muxerCtx[i]), 0);
	}
}
TEST_F(MediaMuxerTest, test_hb_mm_mx_initialize_loop) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

	int i;
	int loop_times = 1000;
	media_muxer_context_t muxerCtx;

	for (i = 0; i < loop_times; i++) {
		memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
		EXPECT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
		muxerCtx.output_file_name = outputFileName;
		muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
		EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), 0);
		usleep(100);
		EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	}
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_add_stream) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_params_t audioStream;
    memset(&audioStream, 0x00, sizeof(mx_stream_params_t));
    audioStream.codec_id = MEDIA_CODEC_ID_AAC;
    audioStream.audio_params.bit_rate = 5000;
    audioStream.audio_params.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audioStream.audio_params.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audioStream.audio_params.channel_layout =MC_AV_CHANNEL_LAYOUT_MONO;
    audioStream.audio_params.channels = 1;
    audioStream.numerator = 1;
    audioStream.denominator = audioStream.audio_params.sample_rate;

    // Test before initialization
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);

	// Test NULL parameters
	EXPECT_EQ(hb_mm_mx_add_stream(NULL, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//Test invalid parameters
	int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    muxerCtx.instance_index = tmp;
	/*muxerCtx.output_file_name = "";
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_file_name = outputFileName;
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;*/
	audioStream.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.codec_id = MEDIA_CODEC_ID_AAC;
	videoStream.codec_id = MEDIA_CODEC_ID_JPEG;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.codec_id = MEDIA_CODEC_ID_H265;
	videoStream.numerator = -1; //>0
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.numerator = 0;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.numerator = 1;
	videoStream.denominator = -1;//>0
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.denominator = 0;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.denominator = videoStream.video_params.frame_rate;
	videoStream.video_params.bit_rate = -1;//[0,700000]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.bit_rate = 700001;//[0,700000]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.bit_rate = 700000;
	videoStream.video_params.frame_rate = 0;//[1,240]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.frame_rate = 241;//[1,240]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.frame_rate = 240;
	videoStream.video_params.width = 255;//	[256,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.width = 257;//	[256,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.width = 8193;//[256,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = 127;//[128,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.height = 129;//[128,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.height = 8193;//[128,8192] and align with 8
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.height = mGlobalHeight;
	videoStream.video_params.pix_fmt = MC_PIXEL_FORMAT_VYUY422;//[MC_PIXEL_FORMAT_YUV420P, MC_PIXEL_FORMAT_NV21]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.pix_fmt = mGlobalPixFmt;
	videoStream.video_params.intra_period = -1;//[0,2047]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.intra_period = 2048;//[0,2047]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.video_params.intra_period = 2047;
	/*audioStream.audio_params.bit_rate = -1;//[0,320000]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.bit_rate = 320001;//[0,320000]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.bit_rate = 5000;
	audioStream.audio_params.sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audioStream.audio_params.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audioStream.audio_params.channel_layout =MC_AV_CHANNEL_LAYOUT_TOTAL;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    audioStream.audio_params.channel_layout =MC_AV_CHANNEL_LAYOUT_MONO;
    audioStream.audio_params.channels = -1;//[0,2]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.channels = 3;//[0,2]
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.audio_params.channels = 1;
	videoStream.codec_id = MEDIA_CODEC_ID_AAC;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	videoStream.codec_id = MEDIA_CODEC_ID_H265;
	audioStream.codec_id = MEDIA_CODEC_ID_H265;
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audioStream.codec_id = MEDIA_CODEC_ID_AAC;*/

	//Test normal
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after start
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after stop
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_start) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    // Test before initialization
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);

	//Test NULL parameters
	EXPECT_EQ(hb_mm_mx_start(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//Test invalid parameters
	int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    muxerCtx.instance_index = tmp;
	muxerCtx.output_file_name = (char *)"";
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_file_name = outputFileName;
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;

    // Test before add_stream
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);

	//Test normal
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

	//Test re-start
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//Test after stop
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

}

TEST_F(MediaMuxerTest, test_hb_mm_mx_stop) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "normal.h265";
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);

    // Test before initialization
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
	//Test NULL parameters
	EXPECT_EQ(hb_mm_mx_stop(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//Test invalid parameters
	int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    muxerCtx.instance_index = tmp;
	/*muxerCtx.output_file_name = "";
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_file_name = outputFileName;
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;*/

    // Test after initialization
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	// Test after add_stream
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	// Test after start
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);

	// Test after write_stream
	EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);
    AVPacket pkt = {0};
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        static int count = 0;
        mxStream.is_audio = 0;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
        mxStream.is_key_frame = 0;//pkt.flags | AV_PKT_FLAG_KEY;
        EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	// Test re-stop
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    avformat_close_input(&ifmtCtx);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_write_stream) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "normal.h265";
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);
    AVPacket pkt = {0};
	av_read_frame(ifmtCtx, &pkt);
	mxStream.is_audio = 0;
	mxStream.vir_ptr = (unsigned char*)pkt.data;
	mxStream.phy_ptr = 0;
    mxStream.size = pkt.size;
    mxStream.pts = 0;
    mxStream.is_key_frame = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    EXPECT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after add_stream
    EXPECT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    EXPECT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

	//Test NULL parameters
	EXPECT_EQ(hb_mm_mx_write_stream(NULL, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//Test invalid parameters
	int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    muxerCtx.instance_index = tmp;
	/*muxerCtx.output_file_name = "";
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_file_name = outputFileName;
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;*/

	// Test abnormal stream info
	av_read_frame(ifmtCtx, &pkt);
	mxStream.is_audio = 0;
	mxStream.vir_ptr = (unsigned char*)pkt.data;
	mxStream.phy_ptr = 0;
    mxStream.size = pkt.size;
    mxStream.pts = 0;
    mxStream.is_key_frame = 0;

	mxStream.is_audio = -1;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.is_audio = 2;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.is_audio = 1;//write not match add type
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.is_audio = 0;
	mxStream.vir_ptr = NULL;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.vir_ptr = (unsigned char*)pkt.data;
	mxStream.size = 0;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.size = pkt.size;
	mxStream.is_key_frame = -1;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.is_key_frame = 2;
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mxStream.is_key_frame = 0;

	// Test after start
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        static int count = 0;
        mxStream.is_audio = 0;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
        mxStream.is_key_frame = 0;//pkt.flags | AV_PKT_FLAG_KEY;
        EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
	// Test after stop
    EXPECT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    avformat_close_input(&ifmtCtx);
}
TEST_F(MediaMuxerTest, test_hb_mm_mx_write_video_stream_h265) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "normal.h265";
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);
    printf("inputFileName is %s.\n", inputFileName);
    printf("outputFileName is %s.\n", outputFileName);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);

	// Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

    AVPacket pkt = {0};
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        static int count = 0;
        mxStream.is_audio = 0;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
        mxStream.is_key_frame = 0;//pkt.flags | AV_PKT_FLAG_KEY;
        ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    avformat_close_input(&ifmtCtx);
}
TEST_F(MediaMuxerTest, test_hb_mm_mx_write_video_stream_h264) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "normal.h264";
    char outputSuffix[MAX_FILE_PATH] = "h264.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);
    printf("inputFileName is %s\n", inputFileName);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H264;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);

	// Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

    AVPacket pkt = {0};
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        static int count = 0;
        mxStream.is_audio = 0;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
        mxStream.is_key_frame = 0;//pkt.flags | AV_PKT_FLAG_KEY;
        ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    avformat_close_input(&ifmtCtx);
}
TEST_F(MediaMuxerTest, test_hb_mm_mx_write_audio_stream_aac) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "input.aac";
    char outputSuffix[MAX_FILE_PATH] = "aac.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mAudioInputSpecPrefix, inputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t audioStream;
    memset(&audioStream, 0x00, sizeof(mx_stream_params_t));

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);
    ASSERT_EQ(ifmtCtx->nb_streams, (unsigned int)1);
	AVPacket pkt = {0};
    audioStream.codec_id = MEDIA_CODEC_ID_AAC;
    audioStream.audio_params.bit_rate = ifmtCtx->streams[0]->codecpar->bit_rate;
    audioStream.audio_params.sample_fmt =
        (mc_audio_sample_format_t)ifmtCtx->streams[0]->codecpar->format;
    audioStream.audio_params.sample_rate =
        (mc_audio_sample_rate_t)ifmtCtx->streams[0]->codecpar->sample_rate;
    audioStream.audio_params.channel_layout =
        (mc_audio_channel_layout_t)ifmtCtx->streams[0]->codecpar->channel_layout;
    audioStream.audio_params.channels = ifmtCtx->streams[0]->codecpar->channels;
    audioStream.numerator = ifmtCtx->streams[0]->time_base.num;
    audioStream.denominator = ifmtCtx->streams[0]->time_base.den;

    // Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

	//
	av_read_frame(ifmtCtx, &pkt);
	mxStream.is_audio = 0;//write not match add type
    mxStream.vir_ptr = (unsigned char*)pkt.data;
    mxStream.phy_ptr = 0;
    mxStream.size = pkt.size;
    mxStream.pts = pkt.pts;
    mxStream.is_key_frame = 0;
    ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);


    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        //static int count = 0;
        mxStream.is_audio = 1;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = pkt.pts;
        mxStream.is_key_frame = 0;
        ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    avformat_close_input(&ifmtCtx);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_write_audio_stream_flac) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.flac";
    char outputSuffix[MAX_FILE_PATH] = "flac.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mAudioInputSpecPrefix, inputSuffix);
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t audioStream;
    memset(&audioStream, 0x00, sizeof(mx_stream_params_t));
    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);
    ASSERT_EQ(ifmtCtx->nb_streams, (unsigned int)1);
    audioStream.numerator = ifmtCtx->streams[0]->time_base.num;
    audioStream.denominator = ifmtCtx->streams[0]->time_base.den;
    audioStream.codec_id = MEDIA_CODEC_ID_FLAC;
    audioStream.audio_params.bit_rate = 10000;
    audioStream.audio_params.sample_fmt =
        (mc_audio_sample_format_t)ifmtCtx->streams[0]->codecpar->format;
    audioStream.audio_params.sample_rate =
        (mc_audio_sample_rate_t)ifmtCtx->streams[0]->codecpar->sample_rate;
    audioStream.audio_params.channel_layout =
        (mc_audio_channel_layout_t)ifmtCtx->streams[0]->codecpar->channel_layout;
    audioStream.audio_params.channels = ifmtCtx->streams[0]->codecpar->channels;

    // Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

    AVPacket pkt = {0};
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        //static int count = 0;
        mxStream.is_audio = 1;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = pkt.pts;
        mxStream.is_key_frame = 0;
        ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    avformat_close_input(&ifmtCtx);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_write_video_audio_stream) {
    char inputAudioFileName[256];
    char inputVideoFileName[256];
    char outputFileName[256];
    char inputVideoSuffix[MAX_FILE_PATH] = "normal.h265";
    char inputAudioSuffix[MAX_FILE_PATH] = "input.aac";
    char outputSuffix[MAX_FILE_PATH] = "av_h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputAudioFileName, MAX_FILE_PATH, "%s%s",
        mAudioInputSpecPrefix, inputAudioSuffix);
    snprintf(inputVideoFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputVideoSuffix);
    int doAudioExit = 0, doVideoExit = 0;
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_params_t audioStream;
    memset(&audioStream, 0x00, sizeof(mx_stream_params_t));
    audioStream.codec_id = MEDIA_CODEC_ID_AAC;
    audioStream.audio_params.bit_rate = 135000;
    audioStream.audio_params.sample_fmt = MC_AV_SAMPLE_FMT_FLTP;
    audioStream.audio_params.sample_rate = MC_AV_SAMPLE_RATE_48000;
    audioStream.audio_params.channel_layout =MC_AV_CHANNEL_LAYOUT_MONO;
    audioStream.audio_params.channels = 1;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *iVFmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&iVFmtCtx, inputVideoFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(iVFmtCtx, 0), (int32_t)0);

    AVFormatContext *iAFmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&iAFmtCtx, inputAudioFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(iAFmtCtx, 0), (int32_t)0);
    ASSERT_EQ(iAFmtCtx->nb_streams, (unsigned int)1);
    audioStream.numerator = iAFmtCtx->streams[0]->time_base.num;
    audioStream.denominator = iAFmtCtx->streams[0]->time_base.den;

    // Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &audioStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);

    AVPacket pkt = {0};
    int64_t v_next_pts = 0, a_next_pts = 0;
    while (!doAudioExit || !doVideoExit) {
        if ((!doVideoExit) &&(doAudioExit ||
            av_compare_ts(v_next_pts, iVFmtCtx->streams[0]->time_base,
            a_next_pts, iAFmtCtx->streams[0]->time_base))) {
            if (av_read_frame(iVFmtCtx, &pkt) >= 0) {
                static int count = 0;
                mxStream.is_audio = 0;
                mxStream.vir_ptr = (unsigned char*)pkt.data;
                mxStream.phy_ptr = 0;
                mxStream.size = pkt.size;
                mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
                mxStream.is_key_frame = 0;
                ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
                v_next_pts += videoStream.denominator/videoStream.numerator/videoStream.video_params.frame_rate;
                av_packet_unref(&pkt);
            } else {
                doVideoExit = TRUE;
            }
        } else {
            if (av_read_frame(iAFmtCtx, &pkt) >= 0) {
                mxStream.is_audio = 1;
                mxStream.vir_ptr = (unsigned char*)pkt.data;
                mxStream.phy_ptr = 0;
                mxStream.size = pkt.size;
                mxStream.pts = pkt.pts;
                mxStream.is_key_frame = 0;
                ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
                a_next_pts += audioStream.denominator/audioStream.numerator/audioStream.audio_params.sample_rate;
                av_packet_unref(&pkt);
            } else {
                doAudioExit = TRUE;
            }
        }
    }
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    avformat_close_input(&iVFmtCtx);
    avformat_close_input(&iAFmtCtx);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_get_state) {
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "normal.h265";
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);
    media_muxer_state_t state = MEDIA_MUXER_STATE_NONE;
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
	// before get_default_context
	ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_UNINITIALIZED);

    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;

    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = MEDIA_CODEC_ID_H265;
    videoStream.video_params.bit_rate = 5000;
    videoStream.video_params.frame_rate = 25;
    videoStream.video_params.pix_fmt = mGlobalPixFmt;
    videoStream.video_params.width = mGlobalWidth;
    videoStream.video_params.height = mGlobalHeight;
    videoStream.video_params.intra_period = 30;
    videoStream.numerator = 1;
    videoStream.denominator = videoStream.video_params.frame_rate;

    mx_stream_t mxStream;
    memset(&mxStream, 0x00, sizeof(mx_stream_t));

    AVFormatContext *ifmtCtx = NULL;
    ASSERT_GE(avformat_open_input(&ifmtCtx, inputFileName, 0, 0), (int32_t)0);
    ASSERT_GE(avformat_find_stream_info(ifmtCtx, 0), (int32_t)0);

    // Test before initialization
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_UNINITIALIZED);

    // Test after initialization
    ASSERT_EQ(hb_mm_mx_initialize(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_INITIALIZED);

	// Test after add_stream
    ASSERT_EQ(hb_mm_mx_add_stream(&muxerCtx, &videoStream), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_INITIALIZED);

	// Test after start
    ASSERT_EQ(hb_mm_mx_start(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_STARTED);

	// Test after write_stream
    AVPacket pkt = {0};
    while (av_read_frame(ifmtCtx, &pkt) >= 0) {
        static int count = 0;
        mxStream.is_audio = 0;
        mxStream.vir_ptr = (unsigned char*)pkt.data;
        mxStream.phy_ptr = 0;
        mxStream.size = pkt.size;
        mxStream.pts = count++;//outputBuffer.vstream_buf.pts;
        mxStream.is_key_frame = 0;//pkt.flags | AV_PKT_FLAG_KEY;
        ASSERT_EQ(hb_mm_mx_write_stream(&muxerCtx, &mxStream), (int32_t)0);
        av_packet_unref(&pkt);
    }
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_STARTED);
    //Test NULL parameters
	EXPECT_EQ(hb_mm_mx_get_state(NULL, &state), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mx_get_state(&muxerCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	//Test invalid parameters
	int32_t tmp = muxerCtx.instance_index;
    muxerCtx.instance_index = 20;
	EXPECT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    muxerCtx.instance_index = tmp;
	// Test after stop
    ASSERT_EQ(hb_mm_mx_stop(&muxerCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_MUXER_STATE_UNINITIALIZED);

    avformat_close_input(&ifmtCtx);

	/*muxerCtx.output_file_name = "";
	EXPECT_EQ(hb_mm_mx_get_state(&muxerCtx, &state)), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_file_name = outputFileName;
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mx_get_state(&muxerCtx, &state), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	muxerCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;*/
}

static void do_sync_encoding_and_muxing(void *arg) {
    hb_s32 ret = 0;
    FILE *inFp;
    Uint64 lastTime = 0;
    Uint64 curTime = 0;
    int noMoreInput = 0;
    int lastStream = 0;
    int step = 0;
    MediaMuxerTestContext *ctx = (MediaMuxerTestContext *)arg;
    ASSERT_NE(ctx, nullptr);
    media_codec_context_t *codCtx = ctx->codecCtx;
    media_muxer_context_t *muxCtx = ctx->muxerCtx;
    mx_stream_params_t *videoStream = ctx->videoStream;
    mx_stream_params_t *audioStream = ctx->audioStream;
    mx_stream_params_t *subtitleStream = ctx->subtitleStream;
    char *inputFileName = ctx->inputFileName;
    char *outputFileName = ctx->outputFileName;
    ASSERT_NE(codCtx, nullptr);
    ASSERT_NE(muxCtx, nullptr);
    ASSERT_NE(inputFileName, nullptr);
    ASSERT_NE(outputFileName, nullptr);
    inFp = fopen(inputFileName, "rb");
    ASSERT_NE(inFp, nullptr);

    if (!videoStream && !audioStream) {
        printf("There is no stream to muxing.\n");
        return;
    }
    //get current time
    lastTime = osal_gettime();

    if (ctx->logOn)
        printf("%s Step %d initialize codec(pid=%d, tid=%ld) (outFile=%s)\n",
            TAG, step++, getpid(), gettid(), outputFileName);
    ret = hb_mm_mc_initialize(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    if (ctx->logOn)
        printf("%s Step %d configure codec(pid=%d, tid=%ld)\n",
            TAG, step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    if (ctx->logOn)
        printf("%s Step %d initialize muxer (pid=%d, tid=%ld)\n",
            TAG, step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    if (videoStream) {
        if (ctx->logOn)
            printf("%s Step %d add muxer video stream(pid=%d, tid=%ld)\n",
                TAG, step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, videoStream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    if (audioStream) {
        if (ctx->logOn)
            printf("%s Step %d add muxer audio stream(pid=%d, tid=%ld)\n",
                TAG, step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, audioStream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    if (subtitleStream) {
        if (ctx->logOn)
            printf("%s Step %d add muxer subtitle stream(pid=%d, tid=%ld)\n",
                TAG, step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitleStream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    if (ctx->logOn)
        printf("%s Step %d start muxer(pid=%d, tid=%ld)\n",
            TAG, step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    if (ctx->logOn)
        printf("%s Step %d start codec(pid=%d, tid=%ld)\n",
            TAG, step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtx, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    do {
        if (!noMoreInput) {
            if (ctx->logOn)
                printf("%s Step %d dequeue input (pid=%d, tid=%ld)\n",
                    TAG, step++, getpid(), gettid());
            // process input buffers
            media_codec_buffer_t inputBuffer;
            memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
            ret = hb_mm_mc_dequeue_input_buffer(codCtx, &inputBuffer, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            ASSERT_NE(ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);
            if (ctx->logOn)
                printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
                    TAG, inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.phy_ptr[0],
                    inputBuffer.vframe_buf.size);

            if (!ret) {
                if (ctx->stabilityTest) {
                    curTime = osal_gettime();
                    if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
                        ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
                            inputBuffer.vframe_buf.size, inFp);
                        if (ret <= 0) {
                            if(fseek(inFp, 0, SEEK_SET)) {
                                printf("%s Failed to rewind input file (pid=%d, tid=%ld)\n",
                                    TAG, getpid(), gettid());
                            } else {
                                ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
                                    inputBuffer.vframe_buf.size, inFp);
                                if (ret <= 0) {
                                    printf("%s Failed to read input file (pid=%d, tid=%ld)\n",
                                        TAG, getpid(), gettid());
                                }
                            }
                        }
                    } else {
                        printf("%s Time up(%d) (pid=%d, tid=%ld)\n",
                            TAG, ctx->duration, getpid(), gettid());
                        ret = 0;
                    }
                }else {
                    if (ctx->logOn)
                        printf("%s Step %d feed input (pid=%d, tid=%ld)\n",
                            TAG, step++, getpid(), gettid());
                    ret = fread(inputBuffer.vframe_buf.vir_ptr[0], 1,
                              inputBuffer.vframe_buf.size, inFp);
                }
                if (!ret) {
                    printf("%s There is no more input data!\n", TAG);
                    inputBuffer.vframe_buf.frame_end = TRUE;
                    noMoreInput = 1;
                }
                //EXPECT_EQ(ret, (int32_t)TRUE);
                if (ctx->logOn)
                    printf("%s Step %d queue input (pid=%d, tid=%ld)\n",
                        TAG, step++, getpid(), gettid());
                ret = hb_mm_mc_queue_input_buffer(codCtx, &inputBuffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
            } else {
                printf("%s dequeue input buffer fail.\n", TAG);
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                    break;
            }
        }

        if (!lastStream) {
            if (ctx->logOn)
                printf("%s Step %d dequeue output (pid=%d, tid=%ld)\n",
                    TAG, step++, getpid(), gettid());
            // process output buffers
            media_codec_buffer_t outputBuffer;
            media_codec_output_buffer_info_t info;
            memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
            memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
            ret = hb_mm_mc_dequeue_output_buffer(codCtx, &outputBuffer, &info, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            if (ctx->logOn)
                printf("%s output bufferviraddr %p phy addr %lx, size = %d\n",
                    TAG, outputBuffer.vstream_buf.vir_ptr, outputBuffer.vstream_buf.phy_ptr,
                    outputBuffer.vstream_buf.size);
            if (!ret) {
                if (ctx->logOn)
                    printf("%s Step %d mux output buffer (pid=%d, tid=%ld)\n",
                        TAG, step++, getpid(), gettid());
                mx_stream_t mxStream;
                memset(&mxStream, 0x00, sizeof(mx_stream_t));
                mxStream.is_audio = 0;
                mxStream.vir_ptr = outputBuffer.vstream_buf.vir_ptr;
                mxStream.phy_ptr = outputBuffer.vstream_buf.phy_ptr;
                mxStream.size = outputBuffer.vstream_buf.size;
                mxStream.pts = outputBuffer.vstream_buf.pts;
                mxStream.is_key_frame = (info.video_stream_info.nalu_type == MC_H264_NALU_TYPE_I) ? 1 : 0;
                hb_mm_mx_write_stream(muxCtx, &mxStream);
                if (subtitleStream && outputBuffer.vstream_buf.size!=0) {
                    static int test = 0;
                    mx_stream_t mxSubStream;
                    memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                    mxSubStream.is_audio = 2;
                    mxSubStream.vir_ptr = (hb_u8 *)(test%2 ? SutitleText : SutitleText2);
                    mxSubStream.phy_ptr = 0;
                    mxSubStream.size = test%2 ? sizeof(SutitleText) :
                    sizeof(SutitleText2);
                    test++;
                    mxSubStream.pts = outputBuffer.vstream_buf.pts;
                    mxSubStream.is_key_frame = 0;
                    hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                }
                if (ctx->logOn)
                    printf("%s Step %d queue output (pid=%d, tid=%ld)\n",
                        TAG, step++, getpid(), gettid());
                ret = hb_mm_mc_queue_output_buffer(codCtx, &outputBuffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
                if (outputBuffer.vstream_buf.stream_end) {
                    printf("%s There is no more output data!\n", TAG);
                    lastStream = 1;
                    break;
                }
                if (ret)
                    break;
            } else {
                printf("%s dequeue output buffer fail.\n", TAG);
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                    break;
                }
            }
        }
    }while(TRUE);

    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_stop(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    if (inFp)
        fclose(inFp);
}

TEST_F(MediaMuxerTest, test_muxing_case_h265) {
    hb_s32 ret = 0;
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "yuv420p.yuv";
    char outputSuffix[MAX_FILE_PATH] = "hd_h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);

    // Setup codec context
    mc_video_codec_enc_params_t *params;
    media_codec_context_t codecCtx;
    memset(&codecCtx, 0x00, sizeof(media_codec_context_t));
    codecCtx.codec_id = MEDIA_CODEC_ID_H265;
    codecCtx.encoder = TRUE;
    params = &codecCtx.video_enc_params;
    params->width = mGlobalWidth;
    params->height = mGlobalHeight;
    params->pix_fmt = mGlobalPixFmt;
    params->frame_buf_count = 5;
    params->external_frame_buf = FALSE;
    params->bitstream_buf_count = 5;
    params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
    ret = hb_mm_mc_get_rate_control_config(&codecCtx, &params->rc_params);
    ASSERT_EQ(ret, (int32_t)0);
    params->rc_params.h265_cbr_params.bit_rate = 5000;
    params->rc_params.h265_cbr_params.frame_rate = 30;
    params->rc_params.h265_cbr_params.intra_period = 30;
    params->gop_params.decoding_refresh_type = 2;
    params->gop_params.gop_preset_idx = 2;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;

    // Setup muxing context
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;
    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = codecCtx.codec_id;
    videoStream.video_params.bit_rate = params->rc_params.h265_cbr_params.bit_rate;
    videoStream.video_params.frame_rate = params->rc_params.h265_cbr_params.intra_period;
    videoStream.video_params.pix_fmt = params->pix_fmt;
    videoStream.video_params.width = params->width;
    videoStream.video_params.height = params->height;
    videoStream.video_params.intra_period = params->rc_params.h265_cbr_params.intra_period;
    videoStream.numerator = 1;
    videoStream.denominator = 90000;
    MediaMuxerTestContext ctx;
    memset(&ctx, 0x00, sizeof(ctx));
    ctx.codecCtx = &codecCtx;
    ctx.muxerCtx = &muxerCtx;
    ctx.videoStream = &videoStream;
    ctx.inputFileName = inputFileName;
    ctx.outputFileName = outputFileName;
    ctx.logOn = mTestLog;
    do_sync_encoding_and_muxing(&ctx);
}

TEST_F(MediaMuxerTest, test_muxing_case_h265_subtitle) {
    hb_s32 ret = 0;
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "yuv420p.yuv";
    char outputSuffix[MAX_FILE_PATH] = "hd_h265_subtitle.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);

    // Setup codec context
    mc_video_codec_enc_params_t *params;
    media_codec_context_t codecCtx;
    memset(&codecCtx, 0x00, sizeof(media_codec_context_t));
    codecCtx.codec_id = MEDIA_CODEC_ID_H265;
    codecCtx.encoder = TRUE;
    params = &codecCtx.video_enc_params;
    params->width = mGlobalWidth;
    params->height = mGlobalHeight;
    params->pix_fmt = mGlobalPixFmt;
    params->frame_buf_count = 5;
    params->external_frame_buf = FALSE;
    params->bitstream_buf_count = 5;
    params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
    ret = hb_mm_mc_get_rate_control_config(&codecCtx, &params->rc_params);
    ASSERT_EQ(ret, (int32_t)0);
    params->rc_params.h265_cbr_params.bit_rate = 5000;
    params->rc_params.h265_cbr_params.frame_rate = 30;
    params->rc_params.h265_cbr_params.intra_period = 30;
    params->gop_params.decoding_refresh_type = 2;
    params->gop_params.gop_preset_idx = 2;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;

    // Setup muxing context
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;
    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = codecCtx.codec_id;
    videoStream.video_params.bit_rate = params->rc_params.h265_cbr_params.bit_rate;
    videoStream.video_params.frame_rate = params->rc_params.h265_cbr_params.intra_period;
    videoStream.video_params.pix_fmt = params->pix_fmt;
    videoStream.video_params.width = params->width;
    videoStream.video_params.height = params->height;
    videoStream.video_params.intra_period = params->rc_params.h265_cbr_params.intra_period;
    videoStream.numerator = 1;
    videoStream.denominator = 90000;
    mx_stream_params_t subtitleStream;
    memset(&subtitleStream, 0x00, sizeof(mx_stream_params_t));
    subtitleStream.numerator = 1;
    subtitleStream.denominator = 90000;
    subtitleStream.codec_id = MEDIA_CODEC_ID_MOV_TEXT;

    MediaMuxerTestContext ctx;
    memset(&ctx, 0x00, sizeof(ctx));
    ctx.codecCtx = &codecCtx;
    ctx.muxerCtx = &muxerCtx;
    ctx.videoStream = &videoStream;
    ctx.subtitleStream = &subtitleStream;
    ctx.inputFileName = inputFileName;
    ctx.outputFileName = outputFileName;
    ctx.logOn = mTestLog;
    do_sync_encoding_and_muxing(&ctx);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_probe_stream) {
    char inputFileName[MAX_FILE_PATH * 4] = "";
    char outputFileName[MAX_FILE_PATH] = "";
    char inputSuffix[MAX_FILE_PATH] = "damaged_empty.mp4";
    snprintf(inputFileName, MAX_FILE_PATH * 4, "%s%s_%s",
        G_VIDEO_INPUT_PREFIX,
        mGlobalCodecName[mTestCodec], inputSuffix);
    printf("%s input file = %s\n", TAG, inputFileName);
    printf("%s output file = %s\n", TAG, outputFileName);
    //empty file
    EXPECT_EQ(hb_mm_mx_probe_stream(inputFileName), HB_MEDIA_ERR_INVALID_PARAMS);
    //nullptr
    EXPECT_EQ(hb_mm_mx_probe_stream(nullptr), HB_MEDIA_ERR_INVALID_PARAMS);
    //normal mp4
    char inputFileName1[MAX_FILE_PATH * 4];
    char inputSuffix1[MAX_FILE_PATH] = "damaged_empty.mp4";
    snprintf(inputFileName1, MAX_FILE_PATH * 4, "%s%s_%s",
        G_VIDEO_INPUT_PREFIX,
        mGlobalCodecName[mTestCodec], inputSuffix1);
    printf("%s input file = %s\n", TAG, inputFileName);
    EXPECT_EQ(hb_mm_mx_probe_stream(inputFileName), HB_MEDIA_ERR_INVALID_PARAMS);
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_repair_stream) {
    char inputFileName[MAX_FILE_PATH * 4];
    char outputFileName[MAX_FILE_PATH * 4];
    char inputSuffix[MAX_FILE_PATH] = "damaged_empty.mp4";
    char outputSuffix[MAX_FILE_PATH] = "repaired_empty.mp4";
    snprintf(inputFileName, MAX_FILE_PATH * 4, "%s%s_%s",
        G_VIDEO_INPUT_PREFIX,
        mGlobalCodecName[mTestCodec], inputSuffix);
    snprintf(outputFileName, MAX_FILE_PATH * 4, "%s%s_%s",
        mVideoOutputSpecPrefix,
        mGlobalCodecName[mTestCodec], outputSuffix);
    printf("%s input file = %s\n", TAG, inputFileName);
    printf("%s output file = %s\n", TAG, outputFileName);
    //empty file
    EXPECT_EQ(hb_mm_mx_repair_stream(inputFileName, outputFileName), HB_MEDIA_ERR_INVALID_PARAMS);
    //input_file=nullptr
    EXPECT_EQ(hb_mm_mx_repair_stream(nullptr, outputFileName), HB_MEDIA_ERR_INVALID_PARAMS);
    //output_file=nullptr
    char inputFileName1[MAX_FILE_PATH * 4];
    snprintf(inputFileName1, MAX_FILE_PATH * 4, "%s%s_%s",
        G_VIDEO_INPUT_PREFIX,
        mGlobalCodecName[mTestCodec], inputSuffix);
    EXPECT_EQ(hb_mm_mx_repair_stream(inputFileName1, nullptr), HB_MEDIA_ERR_INVALID_PARAMS);
}

TEST_F(MediaMuxerTest, test_stability_muxing_case) {
    hb_s32 ret = 0;
    char inputFileName[256];
    char outputFileName[256];
    char inputSuffix[MAX_FILE_PATH] = "yuv420p.yuv";
    char outputSuffix[MAX_FILE_PATH] = "tmp.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
        mVideoInputSpecPrefix, inputSuffix);

    // Setup codec context
    mc_video_codec_enc_params_t *params;
    media_codec_context_t codecCtx;
    memset(&codecCtx, 0x00, sizeof(media_codec_context_t));
    codecCtx.codec_id = mTestCodec
        ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;
    codecCtx.encoder = TRUE;
    params = &codecCtx.video_enc_params;
    params->width = mGlobalWidth;
    params->height = mGlobalHeight;
    params->pix_fmt = mGlobalPixFmt;
    params->frame_buf_count = 5;
    params->external_frame_buf = FALSE;
    params->bitstream_buf_count = 5;
    if (codecCtx.codec_id == MEDIA_CODEC_ID_H264) {
        params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = hb_mm_mc_get_rate_control_config(&codecCtx, &params->rc_params);
        ASSERT_EQ(ret, (int32_t)0);
        params->rc_params.h264_cbr_params.bit_rate = 1000;
        params->rc_params.h264_cbr_params.frame_rate = 30;
        params->rc_params.h264_cbr_params.intra_period = 120;
    } else {
        params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
        ret = hb_mm_mc_get_rate_control_config(&codecCtx, &params->rc_params);
        ASSERT_EQ(ret, (int32_t)0);
        params->rc_params.h265_cbr_params.bit_rate = 1000;
        params->rc_params.h265_cbr_params.frame_rate = 60;
        params->rc_params.h265_cbr_params.intra_period = 120;
    }
    params->gop_params.decoding_refresh_type = 2;
    params->gop_params.gop_preset_idx = 2;
    params->rot_degree = MC_CCW_0;
    params->mir_direction = MC_DIRECTION_NONE;
    params->frame_cropping_flag = FALSE;

    // Setup muxing context
    media_muxer_context_t muxerCtx;
    memset(&muxerCtx, 0x00, sizeof(media_muxer_context_t));
    ASSERT_EQ(hb_mm_mx_get_default_context(&muxerCtx), 0);
    muxerCtx.output_file_name = outputFileName;
    mx_stream_params_t videoStream;
    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    videoStream.codec_id = codecCtx.codec_id;
    videoStream.video_params.pix_fmt = params->pix_fmt;
    videoStream.video_params.width = params->width;
    videoStream.video_params.height = params->height;
    if (videoStream.codec_id == MEDIA_CODEC_ID_H264) {
        videoStream.video_params.bit_rate = params->rc_params.h264_cbr_params.bit_rate;
        videoStream.video_params.frame_rate = params->rc_params.h264_cbr_params.intra_period;
        videoStream.video_params.intra_period = params->rc_params.h264_cbr_params.intra_period;
    } else {
        videoStream.video_params.bit_rate = params->rc_params.h265_cbr_params.bit_rate;
        videoStream.video_params.frame_rate = params->rc_params.h265_cbr_params.intra_period;
        videoStream.video_params.intra_period = params->rc_params.h265_cbr_params.intra_period;
    }
    videoStream.numerator = 1;
    videoStream.denominator = 90000;
    MediaMuxerTestContext ctx;
    memset(&ctx, 0x00, sizeof(ctx));
    ctx.codecCtx = &codecCtx;
    ctx.muxerCtx = &muxerCtx;
    ctx.videoStream = &videoStream;
    ctx.inputFileName = inputFileName;
    ctx.outputFileName = outputFileName;
    ctx.stabilityTest = 1;
    ctx.duration = mTestTime;
    ctx.logOn = mTestLog;
    do_sync_encoding_and_muxing(&ctx);
}

}  // namespace test
}  // namespace mediaMuxer
