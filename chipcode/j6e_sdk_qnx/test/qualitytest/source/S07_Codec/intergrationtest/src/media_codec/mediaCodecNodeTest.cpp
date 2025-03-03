//#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "include/common.h"
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavformat/avformat.h>
#include <libavutil/timestamp.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */

#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/time.h>

#include "hb_vpm_data_info.h"
#include "hbn_vpf_interface.h"

#define gettid() syscall(SYS_gettid)

#define TAG "[MediaCodecNodeTest]"


using namespace ::testing;

namespace mediaCodec {
namespace test {

typedef enum ENC_CONFIG_MESSAGE {
    ENC_CONFIG_NONE = (0 << 0),
    ENC_CONFIG_LONGTERM_REF = (1 << 0),
    ENC_CONFIG_INTRA_REFRESH = (1 << 1),
    ENC_CONFIG_RATE_CONTROL = (1 << 2),
    ENC_CONFIG_DEBLK_FILTER = (1 << 3),
    ENC_CONFIG_SAO = (1 << 4),
    ENC_CONFIG_ENTROPY = (1 << 5),
    ENC_CONFIG_VUI_TIMING = (1 << 6),
    ENC_CONFIG_SLICE = (1 << 7),
    ENC_CONFIG_REQUEST_IDR = (1 << 8),
    ENC_CONFIG_SKIP_PIC = (1 << 9),
    ENC_CONFIG_SMART_BG = (1 << 10),
    ENC_CONFIG_MONOCHROMA = (1 << 11),
    ENC_CONFIG_PRED_UNIT = (1 << 12),
    ENC_CONFIG_TRANSFORM = (1 << 13),
    ENC_CONFIG_ROI = (1 << 14),
    ENC_CONFIG_MODE_DECISION = (1 << 15),
    ENC_CONFIG_USER_DATA = (1 << 16),
    ENC_CONFIG_MJPEG = (1 << 17),
    ENC_CONFIG_JPEG = (1 << 18),
    ENC_CONFIG_CAMERA = (1 << 19),
    ENC_CONFIG_INSERT_USERDATA = (1 << 20),
    ENC_CONFIG_VUI = (1 << 21),
    ENC_CONFIG_3DNR = (1 << 22),
    ENC_CONFIG_REQUEST_IDR_HEADER = (1 << 23),
    ENC_CONFIG_ENABLE_IDR = (1 << 24),
    ENC_CONFIG_ENABLE_EXP_HEADER = (1 << 25),
    ENC_CONFIG_ROI_AVG_QP = (1 << 26),
    ENC_CONFIG_ROI_EX = (1 << 27),
    ENC_CONFIG_TRANS_BITRATE = (1 << 28),
    ENC_CONFIG_TOTAL = (1 << 29),
} ENC_CONFIG_MESSAGE;

typedef struct MediaCodecTestContext {
    media_codec_context_t *context_enc;
    media_codec_context_t *context_dec;
    // resource
    FILE *inFile;
    FILE *outFile;
    FILE *inMd5File;
    FILE *cfgFile;
    int ionFd;
    char inputFileName[MAX_FILE_PATH];
    char outputFileName[MAX_FILE_PATH];
    char inputMd5FileName[MAX_FILE_PATH];
    char cfgFileName[MAX_FILE_PATH];
    int width;
    int height;

    //vpf
    hbn_vflow_handle_t vflow_fd;

    // test parameters
    int md5Test;
    int pfTest;
    int stabilityTest;
    int stabilityParaTest;
    int targetFps;
    int testLog;
    int testAbnormalQuit;
    int32_t duration; // s
    int vlc_buf_size;
    int pollEncFd;
    int pollDecFd;
    Uint64 testStartTime;
    int input_num;
    int32_t delaytest;
    int32_t delaytime; //ms
    int bitfullTest;
    int dynamicTest;
    Uint64 frametime;
    int32_t readonce;

    // async parameters
    AVFormatContext* avContext; //decoder
    AVPacket avpacket; //decoder
    int videoIndex; //decoder
    int firstPacket; //decoder
    int lastStream; // encoder and decoder
    int lastFrame; // encoder
} MediaCodecTestContext;

class MediaCodecNodeTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MediaCodecTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MediaCodecTest test case"<<std::endl;
}

virtual void SetUp() {
    mOutputPrefix = G_OUTPUT_PREFIX;
    mInputPrefix = G_VIDEO_INPUT_PREFIX;
    mOutputSpecPrefix = G_VIDEO_OUTPUT_SPEC_PREFIX;
    mInputSpecPrefix = G_VIDEO_INPUT_SPEC_PREFIX;
    mTestWidth = mGlobalUserWidth;
    mTestHeight = mGlobalUserHeight;
    if(mGlobalUserPixFmt >= MC_PIXEL_FORMAT_YUV420P &&
        mGlobalUserPixFmt <= MC_PIXEL_FORMAT_NV21) {
        mTestPixFmt = (mc_pixel_format_t)mGlobalUserPixFmt;
    } else {
        printf("%s Invalid pixel format %d. Using default 0.\n", TAG,
            mGlobalUserPixFmt);
        mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
    }
    if(mGlobalBitrate >= 0 &&
        mGlobalBitrate <= 700000) {
        mTargetBitrate = mGlobalBitrate;
    } else {
        printf("%s Invalid bitrate %f. Using default 5000.\n", TAG,
            mGlobalBitrate);
        mTargetBitrate = 5000;
    }
    mTestPF = mGlobalPF;
    mTargetFPS = 60;
    if (mGlobalCodecId == TEST_CODEC_ID_H265 ||
        mGlobalCodecId == TEST_CODEC_ID_H264) {
        mTestCodec = mGlobalCodecId;
    } else {
        printf("%s Invalid codec id %d. Using default %d.\n", TAG,
            mGlobalCodecId, TEST_CODEC_ID_H265);
        mTestCodec = TEST_CODEC_ID_H265;
    }
    mTestLog = mGlobalLog;
    mTestTime = mGlobalTestTime;
    if (mGlobalThreadNum > 0 && mGlobalThreadNum <= MAX_VPU_INSTANCE) {
        mTestThreadNum = mGlobalThreadNum;
        printf("%s Thread number %d.\n", TAG, mGlobalThreadNum);
    } else {
        printf("%s Invalid thread number %d. Using default 1.\n", TAG,
            mGlobalThreadNum);
        mTestThreadNum = 1;
    }
    mTestMd5 = mGlobalMd5;
    mTestWorkMode = mGlobalWorkMode;
    if (mTestWorkMode != THREAD_WORK_MODE_POLL &&
        mTestWorkMode != THREAD_WORK_MODE_ASYNC &&
        mTestWorkMode != THREAD_WORK_MODE_SYNC) {
        printf("%s Invalid work mode %d. Using default %d.\n", TAG,
            mTestWorkMode, THREAD_WORK_MODE_POLL);
        mTestWorkMode = THREAD_WORK_MODE_POLL;
    }
    mTestFeedMode = (mc_av_stream_feeding_mode_t)mGlobalFeedMode;
    if (mTestFeedMode != MC_FEEDING_MODE_FRAME_SIZE &&
        mTestFeedMode != MC_FEEDING_MODE_STREAM_SIZE) {
        printf("%s Invalid work mode %d. Using default %d.\n", TAG,
            mTestFeedMode, MC_FEEDING_MODE_FRAME_SIZE);
        mTestFeedMode = MC_FEEDING_MODE_FRAME_SIZE;
    }
    mTestBufMode = mGlobalBufMode;
    if (mTestBufMode != THREAD_BUF_MODE_INTERNAL &&
        mTestBufMode != THREAD_BUF_MODE_EXTERNAL) {
        printf("%s Invalid buf mode %d. Using default %d.\n", TAG,
            mTestBufMode, THREAD_BUF_MODE_INTERNAL);
        mTestBufMode = THREAD_BUF_MODE_INTERNAL;
    }
    mTestRCMode = mGlobalRCMode;
#ifdef J5
    if (mTestRCMode <= MC_AV_RC_MODE_H264QPMAP ||
        mTestRCMode >= MC_AV_RC_MODE_TOTAL)
#else
    if (mTestRCMode <= MC_AV_RC_MODE_NONE ||
        mTestRCMode >= MC_AV_RC_MODE_TOTAL)
#endif
    {
        printf("%s Invalid buf mode %d. Using default %d.\n", TAG,
            mTestRCMode, MC_AV_RC_MODE_H265CBR);
        mTestRCMode = MC_AV_RC_MODE_H265CBR;
    }
    mTestDelay = mGlobalDelay;
    mTestDelayTime = mGlobalDelayTime;
    mTestFrameRate = mGlobalFrameRate;
    mTestReadOnce = mGlobalReadOnce;
    mTestGopIdx = mGlobalGopPresetIdx;
}

virtual void TearDown()
{
}

public:
    uint32_t mCoreIdx;
    const char *mOutputPrefix;
    const char *mInputPrefix;
    const char *mOutputSpecPrefix;
    const char *mInputSpecPrefix;
    int32_t mTestWidth;
    int32_t mTestHeight;
    mc_pixel_format_t mTestPixFmt;
    float mTargetBitrate;
    uint32_t mTestPF;
    uint32_t mTargetFPS;
    int32_t mTestCodec;
    int32_t mTestLog;
    int32_t mTestTime;
    int32_t mTestThreadNum;
    int32_t mTestMd5;
    int32_t mTestWorkMode;
    int32_t mTestBufMode;
    int32_t mTestRCMode;
    mc_av_stream_feeding_mode_t mTestFeedMode;
    int32_t mTestDelay;
    int32_t mTestDelayTime;
    int32_t mTestFrameRate;
    int32_t mTestReadOnce;
    int32_t mTestGopIdx;
};

