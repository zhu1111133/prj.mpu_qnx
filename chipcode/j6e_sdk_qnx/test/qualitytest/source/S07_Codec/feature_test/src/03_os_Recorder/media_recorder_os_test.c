#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "include/aac.h"
#include "common_log.h"
#include "common.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"

#define MAX_THREAD_NUM 16
#ifdef TAG
#undef TAG
#endif
#define TAG "RecorderTest"
#define MAX_FILE_PATH               256
typedef struct MediaRecorderTestContext {
    media_recorder_context_t* recorderCtx;
    media_codec_context_t* encCtx;
    media_codec_context_t* decCtx;
    const char* video_output_prefix;
    int error;
    int terminate;
    int testCodec;
    int testCamera;
    int pipeline;
    int channel_id;
    pthread_t recorder_thread;
    void* recorder_ret;
    pthread_mutex_t cam_buf_lock;
} MediaRecorderTestContext;

char* g_mr_vpm_cfg_file;
char* g_mr_vin_cfg_file;
uint32_t g_mr_test_codec;
uint32_t g_mr_cam_index;
uint32_t g_mr_pipeline_num;
uint32_t pipe_mask = 1;
uint32_t g_mr_channel_id;
uint32_t g_mr_data_type;
uint32_t g_mr_duration;
uint32_t g_mr_file_size;
uint32_t g_mr_bit_rate;
uint32_t g_mr_fps;
uint32_t g_mr_intra_period;
uint32_t g_mr_camera_rotate;
uint32_t g_mr_camera_direction;
uint32_t g_mr_audio_id;
uint32_t g_mr_sample_fmt;
uint32_t g_mr_sample_rate;
uint32_t g_mr_channel_layout;
uint32_t g_mr_channel_num = 1;
uint32_t g_mr_needCamera = 1;
uint32_t g_mr_recorder_fix;
uint32_t g_mr_init_deinit_loop_test;
uint32_t g_mr_start_stop_loop_test;
uint32_t g_mr_reverse;
char* g_mr_output_prefix = (char*)"./output_";

void print_usage(const char* prog) {
    printf("Usage: %s\n", prog);
    puts("  -s --vpm_cfg_file                   vpm_cfg_file  \n"
        "  -v --vin_cfg_file                    vin_cfg_file  \n"
        "  -c --cam_index                       cam_index  \n"
        "  -r --duration                        duration  \n"
        "  -z --file_size                       file size  \n"
        "  -f --fps                             encoding fps \n"
        "  -b --bit_rate                        encoding bit_rate \n"
        "  -i --intra_period                    encoding intra_period \n"
        "  -o --camera_rotate                   encoding camera_rotate \n"
        "  -d --camera_direction                encoding camera_direction \n"
        "  -g --codec_id                        codec_id h264 0, h265 1 \n"
        "  -u --audio_id                        audio_id flac 4, aac 9 \n"
        "  -m --sample_fmt                      audio sample_fmt s16 s32 ... \n"
        "  -a --sample_rate                     audio sample_rate 8k 16k ... \n"
        "  -y --channel_layout                  audio channel_layout  \n"
        "  -n --channel_num                     audio channel_num \n"
        "  -x --recorder_fix                    recorder_fix 1 video, 2 audio, 3 video+audio \n"
        "  -p --pipeline_num                    pipeline_num \n"
        "  -k --pipe_mask                       pipe_mask \n"
        "  -t --output_prefix                   output_prefix \n"
        "  -e --reverse                         reverse start order\n"
    );
    exit(1);
}

