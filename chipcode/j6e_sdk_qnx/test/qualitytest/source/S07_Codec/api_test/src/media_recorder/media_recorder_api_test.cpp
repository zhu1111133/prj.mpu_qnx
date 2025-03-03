//
// Created by shengnan.jiang on 11/03/20.
//

#include <gtest/gtest.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "common.h"
#include "hb_vio_interface.h"
//#include "hb_vin_interface.h"
#include "aac.h"

#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[MediaRecorderTest]"

using namespace ::testing;

namespace mediaRecorder {
namespace test {

typedef struct MediaRecorderTestContext {
    media_recorder_context_t *recorderCtx;
    const char *video_output_prefix;
    int error;
    int terminate;
    int duration;
    uint32_t fps;
    int pipeline;
    int channel_id;
	int layer_idx;
    int testCamera;
    int testCameraRotate;
    int testCodec;
    char *vioCfgFileName;
    char *camCFGFileName;
} MediaRecorderTestContext;

static int stopRecorder(MediaRecorderTestContext *mr_ctx)
{
    if (!mr_ctx || !mr_ctx->recorderCtx) {
            printf("%s Invalid parameters.\n", TAG);
            return -1;
    }

    hb_mm_mr_stop(mr_ctx->recorderCtx);

    hb_mm_mr_release(mr_ctx->recorderCtx);
    return 0;
}

static void media_recorder_event_listener(hb_s32 event_type,
                 hb_s32 event, hb_s32 message, void *user) {
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)user;
    if (!ctx || !ctx->recorderCtx) {
        printf("%s Invalid user data.\n", TAG);
        return;
    }

    printf("%s Received event %d(type=%d) and message %d.\n", TAG, event,
        event_type, message);
    if (event == MR_ERROR_GENERAL
        || event == MR_ERROR_AUDIO_CODEC
        || event == MR_ERROR_VIDEO_CODEC
        || event == MR_ERROR_MEDIA_MUXER) {
        ctx->error = 1;
        ctx->terminate = 1;
        printf("%s Try to stop the process due to error.\n", TAG);
    } else if (event == MR_INFO_MAX_DURATION_REACHED
        || event == MR_INFO_MAX_FILESIZE_REACHED) {
        ctx->terminate = 1;
        printf("%s Try to stop the process.\n", TAG);
    }
}

static int startRecorder(MediaRecorderTestContext *mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "mediaRecorder.mp4";
    int mr_ret = 0;
    if (mr_ctx == NULL) {
        printf("%s mr_ctx is NULL.\n", TAG);
        return -1;
    }
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mr_ctx->video_output_prefix, outputSuffix);
    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    media_recorder_context_t *recorderCtx = NULL;

    if (!mr_ctx->recorderCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    recorderCtx = mr_ctx->recorderCtx;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));

    recorderCtx->output_file_name = outputFileName;
    recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    recorderCtx->max_file_duration = mr_ctx->duration;
    recorderCtx->max_file_size = 0;

    mr_ret = hb_mm_mr_initialize(recorderCtx);
    if (mr_ret) {
        printf("%s Failed to initialize media recorder.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_set_listener(recorderCtx,
    media_recorder_event_listener, mr_ctx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to set media recorder listener.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_set_camera(recorderCtx, mr_ctx->pipeline,
                mr_ctx->channel_id);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to set camera.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_get_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to get video source.\n", TAG);
        return -1;
    }
    switch(mr_ctx->testCameraRotate) {
    case 0:
        video_enc.rot_degree = MC_CCW_0;
        break;
    case 90:
        video_enc.rot_degree = MC_CCW_90;
        break;
    case 180:
        video_enc.rot_degree = MC_CCW_180;
        break;
    case 270:
        video_enc.rot_degree = MC_CCW_270;
        break;
    default:
        video_enc.rot_degree = MC_CCW_0;
        break;
    }

    video_enc.frame_rate = mr_ctx->fps;
    video_enc.bit_rate = 5000; //kbps
    // video_enc.codec_id = mr_ctx->testCodec
    //     ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;

    video_enc.codec_id = MEDIA_CODEC_ID_H265; //j5 only surport h265
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    mr_ret = hb_mm_mr_set_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to set media recorder video source.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_configure(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to configure media recorder.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_prepare(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to prepare media recorder.\n", TAG);
        return -1;
    }

    mr_ret = hb_mm_mr_start(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Failed to start media recorder.\n", TAG);
        return -1;
    }

    printf("%s Success to start media recorder.\n", TAG);
    return 0;
}

class MediaRecorderTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MediaRecorderTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MediaRecorderTest test case"<<std::endl;
}