// static media_codec_id_t get_codec_id(int32_t testCodec) {
//     return testCodec == TEST_CODEC_ID_H265 ?
//         MEDIA_CODEC_ID_H265 : MEDIA_CODEC_ID_H264;
// }

static int get_rc_params(media_codec_context_t *context,
            mc_rate_control_params_t *rc_params) {
    int ret = 0;
    ret = hb_mm_mc_get_rate_control_config(context, rc_params);
    if (ret != 0) {
        printf("%s Failed to get rc params ret=0x%x\n", TAG, ret);
        return -1;
    }
    switch (rc_params->mode) {
    case MC_AV_RC_MODE_H264CBR:
        rc_params->h264_cbr_params.intra_period = 30;
        rc_params->h264_cbr_params.intra_qp = 30;
        rc_params->h264_cbr_params.bit_rate = 5000;
        rc_params->h264_cbr_params.frame_rate = 30;
        rc_params->h264_cbr_params.initial_rc_qp = 20;
        rc_params->h264_cbr_params.vbv_buffer_size = 20;
        rc_params->h264_cbr_params.mb_level_rc_enalbe = 1;
        rc_params->h264_cbr_params.min_qp_I = 8;
        rc_params->h264_cbr_params.max_qp_I = 50;
        rc_params->h264_cbr_params.min_qp_P = 8;
        rc_params->h264_cbr_params.max_qp_P = 50;
        rc_params->h264_cbr_params.min_qp_B = 8;
        rc_params->h264_cbr_params.max_qp_B = 50;
        rc_params->h264_cbr_params.hvs_qp_enable = 1;
        rc_params->h264_cbr_params.hvs_qp_scale = 2;
        rc_params->h264_cbr_params.max_delta_qp = 10;
        rc_params->h264_cbr_params.qp_map_enable = 0;
        break;
    case MC_AV_RC_MODE_H264VBR:
        rc_params->h264_vbr_params.intra_qp = 20;
        rc_params->h264_vbr_params.intra_period = 30;
        rc_params->h264_vbr_params.intra_qp = 35;
        break;
    case MC_AV_RC_MODE_H264AVBR:
        rc_params->h264_avbr_params.intra_period = 15;
        rc_params->h264_avbr_params.intra_qp = 25;
        rc_params->h264_avbr_params.bit_rate = 2000;
        rc_params->h264_avbr_params.vbv_buffer_size = 3000;
        rc_params->h264_avbr_params.min_qp_I = 15;
        rc_params->h264_avbr_params.max_qp_I = 50;
        rc_params->h264_avbr_params.min_qp_P = 15;
        rc_params->h264_avbr_params.max_qp_P = 45;
        rc_params->h264_avbr_params.min_qp_B = 15;
        rc_params->h264_avbr_params.max_qp_B = 48;
        rc_params->h264_avbr_params.hvs_qp_enable = 0;
        rc_params->h264_avbr_params.hvs_qp_scale = 2;
        rc_params->h264_avbr_params.max_delta_qp = 5;
        rc_params->h264_avbr_params.qp_map_enable = 0;
        break;
    case MC_AV_RC_MODE_H264FIXQP:
        rc_params->h264_fixqp_params.force_qp_I = 23;
        rc_params->h264_fixqp_params.force_qp_P = 23;
        rc_params->h264_fixqp_params.force_qp_B = 23;
        rc_params->h264_fixqp_params.intra_period = 23;
        break;
    case MC_AV_RC_MODE_H264QPMAP:
        break;
    case MC_AV_RC_MODE_H265CBR:
        rc_params->h265_cbr_params.intra_period = 20;
        rc_params->h265_cbr_params.intra_qp = 30;
        rc_params->h265_cbr_params.bit_rate = 5000;
        rc_params->h265_cbr_params.frame_rate = 30;
        if (context->video_enc_params.width >= 480 ||
            context->video_enc_params.height >= 480) {
            rc_params->h265_cbr_params.initial_rc_qp = 30;
            rc_params->h265_cbr_params.vbv_buffer_size = 3000;
            rc_params->h265_cbr_params.ctu_level_rc_enalbe = 1;
        } else {
            rc_params->h265_cbr_params.initial_rc_qp = 20;
            rc_params->h265_cbr_params.vbv_buffer_size = 20;
            rc_params->h265_cbr_params.ctu_level_rc_enalbe = 1;
        }
        rc_params->h265_cbr_params.min_qp_I = 8;
        rc_params->h265_cbr_params.max_qp_I = 50;
        rc_params->h265_cbr_params.min_qp_P = 8;
        rc_params->h265_cbr_params.max_qp_P = 50;
        rc_params->h265_cbr_params.min_qp_B = 8;
        rc_params->h265_cbr_params.max_qp_B = 50;
        rc_params->h265_cbr_params.hvs_qp_enable = 1;
        rc_params->h265_cbr_params.hvs_qp_scale = 2;
        rc_params->h265_cbr_params.max_delta_qp = 10;
        rc_params->h265_cbr_params.qp_map_enable = 0;
        break;
    case MC_AV_RC_MODE_H265VBR:
        rc_params->h265_vbr_params.intra_qp = 20;
        rc_params->h265_vbr_params.intra_period = 30;
        rc_params->h265_vbr_params.intra_qp = 35;
        break;
    case MC_AV_RC_MODE_H265AVBR:
        rc_params->h265_avbr_params.intra_period = 15;
        rc_params->h265_avbr_params.intra_qp = 25;
        rc_params->h265_avbr_params.bit_rate = 2000;
        rc_params->h265_avbr_params.vbv_buffer_size = 3000;
        rc_params->h265_avbr_params.min_qp_I = 15;
        rc_params->h265_avbr_params.max_qp_I = 50;
        rc_params->h265_avbr_params.min_qp_P = 15;
        rc_params->h265_avbr_params.max_qp_P = 45;
        rc_params->h265_avbr_params.min_qp_B = 15;
        rc_params->h265_avbr_params.max_qp_B = 48;
        rc_params->h265_avbr_params.hvs_qp_enable = 0;
        rc_params->h265_avbr_params.hvs_qp_scale = 2;
        rc_params->h265_avbr_params.max_delta_qp = 5;
        rc_params->h265_avbr_params.qp_map_enable = 0;
        break;
    case MC_AV_RC_MODE_H265FIXQP:
        rc_params->h265_fixqp_params.force_qp_I = 23;
        rc_params->h265_fixqp_params.force_qp_P = 23;
        rc_params->h265_fixqp_params.force_qp_B = 23;
        rc_params->h265_fixqp_params.intra_period = 23;
        break;
    case MC_AV_RC_MODE_H265QPMAP:
        break;
    default:
        ret = HB_MEDIA_ERR_INVALID_PARAMS;
        break;
    }
    return ret;
}

