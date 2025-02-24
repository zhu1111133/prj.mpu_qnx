// #include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "hb_media_muxer.h"
#include "include/common.h"
#include "hb_vio_interface.h"
#ifdef ENABLE_DISPLAY
#include "idu/idu_interface.h"
#endif
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */

// #define ENABLE_WRITE_FILE
#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[SmokeTest]"

#define SET_BYTE(_p, _b) \
    *_p++ = (unsigned char)_b;

#define SET_BUFFER(_p, _buf, _len) \
    memcpy(_p, _buf, _len); \
    (_p) += (_len);

using namespace ::testing;

namespace smokeTest {
namespace test {
typedef struct MRCameraBuffer {
    hb_vio_buffer_t buf;
    hb_bool valid;
    hb_s32 src_idx;
} MRCameraBuffer;

typedef struct MediaRecorderTestContext {
    int error;
    int terminate;
    int duration;
    int viodisable;
    uint32_t fps;
    int testCamera;
    int testCameraRotate;
    int testCodec;
    char *vioCfgFileName;
    char *camCFGFileName;
    FILE *fp;
    FILE *encoderfp;
    const char *video_output_prefix;
    const char *video_input_prefix;
    const char *cap_input_prefix;
    // video related
    media_recorder_context_t *recorderCtx;
    char mrOutputFileName[MAX_FILE_PATH_X4];
    media_codec_context_t *encCtx;
    media_codec_context_t *decCtx;
    media_muxer_context_t *muxCtx;
    int pipeline;
    int channel_id;
    int layer_idx;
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
    char mxOutputFileName[MAX_FILE_PATH_X4];

    // Input file decoding
    char decInputFileName[MAX_FILE_PATH_X4];
    AVFormatContext* avContext;
    AVPacket avpacket;
    int32_t videoIndex;
    int32_t seqHeaderSize;
    int32_t eos;
    int32_t firstPacket;

    // capture related
    media_codec_context_t *capEncCtx;
    media_codec_context_t *capDecCtx;
    int cap_pipeline;
    int cap_channel_id;
    int cap_layer_idx;
    MRCameraBuffer *capCamBuf;
    pthread_mutex_t cap_cam_buf_lock;
    pthread_t capture_encoder_thread;
    int cap_encoder_thread_finished;
    pthread_t capture_decoder_thread;
    int cap_decoder_thread_finished;
    pthread_t save_capture_thread;
    int save_capture_thread_finished;
    pthread_t save_deccapture_thread;
    int save_deccapture_thread_finished;
    FILE *saveCapFp;
    FILE *capEncoderfp;
    char encInputFileName[MAX_FILE_PATH];

    // display related
    char dispCfgFileName[MAX_FILE_PATH];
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

int startRecorder(MediaRecorderTestContext *mr_ctx) {
    char outputSuffix[MAX_FILE_PATH] = "_smoke.mp4";
    int mr_ret = 0;
    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    media_recorder_context_t *recorderCtx = NULL;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    recorderCtx = mr_ctx->recorderCtx;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    snprintf(mr_ctx->mrOutputFileName, MAX_FILE_PATH_X4, "%s%s%s",
        mr_ctx->video_output_prefix, mGlobalCodecName[mr_ctx->testCodec],
        outputSuffix);

    recorderCtx->output_file_name = mr_ctx->mrOutputFileName;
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

#ifdef J5
    mr_ret = hb_mm_mr_set_camera_pym(recorderCtx, mr_ctx->pipeline,
                mr_ctx->channel_id, 0);
#else
    mr_ret = hb_mm_mr_set_camera(recorderCtx, mr_ctx->pipeline,
                mr_ctx->channel_id);
#endif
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
    if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
        video_enc.codec_id =  MEDIA_CODEC_ID_H265;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
        video_enc.codec_id =  MEDIA_CODEC_ID_H264;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
            "encoding\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264,
            TEST_CODEC_ID_H265);
        mr_ctx->testCodec = TEST_CODEC_ID_H265;
        video_enc.codec_id =  MEDIA_CODEC_ID_H265;
    }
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

#define DS_TYPE_OFFSET (2U)
#define GS_TYPE_OFFSET (8U)
#define BL_TYPE_OFFSET (13U)
#define MAX_US_LAYER_V1    30
#define MAX_DS_LAYER_V1    24
typedef enum PYM_LAYER_TYPE_S {
    PYM_SRC_DATA = 0,
    PYM_US_DATA,
    PYM_DS0_DATA,//2
    PYM_DS1_DATA,
    PYM_DS2_DATA,
    PYM_DS3_DATA,
    PYM_DS4_DATA,
    PYM_DS5_DATA,//7
    PYM_GS0_DATA,//8
    PYM_GS1_DATA,
    PYM_GS2_DATA,
    PYM_GS3_DATA,
    PYM_GS4_DATA,
    PYM_BL0_DATA,//13
    PYM_BL1_DATA,
    PYM_BL2_DATA,
    PYM_BL3_DATA,
    PYM_BL4_DATA,//17
    PYM_INVAILD_DATA
} PYM_LAYER_TYPE;

static hb_s32 get_vio_data(hb_s32 pipeline, hb_s32 channel_id,
                hb_s32 layer_idx, hb_vio_buffer_t *data) {
    int vio_ret = 0;

    if (channel_id == HB_VIO_PYM_DATA) {
        pym_buffer_t pym_data;
        vio_ret = hb_vio_get_data(pipeline, (VIO_DATA_TYPE_E)channel_id, &pym_data);
        data->img_info = pym_data.pym_img_info;
        if (layer_idx < MAX_DS_LAYER_V1) {
            if (layer_idx % 4 == 0) {
                data->img_addr = pym_data.pym[layer_idx / 4];
            } else {
                data->img_addr =
                    pym_data.pym_roi[layer_idx/4][layer_idx%4 - 1];
            }
        } else if (layer_idx < MAX_US_LAYER_V1) {
            data->img_addr = pym_data.us[layer_idx % 24];
        } else {
            printf("%s Unsupported pym layer type %d.\n", TAG, layer_idx);
            vio_ret = -1;
        }
    } else if (channel_id == HB_VIO_PYM_DATA_V2) {
        pym_buffer_v2_t pym_data2;
        vio_ret = hb_vio_get_data(pipeline, (VIO_DATA_TYPE_E)channel_id, &pym_data2);

        data->img_info = pym_data2.pym_img_info;

        switch (layer_idx) {
            case PYM_SRC_DATA:
                data->img_addr = pym_data2.src_out;
                break;
            case PYM_US_DATA:
                data->img_addr = pym_data2.us_roi;
                break;
            case PYM_DS0_DATA:
            case PYM_DS1_DATA:
            case PYM_DS2_DATA:
            case PYM_DS3_DATA:
            case PYM_DS4_DATA:
            case PYM_DS5_DATA:
                data->img_addr = pym_data2.ds_roi[layer_idx - DS_TYPE_OFFSET];
                break;
            case PYM_GS0_DATA:
            case PYM_GS1_DATA:
            case PYM_GS2_DATA:
            case PYM_GS3_DATA:
            case PYM_GS4_DATA:
                data->img_addr = pym_data2.gs[layer_idx - GS_TYPE_OFFSET];
                break;
            case PYM_BL0_DATA:
            case PYM_BL1_DATA:
            case PYM_BL2_DATA:
            case PYM_BL3_DATA:
            case PYM_BL4_DATA:
                data->img_addr = pym_data2.bl[layer_idx - BL_TYPE_OFFSET];
                break;
            default:
                printf("%s Unsupported pym layer type %d.\n", TAG, layer_idx);
                vio_ret = -1;
                break;
        }
    } else if (channel_id == HB_VIO_PYM_DATA_V3) {
        pym_buffer_v3_t pym_data3;
        vio_ret = hb_vio_get_data(pipeline, (VIO_DATA_TYPE_E)channel_id, &pym_data3);

        data->img_info = pym_data3.pym_img_info;
		data->img_addr = pym_data3.ds_out[layer_idx];
    } else {
        vio_ret = hb_vio_get_data(pipeline, (VIO_DATA_TYPE_E)channel_id, data);
    }

    return vio_ret;
}

static void free_vio_data(hb_s32 pipeline, hb_s32 channel_id, hb_vio_buffer_t *data) {
    if (channel_id == HB_VIO_PYM_DATA) {
        pym_buffer_t tmp_buf;
        memset(&tmp_buf, 0x00, sizeof(tmp_buf));
        tmp_buf.pym_img_info = data->img_info;
        hb_vio_free_pymbuf(pipeline, HB_VIO_PYM_DATA, &tmp_buf);
    } else if (channel_id == HB_VIO_PYM_DATA_V2) {
        pym_buffer_v2_t tmp2_buf;
        memset(&tmp2_buf, 0x00, sizeof(tmp2_buf));
        tmp2_buf.pym_img_info = data->img_info;
        hb_vio_free_pymbuf(pipeline, HB_VIO_PYM_DATA_V2, &tmp2_buf);
    } else if (channel_id == HB_VIO_PYM_DATA_V3) {
		pym_buffer_v3_t tmp3_buf;
		memset(&tmp3_buf, 0x00, sizeof(tmp3_buf));
		tmp3_buf.pym_img_info = data->img_info;
		hb_vio_free_pymbuf(pipeline, HB_VIO_PYM_DATA_V3, &tmp3_buf);
    } else {
        hb_vio_free_ipubuf(pipeline, data);
    }
}

static int startVIO(MediaRecorderTestContext *mr_ctx) {
    int ret = 0;
    uint32_t fps = 0;
#ifdef J5
    int camIndex = 0;
#else
    int camIndex = 1;
#endif
    int pipelineNum = 1;
    int needCamera = 0;

    if (!mr_ctx) {
        return -1;
    }
    printf("%s vio cfg file name %s, cam cfg file name %s\n",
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
#ifdef J5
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
    for (int i = 0; i < pipelineNum; i++) {
        hb_vio_stop_pipeline(i);
    }
    
    if (needCamera) {
        hb_cam_deinit(camIndex);
    }
    hb_vio_deinit();
    return 0;
}

static hb_s32 read_capture_frame(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    int vio_ret = 0;
    uint32_t j, k = 0;
    media_codec_context_t *vcodec_ctx;
    if (!ctx || !ctx->capEncCtx) {
        printf("%s Failed to read video frame.\n", TAG);
        return -1;
    }
    vcodec_ctx = ctx->capEncCtx;

    hb_vio_buffer_t data;
    vio_ret = get_vio_data(ctx->cap_pipeline, ctx->cap_channel_id,
        ctx->cap_layer_idx, &data);
    if (vio_ret < 0) {
        printf("%s Failed to get vio data.\n", TAG);
        return -1;
    }
    media_codec_buffer_t inputBuffer;
    memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_input_buffer(vcodec_ctx, &inputBuffer, 30);
    if (!ret) {
        // Free the encoded camera source buffer
        pthread_mutex_lock(&ctx->cap_cam_buf_lock);
        for (k=0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
            if (ctx->capCamBuf[k].valid &&
                ctx->capCamBuf[k].src_idx == inputBuffer.vframe_buf.src_idx) {
                free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &ctx->capCamBuf[k].buf);
                ctx->capCamBuf[k].valid = 0;
                ctx->capCamBuf[k].src_idx = -1;
                break;
            }
        }
        for (j=0; j < 3; j++) {
            inputBuffer.vframe_buf.vir_ptr[j] = (hb_u8 *)data.img_addr.addr[j];
            inputBuffer.vframe_buf.phy_ptr[j] = data.img_addr.paddr[j];
            inputBuffer.vframe_buf.fd[j] = data.img_info.fd[j];
        }
        inputBuffer.vframe_buf.size = data.img_addr.width*data.img_addr.height*3/2;
    /*
        for (j=0; j < data.img_info.planeCount; j++) {
            inputBuffer.vframe_buf.size += data.img_info.size[j];
        }
    */
        // store the input camera buffer info
        for (k=0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
            if (!ctx->capCamBuf[k].valid) {
                ctx->capCamBuf[k].buf = data;
                ctx->capCamBuf[k].src_idx = inputBuffer.vframe_buf.src_idx;
                ctx->capCamBuf[k].valid = 1;
                break;
            }
        }
        pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
        if (ctx->terminate) {
            printf("%s There is no more input data!\n", TAG);
            inputBuffer.vframe_buf.frame_end = 1;
            ctx->cap_encoder_thread_finished = 1;
        }
        ret = hb_mm_mc_queue_input_buffer(vcodec_ctx, &inputBuffer, -1);
        if (ret) {
            free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &data);
            printf("%s Failed to queue video input frame buffer: %d.\n",
                TAG, ret);
        }
    } else if (ctx->terminate) {
            free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &data);
        ret = 0;
        ctx->cap_encoder_thread_finished = 1;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &data);
        ret = 0;
    } else {
        free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &data);
        printf("%s Failed to dequeue video input frame buffer: %d.\n",
            TAG, ret);
    }
    return ret;
}

