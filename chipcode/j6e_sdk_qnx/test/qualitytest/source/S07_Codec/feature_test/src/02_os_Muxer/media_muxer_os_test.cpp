//
// Created by shengnan.jiang on 11/02/20.
//

#include <gtest/gtest.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <sys/time.h>

#ifdef __cplusplus
extern "C" {
#endif                /* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#ifdef __cplusplus
}
#endif                /* __cplusplus */

#include "common.h"
#include "hb_media_muxer.h"

#define gettid() syscall(SYS_gettid)
#ifdef TAG
#undef TAG
#endif
#define TAG "MediaMuxerTest"

#define MAX_THREAD_NUM 64

using namespace ::testing;

static char sutitle_text[] = "Subtite must be in ass format and only the text is valid.";
static char sutitle_text2[] = "Subtite time is related with time base.";
static const int sample_fmt_size[MC_AV_SAMPLE_FMT_TOTAL] = { 1, 2, 4, 4, 8, 1, 2, 4, 4, 8, 8, 8 };
typedef struct MediaMuxerTestContext {
    media_muxer_context_t* muxer_ctx;
    media_codec_context_t* codec_ctx;
    mx_stream_params_t* video_stream;
    mx_stream_params_t* audio_stream;
    mx_stream_params_t* subtitle_stream;
    char* input_iv_file_name;
    char* input_ia_file_name;
    char* output_file_name;
    int stability_test;
    int32_t duration; // s
    int32_t pipeline_num;
} MediaMuxerTestContext;

typedef struct VideoAudioConfigT {
    uint32_t ele_num;
    uint32_t pic_width;
    uint32_t pic_height;
    uint32_t bit_rate;
    uint32_t frame_rate;
    uint32_t intra_period;
    char* josn_input_file_video;
    char* json_output_file;
}VideoAudioConfigT;


class MediaMuxerTest :public testing::Test {
protected:
    static void SetUpTestCase() {
        test_info(TAG, "Setup MediaMuxerTest test suite");
    }

    static void TearDownTestCase() {
        test_info(TAG, "Tear down MediaMuxerTest test suite");
    }

    virtual void SetUp() {
        test_info(TAG, "Setup MediaMuxerTest test case");
    	av_log_set_level(AV_LOG_QUIET);
        check_muxer_input_params();
        mpixfmt = MC_PIXEL_FORMAT_YUV420P;
        if (g_mx_audio_id == 9) {
            EXPECT_EQ(register_audio_aac_encoder(&handle), (int32_t)0);
        }
    }

    virtual void TearDown() {
        if (g_mx_audio_id == 9 && handle > 0) {
            EXPECT_EQ(unregister_audio_acc_encoder(handle), (int32_t)0);
        }
        test_info(TAG, "Tear down MediaMuxerTest test case");
    }

public:
    mc_pixel_format_t mpixfmt;
    int handle;
};

