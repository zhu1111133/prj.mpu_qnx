// #include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "hb_media_codec.h"
#include "include/common.h"
#include "hb_vio_interface.h"
#include "include/aac.h"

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
    int testCamera;
    int testCameraRotate;
    int testCodec;
    int testRCMode;
    int md5Test;
    char *vioCfgFileName;
    char *camCFGFileName;
    char *outputFileName;
    char *inputMd5FileName;
    FILE *outFile;
    FILE *inMd5File;
    FILE *outMd5File;
} MediaRecorderTestContext;

static int stopRecorder(MediaRecorderTestContext *mr_ctx)
{
    hb_s32 mr_ret;
    mr_video_encoder_params_ex_t video_enc_ex;
    mc_rate_control_params_t *rc_params = &video_enc_ex.video_enc_params.rc_params;
    if (!mr_ctx || !mr_ctx->recorderCtx) {
            printf("%s Invalid parameters.\n", TAG);
            return -1;
    }
    mr_ret = hb_mm_mr_get_mr_video_source_ex(mr_ctx->recorderCtx, &video_enc_ex);
    if (mr_ret) {
        printf("%s failed to get media recorder video source.\n", TAG);
        return -1;
    }
    switch (rc_params->mode) {
        case MC_AV_RC_MODE_H264QPMAP:
            if (rc_params->h264_qpmap_params.qp_map_array != NULL) {
                free(rc_params->h264_qpmap_params.qp_map_array);
            }
            break;
        case MC_AV_RC_MODE_H265QPMAP:
            if (rc_params->h265_qpmap_params.qp_map_array != NULL) {
                free(rc_params->h265_qpmap_params.qp_map_array);
            }
            break;
        default:
            break;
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

int startRecorder(MediaRecorderTestContext *mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "mediaRecorder.mp4";
    int mr_ret = 0;
    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    media_recorder_context_t *recorderCtx = NULL;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }

    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mr_ctx->video_output_prefix, outputSuffix);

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
    video_enc.codec_id = mr_ctx->testCodec
        ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;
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

int startRecorderEx(MediaRecorderTestContext *mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "mediaRecorderEx.mp4";
    int mr_ret = 0, qp_count;
    // Setup recorder context
    mr_video_encoder_params_ex_t video_enc_ex;
    mc_rate_control_params_t *rc_params = &video_enc_ex.video_enc_params.rc_params;
    media_recorder_context_t *recorderCtx = NULL;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }

    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mr_ctx->video_output_prefix, outputSuffix);
    recorderCtx = mr_ctx->recorderCtx;
    memset(&video_enc_ex, 0x00, sizeof(mr_video_encoder_params_ex_t));

    recorderCtx->output_file_name = outputFileName;
    recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    recorderCtx->max_file_duration = mr_ctx->duration;
    recorderCtx->max_file_size = 0;

    video_enc_ex.codec_id = mr_ctx->testCodec ? MEDIA_CODEC_ID_H264 :
        MEDIA_CODEC_ID_H265;
    rc_params->mode = (mc_video_rate_control_mode_t)mr_ctx->testRCMode;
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

    mr_ret = hb_mm_mr_get_mr_video_source_ex(recorderCtx, &video_enc_ex);
    if (mr_ret) {
        printf("%s Failed to get video source.\n", TAG);
        return -1;
    }
    printf("%s Video width and height %d x %d.\n", TAG, video_enc_ex.video_enc_params.width,
        video_enc_ex.video_enc_params.height);
    if (video_enc_ex.video_enc_params.width <= 0 && video_enc_ex.video_enc_params.height <= 0) {
        hb_mm_mr_release(recorderCtx);
        printf("%s Invalid width(%d) and height(%d).\n", TAG,
        video_enc_ex.video_enc_params.width,
        video_enc_ex.video_enc_params.height);
        return -1;
    }

    switch(mr_ctx->testCameraRotate) {
    case 0:
        video_enc_ex.video_enc_params.rot_degree = MC_CCW_0;
        break;
    case 90:
        video_enc_ex.video_enc_params.rot_degree = MC_CCW_90;
        break;
    case 180:
        video_enc_ex.video_enc_params.rot_degree = MC_CCW_180;
        break;
    case 270:
        video_enc_ex.video_enc_params.rot_degree = MC_CCW_270;
        break;
    default:
        video_enc_ex.video_enc_params.rot_degree = MC_CCW_0;
        break;
    }
    memset(rc_params, 0x00, sizeof(*rc_params));
    video_enc_ex.codec_id = mr_ctx->testCodec ? MEDIA_CODEC_ID_H264 :
        MEDIA_CODEC_ID_H265;
    rc_params->mode = (mc_video_rate_control_mode_t)mr_ctx->testRCMode;
    video_enc_ex.video_enc_params.mir_direction = MC_DIRECTION_NONE;
    video_enc_ex.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    video_enc_ex.video_enc_params.bitstream_buf_count = 4;
    video_enc_ex.video_enc_params.bitstream_buf_size = 1920*1080*4;
    video_enc_ex.video_enc_params.gop_params.gop_preset_idx = 2;

    switch (rc_params->mode) {
    case MC_AV_RC_MODE_H264CBR:
        rc_params->h264_cbr_params.bit_rate = 4000;
        rc_params->h264_cbr_params.frame_rate = mr_ctx->fps;
        rc_params->h264_cbr_params.intra_period = 30;
        rc_params->h264_cbr_params.intra_qp = 20;
        rc_params->h264_cbr_params.initial_rc_qp = 30;
        rc_params->h264_cbr_params.vbv_buffer_size = 40;
        rc_params->h264_cbr_params.mb_level_rc_enalbe = 1;
        rc_params->h264_cbr_params.hvs_qp_enable = 0;
        break;
    case MC_AV_RC_MODE_H264VBR:
        rc_params->h264_vbr_params.frame_rate = mr_ctx->fps;
        rc_params->h264_vbr_params.intra_period = 30;
        rc_params->h264_vbr_params.intra_qp = 25;
        break;
    case MC_AV_RC_MODE_H264AVBR:
        rc_params->h264_avbr_params.bit_rate = 5000;
        rc_params->h264_avbr_params.frame_rate = mr_ctx->fps;
        rc_params->h264_avbr_params.intra_period = 40;
        rc_params->h264_avbr_params.intra_qp = 25;
        rc_params->h264_avbr_params.initial_rc_qp = 25;
        rc_params->h264_avbr_params.vbv_buffer_size = 10;
        rc_params->h264_avbr_params.mb_level_rc_enalbe = 0;
        rc_params->h264_avbr_params.hvs_qp_enable = 1;
        break;
    case MC_AV_RC_MODE_H264FIXQP:
        rc_params->h264_fixqp_params.frame_rate = mr_ctx->fps;
        rc_params->h264_fixqp_params.intra_period = 30;
        rc_params->h264_fixqp_params.force_qp_I = 20;
        rc_params->h264_fixqp_params.force_qp_P = 30;
        rc_params->h264_fixqp_params.force_qp_B = 30;
        break;
    case MC_AV_RC_MODE_H264QPMAP:
        rc_params->h264_qpmap_params.frame_rate = mr_ctx->fps;
        rc_params->h264_qpmap_params.intra_period = 30;
        qp_count = (((video_enc_ex.video_enc_params.width+0x0f)&~0x0f) >> 4)
            *(((video_enc_ex.video_enc_params.height+0x0f)&~0x0f) >> 4);
        rc_params->h264_qpmap_params.qp_map_array =
            (unsigned char*)malloc(qp_count*sizeof(unsigned char));
        rc_params->h264_qpmap_params.qp_map_array_count = qp_count;
        for (int i=0; i<qp_count; i++) {
            rc_params->h264_qpmap_params.qp_map_array[i] = 20;
        }
        break;
    case MC_AV_RC_MODE_H265CBR:
        rc_params->h265_cbr_params.bit_rate = 6000;
        rc_params->h265_cbr_params.frame_rate = mr_ctx->fps;
        rc_params->h265_cbr_params.intra_period = 20;
        rc_params->h265_cbr_params.intra_qp = 25;
#ifdef J5
        rc_params->h265_cbr_params.initial_rc_qp = 0;
#else
        rc_params->h265_cbr_params.initial_rc_qp = 30;
#endif
        rc_params->h265_cbr_params.vbv_buffer_size = 60;
        rc_params->h265_cbr_params.ctu_level_rc_enalbe = 1;
        rc_params->h265_cbr_params.hvs_qp_enable = 0;
        break;
    case MC_AV_RC_MODE_H265VBR:
        rc_params->h265_vbr_params.frame_rate = mr_ctx->fps;
        rc_params->h265_vbr_params.intra_period = 30;
        rc_params->h265_vbr_params.intra_qp = 25;
        break;
    case MC_AV_RC_MODE_H265AVBR:
        rc_params->h265_avbr_params.bit_rate = 3000;
        rc_params->h265_avbr_params.frame_rate = mr_ctx->fps;
        rc_params->h265_avbr_params.intra_period = 60;
        rc_params->h265_avbr_params.intra_qp = 27;
#ifdef J5
        rc_params->h265_avbr_params.initial_rc_qp = 0;
#else
        rc_params->h265_avbr_params.initial_rc_qp = 32;
#endif
        rc_params->h265_avbr_params.vbv_buffer_size = 300;
        rc_params->h265_avbr_params.ctu_level_rc_enalbe = 0;
        rc_params->h265_avbr_params.hvs_qp_enable = 1;
        break;
    case MC_AV_RC_MODE_H265FIXQP:
        rc_params->h265_fixqp_params.frame_rate = mr_ctx->fps;
        rc_params->h265_fixqp_params.intra_period = 30;
        rc_params->h265_fixqp_params.force_qp_I = 30;
        rc_params->h265_fixqp_params.force_qp_P = 35;
        rc_params->h265_fixqp_params.force_qp_B = 35;
        break;
    case MC_AV_RC_MODE_H265QPMAP:
        rc_params->h265_qpmap_params.frame_rate = mr_ctx->fps;
        rc_params->h265_qpmap_params.intra_period = 30;
#ifdef J5
        qp_count = (((video_enc_ex.video_enc_params.width+0x3f)&~0x3f) >> 6)
            *(((video_enc_ex.video_enc_params.height+0x3f)&~0x3f) >> 6);
#else
        qp_count = (((video_enc_ex.video_enc_params.width+0x3f)&~0x3f) >> 5)
            *(((video_enc_ex.video_enc_params.height+0x3f)&~0x3f) >> 5);
#endif

        rc_params->h265_qpmap_params.qp_map_array =
            (unsigned char*)malloc(qp_count*sizeof(unsigned char));
        rc_params->h265_qpmap_params.qp_map_array_count = qp_count;
        for (int i=0; i<qp_count; i++) {
            rc_params->h265_qpmap_params.qp_map_array[i] = 20;
        }
        break;
    default:
        printf("%s Invalid rate control mode(%d). Should be (%d, %d).\n",
            TAG, rc_params->mode, MC_AV_RC_MODE_NONE,
            MC_AV_RC_MODE_H265QPMAP);
        mr_ret = HB_MEDIA_ERR_INVALID_PARAMS;
        break;
    }
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        return -1;
    }
    mr_ret = hb_mm_mr_set_mr_video_source_ex(recorderCtx, &video_enc_ex);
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