static void *capture_encoder_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->cap_encoder_thread_finished) {
        ret = read_capture_frame(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, capture finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->cap_encoder_thread_finished);
    return NULL;
}

static int startCaptureEncoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mc_ret = 0, thread_ret = 0;
    media_codec_context_t *vcodec_ctx;
    mc_video_codec_enc_params_t *enc_params;
    chn_img_info_t info;

    if (!mr_ctx || !mr_ctx->capEncCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
#ifdef ENABLE_WRITE_FILE
    char debugOutputFile[MAX_FILE_PATH_X2];
    snprintf(debugOutputFile, MAX_FILE_PATH_X2, "%s/debugCapture.stream",
        G_OUTPUT_PREFIX);
    mr_ctx->capEncoderfp = fopen(debugOutputFile, "wb");
    if (!mr_ctx->capEncoderfp) {
         printf("%s Failed to open %s.\n", TAG, debugOutputFile);
    }
#endif

    // setup video encoder context
    vcodec_ctx = mr_ctx->capEncCtx;
    enc_params = &vcodec_ctx->video_enc_params;
    memset(&info, 0x00, sizeof(chn_img_info_t));
    VIO_INFO_TYPE_E info_type = HB_VIO_INFO_MAX;
    switch (mr_ctx->cap_channel_id) {
    case HB_VIO_IPU_DS0_DATA:
        info_type = HB_VIO_IPU_DS0_IMG_INFO;
        break;
    case HB_VIO_IPU_DS1_DATA:
        info_type = HB_VIO_IPU_DS1_IMG_INFO;
        break;
    case HB_VIO_IPU_DS2_DATA:
        info_type = HB_VIO_IPU_DS2_IMG_INFO;
        break;
    case HB_VIO_IPU_DS3_DATA:
        info_type = HB_VIO_IPU_DS3_IMG_INFO;
        break;
    case HB_VIO_IPU_DS4_DATA:
        info_type = HB_VIO_IPU_DS4_IMG_INFO;
        break;
    case HB_VIO_IPU_US_DATA:
        info_type = HB_VIO_IPU_US_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA:
        info_type = HB_VIO_PYM_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA_V2:
        info_type = HB_VIO_PYM_V2_IMG_INFO;
        break;
    default:
        break;
    }
    if (info_type == HB_VIO_INFO_MAX) {
        printf("%s Invalid camera information.\n", TAG);
        return -1;
    }
    if (mr_ctx->cap_channel_id == HB_VIO_PYM_DATA ||
        mr_ctx->cap_channel_id == HB_VIO_PYM_DATA_V2) {
        chn_img_info_t pym_info[HB_VIO_PYM_MAX_LAYER];
        memset(pym_info, 0x00, sizeof(pym_info));
        mc_ret = hb_vio_get_param(mr_ctx->cap_pipeline, info_type, &pym_info);
        info = pym_info[mr_ctx->layer_idx];
    } else {
        mc_ret = hb_vio_get_param(mr_ctx->cap_pipeline, info_type, &info);
    }
    if (mc_ret) {
        printf("%s Failed to get camera information.\n", TAG);
        return -1;
    }
    if (info.buf_count <= 0 || info.format != HB_YUV420SP) {
        printf("%s Invalid IPU buffer count or format.\n", TAG);
        return -1;
    }
    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_JPEG;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. "
            "Using %d to do encoding.\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG,
            TEST_CODEC_ID_MJPEG);
        mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    }
    vcodec_ctx->encoder = 1;
    enc_params->width = info.width;
    enc_params->height = info.height;
    enc_params->pix_fmt = (info.format == HB_YUV420SP)
                            ? MC_PIXEL_FORMAT_NV12 : MC_PIXEL_FORMAT_YUV420P;
    enc_params->frame_buf_count = info.buf_count;
    enc_params->external_frame_buf = 1;
    enc_params->bitstream_buf_count = 5;
    switch(mr_ctx->testCameraRotate) {
    case 0:
        enc_params->rot_degree = MC_CCW_0;
        break;
    case 90:
        enc_params->rot_degree = MC_CCW_90;
        break;
    case 180:
        enc_params->rot_degree = MC_CCW_180;
        break;
    case 270:
        enc_params->rot_degree = MC_CCW_270;
        break;
    default:
        enc_params->rot_degree = MC_CCW_0;
        break;
    }

    if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
        enc_params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
        mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
        if (mc_ret) {
            printf("%s Failed to get rate control config.\n", TAG);
            return -1;
        }
    }

    // Allocate camera information buffer
    mr_ctx->capCamBuf = (MRCameraBuffer *)malloc(
        vcodec_ctx->video_enc_params.frame_buf_count
        *sizeof(MRCameraBuffer));
    if (!mr_ctx->capCamBuf) {
        printf("%s Failed to allocate camera buffer!\n", TAG);
        return -1;
    }
    memset(mr_ctx->capCamBuf, 0x00,
        vcodec_ctx->video_enc_params.frame_buf_count
        *sizeof(MRCameraBuffer));
    pthread_mutex_init(&mr_ctx->cap_cam_buf_lock, NULL);

    // initialize media codec
    mc_ret = hb_mm_mc_initialize(vcodec_ctx);
    if (mc_ret) {
        return -1;
    }

    mc_ret = hb_mm_mc_configure(vcodec_ctx);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    mc_ret = hb_mm_mc_start(vcodec_ctx, &startup_params);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->capture_encoder_thread, NULL,
            capture_encoder_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mc_stop(vcodec_ctx);
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    return 0;
}

static int stopCaptureEncoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->capEncCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->capture_encoder_thread) {
        if ((ret = pthread_join(mr_ctx->capture_encoder_thread, &status)) == 0) {
            mr_ctx->capture_encoder_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    hb_mm_mc_stop(mr_ctx->capEncCtx);

    ret = hb_mm_mc_release(mr_ctx->capEncCtx);

    if (mr_ctx->capCamBuf) {
        free(mr_ctx->capCamBuf);
    }
    pthread_mutex_destroy(&mr_ctx->cap_cam_buf_lock);
#ifdef ENABLE_WRITE_FILE
    if (mr_ctx->capEncoderfp)
        fclose(mr_ctx->capEncoderfp);
#endif
    return ret;
}

static hb_s32 save_capture_stream(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    media_codec_context_t *capEncCtx;
    if (!ctx || !ctx->capEncCtx) {
        printf("%s Failed to read video stream.\n", TAG);
        return -1;
    }
    capEncCtx = ctx->capEncCtx;

    media_codec_buffer_t streamBuffer;
    memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(capEncCtx,
                &streamBuffer, NULL, 30);
    if (!ret) {
        if (ctx->testCodec == TEST_CODEC_ID_MJPEG &&
            ctx->saveCapFp) {
            fwrite(streamBuffer.vstream_buf.vir_ptr,
                streamBuffer.vstream_buf.size, 1, ctx->saveCapFp);
        } else {
            static int64_t frameIdx = 0;
            FILE *fp = NULL;
            char outputFileName[MAX_FILE_PATH_X4];
            char outputSuffix[MAX_FILE_PATH] = ".jpg";
            snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s_smoke%ld%s",
                ctx->video_output_prefix, mGlobalCodecName[ctx->testCodec],
                frameIdx++, outputSuffix);
            fp = fopen(outputFileName, "wb");
            if (!fp) {
                printf("%s Failed to open %s.\n", TAG, outputFileName);
            } else {
                fwrite(streamBuffer.vstream_buf.vir_ptr,
                    streamBuffer.vstream_buf.size, 1, fp);
                fclose(fp);
            }
        }

        ret = hb_mm_mc_queue_output_buffer(capEncCtx, &streamBuffer, -1);
        if (ret) {
            printf("%s Failed to queue video output stream: %d.\n",
                TAG, ret);
        }
        pthread_mutex_lock(&ctx->cap_cam_buf_lock);
        for (uint32_t k=0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
            if (ctx->capCamBuf[k].valid &&
                ctx->capCamBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
                free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &(ctx->capCamBuf[k].buf));
                ctx->capCamBuf[k].valid = 0;
                ctx->capCamBuf[k].src_idx = -1;
                break;
            }
        }
        pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
        if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
            printf("%s There is no more input data!\n", TAG);
            streamBuffer.vframe_buf.frame_end = 1;
            ctx->save_capture_thread_finished = 1;
        }
    } else if (ctx->terminate) {
        ctx->save_capture_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    if (ctx->save_capture_thread_finished) {
        pthread_mutex_lock(&ctx->cap_cam_buf_lock);
        for (uint32_t k=0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
            if (ctx->capCamBuf[k].valid) {
                free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &(ctx->capCamBuf[k].buf));
                ctx->capCamBuf[k].valid = 0;
                ctx->capCamBuf[k].src_idx = -1;
            }
        }
        pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
    }

    return ret;
}

static void *save_capture_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->save_capture_thread_finished) {
        ret = save_capture_stream(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->save_capture_thread_finished);
    return NULL;
}

static int startSaveCapture(MediaRecorderTestContext *mr_ctx) {
    hb_s32 thread_ret = 0;
    char outputFileName[MAX_FILE_PATH_X4];

    if (!mr_ctx || !mr_ctx->capEncCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        char outputSuffix[MAX_FILE_PATH] = "_smoke.mjpeg";
        snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s",
        mr_ctx->video_output_prefix, mGlobalCodecName[mr_ctx->testCodec],
            outputSuffix);
        mr_ctx->saveCapFp = fopen(outputFileName, "wb");
        if (!mr_ctx->saveCapFp) {
            printf("%s Failed to open %s.\n", TAG, outputFileName);
            return -1;
        }
    }
    if ((thread_ret =
        pthread_create(&mr_ctx->save_capture_thread, NULL,
            save_capture_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        return -1;
    }

    return 0;
}

static int stopSaveCapture(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->capEncCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->save_capture_thread) {
        if ((ret = pthread_join(mr_ctx->save_capture_thread, &status)) == 0) {
            mr_ctx->save_capture_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        if (mr_ctx->saveCapFp) {
            fclose(mr_ctx->saveCapFp);
        }
    }
    return ret;
}

static hb_s32 read_capture_stream(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0, ret2 = 0;
    media_codec_context_t *capEncCtx;
    media_codec_context_t *capDecCtx;
    int readDone = 0;
    if (!ctx || !ctx->capEncCtx || !ctx->capDecCtx) {
        printf("%s Failed to read video stream.\n", TAG);
        return -1;
    }
    capEncCtx = ctx->capEncCtx;
    capDecCtx = ctx->capDecCtx;

    media_codec_buffer_t streamBuffer;
    memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(capEncCtx,
                &streamBuffer, NULL, 30);
    if (!ret) {
        media_codec_buffer_t inputBuffer;
        memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
        while (!ret && !readDone &&
            !ctx->terminate && !ctx->cap_decoder_thread_finished) {
            ret = hb_mm_mc_dequeue_input_buffer(capDecCtx, &inputBuffer, 30);
            if (!ret) {
#ifdef ENABLE_WRITE_FILE
                if (ctx->capEncoderfp) {
                    fwrite(streamBuffer.vstream_buf.vir_ptr,
                        streamBuffer.vstream_buf.size, 1, ctx->capEncoderfp);
                }
#endif
                memcpy(inputBuffer.vstream_buf.vir_ptr,
                    streamBuffer.vstream_buf.vir_ptr, streamBuffer.vstream_buf.size);
                inputBuffer.vstream_buf.size = streamBuffer.vstream_buf.size;
                ret = hb_mm_mc_queue_output_buffer(capEncCtx, &streamBuffer, -1);
                if (ret) {
                    printf("%s Failed to queue video output stream: %d.\n",
                        TAG, ret);
                }

                pthread_mutex_lock(&ctx->cap_cam_buf_lock);
                for (uint32_t k=0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
                    if (ctx->capCamBuf[k].valid &&
                        ctx->capCamBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
                        free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &(ctx->capCamBuf[k].buf));
                        ctx->capCamBuf[k].valid = 0;
                        ctx->capCamBuf[k].src_idx = -1;
                        break;
                    }
                }
                pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
                if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
                    printf("%s There is no more input data!\n", TAG);
                    inputBuffer.vframe_buf.frame_end = 1;
                    ctx->cap_decoder_thread_finished = 1;
                }
                ret2 = hb_mm_mc_queue_input_buffer(capDecCtx, &inputBuffer, -1);
                if (ret2) {
                    printf("%s Failed to queue video input stream buffer: %d.\n",
                        TAG, ret2);
                }
                readDone = 1;
            } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                ret = 0;
            } else {
                printf("%s Failed to dequeue video input stream buffer: %d.\n",
                    TAG, ret);
                readDone = 1;
            }
        }
    } else if (ctx->terminate) {
        ctx->cap_decoder_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    if (ctx->cap_decoder_thread_finished) {
        pthread_mutex_lock(&ctx->cap_cam_buf_lock);
        for (uint32_t k=0; k < capEncCtx->video_enc_params.frame_buf_count; k++) {
            if (ctx->capCamBuf[k].valid) {
                free_vio_data(ctx->cap_pipeline, ctx->cap_channel_id, &(ctx->capCamBuf[k].buf));
                ctx->capCamBuf[k].valid = 0;
                ctx->capCamBuf[k].src_idx = -1;
            }
        }
        pthread_mutex_unlock(&ctx->cap_cam_buf_lock);
    }

    return ret ? ret : ret2;
}