#define SET_BYTE(_p, _b) \
    *_p++ = (unsigned char)_b;

#define SET_BUFFER(_p, _buf, _len) \
    memcpy(_p, _buf, _len); \
    (_p) += (_len);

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
                    if (!pbHeader) {
                        return 0;
                    } else {
                        SET_BUFFER(pbHeader, pbMetaData, size);
                    }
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
        } else if(nMetaData > 3 && pbMetaData) {
            size = -1;// return to meaning of invalid stream data;

            for (; p < a; p++)
            {
                if (p[0] == 0 && p[1] == 0 && p[2] == 1) // find startcode
                {
                    size = avc->extradata_size;
                    if (!pbHeader) {
                        return 0;   
                    } else {
                        SET_BUFFER(pbHeader, pbMetaData, size);
                    }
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

void *send_stream(void *arg)
{
    int ret;
    AVFormatContext *avContext = NULL;
    AVPacket avpacket = {0};
    int videoIndex;
    uint8_t *seqHeader = NULL;
    int seqHeaderSize = 0;
    int firstPacket = 1;
    int eos = 0;
    int error = 0;
    unsigned long long pts = 0;
    AVDictionary *option = 0;
    MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
    media_codec_context_t* context = (media_codec_context_t*)ctx->context_dec;

    av_dict_set(&option, "stimeout", "3000000", 0); 
    av_dict_set(&option, "bufsize", "1024000", 0);
    av_dict_set(&option, "rtsp_transport", "tcp", 0);
    ret = avformat_open_input(&avContext, "./res/total_640x480.h265", 0, &option);
    if (ret != 0) {
        printf("avformat_open_input: %d, retry\n", ret);
        return NULL;
    }
    ret = avformat_find_stream_info(avContext, 0);
    videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    av_init_packet(&avpacket);

    while (1) {
        media_codec_buffer_t inputBuffer;
        memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));

        ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
        if (ret != 0) {
            printf("hb_mm_mc_dequeue_input_buffer failed %x\n", ret);
            break;
        }
        inputBuffer.vstream_buf.pts = pts;
        printf("pts: %lld\n", pts);
        pts++;
        if (!avpacket.size) {
            error = av_read_frame(avContext, &avpacket);
        }
        if (error < 0) {
            inputBuffer.vstream_buf.stream_end = 1;
            inputBuffer.vstream_buf.size = 0;
            // break;
        } else {
            seqHeaderSize = 0;
            if (firstPacket) {
                AVCodecParameters* codec;
                int retSize = 0;
                codec = avContext->streams[videoIndex]->codecpar;
                seqHeader = (uint8_t*)malloc(codec->extradata_size + 1024);
                if (seqHeader == NULL) {
                    printf("Failed to mallock seqHeader\n");
                    error = eos = 1;
                    break;
                }
                memset((void*)seqHeader, 0x00, codec->extradata_size + 1024);

                seqHeaderSize = build_dec_seq_header(seqHeader,
                    context->codec_id,
                    avContext->streams[videoIndex], &retSize);
                if (seqHeaderSize < 0) {
                    printf("Failed to build seqHeader\n");
                    error = eos = 1;
                    break;
                }
                firstPacket = 0;
            }

            if ((avpacket.size <= (int)inputBuffer.vstream_buf.size)
                && (seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
                int bufSize = 0;
                if (seqHeaderSize) {
                    memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
                        seqHeader, seqHeaderSize);
                    bufSize = seqHeaderSize;
                } else {
                    memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
                        avpacket.data, avpacket.size);
                    bufSize = avpacket.size;
                    av_packet_unref(&avpacket);
                    avpacket.size = 0;
                }
                inputBuffer.vstream_buf.size = bufSize;
            } else {
                printf("The stream buffer is too small!\n");
                error = eos = 1;
                break;
            }

            if (seqHeader) {
                free(seqHeader);
                seqHeader = NULL;
            }
        }
        printf("send stream: %d\n", inputBuffer.vstream_buf.size);
        ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
        if (ret != 0) {
            printf("hb_mm_mc_queue_input_buffer failed %x\n", ret);
            break;
        }
        if (inputBuffer.vstream_buf.stream_end)
            break;
    }

    if (avContext)
        avformat_close_input(&avContext);
    if (seqHeader) {
        free(seqHeader);
        seqHeader = NULL;
    }

    return NULL;
}