void parse_opts(int argc, char* const argv[]) {
    while (1) {
        const char short_Opts[] = "s:v:c:r:z:f:b:i:o:d:u:m:a:y:n:x:p:k:t:e:g:l:q:";
        const struct option long_Opts[] = {
            {"g_mr_vpm_cfg_file", 1, NULL, 's'},
            {"g_mr_vin_cfg_file", 1, NULL, 'v'},
            {"g_mr_cam_index", 1, NULL, 'c'},
            {"g_mr_duration", 1, NULL, 'r'},
            {"g_mr_file_size", 1, NULL, 'z'},
            {"g_mr_fps", 1, NULL, 'f'},
            {"g_mr_bit_rate", 1, NULL, 'b'},
            {"g_mr_intra_period", 1, NULL, 'i'},
            {"g_mr_camera_rotate", 1, NULL, 'o'},
            {"g_mr_camera_direction", 1, NULL, 'd'},
            {"g_mr_audio_id", 1, NULL, 'u'},
            {"g_mr_sample_fmt", 1, NULL, 'm'},
            {"g_mr_sample_rate", 1, NULL, 'a'},
            {"g_mr_channel_layout", 1, NULL, 'y'},
            {"g_mr_channel_num", 1, NULL, 'n'},
            {"g_mr_recorder_fix", 1, NULL, 'x'},
            {"g_mr_pipeline_num", 1, NULL, 'p'},
            {"pipe_mask", 1, NULL, 'k'},
            {"g_mr_output_prefix", 1, NULL, 't'},
            {"g_mr_reverse", 1, NULL, 'e'},
            {"g_mr_test_codec", 1, NULL, 'g'},
            {"g_mr_init_deinit_loop_test", 1, NULL, 'l'},
            {"g_mr_start_stop_loop_test", 1, NULL, 'q'},
            {0,0,0,0},
        };
        int cmd_ret = getopt_long(argc, argv, short_Opts, long_Opts, NULL);
        if (cmd_ret == -1)
            break;
        printf("cmd_ret = %d, optarg = %s\n", cmd_ret, optarg);
        switch (cmd_ret) {
        case 's':
            g_mr_vpm_cfg_file = optarg;
            break;
        case 'v':
            g_mr_vin_cfg_file = optarg;
            break;
        case 'c':
            g_mr_cam_index = atoi(optarg);
            break;
        case 'r':
            g_mr_duration = atoi(optarg);
            break;
        case 'z':
            g_mr_file_size = atoi(optarg);
            break;
        case 'f':
            g_mr_fps = atoi(optarg);
            break;
        case 'b':
            g_mr_bit_rate = atoi(optarg);
            break;
        case 'i':
            g_mr_intra_period = atoi(optarg);
            break;
        case 'o':
            g_mr_camera_rotate = atoi(optarg);
            break;
        case 'd':
            g_mr_camera_direction = atoi(optarg);
            break;
        case 'u':
            g_mr_audio_id = atoi(optarg);
            break;
        case 'm':
            g_mr_sample_fmt = atoi(optarg);
            break;
        case 'a':
            g_mr_sample_rate = atoi(optarg);
            break;
        case 'y':
            g_mr_channel_layout = atoi(optarg);
            break;
        case 'n':
            g_mr_channel_num = atoi(optarg);
            break;
        case 'x':
            g_mr_recorder_fix = atoi(optarg);
            break;
        case 'p':
            g_mr_pipeline_num = atoi(optarg);
            break;
        case 'k':
            pipe_mask = atoi(optarg);
            break;
        case 't':
            g_mr_output_prefix = optarg;
            break;
        case 'e':
            g_mr_reverse = atoi(optarg);
            break;
        case 'g':
            g_mr_test_codec = atoi(optarg);
            break;
        case 'l':
            g_mr_init_deinit_loop_test = atoi(optarg);
            break;
        case 'q':
            g_mr_start_stop_loop_test = atoi(optarg);
            break;
        default:
            print_usage(argv[0]);
            break;
        }
    }
}

int register_audio_aac_encoder(int* handle) {
    //register aac
    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "%s", "aacenc");
    // encoder.ff_codec_name = (char *)"aacenc";
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    int ret = hb_mm_mc_register_audio_encoder(handle, &encoder);
    if (ret < 0) {
        test_err(TAG, "hb_mm_mc_register_audio_encoder error!");
        return -1;
    }
    test_debug(TAG, "handle: %d", handle);
    return 0;
}

int unregister_audio_acc_encoder(int handle) {
	int ret;
	if (handle > 0) {
		ret = hb_mm_mc_unregister_audio_encoder(handle);
		if (ret < 0) {
			test_err(TAG, "unregister audio codec failed");
			return -1;
		}
		handle = 0;
	}
	else {
		test_err(TAG, "unregister audio codec failed, err handle: %d", handle);
		return -1;
	}
	return 0;
}

static int stopRecorder(MediaRecorderTestContext* mr_ctx) {
    int ret;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        test_err(TAG, "Invalid parameters.");
        return -1;
    }

    ret = hb_mm_mr_stop(mr_ctx->recorderCtx);
    if (ret < 0) {
        test_err(TAG, "pip %d hb_mm_mr_stop fail.", mr_ctx->pipeline);
        return -1;
    }

    ret = hb_mm_mr_release(mr_ctx->recorderCtx);
    if (ret < 0) {
        test_err(TAG, "pip %d hb_mm_mr_release fail.", mr_ctx->pipeline);
        return -1;
    }
    return 0;
}