static void *capture_decoder_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->cap_decoder_thread_finished) {
        ret = read_capture_stream(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->cap_decoder_thread_finished);
    return NULL;
}

static int startCaptureDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mc_ret = 0, thread_ret = 0;
    media_codec_context_t *vcodec_ctx;
    mc_video_codec_dec_params_t *dec_params;
    chn_img_info_t info;

    if (!mr_ctx || !mr_ctx->capDecCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    vcodec_ctx = mr_ctx->capDecCtx;
    dec_params = &vcodec_ctx->video_dec_params;

    memset(&info, 0x00, sizeof(chn_img_info_t));
    VIO_INFO_TYPE_E info_type = HB_VIO_INFO_MAX;
    switch (mr_ctx->cap_channel_id) {
    case HB_VIO_IPU_DS0_DATA:
        info_type = HB_VIO_IPU_DS0_IMG_INFO;
        break;
    case HB_VIO_IPU_DS1_DATA:
        info_type = HB_VIO_IPU_DS1_IMG_INFO;
        break;
    case HB_VIO_IPU_DS2_DATA:
        info_type = HB_VIO_IPU_DS2_IMG_INFO;
        break;
    case HB_VIO_IPU_DS3_DATA:
        info_type = HB_VIO_IPU_DS3_IMG_INFO;
        break;
    case HB_VIO_IPU_DS4_DATA:
        info_type = HB_VIO_IPU_DS4_IMG_INFO;
        break;
    case HB_VIO_IPU_US_DATA:
        info_type = HB_VIO_IPU_US_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA_V2:
        info_type = HB_VIO_PYM_V2_IMG_INFO;
        break;
    default:
        break;
    }
    if (info_type == HB_VIO_INFO_MAX) {
        printf("%s Invalid camera information.\n", TAG);
        return -1;
    }

    if (hb_vio_get_param(mr_ctx->cap_pipeline, info_type, &info)) {
        printf("%s Failed to get camera information.\n", TAG);
        return -1;
    }
    if (info.buf_count <= 0 || info.format != HB_YUV420SP) {
        printf("%s Invalid IPU buffer count or format.\n", TAG);
        return -1;
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_JPEG;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. "
            "Using %d to do decoding.\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG,
            TEST_CODEC_ID_MJPEG);
        mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    }
    vcodec_ctx->encoder = 0;
    dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
    dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    dec_params->bitstream_buf_count = 5;
    dec_params->frame_buf_count = 5;
    dec_params->bitstream_buf_size =
        (info.width*info.height*3/2 + 0x3ff)&~0x3ff;
    if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
        dec_params->mjpeg_dec_config.rot_degree = MC_CCW_0;
        dec_params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
    } else {
        dec_params->jpeg_dec_config.frame_crop_enable = 0;
        dec_params->jpeg_dec_config.rot_degree = MC_CCW_0;
        dec_params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
    }

    // initialize media codec
    mc_ret = hb_mm_mc_initialize(vcodec_ctx);
    if (mc_ret) {
        return -1;
    }

    mc_ret = hb_mm_mc_configure(vcodec_ctx);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    mc_ret = hb_mm_mc_start(vcodec_ctx, NULL);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->capture_decoder_thread, NULL,
            capture_decoder_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mc_stop(vcodec_ctx);
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    return 0;
}

static int stopCaptureDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->capDecCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->capture_decoder_thread) {
        if ((ret = pthread_join(mr_ctx->capture_decoder_thread, &status)) == 0) {
            mr_ctx->capture_decoder_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    hb_mm_mc_stop(mr_ctx->capDecCtx);

    ret = hb_mm_mc_release(mr_ctx->capDecCtx);

    return ret;
}

static hb_s32 save_capture_frame(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    media_codec_context_t *capDecCtx;
    if (!ctx || !ctx->capDecCtx) {
        printf("%s Failed to read video frame.\n", TAG);
        return -1;
    }
    capDecCtx = ctx->capDecCtx;

    media_codec_buffer_t frameBuffer;
    memset(&frameBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(capDecCtx,
                &frameBuffer, NULL, 30);
    if (!ret) {
        if (ctx->testCodec == TEST_CODEC_ID_MJPEG &&
            ctx->saveCapFp) {
            fwrite(frameBuffer.vframe_buf.vir_ptr[0],
                frameBuffer.vframe_buf.size, 1, ctx->saveCapFp);
        } else {
            static int64_t frameIdx = 0;
            FILE *fp = NULL;
            char outputFileName[MAX_FILE_PATH_X4];
            char outputSuffix[MAX_FILE_PATH] = ".yuv";
            snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s_smoke%ld%s",
                ctx->video_output_prefix, mGlobalCodecName[ctx->testCodec],
                frameIdx++, outputSuffix);
            fp = fopen(outputFileName, "wb");
            if (!fp) {
                printf("%s Failed to open %s.\n", TAG, outputFileName);
            } else {
                fwrite(frameBuffer.vframe_buf.vir_ptr[0],
                    frameBuffer.vframe_buf.size, 1, fp);
                fclose(fp);
            }
        }

        ret = hb_mm_mc_queue_output_buffer(capDecCtx, &frameBuffer, -1);
        if (ret) {
            printf("%s Failed to queue video output frame: %d.\n",
                TAG, ret);
        }

        if (ctx->terminate || frameBuffer.vframe_buf.frame_end) {
            printf("%s There is no more input data!\n", TAG);
            frameBuffer.vframe_buf.frame_end = 1;
            ctx->save_deccapture_thread_finished = 1;
        }
    } else if (ctx->terminate) {
        ctx->save_deccapture_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    return ret;
}

static void *save_deccapture_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->save_deccapture_thread_finished) {
        ret = save_capture_frame(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->save_deccapture_thread_finished);
    return NULL;
}

int startSaveDecCapture(MediaRecorderTestContext *mr_ctx) {
    hb_s32 thread_ret = 0;
    char outputFileName[MAX_FILE_PATH_X4];

    if (!mr_ctx || !mr_ctx->capEncCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        char outputSuffix[MAX_FILE_PATH] = "_smoke.mjpeg";
        snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s",
        mr_ctx->video_output_prefix, mGlobalCodecName[mr_ctx->testCodec],
            outputSuffix);
        mr_ctx->saveCapFp = fopen(outputFileName, "wb");
        if (!mr_ctx->saveCapFp) {
            printf("%s Failed to open %s.\n", TAG, outputFileName);
            return -1;
        }
    }
    if ((thread_ret =
        pthread_create(&mr_ctx->save_deccapture_thread, NULL,
            save_deccapture_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        return -1;
    }

    return 0;
}

int stopSaveDecCapture(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->capDecCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->save_deccapture_thread) {
        if ((ret = pthread_join(mr_ctx->save_deccapture_thread, &status)) == 0) {
            mr_ctx->save_deccapture_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        if (mr_ctx->saveCapFp) {
            fclose(mr_ctx->saveCapFp);
        }
    }
    return ret;
}


static hb_s32 read_video_frame(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    int vio_ret = 0;
    uint32_t j, k = 0;
    media_codec_context_t *vcodec_ctx;
    if (!ctx || !ctx->encCtx) {
        printf("%s Failed to read video frame.\n", TAG);
        return -1;
    }
    vcodec_ctx = ctx->encCtx;

    hb_vio_buffer_t data;
    vio_ret = get_vio_data(ctx->pipeline, ctx->channel_id, ctx->layer_idx, &data);
    if (vio_ret < 0) {
        printf("%s Failed to get vio data.\n", TAG);
        return -1;
    }

    media_codec_buffer_t inputBuffer;
    memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_input_buffer(vcodec_ctx, &inputBuffer, 30);
    if (!ret) {
        // Free the encoded camera source buffer
        pthread_mutex_lock(&ctx->cam_buf_lock);
        for (k=0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
            if (ctx->camBuf[k].valid &&
                ctx->camBuf[k].src_idx == inputBuffer.vframe_buf.src_idx) {
                free_vio_data(ctx->pipeline, ctx->channel_id, &ctx->camBuf[k].buf);
                ctx->camBuf[k].valid = 0;
                ctx->camBuf[k].src_idx = -1;
                break;
            }
        }
        for (j=0; j < 3; j++) {
            inputBuffer.vframe_buf.vir_ptr[j] = (hb_u8 *)data.img_addr.addr[j];
            inputBuffer.vframe_buf.phy_ptr[j] = data.img_addr.paddr[j];
            inputBuffer.vframe_buf.fd[j] = data.img_info.fd[j];
        }
        inputBuffer.vframe_buf.size = 0;
        for (j=0; j < data.img_info.planeCount; j++) {
            inputBuffer.vframe_buf.size += data.img_info.size[j];
        }
        // store the input camera buffer info
        for (k=0; k < vcodec_ctx->video_enc_params.frame_buf_count; k++) {
            if (!ctx->camBuf[k].valid) {
                ctx->camBuf[k].buf = data;
                ctx->camBuf[k].src_idx = inputBuffer.vframe_buf.src_idx;
                ctx->camBuf[k].valid = 1;
                break;
            }
        }
        pthread_mutex_unlock(&ctx->cam_buf_lock);
        if (ctx->terminate) {
            printf("%s There is no more input data!\n", TAG);
            inputBuffer.vframe_buf.frame_end = 1;
            ctx->encoder_thread_finished = 1;
        }
        ret = hb_mm_mc_queue_input_buffer(vcodec_ctx, &inputBuffer, -1);
        if (ret) {
            free_vio_data(ctx->pipeline, ctx->channel_id, &data);
            printf("%s Failed to queue video input frame buffer: %d.\n",
                TAG, ret);
        }
    } else if (ctx->terminate) {
        free_vio_data(ctx->pipeline, ctx->channel_id, &data);
        ret = 0;
        ctx->encoder_thread_finished = 1;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        free_vio_data(ctx->pipeline, ctx->channel_id, &data);
        ret = 0;
    } else {
        free_vio_data(ctx->pipeline, ctx->channel_id, &data);
        printf("%s Failed to dequeue video input frame buffer: %d.\n",
            TAG, ret);
    }
    return ret;
}

static void *video_encoder_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->encoder_thread_finished) {
        ret = read_video_frame(ctx);
        if (ret && !ctx->terminate) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->encoder_thread_finished);
    return NULL;
}