void *vdec_bind_venc_vnode_feedback_thread(void *arg)
{
    int32_t i, ret;
    MediaCodecTestContext *ctx;
    hbn_vflow_handle_t vflow_fd;
    media_codec_context_t* media_context;
    media_codec_context_t* media_context_enc;
    pthread_t thread_id;
    int32_t channel_idx = 0;
    int32_t vdec_fd, venc_fd;
    int32_t loop = 30000;

    ctx = (MediaCodecTestContext *)arg;
    vflow_fd = ctx->vflow_fd;
    media_context = ctx->context_dec;
    media_context_enc = ctx->context_enc;

    vdec_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 0);
    if (vdec_fd == 0) {
        printf("get vdec_fd failed.\n");
        return NULL;
    }

    venc_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 1);
    if (venc_fd == 0) {
        printf("get venc_fd failed.\n");
        return NULL;
    }

    hbn_vflow_start(vflow_fd);

    // vdec init
    ret = hb_mm_mc_initialize(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hbn_get_codec_channel_idx(vdec_fd, media_context->encoder, &channel_idx);
    if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_vpf_init(media_context, channel_idx);
    if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_configure(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context, &startup_params);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }

    /////venc init
    ret = hb_mm_mc_initialize(media_context_enc);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hbn_get_codec_channel_idx(venc_fd, media_context_enc->encoder, &channel_idx);
    if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_vpf_init(media_context_enc, channel_idx);
    if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_configure(media_context_enc);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }

    mc_av_codec_startup_params_t startup_params_enc;
    startup_params_enc.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context_enc, &startup_params_enc);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }

    FILE *fout = fopen(ctx->outputFileName, "wb");
    if (fout == NULL) {
        printf("fopen failed\n");
        return NULL;
    }
    pthread_create(&thread_id, NULL, send_stream, ctx);

    //while (info->running) {
        for (i = 0; i < loop; i++) {
            media_codec_buffer_t outputBuffer;
            media_codec_output_buffer_info_t info;

            memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
            memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
            ret = hb_mm_mc_dequeue_output_buffer(media_context_enc, &outputBuffer, &info, 3000);
            if (ret == 0) {
                printf("fwrite %d\n", outputBuffer.vstream_buf.size);
                fwrite(outputBuffer.vstream_buf.vir_ptr,
                    outputBuffer.vstream_buf.size, 1, fout);

                ret = hb_mm_mc_queue_output_buffer(media_context_enc, &outputBuffer, 100);
                if (ret != 0) {
                    printf("hb_mm_mc_queue_output_buffer failed, ret: %x\n", ret);
                    fclose(fout);
                    return NULL;
                }
            }
        }
        // usleep(TEST_SLEEP_TIME);
    //}
    printf("start close.....\n");
    fclose(fout);

    hb_mm_mc_stop(media_context_enc);
    hb_mm_mc_release(media_context_enc);
    hb_mm_mc_stop(media_context);
    hb_mm_mc_release(media_context);

    hbn_vflow_stop(vflow_fd);
    hbn_vflow_destroy(vflow_fd);

    return NULL;
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_320x240)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_320x240.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_320x240_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_320x240.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((320 * 240 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 320;
        params_enc->height = 240;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;            
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_352x288)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_352x288.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_352x288_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_352x288.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 5;
        params->frame_buf_count = 5;
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 352;
        params_enc->height = 288;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_640x368)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x368.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x368_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_640x368.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 5;
        params->frame_buf_count = 5;
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 352;
        params_enc->height = 288;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_640x480)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x480_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_640x480.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((640 * 480 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 640;
        params_enc->height = 480;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_1280x720)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_1280x720.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_1280x720_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_1280x720.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((1280 * 720 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 1280;
        params_enc->height = 720;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_1920x1080)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_1920x1080.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_1920x1080_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_1920x1080.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((1920 * 1080 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 1920;
        params_enc->height = 1080;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h264_3840x2160)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_3840x2160.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_3840x2160_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_3840x2160.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((3840 * 2160 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 3840;
        params_enc->height = 2160;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_320x240)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_320x240.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_320x240_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_320x240.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((320 * 240 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 320;
        params_enc->height = 240;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_352x288)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_352x288.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_352x288_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_352x288.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 5;
        params->frame_buf_count = 5;
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 352;
        params_enc->height = 288;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_640x368)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x368.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x368_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_640x368.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 5;
        params->frame_buf_count = 5;
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 352;
        params_enc->height = 288;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_640x480)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x480_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_640x480.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((640 * 480 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 640;
        params_enc->height = 480;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_1280x720)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_1280x720.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_1280x720_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_1280x720.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((1280 * 720 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 1280;
        params_enc->height = 720;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_1920x1080)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_1920x1080.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_1920x1080_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_1920x1080.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((1920 * 1080 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 1920;
        params_enc->height = 1080;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h265_3840x2160)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_3840x2160.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_3840x2160_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_3840x2160.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((3840 * 2160 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 3840;
        params_enc->height = 2160;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h2645_640x480)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x480_normal.h264");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_h2645_640x480.h265");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H264;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((640 * 480 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 640;
        params_enc->height = 480;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 6;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_case_vdec_bind_venc_h2654_640x480)
{
    // uint32_t pipe_id;
    pthread_t thid[HBN_VFLOW_PIPELINE_MAX];
    int32_t ret;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    MediaCodecTestContext ctx;
    media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
    media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);
    ASSERT_NE(vflow_fd[0], 0);
    if (vflow_fd[0] != 0) {
        ctx.vflow_fd = vflow_fd[0];
        strcpy(ctx.inputFileName, "./res/video/input_640x480_normal.h265");
        strcpy(ctx.outputFileName, "./output/output_vdec_venc_h2654_640x480.h264");
        // vdec init
        media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context, 0x00, sizeof(media_codec_context_t));
        media_context->codec_id = MEDIA_CODEC_ID_H265;
        media_context->encoder = 0;
        params = &(media_context->video_dec_params);
        params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        params->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params->bitstream_buf_count = 10;
        params->frame_buf_count = 10;
        params->bitstream_buf_size = ((640 * 480 * 3 / 2) + 0x3FF) & (~0x3FF);
        params->external_bitstream_buf = 0;
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;

        // venc
        media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
        memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
        media_context_enc->codec_id = MEDIA_CODEC_ID_H264;
        media_context_enc->encoder = TRUE;
        params_enc = &media_context_enc->video_enc_params;
        params_enc->width = 640;
        params_enc->height = 480;
        params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
        params_enc->frame_buf_count = 5;
        params_enc->external_frame_buf = FALSE;
        params_enc->bitstream_buf_count = 5;
        params_enc->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        ret = get_rc_params(media_context_enc, &params_enc->rc_params);
        if (ret != 0) {
            free(media_context);
            free(media_context_enc);
            ASSERT_EQ(ret, (int32_t)0);
            return;
        }
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 6;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = FALSE;

        ctx.context_enc = media_context_enc;
        ctx.context_dec = media_context;

        ret = pthread_create(&thid[0], NULL, vdec_bind_venc_vnode_feedback_thread, (void *)(&ctx));
        ASSERT_EQ(ret, 0);

        pthread_join(thid[0], NULL);
        free(media_context);
        free(media_context_enc);
    }

    sleep(1);
}

TEST_F(MediaCodecNodeTest, test_hb_mm_mc_vpf_init)
{
    media_codec_context_t *media_context;
    mc_video_codec_dec_params_t *params;
    // mc_video_codec_enc_params_t *params_enc;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };
    int32_t vdec_fd;
    int32_t channel_idx;
    int32_t ret = 0;

    media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
    memset(media_context, 0x00, sizeof(media_codec_context_t));
    // Test invalid parameters
    ret = hb_mm_mc_vpf_init(nullptr, 0);
    if (ret != (int32_t)HB_MEDIA_ERR_INVALID_PARAMS) {
        free(media_context);
        EXPECT_EQ(ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);
        return;
    }
    ret = hb_mm_mc_vpf_init(media_context, 0);
    if (ret != (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
        free(media_context);
        EXPECT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
        return;
    }    

    // Test common case
    ret = hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);
    if (ret != 0) {
        free(media_context);
        EXPECT_EQ(ret, 0);
        return;
    } 
    vdec_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_CODEC, 0);
    if (vdec_fd == 0) {
        free(media_context);
        EXPECT_NE(vdec_fd, 0);
        return;    
    }
    ret = hbn_vflow_start(vflow_fd[0]);
    if (ret != 0) {
        free(media_context);
        EXPECT_EQ(ret, 0);
        return;
    }    

    memset(media_context, 0x00, sizeof(media_codec_context_t));
    media_context->codec_id = MEDIA_CODEC_ID_H265;
    media_context->encoder = 0;
    params = &(media_context->video_dec_params);
    params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE; // MC_FEEDING_MODE_FRAME_SIZE;
    params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    params->bitstream_buf_count = 10;
    params->frame_buf_count = 10;
    params->bitstream_buf_size = ((1920 * 1080 * 3 / 2) + 0x3FF) & (~0x3FF);
    params->external_bitstream_buf = 0;
    params->h265_dec_config.bandwidth_Opt = 1;
    params->h265_dec_config.reorder_enable = 0;
    params->h265_dec_config.skip_mode = 0;
    params->h265_dec_config.cra_as_bla = 0;
    params->h265_dec_config.dec_temporal_id_mode = 0;
    params->h265_dec_config.target_dec_temporal_id_plus1 = 0;

    ret = hb_mm_mc_vpf_init(media_context, 0);
    if (ret != (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
        free(media_context); 
        EXPECT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
        return;
    }
    ret = hb_mm_mc_initialize(media_context);
    if (ret != 0) {
        free(media_context);
        EXPECT_EQ(ret, 0);
        return;
    }
    ret = hbn_get_codec_channel_idx(vdec_fd, media_context->encoder, &channel_idx);
    if (ret != 0) {
        free(media_context);
        EXPECT_EQ(ret, 0);
        return;
    }
    ret = hb_mm_mc_vpf_init(media_context, channel_idx);
    if (ret != 0) {
        free(media_context);
        EXPECT_EQ(ret, 0);
        return;
    }  

    free(media_context);
}

TEST_F(MediaCodecNodeTest, test_hbn_get_codec_channel_idx)
{
    int32_t channel_idx = 0;
    int32_t vdec_fd, venc_fd;
    hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0, };

    ASSERT_EQ(hbn_get_codec_channel_idx(0, 0, nullptr), (int32_t)-HBN_STATUS_INVALID_NULL_PTR);
    ASSERT_EQ(hbn_get_codec_channel_idx(-1, 0, &channel_idx), (int32_t)-HBN_STATUS_INVALID_NODE);

    hbn_vflow_create_cfg("./res/cfg/vdec_venc_640x480.json", vflow_fd);

    vdec_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_CODEC, 0);
    ASSERT_NE(vdec_fd, 0);
    venc_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_CODEC, 1);
    ASSERT_NE(venc_fd, 0);
    hbn_vflow_start(vflow_fd[0]);

    ASSERT_EQ(hbn_get_codec_channel_idx(venc_fd, 0, &channel_idx), 0);
    ASSERT_EQ(hbn_get_codec_channel_idx(vdec_fd, 0, &channel_idx), 0);

    hbn_vflow_stop(vflow_fd[0]);
    hbn_vflow_destroy(vflow_fd[0]);
}

}  // namespace test
}  // namespace mediaCodec