virtual void SetUp() {
    mOutputPrefix = G_OUTPUT_PREFIX;
    mVideoOutputSpecPrefix = G_OUTPUT_PREFIX;
    mVideoInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
    mAudioOutputSpecPrefix = G_AUDIO_OUTPUT_SPEC_PREFIX;
    mAudioInputSpecPrefix = G_AUDIO_INPUT_PREFIX;
    mCfgInputSpecPrefix = G_CONFIG_INPUT_PREFIX;
    mDefaultVIOTestPatternCfg1 = "test_pattern_vio_venc_mx_emmc.json";
    mDefaultVIOTestPatternCfg2 = "test_pattern_vio_venc_vdec_display.json";
    //mDefaultVIOCameraCfg1 = "camera_vio_venc_mx_emmc.json";

   // mDefaultVIOCameraCfg1 = "vpm_config_ar0820_sensing_120_1_pipe_cim_isp0_sched0_otf_pym0_mode3_2160P.json"; //camera_vio_venc_mx_emmc_vpm
    mDefaultVIOCameraCfg1 = "fsd_vpm_config_ovx3c_1_pipe_cim_isp0_sched0_otf_pym0_mode3_1280P.json"; //camera_vio_venc_mx_emmc_vpm

    // mDefaultVIOCameraCfg2 = "camera_vio_venc_vdec_display.json";
    // mDefaultVIOCameraCfg3 = "camera_vio_vencrotate_vdec_display.json";

    //mDefaultCamCfg = "/system/etc/cam/hb_j5dev.json";
    //mDefaultCamCfg = "hb_j5dvb_9296_0820_sensing.json"; //camera_vio_venc_mx_emmc_j5dev
    mDefaultCamCfg = "hb_j5dvb_96712_ovx3c.json"; //camera_vio_venc_mx_emmc_j5dev
    mGlobalWidth = mGlobalUserWidth;
    mGlobalHeight = mGlobalUserHeight;
    mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
    memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
    memset(&mMRTestCtx, 0x00, sizeof(MediaRecorderTestContext));
    //mTestTime = mGlobalTestTime;
    mTestTime = 1;
    //mTestCamera = mGlobalCameraOn;
    mTestCamera = 1;
    //mTestCameraRotate = mGlobalRotate;
    mTestCameraRotate = MC_CCW_0;
    //mTestCodec = mGlobalCodecId;
    mTestCodec = MEDIA_CODEC_ID_H265;
}

virtual void TearDown()
{
}

public:
    const char *mOutputPrefix;
    const char *mVideoOutputSpecPrefix;
    const char *mVideoInputSpecPrefix;
    const char *mAudioOutputSpecPrefix;
    const char *mAudioInputSpecPrefix;
    const char *mCfgInputSpecPrefix;
    const char *mDefaultVIOTestPatternCfg1;
    const char *mDefaultVIOTestPatternCfg2;
    const char *mDefaultVIOCameraCfg1;
    const char *mDefaultVIOCameraCfg2;
    const char *mDefaultVIOCameraCfg3;
    const char *mDefaultCamCfg;
    int32_t mGlobalWidth;
    int32_t mGlobalHeight;
    mc_pixel_format_t mGlobalPixFmt;

    media_recorder_context_t mRecorderCtx;
    MediaRecorderTestContext mMRTestCtx;

    int32_t mTestTime;
    int32_t mTestCamera;
    int32_t mTestCameraRotate;
    int32_t mTestCodec;
};