static int startEncoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mc_ret = 0, thread_ret = 0;
    media_codec_context_t *vcodec_ctx;
    mc_video_codec_enc_params_t *enc_params;
    chn_img_info_t info;

    if (!mr_ctx || !mr_ctx->encCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
#ifdef ENABLE_WRITE_FILE
    char debugOutputFile[MAX_FILE_PATH_X2];
    snprintf(debugOutputFile, MAX_FILE_PATH_X2, "%s/debug.stream",
        G_OUTPUT_PREFIX);
    mr_ctx->encoderfp = fopen(debugOutputFile, "wb");
    if (!mr_ctx->encoderfp) {
         printf("%s Failed to open %s.\n", TAG, debugOutputFile);
    }
#endif

    // setup video encoder context
    vcodec_ctx = mr_ctx->encCtx;
    enc_params = &vcodec_ctx->video_enc_params;
    memset(&info, 0x00, sizeof(chn_img_info_t));
    VIO_INFO_TYPE_E info_type = HB_VIO_INFO_MAX;
    switch (mr_ctx->channel_id) {
    case HB_VIO_IPU_DS0_DATA:
        info_type = HB_VIO_IPU_DS0_IMG_INFO;
        break;
    case HB_VIO_IPU_DS1_DATA:
        info_type = HB_VIO_IPU_DS1_IMG_INFO;
        break;
    case HB_VIO_IPU_DS2_DATA:
        info_type = HB_VIO_IPU_DS2_IMG_INFO;
        break;
    case HB_VIO_IPU_DS3_DATA:
        info_type = HB_VIO_IPU_DS3_IMG_INFO;
        break;
    case HB_VIO_IPU_DS4_DATA:
        info_type = HB_VIO_IPU_DS4_IMG_INFO;
        break;
    case HB_VIO_IPU_US_DATA:
        info_type = HB_VIO_IPU_US_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA:
        info_type = HB_VIO_PYM_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA_V2:
        info_type = HB_VIO_PYM_V2_IMG_INFO;
        break;
    default:
        break;
    }
    if (info_type == HB_VIO_INFO_MAX) {
        printf("%s Invalid camera information.\n", TAG);
        return -1;
    }

    if (mr_ctx->channel_id == HB_VIO_PYM_DATA ||
        mr_ctx->channel_id == HB_VIO_PYM_DATA_V2) {
        chn_img_info_t pym_info[HB_VIO_PYM_MAX_LAYER];
        memset(pym_info, 0x00, sizeof(pym_info));
        mc_ret = hb_vio_get_param(mr_ctx->pipeline, info_type, &pym_info);
        info = pym_info[mr_ctx->layer_idx];
    } else {
        mc_ret = hb_vio_get_param(mr_ctx->pipeline, info_type, &info);
    }
    if (mc_ret) {
        printf("%s Failed to get camera information.\n", TAG);
        return -1;
    }
    if (info.buf_count <= 0 || info.format != HB_YUV420SP) {
        printf("%s Invalid IPU buffer count or format.\n", TAG);
        return -1;
    }
    if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H264;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
            "encoding\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264,
            TEST_CODEC_ID_H265);
        mr_ctx->testCodec = TEST_CODEC_ID_H265;
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
    }
    vcodec_ctx->encoder = 1;
    enc_params->width = info.width;
    enc_params->height = info.height;
    enc_params->pix_fmt = (info.format == HB_YUV420SP)
                            ? MC_PIXEL_FORMAT_NV12 : MC_PIXEL_FORMAT_YUV420P;
    enc_params->frame_buf_count = info.buf_count;
    enc_params->external_frame_buf = 1;
    enc_params->bitstream_buf_count = 5;
    switch(mr_ctx->testCameraRotate) {
    case 0:
        enc_params->rot_degree = MC_CCW_0;
        break;
    case 90:
        enc_params->rot_degree = MC_CCW_90;
        break;
    case 180:
        enc_params->rot_degree = MC_CCW_180;
        break;
    case 270:
        enc_params->rot_degree = MC_CCW_270;
        break;
    default:
        enc_params->rot_degree = MC_CCW_0;
        break;
    }

    if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H264) {
        enc_params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
        if (!mc_ret) {
            enc_params->rc_params.h264_cbr_params.bit_rate = 5000;
            enc_params->rc_params.h264_cbr_params.frame_rate =
                mr_ctx->fps;
            enc_params->rc_params.h264_cbr_params.intra_period = 30;
            enc_params->gop_params.decoding_refresh_type = 2;
            enc_params->gop_params.gop_preset_idx = 2;
            enc_params->mir_direction = MC_DIRECTION_NONE;
            enc_params->frame_cropping_flag = 0;
        }
    } else { // MEDIA_CODEC_ID_H265
        enc_params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
        mc_ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
        if (!mc_ret) {
            enc_params->rc_params.h265_cbr_params.bit_rate = 5000;
            enc_params->rc_params.h265_cbr_params.frame_rate =
                mr_ctx->fps;
            enc_params->rc_params.h265_cbr_params.intra_period = 30;
            enc_params->gop_params.decoding_refresh_type = 2;
            enc_params->gop_params.gop_preset_idx = 2;
            enc_params->mir_direction = MC_DIRECTION_NONE;
            enc_params->frame_cropping_flag = 0;
        }
    }

    if (mc_ret) {
        printf("%s Failed to setup video encoder context.\n", TAG);
        return -1;
    }

    // Allocate camera information buffer
    mr_ctx->camBuf = (MRCameraBuffer *)malloc(
        vcodec_ctx->video_enc_params.frame_buf_count
        *sizeof(MRCameraBuffer));
    if (!mr_ctx->camBuf) {
        printf("%s Failed to allocate camera buffer!\n", TAG);
        return -1;
    }
    memset(mr_ctx->camBuf, 0x00,
        vcodec_ctx->video_enc_params.frame_buf_count
        *sizeof(MRCameraBuffer));
    pthread_mutex_init(&mr_ctx->cam_buf_lock, NULL);

    // initialize media codec
    mc_ret = hb_mm_mc_initialize(vcodec_ctx);
    if (mc_ret) {
        return -1;
    }

    mc_ret = hb_mm_mc_configure(vcodec_ctx);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    mc_ret = hb_mm_mc_start(vcodec_ctx, &startup_params);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->video_encoder_thread, NULL,
            video_encoder_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mc_stop(vcodec_ctx);
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    return 0;
}

static int stopEncoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->encCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->video_encoder_thread) {
        if ((ret = pthread_join(mr_ctx->video_encoder_thread, &status)) == 0) {
            mr_ctx->video_encoder_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    hb_mm_mc_stop(mr_ctx->encCtx);

    ret = hb_mm_mc_release(mr_ctx->encCtx);

    if (mr_ctx->camBuf) {
        free(mr_ctx->camBuf);
    }
    pthread_mutex_destroy(&mr_ctx->cam_buf_lock);
#ifdef ENABLE_WRITE_FILE
    if (mr_ctx->encoderfp)
        fclose(mr_ctx->encoderfp);
#endif
    return ret;
}

static hb_s32 read_video_stream(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0, ret2 = 0;
    media_codec_context_t *encCtx;
    media_codec_context_t *decCtx;
    int readDone = 0;
    if (!ctx || !ctx->encCtx || !ctx->decCtx) {
        printf("%s Failed to read video stream.\n", TAG);
        return -1;
    }
    encCtx = ctx->encCtx;
    decCtx = ctx->decCtx;

    media_codec_buffer_t streamBuffer;
    memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(encCtx,
                &streamBuffer, NULL, 30);
    if (!ret) {
        media_codec_buffer_t inputBuffer;
        memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
        while (!ret && !readDone &&
            !ctx->terminate && !ctx->decoder_thread_finished) {
            ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 30);
            if (!ret) {
#ifdef ENABLE_WRITE_FILE
                if (ctx->encoderfp) {
                    fwrite(streamBuffer.vstream_buf.vir_ptr,
                        streamBuffer.vstream_buf.size, 1, ctx->encoderfp);
                }
#endif
                memcpy(inputBuffer.vstream_buf.vir_ptr,
                    streamBuffer.vstream_buf.vir_ptr, streamBuffer.vstream_buf.size);
                inputBuffer.vstream_buf.size = streamBuffer.vstream_buf.size;
                ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
                if (ret) {
                    printf("%s Failed to queue video output stream: %d.\n",
                        TAG, ret);
                }
                pthread_mutex_lock(&ctx->cam_buf_lock);
                for (uint32_t k=0; k < encCtx->video_enc_params.frame_buf_count; k++) {
                    if (ctx->camBuf[k].valid &&
                        ctx->camBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
                        free_vio_data(ctx->pipeline, ctx->channel_id, &(ctx->camBuf[k].buf));
                        ctx->camBuf[k].valid = 0;
                        ctx->camBuf[k].src_idx = -1;
                        break;
                    }
                }
                pthread_mutex_unlock(&ctx->cam_buf_lock);
                if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
                    printf("%s There is no more input data!\n", TAG);
                    inputBuffer.vframe_buf.frame_end = 1;
                    ctx->decoder_thread_finished = 1;
                }
                ret2 = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, -1);
                if (ret2) {
                    printf("%s Failed to queue video input stream buffer: %d.\n",
                        TAG, ret2);
                }
                readDone = 1;
            } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                ret = 0;
            } else {
                printf("%s Failed to dequeue video input stream buffer: %d.\n",
                    TAG, ret);
                readDone = 1;
            }
        }
    } else if (ctx->terminate) {
        ctx->decoder_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    if (ctx->decoder_thread_finished) {
        pthread_mutex_lock(&ctx->cam_buf_lock);
        for (uint32_t k=0; k < encCtx->video_enc_params.frame_buf_count; k++) {
            if (ctx->camBuf[k].valid) {
                free_vio_data(ctx->pipeline, ctx->channel_id, &(ctx->camBuf[k].buf));
                ctx->camBuf[k].valid = 0;
                ctx->camBuf[k].src_idx = -1;
            }
        }
        pthread_mutex_unlock(&ctx->cam_buf_lock);
    }

    return ret ? ret : ret2;
}

static void *video_decoder_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->decoder_thread_finished) {
        ret = read_video_stream(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->decoder_thread_finished);
    return NULL;
}

static int startDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mc_ret = 0, thread_ret = 0;
    media_codec_context_t *vcodec_ctx;
    mc_video_codec_dec_params_t *dec_params;
    chn_img_info_t info;

    if (!mr_ctx || !mr_ctx->decCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    vcodec_ctx = mr_ctx->decCtx;
    dec_params = &vcodec_ctx->video_dec_params;

    memset(&info, 0x00, sizeof(chn_img_info_t));
    VIO_INFO_TYPE_E info_type = HB_VIO_INFO_MAX;
    switch (mr_ctx->channel_id) {
    case HB_VIO_IPU_DS0_DATA:
        info_type = HB_VIO_IPU_DS0_IMG_INFO;
        break;
    case HB_VIO_IPU_DS1_DATA:
        info_type = HB_VIO_IPU_DS1_IMG_INFO;
        break;
    case HB_VIO_IPU_DS2_DATA:
        info_type = HB_VIO_IPU_DS2_IMG_INFO;
        break;
    case HB_VIO_IPU_DS3_DATA:
        info_type = HB_VIO_IPU_DS3_IMG_INFO;
        break;
    case HB_VIO_IPU_DS4_DATA:
        info_type = HB_VIO_IPU_DS4_IMG_INFO;
        break;
    case HB_VIO_IPU_US_DATA:
        info_type = HB_VIO_IPU_US_IMG_INFO;
        break;
    case HB_VIO_PYM_DATA_V2:
        info_type = HB_VIO_PYM_V2_IMG_INFO;
        break;
    default:
        break;
    }
    if (info_type == HB_VIO_INFO_MAX) {
        printf("%s Invalid camera information.\n", TAG);
        return -1;
    }
    if (hb_vio_get_param(mr_ctx->pipeline, info_type, &info)) {
        printf("%s Failed to get camera information.\n", TAG);
        return -1;
    }
    if (info.buf_count <= 0 || info.format != HB_YUV420SP) {
        printf("%s Invalid IPU buffer count or format.\n", TAG);
        return -1;
    }

    if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H264;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
            "encoding\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264,
            TEST_CODEC_ID_H265);
        mr_ctx->testCodec = TEST_CODEC_ID_H265;
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
    }
    vcodec_ctx->encoder = 0;
    dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
    dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    dec_params->bitstream_buf_size =
        (((info.width)+0x1f)&~0x1f) * (((info.height)+0x1f)&~0x1f) * 1.5;
    dec_params->bitstream_buf_count = 6;
    dec_params->frame_buf_count = 6;
    if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
        dec_params->h265_dec_config.bandwidth_Opt = 1;
        dec_params->h265_dec_config.reorder_enable = 1;
        dec_params->h265_dec_config.skip_mode = 0;
        dec_params->h265_dec_config.cra_as_bla = 0;
        dec_params->h265_dec_config.dec_temporal_id_mode = 0;
        dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
    } else {
        dec_params->h264_dec_config.bandwidth_Opt = 1;
        dec_params->h264_dec_config.reorder_enable = 1;
        dec_params->h264_dec_config.skip_mode = 0;
    }

    // initialize media codec
    mc_ret = hb_mm_mc_initialize(vcodec_ctx);
    if (mc_ret) {
        return -1;
    }

    mc_ret = hb_mm_mc_configure(vcodec_ctx);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    mc_ret = hb_mm_mc_start(vcodec_ctx, NULL);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->video_decoder_thread, NULL,
            video_decoder_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mc_stop(vcodec_ctx);
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    return 0;
}

static int stopDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->decCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->video_decoder_thread) {
        if ((ret = pthread_join(mr_ctx->video_decoder_thread, &status)) == 0) {
            mr_ctx->video_decoder_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    hb_mm_mc_stop(mr_ctx->decCtx);

    ret = hb_mm_mc_release(mr_ctx->decCtx);

    return ret;
}

static hb_s32 display_video_frame(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    media_codec_context_t *decCtx;
    if (!ctx || (!ctx->decCtx && !ctx->capDecCtx)) {
        printf("%s Failed to display video frame.\n", TAG);
        return -1;
    }

    if (ctx->decCtx) {
        decCtx = ctx->decCtx;
    } else if (ctx->capDecCtx) {
        decCtx = ctx->capDecCtx;
    } else {
        printf("%s No ctx to display.\n", TAG);
        return -1;
    }
    media_codec_buffer_t frameBuffer;
    memset(&frameBuffer, 0x00, sizeof(media_codec_buffer_t));
    media_codec_output_buffer_info_t outputInfo;
    memset(&outputInfo, 0x00, sizeof(media_codec_output_buffer_info_t));
    ret = hb_mm_mc_dequeue_output_buffer(decCtx,
                &frameBuffer, &outputInfo, 30);
    if (!ret) {
#ifdef ENABLE_DISPLAY
        /* display */
        hb_disp_set_video_bufaddr(frameBuffer.vframe_buf.vir_ptr[0],
            frameBuffer.vframe_buf.vir_ptr[1], NULL, NULL);
        usleep(1000000/ctx->fps);
        if (hb_disp_get_display_done() != 1) {
            printf("%s Warning:display isn't finished!\n", TAG);
        }
#endif
#ifdef ENABLE_WRITE_FILE
        if (ctx->fp) {
            fwrite(frameBuffer.vframe_buf.vir_ptr[0], 1,
                frameBuffer.vframe_buf.size, ctx->fp);
        }
#endif

        if (ctx->terminate || frameBuffer.vframe_buf.frame_end) {
            printf("%s There is no more output data!\n", TAG);
            ctx->display_thread_finished = 1;
        }
        ret = hb_mm_mc_queue_output_buffer(decCtx, &frameBuffer, -1);
        if (ret) {
            printf("%s Failed to queue video output frame: %d.\n",
                TAG, ret);
        }
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output frame buffer: %d.\n",
            TAG, ret);
    }
    if (ctx->terminate) {
        ctx->display_thread_finished = 1;
    }
    return ret;
}