static int32_t check_or_generate_md5(MediaRecorderTestContext *ctx)
{
    int md5Match = 0, wholeFileSize = 0, len = 0, ret = 0;
    uint8_t *md5Buffer = NULL;
    uint8_t *md5ValBuffer = NULL;
    char md5String[MD5_SIZE * 2 + 1] = "";
    char *outputFileName, *inputMd5FileName;
    char outMd5Name[MAX_FILE_PATH] = "";
    char *findstr = NULL;
    EXPECT_NE(ctx, nullptr);
    if (ctx == NULL) {
        return -1;
    }

    outputFileName = ctx->outputFileName;
    inputMd5FileName = ctx->inputMd5FileName;
    if (inputMd5FileName == NULL || outputFileName ==NULL) {
        return -1;
    }
    printf("%s[%d:%ld] OutputFileName = %s\n", TAG, getpid(), gettid(), outputFileName);
    printf("%s[%d:%ld] InputMd5File = %s\n", TAG, getpid(), gettid(), inputMd5FileName);
    ctx->outFile = fopen(outputFileName, "rb");
    EXPECT_NE(ctx->outFile, nullptr);
    if (ctx->outFile == NULL) {
        return -1;
    }

    if (ctx->md5Test == 1) {
        if (inputMd5FileName) {
            ctx->inMd5File = fopen(inputMd5FileName, "rb");
        }
        EXPECT_NE(ctx->inMd5File, nullptr);
        if (ctx->inMd5File == NULL) {
            return -1;
        }
    } else if (ctx->md5Test == 2) {
        len = strlen(G_OUTPUT_PREFIX);
        snprintf(outMd5Name, MAX_FILE_PATH, "%s", G_OUTPUT_PREFIX);
        findstr = strstr(inputMd5FileName, G_DEFAULT_RECORDER_INPUT_SUFFIX);
        snprintf(outMd5Name + len, MAX_FILE_PATH - len, "%s", findstr);
        ctx->outMd5File = fopen(outMd5Name, "wb+");
        EXPECT_NE(ctx->outMd5File, nullptr);
        if (ctx->outMd5File == NULL) {
            return -1;
        }
    }

    if (ctx->md5Test && (ctx->inMd5File || ctx->outMd5File)) {
        fseek(ctx->outFile, 0, SEEK_END);
        wholeFileSize = ftell(ctx->outFile);
        fseek(ctx->outFile, 0, SEEK_SET);
        if (wholeFileSize > 0) {
            md5Buffer = (uint8_t *)malloc(wholeFileSize);
            EXPECT_NE(md5Buffer, nullptr);
        }
        if (md5Buffer == NULL) {
            return -1;
        }
        ret = fread(md5Buffer, wholeFileSize, 1, ctx->outFile);
        if (ret <= 0) {
            printf("%s no output data read.\n", TAG);
        }else if ((ctx->md5Test == 1) && ctx->inMd5File) {
            md5Match = compare_md5_value(MD5_SIZE, ctx->inMd5File,
                md5Buffer, wholeFileSize);
            free(md5Buffer);
            fclose(ctx->inMd5File);
            EXPECT_EQ(md5Match, 1);
            if (md5Match != 1) {
                return -1;
            }
        } else if (ctx->md5Test == 2 && ctx->outMd5File) {
            md5ValBuffer = (uint8_t *)malloc(MD5_SIZE);
            store_md5_value(md5ValBuffer, md5Buffer, wholeFileSize);
            for (int32_t i = 0; i < MD5_SIZE; i++) {
                snprintf(md5String + 2 * i, 3, "%02x", md5ValBuffer[i]);
            }
            md5String[MD5_SIZE * 2] = '\n';
            fwrite(md5String, (MD5_SIZE * 2 + 1), 1, ctx->outMd5File);
            free(md5Buffer);
            free(md5ValBuffer);
            fclose(ctx->outMd5File);
        }
    }
    if (ctx->outFile) {
        fclose(ctx->outFile);
    }
    return ret;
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
#if defined(J5)
    mDefaultVIOTestPatternCfg1 = "vpm_config.json";
    mDefaultVIOTestPatternCfg2 = "vpm_config.json";
    mDefaultVIOCameraCfg1 = "camera_vio_venc_mx_emmc_vpm.json";
    mDefaultVIOCameraCfg2 = "camera_vio_venc_vdec_display_vpm.json";
    mDefaultVIOCameraCfg3 = "vpm_config.json";
    mDefaultCamCfg = "hb_j5dev.json";
    mDefaultCamCfg1 = "camera_vio_venc_mx_emmc_j5dev.json";
    mDefaultCamCfg2 = "camera_vio_venc_vdec_display_j5dev.json";
#elif defined(J6)
    mDefaultVIOTestPatternCfg1 = "vpm_config.json";
    mDefaultVIOTestPatternCfg2 = "vpm_config.json";
    mDefaultVIOCameraCfg1 = "vpm_config.json";
    mDefaultVIOCameraCfg2 = "vpm_config.json";
    mDefaultVIOCameraCfg3 = "vpm_config.json";
    mDefaultCamCfg = "hb_j6dev.json";
    mDefaultCamCfg1 = "hb_j6dev.json";
    mDefaultCamCfg2 = "hb_j6dev.json";
#else
    mDefaultVIOTestPatternCfg1 = "test_pattern_vio_venc_mx_emmc.json";
    mDefaultVIOTestPatternCfg2 = "test_pattern_vio_venc_vdec_display.json";
    mDefaultVIOCameraCfg1 = "camera_vio_venc_mx_emmc.json";
    mDefaultVIOCameraCfg2 = "camera_vio_venc_vdec_display.json";
    mDefaultVIOCameraCfg3 = "camera_vio_vencrotate_vdec_display.json";
    mDefaultCamCfg = "/etc/cam/hb_xj3dev.json";
#endif
    mGlobalWidth = mGlobalUserWidth;
    mGlobalHeight = mGlobalUserHeight;
    mGlobalPixFmt = MC_PIXEL_FORMAT_YUV420P;
    memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
    memset(&mMRTestCtx, 0x00, sizeof(MediaRecorderTestContext));
    mTestTime = mGlobalTestTime;
    mTestCamera = mGlobalCameraOn;
    mTestCameraRotate = mGlobalRotate;
    mTestCodec = mGlobalCodecId;
    mTestMd5 = mGlobalMd5;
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
    const char *mDefaultCamCfg1;
    const char *mDefaultCamCfg2;
    int32_t mGlobalWidth;
    int32_t mGlobalHeight;
    mc_pixel_format_t mGlobalPixFmt;

    media_recorder_context_t mRecorderCtx;
    MediaRecorderTestContext mMRTestCtx;

    int32_t mTestTime;
    int32_t mTestCamera;
    int32_t mTestCameraRotate;
    int32_t mTestCodec;
    int32_t mTestMd5;
};