static void media_recorder_event_listener(hb_s32 event_type,
    hb_s32 event, hb_s32 message, void* user) {
    MediaRecorderTestContext* ctx = (MediaRecorderTestContext*)user;
    if (!ctx || !ctx->recorderCtx) {
        test_err(TAG, "%s Invalid user data.");
        return;
    }

    test_debug(TAG, "Received event %d(type=%d) and message %d.", event,
        event_type, message);
    if (event == MR_ERROR_GENERAL
        || event == MR_ERROR_AUDIO_CODEC
        || event == MR_ERROR_VIDEO_CODEC
        || event == MR_ERROR_MEDIA_MUXER) {
        ctx->error = 1;
        ctx->terminate = 1;
        test_err(TAG, "Try to stop the process due to error.");
    }
    else if (event == MR_INFO_MAX_DURATION_REACHED
        || event == MR_INFO_MAX_FILESIZE_REACHED) {
        ctx->terminate = 1;
        test_info(TAG, "Try to stop the process.");
    }
}

int start_recorder_video_and_audio_func(MediaRecorderTestContext* mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "smoke_h265_flac.mp4";
    int mr_ret = 0, step = 0;
    snprintf(outputFileName, MAX_FILE_PATH, "%spipe%d_%s",
        mr_ctx->video_output_prefix, mr_ctx->pipeline, outputSuffix);
    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    mr_audio_encoder_params_t audio_enc;
    media_recorder_context_t* recorderCtx = NULL;
    media_recorder_state_t state = MEDIA_RECORDER_STATE_NONE;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        test_err(TAG, "Invalid parameters.");
        return -1;
    }
    recorderCtx = mr_ctx->recorderCtx;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));
    memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
    recorderCtx->output_file_name = outputFileName;
    recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    recorderCtx->max_file_duration = g_mr_duration * 1000;
    test_debug(TAG, "recorderCtx->max_file_duration: %d", recorderCtx->max_file_duration);
    recorderCtx->max_file_size = g_mr_file_size;
	test_debug(TAG, "recorderCtx->max_file_size: %d", recorderCtx->max_file_size);

    test_debug(TAG, "step %d hb_mm_mr_initialize.", step++);
    mr_ret = hb_mm_mr_initialize(recorderCtx);
    if (mr_ret) {
        test_err(TAG, "Failed to initialize media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_set_listener.", step++);
    mr_ret = hb_mm_mr_set_listener(recorderCtx,
        media_recorder_event_listener, mr_ctx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder listener.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_set_camera.", step++);
    mr_ret = hb_mm_mr_set_camera(recorderCtx, mr_ctx->pipeline,
        mr_ctx->channel_id);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set camera.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_get_mr_video_source.", step++);
    mr_ret = hb_mm_mr_get_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get video source.");
        return -1;
    }

    video_enc.rot_degree = static_cast<mc_rotate_degree_t>(g_mr_camera_rotate);
    video_enc.mir_direction = static_cast<mc_mirror_direction_t>(g_mr_camera_direction);
    video_enc.frame_rate = g_mr_fps;
    video_enc.bit_rate = g_mr_bit_rate; //kbps
    video_enc.codec_id = mr_ctx->testCodec
        ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;
    video_enc.intra_period = g_mr_intra_period;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    test_debug(TAG, "step %d hb_mm_mr_set_mr_video_source.", step++);
    mr_ret = hb_mm_mr_set_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder video source.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_get_mr_audio_source.", step++);
    mr_ret = hb_mm_mr_get_mr_audio_source(recorderCtx, &audio_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get video source.");
        return -1;
    }

    audio_enc.bit_rate = g_mr_bit_rate; //kbps
    audio_enc.codec_id = MEDIA_CODEC_ID_FLAC;
    audio_enc.sample_fmt = (mc_audio_sample_format_t)g_mr_sample_fmt;
    audio_enc.sample_rate = (mc_audio_sample_rate_t)g_mr_sample_rate;
    audio_enc.channel_layout = (mc_audio_channel_layout_t)g_mr_channel_layout;
    audio_enc.channels = 1;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
    test_debug(TAG, "step %d hb_mm_mr_set_mr_audio_source.", step++);
    mr_ret = hb_mm_mr_set_mr_audio_source(recorderCtx, &audio_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder video source.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_configure.", step++);
    mr_ret = hb_mm_mr_configure(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to configure media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_prepare.", step++);
    mr_ret = hb_mm_mr_prepare(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to prepare media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_start.", step++);
    mr_ret = hb_mm_mr_start(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "ailed to start media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_get_state.", step++);
    mr_ret = hb_mm_mr_get_state(recorderCtx, &state);
    if (mr_ret || state != MEDIA_RECORDER_STATE_STARTED) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get media recorder state.");
        return -1;
    }

    test_debug(TAG, "Success to start media recorder.");
    return 0;
}

int start_recorder_audio_func(MediaRecorderTestContext* mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = "smoke_";
    int mr_ret = 0;

    switch (g_mr_audio_id) {
    case 4:
        snprintf(outputFileName, MAX_FILE_PATH, "%spipe%d_%s%s",
            mr_ctx->video_output_prefix, mr_ctx->pipeline, outputSuffix, "flac.mp4");
        break;
    case 9:
        snprintf(outputFileName, MAX_FILE_PATH, "%spipe%d_%s%s",
            mr_ctx->video_output_prefix, mr_ctx->pipeline, outputSuffix, "aac.mp4");
        break;
    default:
        test_err(TAG, "maudio_id:%s is err", g_mr_audio_id);
        break;
    }

    // Setup recorder context
    mr_audio_encoder_params_t audio_enc;
    media_recorder_context_t* recorderCtx = NULL;
    media_recorder_state_t state = MEDIA_RECORDER_STATE_NONE;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        test_err(TAG, "Invalid parameters.");
        return -1;
    }
    recorderCtx = mr_ctx->recorderCtx;
    memset(&audio_enc, 0x00, sizeof(mr_video_encoder_params_t));
    recorderCtx->output_file_name = outputFileName;
    recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    recorderCtx->max_file_duration = g_mr_duration * 1000;
    test_debug(TAG, "recorderCtx->max_file_duration: %d", recorderCtx->max_file_duration);
    recorderCtx->max_file_size = g_mr_file_size;
    test_debug(TAG, "recorderCtx->max_file_size: %d", recorderCtx->max_file_size);

    mr_ret = hb_mm_mr_initialize(recorderCtx);
    if (mr_ret) {
        test_err(TAG, "Failed to initialize media recorder.");
        return -1;
    }

    mr_ret = hb_mm_mr_set_listener(recorderCtx,
        media_recorder_event_listener, mr_ctx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder listener.");
        return -1;
    }

    mr_ret = hb_mm_mr_set_camera(recorderCtx, mr_ctx->pipeline,
        mr_ctx->channel_id);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set camera.");
        return -1;
    }

    mr_ret = hb_mm_mr_get_mr_audio_source(recorderCtx, &audio_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get video source.");
        return -1;
    }

    audio_enc.bit_rate = g_mr_bit_rate; //kbps
    audio_enc.codec_id = (media_codec_id_t)g_mr_audio_id;
    audio_enc.sample_fmt = (mc_audio_sample_format_t)g_mr_sample_fmt;
    audio_enc.sample_rate = (mc_audio_sample_rate_t)g_mr_sample_rate;
    audio_enc.channel_layout = (mc_audio_channel_layout_t)g_mr_channel_layout;
    audio_enc.channels = g_mr_channel_num;
    audio_enc.mr_audio_source = MR_AUDIO_SOURCE_MIC;
    mr_ret = hb_mm_mr_set_mr_audio_source(recorderCtx, &audio_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder video source.");
        return -1;
    }

    mr_ret = hb_mm_mr_configure(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to configure media recorder.");
        return -1;
    }

    mr_ret = hb_mm_mr_prepare(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to prepare media recorder.");
        return -1;
    }

    mr_ret = hb_mm_mr_start(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to start media recorder.");
        return -1;
    }

    mr_ret = hb_mm_mr_get_state(recorderCtx, &state);
    if (mr_ret || state != MEDIA_RECORDER_STATE_STARTED) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get media recorder state.");
        return -1;
    }

    test_debug(TAG, "Success to start media recorder.");
    return 0;
}