static void *video_display_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->display_thread_finished) {
        ret = display_video_frame(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->display_thread_finished);
    return NULL;
}

static int startDisplay(MediaRecorderTestContext *mr_ctx) {
    hb_s32 thread_ret = 0;

    printf("%s Display cfg file name %s\n", TAG, mr_ctx->dispCfgFileName);

#ifdef ENABLE_DISPLAY
    int ret = 0;
    ret = hb_disp_init_dev_cfg(0, mr_ctx->dispCfgFileName);
    if (ret < 0) {
        printf("%s Failed to init system display.\n", TAG);
        return -1;
    }

    ret = hb_disp_start();
    if (ret < 0) {
        hb_disp_close();
        printf("%s Failed to start system display.\n", TAG);
        return -1;
    }

    ret = hb_disp_layer_off(2);
    if (ret < 0) {
        hb_disp_close();
        printf("%s Failed to turn off graphic layer.\n", TAG);
        return -1;
    }

#endif

#ifdef ENABLE_WRITE_FILE
    char debugOutputFile[MAX_FILE_PATH_X2];
    snprintf(debugOutputFile, MAX_FILE_PATH_X2, "%s/debug.yuv",
        G_OUTPUT_PREFIX);
    mr_ctx->fp = fopen(debugOutputFile, "wb");
    if (!mr_ctx->fp) {
        printf("%s Failed to open %s.\n", TAG, debugOutputFile);
    }
#endif

    if ((thread_ret =
        pthread_create(&mr_ctx->video_display_thread, NULL,
            video_display_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        return -1;
    }

    return 0;
}

static int stopDisplay(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->video_display_thread) {
        if ((ret = pthread_join(mr_ctx->video_display_thread, &status)) == 0) {
            mr_ctx->video_display_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }
#ifdef ENABLE_DISPLAY
    hb_disp_stop();
    hb_disp_close();
#endif
#ifdef ENABLE_WRITE_FILE
    if (mr_ctx->fp)
        fclose(mr_ctx->fp);
#endif

    return 0;
}

static hb_s32 read_video_mux_stream(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0;
    media_codec_context_t *encCtx;
    mx_stream_t mxStream;
    if (!ctx || !ctx->encCtx || !ctx->muxCtx) {
        printf("%s Failed to read video stream.\n", TAG);
        return -1;
    }
    encCtx = ctx->encCtx;

    media_codec_buffer_t streamBuffer;
    media_codec_output_buffer_info_t info;
    memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(encCtx,
                &streamBuffer, &info, 30);
    if (!ret) {
        memset(&mxStream, 0x00, sizeof(mx_stream_t));
        mxStream.is_audio = 0;
        mxStream.vir_ptr = streamBuffer.vstream_buf.vir_ptr;
        mxStream.phy_ptr = streamBuffer.vstream_buf.phy_ptr;
        mxStream.size = streamBuffer.vstream_buf.size;
        mxStream.pts = streamBuffer.vstream_buf.pts;
        mxStream.is_key_frame =
            (info.video_stream_info.nalu_type == MC_H264_NALU_TYPE_I ||
            info.video_stream_info.nalu_type == MC_H265_NALU_TYPE_I) ? 1 : 0;
        hb_mm_mx_write_stream(ctx->muxCtx, &mxStream);

        ret = hb_mm_mc_queue_output_buffer(encCtx, &streamBuffer, -1);
        if (ret) {
            printf("%s Failed to queue video output stream: %d.\n",
                TAG, ret);
        }
		pthread_mutex_lock(&ctx->cam_buf_lock);
		for (uint32_t k=0; k < encCtx->video_enc_params.frame_buf_count; k++) {
			if (ctx->camBuf[k].valid &&
				ctx->camBuf[k].src_idx == streamBuffer.vstream_buf.src_idx) {
				free_vio_data(ctx->pipeline, ctx->channel_id, &(ctx->camBuf[k].buf));
				ctx->camBuf[k].valid = 0;
				ctx->camBuf[k].src_idx = -1;
				break;
			}
		}
		pthread_mutex_unlock(&ctx->cam_buf_lock);
		if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
			printf("%s There is no more input data!\n", TAG);
			ctx->muxer_thread_finished = 1;
		}

    } else if (ctx->terminate) {
        ctx->muxer_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    if (ctx->muxer_thread_finished) {
        pthread_mutex_lock(&ctx->cam_buf_lock);
        for (uint32_t k=0; k < encCtx->video_enc_params.frame_buf_count; k++) {
            if (ctx->camBuf[k].valid) {
                free_vio_data(ctx->pipeline, ctx->channel_id, &(ctx->camBuf[k].buf));
                ctx->camBuf[k].valid = 0;
                ctx->camBuf[k].src_idx = -1;
            }
        }
        pthread_mutex_unlock(&ctx->cam_buf_lock);
    }

    return ret;
}

static void *video_muxer_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->muxer_thread_finished) {
        ret = read_video_mux_stream(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->muxer_thread_finished);
    return NULL;
}

static int startMuxer(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mx_ret = 0, thread_ret = 0;
    char outputSuffix[MAX_FILE_PATH] = "_mux_smoke.mp4";
    media_muxer_context_t *vmuxer_ctx;
    mx_stream_params_t videoStream;

    if (!mr_ctx || !mr_ctx->muxCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    vmuxer_ctx = mr_ctx->muxCtx;
    memset(vmuxer_ctx, 0x00, sizeof(media_muxer_context_t));
    mx_ret = hb_mm_mx_get_default_context(vmuxer_ctx);
    if (mx_ret != 0) {
        printf("%s Failed to get default muxer information.\n", TAG);
        return -1;
    }
    snprintf(mr_ctx->mxOutputFileName, MAX_FILE_PATH_X4, "%s%s%s",
        mr_ctx->video_output_prefix, mGlobalCodecName[mr_ctx->testCodec],
        outputSuffix);
    vmuxer_ctx->output_file_name = mr_ctx->mxOutputFileName;

    memset(&videoStream, 0x00, sizeof(mx_stream_params_t));
    if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
        videoStream.codec_id = MEDIA_CODEC_ID_H264;
        videoStream.video_params.bit_rate =
            mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.bit_rate;
        videoStream.video_params.frame_rate =
            mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.frame_rate;
        videoStream.video_params.intra_period =
            mr_ctx->encCtx->video_enc_params.rc_params.h264_cbr_params.intra_period;
    } else {
        if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
            videoStream.codec_id = MEDIA_CODEC_ID_H265;
            videoStream.video_params.bit_rate =
                mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.bit_rate;
            videoStream.video_params.frame_rate =
                mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.frame_rate;
            videoStream.video_params.intra_period =
                mr_ctx->encCtx->video_enc_params.rc_params.h265_cbr_params.intra_period;
        } else {
            printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
                "encoding\n", TAG,
                mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264,
                TEST_CODEC_ID_H265);
            mr_ctx->testCodec = TEST_CODEC_ID_H265;
            videoStream.codec_id =  MEDIA_CODEC_ID_H265;
        }
    }

    videoStream.video_params.pix_fmt = mr_ctx->encCtx->video_enc_params.pix_fmt;
    videoStream.video_params.width = mr_ctx->encCtx->video_enc_params.width;
    videoStream.video_params.height = mr_ctx->encCtx->video_enc_params.height;
    videoStream.numerator = 1;
    videoStream.denominator = 90000;

    // initialize media codec
    mx_ret = hb_mm_mx_initialize(vmuxer_ctx);
    if (mx_ret) {
        return -1;
    }

    mx_ret = hb_mm_mx_add_stream(vmuxer_ctx, &videoStream);
    if (mx_ret) {
        return -1;
    }

    mx_ret = hb_mm_mx_start(vmuxer_ctx);
    if (mx_ret) {
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->video_muxer_thread, NULL,
            video_muxer_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mx_stop(vmuxer_ctx);
        return -1;
    }

    return 0;
}

static int stopMuxer(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->muxCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->video_muxer_thread) {
        if ((ret = pthread_join(mr_ctx->video_muxer_thread, &status)) == 0) {
            mr_ctx->video_muxer_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    ret = hb_mm_mx_stop(mr_ctx->muxCtx);

    return ret;
}

static int build_dec_seq_header(uint8_t *        pbHeader,
    const media_codec_id_t codStd, const AVStream* st, int* sizelength)
{
    AVCodecParameters* avc = st->codecpar;

    uint8_t* pbMetaData = avc->extradata;
    int nMetaData = avc->extradata_size;
    uint8_t* p =    pbMetaData;
    uint8_t *a =    p + 4 - ((long) p & 3);
    uint8_t* t =    pbHeader;
    int         size;
    int         sps, pps, i, nal;

    if (!pbHeader || !pbMetaData || !sizelength) {
        return 0;
    }
    size = 0;
    *sizelength = 4; // default size length(in bytes) = 4
    if (codStd == MEDIA_CODEC_ID_H264) {
        if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
            // check mov/mo4 file format stream
            p += 4;
            *sizelength = (*p++ & 0x3) + 1;
            sps = (*p & 0x1f); // Number of sps
            p++;
            for (i = 0; i < sps; i++) {
                nal = (*p << 8) + *(p + 1) + 2;
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x01);
                SET_BUFFER(t, p+2, nal-2);
                p += nal;
                size += (nal - 2 + 4); // 4 => length of start code to be inserted
            }

            pps = *(p++); // number of pps
            for (i = 0; i < pps; i++)
            {
                nal = (*p << 8) + *(p + 1) + 2;
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x01);
                SET_BUFFER(t, p+2, nal-2);
                p += nal;
                size += (nal - 2 + 4); // 4 => length of start code to be inserted
            }
        }
        else if(nMetaData > 3 && pbMetaData) {
            size = -1;// return to meaning of invalid stream data;
            for (; p < a; p++) {
                if (p[0] == 0 && p[1] == 0 && p[2] == 1)  {
                    // find startcode
                    size = avc->extradata_size;
                    if (0x00 == pbMetaData[size-1]) {
                        size-=1;
                    }
                    SET_BUFFER(pbHeader, pbMetaData, size);
                    break;
                }
            }
        }
    } else if (codStd == MEDIA_CODEC_ID_H265) {
        if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
            static const int8_t nalu_header[4] = { 0, 0, 0, 1 };
            int numOfArrays = 0;
            uint16_t numNalus = 0;
            uint16_t nalUnitLength = 0;
            uint32_t offset = 0;

            p += 21;
            *sizelength = (*p++ & 0x3) + 1;
            numOfArrays = *p++;

            while(numOfArrays--) {
                p++;   // NAL type
                numNalus = (*p << 8) + *(p + 1);
                p+=2;
                for(i = 0;i < numNalus;i++)
                {
                    nalUnitLength = (*p << 8) + *(p + 1);
                    p+=2;
                    //if(i == 0)
                    {
                        memcpy(pbHeader + offset, nalu_header, 4);
                        offset += 4;
                        memcpy(pbHeader + offset, p, nalUnitLength);
                        offset += nalUnitLength;
                    }
                    p += nalUnitLength;
                }
            }

            size = offset;
        } else if(nMetaData > 3) {
            size = -1;// return to meaning of invalid stream data;

            for (; p < a; p++)
            {
                if (p[0] == 0 && p[1] == 0 && p[2] == 1) // find startcode
                {
                    size = avc->extradata_size;
                    SET_BUFFER(pbHeader, pbMetaData, size);
                    break;
                }
            }
        }
    } else {
        SET_BUFFER(pbHeader, pbMetaData, nMetaData);
        size = nMetaData;
    }

    return size;
}