#ifndef TEST_RECORDER
static int startVIO(MediaRecorderTestContext *mr_ctx) {
    int ret = 0;
    uint32_t fps = 30;
#if defined(J5) || defined(J6)
    int camIndex = 0;
#else
    int camIndex = 1;
#endif
    int pipelineNum = 1;
    int needCamera = 0;

    if (!mr_ctx) {
        return -1;
    }
    printf("%s vio cfg file name %s, \ncam cfg file name %s\n",
        TAG, mr_ctx->vioCfgFileName, mr_ctx->camCFGFileName);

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

    // if (pipelineNum > 0) {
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
    // } else {
    //     printf("%s No test to do!\n", TAG);
    //     if (needCamera) {
    //         hb_cam_deinit(camIndex);
    //     }
    //     hb_vio_deinit();
    //     return -1;
    // }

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

#ifdef J5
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
#else
    mr_ctx->fps = fps;
#endif
    printf("%s Camera fps is %u\n", TAG, mr_ctx->fps);

    return 0;
}

static int stopVIO(MediaRecorderTestContext *mr_ctx) {
#if defined(J5) || defined(J6)
    int camIndex = 0;
#else
    int camIndex = 1;
#endif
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
#endif

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_default_context) {
    // 1. Test default parameters
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);

    // 2. Test NULL parameters
    ASSERT_NE(hb_mm_mr_get_default_context(NULL), 0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_initialize) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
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
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;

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
    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_listener) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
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

    // Test before initialization
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, NULL, 
        0), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        0), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, NULL,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);

    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;

    // Test unchangable params
    mRecorderCtx.output_file_name = NULL;
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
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

    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_mr_video_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);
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

    // Test before initialization
    ASSERT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    ASSERT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);
    EXPECT_EQ(video_enc.codec_id, (int32_t)MEDIA_CODEC_ID_H265);
    EXPECT_EQ(video_enc.rot_degree, (int32_t)MC_CCW_0);
    EXPECT_EQ(video_enc.mir_direction, (int32_t)MC_DIRECTION_NONE);
    EXPECT_EQ(video_enc.frame_rate, (Uint32)30);
    EXPECT_EQ(video_enc.bit_rate, (Uint32)1000);
    EXPECT_EQ(video_enc.intra_period, (int32_t)28);

    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
    // Test NULL params
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(NULL, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    EXPECT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;
    ASSERT_EQ(hb_mm_mr_get_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);
    ASSERT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);
    EXPECT_EQ(video_enc.codec_id, (int32_t)MEDIA_CODEC_ID_H265);
    EXPECT_EQ(video_enc.rot_degree, (int32_t)MC_CCW_0);
    EXPECT_EQ(video_enc.mir_direction, (int32_t)MC_DIRECTION_NONE);
    EXPECT_EQ(video_enc.frame_rate, (Uint32)30);
    EXPECT_EQ(video_enc.bit_rate, (Uint32)1000);
    EXPECT_EQ(video_enc.intra_period, (int32_t)28);
    ASSERT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);

    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_mr_video_source) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
    video_enc.mir_direction = MC_DIRECTION_NONE;
    video_enc.rot_degree = MC_CCW_0;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    mr_ret = hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc);
    EXPECT_EQ(mr_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    if (mr_ret) {
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }

    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
                &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source(&mRecorderCtx, &video_enc),
        (int32_t)0);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_mr_video_source_ex) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    // Setup recorder context
    mr_video_encoder_params_ex_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_ex_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;


    // Test before initialization
    ASSERT_EQ(hb_mm_mr_get_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)0);
    ASSERT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);

    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_get_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)0);
    ASSERT_EQ(video_enc.mr_video_source, (int32_t)MR_VIDEO_SOURCE_CAMERA);

    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_mr_video_source_ex) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    // Setup recorder context
    mr_video_encoder_params_ex_t video_enc;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_ex_t));
    ASSERT_EQ(hb_mm_mr_get_default_context(&mRecorderCtx), 0);
    mRecorderCtx.output_file_name = outputFileName;
    mRecorderCtx.output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    mRecorderCtx.max_file_duration = 0;
    mRecorderCtx.max_file_size = 0;

    // Test before initialization
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    video_enc.codec_id = MEDIA_CODEC_ID_H264;
    ASSERT_EQ(hb_mm_mr_get_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)0);
    video_enc.video_enc_params.rc_params.mode = MC_AV_RC_MODE_H264VBR;
    video_enc.video_enc_params.rc_params.h264_vbr_params.frame_rate = 30;
    video_enc.video_enc_params.rc_params.h264_vbr_params.intra_period = 30;
    mr_ret = hb_mm_mr_set_mr_video_source_ex(&mRecorderCtx, &video_enc);
    EXPECT_EQ(mr_ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    if (mr_ret) {
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }

    // Test after initialization
    mr_ret = hb_mm_mr_initialize(&mRecorderCtx);
    EXPECT_EQ(mr_ret, (int32_t)0);
    if (mr_ret) {
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }

    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
                mMRTestCtx.channel_id), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
                &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_set_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)0);

    video_enc.codec_id = MEDIA_CODEC_ID_H265;
    video_enc.video_enc_params.rc_params.mode = MC_AV_RC_MODE_H265CBR;
    video_enc.video_enc_params.rc_params.h265_cbr_params.bit_rate = 5000;
    video_enc.video_enc_params.rc_params.h265_cbr_params.frame_rate = 30;
    video_enc.video_enc_params.rc_params.h265_cbr_params.intra_period = 30;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)0);

    video_enc.codec_id = MEDIA_CODEC_ID_MJPEG;
    EXPECT_EQ(hb_mm_mr_set_mr_video_source_ex(&mRecorderCtx, &video_enc),
        (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_mr_audio_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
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
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    ASSERT_EQ(audio_enc.mr_audio_source, (int32_t)MR_AUDIO_SOURCE_MIC);
    EXPECT_EQ(audio_enc.codec_id, (int32_t)MEDIA_CODEC_ID_AAC);
    EXPECT_EQ(audio_enc.bit_rate, (int32_t)16000);
    EXPECT_EQ(audio_enc.sample_fmt, (int32_t)MC_AV_SAMPLE_FMT_S16);
    EXPECT_EQ(audio_enc.sample_rate, (int32_t)MC_AV_SAMPLE_RATE_8000);
    EXPECT_EQ(audio_enc.channel_layout, (int32_t)MC_AV_CHANNEL_LAYOUT_MONO);
    EXPECT_EQ(audio_enc.channels, (int32_t)1);

    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
    // Test NULL params
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(NULL, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, NULL), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
    // Test modified instance_index
    int32_t tmp = mRecorderCtx.instance_index;
    mRecorderCtx.instance_index = 20;
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc), (int32_t)HB_MEDIA_ERR_INVALID_INSTANCE);
    mRecorderCtx.instance_index = tmp;
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    ASSERT_EQ(audio_enc.mr_audio_source, (int32_t)MR_AUDIO_SOURCE_MIC);
    EXPECT_EQ(audio_enc.codec_id, (int32_t)MEDIA_CODEC_ID_AAC);
    EXPECT_EQ(audio_enc.bit_rate, (int32_t)16000);
    EXPECT_EQ(audio_enc.sample_fmt, (int32_t)MC_AV_SAMPLE_FMT_S16);
    EXPECT_EQ(audio_enc.sample_rate, (int32_t)MC_AV_SAMPLE_RATE_8000);
    EXPECT_EQ(audio_enc.channel_layout, (int32_t)MC_AV_CHANNEL_LAYOUT_MONO);
    EXPECT_EQ(audio_enc.channels, (int32_t)1);
    ASSERT_EQ(audio_enc.mr_audio_source, (int32_t)MR_AUDIO_SOURCE_MIC);

    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_set_mr_audio_source) {
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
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
    ASSERT_EQ(hb_mm_mr_get_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    audio_enc.bit_rate = 5000; //kbps
    audio_enc.codec_id = MEDIA_CODEC_ID_AAC;
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
    audio_enc.channels = 1;
    ASSERT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
    // Test after initialization
    ASSERT_EQ(hb_mm_mr_initialize(&mRecorderCtx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &ctx), (int32_t)0);
    ASSERT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
    ASSERT_EQ(hb_mm_mr_set_mr_audio_source(&mRecorderCtx, &audio_enc),
        (int32_t)0);

    ASSERT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_configure) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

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
    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_prepare) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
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

    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_start) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mVideoOutputSpecPrefix, outputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    memset(mMRTestCtx.recorderCtx, 0x00, sizeof(mRecorderCtx));
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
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

    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

    EXPECT_EQ(hb_mm_mr_stop(&mRecorderCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_release) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }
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
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);

    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_hb_mm_mr_stop) {
    int mr_ret = 0;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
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

TEST_F(MediaRecorderTest, test_hb_mm_mr_get_state) {
    int mr_ret = 0;
    media_recorder_state_t state = MEDIA_RECORDER_STATE_NONE;
    char outputFileName[256];
    char outputSuffix[MAX_FILE_PATH] = "recorder_test.mp4";
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif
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
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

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
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        return;
    }
    EXPECT_EQ(hb_mm_mr_set_camera(&mRecorderCtx, mMRTestCtx.pipeline,
    mMRTestCtx.channel_id), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

    EXPECT_EQ(hb_mm_mr_set_listener(&mRecorderCtx, media_recorder_event_listener,
        &mMRTestCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_INITIALIZED);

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

    EXPECT_EQ(hb_mm_mr_configure(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_CONFIGURED);
    EXPECT_EQ(hb_mm_mr_prepare(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_PREPARED);
    EXPECT_EQ(hb_mm_mr_start(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_STARTED);
    EXPECT_EQ(hb_mm_mr_release(&mRecorderCtx), (int32_t)0);
    EXPECT_EQ(hb_mm_mr_get_state(&mRecorderCtx, &state), (int32_t)0);
    EXPECT_EQ(state, (int32_t)MEDIA_RECORDER_STATE_UNINITIALIZED);
#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
}

TEST_F(MediaRecorderTest, test_recording_case_video) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "mediaRecorder.mp4";
    char inputMd5FileName[MAX_FILE_PATH_X4];
    char inputMd5Suffix[MAX_FILE_PATH] = "input_recorder_video.md5";
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.fps = 30;
    mMRTestCtx.md5Test = mTestMd5;
    snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s",
        G_MD5_INPUT_PREFIX, inputMd5Suffix);
    snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
        mMRTestCtx.video_output_prefix, outputSuffix);
    mMRTestCtx.outputFileName = outputFileName;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
    ASSERT_EQ(mMRTestCtx.error, 0);

    if (mMRTestCtx.md5Test) {
        mMRTestCtx.inputMd5FileName = inputMd5FileName;
        check_or_generate_md5(&mMRTestCtx);
    }
}

TEST_F(MediaRecorderTest, test_recording_case_video_ex_cbr) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.testRCMode = mTestCodec ? MC_AV_RC_MODE_H264CBR :
        MC_AV_RC_MODE_H265CBR;
    mMRTestCtx.fps = 30;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorderEx(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_video_ex_vbr) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.testRCMode = mTestCodec ? MC_AV_RC_MODE_H264VBR :
        MC_AV_RC_MODE_H265VBR;
    mMRTestCtx.fps = 30;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorderEx(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_video_ex_avbr) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.testRCMode = mTestCodec ? MC_AV_RC_MODE_H264AVBR :
        MC_AV_RC_MODE_H265AVBR;
    mMRTestCtx.fps = 30;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorderEx(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_video_ex_fixqp) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.testRCMode = mTestCodec ? MC_AV_RC_MODE_H264FIXQP :
        MC_AV_RC_MODE_H265FIXQP;
    mMRTestCtx.fps = 30;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorderEx(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, ret);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(MediaRecorderTest, test_recording_case_video_ex_qpmap) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#if defined(J5) || defined(J6)
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg1);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#if defined(J5)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#elif defined(J6)
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V3;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.testRCMode = mTestCodec ? MC_AV_RC_MODE_H264QPMAP :
        MC_AV_RC_MODE_H265QPMAP;
    mMRTestCtx.fps = 30;

#ifndef TEST_RECORDER
    ASSERT_GE(startVIO(&mMRTestCtx), 0);
#endif

    ret = startRecorderEx(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to start recorder(ret=%d).\n", TAG, 0);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.terminate = 1;
        mMRTestCtx.error = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        usleep(10000);
    }

    ret = stopRecorder(&mMRTestCtx);
    if (ret < 0) {
        printf("%s Failed to stop recorder(ret=%d).\n", TAG, 0);
#ifndef TEST_RECORDER
        ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
        mMRTestCtx.error = 1;
    }

#ifndef TEST_RECORDER
    ASSERT_GE(stopVIO(&mMRTestCtx), 0);
#endif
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
#ifdef TEST_RECORDER
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    audio_enc.channels = 1;
#else
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
#endif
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

    // while(!ctx.terminate) {
    //     sleep(1);
    // }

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
#ifdef TEST_RECORDER
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
    audio_enc.channels = 1;
#else
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
#endif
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

    // while(!ctx.terminate) {
    //     sleep(1);
    // }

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
#ifdef TEST_RECORDER
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_enc.sample_rate = MC_AV_SAMPLE_RATE_8000;
	audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	audio_enc.channels = 1;
#else
    audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_U8;
    audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
    audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
    audio_enc.channels = 2;
#endif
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

    // while(!ctx.terminate) {
    //     sleep(1);
    // }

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