static void do_sync_stream_muxing_func(void* arg) {
    hb_s32 ret = 0;
    int step = 0;
    int do_audio_exit = 0, do_video_exit = 0;
    MediaMuxerTestContext* ctx = reinterpret_cast<MediaMuxerTestContext*>(arg);
    ASSERT_NE(ctx, nullptr);
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* video_stream = ctx->video_stream;
    mx_stream_params_t* audio_stream = ctx->audio_stream;
    mx_stream_params_t* subtitle_stream = ctx->subtitle_stream;
    char* input_iv_file_name = ctx->input_iv_file_name;
    char* input_ia_file_name = ctx->input_ia_file_name;

    ASSERT_NE(muxCtx, nullptr);
    if (!input_iv_file_name && !input_ia_file_name) {
        test_debug(TAG, "There is no File to muxing.");
        return;
    }

    if (!video_stream && !audio_stream) {
        test_debug(TAG, "There is no stream to muxing.");
        return;
    }

    mx_stream_t mx_stream;
    memset(&mx_stream, 0x00, sizeof(mx_stream_t));

    AVFormatContext* iv_fmtctx = NULL;
    if (input_iv_file_name) {
        ASSERT_GE(avformat_open_input(&iv_fmtctx, input_iv_file_name, 0, 0), 0);
        ASSERT_GE(avformat_find_stream_info(iv_fmtctx, 0), 0);
        video_stream->numerator = iv_fmtctx->streams[0]->time_base.num;
        test_debug(TAG, "iv_fmtctx->streams[0]->time_base.num: %d",
            iv_fmtctx->streams[0]->time_base.num);
        video_stream->denominator = iv_fmtctx->streams[0]->time_base.den;
        test_debug(TAG, "iv_fmtctx->streams[0]->time_base.den: %d",
            iv_fmtctx->streams[0]->time_base.den);
    }

    AVFormatContext* ia_fmtctx = NULL;
    if (input_ia_file_name) {
        ASSERT_GE(avformat_open_input(&ia_fmtctx, input_ia_file_name, 0, 0), 0);
        ASSERT_GE(avformat_find_stream_info(ia_fmtctx, 0), 0);
        ASSERT_EQ(ia_fmtctx->nb_streams, (unsigned int)1);
        audio_stream->numerator = ia_fmtctx->streams[0]->time_base.num;
        test_debug(TAG, "audio_stream->numerator: %d", audio_stream->numerator);
        audio_stream->denominator = ia_fmtctx->streams[0]->time_base.den;
        test_debug(TAG, "audio_stream->denominator: %d", audio_stream->denominator);
    }

    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
                   step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    if (video_stream) {
        test_debug(TAG, "Step %d add muxer video stream(pid=%d, tid=%d)",
                  step++, getpid(), gettid());
        ASSERT_EQ(hb_mm_mx_add_stream(muxCtx, video_stream), (int32_t)0);
    }

    if (audio_stream) {
        test_debug(TAG, "Step %d add muxer audio stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ASSERT_EQ(hb_mm_mx_add_stream(muxCtx, audio_stream), (int32_t)0);
    }

    if (subtitle_stream) {
        test_debug(TAG, "Step %d add muxer subtitle stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitle_stream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    AVPacket pkt = { 0 };
    uint32_t test = 0;
    if (input_iv_file_name && input_ia_file_name) {
        int64_t v_next_pts = 0, a_next_pts = 0;
        // int count = 0;
        while (!do_video_exit || !do_audio_exit) {
            if ((!do_video_exit) && (do_audio_exit ||
                av_compare_ts(v_next_pts, iv_fmtctx->streams[0]->time_base,
                    a_next_pts, ia_fmtctx->streams[0]->time_base))) {
                if (av_read_frame(iv_fmtctx, &pkt) >= 0) {
                    mx_stream.is_audio = 0;
                    mx_stream.vir_ptr = (unsigned char*)pkt.data;
                    mx_stream.phy_ptr = 0;
                    mx_stream.size = pkt.size;
                    mx_stream.pts = pkt.pts;  // output_buffer.vstream_buf.pts;
                    mx_stream.is_key_frame = 0;
                    ASSERT_GE(hb_mm_mx_write_stream(muxCtx, &mx_stream), 0);
                    v_next_pts += video_stream->denominator / video_stream->numerator /
                        video_stream->video_params.frame_rate;
                    if (subtitle_stream && g_mx_subtitle && pkt.size != 0) {
                        mx_stream_t mxSubStream;
                        memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                        mxSubStream.is_audio = 2;
                        mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2 ?
                            sutitle_text : sutitle_text2);
                        mxSubStream.phy_ptr = 0;
                        mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                            sizeof(sutitle_text2);
                        test++;
                        mxSubStream.pts = mx_stream.pts;
                        mxSubStream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                    }
                    av_packet_unref(&pkt);
                }
                else {
                    do_video_exit = TRUE;
                }
            }
            else {
                if (av_read_frame(ia_fmtctx, &pkt) >= 0) {
                    mx_stream.is_audio = 1;
                    mx_stream.vir_ptr = (unsigned char*)pkt.data;
                    mx_stream.phy_ptr = 0;
                    mx_stream.size = pkt.size;
                    mx_stream.pts = pkt.pts;
                    mx_stream.is_key_frame = 0;
                    ASSERT_GE(hb_mm_mx_write_stream(muxCtx, &mx_stream), 0);
                    a_next_pts += audio_stream->denominator / audio_stream->numerator /
                        audio_stream->audio_params.sample_rate;
                    av_packet_unref(&pkt);
                }
                else {
                    do_audio_exit = TRUE;
                }
            }
        }
    }
    else if (input_iv_file_name) {
        // int count = 0;
        while (av_read_frame(iv_fmtctx, &pkt) >= 0) {
            mx_stream.is_audio = 0;
            mx_stream.vir_ptr = (unsigned char*)pkt.data;
            mx_stream.phy_ptr = 0;
            mx_stream.size = pkt.size;
            mx_stream.pts = pkt.pts;  // output_buffer.vstream_buf.pts;
            mx_stream.is_key_frame = 0;
            ASSERT_GE(hb_mm_mx_write_stream(muxCtx, &mx_stream), 0);
            if (subtitle_stream && g_mx_subtitle && pkt.size != 0) {
                mx_stream_t mxSubStream;
                memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                mxSubStream.is_audio = 2;
                mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2 ?
                    sutitle_text : sutitle_text2);
                mxSubStream.phy_ptr = 0;
                mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                    sizeof(sutitle_text2);
                test++;
                mxSubStream.pts = mx_stream.pts;
                mxSubStream.is_key_frame = 0;
                hb_mm_mx_write_stream(muxCtx, &mxSubStream);
            }
            av_packet_unref(&pkt);
        }
    }
    else if (input_ia_file_name) {
        while (av_read_frame(ia_fmtctx, &pkt) >= 0) {
            mx_stream.is_audio = 1;
            mx_stream.vir_ptr = (unsigned char*)pkt.data;
            mx_stream.phy_ptr = 0;
            mx_stream.size = pkt.size;
            mx_stream.pts = pkt.pts;
            mx_stream.is_key_frame = 0;
            ASSERT_GE(hb_mm_mx_write_stream(muxCtx, &mx_stream), 0);
            av_packet_unref(&pkt);
        }
    }

    EXPECT_GE(hb_mm_mx_stop(muxCtx), 0);
    if (iv_fmtctx)
        avformat_close_input(&iv_fmtctx);
    if (ia_fmtctx)
        avformat_close_input(&ia_fmtctx);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

static void do_sync_start_vio_muxing_func_video(void* arg) {
    hb_s32 ret = 0;
    int32_t time_end;
    struct timeval work_begin, work_end;
    int nomore_input_v = 0;
    int last_stream_v = 0;
    int step = 0;
    //char file_name[100];
    MediaMuxerTestContext* ctx = reinterpret_cast<MediaMuxerTestContext*>(arg);
    ASSERT_NE(ctx, nullptr);
    media_codec_context_t* codCtxVideo = ctx->codec_ctx;
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* video_stream = ctx->video_stream;
    mx_stream_params_t* subtitle_stream = ctx->subtitle_stream;
    ASSERT_NE(codCtxVideo, nullptr);
    ASSERT_NE(muxCtx, nullptr);

    if (!video_stream) {
        test_err(TAG, "There is no stream to muxing.");
        return;
    }

    test_debug(TAG, "Step %d initialize codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_initialize(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d configure codec(pid=%d, tid=%d)",
             step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
             step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer video stream(pid=%d, tid=%d)",
             step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, video_stream);
    ASSERT_EQ(ret, (int32_t)0);

    if (subtitle_stream) {
        test_debug(TAG, "Step %d add muxer subtitle stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitle_stream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtxVideo, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    int test, vio_ret;
    pym_buffer_v2_t pym_buf;
    gettimeofday(&work_begin, NULL);
    do {
        if (!nomore_input_v) {
            memset(&pym_buf, 0x00, sizeof(pym_buffer_v2_t));
            vio_ret = hb_vio_get_data(ctx->pipeline_num, HB_VIO_PYM_DATA_V2,
                &pym_buf);
            if (vio_ret == -24) {
                test_debug(TAG, "pipe (%d) get data feil with error -24!", ctx->pipeline_num);
                usleep(20 * 1000);
                continue;
            }
            EXPECT_EQ(vio_ret, (int32_t)0);
            gettimeofday(&work_end, NULL);
            int32_t times = (work_end.tv_sec - work_begin.tv_sec) +
                (work_end.tv_usec - work_begin.tv_usec) / 1000000;
            if (times > g_mx_run_time)
                time_end = 1;
#if 0
            snprintf(file_name, sizeof(file_name),
                "s%d_pym_out_basic_layer_%08d_ds%d_%d_%d.yuv",
                pym_buf.pym_img_info.pipeline_id,
                pym_buf.pym_img_info.frame_id,
                2,
                pym_buf.src_out.width, pym_buf.src_out.height);
            PymDumpToFile2plane(file_name, pym_buf.src_out.addr[0],
                pym_buf.src_out.addr[1],
                pym_buf.src_out.width * pym_buf.src_out.height,
                pym_buf.src_out.width * pym_buf.src_out.height / 2,
                pym_buf.src_out.width, pym_buf.src_out.height, pym_buf.src_out.stride_size);
#endif

            test_debug(TAG, "Step %d dequeue inputV (pid=%d, tid=%d)",
                    step++, getpid(), gettid());
            // process input buffers
            media_codec_buffer_t input_buffer;
            memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
            ret = hb_mm_mc_dequeue_input_buffer(codCtxVideo, &input_buffer, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            ASSERT_NE(ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);
            test_debug(TAG, "inputV buffer viraddr %p phy addr %x, size = %d",
                    input_buffer.vframe_buf.vir_ptr[0],
                    input_buffer.vframe_buf.phy_ptr[0],
                    input_buffer.vframe_buf.size);

            if (!ret) {
                test_debug(TAG, "Step %d feed inputV (pid=%d, tid=%d)",
                           step++, getpid(), gettid());
                for (int j = 0; j < 3; j++) {
                    input_buffer.vframe_buf.vir_ptr[j] = (hb_u8*)pym_buf.src_out.addr[j];
                    input_buffer.vframe_buf.phy_ptr[j] = pym_buf.src_out.paddr[j];
                    input_buffer.vframe_buf.fd[j] = pym_buf.pym_img_info.fd[j];
                }

                if (time_end) {
                    test_debug(TAG, "There is no more inputV data!");
                    input_buffer.vframe_buf.frame_end = TRUE;
                    nomore_input_v = 1;
                }

                test_debug(TAG, "Step %d queue inputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                ret = hb_mm_mc_queue_input_buffer(codCtxVideo, &input_buffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
            }
            else {
                test_debug(TAG, "dequeue input buffer fail.");
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                    break;
            }
        }

        if (!last_stream_v) {
            test_debug(TAG, "Step %d dequeue outputV (pid=%d, tid=%d)",
                    step++, getpid(), gettid());
            // process output buffers
            media_codec_buffer_t output_buffer;
            media_codec_output_buffer_info_t info;
            memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
            memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
            ret = hb_mm_mc_dequeue_output_buffer(codCtxVideo, &output_buffer, &info, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            test_debug(TAG, "outputV bufferviraddr %p phy addr %x, size = %d",
                    output_buffer.vstream_buf.vir_ptr, output_buffer.vstream_buf.phy_ptr,
                    output_buffer.vstream_buf.size);
            if (!ret) {
                test_debug(TAG, "Step %d mux outputV buffer (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                if (!nomore_input_v) {
                    mx_stream_t mx_stream;
                    memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                    mx_stream.is_audio = 0;
                    mx_stream.vir_ptr = output_buffer.vstream_buf.vir_ptr;
                    mx_stream.phy_ptr = 0;
                    mx_stream.size = output_buffer.vstream_buf.size;
                    /* mx_stream.pts = count++;	// output_buffer.vstream_buf.pts */
                    mx_stream.pts = output_buffer.vstream_buf.pts;	// output_buffer.vstream_buf.pts
                    mx_stream.is_key_frame = 0;
                    hb_mm_mx_write_stream(muxCtx, &mx_stream);
                    if (subtitle_stream &&
                        output_buffer.vstream_buf.size != 0) {
                        mx_stream_t mxSubStream;
                        memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                        mxSubStream.is_audio = 2;
                        mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2
                            ? sutitle_text : sutitle_text2);
                        mxSubStream.phy_ptr = 0;
                        mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                            sizeof(sutitle_text2);
                        test++;
                        mxSubStream.pts = mx_stream.pts;
                        /* mxSubStream.pts = count; */
                        mxSubStream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                    }
                }
                test_debug(TAG, "Step %d queue outputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());

                ret = hb_mm_mc_queue_output_buffer(codCtxVideo, &output_buffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
                if (output_buffer.vstream_buf.stream_end) {
                    test_debug(TAG, "There is no more outputV data!");
                    last_stream_v = 1;
                }
                hb_vio_free_pymbuf(ctx->pipeline_num, HB_VIO_PYM_DATA_V2, &pym_buf);
            }
            else {
                test_debug(TAG, "dequeue output buffer fail.");
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                    break;
                }
            }
        }
    } while (!last_stream_v);

    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_stop(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

static void do_sync_probe_repair_func(void* arg) {
    MediaMuxerTestContext* ctx = reinterpret_cast<MediaMuxerTestContext*>(arg);
    char* inputfile = ctx->input_iv_file_name;
    char* outputfile = ctx->output_file_name;

    if (g_mx_probe_normal) {
        EXPECT_EQ(hb_mm_mx_probe_stream(inputfile), (int32_t)0);
    }
    else {
        EXPECT_LT(hb_mm_mx_probe_stream(inputfile), 0);
    }
    test_debug(TAG, "hb_mm_mx_probe_stream.");
    if (g_mx_probe_normal) {
        ASSERT_LT(hb_mm_mx_repair_stream(inputfile, outputfile), (int32_t)0);
    }
    else {
        ASSERT_EQ(hb_mm_mx_repair_stream(inputfile, outputfile), (int32_t)0);
    }
    test_debug(TAG, "hb_mm_mx_repair_stream.");
}


static void do_sync_encoding_and_muxing_video(void* arg) {
    hb_s32 ret = 0;
    FILE* infp;
    Uint64 last_time = 0;
    Uint64 cur_time = 0;
    int nomore_input = 0;
    int last_stream = 0;
    int step = 0;
    MediaMuxerTestContext* ctx = reinterpret_cast<MediaMuxerTestContext*>(arg);
    ASSERT_NE(ctx, nullptr);
    media_codec_context_t* codCtx = ctx->codec_ctx;
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* video_stream = ctx->video_stream;
    mx_stream_params_t* subtitle_stream = ctx->subtitle_stream;
    char* input_file_name = ctx->input_iv_file_name;
    ASSERT_NE(codCtx, nullptr);
    ASSERT_NE(muxCtx, nullptr);
    ASSERT_NE(input_file_name, nullptr);
    infp = fopen(input_file_name, "rb");
    ASSERT_NE(infp, nullptr);

    if (!video_stream) {
        test_err(TAG, "There is no stream to muxing.");
        return;
    }
    // get current time
    last_time = osal_gettime();

    test_debug(TAG, "Step %d initialize codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_initialize(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d configure codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
               step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer video stream(pid=%d, tid=%d)",
             step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, video_stream);
    ASSERT_EQ(ret, (int32_t)0);

    if (subtitle_stream) {
        test_debug(TAG, "Step %d add muxer subtitle stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitle_stream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
               step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtx, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    int test = 0;
    // int count = 0;
    do {
        if (!nomore_input) {
            test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%d)",
                       step++, getpid(), gettid());
            // process input buffers
            media_codec_buffer_t input_buffer;
            memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
            ret = hb_mm_mc_dequeue_input_buffer(codCtx, &input_buffer, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            ASSERT_NE(ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);
            test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
                    input_buffer.vframe_buf.vir_ptr[0],
                    input_buffer.vframe_buf.phy_ptr[0],
                    input_buffer.vframe_buf.size);

            if (!ret) {
                if (ctx->stability_test) {
                    cur_time = osal_gettime();
                    if ((cur_time - last_time) / 1000 < (uint32_t)ctx->duration) {
                        ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                            input_buffer.vframe_buf.size, infp);
                        if (ret <= 0) {
                            if (fseek(infp, 0, SEEK_SET)) {
                                test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%d)",
                                    getpid(), gettid());
                            }
                            else {
                                ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                                    input_buffer.vframe_buf.size, infp);
                                if (ret <= 0) {
                                    test_debug(TAG, "Failed to read input file (pid=%d, tid=%d)",
                                        getpid(), gettid());
                                }
                            }
                        }
                    }
                    else {
                        test_debug(TAG, "Time up(%d) (pid=%d, tid=%d)",
                            ctx->duration, getpid(), gettid());
                        ret = 0;
                    }
                }
                else {
                    test_debug(TAG, "Step %d feed input (pid=%d, tid=%d)",
                               step++, getpid(), gettid());
                    ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                        input_buffer.vframe_buf.size, infp);
                }
                if (!ret) {
                    test_debug(TAG, "There is no more input data!");
                    input_buffer.vframe_buf.frame_end = TRUE;
                    nomore_input = 1;
                }
                // EXPECT_EQ(ret, (int32_t)TRUE);
                test_debug(TAG, "Step %d queue input (pid=%d, tid=%d)",
                               step++, getpid(), gettid());
                ret = hb_mm_mc_queue_input_buffer(codCtx, &input_buffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
            }
            else {
                test_warn(TAG, "dequeue input buffer fail.");
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                    break;
            }
        }

        if (!last_stream) {
            test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%d)",
                       step++, getpid(), gettid());
            // process output buffers
            media_codec_buffer_t output_buffer;
            media_codec_output_buffer_info_t info;
            memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
            memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
            ret = hb_mm_mc_dequeue_output_buffer(codCtx, &output_buffer,
                &info, 3000);
            EXPECT_EQ(ret, (int32_t)0);
            test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %d",
                    output_buffer.vstream_buf.vir_ptr,
                    output_buffer.vstream_buf.phy_ptr,
                    output_buffer.vstream_buf.size);
            if (!ret) {
                test_debug(TAG, "Step %d mux output buffer (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                if (!nomore_input) {
                    mx_stream_t mx_stream;
                    memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                    mx_stream.is_audio = 0;
                    mx_stream.vir_ptr = output_buffer.vstream_buf.vir_ptr;
                    mx_stream.phy_ptr = output_buffer.vstream_buf.phy_ptr;
                    mx_stream.size = output_buffer.vstream_buf.size;
                    /* mx_stream.pts = count++;  // output_buffer.vstream_buf.pts; */
                    mx_stream.pts = output_buffer.vstream_buf.pts;
                    mx_stream.is_key_frame =
                        (info.video_stream_info.nalu_type ==
                            MC_H264_NALU_TYPE_I) ? 1 : 0;
                    hb_mm_mx_write_stream(muxCtx, &mx_stream);
                    if (subtitle_stream &&
                        output_buffer.vstream_buf.size != 0) {
                        mx_stream_t mxSubStream;
                        memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                        mxSubStream.is_audio = 2;
                        mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2 ?
                            sutitle_text : sutitle_text2);
                        mxSubStream.phy_ptr = 0;
                        mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                            sizeof(sutitle_text2);
                        test++;
                        mxSubStream.pts = mx_stream.pts;  // output_buffer.vstream_buf.pts;
                        mxSubStream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                    }
                }
                test_debug(TAG, "Step %d queue output (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                ret = hb_mm_mc_queue_output_buffer(codCtx, &output_buffer, 100);
                EXPECT_EQ(ret, (int32_t)0);
                if (output_buffer.vstream_buf.stream_end) {
                    test_debug(TAG, "There is no more output data!");
                    last_stream = 1;
                    break;
                }
                if (ret)
                    break;
            }
            else {
                test_debug(TAG, "dequeue output buffer fail.");
                if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                    break;
                }
            }
        }
    } while (TRUE);

    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_stop(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    if (infp)
        fclose(infp);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

static void init_video_stream(mx_stream_params_t* video_stream) {
    memset(video_stream, 0x00, sizeof(mx_stream_params_t));
    video_stream->codec_id = static_cast<media_codec_id_t>(g_mx_video_codec_id);
    video_stream->video_params.bit_rate = g_mx_bit_rate;
    video_stream->video_params.frame_rate = g_mx_frame_rate;
    video_stream->video_params.pix_fmt = static_cast<mc_pixel_format_t>(g_mc_test_pixfmt);
    video_stream->video_params.width = g_mx_width;
    video_stream->video_params.height = g_mx_height;
    video_stream->video_params.intra_period = g_mx_intra_period;
    video_stream->numerator = 1;
    video_stream->denominator = 90000;
}


static void init_subtitle_stream(mx_stream_params_t* subtitle_stream) {
    memset(subtitle_stream, 0x00, sizeof(mx_stream_params_t));
    subtitle_stream->numerator = 1;
    subtitle_stream->denominator = 90000;
    subtitle_stream->codec_id = MEDIA_CODEC_ID_MOV_TEXT; 
}

TEST_F(MediaMuxerTest, test_stream_muxing_case_video) {
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    // Setup muxing context
    media_muxer_context_t muxer_ctx[g_mx_thread_num];
    MediaMuxerTestContext ctx[g_mx_thread_num];
    for (i = 0; i < g_mx_thread_num; i++) {
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%d_%dx%d_%d_%d_%d_%d%s",
                "output_", g_mx_video_codec_id, g_mx_width, g_mx_height, g_mx_frame_rate, g_mx_bit_rate, g_mx_intra_period, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%d_%dx%d_%d_%d_%d%s",
                "output_", g_mx_video_codec_id, g_mx_width, g_mx_height, g_mx_frame_rate, g_mx_bit_rate, g_mx_intra_period, ".mp4");

        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);
        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].video_stream = &video_stream;
        ctx[i].subtitle_stream = &subtitle_stream;
        ctx[i].input_iv_file_name = (char*)kInputVideoFile;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_stream_muxing_func, (void*)&ctx[i]);
    }
    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_info(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_encoding_and_muxing_case_video) {
    hb_s32 ret = 0;
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];
    media_codec_context_t codec_ctx[g_mx_thread_num];
    mc_video_codec_enc_params_t params;
    media_muxer_context_t muxer_ctx[g_mx_thread_num];
    MediaMuxerTestContext ctx[g_mx_thread_num];

    for (i = 0; i < g_mx_thread_num; i++) {
        // Setup codec context
        memset(&codec_ctx[i], 0x00, sizeof(media_codec_context_t));
        memset(&params, 0x00, sizeof(mc_video_codec_enc_params_t));
        codec_ctx[i].codec_id = static_cast<media_codec_id_t>(g_mx_video_codec_id);
        codec_ctx[i].encoder = TRUE;
        params.width = g_mx_width;
        params.height = g_mx_height;
        params.pix_fmt = mpixfmt;
        params.frame_buf_count = 5;
        params.external_frame_buf = FALSE;
        params.bitstream_buf_count = 5;
        if (codec_ctx[i].codec_id == MEDIA_CODEC_ID_H264) {
            params.rc_params.mode = MC_AV_RC_MODE_H264CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i], &params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            params.rc_params.h264_cbr_params.bit_rate = g_mx_bit_rate;
            params.rc_params.h264_cbr_params.frame_rate = g_mx_frame_rate;
            params.rc_params.h264_cbr_params.intra_period = g_mx_intra_period;
        }
        else {
            params.rc_params.mode = MC_AV_RC_MODE_H265CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i], &params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            params.rc_params.h265_cbr_params.bit_rate = g_mx_bit_rate;
            params.rc_params.h265_cbr_params.frame_rate = g_mx_frame_rate;
            params.rc_params.h265_cbr_params.intra_period = g_mx_intra_period;
        }
        
        params.gop_params.decoding_refresh_type = 2;
        params.gop_params.gop_preset_idx = 2;
        params.rot_degree = MC_CCW_0;
        params.mir_direction = MC_DIRECTION_NONE;
        params.frame_cropping_flag = FALSE;
        codec_ctx[i].video_enc_params = params;
    }

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    for (i = 0; i < g_mx_thread_num; i++) {
        // Setup muxing context
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s_%d_%d_%d_%d%s",
                "output_encoding_video", g_mx_bit_rate, g_mx_frame_rate, g_mx_intra_period, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s_%d_%d_%d%s",
                "output_encoding_video", g_mx_bit_rate, g_mx_frame_rate, g_mx_intra_period, ".mp4");
        
        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);
        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].codec_ctx = &codec_ctx[i];
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].video_stream = &video_stream;
        ctx[i].subtitle_stream = &subtitle_stream;
        ctx[i].stability_test = g_mx_stability_test;
        ctx[i].duration = g_mx_run_time;
        ctx[i].input_iv_file_name = (char*)kInputVideoFile;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_encoding_and_muxing_video,
            (void*)&ctx[i]);
    }
    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_hb_mm_mx_probe_repair_stream) {
    pthread_t thid[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    int i;
    char outputFileName[g_mx_thread_num][256];
    // char outputSuffix[g_mx_thread_num] = "repaired";
    MediaMuxerTestContext mmt_ctx[g_mx_thread_num];

    for (i = 0; i < g_mx_thread_num; i++) {
        memset(&mmt_ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        if (g_mx_thread_num > 1)
            snprintf(outputFileName[i], MAX_FILE_PATH, "%s_%d_repaired.mp4",
                "output", i);
        else
            snprintf(outputFileName[i], MAX_FILE_PATH, "%s_repaired.mp4",
                "output");

        mmt_ctx[i].input_iv_file_name = (char*)kInputVideoFile;
        mmt_ctx[i].output_file_name = outputFileName[i];
        test_info(TAG, "input file = %s", mmt_ctx[i].input_iv_file_name);
        test_info(TAG, "output file = %s", mmt_ctx[i].output_file_name);

        pthread_create(&thid[i], NULL,
            (void* (*)(void*))do_sync_probe_repair_func,
            (void*)&mmt_ctx[i]);
    }

    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thid[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thid[i], (intptr_t)retval[i]);
    }
}

// no need to run, recorder will cover
TEST_F(MediaMuxerTest, test_get_vpm_data_encoding_and_muxing_case_video) {
    hb_s32 ret = 0;
    int32_t i;
    pthread_t thread_id[MAX_THREAD_NUM];
    void* retval[MAX_THREAD_NUM];
    char output_file[MAX_THREAD_NUM][256];
    media_codec_context_t codec_ctx[MAX_THREAD_NUM];
    mc_video_codec_enc_params_t video_params;
    media_muxer_context_t muxer_ctx[MAX_THREAD_NUM];

    ret = startVIO();
    ASSERT_EQ(ret, (int32_t)0);

    for (i = 0; i < g_mx_pipeline_num; i++) {
        // Setup video context
        memset(&codec_ctx[i], 0x00, sizeof(media_codec_context_t));
        memset(&video_params, 0x00, sizeof(mc_video_codec_enc_params_t));
        codec_ctx[i].codec_id = static_cast<media_codec_id_t>(g_mx_video_codec_id);
        codec_ctx[i].encoder = TRUE;
        video_params.width = g_mx_width;
        video_params.height = g_mx_height;
        video_params.pix_fmt = MC_PIXEL_FORMAT_NV12;
        video_params.frame_buf_count = 5;
        video_params.external_frame_buf = TRUE;
        video_params.bitstream_buf_count = 5;
        if (codec_ctx[i].codec_id == MEDIA_CODEC_ID_H264) {
            video_params.rc_params.mode = MC_AV_RC_MODE_H264CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i], &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h264_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h264_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h264_cbr_params.intra_period = g_mx_intra_period;
        }
        else {
            video_params.rc_params.mode = MC_AV_RC_MODE_H265CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i], &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h265_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h265_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h265_cbr_params.intra_period = g_mx_intra_period;
        }
        
        video_params.gop_params.decoding_refresh_type = 2;
        video_params.gop_params.gop_preset_idx = 2;
        video_params.rot_degree = MC_CCW_0;
        video_params.mir_direction = MC_DIRECTION_NONE;
        video_params.frame_cropping_flag = FALSE;
        codec_ctx[i].video_enc_params = video_params;
    }

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    for (i = 0; i < g_mx_pipeline_num; i++) {
        // Setup muxing context
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_pipeline_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s_%d%s",
                "output_get_vpm_data_encoding_video", i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s",
                "output_get_vpm_data_encoding_video", ".mp4");
        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);

        MediaMuxerTestContext ctx[MAX_THREAD_NUM];
        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].codec_ctx = &codec_ctx[i];
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].video_stream = &video_stream;
        ctx[i].subtitle_stream = &subtitle_stream;
        ctx[i].pipeline_num = i;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_start_vio_muxing_func_video,
            (void*)&ctx[i]);
    }

    for (i = 0; i < g_mx_pipeline_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

// TEST_F(MediaMuxerTest, test_stability_muxing_case) {
// 	hb_s32 ret = 0;
// 	char input_file_name[256];
// 	char output_file_name[256];
// 	char inputSuffix[MAX_FILE_PATH] = "yuv420p.yuv";
// 	char outputSuffix[MAX_FILE_PATH] = "tmp.mp4";
// 	snprintf(output_file_name, MAX_FILE_PATH, "%s%s",
//        mVideoOutputSpecPrefix, outputSuffix);
// 	snprintf(input_file_name, MAX_FILE_PATH, "%s%s",
//        mVideoInputSpecPrefix, inputSuffix);

// 	// Setup codec context
// 	mc_video_codec_enc_params_t* params;
// 	media_codec_context_t codec_ctx;
// 	memset(&codec_ctx, 0x00, sizeof(media_codec_context_t));
// 	codec_ctx.codec_id = mTestCodec
//        ? MEDIA_CODEC_ID_H264 : MEDIA_CODEC_ID_H265;
// 	codec_ctx.encoder = TRUE;
// 	params = &codec_ctx.video_enc_params;
// 	params->width = mGlobalwidth;
// 	params->height = mGlobalheight;
// 	params->pix_fmt = mGlobalPixFmt;
// 	params->frame_buf_count = 5;
// 	params->external_frame_buf = FALSE;
// 	params->bitstream_buf_count = 5;
// 	if (codec_ctx.codec_id == MEDIA_CODEC_ID_H264) {
//        params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
//        ret = hb_mm_mc_get_rate_control_config(&codec_ctx, &params->rc_params);
//        ASSERT_EQ(ret, (int32_t)0);
//        params->rc_params.h264_cbr_params.bit_rate = 1000;
//        params->rc_params.h264_cbr_params.frame_rate = 30;
//        params->rc_params.h264_cbr_params.intra_period = 120;
// 	}
// 	else {
//        params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
//        ret = hb_mm_mc_get_rate_control_config(&codec_ctx, &params->rc_params);
//        ASSERT_EQ(ret, (int32_t)0);
//        params->rc_params.h265_cbr_params.bit_rate = 1000;
//        params->rc_params.h265_cbr_params.frame_rate = 60;
//        params->rc_params.h265_cbr_params.intra_period = 120;
// 	}
// 	params->gop_params.decoding_refresh_type = 2;
// 	params->gop_params.gop_preset_idx = 2;
// 	params->rot_degree = MC_CCW_0;
// 	params->mir_direction = MC_DIRECTION_NONE;
// 	params->frame_cropping_flag = FALSE;

// 	// Setup muxing context
// 	media_muxer_context_t muxer_ctx;
// 	memset(&muxer_ctx, 0x00, sizeof(media_muxer_context_t));
// 	ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx), 0);
// 	muxer_ctx.output_file_name = output_file_name;
// 	mx_stream_params_t video_stream;
// 	memset(&video_stream, 0x00, sizeof(mx_stream_params_t));
// 	video_stream.codec_id = codec_ctx.codec_id;
// 	video_stream.video_params.pix_fmt = params->pix_fmt;
// 	video_stream.video_params.width = params->width;
// 	video_stream.video_params.height = params->height;
// 	if (video_stream.codec_id == MEDIA_CODEC_ID_H264) {
//        video_stream.video_params.bit_rate = params->rc_params.h264_cbr_params.bit_rate;
//        video_stream.video_params.frame_rate = params->rc_params.h264_cbr_params.intra_period;
//        video_stream.video_params.intra_period = params->rc_params.h264_cbr_params.intra_period;
// 	}
// 	else {
//        video_stream.video_params.bit_rate = params->rc_params.h265_cbr_params.bit_rate;
//        video_stream.video_params.frame_rate = params->rc_params.h265_cbr_params.intra_period;
//        video_stream.video_params.intra_period = params->rc_params.h265_cbr_params.intra_period;
// 	}
// 	video_stream.numerator = 1;
// 	video_stream.denominator = 90000;
// 	MediaMuxerTestContext ctx;
// 	memset(&ctx, 0x00, sizeof(ctx));
// 	ctx.codec_ctx = &codec_ctx;
// 	ctx.muxer_ctx = &muxer_ctx;
// 	ctx.video_stream = &video_stream;
// 	ctx.input_file_name = input_file_name;
// 	ctx.output_file_name = output_file_name;
// 	ctx.stability_test = 1;
// 	ctx.duration = mTestTime;
// 	do_sync_encoding_and_muxing(&ctx);
// }

#if 0
static void init_audio_stream(mx_stream_params_t* audio_stream) {
    memset(audio_stream, 0x00, sizeof(mx_stream_params_t));
    audio_stream->codec_id = (media_codec_id_t)g_mx_audio_id;
    audio_stream->audio_params.bit_rate = g_mx_bit_rate;
    audio_stream->audio_params.sample_fmt = (mc_audio_sample_format_t)g_mx_sample_fmt;
    audio_stream->audio_params.sample_rate = (mc_audio_sample_rate_t)g_mx_sample_rate;
    audio_stream->audio_params.channel_layout = (mc_audio_channel_layout_t)g_mx_channel_layout;
    audio_stream->audio_params.channels = g_mx_channels;
}

static void do_sync_encoding_and_muxing_audio(void* arg) {
    hb_s32 ret = 0;
    FILE* infp;
    Uint64 last_time = 0;
    Uint64 cur_time = 0;
    int nomore_input = 0;
    int last_stream = 0;
    int step = 0;
    MediaMuxerTestContext* ctx = reinterpret_cast<MediaMuxerTestContext*>(arg);
    ASSERT_NE(ctx, nullptr);
    media_codec_context_t* codCtx = ctx->codec_ctx;
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* audio_stream = ctx->audio_stream;
    char* input_ia_file_name = ctx->input_ia_file_name;
    ASSERT_NE(codCtx, nullptr);
    ASSERT_NE(muxCtx, nullptr);
    ASSERT_NE(input_ia_file_name, nullptr);

    infp = fopen(input_ia_file_name, "rb");
    ASSERT_NE(infp, nullptr);

    if (!audio_stream) {
        test_err(TAG, "There is no stream to muxing.");
        return;
    }
    //get current time
    last_time = osal_gettime();

    test_debug(TAG, "Step %d initialize codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_initialize(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d configure codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer audio stream(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, audio_stream);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtx, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    do {
        if (!nomore_input) {
            test_debug(TAG, "Step %d dequeue input (pid=%d, tid=%d)",
                    step++, getpid(), gettid());
            // process input buffers
            media_codec_buffer_t input_buffer;
            memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
            ret = hb_mm_mc_dequeue_input_buffer(codCtx, &input_buffer, 3000);
            test_debug(TAG, "input buffer viraddr %p phy addr %x, size = %d",
                    input_buffer.aframe_buf.vir_ptr,
                    input_buffer.aframe_buf.phy_ptr,
                    input_buffer.aframe_buf.size);

            if (!ret) {
                test_debug(TAG, "Step %d feed input (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                if (ctx->stability_test) {
                    cur_time = osal_gettime();
                    if ((cur_time - last_time) / 1000 < (uint32_t)ctx->duration) {
                        ret = fread(input_buffer.aframe_buf.vir_ptr, 1,
                            input_buffer.aframe_buf.size, infp);
                        if (ret <= 0) {
                            if (fseek(infp, 0, SEEK_SET)) {
                                test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%d)",
                                    getpid(), gettid());
                            }
                            else {
                                ret = fread(input_buffer.aframe_buf.vir_ptr, 1,
                                    input_buffer.aframe_buf.size, infp);
                                if (ret <= 0) {
                                    test_debug(TAG, "Failed to read input file (pid=%d, tid=%d)",
                                        getpid(), gettid());
                                }
                            }
                        }
                    }
                    else {
                        test_debug(TAG, "Time up(%d) (pid=%d, tid=%d)",
                            ctx->duration, getpid(), gettid());
                        ret = 0;
                    }

                    if (!ret) {
                        test_info(TAG, "There is no more input data!");
                        input_buffer.aframe_buf.frame_end = TRUE;
                        nomore_input = 1;
                    }
                }
                else {
                    int count = fread(input_buffer.aframe_buf.vir_ptr, 1,
                        input_buffer.aframe_buf.size, infp);
                    if (count < (int)input_buffer.aframe_buf.size) {
                        test_info(TAG, "There is no more input data!");
                        input_buffer.aframe_buf.frame_end = TRUE;
                        nomore_input = 1;
                        input_buffer.aframe_buf.size = 0;
                    }
                }

                ret = hb_mm_mc_queue_input_buffer(codCtx, &input_buffer, 300);
                EXPECT_EQ(ret, (hb_s32)0);
            }
            else {
                test_debug(TAG, "dequeue input buffer fail.");
                if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                    break;
            }
        }

        if (!last_stream) {
            test_debug(TAG, "Step %d dequeue output (pid=%d, tid=%d)",
                    step++, getpid(), gettid());
            // process output buffers
            media_codec_buffer_t output_buffer;
            media_codec_output_buffer_info_t info;
            memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
            memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
            ret = hb_mm_mc_dequeue_output_buffer(codCtx, &output_buffer,
                &info, 10);
            test_debug(TAG, "output bufferviraddr %p phy addr %x, size = %d",
                    output_buffer.astream_buf.vir_ptr,
                    output_buffer.astream_buf.phy_ptr,
                    output_buffer.astream_buf.size);
            if (!ret) {
                test_debug(TAG, "Step %d write output file (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                if (output_buffer.astream_buf.size) {
                    mx_stream_t mx_stream;
                    memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                    mx_stream.is_audio = 1;
                    mx_stream.vir_ptr = output_buffer.astream_buf.vir_ptr;
                    mx_stream.phy_ptr = 0;
                    mx_stream.size = output_buffer.astream_buf.size;
                    mx_stream.pts = output_buffer.astream_buf.pts;
                    mx_stream.is_key_frame = 0;
                    hb_mm_mx_write_stream(muxCtx, &mx_stream);
                }
                ret = hb_mm_mc_queue_output_buffer(codCtx, &output_buffer, 300);
                EXPECT_EQ(ret, (hb_s32)0);
                if (output_buffer.astream_buf.stream_end) {
                    test_debug(TAG, "There is no more output data!");
                    last_stream = 1;
                    break;
                }
                if (ret)
                    break;
            }
            else {
                test_debug(TAG, "dequeue output buffer fail.");
                if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
                    || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                    break;
                }
                //break;
            }
        }
    } while (TRUE);

    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_stop(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(codCtx);
    EXPECT_EQ(ret, (int32_t)0);

    if (infp)
        fclose(infp);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

static void do_sync_encoding_and_muxing_video_audio(void* arg) {
    hb_s32 ret = 0;
    FILE* infpv, * infpa;
    Uint64 last_time = 0;
    Uint64 cur_time = 0;
    int nomore_input_v = 0, nomore_input_a = 0;
    int last_stream_v = 0, last_stream_a = 0;
    int step = 0;
    AVRational tb_a, tb_b;
    MediaMuxerTestContext* ctxs = (MediaMuxerTestContext*)arg;
    MediaMuxerTestContext* ctx = &ctxs[0];
    ASSERT_NE(ctx, nullptr);
    ASSERT_NE(&ctxs[1], nullptr);
    media_codec_context_t* codCtxVideo = ctx->codec_ctx;
    media_codec_context_t* codCtxAudio = ctx[1].codec_ctx;
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* video_stream = ctx->video_stream;
    mx_stream_params_t* audio_stream = ctx->audio_stream;
    mx_stream_params_t* subtitle_stream = ctx->subtitle_stream;
    char* input_iv_file_name = ctx->input_iv_file_name;
    char* input_ia_file_name = ctx->input_ia_file_name;
    ASSERT_NE(codCtxVideo, nullptr);
    ASSERT_NE(codCtxAudio, nullptr);
    ASSERT_NE(muxCtx, nullptr);
    ASSERT_NE(input_iv_file_name, nullptr);
    ASSERT_NE(input_ia_file_name, nullptr);
    infpv = fopen(input_iv_file_name, "rb");
    ASSERT_NE(infpv, nullptr);
    infpa = fopen(input_ia_file_name, "rb");
    ASSERT_NE(infpa, nullptr);

    if (!video_stream || !audio_stream) {
        test_debug(TAG, "There is no stream to muxing.");
        return;
    }
    //get current time
    last_time = osal_gettime();

    test_debug(TAG, "Step %d initialize codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_initialize(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_initialize(codCtxAudio);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d configure codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_configure(codCtxAudio);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer video stream(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, video_stream);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer audio stream(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, audio_stream);
    ASSERT_EQ(ret, (int32_t)0);

    if (subtitle_stream) {
        test_debug(TAG, "Step %d add muxer subtitle stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitle_stream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtxVideo, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_start(codCtxAudio, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    tb_a.num = video_stream->numerator;
    tb_a.den = video_stream->denominator;
    tb_b.num = audio_stream->numerator;
    tb_b.den = audio_stream->denominator;
    test_debug(TAG, "tb_a.num=%d, tb_a.den=%d, tb_b.num=%d, tb_b.den=%d.", tb_a.num, tb_a.den, tb_b.num, tb_b.den);
    int64_t v_next_pts = 0, a_next_pts = 0;
    // int32_t count = 0;
    int test = 0;
    int ts_ret = 0;
    do {
        ts_ret = av_compare_ts(v_next_pts, tb_a, a_next_pts, tb_b);
        test_debug(TAG, "return av_compare_ts %d.", ts_ret);
        if ((!last_stream_v) && (last_stream_a || ts_ret)) {
            if (!nomore_input_v) {
                test_debug(TAG, "Step %d dequeue inputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process input buffers
                media_codec_buffer_t input_buffer;
                memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
                ret = hb_mm_mc_dequeue_input_buffer(codCtxVideo, &input_buffer, 10000);
                //EXPECT_EQ(ret, (int32_t)0);
                ASSERT_NE(ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);
                test_debug(TAG, "inputV buffer viraddr %p phy addr %x, size = %d",
                        input_buffer.vframe_buf.vir_ptr[0],
                        input_buffer.vframe_buf.phy_ptr[0],
                        input_buffer.vframe_buf.size);

                if (!ret) {
                    if (ctx->stability_test) {
                        cur_time = osal_gettime();
                        if ((cur_time - last_time) / 1000 < (uint32_t)ctx->duration) {
                            ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                                input_buffer.vframe_buf.size, infpv);
                            if (ret <= 0) {
                                if (fseek(infpv, 0, SEEK_SET)) {
                                    test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%d)",
                                        getpid(), gettid());
                                }
                                else {
                                    ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                                        input_buffer.vframe_buf.size, infpv);
                                    if (ret <= 0) {
                                        test_debug(TAG, "Failed to read input file (pid=%d, tid=%d)",
                                            getpid(), gettid());
                                    }
                                }
                            }
                        }
                        else {
                            test_debug(TAG, "Time up(%d) (pid=%d, tid=%d)",
                                ctx->duration, getpid(), gettid());
                            ret = 0;
                        }
                    }
                    else {
                        test_debug(TAG, "Step %d feed inputV (pid=%d, tid=%d)",
                                step++, getpid(), gettid());
                        ret = fread(input_buffer.vframe_buf.vir_ptr[0], 1,
                            input_buffer.vframe_buf.size, infpv);
                    }
                    if (!ret) {
                        test_debug(TAG, "There is no more inputV data!");
                        input_buffer.vframe_buf.frame_end = TRUE;
                        nomore_input_v = 1;
                    }
                    // EXPECT_EQ(ret, (int32_t)TRUE);
                    test_debug(TAG, "Step %d queue inputV (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    ret = hb_mm_mc_queue_input_buffer(codCtxVideo, &input_buffer, 100);
                    EXPECT_EQ(ret, (int32_t)0);
                }
                else {
                    test_debug(TAG, "dequeue input buffer fail.");
                    if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                        EXPECT_EQ(ret, (int32_t)0);
                        break;
                    }
                }
            }

            if (!last_stream_v) {
                test_debug(TAG, "Step %d dequeue outputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process output buffers
                media_codec_buffer_t output_buffer;
                media_codec_output_buffer_info_t info;
                memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
                memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
                ret = hb_mm_mc_dequeue_output_buffer(codCtxVideo, &output_buffer, &info, 10000);
                //EXPECT_EQ(ret, (int32_t)0);
                test_debug(TAG, "outputV bufferviraddr %p phy addr %x, size = %d",
                        output_buffer.vstream_buf.vir_ptr,
                        output_buffer.vstream_buf.phy_ptr,
                        output_buffer.vstream_buf.size);
                if (!ret) {
                    test_debug(TAG, "Step %d mux outputV buffer (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    if (!nomore_input_v) {
                        mx_stream_t mx_stream;
                        memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                        mx_stream.is_audio = 0;
                        mx_stream.vir_ptr = output_buffer.vstream_buf.vir_ptr;
                        mx_stream.phy_ptr = 0;
                        mx_stream.size = output_buffer.vstream_buf.size;
                        /* mx_stream.pts = count++;  // output_buffer.vstream_buf.pts */
                        mx_stream.pts = output_buffer.vstream_buf.pts;
                        mx_stream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mx_stream);
                        v_next_pts += video_stream->denominator / video_stream->numerator /
                            video_stream->video_params.frame_rate;
                        test_debug(TAG, "video  mx_stream.pts=%d, v_next_pts=%d.", mx_stream.pts, v_next_pts);
                        if (subtitle_stream &&
                            output_buffer.vstream_buf.size != 0) {
                            mx_stream_t mxSubStream;
                            memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                            mxSubStream.is_audio = 2;
                            mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2 ?
                                sutitle_text : sutitle_text2);
                            mxSubStream.phy_ptr = 0;
                            mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                                sizeof(sutitle_text2);
                            test++;
                            mxSubStream.pts = mx_stream.pts;
                            mxSubStream.is_key_frame = 0;
                            hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                        }
                    }
                    test_debug(TAG, "Step %d queue outputV (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    ret = hb_mm_mc_queue_output_buffer(codCtxVideo, &output_buffer, 100);
                    EXPECT_EQ(ret, (int32_t)0);
                    if (output_buffer.vstream_buf.stream_end) {
                        test_debug(TAG, "There is no more outputV data!");
                        last_stream_v = 1;
                    }
                }
                else {
                    test_debug(TAG, "dequeue output buffer fail.");
                    if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                        break;
                    }
                }
            }
        }
        else {
            if (!nomore_input_a) {
                test_debug(TAG, "Step %d dequeue inputA (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process input buffers
                media_codec_buffer_t input_buffer;
                memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
                ret = hb_mm_mc_dequeue_input_buffer(codCtxAudio, &input_buffer, 3000);
                test_debug(TAG, "inputA buffer viraddr %p phy addr %x, size = %d",
                        input_buffer.aframe_buf.vir_ptr,
                        input_buffer.aframe_buf.phy_ptr,
                        input_buffer.aframe_buf.size);

                if (!ret) {
                    test_debug(TAG, "Step %d feed inputA (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    int count = fread(input_buffer.aframe_buf.vir_ptr, 1,
                        input_buffer.aframe_buf.size, infpa);
                    if (count < (int)input_buffer.aframe_buf.size) {
                        test_debug(TAG, "There is no more input data!");
                        input_buffer.aframe_buf.frame_end = TRUE;
                        nomore_input_a = 1;
                        input_buffer.aframe_buf.size = 0;
                    }

                    ret = hb_mm_mc_queue_input_buffer(codCtxAudio, &input_buffer, 300);
                    EXPECT_EQ(ret, (hb_s32)0);
                }
                else {
                    test_debug(TAG, "dequeue input buffer fail.");
                    if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                        break;
                }
            }

            if (!last_stream_a) {
                test_debug(TAG, "Step %d dequeue outputA (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process output buffers
                media_codec_buffer_t output_buffer;
                media_codec_output_buffer_info_t info;
                memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
                memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
                ret = hb_mm_mc_dequeue_output_buffer(codCtxAudio, &output_buffer,
                    &info, 10);
                test_debug(TAG, "outputA bufferviraddr %p phy addr %x, size = %d",
                        output_buffer.astream_buf.vir_ptr,
                        output_buffer.astream_buf.phy_ptr,
                        output_buffer.astream_buf.size);
                if (!ret) {
                    test_debug(TAG, "Step %d write outputA file (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    if (!nomore_input_a) {
                        mx_stream_t mx_stream;
                        memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                        mx_stream.is_audio = 1;
                        mx_stream.vir_ptr = output_buffer.astream_buf.vir_ptr;
                        mx_stream.phy_ptr = 0;
                        mx_stream.size = output_buffer.astream_buf.size;
                        mx_stream.pts = output_buffer.astream_buf.pts;
                        mx_stream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mx_stream);
                        a_next_pts += codCtxAudio->audio_enc_params.frame_size / sample_fmt_size[codCtxAudio->audio_enc_params.sample_fmt];
                        test_debug(TAG, "audio  mx_stream.pts=%d, a_next_pts=%d.", mx_stream.pts, a_next_pts);
                    }
                    ret = hb_mm_mc_queue_output_buffer(codCtxAudio, &output_buffer, 300);
                    EXPECT_EQ(ret, (hb_s32)0);
                    if (output_buffer.astream_buf.stream_end) {
                        test_debug(TAG, "There is no more outputA data!");
                        last_stream_a = 1;
                    }
                }
                else {
                    test_debug(TAG, "dequeue output buffer fail.");
                    if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
                        EXPECT_EQ(ret, (int32_t)0);
                        break;
                    }
                }
            }
        }
    } while (!last_stream_v && !last_stream_a);


    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);
    test_debug(TAG, "hb_mm_mx_stop");


    ret = hb_mm_mc_stop(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);
    test_debug(TAG, "hb_mm_mc_stop V");

    ret = hb_mm_mc_stop(codCtxAudio);
    EXPECT_EQ(ret, (int32_t)0);
    test_debug(TAG, "hb_mm_mc_stop A");

    ret = hb_mm_mc_release(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);
    test_debug(TAG, "hb_mm_mc_release V");

    ret = hb_mm_mc_release(codCtxAudio);
    EXPECT_EQ(ret, (int32_t)0);
    test_debug(TAG, "hb_mm_mc_release A");

    test_debug(TAG, "fclose");
    if (infpv)
        fclose(infpv);
    if (infpa)
        fclose(infpa);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