static int read_video_stream_from_file(MediaRecorderTestContext *ctx) {
	int ret = 0;
	media_codec_context_t *decCtx;
	uint8_t *seqHeader = NULL;
	media_codec_buffer_t inputBuffer;
	if (!ctx || !ctx->decCtx || !ctx->avContext) {
		printf("%s Failed to read video stream from file.\n", TAG);
		return -1;
	}
	decCtx = ctx->decCtx;
	memset(&inputBuffer, 0x00, sizeof(inputBuffer));

	ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 30);

	if (!ret) {
		if (!ctx->avpacket.size) {
			ret = av_read_frame(ctx->avContext, &ctx->avpacket);
		}
		if (ret < 0) {
			if (ret == AVERROR_EOF || ctx->avContext->pb->eof_reached == 1) {
				printf("%s There is no more input data!\n", TAG);
			} else {
				printf("%s Failed to av_read_frame error(0x%08x)\n",
					TAG, ret);
			}
			inputBuffer.vstream_buf.stream_end = 1;
			inputBuffer.vstream_buf.size = 0;
			ctx->eos = 1;
			ret = 0;
		} else {
			if (ctx->firstPacket != 0) {
				AVCodecParameters* codec;
				int retSize = 0;
				int headerSize = 0;
				codec = ctx->avContext->streams[ctx->videoIndex]->codecpar;
				headerSize = codec->extradata_size + 1024;
				seqHeader = (uint8_t*)malloc(headerSize);
				if (seqHeader == NULL) {
					printf("%s Failed to mallock seqHeader\n", TAG);
					ret = -1;
					ctx->eos = 1;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					return ret;
				}
				memset((void*)seqHeader, 0x00, headerSize);
				ctx->seqHeaderSize = build_dec_seq_header(seqHeader,
					ctx->decCtx->codec_id,
					ctx->avContext->streams[ctx->videoIndex], &retSize);
				if (ctx->seqHeaderSize < 0) {
					ret = -1;
					ctx->eos = 1;
					free(seqHeader);
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
					return ret;
				}
				ctx->firstPacket = 0;
			}
			if ((ctx->avpacket.size <= (int)inputBuffer.vstream_buf.size)
				&& (ctx->seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
				int bufSize = 0;
				if (ctx->seqHeaderSize && seqHeader != NULL) {
					memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
						seqHeader, ctx->seqHeaderSize);
					bufSize = ctx->seqHeaderSize;
					free(seqHeader);
					seqHeader = NULL;
				} else {
					int offset = 0;
					if (ctx->seqHeaderSize != 0 &&
						strstr(ctx->avContext->iformat->name, "mp4") != NULL) {
						if (ctx->avpacket.size > ctx->seqHeaderSize) {
							offset = ctx->seqHeaderSize - 1;
						}
						ctx->seqHeaderSize = 0;
					}
					memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
						ctx->avpacket.data + offset, ctx->avpacket.size - offset);
					if (strstr(ctx->avContext->iformat->name, "mp4") != NULL) {
							inputBuffer.vstream_buf.vir_ptr[0] = 0x00;
							inputBuffer.vstream_buf.vir_ptr[1] = 0x00;
							inputBuffer.vstream_buf.vir_ptr[2] = 0x00;
							inputBuffer.vstream_buf.vir_ptr[3] = 0x01;
					}
					bufSize = ctx->avpacket.size;
					av_packet_unref(&ctx->avpacket);
					ctx->avpacket.size = 0;
				}
				inputBuffer.vstream_buf.size = bufSize;
			} else {
				printf("%s The stream buffer is too small!\n", TAG);
				ret = -1;
				ctx->eos = 1;
				free(seqHeader);
				seqHeader = NULL;
				av_packet_unref(&ctx->avpacket);
				ctx->avpacket.size = 0;
				return ret;
			}
		}
		ret = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, 100);
	}

	if (ret != 0 && ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		char info[256];
		hb_mm_strerror(ret, info, 256);
		printf("%s dequeue input buffer fail.(%s)\n", TAG, info);
		if (ctx->avpacket.size != 0) {
			av_packet_unref(&ctx->avpacket);
			ctx->avpacket.size = 0;
		}
	} else if(ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	}

    if (seqHeader != NULL) {
        free(seqHeader);
    }

	return ret;
}

static void *file_video_decoder_thread(void *arg) {
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->eos && ctx->terminate != 1) {
		ret = read_video_stream_from_file(ctx);
		if (ret) {
			printf("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(50000);
	}

	printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate,
		ctx->eos);
	return NULL;
}

int startFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0, thread_ret = 0;
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1080_normal";
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	int pic_width, pic_height;

	if (!mr_ctx || !mr_ctx->decCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}
	vcodec_ctx = mr_ctx->decCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	if (mr_ctx->testCodec == TEST_CODEC_ID_H265) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_H264) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H264;
	} else {
		printf("%s Invalid codec id(%d). Should be [%d, %d]. Using %d to do "
			"encoding\n", TAG,
			mr_ctx->testCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_H264,
			TEST_CODEC_ID_H265);
		mr_ctx->testCodec = TEST_CODEC_ID_H265;
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_H265;
	}

	snprintf(mr_ctx->decInputFileName, MAX_FILE_PATH_X4, "%s%s.%s",
		mr_ctx->video_input_prefix, inputSuffix,
		mGlobalCodecName[mr_ctx->testCodec]);

	printf("%s Decode file name %s\n", TAG, mr_ctx->decInputFileName);

	ret = avformat_open_input(&mr_ctx->avContext, mr_ctx->decInputFileName, 0, 0);
	if (ret != 0) {
		printf("%s Failed to do avformat_open_input.\n", TAG);
		return -1;
	}
	ret = avformat_find_stream_info(mr_ctx->avContext, 0);
	if (ret != 0) {
		printf("%s Failed to do avformat_find_stream_info.\n", TAG);
		return -1;
	}
	mr_ctx->videoIndex = av_find_best_stream(mr_ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	if (mr_ctx->videoIndex < 0) {
		printf("%s Invalid video index %d.\n", TAG, mr_ctx->videoIndex);
		return -1;
	}

	av_init_packet(&mr_ctx->avpacket);
	mr_ctx->eos = 0;
	mr_ctx->seqHeaderSize = 0;
	mr_ctx->firstPacket = 1;

	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	pic_width = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->width;
	pic_height = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->height;
	dec_params->bitstream_buf_size =
		((pic_width+0x1f)&~0x1f) * ((pic_height+0x1f)&~0x1f) * 1.5;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_H265) {
		dec_params->h265_dec_config.bandwidth_Opt = 1;
		dec_params->h265_dec_config.reorder_enable = 1;
		dec_params->h265_dec_config.skip_mode = 0;
		dec_params->h265_dec_config.cra_as_bla = 0;
		dec_params->h265_dec_config.dec_temporal_id_mode = 0;
		dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
	} else {
		dec_params->h264_dec_config.bandwidth_Opt = 1;
		dec_params->h264_dec_config.reorder_enable = 1;
		dec_params->h264_dec_config.skip_mode = 0;
	}

	// initialize media codec
	ret = hb_mm_mc_initialize(vcodec_ctx);
	if (ret) {
		return -1;
	}

	ret = hb_mm_mc_configure(vcodec_ctx);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	if ((thread_ret =
		pthread_create(&mr_ctx->video_decoder_thread, NULL,
			file_video_decoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->decCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->video_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->video_decoder_thread, &status)) == 0) {
			mr_ctx->video_decoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->decCtx);

	ret = hb_mm_mc_release(mr_ctx->decCtx);

	return ret;
}

static int read_capture_frame_from_file(MediaRecorderTestContext *ctx) {
	int ret = 0;
	FILE *inFile;
	media_codec_context_t *capEncCtx;
	media_codec_buffer_t encinputBuffer;
	hb_u8 *input_virY;
	hb_u8 *input_virCb;
	int lumaSize;
	int chromaSize;
	if (!ctx || !ctx->capEncCtx) {
		printf("%s Failed to read video frame from file.\n", TAG);
		return -1;
	}
	capEncCtx = ctx->capEncCtx;

	if (!ctx->eos) {
		/* process input stream */
		memset(&encinputBuffer, 0, sizeof(media_codec_buffer_t));
		/* dequeue input buffer */
		ret = hb_mm_mc_dequeue_input_buffer(capEncCtx, &encinputBuffer, 3000);

		if (!ret) {
			lumaSize = capEncCtx->video_enc_params.width * capEncCtx->video_enc_params.height;
			chromaSize = lumaSize/2;
			input_virY = (&encinputBuffer)->vframe_buf.vir_ptr[0];
			input_virCb = (&encinputBuffer)->vframe_buf.vir_ptr[1];
			inFile = fopen(ctx->encInputFileName, "rb");
			EXPECT_NE(inFile, nullptr);
			if (inFile == NULL) {
				return -1;
			}
			ret = fread(input_virY, lumaSize, 1, inFile);
			ret = fread(input_virCb, chromaSize, 1, inFile);
			fclose(inFile);
			if (ret <= 0) {
				printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
					TAG, getpid(), gettid(), ret);
				encinputBuffer.vframe_buf.size = 0;
				encinputBuffer.vframe_buf.frame_end = TRUE;
				ctx->cap_encoder_thread_finished = 1;
				ctx->eos = 1;
			}

			ret = hb_mm_mc_queue_input_buffer(capEncCtx, &encinputBuffer, 100);
		} else {
			printf("%s[%d:%ld] Dequeue input buffer failed, ret = 0x%x.\n", TAG, getpid(), gettid(), ret);
			if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
				ret = 0;
			}
		}
	}
	return ret;
}