int start_recorder_video_func(MediaRecorderTestContext* mr_ctx) {
    char outputFileName[MAX_FILE_PATH];
    char outputSuffix[MAX_FILE_PATH] = ".mp4";
    int mr_ret = 0, step = 0;
    snprintf(outputFileName, MAX_FILE_PATH, "%scodecid%d_rotate%d_direction%d_fps%d_bit%d_period%d_pipe%d%s",
        mr_ctx->video_output_prefix, mr_ctx->testCodec, g_mr_camera_rotate, 
        g_mr_camera_direction, g_mr_fps, g_mr_bit_rate, g_mr_intra_period, 
        mr_ctx->pipeline, outputSuffix);
    // Setup recorder context
    mr_video_encoder_params_t video_enc;
    media_recorder_context_t* recorderCtx = NULL;
    media_recorder_state_t state = MEDIA_RECORDER_STATE_NONE;

    if (!mr_ctx || !mr_ctx->recorderCtx) {
        test_err(TAG, "Invalid parameters.");
        return -1;
    }
    recorderCtx = mr_ctx->recorderCtx;
    memset(&video_enc, 0x00, sizeof(mr_video_encoder_params_t));

    recorderCtx->output_file_name = outputFileName;
    recorderCtx->output_format = MEDIA_MUXER_OUTPUT_FORMAT_MP4;
    recorderCtx->max_file_duration = g_mr_duration * 1000;
    test_debug(TAG, "recorderCtx->max_file_duration: %d", recorderCtx->max_file_duration);
    recorderCtx->max_file_size = g_mr_file_size;
    test_debug(TAG, "recorderCtx->max_file_size: %d", recorderCtx->max_file_size);

    test_debug(TAG, "step %d hb_mm_mr_initialize.", step++);
    mr_ret = hb_mm_mr_initialize(recorderCtx);
    if (mr_ret) {
        test_err(TAG, "Failed to initialize media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_set_listener.", step++);
    mr_ret = hb_mm_mr_set_listener(recorderCtx,
        media_recorder_event_listener, mr_ctx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder listener.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_set_camera.", step++);
    mr_ret = hb_mm_mr_set_camera(recorderCtx, mr_ctx->pipeline,
        mr_ctx->channel_id);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "ailed to set camera.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_get_mr_video_source.", step++);
    mr_ret = hb_mm_mr_get_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get video source.");
        return -1;
    }
    
    video_enc.rot_degree = static_cast<mc_rotate_degree_t>(g_mr_camera_rotate);
    video_enc.mir_direction = static_cast<mc_mirror_direction_t>(g_mr_camera_direction);
    video_enc.frame_rate = g_mr_fps;
    video_enc.bit_rate = g_mr_bit_rate; //kbps
    video_enc.codec_id = mr_ctx->testCodec
        ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;
    video_enc.intra_period = g_mr_intra_period;
    video_enc.mr_video_source = MR_VIDEO_SOURCE_CAMERA;
    test_debug(TAG, "step %d hb_mm_mr_set_mr_video_source.", step++);
    mr_ret = hb_mm_mr_set_mr_video_source(recorderCtx, &video_enc);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to set media recorder video source.");
        return -1;
    }

    int loop_begin, loop_end;
    if (g_mr_start_stop_loop_test) {
        loop_begin = osal_gettime();
    }