static void do_sync_start_vio_muxing_func_video_audio(void* arg) {
    hb_s32 ret = 0, vio_ret;
    FILE* infpa;
    //Uint64 last_time = 0;
    //Uint64 cur_time = 0;
    Uint64 time_end = 0;
    int nomore_input_v = 0, nomore_input_a = 0;
    int last_stream_v = 0, last_stream_a = 0;
    struct timeval work_begin, work_end;
    int step = 0;
    AVRational tb_a, tb_b;
    MediaMuxerTestContext* ctxs = (MediaMuxerTestContext*)arg;
    MediaMuxerTestContext* ctx = &ctxs[0];
    ASSERT_NE(ctx, nullptr);
    ASSERT_NE(&ctxs[1], nullptr);
    media_codec_context_t* codCtxVideo = ctx->codec_ctx;
    media_codec_context_t* codCtxAudio = ctx[1].codec_ctx;
    media_muxer_context_t* muxCtx = ctx->muxer_ctx;
    mx_stream_params_t* video_stream = ctx->video_stream;
    mx_stream_params_t* audio_stream = ctx->audio_stream;
    mx_stream_params_t* subtitle_stream = ctx->subtitle_stream;
    char* input_ia_file_name = ctx->input_ia_file_name;
    ASSERT_NE(codCtxVideo, nullptr);
    ASSERT_NE(codCtxAudio, nullptr);
    ASSERT_NE(muxCtx, nullptr);
    test_debug(TAG, "input_ia_file_name:%s", input_ia_file_name);
    ASSERT_NE(input_ia_file_name, nullptr);
    infpa = fopen(input_ia_file_name, "rb");
    ASSERT_NE(infpa, nullptr);
 
    if (!video_stream || !audio_stream) {
        test_err(TAG, "There is no stream to muxing.");
        return;
    }
    // get current time
    //last_time = osal_gettime();

    test_debug(TAG, "Step %d initialize codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_initialize(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_initialize(codCtxAudio);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d configure codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mc_configure(codCtxVideo);
    ASSERT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_configure(codCtxAudio);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d start codec(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(codCtxVideo, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_start(codCtxAudio, &startup_params);
    EXPECT_EQ(ret, (int32_t)0);

    struct timeval loop_begin, loop_end;
    if (g_mx_loop_api_test) {
        gettimeofday(&loop_begin, NULL);
    }
INITLOOP:
    test_debug(TAG, "Step %d initialize muxer (pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_initialize(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer video stream(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, video_stream);
    ASSERT_EQ(ret, (int32_t)0);

    test_debug(TAG, "Step %d add muxer audio stream(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_add_stream(muxCtx, audio_stream);
    ASSERT_EQ(ret, (int32_t)0);

    if (subtitle_stream) {
        test_debug(TAG, "Step %d add muxer subtitle stream(pid=%d, tid=%d)",
                step++, getpid(), gettid());
        ret = hb_mm_mx_add_stream(muxCtx, subtitle_stream);
        ASSERT_EQ(ret, (int32_t)0);
    }

    test_debug(TAG, "Step %d start muxer(pid=%d, tid=%d)",
            step++, getpid(), gettid());
    ret = hb_mm_mx_start(muxCtx);
    ASSERT_EQ(ret, (int32_t)0);

    tb_a.num = video_stream->numerator;
    tb_a.den = video_stream->denominator;
    tb_b.num = audio_stream->numerator;
    tb_b.den = audio_stream->denominator;
    int64_t v_next_pts = 0, a_next_pts = 0;
    // int32_t count = 0;
    int test = 0;
    pym_buffer_v2_t pym_buf;
    gettimeofday(&work_begin, NULL);
    do {
        if ((!last_stream_v) && (last_stream_a ||
            av_compare_ts(v_next_pts, tb_a, a_next_pts, tb_b))) {
            if (!nomore_input_v) {
                memset(&pym_buf, 0x00, sizeof(pym_buffer_v2_t));
                vio_ret = hb_vio_get_data(ctx->pipeline_num, HB_VIO_PYM_DATA_V2,
                    &pym_buf);
                if (vio_ret == -24) {
                    test_debug(TAG, "pipe (%d) get data feil with error -24!", ctx->pipeline_num);
                    usleep(20 * 1000);
                    continue;
                }
                EXPECT_EQ(vio_ret, (int32_t)0);
                gettimeofday(&work_end, NULL);
                int32_t times = (work_end.tv_sec - work_begin.tv_sec) +
                    (work_end.tv_usec - work_begin.tv_usec) / 1000000;
                if (times > g_mx_run_time)
                    time_end = 1;
                test_debug(TAG, "Step %d dequeue inputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process input buffers
                media_codec_buffer_t input_buffer;
                memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
                ret = hb_mm_mc_dequeue_input_buffer(codCtxVideo, &input_buffer, 3000);
                EXPECT_EQ(ret, (int32_t)0);
                ASSERT_NE(ret, (int32_t)HB_MEDIA_ERR_UNKNOWN);
                test_debug(TAG, "inputV buffer viraddr %p phy addr %x, size = %d",
                        input_buffer.vframe_buf.vir_ptr[0],
                        input_buffer.vframe_buf.phy_ptr[0],
                        input_buffer.vframe_buf.size);

                if (!ret) {
                    test_debug(TAG, "Step %d feed inputV (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    for (int j = 0; j < 3; j++) {
                        input_buffer.vframe_buf.vir_ptr[j] = (hb_u8*)pym_buf.src_out.addr[j];
                        input_buffer.vframe_buf.phy_ptr[j] = pym_buf.src_out.paddr[j];
                        input_buffer.vframe_buf.fd[j] = pym_buf.pym_img_info.fd[j];
                    }
                    //input_buffer.vframe_buf.size = 0;
                    //for (int j = 0; j < data.img_info.planeCount; j++) {
                    //	input_buffer.vframe_buf.size += data.img_info.size[j];
                    //}
                    if (time_end) {
                        test_debug(TAG, "There is no more inputV data!");
                        input_buffer.vframe_buf.frame_end = TRUE;
                        nomore_input_v = 1;
                    }
                    //EXPECT_EQ(ret, (int32_t)TRUE);

                    test_debug(TAG, "Step %d queue inputV (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    ret = hb_mm_mc_queue_input_buffer(codCtxVideo, &input_buffer, 100);
                    EXPECT_EQ(ret, (int32_t)0);
                }
                else {
                    test_debug(TAG, "dequeue input buffer fail.");
                    if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                        break;
                }
            }

            if (!last_stream_v) {
                test_debug(TAG, "Step %d dequeue outputV (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process output buffers
                media_codec_buffer_t output_buffer;
                media_codec_output_buffer_info_t info;
                memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
                memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
                ret = hb_mm_mc_dequeue_output_buffer(codCtxVideo, &output_buffer, &info, 3000);
                EXPECT_EQ(ret, (int32_t)0);
                test_debug(TAG, "outputV bufferviraddr %p phy addr %x, size = %d",
                        output_buffer.vstream_buf.vir_ptr,
                        output_buffer.vstream_buf.phy_ptr,
                        output_buffer.vstream_buf.size);
                if (!ret) {
                    test_debug(TAG, "Step %d mux outputV buffer (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    if (!nomore_input_v) {
                        mx_stream_t mx_stream;
                        memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                        mx_stream.is_audio = 0;
                        mx_stream.vir_ptr = output_buffer.vstream_buf.vir_ptr;
                        mx_stream.phy_ptr = 0;
                        mx_stream.size = output_buffer.vstream_buf.size;
                        /* mx_stream.pts = count++;  // output_buffer.vstream_buf.pts */
                        mx_stream.pts = output_buffer.vstream_buf.pts;  // output_buffer.vstream_buf.pts
                        mx_stream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mx_stream);
                        v_next_pts += video_stream->denominator / video_stream->numerator
                            / video_stream->video_params.frame_rate;
                        if (subtitle_stream &&
                            output_buffer.vstream_buf.size != 0) {
                            mx_stream_t mxSubStream;
                            memset(&mxSubStream, 0x00, sizeof(mx_stream_t));
                            mxSubStream.is_audio = 2;
                            mxSubStream.vir_ptr = reinterpret_cast<hb_u8*>(test % 2 ?
                                sutitle_text : sutitle_text2);
                            mxSubStream.phy_ptr = 0;
                            mxSubStream.size = test % 2 ? sizeof(sutitle_text) :
                                sizeof(sutitle_text2);
                            test++;
                            /* mxSubStream.pts = count; */
                            mxSubStream.pts = mx_stream.pts;
                            mxSubStream.is_key_frame = 0;
                            hb_mm_mx_write_stream(muxCtx, &mxSubStream);
                        }
                    }
                    test_debug(TAG, "Step %d queue outputV (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    //debug
                    //if (output_buffer.vstream_buf.size > 0 && !ctx->stability_test)
                    //    fwrite(output_buffer.vstream_buf.vir_ptr, output_buffer.vstream_buf.size, 1, output_fp_v);
                    //debug
                    ret = hb_mm_mc_queue_output_buffer(codCtxVideo, &output_buffer, 100);
                    EXPECT_EQ(ret, (int32_t)0);
                    hb_vio_free_pymbuf(ctx->pipeline_num, HB_VIO_PYM_DATA_V2, &pym_buf);
                    if (output_buffer.vstream_buf.stream_end) {
                        test_debug(TAG, "There is no more outputV data!");
                        last_stream_v = 1;
                    }
                }
                else {
                    test_debug(TAG, "dequeue output buffer fail.");
                    if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                        break;
                    }
                }
            }
        }
        else {
            if (!nomore_input_a) {
                test_debug(TAG, "Step %d dequeue inputA (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process input buffers
                media_codec_buffer_t input_buffer;
                memset(&input_buffer, 0x00, sizeof(media_codec_buffer_t));
                ret = hb_mm_mc_dequeue_input_buffer(codCtxAudio, &input_buffer, 3000);
                test_debug(TAG, "inputA buffer viraddr %p phy addr %x, size = %d",
                        input_buffer.aframe_buf.vir_ptr,
                        input_buffer.aframe_buf.phy_ptr,
                        input_buffer.aframe_buf.size);

                if (!ret) {
                    test_debug(TAG, "Step %d feed inputA (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    int count = fread(input_buffer.aframe_buf.vir_ptr, 1,
                        input_buffer.aframe_buf.size, infpa);
                    if (count < (int)input_buffer.aframe_buf.size) {
                        test_info(TAG, "There is no more input data!");
                        input_buffer.aframe_buf.frame_end = TRUE;
                        nomore_input_a = 1;
                        input_buffer.aframe_buf.size = 0;
                    }

                    ret = hb_mm_mc_queue_input_buffer(codCtxAudio, &input_buffer, 300);
                    EXPECT_EQ(ret, (hb_s32)0);
                }
                else {
                    test_debug(TAG, "dequeue input buffer fail.");
                    if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
                        break;
                }
            }

            if (!last_stream_a) {
                test_debug(TAG, "Step %d dequeue outputA (pid=%d, tid=%d)",
                        step++, getpid(), gettid());
                // process output buffers
                media_codec_buffer_t output_buffer;
                media_codec_output_buffer_info_t info;
                memset(&output_buffer, 0x00, sizeof(media_codec_buffer_t));
                memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
                ret = hb_mm_mc_dequeue_output_buffer(codCtxAudio, &output_buffer,
                    &info, 10);
                test_debug(TAG, "outputA bufferviraddr %p phy addr %x, size = %d",
                        output_buffer.astream_buf.vir_ptr,
                        output_buffer.astream_buf.phy_ptr,
                        output_buffer.astream_buf.size);
                if (!ret) {
                    test_debug(TAG, "Step %d write outputA file (pid=%d, tid=%d)",
                            step++, getpid(), gettid());
                    if (!nomore_input_a) {
                        mx_stream_t mx_stream;
                        memset(&mx_stream, 0x00, sizeof(mx_stream_t));
                        mx_stream.is_audio = 1;
                        mx_stream.vir_ptr = output_buffer.astream_buf.vir_ptr;
                        mx_stream.phy_ptr = 0;
                        mx_stream.size = output_buffer.astream_buf.size;
                        /* mx_stream.pts = count++; // output_buffer.astream_buf.pts; */
                        mx_stream.pts = output_buffer.astream_buf.pts; // output_buffer.astream_buf.pts;
                        //debug
                        test_debug(TAG, "audio pts: %ld", mx_stream.pts);
                        //debug
                        //if (mx_stream.pts < 0) {
                        //    mx_stream.pts = 0;
                        //}
                        mx_stream.is_key_frame = 0;
                        hb_mm_mx_write_stream(muxCtx, &mx_stream);
                        //a_next_pts += audio_stream->denominator / audio_stream->numerator
                        //    / audio_stream->audio_params.sample_rate;
                        a_next_pts += codCtxAudio->audio_enc_params.frame_size / sample_fmt_size[codCtxAudio->audio_enc_params.sample_fmt];
                        //debug
                        //if (output_buffer.astream_buf.size > 0 && !ctx->stability_test)
                        //    fwrite(output_buffer.astream_buf.vir_ptr, output_buffer.astream_buf.size, 1, output_fp_a);
                        //debug
                    }
                    ret = hb_mm_mc_queue_output_buffer(codCtxAudio, &output_buffer, 300);
                    EXPECT_EQ(ret, (hb_s32)0);
                    if (output_buffer.astream_buf.stream_end) {
                        test_debug(TAG, "There is no more outputA data!");
                        last_stream_a = 1;
                    }
                }
                else {
                    test_debug(TAG, "dequeue output buffer fail.");
                    if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
                        || ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
                        break;
                    }
                    //break;
                }
            }
        }
    } while (!last_stream_v || !last_stream_a);

    ret = hb_mm_mx_stop(muxCtx);
    EXPECT_EQ(ret, (int32_t)0);

    if (g_mx_loop_api_test) {
        gettimeofday(&loop_end, NULL);
        int32_t times = (loop_end.tv_sec - loop_begin.tv_sec) +
            (loop_end.tv_usec - loop_begin.tv_usec) / 1000000;
        if (times < g_mx_loop_api_test * 3600) {
            fseek(infpa, SEEK_SET, 0);
            time_end = 0;
            goto INITLOOP;
        }
    }

    ret = hb_mm_mc_stop(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_stop(codCtxAudio);
    EXPECT_EQ(ret, (int32_t)0);

    ret = hb_mm_mc_release(codCtxVideo);
    EXPECT_EQ(ret, (int32_t)0);
    ret = hb_mm_mc_release(codCtxAudio);
    EXPECT_EQ(ret, (int32_t)0);

    if (infpa)
        fclose(infpa);
    char* md5_value = g_mc_md5;
	if (strlen(md5_value) != 0) {
		EXPECT_EQ(compare_md5_value(MD5_SIZE, md5_value, muxCtx->output_file_name), 1);
	}
}

TEST_F(MediaMuxerTest, test_stream_muxing_case_audio) {
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];
    char agreement[10];

    mx_stream_params_t audio_stream;
    init_audio_stream(&audio_stream);

    // Setup muxing context
    media_muxer_context_t muxer_ctx[g_mx_thread_num];
    MediaMuxerTestContext ctx[g_mx_thread_num];
    for (i = 0; i < g_mx_thread_num; i++) {
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d_%d_%d_%d_%d_%d%s",
                "output_", agreement, g_mx_bit_rate, g_mx_sample_fmt, g_mx_sample_rate, g_mx_channel_layout, g_mx_channels, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d_%d_%d_%d_%d%s",
                "output_", agreement, g_mx_bit_rate, g_mx_sample_fmt, g_mx_sample_rate, g_mx_channel_layout, g_mx_channels, ".mp4");
        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);
        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].audio_stream = &audio_stream;
        ctx[i].input_ia_file_name = kInputAudioFile;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_stream_muxing_func,
            (void*)&ctx[i]);
    }
    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_encoding_and_muxing_case_audio) {
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];
    media_codec_context_t codec_ctx[g_mx_thread_num];
    mc_audio_codec_enc_params_t params;
    char agreement[10];
    mc_flac_enc_config_t config_flac[MAX_THREAD_NUM];
    mc_aac_enc_config_t config_aac[MAX_THREAD_NUM];
    test_info(TAG, "thread_num = %d", g_mx_thread_num);
    media_muxer_context_t muxer_ctx[MAX_THREAD_NUM];
    for (i = 0; i < g_mx_thread_num; i++) {
        memset(&codec_ctx[i], 0x00, sizeof(media_codec_context_t));
        memset(&params, 0x00, sizeof(mc_audio_codec_enc_params_t));
        codec_ctx[i].codec_id = (media_codec_id_t)g_mx_audio_id;
        codec_ctx[i].encoder = TRUE;
        params.bit_rate = 16000;
        params.frame_buf_count = 5;
        params.packet_count = 5;
        params.sample_fmt = (mc_audio_sample_format_t)g_mx_sample_fmt;
        params.sample_rate = (mc_audio_sample_rate_t)g_mx_sample_rate;
        params.channel_layout = (mc_audio_channel_layout_t)g_mx_channel_layout;
        params.channels = g_mx_channels;
        switch (g_mx_audio_id) {
            case 4: {
                config_flac[i].profile = MC_FLAC_LPC_TYPE_DEFAULT;
                config_flac[i].compression_level = 2;
                params.enc_config = &config_flac[i];
                break;
            }
            case 9: {
                config_aac[i].profile = MC_AAC_PROFILE_MAIN;
                config_aac[i].type = MC_AAC_DATA_TYPE_ADTS;
                params.enc_config = &config_aac[i];
            }
            default:
                test_err(TAG, "g_mx_audio_id:%s is err", g_mx_audio_id);
                break;
        }
        codec_ctx[i].audio_enc_params = params;
    }

    mx_stream_params_t audio_stream;
    init_audio_stream(&audio_stream);
    audio_stream.numerator = 1;
    audio_stream.denominator = g_mx_sample_rate;

    switch (audio_stream.codec_id) {
        case MEDIA_CODEC_ID_FLAC:
            snprintf(agreement, sizeof(agreement), "%s", "flac");
            break;
        case MEDIA_CODEC_ID_AAC:
            snprintf(agreement, sizeof(agreement), "%s", "aac");
            break;
        default:
            test_err(TAG, "audio_stream.codec_id:%s is err", audio_stream.codec_id);
            break;
    }
    MediaMuxerTestContext ctx[g_mx_thread_num];
    for (i = 0; i < g_mx_thread_num; i++) {
        // Setup muxing context
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d%s",
                "output_encoding_", agreement, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s%s",
                "output_encoding_", agreement, ".mp4");
        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);

        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].codec_ctx = &codec_ctx[i];
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].audio_stream = &audio_stream;
        ctx[i].input_ia_file_name = kInputAudioFile;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_encoding_and_muxing_audio,
            (void*)&ctx[i]);
    }

    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_stream_muxing_case_video_and_audio) {
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];
    char agreement[10];

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t audio_stream;
    init_audio_stream(&audio_stream);

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    switch (audio_stream.codec_id) {
        case MEDIA_CODEC_ID_FLAC:
            snprintf(agreement, sizeof(agreement), "%s", "flac");
            break;
        case MEDIA_CODEC_ID_AAC:
            snprintf(agreement, sizeof(agreement), "%s", "aac");
            break;
        default:
            test_err(TAG, "audio_stream.codec_id:%s is err", audio_stream.codec_id);
            break;
    }

    // Setup muxing context
    media_muxer_context_t muxer_ctx[g_mx_thread_num];
    MediaMuxerTestContext ctx[g_mx_thread_num];
    for (i = 0; i < g_mx_thread_num; i++) {
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d%s",
                "output_h265_", agreement, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s%s",
                "output_h265_", agreement, ".mp4");
        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);

        memset(&ctx[i], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i].muxer_ctx = &muxer_ctx[i];
        ctx[i].video_stream = &video_stream;
        ctx[i].audio_stream = &audio_stream;
        ctx[i].subtitle_stream = &subtitle_stream;
        ctx[i].input_iv_file_name = kInputVideoFile;
        ctx[i].input_ia_file_name = kInputAudioFile;

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_stream_muxing_func,
            (void*)&ctx[i]);
    }
    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld", thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_encoding_and_muxing_case_video_audio) {
    hb_s32 ret = 0;
    int32_t i;
    pthread_t thread_id[g_mx_thread_num];
    void* retval[g_mx_thread_num];
    char output_file[g_mx_thread_num][256];
    media_codec_context_t codec_ctx[g_mx_thread_num][2];
    mc_video_codec_enc_params_t video_params;
    mc_audio_codec_enc_params_t audio_params;
    mc_flac_enc_config_t flac_config[MAX_THREAD_NUM];
    mc_aac_enc_config_t aac_config[MAX_THREAD_NUM];
    media_muxer_context_t muxer_ctx[MAX_THREAD_NUM];
    char agreement[10];

    for (i = 0; i < g_mx_thread_num; i++) {
        // Setup video context
        memset(&codec_ctx[i][0], 0x00, sizeof(media_codec_context_t));
        memset(&video_params, 0x00, sizeof(mc_video_codec_enc_params_t));
        codec_ctx[i][0].codec_id = static_cast<media_codec_id_t>(g_mx_video_codec_id);
        codec_ctx[i][0].encoder = TRUE;
        video_params.width = g_mx_width;
        video_params.height = g_mx_height;
        video_params.pix_fmt = mpixfmt;
        video_params.frame_buf_count = 5;
        video_params.external_frame_buf = FALSE;
        video_params.bitstream_buf_count = 5;
        if (codec_ctx[i][0].codec_id == MEDIA_CODEC_ID_H264) {
            video_params.rc_params.mode = MC_AV_RC_MODE_H264CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i][0], &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h264_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h264_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h264_cbr_params.intra_period = g_mx_intra_period;
        }
        else {
            video_params.rc_params.mode = MC_AV_RC_MODE_H265CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i][0], &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h265_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h265_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h265_cbr_params.intra_period = g_mx_intra_period;
        }
        video_params.gop_params.decoding_refresh_type = 2;
        video_params.gop_params.gop_preset_idx = 2;
        video_params.rot_degree = MC_CCW_0;
        video_params.mir_direction = MC_DIRECTION_NONE;
        video_params.frame_cropping_flag = FALSE;
        codec_ctx[i][0].video_enc_params = video_params;

        // Setup audio context
        memset(&codec_ctx[i][1], 0x00, sizeof(media_codec_context_t));
        memset(&audio_params, 0x00, sizeof(mc_audio_codec_enc_params_t));
        codec_ctx[i][1].codec_id = (media_codec_id_t)g_mx_audio_id;
        codec_ctx[i][1].encoder = TRUE;
        audio_params.bit_rate = 16000;
        audio_params.frame_buf_count = 5;
        audio_params.packet_count = 5;
        audio_params.sample_fmt =
            (mc_audio_sample_format_t)g_mx_sample_fmt;
        audio_params.sample_rate =
            (mc_audio_sample_rate_t)g_mx_sample_rate;
        audio_params.channel_layout =
            (mc_audio_channel_layout_t)g_mx_channel_layout;
        audio_params.channels = g_mx_channels;
        switch (g_mx_audio_id) {
        case 4: {
            flac_config[i].profile = MC_FLAC_LPC_TYPE_DEFAULT;
            flac_config[i].compression_level = 2;
            audio_params.enc_config = &flac_config[i];
            break;
        }
        case 9: {
            aac_config[i].profile = MC_AAC_PROFILE_MAIN;
            aac_config[i].type = MC_AAC_DATA_TYPE_ADTS;
            audio_params.enc_config = &aac_config[i];
        }
        default:
            test_err(TAG, "g_mx_audio_id:%s is err", g_mx_audio_id);
            break;
        }
        codec_ctx[i][1].audio_enc_params = audio_params;
    }

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t audio_stream;
    init_audio_stream(&audio_stream);
    audio_stream.numerator = 1;
    audio_stream.denominator = g_mx_sample_rate;

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    switch (audio_stream.codec_id) {
    case MEDIA_CODEC_ID_FLAC:
        snprintf(agreement, sizeof(agreement), "%s", "flac");
        break;
    case MEDIA_CODEC_ID_AAC:
        snprintf(agreement, sizeof(agreement), "%s", "aac");
        break;
    default:
        test_err(TAG, "audio_stream.codec_id:%s is err", audio_stream.codec_id);
        break;
    }
    MediaMuxerTestContext ctx[g_mx_thread_num][2];
    for (i = 0; i < g_mx_thread_num; i++) {
        // Setup muxing context
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_thread_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d%s",
                "output_encoding_h265_", agreement, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s%s",
                "output_encoding_h265_", agreement, ".mp4");

        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);
        memset(&ctx[i][0], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i][0].codec_ctx = &codec_ctx[i][0];
        ctx[i][0].muxer_ctx = &muxer_ctx[i];
        ctx[i][0].video_stream = &video_stream;
        ctx[i][0].audio_stream = &audio_stream;
        ctx[i][0].subtitle_stream = &subtitle_stream;
        ctx[i][0].input_iv_file_name = kInputVideoFile;
        ctx[i][0].input_ia_file_name = kInputAudioFile;

        ctx[i][0].stability_test = 0;
        ctx[i][0].duration = g_mx_run_time;

        memset(&ctx[i][1], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i][1].codec_ctx = &codec_ctx[i][1];

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_encoding_and_muxing_video_audio,
            (void*)&ctx[i]);
    }

    for (i = 0; i < g_mx_thread_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }
}