static void *file_capture_encoder_thread(void *arg) {
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->eos && ctx->terminate != 1) {
		ret = read_capture_frame_from_file(ctx);
		if (ret) {
			printf("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(50000);
	}

	printf("%s Exit %s(ret=%d, stopping=%d, capture finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate, ctx->eos);
	return NULL;
}

int startCapFileEncoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0, thread_ret = 0;
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1080_nv12.yuv";
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_enc_params_t *enc_params;

	if (!mr_ctx || !mr_ctx->capEncCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}

	vcodec_ctx = mr_ctx->capEncCtx;
	enc_params = &vcodec_ctx->video_enc_params;

	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_JPEG;
	} else {
		printf("%s Invalid codec id(%d). Should be [%d, %d]. "
			"Using %d to do encoding.\n", TAG,
			mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG,
			TEST_CODEC_ID_MJPEG);
		mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
	}

	snprintf(mr_ctx->encInputFileName, MAX_FILE_PATH, "%s%s",
		mr_ctx->cap_input_prefix, inputSuffix);

	printf("%s Encode file name %s\n", TAG, mr_ctx->encInputFileName);

	vcodec_ctx->encoder = 1;
	enc_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	enc_params->width = 1920;
	enc_params->height = 1080;
	enc_params->bitstream_buf_count = 5;
	enc_params->frame_buf_count = 5;
	enc_params->rot_degree = MC_CCW_0;
	enc_params->mir_direction = MC_DIRECTION_NONE;
	enc_params->frame_cropping_flag = FALSE;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		enc_params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(vcodec_ctx, &enc_params->rc_params);
		if (ret) {
			return -1;
		}
	} else {
	}

	if (vcodec_ctx->encoder == TRUE) {
		printf("%s[%d:%ld] Thread use %s buffer mode, %d rc mode\n", TAG, getpid(), gettid(),
			vcodec_ctx->video_enc_params.external_frame_buf ?
			"external" : "internal",
			vcodec_ctx->video_enc_params.rc_params.mode);
	}

	mr_ctx->eos = 0;

	ret = hb_mm_mc_initialize(vcodec_ctx);
	if (ret) {
		return -1;
	}

	printf("%s[%d:%ld] configure encoder\n", TAG, getpid(), gettid());

	ret = hb_mm_mc_configure(vcodec_ctx);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	printf("%s[%d:%ld] start encoder\n", TAG, getpid(), gettid());

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(vcodec_ctx, &startup_params);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
	}
	if (ret) {
		return -1;
	}

	if ((thread_ret = pthread_create(&mr_ctx->capture_encoder_thread, NULL,
			file_capture_encoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopCapFileEncoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->capEncCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->capture_encoder_thread) {
		if ((ret = pthread_join(mr_ctx->capture_encoder_thread, &status)) == 0) {
			mr_ctx->capture_encoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->capEncCtx);

	ret = hb_mm_mc_release(mr_ctx->capEncCtx);

	return ret;
}


static int read_capture_stream_from_file(MediaRecorderTestContext *ctx) {
	int ret = 0;
	media_codec_context_t *capDecCtx;
	media_codec_buffer_t inputBuffer;
	if (!ctx || !ctx->capDecCtx || !ctx->avContext) {
		printf("%s Failed to read video stream from file.\n", TAG);
		return -1;
	}
	capDecCtx = ctx->capDecCtx;
	memset(&inputBuffer, 0x00, sizeof(inputBuffer));

	ret = hb_mm_mc_dequeue_input_buffer(capDecCtx, &inputBuffer, 30);

	if (!ret) {
		if (!ctx->avpacket.size) {
			ret = av_read_frame(ctx->avContext, &ctx->avpacket);
		}
		if (ret < 0) {
			if (ret == AVERROR_EOF) {
				printf("%s There is no more input data!\n", TAG);
			} else {
				printf("%s Failed to av_read_frame error(0x%08x)\n",
					TAG, ret);
			}
			inputBuffer.vstream_buf.stream_end = 1;
			inputBuffer.vstream_buf.size = 0;
			ctx->eos = 1;
			ret = 0;
		} else {
			if (ctx->avpacket.size <= (int)inputBuffer.vstream_buf.size) {
				memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
					ctx->avpacket.data, ctx->avpacket.size);
				inputBuffer.vstream_buf.size = ctx->avpacket.size;
				av_packet_unref(&ctx->avpacket);
				ctx->avpacket.size = 0;
			} else {
				printf("%s The stream buffer is too small!\n", TAG);
				ret = -1;
				ctx->eos = 1;
				av_packet_unref(&ctx->avpacket);
				ctx->avpacket.size = 0;
				return ret;
			}
		}
		ret = hb_mm_mc_queue_input_buffer(capDecCtx, &inputBuffer, 100);
	}

	if (ret != 0 && ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		char info[256];
		hb_mm_strerror(ret, info, 256);
		printf("%s dequeue input buffer fail.(%s)\n", TAG, info);
		if (ctx->avpacket.size != 0) {
			av_packet_unref(&ctx->avpacket);
			ctx->avpacket.size = 0;
		}
	} else if(ret == (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	}
	return ret;
}

static void *file_capture_decoder_thread(void *arg) {
	int ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	while (!ret && !ctx->eos && ctx->terminate != 1) {
		ret = read_capture_stream_from_file(ctx);
		if (ret) {
			printf("%s %s happens error!\n", TAG, __FUNCTION__);
			ctx->error = 1;
			ctx->terminate = 1;
			break;
		}
		usleep(50000);
	}

	printf("%s Exit %s(ret=%d, stopping=%d, capture finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate, ctx->eos);
	return NULL;
}


int startCapFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	int ret = 0, thread_ret = 0;
	char inputSuffix[MAX_FILE_PATH] = "input_1920x1080_normal";
	media_codec_context_t *vcodec_ctx;
	mc_video_codec_dec_params_t *dec_params;
	int pic_width, pic_height;

	if (!mr_ctx || !mr_ctx->capDecCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}

	vcodec_ctx = mr_ctx->capDecCtx;
	dec_params = &vcodec_ctx->video_dec_params;

	if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
	} else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_JPEG;
	} else {
		printf("%s Invalid codec id(%d). Should be [%d, %d]. "
			"Using %d to do decoding.\n", TAG,
			mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG,
			TEST_CODEC_ID_MJPEG);
		mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
		vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
	}

	snprintf(mr_ctx->decInputFileName, MAX_FILE_PATH_X4, "%s%s.%s",
		mr_ctx->cap_input_prefix, inputSuffix,
		mGlobalCodecName[mr_ctx->testCodec]);

	printf("%s Decode file name %s\n", TAG, mr_ctx->decInputFileName);

	ret = avformat_open_input(&mr_ctx->avContext, mr_ctx->decInputFileName, 0, 0);
	if (ret != 0) {
		printf("%s Failed to do avformat_open_input.\n", TAG);
		return -1;
	}
	ret = avformat_find_stream_info(mr_ctx->avContext, 0);
	if (ret != 0) {
		printf("%s Failed to do avformat_find_stream_info.\n", TAG);
		return -1;
	}
	mr_ctx->videoIndex = av_find_best_stream(mr_ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	if (mr_ctx->videoIndex < 0) {
		printf("%s Invalid video index %d.\n", TAG, mr_ctx->videoIndex);
		return -1;
	}

	av_init_packet(&mr_ctx->avpacket);
	mr_ctx->eos = 0;

	vcodec_ctx->encoder = 0;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	pic_width = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->width;
	pic_height = mr_ctx->avContext->streams[mr_ctx->videoIndex]->codecpar->height;
	dec_params->bitstream_buf_size =
		(pic_width*pic_height*3/2 + 0x3ff)&~0x3ff;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
		dec_params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		dec_params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	} else {
		dec_params->jpeg_dec_config.frame_crop_enable = 0;
		dec_params->jpeg_dec_config.rot_degree = MC_CCW_0;
		dec_params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	}

	// initialize media codec
	ret = hb_mm_mc_initialize(vcodec_ctx);
	if (ret) {
		return -1;
	}

	ret = hb_mm_mc_configure(vcodec_ctx);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	ret = hb_mm_mc_start(vcodec_ctx, NULL);
	if (ret) {
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	if ((thread_ret =
		pthread_create(&mr_ctx->capture_decoder_thread, NULL,
			file_capture_decoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(vcodec_ctx);
		hb_mm_mc_release(vcodec_ctx);
		return -1;
	}

	return 0;
}

int stopCapFileDecoder(MediaRecorderTestContext *mr_ctx)
{
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx || !mr_ctx->capDecCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->capture_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->capture_decoder_thread, &status)) == 0) {
			mr_ctx->capture_decoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->capDecCtx);

	ret = hb_mm_mc_release(mr_ctx->capDecCtx);

	return ret;
}

static hb_s32 read_capture_stream_from_enc(MediaRecorderTestContext *ctx) {
    hb_s32 ret = 0, ret2 = 0;
    media_codec_context_t *capEncCtx;
    media_codec_context_t *capDecCtx;
    int readDone = 0;
    if (!ctx || !ctx->capEncCtx || !ctx->capDecCtx) {
        printf("%s Failed to read video stream.\n", TAG);
        return -1;
    }
    capEncCtx = ctx->capEncCtx;
    capDecCtx = ctx->capDecCtx;

    media_codec_buffer_t streamBuffer;
    memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
    ret = hb_mm_mc_dequeue_output_buffer(capEncCtx,
                &streamBuffer, NULL, 30);
    if (!ret) {
        media_codec_buffer_t inputBuffer;
        memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
        while (!ret && !readDone &&
            !ctx->terminate && !ctx->cap_decoder_thread_finished) {
            ret = hb_mm_mc_dequeue_input_buffer(capDecCtx, &inputBuffer, 30);
            if (!ret) {
#ifdef ENABLE_WRITE_FILE
                if (ctx->capEncoderfp) {
                    fwrite(streamBuffer.vstream_buf.vir_ptr,
                        streamBuffer.vstream_buf.size, 1, ctx->capEncoderfp);
                }
#endif
                memcpy(inputBuffer.vstream_buf.vir_ptr,
                    streamBuffer.vstream_buf.vir_ptr, streamBuffer.vstream_buf.size);
                inputBuffer.vstream_buf.size = streamBuffer.vstream_buf.size;
                ret = hb_mm_mc_queue_output_buffer(capEncCtx, &streamBuffer, -1);
                if (ret) {
                    printf("%s Failed to queue video output stream: %d.\n",
                        TAG, ret);
                }

                if (ctx->terminate || streamBuffer.vstream_buf.stream_end) {
                    printf("%s There is no more input data!\n", TAG);
                    inputBuffer.vframe_buf.frame_end = 1;
                    ctx->cap_decoder_thread_finished = 1;
                }
                ret2 = hb_mm_mc_queue_input_buffer(capDecCtx, &inputBuffer, -1);
                if (ret2) {
                    printf("%s Failed to queue video input stream buffer: %d.\n",
                        TAG, ret2);
                }
                readDone = 1;
            } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                ret = 0;
            } else {
                printf("%s Failed to dequeue video input stream buffer: %d.\n",
                    TAG, ret);
                readDone = 1;
            }
        }
    } else if (ctx->terminate) {
        ctx->cap_decoder_thread_finished = 1;
        ret = 0;
    } else if (ret == (hb_s32)HB_MEDIA_ERR_WAIT_TIMEOUT) {
        ret = 0;
    } else {
        printf("%s Failed to dequeue video output stream buffer: %d.\n",
            TAG, ret);
    }

    return ret ? ret : ret2;
}

static void *capture_read_from_enc_thread(void *arg) {
    hb_s32 ret = 0;
    MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
    if (!ctx) {
        printf("%s Invalid argument!\n", TAG);
        return NULL;
    }

    while (!ret && !ctx->cap_decoder_thread_finished) {
        ret = read_capture_stream_from_enc(ctx);
        if (ret) {
            printf("%s %s happens error!\n", TAG, __FUNCTION__);
            ctx->error = 1;
            ctx->terminate = 1;
            break;
        }
        usleep(1000);
    }

    printf("%s Exit %s(ret=%d, stopping=%d, video finished=%d)!\n",
        TAG, __FUNCTION__, ret, ctx->terminate,
        ctx->cap_decoder_thread_finished);
    return NULL;
}

static int startCapEncToDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 mc_ret = 0, thread_ret = 0;
    media_codec_context_t *vcodec_ctx;
    mc_video_codec_dec_params_t *dec_params;

    if (!mr_ctx || !mr_ctx->capDecCtx) {
        printf("%s Invalid parameters.\n", TAG);
        return -1;
    }
    vcodec_ctx = mr_ctx->capDecCtx;
    dec_params = &vcodec_ctx->video_dec_params;

    if (mr_ctx->testCodec == TEST_CODEC_ID_MJPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    } else if (mr_ctx->testCodec == TEST_CODEC_ID_JPEG) {
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_JPEG;
    } else {
        printf("%s Invalid codec id(%d). Should be [%d, %d]. "
            "Using %d to do decoding.\n", TAG,
            mr_ctx->testCodec, TEST_CODEC_ID_MJPEG, TEST_CODEC_ID_JPEG,
            TEST_CODEC_ID_MJPEG);
        mr_ctx->testCodec = TEST_CODEC_ID_MJPEG;
        vcodec_ctx->codec_id =  MEDIA_CODEC_ID_MJPEG;
    }
    vcodec_ctx->encoder = 0;
    dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
    dec_params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    dec_params->bitstream_buf_count = 5;
    dec_params->frame_buf_count = 5;
    dec_params->bitstream_buf_size =
        (1920*1080*3/2 + 0x3ff)&~0x3ff;
    if (vcodec_ctx->codec_id == MEDIA_CODEC_ID_MJPEG) {
        dec_params->mjpeg_dec_config.rot_degree = MC_CCW_0;
        dec_params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
    } else {
        dec_params->jpeg_dec_config.frame_crop_enable = 0;
        dec_params->jpeg_dec_config.rot_degree = MC_CCW_0;
        dec_params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
    }

    // initialize media codec
    mc_ret = hb_mm_mc_initialize(vcodec_ctx);
    if (mc_ret) {
        return -1;
    }

    mc_ret = hb_mm_mc_configure(vcodec_ctx);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    mc_ret = hb_mm_mc_start(vcodec_ctx, NULL);
    if (mc_ret) {
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    if ((thread_ret =
        pthread_create(&mr_ctx->capture_decoder_thread, NULL,
            capture_read_from_enc_thread, mr_ctx)) != 0) {
        printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
        hb_mm_mc_stop(vcodec_ctx);
        hb_mm_mc_release(vcodec_ctx);
        return -1;
    }

    return 0;
}

static int stopCapEncToDecoder(MediaRecorderTestContext *mr_ctx) {
    hb_s32 ret = 0;
    void *status;
    if (!mr_ctx || !mr_ctx->capDecCtx) {
        printf("%s Invalid recorder task!\n", TAG);
        return -1;
    }

    if (mr_ctx->capture_decoder_thread) {
        if ((ret = pthread_join(mr_ctx->capture_decoder_thread, &status)) == 0) {
            mr_ctx->capture_decoder_thread = 0;
        } else {
            printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
        }
    }

    hb_mm_mc_stop(mr_ctx->capDecCtx);

    ret = hb_mm_mc_release(mr_ctx->capDecCtx);

    return ret;
}



class SmokeTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup SmokeTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down SmokeTest test case"<<std::endl;
}