STARTLOOP:

    test_debug(TAG, "step %d hb_mm_mr_configure.", step++);
    mr_ret = hb_mm_mr_configure(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to configure media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_prepare.", step++);
    mr_ret = hb_mm_mr_prepare(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to prepare media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_start.", step++);
    mr_ret = hb_mm_mr_start(recorderCtx);
    if (mr_ret) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to start media recorder.");
        return -1;
    }

    test_debug(TAG, "step %d hb_mm_mr_get_state.", step++);
    mr_ret = hb_mm_mr_get_state(recorderCtx, &state);
    if (mr_ret || state != MEDIA_RECORDER_STATE_STARTED) {
        hb_mm_mr_release(recorderCtx);
        test_err(TAG, "Failed to get media recorder state.");
        return -1;
    }

    if (g_mr_start_stop_loop_test) {
        sleep(5);
        loop_end = osal_gettime();

        if ((loop_end - loop_begin) / 1000 < int(g_mr_start_stop_loop_test)) {
            int ret = hb_mm_mr_stop(recorderCtx);
            if (ret < 0) {
                test_err(TAG, "pip %d hb_mm_mr_stop fail.", mr_ctx->pipeline);
                return -1;
            }
            mr_ctx->terminate = 0;
            test_debug(TAG, "step %d hb_mm_mr_set_listener.", step++);
            mr_ret = hb_mm_mr_set_listener(recorderCtx,
                media_recorder_event_listener, mr_ctx);
            if (mr_ret) {
                hb_mm_mr_release(recorderCtx);
                test_err(TAG, "Failed to set media recorder listener.");
                return -1;
            }
            goto STARTLOOP;
        }
    }

    test_debug(TAG, "Success to start media recorder.");

    return 0;
}