static int startVIO(MediaRecorderTestContext *mr_ctx) {
    int ret = 0;
    uint32_t fps = 0;
    int camIndex = 0;
    int pipelineNum = 1;
    int needCamera = 0;

    if (!mr_ctx) {
        return -1;
    }
    needCamera = mr_ctx->testCamera;
    ret = hb_vio_init(mr_ctx->vioCfgFileName);
    if (ret < 0) {
        printf("%s Failed to init vio.\n", TAG);
        return -1;
    }

    if (needCamera) {
        ret = hb_cam_init(camIndex, mr_ctx->camCFGFileName);
        if (ret < 0) {
            printf("%s Failed to init camera.\n", TAG);
            hb_vio_deinit();
            return -1;
        }
    }

    if (pipelineNum > 0) {
        for (int i = 0; i < pipelineNum; i++) {
            ret = hb_vio_start_pipeline(i);
            if (ret < 0) {
                printf("%s Failed to start vio pipeline.\n", TAG);
                if (needCamera) {
                    hb_cam_deinit(camIndex);
                }
                hb_vio_deinit();
                return -1;
            }
        }
    }

    if (needCamera) {
        ret = hb_cam_start(0);
        if (ret < 0) {
            printf("%s Failed to start camera.\n", TAG);
            hb_cam_stop(0);
            hb_cam_deinit(camIndex);
            hb_vio_deinit();
            return -1;
        }
    }

    if (needCamera) {
        ret = hb_cam_get_fps(0, &fps);
        if (ret < 0) {
            printf("%s Failed to get camera fps.\n", TAG);
            hb_cam_stop(0);
            hb_cam_deinit(camIndex);
            hb_vio_deinit();
            return -1;
        }
        mr_ctx->fps = fps;
    } else {
        mr_ctx->fps = 30;
    }
    printf("%s Camera fps is %u\n", TAG, mr_ctx->fps);

    return 0;
}

static int stopVIO(MediaRecorderTestContext *mr_ctx) {
    int camIndex = 1;
    int pipelineNum = 1;
    int needCamera = 0;

    if (!mr_ctx) {
        return -1;
    }
    needCamera = mr_ctx->testCamera;

    if (needCamera) {
        hb_cam_stop(0);
    }
    sleep(1);
    if (pipelineNum > 0) {
        for (int i = 0; i < pipelineNum; i++) {
            hb_vio_stop_pipeline(i);
        }
    }
    if (needCamera) {
        hb_cam_deinit(camIndex);
    }
    hb_vio_deinit();
    return 0;
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_default_context) {
    // Test default parameters
    EXPECT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
	printf("default mRecorderCtx.output_file_name=%s, output_format=%d, max_file_duration=%d, max_file_size=%d, instance_index=%d\n",
	mRecorderCtx.output_file_name, mRecorderCtx.output_format, mRecorderCtx.max_file_duration,
	mRecorderCtx.max_file_size, mRecorderCtx.instance_index);

	//Test get_default_context again
	EXPECT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
	printf("default mRecorderCtx.output_file_name=%s, output_format=%d, max_file_duration=%d, max_file_size=%d, instance_index=%d\n",
	mRecorderCtx.output_file_name, mRecorderCtx.output_format, mRecorderCtx.max_file_duration,
	mRecorderCtx.max_file_size, mRecorderCtx.instance_index);

    // Test NULL parameters
    EXPECT_EQ(hb_mm_mr_get_default_context(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test after init
	printf("Test get_default_context after initialize ......\n");
	media_recorder_context_t RcdCtx_test;
    memset(&RcdCtx_test, 0x00, sizeof(media_recorder_context_t));
	RcdCtx_test.output_file_name = (char *)"h265.mp4";
	RcdCtx_test.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	RcdCtx_test.max_file_duration = 0;
    RcdCtx_test.max_file_size = 0;
	EXPECT_EQ(hb_mm_mr_initialize(&RcdCtx_test), 0);
	EXPECT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
	printf("default mRecorderCtx.output_file_name=%s, output_format=%d, max_file_duration=%d, max_file_size=%d, instance_index=%d\n",
	mRecorderCtx.output_file_name, mRecorderCtx.output_format, mRecorderCtx.max_file_duration,
	mRecorderCtx.max_file_size, mRecorderCtx.instance_index);

	// Test after release
	printf("Test get_default_context after release ......\n");
	EXPECT_EQ(hb_mm_mr_release(&RcdCtx_test), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
	printf("default mRecorderCtx.output_file_name=%s, output_format=%d, max_file_duration=%d, max_file_size=%d, instance_index=%d\n",
	mRecorderCtx.output_file_name, mRecorderCtx.output_format, mRecorderCtx.max_file_duration,
	mRecorderCtx.max_file_size, mRecorderCtx.instance_index);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_initialize) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    // Test default parameters
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test NULL parameters
    ASSERT_NE(hb_mm_mr_initialize(NULL), 0);

    // Test invalid parameters
    mRecorderCtx.output_file_name = NULL;
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;

    // Test normal case
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), 0);
    ASSERT_NE(mRecorderCtx.instance_index, -1);

    // Test reinitialize
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	// Test after release
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), 0);
	ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}