virtual void SetUp() {
    mOutputPrefix = G_OUTPUT_PREFIX;
    mInputPrefix = G_VIDEO_INPUT_PREFIX;
    mCapInputPrefix = G_JPEG_INPUT_PREFIX;
    mVideoOutputSpecPrefix = G_OUTPUT_PREFIX;
    mVideoInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
    mAudioOutputSpecPrefix = G_AUDIO_OUTPUT_SPEC_PREFIX;
    mAudioInputSpecPrefix = G_AUDIO_INPUT_PREFIX;
    mCfgInputSpecPrefix = G_CONFIG_INPUT_PREFIX;
#ifdef J5
    mDefaultVIOTestPatternCfg1 = "vpm_config.json";
    mDefaultVIOTestPatternCfg2 = "vpm_config.json";
    mDefaultVIOCameraCfg1 = "camera_vio_venc_mx_emmc_vpm.json";
    mDefaultVIOCameraCfg2 = "camera_vio_venc_vdec_display_vpm.json";
    mDefaultVIOCameraCfg3 = "vpm_config.json";
    mDefaultCamCfg = "hb_j5dev.json";
    mDefaultCamCfg1 = "camera_vio_venc_mx_emmc_j5dev.json";
    mDefaultCamCfg2 = "camera_vio_venc_vdec_display_j5dev.json";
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
    memset(&mEncCtx, 0x00, sizeof(media_codec_context_t));
    memset(&mDecCtx, 0x00, sizeof(media_codec_context_t));
    memset(&mMuxCtx, 0x00, sizeof(media_muxer_context_t));
    memset(&mRecorderCtx, 0x00, sizeof(media_recorder_context_t));
    memset(&mMRTestCtx, 0x00, sizeof(MediaRecorderTestContext));
    memset(&mCapEncCtx, 0x00, sizeof(media_codec_context_t));
    memset(&mCapDecCtx, 0x00, sizeof(media_codec_context_t));
    mTestTime = mGlobalTestTime;
    mTestCamera = mGlobalCameraOn;
    mTestCameraRotate = mGlobalRotate;
    mTestCodec = mGlobalCodecId;
    if (mTestCodec != TEST_CODEC_ID_H265 &&
        mTestCodec != TEST_CODEC_ID_H264 &&
        mTestCodec != TEST_CODEC_ID_MJPEG &&
        mTestCodec != TEST_CODEC_ID_JPEG) {
        printf("%s Unsupported codec id (%d). Should be [%d, %d].\n",
            TAG, mTestCodec, TEST_CODEC_ID_H265, TEST_CODEC_ID_JPEG);
        mTestCodec = TEST_CODEC_ID_H265;
    }
}

virtual void TearDown()
{
}

public:
    uint32_t mCoreIdx;
    const char *mInputPrefix;
    const char *mOutputPrefix;
    const char *mCapInputPrefix;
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
    const char *mDefaultCamCfg3;
    int32_t mGlobalWidth;
    int32_t mGlobalHeight;
    mc_pixel_format_t mGlobalPixFmt;

    media_recorder_context_t mRecorderCtx;
    media_codec_context_t mEncCtx;
    media_codec_context_t mDecCtx;
    media_muxer_context_t mMuxCtx;
    MediaRecorderTestContext mMRTestCtx;

    media_codec_context_t mCapEncCtx;
    media_codec_context_t mCapDecCtx;

    int32_t mTestTime;
    int32_t mTestCamera;
    int32_t mTestCameraRotate;
    int32_t mTestCodec;
};

TEST_F(SmokeTest, test_VIO_VENC_MX_EMMC) {
    int ret = 0;
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#ifdef J5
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
#ifdef J5
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.layer_idx = 0;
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


TEST_F(SmokeTest, test_VIO_VENC_VDEC_DISPLAY) {
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "idu.json";
    switch(mTestCameraRotate) {
    case 0:
    case 90:
    case 180:
    case 270:
        break;
    default:
        printf("%s Invalid rotate degree %d. Using 0.\n",
            TAG, mTestCameraRotate);
        mTestCameraRotate = 0;
        break;
    }
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ?
        (mTestCameraRotate ? mDefaultVIOCameraCfg3 : mDefaultVIOCameraCfg2)
        : mDefaultVIOTestPatternCfg2);
#ifdef J5
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg2);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    snprintf(mMRTestCtx.dispCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, inputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.pipeline = 0;
#ifdef J5
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_DS0_DATA;
#endif
    mMRTestCtx.layer_idx = 0;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.encCtx = &mEncCtx;
    mMRTestCtx.decCtx = &mDecCtx;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    if (startEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start encoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start decoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to start display.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        sleep(mTestTime);
        mMRTestCtx.terminate = 1;
    }

    if (stopDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to stop display.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.decCtx && stopDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop decoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop encoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (stopVIO(&mMRTestCtx) < 0) {
        printf("%s Failed to stop vio.\n", TAG);
        mMRTestCtx.error = 1;
    }

    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_VIO_VENC_MX_EMMC2) {
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    switch(mTestCameraRotate) {
    case 0:
    case 90:
    case 180:
    case 270:
        break;
    default:
        printf("%s Invalid rotate degree %d. Using 0.\n",
            TAG, mTestCameraRotate);
        mTestCameraRotate = 0;
        break;
    }
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#ifdef J5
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
#ifdef J5
    mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#else
    mMRTestCtx.channel_id = HB_VIO_IPU_DS0_DATA;
#endif
    mMRTestCtx.layer_idx = 0;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.encCtx = &mEncCtx;
    mMRTestCtx.muxCtx = &mMuxCtx;
    mMRTestCtx.testCodec = mTestCodec;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    if (startEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start encoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startMuxer(&mMRTestCtx) < 0) {
        printf("%s Failed to start muxer.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        sleep(mTestTime);
        mMRTestCtx.terminate = 1;
    }

    if (mMRTestCtx.muxCtx && stopMuxer(&mMRTestCtx) < 0) {
        printf("%s Failed to stop decoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop encoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (stopVIO(&mMRTestCtx) < 0) {
        printf("%s Failed to stop vio.\n", TAG);
        mMRTestCtx.error = 1;
    }

    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_EMMC_VDEC_DISPLAY) {
    char inputSuffix[MAX_FILE_PATH] = "idu.json";
    memset(&mMRTestCtx, 0x00, sizeof(mMRTestCtx));
    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_input_prefix = mInputPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.decCtx = &mDecCtx;
    mMRTestCtx.testCodec = mTestCodec;

    snprintf(mMRTestCtx.dispCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, inputSuffix);
    if (startFileDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start decoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to start display.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        sleep(mTestTime);
        mMRTestCtx.terminate = 1;
    }

    if (stopDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to stop display.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.decCtx && stopFileDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop decoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_VIO_JENC_EMMC) {
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#ifdef J5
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
    mMRTestCtx.cap_pipeline = 0;
#ifdef J5
    mMRTestCtx.cap_channel_id = HB_VIO_PYM_DATA_V2;
#else
    mMRTestCtx.cap_channel_id = HB_VIO_IPU_US_DATA;
#endif
    mMRTestCtx.cap_layer_idx = 0;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.capEncCtx = &mCapEncCtx;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    if (startCaptureEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start encoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startSaveCapture(&mMRTestCtx) < 0) {
        printf("%s Failed to start save capture.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        sleep(mTestTime);
        mMRTestCtx.terminate = 1;
    }

    if (stopSaveCapture(&mMRTestCtx) < 0) {
        printf("%s Failed to stop save capture.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.capEncCtx && stopCaptureEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop encoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    ASSERT_GE(stopVIO(&mMRTestCtx), 0);

    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_VIO_JENC_JDEC_DISPLAY) {
    char vioCfgFileName[MAX_FILE_PATH];
    char camCFGFileName[MAX_FILE_PATH];
    char inputSuffix[MAX_FILE_PATH] = "idu.json";
    switch(mTestCameraRotate) {
    case 0:
    case 90:
    case 180:
    case 270:
        break;
    default:
        printf("%s Invalid rotate degree %d. Using 0.\n",
            TAG, mTestCameraRotate);
        mTestCameraRotate = 0;
        break;
    }
    snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix,
        mTestCamera ?
        (mTestCameraRotate ? mDefaultVIOCameraCfg3 : mDefaultVIOCameraCfg2)
        : mDefaultVIOTestPatternCfg2);

#ifdef J5
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s%s",
        mCfgInputSpecPrefix, mDefaultCamCfg2);
#else
    snprintf(camCFGFileName, MAX_FILE_PATH, "%s",
        mDefaultCamCfg);
#endif

    snprintf(mMRTestCtx.dispCfgFileName, MAX_FILE_PATH, "%s%s",
			mCfgInputSpecPrefix, inputSuffix);

    mMRTestCtx.recorderCtx = &mRecorderCtx;
    mMRTestCtx.terminate = 0;
    mMRTestCtx.error = 0;
    mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
    mMRTestCtx.duration = mTestTime*1000;
    mMRTestCtx.vioCfgFileName = vioCfgFileName;
    mMRTestCtx.camCFGFileName = camCFGFileName;
    mMRTestCtx.cap_pipeline = 0;
#ifdef J5
    mMRTestCtx.cap_channel_id = HB_VIO_PYM_DATA_V2;
#else
    mMRTestCtx.cap_channel_id = HB_VIO_IPU_DS0_DATA;
#endif
    mMRTestCtx.cap_layer_idx = 0;
    mMRTestCtx.testCamera = mTestCamera;
    mMRTestCtx.testCameraRotate = mTestCameraRotate;
    mMRTestCtx.testCodec = mTestCodec;
    mMRTestCtx.capEncCtx = &mCapEncCtx;
    mMRTestCtx.capDecCtx = &mCapDecCtx;

    ASSERT_GE(startVIO(&mMRTestCtx), 0);

    if (startCaptureEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start encoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startCaptureDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to start decoder.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    } else if (startDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to start display.\n", TAG);
        mMRTestCtx.error = 1;
        mMRTestCtx.terminate = 1;
    }

    while (mMRTestCtx.terminate != 1) {
        sleep(mTestTime);
        mMRTestCtx.terminate = 1;
    }

    if (stopDisplay(&mMRTestCtx) < 0) {
        printf("%s Failed to stop display.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.capDecCtx && stopCaptureDecoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop decoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (mMRTestCtx.capEncCtx && stopCaptureEncoder(&mMRTestCtx) < 0) {
        printf("%s Failed to stop encoder.\n", TAG);
        mMRTestCtx.error = 1;
    }

    if (stopVIO(&mMRTestCtx) < 0) {
        printf("%s Failed to stop vio.\n", TAG);
        mMRTestCtx.error = 1;
    }

    ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_EMMC_JDEC_DISPLAY) {
	char inputSuffix[MAX_FILE_PATH] = "idu.json";
	memset(&mMRTestCtx, 0x00, sizeof(mMRTestCtx));
	mMRTestCtx.recorderCtx = &mRecorderCtx;
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.cap_input_prefix = mCapInputPrefix;
	mMRTestCtx.duration = mTestTime*1000;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.capDecCtx = &mCapDecCtx;
	mMRTestCtx.testCodec = mTestCodec;

	snprintf(mMRTestCtx.dispCfgFileName, MAX_FILE_PATH, "%s%s",
		mCfgInputSpecPrefix, inputSuffix);
	if (startCapFileDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startDisplay(&mMRTestCtx) < 0) {
		printf("%s Failed to start display.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mTestTime);
		mMRTestCtx.terminate = 1;
	}

	if (stopDisplay(&mMRTestCtx) < 0) {
		printf("%s Failed to stop display.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.decCtx && stopCapFileDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_VIO_VENC_MX_EMMC3) {
	int ret = 0;
	char vioCfgFileName[MAX_FILE_PATH];
	char camCFGFileName[MAX_FILE_PATH];

	snprintf(vioCfgFileName, MAX_FILE_PATH, "%s%s",
		mCfgInputSpecPrefix,
		mTestCamera ? mDefaultVIOCameraCfg1 : mDefaultVIOTestPatternCfg1);
#ifdef J5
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
#ifdef J5
	mMRTestCtx.channel_id = HB_VIO_PYM_DATA_V2;
#else
	mMRTestCtx.channel_id = HB_VIO_IPU_US_DATA;
#endif
	mMRTestCtx.layer_idx = 0;
	mMRTestCtx.testCamera = mTestCamera;
	mMRTestCtx.testCameraRotate = mTestCameraRotate;
	mMRTestCtx.testCodec = mTestCodec;

	ASSERT_GE(startVIO(&mMRTestCtx), 0);
	int idx = 0;
	while(1)
	{
		printf("%s startrecord: %d\n", TAG, idx++);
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
	}
	ASSERT_GE(stopVIO(&mMRTestCtx), 0);

	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeTest, test_EMMC_JENC_JDEC_EMMC) {
	memset(&mMRTestCtx, 0x00, sizeof(mMRTestCtx));
	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.cap_input_prefix = mCapInputPrefix;
	mMRTestCtx.duration = mTestTime*1000;
	mMRTestCtx.capEncCtx = &mCapEncCtx;
	mMRTestCtx.capDecCtx = &mCapDecCtx;
	mMRTestCtx.testCodec = mTestCodec;
	mMRTestCtx.video_output_prefix = mVideoOutputSpecPrefix;
	mMRTestCtx.viodisable = TRUE;

	if (startCapFileEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startCapEncToDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startSaveDecCapture(&mMRTestCtx) < 0) {
		printf("%s Failed to start save capture.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mTestTime);
		mMRTestCtx.terminate = 1;
	}

	if (stopSaveDecCapture(&mMRTestCtx) < 0) {
		printf("%s Failed to stop save capture.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.capDecCtx && stopCapEncToDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	if (mMRTestCtx.capEncCtx && stopCapFileEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	}

	ASSERT_EQ(mMRTestCtx.error, 0);

}

}  // namespace test
}  // namespace SmokeTest