TEST_F(MediaMuxerTest, test_get_vpm_data_encoding_and_muxing_case_video_audio) {
    hb_s32 ret = 0;
    int32_t i;
    pthread_t thread_id[MAX_THREAD_NUM];
    void* retval[MAX_THREAD_NUM];
    char output_file[MAX_THREAD_NUM][256];
    media_codec_context_t codec_ctx[MAX_THREAD_NUM][2];
    mc_video_codec_enc_params_t video_params;
    mc_audio_codec_enc_params_t audio_params;
    mc_flac_enc_config_t flac_config[MAX_THREAD_NUM];
    mc_aac_enc_config_t aac_config[MAX_THREAD_NUM];
    media_muxer_context_t muxer_ctx[MAX_THREAD_NUM];
    char agreement[10];

    ret = startVIO();
    ASSERT_EQ(ret, (int32_t)0);

    for (i = 0; i < g_mx_pipeline_num; i++) {
        // Setup video context
        memset(&codec_ctx[i][0], 0x00, sizeof(media_codec_context_t));
        memset(&video_params, 0x00, sizeof(mc_video_codec_enc_params_t));
        codec_ctx[i][0].codec_id = static_cast<media_codec_id_t>(g_mx_video_codec_id);
        codec_ctx[i][0].encoder = TRUE;
        video_params.width = g_mx_width;
        video_params.height = g_mx_height;
        video_params.pix_fmt = MC_PIXEL_FORMAT_NV12;
        video_params.frame_buf_count = 5;
        video_params.external_frame_buf = TRUE;
        video_params.bitstream_buf_count = 5;
        if (codec_ctx[i][0].codec_id == MEDIA_CODEC_ID_H264) {
            video_params.rc_params.mode = MC_AV_RC_MODE_H264CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i][0], &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h264_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h264_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h264_cbr_params.intra_period = g_mx_intra_period;
        }
        else {
            video_params.rc_params.mode = MC_AV_RC_MODE_H265CBR;
            ret = hb_mm_mc_get_rate_control_config(&codec_ctx[i][0],
                &video_params.rc_params);
            ASSERT_EQ(ret, (int32_t)0);
            video_params.rc_params.h265_cbr_params.bit_rate = g_mx_bit_rate;
            video_params.rc_params.h265_cbr_params.frame_rate = g_mx_frame_rate;
            video_params.rc_params.h265_cbr_params.intra_period = g_mx_intra_period;
        }
        
        video_params.gop_params.decoding_refresh_type = 2;
        video_params.gop_params.gop_preset_idx = 2;
        video_params.rot_degree = MC_CCW_0;
        video_params.mir_direction = MC_DIRECTION_NONE;
        video_params.frame_cropping_flag = FALSE;
        codec_ctx[i][0].video_enc_params = video_params;

        // Setup audio context
        memset(&codec_ctx[i][1], 0x00, sizeof(media_codec_context_t));
        memset(&audio_params, 0x00, sizeof(mc_audio_codec_enc_params_t));
        codec_ctx[i][1].codec_id = (media_codec_id_t)g_mx_audio_id;
        codec_ctx[i][1].encoder = TRUE;
        audio_params.bit_rate = 16000;
        audio_params.frame_buf_count = 5;
        audio_params.packet_count = 5;
        audio_params.sample_fmt = (mc_audio_sample_format_t)g_mx_sample_fmt;
        audio_params.sample_rate = (mc_audio_sample_rate_t)g_mx_sample_rate;
        audio_params.channel_layout =
            (mc_audio_channel_layout_t)g_mx_channel_layout;
        audio_params.channels = g_mx_channels;
        switch (g_mx_audio_id) {
        case 4: {
            flac_config[i].profile = MC_FLAC_LPC_TYPE_DEFAULT;
            flac_config[i].compression_level = 2;
            audio_params.enc_config = &flac_config[i];
            break;
        }
        case 9: {
            aac_config[i].profile = MC_AAC_PROFILE_MAIN;
            aac_config[i].type = MC_AAC_DATA_TYPE_ADTS;
            audio_params.enc_config = &aac_config[i];
        }
        default:
            test_err(TAG, "g_mx_audio_id:%s is err", g_mx_audio_id);
            break;
        }
        codec_ctx[i][1].audio_enc_params = audio_params;
    }

    mx_stream_params_t video_stream;
    init_video_stream(&video_stream);

    mx_stream_params_t audio_stream;
    init_audio_stream(&audio_stream);
    audio_stream.numerator = 1;
    audio_stream.denominator = g_mx_sample_rate;

    mx_stream_params_t subtitle_stream;
    init_subtitle_stream(&subtitle_stream);

    switch (audio_stream.codec_id) {
    case MEDIA_CODEC_ID_FLAC:
        snprintf(agreement, sizeof(agreement), "%s", "flac");
        break;
    case MEDIA_CODEC_ID_AAC:
        snprintf(agreement, sizeof(agreement), "%s", "aac");
        break;
    default:
        test_err(TAG, "audio_stream.codec_id:%s is err", audio_stream.codec_id);
        break;
    }

    for (i = 0; i < g_mx_pipeline_num; i++) {
        // Setup muxing context
        memset(&muxer_ctx[i], 0x00, sizeof(media_muxer_context_t));
        ASSERT_EQ(hb_mm_mx_get_default_context(&muxer_ctx[i]), 0);
        if (g_mx_pipeline_num > 1)
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s_%d%s",
                "output_get_vpm_data_encoding_h265_", agreement, i, ".mp4");
        else
            snprintf(output_file[i], sizeof(output_file[i]), "%s%s%s",
                "output_get_vpm_data_encoding_h265_", agreement, ".mp4");

        muxer_ctx[i].output_file_name = output_file[i];
        test_info(TAG, "output_file:%s", output_file[i]);

        MediaMuxerTestContext ctx[MAX_THREAD_NUM][2];
        memset(&ctx[i][0], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i][0].codec_ctx = &codec_ctx[i][0];
        ctx[i][0].muxer_ctx = &muxer_ctx[i];
        ctx[i][0].video_stream = &video_stream;
        ctx[i][0].audio_stream = &audio_stream;
        ctx[i][0].subtitle_stream = &subtitle_stream;
        ctx[i][0].input_ia_file_name = kInputAudioFile;
        ctx[i][0].pipeline_num = i;

        memset(&ctx[i][1], 0x00, sizeof(MediaMuxerTestContext));
        ctx[i][1].codec_ctx = &codec_ctx[i][1];

        pthread_create(&thread_id[i], NULL,
            (void* (*)(void*))do_sync_start_vio_muxing_func_video_audio,
            (void*)&ctx[i]);
    }

    for (i = 0; i < g_mx_pipeline_num; i++) {
        pthread_join(thread_id[i], &retval[i]);
        test_debug(TAG, "thread: %ld return %ld",
            thread_id[i], (intptr_t)retval[i]);
    }
    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}
#endif