TEST_F(MediaRecorderTest, test_hb_mm_mx_initialize_instance) {
	int i;
	int thream_num = 32;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
	media_recorder_context_t recorderCtx[33];

	//Test multi instance
	printf("Test init in multi instance ......\n");
	for (i = 0; i < thream_num; i++) {
		memset(&recorderCtx[i], 0x00, sizeof(media_recorder_context_t));
		recorderCtx[i].output_file_name = outputFileName;
		recorderCtx[i].output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
		recorderCtx[i].max_file_duration = 0;
		recorderCtx[i].max_file_size = 0;
		printf("Start init multi instance[%d]!\n", i);
		EXPECT_EQ(hb_mm_mr_initialize(&recorderCtx[i]), 0);
	}

	printf("start init multi instance[33] .....\n");
	memset(&recorderCtx[32], 0x00, sizeof(media_recorder_context_t));
	recorderCtx[32].output_file_name = outputFileName;
	recorderCtx[32].output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	EXPECT_EQ(hb_mm_mr_initialize(&recorderCtx[32]), (int32_t)HB_MEDIA_ERR_NO_FREE_INSTANCE);

	for (i = 0; i < thream_num; i++) {
		printf("stop multi instance[%d]!\n", i);
		EXPECT_EQ(hb_mm_mr_release(&recorderCtx[i]), 0);
	}
}
TEST_F(MediaRecorderTest, test_hb_mm_mx_initialize_loop) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

	int i;
	int loop_times = 1000;

	for (i = 0; i < loop_times; i++) {
		memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
		EXPECT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
		mRecorderCtx.output_file_name = outputFileName;
		mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
		mRecorderCtx.max_file_duration = 0;
		mRecorderCtx.max_file_size = 0;
		EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), 0);
		usleep(100);
		EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	}
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_listener) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

	char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    printf("mMRTestCtx.video_output_prefix = %s\n",mVideoOutputSpecPrefix);
    printf("mMRTestCtx.vioCfgFileName = %s\n",vioCfgFileName);
    printf("mMRTestCtx.camCFGFileName = %s\n",camCFGFileName);

    printf("mMRTestCtx.channel_id = %d\n",HB_VIO_IPU_US_DATA);
    printf("mMRTestCtx.testCamera = %d\n",mTestCamera);
    printf("mMRTestCtx.testCameraRotate = %d\n",mTestCameraRotate);
    printf("mMRTestCtx.testCodec = %d\n",mTestCodec);



    ASSERT_EQ(startVIO(&mMRTestCtx), 0);

    // Test before initialization
	ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test abnormal
    ASSERT_EQ(hb_mm_mr_set_listener(NULL, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, NULL,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
	// Test re-set
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);

	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;
	mRecorderCtx.output_file_name = (char *)"";
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    mRecorderCtx.output_file_name = (char *)"test";
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    mRecorderCtx.output_file_name = (char *)"test.mp3";
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	mRecorderCtx.output_file_name = outputFileName;
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
	mRecorderCtx.max_file_duration = 60;
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.max_file_duration = 0;
	mRecorderCtx.max_file_size = 1024;
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.max_file_size = 0;
	// Test after set_camera
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
	// Test after set_video_source
	mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
	video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
	video_enc.frame_rate = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;

    printf("mRecorderCtx.output_file_name = %s\n",mRecorderCtx.output_file_name);
    printf("mRecorderCtx.output_format = %d\n",mRecorderCtx.output_format);
    printf("mRecorderCtx.max_file_duration = %d\n",mRecorderCtx.max_file_duration);
    printf("mRecorderCtx.max_file_size = %d\n",mRecorderCtx.max_file_size);
    printf("mRecorderCtx.instance_index = %d\n",mRecorderCtx.instance_index);

	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
	// Test after set_audio_source

	// Test after configure
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after prepare
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
	// Test after release
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ASSERT_EQ(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_mr_video_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = 1;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = MEDIA_CODEC_ID_H265;

    ASSERT_EQ(startVIO(&mMRTestCtx), 0);

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);
	EXPECT_EQ(video_enc.codec_id, (int32_t)MEDIA_CODEC_ID_H265);
	EXPECT_EQ(video_enc.rot_degree, (int32_t)MC_CCW_0);
	EXPECT_EQ(video_enc.mir_direction, (int32_t)MC_DIRECTION_NONE);
	EXPECT_EQ(video_enc.frame_rate, (uint32_t)30);
	EXPECT_EQ(video_enc.bit_rate, (uint32_t)1000);
	EXPECT_EQ(video_enc.intra_period, (int32_t)28);
	// Test re-get
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);
	EXPECT_EQ(video_enc.codec_id, (int32_t)MEDIA_CODEC_ID_H265);
	EXPECT_EQ(video_enc.rot_degree, (int32_t)MC_CCW_0);
	EXPECT_EQ(video_enc.mir_direction, (int32_t)MC_DIRECTION_NONE);
	EXPECT_EQ(video_enc.frame_rate, (uint32_t)30);
	EXPECT_EQ(video_enc.bit_rate, (uint32_t)1000);
	EXPECT_EQ(video_enc.intra_period, (int32_t)28);

    // Test after initialization
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    // Test NULL params
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(NULL, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	// Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);

    // printf("=====prepare the environment===========\n");
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,HB_VIO_PYM_DATA_V2),(int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),(int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    video_enc.frame_rate = 30;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

	// Test after configure
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
	// Test after prepare
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
	// Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
	// Test after release
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    ASSERT_EQ(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_mr_video_source) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);

    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);

    // snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
    //     mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2; //j3 HB_VIO_IPU_US_DATA
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_EQ(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    ASSERT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
	video_enc.frame_rate = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    mr_ret = hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc);
    EXPECT_EQ(mr_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);

	printf("Test after init...\n");
        EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id),
        (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0); //447

	// Test NULL params
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(NULL, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	// Test after set_camera
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

	//Test re-set
	printf("Test re-set video...\n");
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);

	//Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
                &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

	// Test abnormal params
	video_enc.mr_video_source = MR_VIDEO_SOURCE_DEFAULT;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.mr_video_source = MR_VIDEO_SOURCE_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
	video_enc.codec_id = MEDIA_CODEC_ID_JPEG;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.codec_id = MEDIA_CODEC_ID_AAC;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.codec_id = MEDIA_CODEC_ID_H265;
	video_enc.rot_degree = MC_CCW_90;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.rot_degree = MC_CCW_180;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.rot_degree = MC_CCW_270;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.rot_degree = MC_CCW_0;
	video_enc.mir_direction = MC_VERTICAL;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.mir_direction = MC_HORIZONTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.mir_direction = MC_HOR_VER;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)0);
	video_enc.mir_direction = MC_DIRECTION_NONE;
	video_enc.frame_rate = 1;//(1,240]
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.frame_rate = 241;//(1,240]
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.frame_rate = 30;
	video_enc.bit_rate = -1;//[0,700000]
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.bit_rate = 700001;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.bit_rate = 5000;
	video_enc.intra_period = -1;//[0,2047]
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.intra_period = 2048;
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	video_enc.intra_period = 30;

	// Test after configure
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after prepare
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
	// Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_EQ(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_mr_audio_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    EXPECT_EQ(audio_enc.mr_audio_source, (int32_t)MR_AUDIO_SOURCE_MIC);
	EXPECT_EQ(audio_enc.codec_id, (int32_t)MEDIA_CODEC_ID_AAC);
	EXPECT_EQ(audio_enc.bit_rate, (int32_t)16000);
	EXPECT_EQ(audio_enc.sample_fmt, (int32_t)MC_AV_SAMPLE_FMT_S16);
	EXPECT_EQ(audio_enc.sample_rate, (int32_t)MC_AV_SAMPLE_RATE_8000);
	EXPECT_EQ(audio_enc.channel_layout, (int32_t)MC_AV_CHANNEL_LAYOUT_MONO);
	EXPECT_EQ(audio_enc.channels, (int32_t)1);
	// Test re-get
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    EXPECT_EQ(audio_enc.mr_audio_source, (int32_t)MR_AUDIO_SOURCE_MIC);
	EXPECT_EQ(audio_enc.codec_id, (int32_t)MEDIA_CODEC_ID_AAC);
	EXPECT_EQ(audio_enc.bit_rate, (int32_t)16000);
	EXPECT_EQ(audio_enc.sample_fmt, (int32_t)MC_AV_SAMPLE_FMT_S16);
	EXPECT_EQ(audio_enc.sample_rate, (int32_t)MC_AV_SAMPLE_RATE_8000);
	EXPECT_EQ(audio_enc.channel_layout, (int32_t)MC_AV_CHANNEL_LAYOUT_MONO);
	EXPECT_EQ(audio_enc.channels, (int32_t)1);

    // Test after initialization
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);

    // Test NULL params
    EXPECT_EQ(hb_mm_mr_get_mr_audio_source(NULL, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    // Test modified instance_index
    printf("mRecorderCtx.instance_index = %d\n",mRecorderCtx.instance_index); //-1
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE); //篡改成功
    mRecorderCtx.instance_index = tmp;

	// Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    audio_enc.bit_rate = 5000; //kbps
    audio_enc.codec_id = MEDIA_CODEC_ID_FLAC;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
    audio_enc.channels = 1;
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);

	// Test after configure
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test after prepare
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test after release
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_mr_audio_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    audio_enc.bit_rate = 5000; //kbps
    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
    audio_enc.channels = 1;
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    // Test re-set
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test NULL params
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(NULL, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	// Test abnormal params
	audio_enc.bit_rate = -1;//[0,320000]
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.bit_rate = 320001;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.bit_rate = 5000;

    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0); //call hb_mm_mc_register_audio_encoder
	audio_enc.codec_id = MEDIA_CODEC_ID_FLAC;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0);
    audio_enc.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    audio_enc.codec_id = MEDIA_CODEC_ID_FLAC;


	audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_DBL;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0);
	audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_enc.sample_rate = MC_AV_SAMPLE_RATE_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0);
	audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
	audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0);
	audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_enc.mr_audio_source = MR_AUDIO_SOURCE_TOTAL;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.mr_audio_source = MR_AUDIO_SOURCE_DEFAULT;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)0);
	audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
	audio_enc.channels = -1;//[0,2]
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.channels = 3;
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	audio_enc.channels = 1;

    // Test after configure
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after prepare
    printf("============================================\n");
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0); //454
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
	// Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_camera) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = 1;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = MEDIA_CODEC_ID_H265;

    ASSERT_EQ(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);

    printf("Test after init...\n");
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);

    // Test NULL params
    EXPECT_EQ(hb_mm_mr_set_camera(NULL, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
                (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, 30,
                mMRTestCtx.channel_id), (int32_t)0); //0
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                -2), (int32_t)0); //-1 is not used as test data for v.0726

    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

    //Test re-set
    printf("Test re-set video...\n");
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);

    //Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
                &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id),
        (int32_t)0);

    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    // Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after prepare
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after start
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
        (int32_t)0);
    // Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_EQ(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_camera_pym) {// startVIO maybe need to modify.
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.layer_idx = 0;
    mMRTestCtx.testCamera = 1;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = MEDIA_CODEC_ID_H265;

    ASSERT_EQ(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id,
                mMRTestCtx.layer_idx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);

    printf("Test after init...\n");
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id,
                mMRTestCtx.layer_idx), (int32_t)0);

    // Test NULL params
    EXPECT_EQ(hb_mm_mr_set_camera_pym(NULL, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
                (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, 30,
                mMRTestCtx.channel_id, mMRTestCtx.layer_idx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline,
                HB_VIO_IPU_US_DATA, mMRTestCtx.layer_idx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id,
                -1), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id, mMRTestCtx.layer_idx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

    //Test re-set
    printf("Test re-set video...\n");
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id, mMRTestCtx.layer_idx), (int32_t)0);

    //Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
                &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)0);

        EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    // Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after prepare
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after start
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)0);
    // Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera_pym(&mRecorderCtx, mMRTestCtx.pipeline, mMRTestCtx.channel_id, mMRTestCtx.layer_idx),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_EQ(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_configure) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    media_recorder_context_t mRecorderCtx;
    memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test after set_camera
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	// Test after set_mr_video_source
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;

    printf(" mRecorderCtx.instance_index = %d\n", mRecorderCtx.instance_index); //0
    printf(" video_enc.mir_direction = %d\n", video_enc.mir_direction); //0
    printf(" video_enc.rot_degree = %d\n", video_enc.rot_degree);

    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

	// Test NULL
	EXPECT_EQ(hb_mm_mr_configure(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;
	mRecorderCtx.output_file_name = (char *)"";
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    mRecorderCtx.output_file_name = (char *)"test";
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    mRecorderCtx.output_file_name = (char *)"test.mp3";
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	mRecorderCtx.output_file_name = outputFileName;
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_DEFAULT;
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_TOTAL;
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 1;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);
    mRecorderCtx.max_file_duration = 0;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);
    mRecorderCtx.max_file_duration = -1;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);
    mRecorderCtx.max_file_size = 1;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);
    mRecorderCtx.max_file_size = 0;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);
    mRecorderCtx.max_file_size = -1;
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), 0);


    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	//Test re-configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test after prepare
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	// Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_prepare) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
	// Test NULL
	EXPECT_EQ(hb_mm_mr_prepare(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	//Test re-prepare
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0); //450
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	// Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_start) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	// Test NULL
	EXPECT_EQ(hb_mm_mr_start(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	//Test after prepare
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);

	//Test re-start
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after stop
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}
TEST_F(MediaRecorderTest, test_hb_mm_mr_stop) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	// Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
	// Test NULL
	EXPECT_EQ(hb_mm_mr_stop(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	//Test after prepare
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	//Test after start
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);

	//Test re-stop
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	//Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}
TEST_F(MediaRecorderTest, test_hb_mm_mr_release) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
    // EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    // mMRTestCtx.channel_id), (int32_t)0);
    // EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
    //     &mMRTestCtx), (int32_t)0);

    // // EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

    // // EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    // EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
    //     (int32_t)0);
    // video_enc.bit_rate = 5000; //kbps
    // video_enc.codec_id = MEDIA_CODEC_ID_H265;
    // video_enc.intra_period = 30;
    // video_enc.mir_direction = MC_DIRECTION_NONE;
    // video_enc.rot_degree = MC_CCW_0;
    // video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    // EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
    //     (int32_t)0); //450

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0); //450

	// Test after configure
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

    //Test after prepare
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
     mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);//450
	// Test NULL
	EXPECT_EQ(hb_mm_mr_release(NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
	// Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);//450
    mRecorderCtx.instance_index = tmp;

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

	//Test after start
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
     mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);//450
	EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

	//Test  after release
    EXPECT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
     mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);//450
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
	EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

	//Test re-release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_state) {
    int mr_ret = 0;
    media_recorder_state_t state = MEDIA_RECORDER_STATE_NONE;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "h265.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_UNINITIALIZED);

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
        return;
    }
	EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

	//Test after set_camera
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

	//Test after set_listener
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

	//Test after set_mr_video_source
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.bit_rate = 5000; //kbps
    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.intra_period = 30;
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    ASSERT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

    // Add three valid params test
    // Test NULL
    EXPECT_EQ(hb_mm_mr_get_state(NULL, &state), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

	//Test after configure
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_CONFIGURED);
	//Test after prepare
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0); //447
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_PREPARED);
	//Test after start
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0); //450
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_STARTED);
	//Test after stop
    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0); //450
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);
	//Test after release
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0); //450
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_UNINITIALIZED);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
}