static int start_VIO() {
    int ret = 0;
    uint32_t i;

    if (pipe_mask != 0) {
        ret = hb_vio_cfg_check(g_mr_vpm_cfg_file, g_mr_vin_cfg_file, g_mr_cam_index);
        if (ret != 0) {
            test_err(TAG, "hb_vps_cfg_check(%d, %s, %s) failed... ret=%d", g_mr_cam_index, g_mr_vpm_cfg_file, g_mr_vin_cfg_file, ret);
            return -1;
        }
        else {
            test_info(TAG, "hb_vps_cfg_check(%d, %s, %s) ok...", g_mr_cam_index, g_mr_vpm_cfg_file, g_mr_vin_cfg_file);
        }
    }

    test_debug(TAG, "vpm_cfg_file: %s", g_mr_vpm_cfg_file);
    ret = hb_vio_init(g_mr_vpm_cfg_file);
    if (ret < 0) {
        test_err(TAG, "Failed to init vio.");
        return -1;
    }

    if (g_mr_needCamera) {
        test_debug(TAG, "init cam: %d", g_mr_cam_index);
        ret = hb_cam_init(g_mr_cam_index, g_mr_vin_cfg_file);
        if (ret < 0) {
            test_err(TAG, "Failed to init camera.");
            hb_vio_deinit();
            return -1;
        }
    }

    if (g_mr_pipeline_num > 0) {
        for (i = 0; i < g_mr_pipeline_num; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
            test_debug(TAG, "start pipeline: %d", i);
            ret = hb_vio_start_pipeline(i);
            if (ret < 0) {
                test_err(TAG, "Failed to start vio pipeline:%d, ret=%d.", i, ret);
                if (g_mr_needCamera) {
                    hb_cam_deinit(g_mr_cam_index);
                }
                hb_vio_deinit();
                return -1;
            }
        }
    }
    else {
        test_err(TAG, "No test to do!");
        if (g_mr_needCamera) {
            hb_cam_deinit(g_mr_cam_index);
        }
        hb_vio_deinit();
        return -1;
    }

    if (g_mr_needCamera) {
        for (i = 0; i < g_mr_pipeline_num; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
            ret = hb_cam_start(i);
            if (ret < 0) {
                test_err(TAG, "Failed to start camera.");
                hb_cam_stop(i);
                hb_cam_deinit(g_mr_cam_index);
                hb_vio_deinit();
                return -1;
            }
        }
    }
    test_debug(TAG, "Success to start VIO.");
    return 0;
}

static int stop_VIO() {
    uint32_t i;

    if (g_mr_needCamera) {
        for (i = 0; i < g_mr_pipeline_num; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
            hb_cam_stop(i);
        }
    }
    sleep(1);
    if (g_mr_pipeline_num > 0) {
        for (i = 0; i < g_mr_pipeline_num; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
            hb_vio_stop_pipeline(i);
        }
    }
    if (g_mr_needCamera) {
        hb_cam_deinit(g_mr_cam_index);
    }
    hb_vio_deinit();
    return 0;
}

void startRecorder(void* mr_ctx) {
    int ret = 0;
    MediaRecorderTestContext* arg_ctx = (MediaRecorderTestContext*)mr_ctx;

    if (g_mr_recorder_fix == 1) {
        ret = start_recorder_video_func(arg_ctx);
    }
    else if (g_mr_recorder_fix == 2) {
        ret = start_recorder_audio_func(arg_ctx);
    }
    else if (g_mr_recorder_fix == 3) {
        ret = start_recorder_video_and_audio_func(arg_ctx);
    }

    if (ret < 0) {
        test_err(TAG, "pip %d Failed to start recorder.", arg_ctx->pipeline);
        arg_ctx->terminate = 1;
        arg_ctx->error = 1;
    }
}

int main(int argc, char* argv[])
{
    int ret = 0;
    int32_t i = 0;
    int32_t handle = 0;
    if (argc < 2) {
        print_usage(argv[0]);
    }
    parse_opts(argc, argv);
    
    av_log_set_level(AV_LOG_QUIET);
    media_recorder_context_t mrecorder_ctx[MAX_THREAD_NUM];
    MediaRecorderTestContext mmrtest_ctx[MAX_THREAD_NUM];
    const char* outputFile = g_mr_output_prefix;

    if (g_mr_reverse == 0) {
        ret = start_VIO();
        if (ret) {
            return -1;
        }
    }
    
    if (g_mr_audio_id == 9) {
        ret = register_audio_aac_encoder(&handle);
        if (ret != 0 ) {
            return -1;
        }
    }

    int loop_begin, loop_end;
    if (g_mr_init_deinit_loop_test)
        loop_begin = osal_gettime();
INITLOOP:
	uint32_t glable_num = 0;
    for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
        if (((pipe_mask >> i) & 0x0001) == 0)
            continue;
        memset(&mmrtest_ctx[i], 0x00, sizeof(MediaRecorderTestContext));
        memset(&mrecorder_ctx[i], 0x00, sizeof(media_recorder_context_t));
        ret = hb_mm_mr_get_default_context(&mrecorder_ctx[i]);
        if (ret) {
            test_err(TAG, "Run hb_mm_mr_get_default_context fail: %d.", ret);
            return -1;
        }
        mmrtest_ctx[i].recorderCtx = &mrecorder_ctx[i];
        mmrtest_ctx[i].terminate = 0;
        mmrtest_ctx[i].error = 0;
        mmrtest_ctx[i].video_output_prefix = outputFile;
        //mmrtest_ctx.duration = duration;
        //mmrtest_ctx.vpm_cfg_file = vpm_cfg_file;
        //mmrtest_ctx.vin_cfg_file = vin_cfg_file;
        mmrtest_ctx[i].pipeline = i;
        mmrtest_ctx[i].channel_id = HB_VIO_PYM_DATA_V3;
        mmrtest_ctx[i].testCamera = g_mr_needCamera;
        //mmrtest_ctx.camera_rotate = 0;
        mmrtest_ctx[i].testCodec = g_mr_test_codec;
    }
    for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
		glable_num += 1;
        ret = pthread_create(&mmrtest_ctx[i].recorder_thread, NULL,
            (void* (*)(void*))startRecorder, (void*)&mmrtest_ctx[i]);
        if (ret < 0) {
            test_err(TAG, "create thread fail, id: %ld", mmrtest_ctx[i].recorder_thread);
        }
    }
    if (g_mr_reverse != 0) {
        ret = start_VIO();
        if (ret) {
            return -1;
        }
    }
    while (true) {
        uint32_t j = 0, c = 0;
        for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
            if (mmrtest_ctx[i].terminate == 1) {
                j += 1;
            }
        }
        if (j == glable_num) {
            c = 1;
        }
        if (c == 1) {
            break;
        }
    }

    for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
        pthread_join(mmrtest_ctx[i].recorder_thread, &mmrtest_ctx[i].recorder_ret);
        test_debug(TAG, "pip %d return %d", i, (intptr_t)mmrtest_ctx[i].recorder_ret);
    }

    for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
        // if (mmrtest_ctx[i].error != 1) {
            ret = stopRecorder(&mmrtest_ctx[i]);
            if (ret < 0) {
                test_err(TAG, "Failed to stop recorder.");
                mmrtest_ctx[i].error = 1;
            }
        // }
    }

    if (g_mr_init_deinit_loop_test) {
        loop_end = osal_gettime();
        if ((loop_end - loop_begin) / 1000 < int(g_mr_init_deinit_loop_test)) {
            goto INITLOOP;
        }
    }

    ret = stop_VIO();
    if (ret < 0) {
        test_err(TAG, "Failed to stop vio.");
        return -1;
    }

    for (i = 0; i < (int32_t)g_mr_pipeline_num; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
        if (mmrtest_ctx[i].error == 1) {
            test_err(TAG, "pipeline_num %d Failed to do recorder", i);
        }
    }
    
    if (g_mr_audio_id == 9) {
        ret = unregister_audio_acc_encoder(handle);
        if (ret != 0 ) {
            return -1;
        }
    }

    return 0;
}