TEST_F(MediaRecorderTest, test_recording_case_video) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    ret = startRecorder(&mMRTestCtx);
    if (ret < 0) {
    printf("%s Failed to start recorder.\n", TAG);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
    mMRTestCtx.terminate = 1;
    mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
    usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
    printf("%s Failed to stop recorder.\n", TAG);
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
    mMRTestCtx.error = 1;
    }

    ASSERT_GE(stopVIO(&mMRTestCtx), 0);

    ASSERT_EQ(mMRTestCtx.error, 0);

}

TEST_F(MediaRecorderTest, test_recording_case_aac) {
    hb_s32 ret = 0;
    int handle;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "record_aac.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 5000;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_initialize(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
            &ctx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);
    audio_enc.bit_rate = 16000; //bps
    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_DEFAULT;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
    ret = hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_configure(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_prepare(&mRecorderCtx);
    EXPECT_EQ(ret, 0);
    if (!ret) {
        ret = hb_mm_mr_start(&mRecorderCtx);
        EXPECT_EQ(ret, 0);
        if (ret) {
            ctx.terminate = 1;
        }
    } else {
        ctx.terminate = 1;
    }

    while (ctx.terminate != 1) {
        sleep(1);
    }

    ret = hb_mm_mr_stop(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mr_release(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mc_unregister_audio_encoder(handle);
    ASSERT_EQ(ret, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_flac) {
    hb_s32 ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "record_flac.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 5000;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    ret = hb_mm_mr_initialize(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
            &ctx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);
    audio_enc.bit_rate = 16000; //bps
    audio_enc.codec_id = MEDIA_CODEC_ID_FLAC;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_DEFAULT;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
    ret = hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_configure(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_prepare(&mRecorderCtx);
    EXPECT_EQ(ret, 0);
    if (!ret) {
        ret = hb_mm_mr_start(&mRecorderCtx);
        EXPECT_EQ(ret, 0);
        if (ret) {
            ctx.terminate = 1;
        }
    } else {
        ctx.terminate = 1;
    }

    while (ctx.terminate != 1) {
        sleep(1);
    }

    ret = hb_mm_mr_stop(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mr_release(&mRecorderCtx);
    EXPECT_EQ(ret, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_aac_s8) {
    hb_s32 ret = 0;
    int handle;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "record_aac_s8.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 5000;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_initialize(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
            &ctx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);
    audio_enc.bit_rate = 16000; //bps
    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_DEFAULT;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_U8;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
    ret = hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_configure(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_prepare(&mRecorderCtx);
    EXPECT_EQ(ret, 0);
    if (!ret) {
        ret = hb_mm_mr_start(&mRecorderCtx);
        EXPECT_EQ(ret, 0);
        if (ret) {
            ctx.terminate = 1;
        }
    } else {
        ctx.terminate = 1;
    }

    while (ctx.terminate != 1) {
        sleep(1);
    }

    ret = hb_mm_mr_stop(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mr_release(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mc_unregister_audio_encoder(handle);
    ASSERT_EQ(ret, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_aac_invalid) {
    hb_s32 ret = 0;
    int handle;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "record_aac_invalid.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mAudioOutputSpecPrefix, outputSuffix);
    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 5000;
    mRecorderCtx.max_file_size = 0;

    MediaRecorderTestContext ctx;
    ctx.recorderCtx = &mRecorderCtx;
    ctx.terminate = 0;

    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_initialize(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
            &ctx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);
    audio_enc.bit_rate = 16000; //bps
    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_DEFAULT;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_FLTP;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
    ret = hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_configure(&mRecorderCtx);
    ASSERT_EQ(ret, 0);

    ret = hb_mm_mr_prepare(&mRecorderCtx);
    EXPECT_EQ(ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    ret = hb_mm_mr_release(&mRecorderCtx);
    EXPECT_EQ(ret, 0);

    ret = hb_mm_mc_unregister_audio_encoder(handle);
    ASSERT_EQ(ret, 0);
}


}  // namespace test
}  // namespace mediaRecorder
