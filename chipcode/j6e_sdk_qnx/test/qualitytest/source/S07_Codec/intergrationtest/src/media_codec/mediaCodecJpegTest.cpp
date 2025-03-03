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
#include "include/common.h"

#include <unistd.h>
#include <sys/syscall.h>
#include <sys/time.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[MediaCodecJpegTest]"
#define NUM_OF_CHANGE_SEQUENCE 3

using namespace ::testing;

namespace mediaCodec {
namespace jpeg {
namespace test {

uint8_t uuid[] = "HorizonAI";

typedef enum ENC_CONFIG_MESSAGE {
	ENC_CONFIG_NONE = (0 << 0),
	ENC_CONFIG_RATE_CONTROL = (1 << 1),
	ENC_CONFIG_MJPEG = (1 << 2),
	ENC_CONFIG_JPEG = (1 << 3),
	ENC_CONFIG_INSERT_USERDATA = (1 << 4),
	ENC_CONFIG_SLICE = (1 << 5),
	ENC_CONFIG_TOTAL = (1 << 6),
} ENC_CONFIG_MESSAGE;

typedef struct MediaCodecTestContext {
	media_codec_context_t *context;
	// resource
	FILE *inFile;
	FILE *outFile;
	FILE *inMd5File;
	FILE *outMd5File;
	FILE *outSeqFile[NUM_OF_CHANGE_SEQUENCE];
	FILE *inSeqMd5File[NUM_OF_CHANGE_SEQUENCE];
	int ionFd;
	char *inputFileName;
	char *outputFileName;
	char *inputMd5FileName;
	uint32_t changeSeq;
	char *outputChgSeqFile[NUM_OF_CHANGE_SEQUENCE];
	char *inputMd5SeqFileName[NUM_OF_CHANGE_SEQUENCE];
	int32_t sequence_width[NUM_OF_CHANGE_SEQUENCE];
	int32_t sequence_height[NUM_OF_CHANGE_SEQUENCE];
	int md5Match;
	int md5SeqMatch[NUM_OF_CHANGE_SEQUENCE];
	int abnormal;
	int workMode;
	int bytePerPixel;
	int lastFrame;
	int lastStream;

	// encode parameters
	ExternalFrameBuffer *exFb;
	mc_jpeg_enc_params_t jpeg_params;
	mc_mjpeg_enc_params_t mjpeg_params;
	mc_video_slice_params_t slice_params;
	mc_rate_control_params_t rc_params;
	int dynamic_quality;
	int dynamic_quant_table;
	int dynamic_restart_interval;
	int dynamic_test;
	int dynamic_crop;
	int input_num;
	int quant_num;
	int rst_num;

	// decode parameters
	ExternalStreamBuffer *exBs;

	// test parameters
	int testLog;
	int abnormalQuit;
	ENC_CONFIG_MESSAGE message;
	int pfTest;
	int md5Test;
	int bit12Test;
	Uint64 startTime;
	Uint64 initTime;
	int32_t duration; // s
	int32_t delaytest;
	int32_t delaytime; //ms
	Uint64 frametime; //us
	int32_t readonce;

	// poll parameters
	int pollEncFd;
	int pollDecFd;

	// async parameters
	AVFormatContext* avContext; //decoder
	AVPacket avpacket; //decoder
	int videoIndex;
	int targetFps;
} MediaCodecTestContext;

class MediaCodecJpegTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup MediaCodecJpegTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down MediaCodecJpegTest test case"<<std::endl;
}

virtual void SetUp() {
	mOutputPrefix = G_OUTPUT_PREFIX;
	mInputPrefix = G_JPEG_INPUT_PREFIX;
	mOutputSpecPrefix = G_JPEG_OUTPUT_SPEC_PREFIX;
	mInputSpecPrefix = G_JPEG_INPUT_SPEC_PREFIX;
	mMd5SpecPrefix = G_MD5_INPUT_SPEC_PREFIX;
	mTestWidth = mGlobalUserWidth;
	mTestHeight = mGlobalUserHeight;
	if(mGlobalUserPixFmt >= MC_PIXEL_FORMAT_YUV420P &&
		mGlobalUserPixFmt <= MC_PIXEL_FORMAT_YUV400) {
		mTestPixFmt = (mc_pixel_format_t)mGlobalUserPixFmt;
	} else {
		printf("%s[%d:%ld] Invalid pixel format %d. Using default 0.\n",
			TAG, getpid(), gettid(), mGlobalUserPixFmt);
		mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	}
	mTargetFPS = 60;
	if (mGlobalCodecId == TEST_CODEC_ID_MJPEG ||
		mGlobalCodecId == TEST_CODEC_ID_JPEG) {
		mTestCodec = mGlobalCodecId;
	} else {
		printf("%s[%d:%ld] Invalid codec id %d. Using default %d.\n",
			TAG, getpid(), gettid(), mGlobalCodecId, TEST_CODEC_ID_JPEG);
		mTestCodec = TEST_CODEC_ID_JPEG;
	}
	mTestLog = mGlobalLog;
	mTestTime = mGlobalTestTime;
	mTestInitTime = mGlobalTestInitTime;
	if (mGlobalThreadNum > 0 && mGlobalThreadNum < MAX_JPU_INSTANCE) {
		mTestThreadNum = mGlobalThreadNum;
	} else {
		printf("%s[%d:%ld] Invalid thread number %d. Using default 1.\n",
			TAG, getpid(), gettid(), mGlobalThreadNum);
		mTestThreadNum = 1;
	}
	mTestMd5 = mGlobalMd5;
	mTest12Bit = mGlobal12Bit;
	mTestPF = mGlobalPF;
	mTestSeq = FALSE;
	mTestWorkMode = mGlobalWorkMode;
	if (mTestWorkMode != THREAD_WORK_MODE_POLL &&
		mTestWorkMode != THREAD_WORK_MODE_ASYNC &&
		mTestWorkMode != THREAD_WORK_MODE_SYNC) {
		printf("%s[%d:%ld] Invalid work mode %d. Using default %d.\n",
			TAG, getpid(), gettid(), mTestWorkMode, THREAD_WORK_MODE_POLL);
		mTestWorkMode = THREAD_WORK_MODE_POLL;
	}
	mTestBufMode = mGlobalBufMode;
	if (mTestBufMode != THREAD_BUF_MODE_INTERNAL &&
		mTestBufMode != THREAD_BUF_MODE_EXTERNAL) {
		printf("%s[%d:%ld] Invalid buf mode %d. Using default.\n",
			TAG, getpid(), gettid(), THREAD_BUF_MODE_INTERNAL);
		mTestBufMode = THREAD_BUF_MODE_INTERNAL;
	}
	mTestDelay = mGlobalDelay;
	mTestDelayTime = mGlobalDelayTime;
	mTestFrameRate = mGlobalFrameRate;
	mTestReadOnce = mGlobalReadOnce;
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
	const char *mMd5SpecPrefix;
	int32_t mTestWidth;
	int32_t mTestHeight;
	mc_pixel_format_t mTestPixFmt;
	uint32_t mTestPF;
	uint32_t mTargetFPS;
	int32_t mTestCodec;
	int32_t mTestLog;
	int32_t mTestTime;
	uint64_t mTestInitTime;
	int32_t mTestThreadNum;
	int32_t mTestMd5;
	int32_t mTest12Bit;
	int32_t mTestSeq;
	int32_t mTestWorkMode;
	int32_t mTestBufMode;
	int32_t mTestDelayTime;
	int32_t mTestDelay;
	int32_t mTestFrameRate;
	int32_t mTestReadOnce;
};

static void set_message(MediaCodecTestContext *ctx) {
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	ASSERT_NE(context, nullptr);
	if (ctx->testLog) {
		printf("%s[%d:%ld] set message %d.\n",
			TAG, getpid(), gettid(), ctx->message);
	}

	if (ctx->message & ENC_CONFIG_RATE_CONTROL) {
		ASSERT_EQ(hb_mm_mc_set_rate_control_config(context, &ctx->rc_params),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_MJPEG) {
		ASSERT_EQ(hb_mm_mc_set_mjpeg_config(context, &ctx->mjpeg_params),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_JPEG) {
		ASSERT_EQ(hb_mm_mc_set_jpeg_config(context, &ctx->jpeg_params),
			(int32_t)0);
	}

	if (ctx->message & ENC_CONFIG_SLICE) {
		ASSERT_EQ(hb_mm_mc_set_slice_config(context, &ctx->slice_params),
			(int32_t)HB_MEDIA_ERR_UNSUPPORTED_FEATURE);
	}

	if (ctx->message & ENC_CONFIG_INSERT_USERDATA) {
		hb_u32 length = sizeof(uuid)/sizeof(uuid[0]);
		ASSERT_EQ(hb_mm_mc_insert_user_data(context, uuid, length),
			(int32_t)0);
	}
}

static void set_dynamic_message(MediaCodecTestContext *ctx) {
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	mc_mjpeg_enc_params_t *mjpeg_params;
	mc_jpeg_enc_params_t *jpeg_params;
	ASSERT_NE(context, nullptr);
	if (ctx->testLog) {
		printf("%s[%d:%ld] set dynamic message.\n",
			TAG, getpid(), gettid());
	}

	if (ctx->dynamic_quality) {
		if (context->codec_id == MEDIA_CODEC_ID_JPEG) {
			jpeg_params = &ctx->jpeg_params;
			jpeg_params->quality_factor = 60;
		}
	}

	if (ctx->dynamic_quant_table) {
		static unsigned char lumaSample[64] = {
			0x06, 0x04, 0x04, 0x04, 0x05, 0x04, 0x06, 0x06,
			0x06, 0x06, 0x09, 0x06, 0x05, 0x06, 0x09, 0x0B,
			0x08, 0x06, 0x06, 0x08, 0x0B, 0x0C, 0x0A, 0x0A,
			0x0B, 0x0A, 0x0A, 0x0C, 0x10, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x10, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		};
		static unsigned char chromaSample[64] = {
			0x07, 0x07, 0x07, 0x0D, 0x0C, 0x0D, 0x18, 0x11,
			0x10, 0x18, 0x14, 0x0E, 0x0E, 0x0E, 0x14, 0x14,
			0x0E, 0x0E, 0x0E, 0x0E, 0x14, 0x11, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x11, 0x11, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x11, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
			0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		};
		static unsigned short lumaESSample[64] = {
			16, 11, 10, 16, 24, 40, 51, 61,
			12, 12, 14, 19, 26, 58, 60, 55,
			14, 13, 16, 24, 40, 57, 69, 56,
			14, 17, 22, 29, 51, 87, 80, 62,
			18, 22, 37, 56, 68, 109, 103, 77,
			24, 35, 55, 64, 81, 104, 113, 92,
			49, 64, 78, 87, 103, 121, 120, 101,
			72, 92, 95, 98, 112, 100, 103, 99
		};
		static unsigned short chromaESSample[64] = {
			17, 18, 24, 47, 99, 99, 99, 99,
			18, 21, 26, 66, 99, 99, 99, 99,
			24, 26, 56, 99, 99, 99, 99, 99,
			47, 66, 99, 99, 99, 99, 99, 99,
			99, 99, 99, 99, 99, 99, 99, 99,
			99, 99, 99, 99, 99, 99, 99, 99,
			99, 99, 99, 99, 99, 99, 99, 99,
			99, 99, 99, 99, 99, 99, 99, 99
		};
		if (context->codec_id == MEDIA_CODEC_ID_JPEG) {
			jpeg_params = &ctx->jpeg_params;
			if (context->video_enc_params.jpeg_enc_config.extended_sequential) {
				for (int i = 0; i < 64; i ++) {
					jpeg_params->luma_quant_es_table[i] = lumaESSample[i];
					jpeg_params->chroma_quant_es_table[i] = chromaESSample[i];
				}
			} else {
				for (int i = 0; i < 64; i ++) {
					jpeg_params->luma_quant_table[i] = lumaSample[i];
					jpeg_params->chroma_quant_table[i] = chromaSample[i];
				}
			}
		} else if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
			if (ctx->input_num >= ctx->quant_num) {
				mjpeg_params = &ctx->mjpeg_params;
				if (context->video_enc_params.mjpeg_enc_config.extended_sequential) {
					for (int i = 0; i < 64; i ++) {
						mjpeg_params->luma_quant_es_table[i] = lumaESSample[i];
						mjpeg_params->chroma_quant_es_table[i] = chromaESSample[i];
					}
				} else {
					for (int i = 0; i < 64; i ++) {
						mjpeg_params->luma_quant_table[i] = lumaSample[i];
						mjpeg_params->chroma_quant_table[i] = chromaSample[i];
					}
				}
			}
		}
	}

	if (ctx->dynamic_restart_interval) {
		if (context->codec_id == MEDIA_CODEC_ID_JPEG) {
			jpeg_params = &ctx->jpeg_params;
			jpeg_params->restart_interval = 50;
		} else if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
			if (ctx->input_num >= ctx->rst_num) {
				mjpeg_params = &ctx->mjpeg_params;
				mjpeg_params->restart_interval = 50;
			}
		}
	}

	if (ctx->dynamic_crop) {
		if (context->codec_id == MEDIA_CODEC_ID_JPEG) {
			jpeg_params = &ctx->jpeg_params;
			jpeg_params->crop_en = TRUE;
			jpeg_params->crop_rect.x_pos = 8;
			jpeg_params->crop_rect.y_pos = 8;
			jpeg_params->crop_rect.width = context->video_enc_params.width/2;
			jpeg_params->crop_rect.height = context->video_enc_params.height/2;
		}
	}

	if (context->codec_id == MEDIA_CODEC_ID_JPEG) {
		EXPECT_EQ(hb_mm_mc_set_jpeg_config(context, &ctx->jpeg_params), (int32_t)0);
	} else if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		if (ctx->input_num >= ctx->rst_num) {
			EXPECT_EQ(hb_mm_mc_set_mjpeg_config(context, &ctx->mjpeg_params), (int32_t)0);
		}
	}
}


static int32_t check_and_init_test(MediaCodecTestContext *ctx) {
	int32_t ret = 0, len = 0, i;
	char *inputFileName, *outputFileName, *inputMd5FileName = NULL;
	char *outChgSeqFileName[NUM_OF_CHANGE_SEQUENCE], *inputMd5SeqFileName[NUM_OF_CHANGE_SEQUENCE];
	char outMd5Name[MAX_FILE_PATH] = "";
	char *findstr = NULL;
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	if (ctx->context == NULL) {
		return -1;
	}

	printf("%s[%d:%ld] Thread work in %s mode\n", TAG, getpid(), gettid(),
		ctx->workMode == THREAD_WORK_MODE_SYNC ? "sync" :
		(ctx->workMode == THREAD_WORK_MODE_ASYNC ? "async" : "poll"));

	if (ctx->changeSeq) {
		inputFileName = ctx->inputFileName;
		EXPECT_NE(inputFileName, nullptr);
		if (inputFileName == NULL) {
			return -1;
		}
		printf("%s[%d:%ld] InputFileName = %s\n", TAG, getpid(), gettid(), inputFileName);

		ctx->inFile = fopen(inputFileName, "rb");
		EXPECT_NE(ctx->inFile, nullptr);
		if (ctx->inFile == NULL) {
			return -1;
		}

		for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
			outChgSeqFileName[i] = ctx->outputChgSeqFile[i];
			EXPECT_NE(outChgSeqFileName[i], nullptr);
			if (outChgSeqFileName[i] == NULL) {
				return -1;
			}
			inputMd5SeqFileName[i] = ctx->inputMd5SeqFileName[i];
			printf("%s[%d:%ld] outChgSeqFile[%d] = %s\n", TAG, getpid(), gettid(), i, outChgSeqFileName[i]);
			printf("%s[%d:%ld] InputMd5SeqFile[%d] = %s\n", TAG, getpid(), gettid(), i, inputMd5SeqFileName[i]);

			ctx->outSeqFile[i] = fopen(outChgSeqFileName[i], "wb+");
			EXPECT_NE(ctx->outSeqFile[i], nullptr);
			if (ctx->outSeqFile[i] == NULL) {
				return -1;
			}
		}
	} else {
		inputFileName = ctx->inputFileName;
		outputFileName = ctx->outputFileName;
		inputMd5FileName = ctx->inputMd5FileName;
		printf("%s[%d:%ld] InputFileName = %s\n", TAG, getpid(), gettid(), inputFileName);
		printf("%s[%d:%ld] OutputFileName = %s\n", TAG, getpid(), gettid(), outputFileName);
		printf("%s[%d:%ld] InputMd5File = %s\n", TAG, getpid(), gettid(), inputMd5FileName);

		EXPECT_NE(inputFileName, nullptr);
		EXPECT_NE(outputFileName, nullptr);
		if (inputFileName == NULL || outputFileName == NULL) {
			return -1;
		}

		ctx->inFile = fopen(inputFileName, "rb");
		EXPECT_NE(ctx->inFile, nullptr);
		ctx->outFile = fopen(outputFileName, "wb+");
		EXPECT_NE(ctx->outFile, nullptr);
		if (ctx->inFile == NULL || ctx->outFile == NULL) {
			return -1;
		}
	}

	if (ctx->md5Test == 1) {
		if (ctx->changeSeq) {
			for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
				if (inputMd5SeqFileName[i]) {
					ctx->inSeqMd5File[i] = fopen(inputMd5SeqFileName[i], "rb");
				}
				EXPECT_NE(ctx->inSeqMd5File[i], nullptr);
				if (ctx->inSeqMd5File[i] == NULL) {
					return -1;
				}
			}
		} else {
			if (inputMd5FileName) {
				ctx->inMd5File = fopen(inputMd5FileName, "rb");
			}
			EXPECT_NE(ctx->inMd5File, nullptr);
			if (ctx->inMd5File == NULL) {
				return -1;
			}
		}
	} else if (ctx->md5Test == 2) {
		if (inputMd5FileName && outputFileName) {
			len = strlen(G_OUTPUT_PREFIX);
			snprintf(outMd5Name, MAX_FILE_PATH, "%s", G_OUTPUT_PREFIX);
			findstr = strstr(inputMd5FileName, G_DEFAULT_VIDEO_INPUT_SUFFIX);
			snprintf(outMd5Name + len, MAX_FILE_PATH - len, "%s", findstr);
			ctx->outMd5File = fopen(outMd5Name, "wb+");
		}
		EXPECT_NE(ctx->outMd5File, nullptr);
		if (ctx->outMd5File == NULL) {
			return -1;
		}
	}

	if (ctx->context->encoder == TRUE) {
		printf("%s[%d:%ld] Thread use %s buffer mode, %d rc mode\n", TAG, getpid(), gettid(),
			ctx->context->video_enc_params.external_frame_buf ?
			"external" : "internal",
			ctx->context->video_enc_params.rc_params.mode);
		ctx->bytePerPixel = ((ctx->bit12Test ? 12 : 8) + 7)/8;
		if (ctx->context->video_enc_params.external_frame_buf) {
			ret = hb_mem_module_open();
			EXPECT_EQ(ret, 0);
			if (ret == 0) {
				ctx->ionFd = 1;
			}
			if (ctx->ionFd <= 0) {
				return -1;
			}
			ctx->exFb =	(ExternalFrameBuffer *) malloc(
						ctx->context->video_enc_params.frame_buf_count * sizeof(ExternalFrameBuffer));
			EXPECT_NE(ctx->exFb, nullptr);
			if (ctx->exFb == NULL) {
				return -1;
			}
			float bitDepth = 0.0f;

			mc_pixel_format_t pix_fmt = ctx->context->video_enc_params.pix_fmt;
			if (pix_fmt >= MC_PIXEL_FORMAT_YUV420P &&
				pix_fmt <= MC_PIXEL_FORMAT_NV21) {
				bitDepth = ctx->bytePerPixel * 3/2.0;
			} else if (pix_fmt >= MC_PIXEL_FORMAT_YUV422P &&
				pix_fmt <= MC_PIXEL_FORMAT_VYUY422) {
				bitDepth = ctx->bytePerPixel * 2;
			} else if (pix_fmt >= MC_PIXEL_FORMAT_YUV444 &&
				pix_fmt <= MC_PIXEL_FORMAT_NV42) {
				bitDepth = ctx->bytePerPixel * 3;
			} else if (pix_fmt == MC_PIXEL_FORMAT_YUV440P) {
				bitDepth = ctx->bytePerPixel * 2;
			} else if (pix_fmt == MC_PIXEL_FORMAT_YUV400) {
				bitDepth = ctx->bytePerPixel * 1;
			} else {
				printf("%s[%d:%ld] Invalid pix_fmt %d.\n", TAG, getpid(), gettid(), pix_fmt);
				EXPECT_NE(bitDepth, 0);
				if (bitDepth == 0) {
					return -1;
				}
			}
			for (Uint32 i=0; i<ctx->context->video_enc_params.frame_buf_count; i++) {
				ctx->exFb[i].buf.size = ctx->context->video_enc_params.width
					* ctx->context->video_enc_params.height * bitDepth;
				ret = allocate_ion_mem(ctx->ionFd, &ctx->exFb[i].buf);
				EXPECT_EQ(ret, 0);
				if (ret != 0) {
					return -1;
				}
				ctx->exFb[i].valid = 1;
				ctx->exFb[i].src_idx = i;
				if (ctx->readonce != 0) {
					ret = fread((void *)ctx->exFb[i].buf.virt_addr, 1,
						ctx->exFb[i].buf.size, ctx->inFile);
					if (ret <= 0) {
						ret = fseek(ctx->inFile, 0, SEEK_SET);
						if(ret != 0) {
							printf("%s Failed to rewind input file (pid=%d, tid=%ld)\n",
								TAG, getpid(), gettid());
							return ret;
						}
					}
				}
			}
		}
	} else {
		printf("%s[%d:%ld] Thread use %s buffer mode, %d feed mode.\n", TAG, getpid(), gettid(),
			ctx->context->video_dec_params.external_bitstream_buf ?
			"external" : "internal",
			ctx->context->video_dec_params.feed_mode);
		if (ctx->context->video_dec_params.external_bitstream_buf) {
			ret = hb_mem_module_open();
			EXPECT_EQ(ret, 0);
			if (ret == 0) {
				ctx->ionFd = 1;
			}
			if (ctx->ionFd <= 0) {
				return -1;
			}
			ctx->exBs =
				(ExternalStreamBuffer *) malloc(
					ctx->context->video_dec_params.bitstream_buf_count * sizeof(ExternalStreamBuffer));
			EXPECT_NE(ctx->exBs, nullptr);
			if (ctx->exBs == NULL) {
				return -1;
			}
			for (Uint32 i=0; i<ctx->context->video_dec_params.bitstream_buf_count; i++) {
				ctx->exBs[i].buf.size = ctx->context->video_dec_params.bitstream_buf_size;
				ret = allocate_ion_mem(ctx->ionFd, &ctx->exBs[i].buf);
				if (ret != 0) {
					return -1;
				}
				ctx->exBs[i].valid = 1;
				ctx->exBs[i].src_idx = i;
				if (ctx->readonce != 0) {
					ctx->exBs[i].onceflags = 0;
				}
			}
		}
	}

	// open decode files
	if (ctx->context->encoder != TRUE) {
		if (ctx->context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
			ret = avformat_open_input(&ctx->avContext, ctx->inputFileName, 0, 0);
			EXPECT_GE(ret, 0);
			if (ret < 0) {
				return ret;
			}
			ret = avformat_find_stream_info(ctx->avContext, 0);
			EXPECT_GE(ret, 0);
			if (ret < 0) {
				return ret;
			}
			ctx->videoIndex = av_find_best_stream(ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
			EXPECT_GE(ctx->videoIndex, 0);
			if (ctx->videoIndex < 0) {
				return -1;
			}
			av_init_packet(&ctx->avpacket);
		}
	}
	return 0;
}

static int check_and_release_test(MediaCodecTestContext *ctx) {
	int32_t ret = 0, i;
	int md5Match, md5SeqMatch[3];
	int wholeFileSize = 0;
	uint8_t *md5Buffer = NULL;
	uint8_t *md5ValBuffer = NULL;
	char md5String[MD5_SIZE * 2 + 1] = "";
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	EXPECT_NE(ctx->inFile, nullptr);
	if (ctx->context == NULL || ctx->inFile == NULL) {
		return -1;
	}

	if (ctx->changeSeq) {
		for (i = 0; i < NUM_OF_CHANGE_SEQUENCE; i++) {
			EXPECT_NE(ctx->outSeqFile[i], nullptr);
			if (ctx->outSeqFile[i] == NULL) {
				return -1;
			}
		}
	} else {
		EXPECT_NE(ctx->outFile, nullptr);
		if (ctx->outFile == NULL) {
			return -1;
		}
	}

	if (ctx->context->encoder != TRUE) {
		if (ctx->context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
			if (ctx->avContext) {
				avformat_close_input(&ctx->avContext);
			}
		}
	}
	if (ctx->context->encoder == TRUE) {
		if (ctx->context->video_enc_params.external_frame_buf) {
			if (ctx->exFb) {
				for (Uint32 i=0; i<ctx->context->video_enc_params.frame_buf_count; i++) {
					ret = release_ion_mem(ctx->ionFd, &ctx->exFb[i].buf);
					EXPECT_EQ(ret, 0);
				}
				free(ctx->exFb);
			}
		}
	} else {
		if (ctx->context->video_dec_params.external_bitstream_buf) {
			if (ctx->exBs) {
				for (Uint32 i=0; i<ctx->context->video_dec_params.bitstream_buf_count; i++) {
					ret = release_ion_mem(ctx->ionFd, &ctx->exBs[i].buf);
					EXPECT_EQ(ret, 0);
				}
				free(ctx->exBs);
			}
		}
	}

	if (ctx->ionFd) {
		hb_mem_module_close();
	}

	if (ctx->md5Test) {
		if (ctx->changeSeq) {
			for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
				if (ctx->inSeqMd5File[i]) {
					fseek(ctx->outSeqFile[i], 0, SEEK_END);
					wholeFileSize = ftell(ctx->outSeqFile[i]);
					fseek(ctx->outSeqFile[i], 0, SEEK_SET);
					if (wholeFileSize <= 0) {
						return -1;
					}
					md5Buffer = (uint8_t *)malloc(wholeFileSize);			
					EXPECT_NE(md5Buffer, nullptr);
					if (md5Buffer == NULL) {
						return -1;
					} else {
						ret = fread(md5Buffer, wholeFileSize, 1, ctx->outSeqFile[i]);
					}
					if (ret <= 0) {
						printf("%s no output data read.\n", TAG);
					}
					md5SeqMatch[i] = compare_md5_value(MD5_SIZE, ctx->inSeqMd5File[i],
						md5Buffer, wholeFileSize);
					free(md5Buffer);

					fclose(ctx->inSeqMd5File[i]);
					EXPECT_EQ(md5SeqMatch[i], 1);
					if (md5SeqMatch[i] != 1) {
						return -1;
					}
				}
			}
		} else if (!ctx->changeSeq && (ctx->inMd5File || ctx->outMd5File)) {
			fseek(ctx->outFile, 0, SEEK_END);
			wholeFileSize = ftell(ctx->outFile);
			fseek(ctx->outFile, 0, SEEK_SET);
			if (wholeFileSize > 0) {
				md5Buffer = (uint8_t *)malloc(wholeFileSize);
			}
			EXPECT_NE(md5Buffer, nullptr);
			if (md5Buffer == NULL) {
				return -1;
			}
			ret = fread(md5Buffer, wholeFileSize, 1, ctx->outFile);
			if (ret <= 0) {
				printf("%s no output data read.\n", TAG);
			} else if ((ctx->md5Test == 1) && ctx->inMd5File) {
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
	}

	if (ctx->outFile) {
		fclose(ctx->outFile);
	}
	for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
		if (ctx->outSeqFile[i]) {
			fclose(ctx->outSeqFile[i]);
		}
	}

	if (ctx->inFile) {
		fclose(ctx->inFile);
	}

	return 0;
}

static int write_output_streams(MediaCodecTestContext *ctx,
			media_codec_buffer_t *outputBuffer) {
	int32_t ret = 0;
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	EXPECT_NE(ctx->inFile, nullptr);
	EXPECT_NE(ctx->outFile, nullptr);
	EXPECT_NE(outputBuffer, nullptr);
	if (ctx->context == NULL || ctx->inFile == NULL ||
	ctx->outFile == NULL || outputBuffer == NULL) {
		printf("%s[%d:%ld] Invalid parameters(%s).\n",
			TAG, getpid(), gettid(), __FUNCTION__);
		return -1;
	}
	if (!ctx->pfTest) {
		fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size,
			1, ctx->outFile);
	}

	return ret;
}

static int write_output_frames(MediaCodecTestContext *ctx,
				media_codec_buffer_t *outputBuffer) {
	int32_t ret = 0, i;
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	EXPECT_NE(ctx->inFile, nullptr);
	EXPECT_NE(outputBuffer, nullptr);
	if (ctx->context == NULL || ctx->inFile == NULL || outputBuffer == NULL) {
		printf("%s[%d:%ld] Invalid parameters(%s).\n",
			TAG, getpid(), gettid(), __FUNCTION__);
		return -1;
	}

	if (ctx->changeSeq) {
		for (i = 0; i < NUM_OF_CHANGE_SEQUENCE; i++) {
			EXPECT_NE(ctx->outSeqFile[i], nullptr);
			if (ctx->outSeqFile[i] == NULL) {
				return -1;
			}
		}
	} else {
		EXPECT_NE(ctx->outFile, nullptr);
		if (ctx->outFile == NULL) {
			return -1;
		}
	}

	if (ctx->changeSeq) {
		ctx->sequence_width[0] = ctx->avContext->streams[ctx->videoIndex]->codecpar->width;
		ctx->sequence_height[0] = ctx->avContext->streams[ctx->videoIndex]->codecpar->height;
		if (ctx->sequence_width[0] != outputBuffer->vframe_buf.width || ctx->sequence_height[0] != outputBuffer->vframe_buf.height) {
			if (!ctx->sequence_width[1] && !ctx->sequence_height[1]) {
				ctx->sequence_width[1] = outputBuffer->vframe_buf.width;
				ctx->sequence_height[1] = outputBuffer->vframe_buf.height;
			} else if (ctx->sequence_width[1] != outputBuffer->vframe_buf.width || ctx->sequence_height[1] != outputBuffer->vframe_buf.height) {
				ctx->sequence_width[2] = outputBuffer->vframe_buf.width;
				ctx->sequence_height[2] = outputBuffer->vframe_buf.height;
			}
		}
		for (i = 0; i < NUM_OF_CHANGE_SEQUENCE; i++) {
			if (outputBuffer->vframe_buf.width == ctx->sequence_width[i] && outputBuffer->vframe_buf.height == ctx->sequence_height[i]) {
				if (!ctx->pfTest) {
					fwrite(outputBuffer->vframe_buf.vir_ptr[0], outputBuffer->vframe_buf.size, 1, ctx->outSeqFile[i]);
				}
				break;
			}
		}
	} else {
		if (!ctx->pfTest) {
			fwrite(outputBuffer->vframe_buf.vir_ptr[0], outputBuffer->vframe_buf.size, 1, ctx->outFile);
		}
	}

	return ret;
}

static int read_encoding_frame(MediaCodecTestContext *ctx, hb_s32 bytePerPixel,
		media_codec_buffer_t *inputBuffer, ExternalFrameBuffer *exFb,
		FILE *inFile) {
	int ret = 0;
	media_codec_context_t *context;

	if (!ctx || !inputBuffer || !inFile) {
		return -1;
	}

	context = ctx->context;
	if (!context) {
		return -1;
	}
	int lumaSize = 0, chromaSize = 0, chromaCbSize = 0, chromaCrSize = 0;
	mc_pixel_format_t pix_fmt = context->video_enc_params.pix_fmt;
	hb_s32 width = context->video_enc_params.width;
	hb_s32 height = context->video_enc_params.height;
	hb_u8 *input_virY = inputBuffer->vframe_buf.vir_ptr[0];
	hb_u8 *input_virCb = inputBuffer->vframe_buf.vir_ptr[1];
	hb_u8 *input_virCr = inputBuffer->vframe_buf.vir_ptr[2];

	if (context->video_enc_params.external_frame_buf && !exFb) {
		return -1;
	}

	switch (pix_fmt) {
	case MC_PIXEL_FORMAT_YUV420P:
	case MC_PIXEL_FORMAT_NV12:
	case MC_PIXEL_FORMAT_NV21:
		lumaSize = width * height * bytePerPixel;
		chromaSize = lumaSize/2;
		if (context->video_enc_params.external_frame_buf) {
			input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
			input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize);
			input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
				(pix_fmt == MC_PIXEL_FORMAT_YUV420P) ?
				(hb_u8 *)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.phy_ptr[0] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
			inputBuffer->vframe_buf.phy_ptr[1] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize);
			inputBuffer->vframe_buf.phy_ptr[2] =
				(pix_fmt == MC_PIXEL_FORMAT_YUV420P) ?
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
			inputBuffer->vframe_buf.fd[0] = exFb[inputBuffer->vframe_buf.src_idx].buf.fd;
			if (ctx->readonce != 0) {
				return lumaSize;
			}
		}
		ret = fread(input_virY, lumaSize, 1, inFile);
		if (pix_fmt == MC_PIXEL_FORMAT_YUV420P) {
			chromaCbSize = chromaCrSize = chromaSize/2;
			ret = fread(input_virCb, chromaCbSize, 1, inFile);
			ret = fread(input_virCr, chromaCrSize, 1, inFile);
		} else {
			ret = fread(input_virCb, chromaSize, 1, inFile);
		}
		break;
	case MC_PIXEL_FORMAT_YUV422P:
	case MC_PIXEL_FORMAT_NV16:
	case MC_PIXEL_FORMAT_NV61:
	case MC_PIXEL_FORMAT_YUV440P:
		lumaSize = width * height * bytePerPixel;
		chromaSize = lumaSize;
		if (context->video_enc_params.external_frame_buf) {
			input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
			input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize);
			input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
				((pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
				(pix_fmt == MC_PIXEL_FORMAT_YUV440P)) ?
				(hb_u8 *)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.phy_ptr[0] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
			inputBuffer->vframe_buf.phy_ptr[1] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize);
			inputBuffer->vframe_buf.phy_ptr[2] =
				((pix_fmt == MC_PIXEL_FORMAT_YUV422P) ||
				(pix_fmt == MC_PIXEL_FORMAT_YUV440P)) ?
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
			inputBuffer->vframe_buf.fd[0] = exFb[inputBuffer->vframe_buf.src_idx].buf.fd;
			if (ctx->readonce != 0) {
				return lumaSize;
			}
		}
		ret = fread(input_virY, lumaSize, 1, inFile);
		if (pix_fmt == MC_PIXEL_FORMAT_YUV422P ||
			pix_fmt == MC_PIXEL_FORMAT_YUV440P) {
			chromaCbSize = chromaCrSize = chromaSize/2;
			ret = fread(input_virCb, chromaCbSize, 1, inFile);
			ret = fread(input_virCr, chromaCrSize, 1, inFile);
		} else {
			ret = fread(input_virCb, chromaSize, 1, inFile);
		}
		break;
	case MC_PIXEL_FORMAT_UYVY422:
	case MC_PIXEL_FORMAT_VYUY422:
	case MC_PIXEL_FORMAT_YVYU422:
	case MC_PIXEL_FORMAT_YUYV422:
	case MC_PIXEL_FORMAT_YUV444:
	case MC_PIXEL_FORMAT_YUV400:
		if (pix_fmt == MC_PIXEL_FORMAT_YUV444) {
			lumaSize = width * height * bytePerPixel * 3;
		} else if (pix_fmt == MC_PIXEL_FORMAT_YUV400) {
			lumaSize = width * height * bytePerPixel * 1;
		} else {
			lumaSize = width * height * bytePerPixel * 2;
		}
		if (context->video_enc_params.external_frame_buf) {
			input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
			input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = 0;
			input_virCr = inputBuffer->vframe_buf.vir_ptr[2] = 0;
			inputBuffer->vframe_buf.phy_ptr[0] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
			inputBuffer->vframe_buf.phy_ptr[1] = 0;
			inputBuffer->vframe_buf.phy_ptr[2] = 0;
			inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
			inputBuffer->vframe_buf.fd[0] = exFb[inputBuffer->vframe_buf.src_idx].buf.fd;
			if (ctx->readonce != 0) {
				return lumaSize;
			}
		}
		ret = fread(input_virY, lumaSize, 1, inFile);
		break;
	case MC_PIXEL_FORMAT_YUV444P:
	case MC_PIXEL_FORMAT_NV24:
	case MC_PIXEL_FORMAT_NV42:
		lumaSize =width * height * bytePerPixel;
		chromaSize = 2*lumaSize;
		if (context->video_enc_params.external_frame_buf) {
			input_virY = inputBuffer->vframe_buf.vir_ptr[0] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr;
			input_virCb = inputBuffer->vframe_buf.vir_ptr[1] = (hb_u8 *)
				exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize);
			input_virCr = inputBuffer->vframe_buf.vir_ptr[2] =
				(pix_fmt == MC_PIXEL_FORMAT_YUV444P) ?
				(hb_u8 *)exFb[inputBuffer->vframe_buf.src_idx].buf.virt_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.phy_ptr[0] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr;
			inputBuffer->vframe_buf.phy_ptr[1] =
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize);
			inputBuffer->vframe_buf.phy_ptr[2] =
				(pix_fmt == MC_PIXEL_FORMAT_YUV444P) ?
				exFb[inputBuffer->vframe_buf.src_idx].buf.phys_addr
				+ (lumaSize + chromaSize/2) : 0;
			inputBuffer->vframe_buf.size = exFb[inputBuffer->vframe_buf.src_idx].buf.size;
			inputBuffer->vframe_buf.fd[0] = exFb[inputBuffer->vframe_buf.src_idx].buf.fd;
			if (ctx->readonce != 0) {
				return lumaSize;
			}
		}
		ret = fread(input_virY, lumaSize, 1, inFile);
		if (pix_fmt == MC_PIXEL_FORMAT_YUV444P) {
			chromaCbSize = chromaCrSize = chromaSize/2;
			ret = fread(input_virCb, chromaCbSize, 1, inFile);
			ret = fread(input_virCr, chromaCrSize, 1, inFile);
		} else {
			ret = fread(input_virCb, chromaSize, 1, inFile);
		}
		break;
	default:
		ret = -1;
		break;
	}
	return ret;
}

static int read_input_frames(MediaCodecTestContext *ctx,
				media_codec_buffer_t *inputBuffer) {
	Uint64 curTime = 0;
	int32_t ret = 0;
	int32_t doRead = TRUE, doRewind = FALSE;
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	EXPECT_NE(ctx->inFile, nullptr);
	EXPECT_NE(ctx->outFile, nullptr);
	EXPECT_NE(inputBuffer, nullptr);
	if (ctx->context == NULL || ctx->inFile == NULL ||
		ctx->outFile == NULL || inputBuffer == NULL) {
		printf("%s[%d:%ld] Invalid parameters(%s).\n",
			TAG, getpid(), gettid(), __FUNCTION__);
		return -1;
	}

	if (ctx->pfTest) {
		doRewind = TRUE;
		curTime = osal_gettime();
		if ((curTime - ctx->startTime)/1000 < (uint32_t)ctx->duration) {
			doRead = TRUE;
		} else {
			printf("%s[%d:%ld] Time up(%d)\n", TAG, getpid(), gettid(), ctx->duration);
			doRead = FALSE;
			ret = 0;
		}
	}

	if (ctx->context->video_enc_params.external_frame_buf) {
		// release input buffer and take it as the new input buffer
		Uint32 k = 0;
		for (; k<ctx->context->video_enc_params.frame_buf_count; k++) {
			if (ctx->exFb[k].valid &&
				ctx->exFb[k].src_idx == inputBuffer->vframe_buf.src_idx) {
				break;
			}
		}
		EXPECT_NE(k, ctx->context->video_enc_params.frame_buf_count);
		if (k == ctx->context->video_enc_params.frame_buf_count) {
			return -1;
		}
	}

	if (doRead == FALSE) {
		return ret;
	}

	do {
		ret = read_encoding_frame(ctx, ctx->bytePerPixel,
						inputBuffer, ctx->exFb, ctx->inFile);
		if (ret <= 0 && doRewind == FALSE) {
			printf("%s[%d:%ld] Failed to read input file (size=%d)\n",
				TAG, getpid(), gettid(), inputBuffer->vframe_buf.size);
		}

		if (ret <= 0 && doRewind == TRUE) {
			if (fseek(ctx->inFile, 0, SEEK_SET)) {
				printf("%s[%d:%ld] Failed to rewind input file.\n",
					TAG, getpid(), gettid());
				break;
			}
		}
	} while (ret == 0 && doRewind == TRUE);

	return ret;
}

static int read_input_streams(MediaCodecTestContext *ctx,
				media_codec_buffer_t *inputBuffer) {
	Uint64 curTime = 0;
	int ret = 0;
	int32_t doRead = TRUE, doRewind = FALSE;
	int bufSize = 0;
	Uint32 k = 0;
	void *bufPtr = NULL;
	EXPECT_NE(ctx, nullptr);
	if (ctx == NULL) {
		return -1;
	}
	EXPECT_NE(ctx->context, nullptr);
	EXPECT_NE(ctx->inFile, nullptr);
	EXPECT_NE(inputBuffer, nullptr);
	if (ctx->context == NULL || ctx->inFile == NULL || inputBuffer == NULL) {
		printf("%s[%d:%ld] Invalid parameters(%s).\n",
			TAG, getpid(), gettid(), __FUNCTION__);
		return -1;
	}

	if (ctx->pfTest) {
		doRewind = TRUE;
		curTime = osal_gettime();
		if ((curTime - ctx->startTime)/1000 < (uint32_t)ctx->duration) {
			doRead = TRUE;
		} else {
			printf("%s[%d:%ld] Time up(%d)\n",
				TAG, getpid(), gettid(), ctx->duration);
			doRead = FALSE;
			ret = -1;
		}
	}

	if (ctx->context->video_dec_params.external_bitstream_buf) {
		for (; k<ctx->context->video_dec_params.bitstream_buf_count; k++) {
			if (ctx->exBs[k].valid &&
				ctx->exBs[k].src_idx == inputBuffer->vstream_buf.src_idx) {
				break;
			}
		}
		EXPECT_NE(k, ctx->context->video_dec_params.bitstream_buf_count);
		if (k == ctx->context->video_dec_params.bitstream_buf_count) {
			return -1;
		}
		bufPtr = (void *)ctx->exBs[k].buf.virt_addr;
		bufSize = ctx->exBs[k].buf.size;
		inputBuffer->vstream_buf.fd = ctx->exBs[k].buf.fd;
		inputBuffer->vstream_buf.phy_ptr =
			ctx->exBs[k].buf.phys_addr;
		inputBuffer->vstream_buf.vir_ptr =
			(hb_u8 *)ctx->exBs[k].buf.virt_addr;
		if (ctx->readonce != 0 && ctx->exBs[k].onceflags >= (int32_t)ctx->context->video_dec_params.bitstream_buf_count) {
			inputBuffer->vstream_buf.size = ctx->exBs[k].readsize;
			return bufSize;
		}
	} else {
		bufPtr = (void *)inputBuffer->vstream_buf.vir_ptr;
		bufSize = inputBuffer->vstream_buf.size;
	}

	if (doRead == FALSE) {
		return ret;
	}

	if (ctx->context->video_dec_params.feed_mode == MC_FEEDING_MODE_FRAME_SIZE) {
		do {
			ret = av_read_frame(ctx->avContext, &ctx->avpacket);
			if (ret < 0 && doRewind == FALSE) {
				printf("%s[%d:%ld] Failed to read input file (error=0x%x)\n",
					TAG, getpid(), gettid(), ret);
			}

			if (ret < 0 && doRewind == TRUE) {
				avformat_close_input(&ctx->avContext);
				ctx->avContext = NULL;
				ctx->videoIndex = -1;

				ret = avformat_open_input(&ctx->avContext, ctx->inputFileName, 0, 0);
				EXPECT_GE(ret, 0);
				if (ret < 0) {
					break;
				}

				ret = avformat_find_stream_info(ctx->avContext, 0);
				EXPECT_GE(ret, 0);
				if (ret < 0) {
					break;
				}

				ctx->videoIndex = av_find_best_stream(ctx->avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
				EXPECT_GE(ctx->videoIndex, 0);
				if (ctx->videoIndex < 0) {
					ret = -1;
					break;
				}
				av_init_packet(&ctx->avpacket);
				ret = av_read_frame(ctx->avContext, &ctx->avpacket);
			}
		} while (ret < 0 && doRewind == TRUE);

		if (ret < 0) {
			if (ret == AVERROR_EOF || ctx->avContext->pb->eof_reached == TRUE) {
				printf("%s[%d:%ld] End of file!\n", TAG, getpid(), gettid());
				inputBuffer->vstream_buf.size = 0;
				inputBuffer->vstream_buf.stream_end = TRUE;
				ctx->lastStream = 1;
			} else {
				printf("%s[%d:%ld] Failed to av_read_frame error(0x%08x)\n",
					TAG, getpid(), gettid(), ret);
			}

			return ret;
		}

		if (ctx->testLog) {
			printf("%s[%d:%ld] Read packet size %d\n",
				TAG, getpid(), gettid(), ctx->avpacket.size);
		}

		if ((ctx->avpacket.size <= bufSize)) {
			memcpy(bufPtr, ctx->avpacket.data, ctx->avpacket.size);
			inputBuffer->vstream_buf.size = ctx->avpacket.size;
			av_packet_unref(&ctx->avpacket);
			ctx->avpacket.size = 0;
			if (ctx->readonce != 0 && ctx->context->video_dec_params.external_bitstream_buf != 0) {
				ctx->exBs[k].readsize = inputBuffer->vstream_buf.size;
				ctx->exBs[k].onceflags++;
			}
		} else {
			printf("%s[%d:%ld] The stream buffer is too small!\n", TAG, getpid(), gettid());
			ctx->lastStream = 1;

			return -1;
		}
	}

	return ret;
}


static void do_sync_decoding(void *arg) {
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	hb_s32 ret = 0;
	hb_s32 step = 0;
	media_codec_context_t *context;
	media_codec_buffer_t inputBuffer;
	media_codec_buffer_t outputBuffer;
	int32_t decStartTime = 0, decFinishTime = 0;

	ctx->workMode = THREAD_WORK_MODE_SYNC;
	ASSERT_EQ(check_and_init_test(ctx), 0);
	context = ctx->context;

	//get current time
	ctx->startTime = osal_gettime();

	if (ctx->testLog) {
	printf("%s[%d:%ld] Step %d initialize (outFile=%s, FileFd=%p)\n",
		TAG, getpid(), gettid(), step++, ctx->outputFileName, ctx->outFile);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n", TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d start\n", TAG, getpid(), gettid(), step++);
	}
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	/* decode loop */
	for (;;) {
		if (!ctx->lastStream) {
			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d dequeue input\n", TAG, getpid(), gettid(), step++);
			}
			/* process input stream */
			memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue input buffer */
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (!ret) {
				if (ctx->testLog) {
					printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
						TAG, getpid(), gettid(), inputBuffer.vstream_buf.vir_ptr,
						inputBuffer.vstream_buf.phy_ptr,
						inputBuffer.vstream_buf.size);
				}

				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d feed input\n", TAG, getpid(), gettid(), step++);
				}

				ret = read_input_streams(ctx, &inputBuffer);
				if (ret < 0) {
					printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
						TAG, getpid(), gettid(), ret);
					inputBuffer.vstream_buf.stream_end = TRUE;
					inputBuffer.vstream_buf.size = 0;
					ctx->lastStream = 1;
				}

				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d queue input(size=%d)\n",
						TAG, getpid(), gettid(), step++, inputBuffer.vstream_buf.size);
				}
				/* queue input buffer */
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret != 0) {
					break;
				}
				if (ctx->delaytest) {
					decStartTime = osal_gettime();
				}
			} else {
				printf("%s[%d:%ld] Dequeue input buffer failed ret = 0x%x.\n",
						TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}

		if (!ctx->lastFrame) {
			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d dequeue output\n", TAG, getpid(), gettid(), step++);
			}
			/* process output frame */
			memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));

			/* dequeue output buffer */
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL,
			1000);
			if (!ret) {
				if (ctx->testLog) {
					printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
						TAG, getpid(), gettid(), outputBuffer.vframe_buf.vir_ptr[0],
						outputBuffer.vframe_buf.phy_ptr[0],
						outputBuffer.vframe_buf.size, ctx->outFile);
				}
				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d write output file\n", TAG, getpid(), gettid(), step++);
				}
				if (ctx->delaytest) {
					decFinishTime = osal_gettime();
					if ((decFinishTime - decStartTime) >= ctx->delaytime) {
						printf("%s[%d:%ld] Decoding time is %d, more than %dms\n", TAG, getpid(), gettid(), decFinishTime - decStartTime, ctx->delaytime);
						ASSERT_LE((decFinishTime - decStartTime), ctx->delaytime);
					}
				}
				ASSERT_EQ(write_output_frames(ctx, &outputBuffer), 0);
				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d queue output\n", TAG, getpid(), gettid(), step++);
				}

				/* enqueue(turn back) output buffer */
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret) {
					break;
				}
				if (outputBuffer.vframe_buf.frame_end) {
					printf("%s[%d:%ld] There is no more output data!\n", TAG, getpid(), gettid());
					ctx->lastFrame = 1;
					break;
				}
			} else {
				char info[256];
				hb_mm_strerror(ret, info, 256);
				printf("%s[%d:%ld] dequeue output buffer fail.(%s)\n", TAG, getpid(), gettid(), info);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(check_and_release_test(ctx), 0);
}

static void do_sync_encoding(void *arg) {
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	hb_s32 ret = 0;
	int step = 0;
	float n1=0;
	float n2=0;
	float t1=0;
	float t2=0;
	float sum_time = 0;
	int32_t fps = 0;
	media_codec_context_t *context;
	media_codec_buffer_t inputBuffer;
	media_codec_buffer_t outputBuffer;
	int32_t encStartTime = 0, encFinishTime = 0;

	ctx->workMode = THREAD_WORK_MODE_SYNC;
	ASSERT_EQ(check_and_init_test(ctx), 0);
	context = ctx->context;

	ctx->startTime = osal_gettime();

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d initialize (outFile=%s, FileFd=%p)\n",
			TAG, getpid(), gettid(), step++, ctx->outputFileName, ctx->outFile);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	set_message(ctx);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n", TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	if (ret) {
		hb_mm_mc_release(context);
	}

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d start\n", TAG, getpid(), gettid(), step++);
	}
	ASSERT_EQ(ret, (int32_t)0);
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	/* encode loop */
	for (;;) {
		if (!ctx->lastFrame) {
			/* process input stream */
			memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue input buffer */
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (ctx->testLog) {
				printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
					TAG, getpid(), gettid(), inputBuffer.vframe_buf.vir_ptr[0],
					inputBuffer.vframe_buf.phy_ptr[0],
					inputBuffer.vframe_buf.size);
			}
			if (!ret) {
				ret = read_input_frames(ctx, &inputBuffer);
				if (ret <= 0) {
					printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
						TAG, getpid(), gettid(), ret);
					inputBuffer.vframe_buf.size = 0;
					inputBuffer.vframe_buf.frame_end = TRUE;
					ctx->lastFrame = 1;
				}
				if (ctx->testLog) {
					printf("%s[%d:%ld] Feed yuv size: %d.\n", TAG, getpid(), gettid(), inputBuffer.vframe_buf.size);
				}

				ctx->input_num++;
				if (ctx->dynamic_test) {
					set_dynamic_message(ctx);
				}

				t1 = osal_gettime();
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret != 0) {
					break;
				}
				if (ctx->delaytest == 0) {
					encStartTime = osal_gettime();
				}
			} else {
				printf("%s[%d:%ld] Dequeue input buffer failed, ret = 0x%x.\n", TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}

		if (!ctx->lastStream) {
			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d dequeue output\n", TAG, getpid(), gettid(), step++);
			}
			/* process output frame */
			memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue output buffer */
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL, 
			1000);
			if (ctx->testLog) {
				printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
					TAG, getpid(), gettid(), outputBuffer.vstream_buf.vir_ptr,
					outputBuffer.vstream_buf.phy_ptr, outputBuffer.vstream_buf.size,
					ctx->outFile);
			}
			t2 = osal_gettime();
			if (!ret) {
				/* consume output buffer */
				if (ctx->testLog) {
					printf("%s[%d:%ld] Dequeue Ptr: %p len: %d.\n", TAG, getpid(), gettid(), outputBuffer.vstream_buf.vir_ptr,
						outputBuffer.vstream_buf.size);
				}
				if (ctx->delaytest) {
					encFinishTime = osal_gettime();
					if ((encFinishTime - encStartTime) >= ctx->delaytime) {
						printf("%s[%d:%ld] Encoding time is %d, more than %dms\n", TAG, getpid(), gettid(), encFinishTime - encStartTime, ctx->delaytime);
						ASSERT_LE((encFinishTime - encStartTime), ctx->delaytime);
					}
				}
				ASSERT_EQ(write_output_streams(ctx, &outputBuffer), 0);
				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d queue output\n", TAG, getpid(), gettid(), step++);
				}
				/* enqueue(turn back) output buffer */
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret) {
					break;
				}
				sum_time += ((n2-n1) + (t2-t1));
				fps++;
				if (fps % 100 == 0) {
					if (ctx->testLog) {
						printf("%s[%d:%ld] fps: %5f.\n", TAG, getpid(), gettid(), fps/(sum_time/1000.0));
					}
				}
				if (ctx->testLog) {
					printf("%s[%d:%ld] Dequeue output buffer and render %5f  %5f.\n", TAG, getpid(), gettid(), n2-n1,t2-t1);
				}
				if (outputBuffer.vstream_buf.stream_end) {
					printf("%s[%d:%ld] end of stream. no more output buffer.\n", TAG, getpid(), gettid());
					ctx->lastStream = 1;
					break;
				}
			} else {
				printf("%s[%d:%ld] dequeue output buffer failed(0x%x).\n", TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}
	}

	if (!ctx->abnormalQuit) {
		ret = hb_mm_mc_stop(context);
		EXPECT_EQ(ret, (int32_t)0);
		ret = hb_mm_mc_release(context);
		EXPECT_EQ(ret, (int32_t)0);
	}
	
	ASSERT_EQ(check_and_release_test(ctx), 0);
}

static void on_encoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t *inputBuffer) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	int step=0;
	hb_s32 ret = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->context, nullptr);
	ASSERT_NE(asyncCtx->inFile, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	if (asyncCtx->targetFps <= 0) {
		asyncCtx->targetFps = 60;
	}

	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
			TAG, getpid(), gettid(), inputBuffer->vframe_buf.vir_ptr[0],
			inputBuffer->vframe_buf.phy_ptr[0],
			inputBuffer->vframe_buf.size);
	}

	if (!asyncCtx->lastFrame) {
		if (asyncCtx->testLog) {
			printf("%s[%d:%ld] Step %d feed input\n", TAG, getpid(), gettid(), step++);
		}
		ret = read_input_frames(asyncCtx, inputBuffer);
		if (ret <= 0) {
			printf("%s[%d:%ld] There is no more input data!\n", TAG, getpid(), gettid());
			inputBuffer->vframe_buf.size = 0;
			inputBuffer->vframe_buf.frame_end = TRUE;
			asyncCtx->lastFrame = 1;
		}
	} else {
		printf("%s[%d:%ld] Don't call me again!!!(%s)\n", TAG, getpid(),
			gettid(), __FUNCTION__);
		inputBuffer->vframe_buf.frame_end = TRUE;
		inputBuffer->vframe_buf.size = 0;
	}
}

static void on_encoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t *outputBuffer, media_codec_output_buffer_info_t *extraInfo) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->context, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p.\n",
			TAG, getpid(), gettid(), outputBuffer->vstream_buf.vir_ptr,
			outputBuffer->vstream_buf.phy_ptr,
			outputBuffer->vstream_buf.size, asyncCtx->outFile);
	}
	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] Step %d write output file\n",
			TAG, getpid(), gettid(), step++);
	}
	ASSERT_EQ(write_output_streams(asyncCtx, outputBuffer), 0);
	if (outputBuffer->vstream_buf.stream_end) {
		printf("%s[%d:%ld] There is no more output data!\n", TAG, getpid(), gettid());
		asyncCtx->lastStream = 1;
	}
}

static void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->context, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		printf("%s[%d:%ld] ERROR happened!\n", TAG, getpid(), gettid());
	}
}

static void do_async_encoding(void *arg) {
	hb_s32 ret = 0;
	int step = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context;
	media_codec_callback_t callback;

	ctx->workMode = THREAD_WORK_MODE_ASYNC;
	ASSERT_EQ(check_and_init_test(ctx), 0);
	context = ctx->context;

	//get current time
	ctx->startTime = osal_gettime();

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d initialize (outFile=%s, FileFd=%p)\n",
			TAG, getpid(), gettid(), step++, ctx->outputFileName, ctx->outFile);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d register listener\n",
			TAG, getpid(), gettid(), step++);
	}
	callback.on_input_buffer_available = on_encoder_input_buffer_available;
	callback.on_output_buffer_available = on_encoder_output_buffer_available;
	callback.on_media_codec_message = on_encoder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, ctx);
	ASSERT_EQ(ret, (int32_t)0);
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n", TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d start\n", TAG, getpid(), gettid(), step++);
	}
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);
	while(!ctx->lastStream) {
		sleep(1);
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(check_and_release_test(ctx), 0);
}


static void on_decoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t *inputBuffer) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	int step=0;
	hb_s32 ret = -1;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->context, nullptr);
	ASSERT_NE(asyncCtx->avContext, nullptr);
	ASSERT_NE(inputBuffer, nullptr);
	
	if (asyncCtx->targetFps <= 0) {
		asyncCtx->targetFps = 60;
	}

	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
			TAG, getpid(), gettid(), inputBuffer->vstream_buf.vir_ptr,
			inputBuffer->vstream_buf.phy_ptr,
			inputBuffer->vstream_buf.size);
	}

	if (!asyncCtx->lastStream) {
		if (asyncCtx->testLog) {
			printf("%s[%d:%ld] Step %d feed input\n", TAG, getpid(), gettid(), step++);
		}

		ret = read_input_streams(asyncCtx, inputBuffer);
		if (ret < 0) {
			printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
				TAG, getpid(), gettid(), ret);
			inputBuffer->vstream_buf.stream_end = TRUE;
			inputBuffer->vstream_buf.size = 0;
			asyncCtx->lastStream = 1;
		}
	}
}
	
static void on_decoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t *outputBuffer, media_codec_output_buffer_info_t *extraInfo) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->context, nullptr);
	ASSERT_NE(asyncCtx->outFile, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p.\n",
			TAG, getpid(), gettid(), outputBuffer->vframe_buf.vir_ptr[0],
			outputBuffer->vframe_buf.phy_ptr[0],
			outputBuffer->vframe_buf.size, asyncCtx->outFile);
	}
	if (asyncCtx->testLog) {
		printf("%s[%d:%ld] Step %d write output file\n",
			TAG, getpid(), gettid(), step++);
	}

	ASSERT_EQ(write_output_frames(asyncCtx, outputBuffer), 0);
	if (outputBuffer->vframe_buf.frame_end) {
		printf("%s[%d:%ld] There is no more output data!\n", TAG, getpid(), gettid());
		asyncCtx->lastFrame = 1;
	}
}

static void on_decoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	MediaCodecTestContext *asyncCtx = (MediaCodecTestContext *)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		printf("%s[%d:%ld] ERROR happened!\n", TAG, getpid(), gettid());
	}
}

static void do_async_decoding(void *arg) {
	hb_s32 ret = 0;
	int step = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context;
	media_codec_callback_t callback;

	ctx->workMode = THREAD_WORK_MODE_ASYNC;
	ASSERT_EQ(check_and_init_test(ctx), 0);
	context = ctx->context;

	//get current time
	ctx->startTime = osal_gettime();
	
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d initialize (outFile=%s, FileFd=%p,"
			"inputFileName=%s)\n",
			TAG, getpid(), gettid(), step++, ctx->outputFileName,
			ctx->outFile, ctx->inputFileName);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d register listener\n", TAG, getpid(), gettid(), step++);
	}
	callback.on_input_buffer_available = on_decoder_input_buffer_available;
	callback.on_output_buffer_available = on_decoder_output_buffer_available;
	callback.on_media_codec_message = on_decoder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, ctx);
	ASSERT_EQ(ret, (int32_t)0);
	
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n", TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d start\n", TAG, getpid(), gettid(), step++);
	}
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);
	while(!ctx->lastStream) {
		sleep(1);
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(check_and_release_test(ctx), 0);
}

static void do_poll_encoding_select(void *arg) {
	hb_s32 ret = 0;
	int pollFd;
	int step = 0;
	fd_set readFds;
	float t1, t2;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;
	mc_inter_status_t status;
	ASSERT_NE(ctx, nullptr);
	ASSERT_NE(ctx->context, nullptr);
	ASSERT_NE(ctx->outFile, nullptr);
	context = ctx->context;
	pollFd = ctx->pollEncFd;
	ASSERT_GT(pollFd, 0);

	do {
		FD_ZERO(&readFds);
		FD_SET(pollFd, &readFds);
		t1 = osal_gettime();
		if (ctx->testLog) {
			printf("%s[%d:%ld] start select: %5f\n", TAG, getpid(), gettid(), t1);
		}
		ret = select(pollFd+1, &readFds, NULL, NULL, NULL);
		t2 = osal_gettime();
		if (ctx->testLog) {
			printf("%s[%d:%ld] select cost: %5f\n", TAG, getpid(), gettid(), t2 -t1);
		}
		if (ret < 0) {
			printf("%s[%d:%ld] Failed to select fd = %d.(err %s)\n",
				TAG, getpid(), gettid(), pollFd, strerror(errno));
			ctx->abnormal = TRUE;
			break;
		} else if (ret == 0) {
			printf("%s[%d:%ld] Time out to select fd = %d.\n",
				TAG, getpid(), gettid(), pollFd);
			ctx->abnormal = TRUE;
			break;
		} else {
			if (FD_ISSET(pollFd, &readFds)) {
				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d dequeue output\n",
						TAG, getpid(), gettid(), step++);
				}
				// process output buffers
				ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				if (ctx->testLog) {
					printf("%s[%d:%ld] output count %d input count %d\n", TAG, getpid(), gettid(),
						status.cur_output_buf_cnt, status.cur_input_buf_cnt);
				}
				while (status.cur_output_buf_cnt--) {
					memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
					memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
					ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
					EXPECT_EQ(ret, (int32_t)0);
					if (ctx->testLog) {
						printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
							TAG, getpid(), gettid(), outputBuffer.vstream_buf.vir_ptr,
							outputBuffer.vstream_buf.phy_ptr,
							outputBuffer.vstream_buf.size, ctx->outFile);
					}
					if (!ret && ctx->outFile) {
						if (ctx->testLog) {
							printf("%s[%d:%ld] Step %d write output file\n",
								TAG, getpid(), gettid(), step++);
						}
						ASSERT_EQ(write_output_streams(ctx, &outputBuffer), 0);
						if (ctx->testLog) {
							printf("%s[%d:%ld] Step %d queue output\n",
								TAG, getpid(), gettid(), step++);
						}
						ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
						EXPECT_EQ(ret, (int32_t)0);
						if (outputBuffer.vstream_buf.stream_end) {
							printf("%s[%d:%ld] There is no more output data!\n",
								TAG, getpid(), gettid());
							ctx->lastStream = 1;
							break;
						}
						if (ret) {
							ctx->abnormal = TRUE;
							break;
						}
					} else {
						printf("%s[%d:%ld] dequeue output buffer fail.\n", TAG, getpid(), gettid());
						if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
								|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
							ctx->abnormal = TRUE;
							break;
						}
					}
					ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				}
			}
		}
	} while (!ctx->lastStream && !ctx->abnormal);
	printf("%s[%d:%ld] Quit thread %s.\n", TAG, getpid(), gettid(), __FUNCTION__);

	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);
}
static void do_poll_encoding(void *arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0;
	int step = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context;
	Uint64 queueTime = 0, intervalTime = 0;

	ctx->workMode = THREAD_WORK_MODE_POLL;
	ASSERT_EQ(check_and_init_test(ctx), 0);;
	context = ctx->context;

	//get start time
	ctx->startTime = osal_gettime();

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d initialize (outFile=%s)\n",
			TAG, getpid(), gettid(), step++, ctx->outputFileName);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	set_message(ctx);
	
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n",
			TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	printf("%s[%d:%ld] Step %d start\n",
		TAG, getpid(), gettid(), step++);
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = 0;
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(hb_mm_mc_get_fd(context, &ctx->pollEncFd), 0);
	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_encoding_select, ctx);

	do {
		if (ctx->testLog) {
			printf("%s[%d:%ld] Step %d dequeue input\n",
				TAG, getpid(), gettid(), step++);
		}
		// process input buffers
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);

		if (!ret) {
			if (ctx->testLog) {
				printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
				TAG, getpid(), gettid(), inputBuffer.vframe_buf.vir_ptr[0],
				inputBuffer.vframe_buf.phy_ptr[0],
				inputBuffer.vframe_buf.size);
			}

			ret = read_input_frames(ctx, &inputBuffer);
			if (ret == 0) {
				printf("%s[%d:%ld] There is no more input data!\n",
					TAG, getpid(), gettid());
				inputBuffer.vframe_buf.size = 0;
				inputBuffer.vframe_buf.frame_end = TRUE;
				ctx->lastFrame = 1;
			}

			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d queue input\n",
					TAG, getpid(), gettid(), step++);
			}
			if (ctx->frametime > 0) {
				if (queueTime > 0) {
					intervalTime = osal_gettimeus() - queueTime;
					printf("%s interval time %lu\n", TAG, intervalTime);
					if (intervalTime < ctx->frametime) {
						usleep(ctx->frametime - intervalTime);
					}
				}
			}
			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);
			if (ctx->frametime > 0) {
				queueTime = osal_gettimeus();
			}
		} else {
			printf("%s[%d:%ld] dequeue input buffer fail.\n",
				TAG, getpid(), gettid());
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				ctx->abnormal = TRUE;
				break;
			}
		}
	} while(!ctx->lastFrame && !ctx->abnormal);

	pthread_join(thread_id, &retVal);
	if (ctx->testLog) {
		printf("%s[%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}
	
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);
	printf("%s[%d:%ld] Quit thread %s.\n", TAG, getpid(), gettid(), __FUNCTION__);

	ASSERT_EQ(check_and_release_test(ctx), 0);
}

static void do_poll_decoding_select(void *arg) {
	hb_s32 ret = 0;
	int pollFd;
	int step = 0;
	float t1,t2;
	fd_set readFds;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	media_codec_context_t *context;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;
	mc_inter_status_t status;
	ASSERT_NE(ctx, nullptr);
	ASSERT_NE(ctx->context, nullptr);
	ASSERT_NE(ctx->outFile, nullptr);
	context = ctx->context;
	
	pollFd = ctx->pollDecFd;
	ASSERT_GT(pollFd, 0);

	do {
		FD_ZERO(&readFds);
		FD_SET(pollFd, &readFds);
		t1 = osal_gettime();
		if (ctx->testLog) {
			printf("%s[%d:%ld] start select: %5f\n", TAG, getpid(), gettid(), t1);
		}
		ret = select(pollFd+1, &readFds, NULL, NULL, NULL);
		t2 = osal_gettime();
		if (ctx->testLog) {
			printf("%s[%d:%ld] select cost: %5f\n", TAG, getpid(), gettid(), t2 -t1);
		}
		if (ret < 0) {
			printf("%s[%d:%ld] Failed to select fd = %d.(err %s)\n", TAG, getpid(), gettid(), pollFd, strerror(errno));
			ctx->abnormal = TRUE;
			break;
		} else if (ret == 0) {
			printf("%s[%d:%ld] Time out to select fd = %d.\n", TAG, getpid(), gettid(), pollFd);
			ctx->abnormal = TRUE;
			break;
		} else {
			if (FD_ISSET(pollFd, &readFds)) {
				if (ctx->testLog) {
					printf("%s[%d:%ld] Step %d dequeue output\n", TAG, getpid(), gettid(), step++);
				}
				// process output buffers
				ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				if (ctx->testLog) {
					printf("%s[%d:%ld] output count %d input count %d\n",
						TAG, getpid(), gettid(), status.cur_output_buf_cnt, status.cur_input_buf_cnt);
				}
				while (status.cur_output_buf_cnt--) {
					memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
					memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
					ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, 1000);
					if (!ret && ctx->outFile) {
						if (ctx->testLog) {
							printf("%s[%d:%ld] output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
								TAG, getpid(), gettid(), outputBuffer.vframe_buf.vir_ptr[0],
								outputBuffer.vframe_buf.phy_ptr[0],
								outputBuffer.vframe_buf.size, ctx->outFile);
						}
						if (ctx->testLog) {
							printf("%s[%d:%ld] Step %d write output file\n", TAG, getpid(), gettid(), step++);
						}
						
						ASSERT_EQ(write_output_frames(ctx, &outputBuffer), 0);
						
						if (ctx->testLog) {
							printf("%s[%d:%ld] Step %d queue output\n", TAG, getpid(), gettid(), step++);
						}
						ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
						EXPECT_EQ(ret, (int32_t)0);
						if (outputBuffer.vframe_buf.frame_end) {
							printf("%s[%d:%ld] There is no more output data!\n",
								TAG, getpid(), gettid());
							ctx->lastFrame = 1;
							break;
						}
						if (ret) {
							break;
						}
					} else {
						printf("%s[%d:%ld] dequeue output buffer fail.\n", TAG, getpid(), gettid());
						if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
							|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
							ctx->abnormal = TRUE;
							break;
						}
					}
					ASSERT_EQ(hb_mm_mc_get_status(context, &status), (int32_t)0);
				}
			}
		}
	} while (!ctx->lastFrame && !ctx->abnormal);
	if (ctx->testLog) {
		printf("%s[%d:%ld] Quit thread %s.\n", TAG, getpid(), gettid(), __FUNCTION__);
	}
	
	ASSERT_EQ(hb_mm_mc_close_fd(context, pollFd), 0);
}

static void do_poll_decoding(void *arg) {
	pthread_t thread_id;
	void* retVal;
	hb_s32 ret = 0;
	int step = 0;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context;
	media_codec_buffer_t inputBuffer;
	Uint64 queueTime = 0, intervalTime = 0;

	ctx->workMode = THREAD_WORK_MODE_POLL;
	ASSERT_EQ(check_and_init_test(ctx), 0);
	context = ctx->context;
	
	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d initialize(outFile=%s)\n",
			TAG, getpid(), gettid(), step++, ctx->outputFileName);
	}
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d configure\n", TAG, getpid(), gettid(), step++);
	}
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog) {
		printf("%s[%d:%ld] Step %d start\n", TAG, getpid(), gettid(), step++);
	}
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(hb_mm_mc_get_fd(context, &ctx->pollDecFd), 0);
	pthread_create(&thread_id, NULL, (void* (*)(void*))do_poll_decoding_select, ctx);

	//get start time
	ctx->startTime = osal_gettime();

	do {
		if (ctx->testLog) {
			printf("%s[%d:%ld] Step %d dequeue input\n", TAG, getpid(), gettid(), step++);
		}
		// process input buffers
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		if (!ret) {
			if (ctx->testLog) {
				printf("%s[%d:%ld] input buffer viraddr %p phy addr %lx, size = %d\n",
					TAG, getpid(), gettid(), inputBuffer.vstream_buf.vir_ptr,
					inputBuffer.vstream_buf.phy_ptr,
					inputBuffer.vstream_buf.size);
			}

			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d feed input\n", TAG, getpid(), gettid(), step++);
			}

			ret = read_input_streams(ctx, &inputBuffer);
			if (ret < 0) {
				printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
					TAG, getpid(), gettid(), ret);
				inputBuffer.vstream_buf.size = 0;
				inputBuffer.vstream_buf.stream_end = TRUE;
				ctx->lastStream = 1;
			}
			
			if (ctx->testLog) {
				printf("%s[%d:%ld] Step %d queue input\n", TAG, getpid(), gettid(), step++);
			}
			if (ctx->frametime > 0) {
				if (queueTime > 0) {
					intervalTime = osal_gettimeus() - queueTime;
					printf("%s interval time %lu\n", TAG, intervalTime);
					if (intervalTime < ctx->frametime) {
						usleep(ctx->frametime - intervalTime);
					}
				}
			}
			ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
			EXPECT_EQ(ret, (int32_t)0);
			if (ctx->frametime > 0) {
				queueTime = osal_gettimeus();
			}
		} else {
			printf("%s[%d:%ld] dequeue input buffer fail\n", TAG, getpid(), gettid());
			if (ret == (int32_t)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				ctx->abnormal = TRUE;
				break;
			}
		}
	}while(!ctx->lastStream && !ctx->abnormal);

	pthread_join(thread_id, &retVal);
	if (ctx->testLog) {
		printf("%s[%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}
	
	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(check_and_release_test(ctx), 0);
}

TEST_F(MediaCodecJpegTest, test_poll_decoding_case_jpeg_yuyv422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_decoding_poll";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = mTestPixFmt;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.abnormal = FALSE;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_decoding(&ctx);
	free(context);
}
TEST_F(MediaCodecJpegTest, test_poll_decoding_case_jpeg_nv12) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_decoding_poll";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = mTestPixFmt;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->external_bitstream_buf = mTestBufMode;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.abnormal = FALSE;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_decoding(&ctx);

	free(context);

}

TEST_F(MediaCodecJpegTest, test_poll_decoding_case_jpeg_yuv444p_to_nv12) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char inputdedicatedSuffix[MAX_FILE_PATH] = "_ref";
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv12_decoding_poll";
	char inputSuffix[MAX_FILE_PATH] = ".jpg";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputdedicatedSuffix, inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffixJpeg);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = MEDIA_CODEC_ID_JPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 1;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = FALSE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_poll_decoding_case_jpeg_yuv444p_to_yuv420p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char inputdedicatedSuffix[MAX_FILE_PATH] = "_ref";
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv420p_decoding_poll";
	char inputSuffix[MAX_FILE_PATH] = ".jpg";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputdedicatedSuffix, inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffixJpeg);
	mc_video_codec_dec_params_t* params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = MEDIA_CODEC_ID_JPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = 1920 * 1088;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 1;
	params->jpeg_dec_config.rot_degree = MC_CCW_0;
	params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	params->jpeg_dec_config.frame_crop_enable = FALSE;

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_decoding(&ctx);

	free(context);
}


TEST_F(MediaCodecJpegTest, test_async_decoding_case_jpeg_nv12) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_decoding_async";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = mTestPixFmt;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 1;
	params->frame_buf_count = 1;
	params->external_bitstream_buf = mTestBufMode;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_async_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_poll_encoding_case_jpeg_yuyv422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_encoding_poll";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.abnormal = FALSE;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_poll_encoding_case_jpeg_nv12) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_encoding_poll";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = mTestBufMode;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		if (ret != 0) {
			free(context);
			ASSERT_EQ(ret, (int32_t)0);
			return;
		}
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.abnormal = FALSE;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_poll_encoding(&ctx);

	free(context);
}


TEST_F(MediaCodecJpegTest, test_async_encoding_case_jpeg_yuyv422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_encoding_async";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 1;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_async_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_async_encoding_case_jpeg_nv12) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_encoding_async";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 1;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = mTestBufMode;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_async_encoding(&ctx);

	free(context);
}


TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv420p) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.quality_factor = 50;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv21) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV21;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuyv422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yvyu422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YVYU422;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_uyvy422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_UYVY422;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_vyuy422) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_VYUY422;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv422p) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv16) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV16;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv61) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV61;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv400) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV400;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv440p) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV440P;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv24) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV24;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv42) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV42;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv444) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv444p) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_rotation90) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_rotation90";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_rotation180) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_rotation180";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_180;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_rotation270) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_rotation270";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_vertical) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_vertical";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_VERTICAL;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_horizontal) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_horizontal";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_HORIZONTAL;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_hor_ver) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_hor_ver";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_HOR_VER;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_ver_90) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_ver_90";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_VERTICAL;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_ver_270) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_ver_270";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->mir_direction = MC_VERTICAL;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv422p_ver_90) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_ver_90";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_90;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv440p_ver_270) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV440P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_ver_270";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->mir_direction = MC_VERTICAL;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv24_rotation270) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV24;
	char dedicatedSuffix[MAX_FILE_PATH] = "_rotation270";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_270;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height = mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuyv_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height = mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuyv_crop_2) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop2";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height = mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv440p_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV440P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height = mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv444p_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height = mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv400_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV400;
	char dedicatedSuffix[MAX_FILE_PATH] = "_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = TRUE;
	params->crop_rect.x_pos = 8;
	params->crop_rect.y_pos = 8;
	params->crop_rect.width = mTestWidth/2;
	params->crop_rect.height =mTestHeight/2;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv21_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV21;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv420p_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv422p_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuyv422_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yvyu422_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YVYU422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_uyvy422_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_UYVY422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv16_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV16;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_yuv400_external_fb) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV400;
	char dedicatedSuffix[MAX_FILE_PATH] = "_external_fb";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_quality) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_quality";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.quality_factor = 5;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_rst) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_rst";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_nv12_huff) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_huff";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
		params->mjpeg_enc_config.huff_table_valid = TRUE;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
		params->jpeg_enc_config.huff_table_valid = TRUE;
	}

	static unsigned char lumaDcBits[16] = {
		0x00, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaDcValue[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaAcBits[16] = {
		0x00, 0x02, 0x01, 0x03, 0x03, 0x02, 0x04, 0x03,
		0x05, 0x05, 0x04, 0x04, 0x00, 0x00, 0x01, 0x7D,
	};
	static unsigned char lumaAcValue[162] = {
		0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12,
		0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
		0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xA1, 0x08,
		0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0,
		0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16,
		0x17, 0x18, 0x19, 0x1A, 0x25, 0x26, 0x27, 0x28,
		0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
		0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
		0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
		0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
		0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
		0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
		0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
		0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7,
		0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6,
		0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5,
		0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4,
		0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1, 0xE2,
		0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA,
		0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
		0xF9, 0xFA
	};
	static unsigned char chromaDcBits[16] = {
		0x00, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
		0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaDcValue[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaAcBits[16] = {
		0x00, 0x02, 0x01, 0x02, 0x04, 0x04, 0x03, 0x04,
		0x07, 0x05, 0x04, 0x04, 0x00, 0x01, 0x02, 0x77,
	};
	static unsigned char chromaAcValue[162] = {
		0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21,
		0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71,
		0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91,
		0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0,
		0x15, 0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34,
		0xE1, 0x25, 0xF1, 0x17, 0x18, 0x19, 0x1A, 0x26,
		0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37, 0x38,
		0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
		0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
		0x59, 0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
		0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
		0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
		0x88, 0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96,
		0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5,
		0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4,
		0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3,
		0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2,
		0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA,
		0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9,
		0xEA, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
		0xF9, 0xFA,
	};

	static unsigned char lumaDcBits_ES[16] = {
		0x00, 0x02, 0x03, 0x01, 0x00, 0x03, 0x01, 0x01,
		0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaDcValue_ES[16] = {
		0x08, 0x09, 0x06, 0x07, 0x0A, 0x05, 0x03, 0x04,
		0x0B, 0x02, 0x00, 0x01, 0x0C,
	};
	static unsigned char lumaAcBits_ES[16] = {
		0x00, 0x01, 0x04, 0x02, 0x02, 0x02, 0x01, 0x04,
		0x01, 0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0xEB,
	};
	static unsigned char lumaAcValue_ES[256] = {
		0x02, 0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x12, 0x09, 0x11, 0x13, 0x00, 0x14, 0x21, 0x22,
		0x15, 0x0a, 0x23, 0x31, 0x16, 0x32, 0x17, 0x24,
		0x33, 0x41, 0x18, 0x25, 0x42, 0x51, 0x0b, 0x26,
		0x19, 0x43, 0x52, 0x61, 0x35, 0x62, 0x71, 0x0c,
		0x0d, 0x0e, 0x0f, 0x10, 0x1a, 0x1b, 0x1c, 0x1d,
		0x1e, 0x1f, 0x20, 0x27, 0x28, 0x29, 0x2a, 0x2b,
		0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x34, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
		0x40, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
		0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x53, 0x54,
		0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c,
		0x5d, 0x5e, 0x5f, 0x60, 0x63, 0x64, 0x65, 0x66,
		0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e,
		0x6f, 0x70, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
		0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
		0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
		0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
		0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
		0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
		0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7,
		0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf,
		0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7,
		0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf,
		0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7,
		0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
		0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7,
		0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef,
		0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
		0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff,
	};
	static unsigned char chromaDcBits_ES[16] = {
		0x00, 0x02, 0x02, 0x02, 0x03, 0x01, 0x01, 0x01,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaDcValue_ES[16] = {
		0x06, 0x07, 0x05, 0x08, 0x04, 0x09, 0x02, 0x03,
		0x0A, 0x01, 0x0B, 0x00, 0x0C,
	};
	static unsigned char chromaAcBits_ES[16] = {
		0x00, 0x01, 0x03, 0x02, 0x05, 0x01, 0x05, 0x05,
		0x03, 0x07, 0x04, 0x04, 0x03, 0x04, 0x06, 0xCB,
	};
	static unsigned char chromaAcValue_ES[256] = {
		0x01, 0x02, 0x03, 0x11, 0x04, 0x21, 0x00, 0x05,
		0x06, 0x12, 0x31, 0x41, 0x07, 0x13, 0x22, 0x51,
		0x61, 0x08, 0x14, 0x32, 0x71, 0x81, 0x42, 0x91,
		0xa1, 0x09, 0x15, 0x23, 0x52, 0xb1, 0xc1, 0xf0,
		0x16, 0x62, 0xd1, 0xe1, 0x0a, 0x24, 0x72, 0xf1,
		0x17, 0x82, 0x92, 0x33, 0x43, 0x53, 0xb2, 0x0b,
		0x0c, 0x18, 0x35, 0xa2, 0xc2, 0x0d, 0x0e, 0x0f,
		0x10, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b,
		0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x34, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
		0x40, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
		0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x54, 0x55,
		0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d,
		0x5e, 0x5f, 0x60, 0x63, 0x64, 0x65, 0x66, 0x67,
		0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
		0x70, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
		0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x83,
		0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b,
		0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x93, 0x94, 0x95,
		0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d,
		0x9e, 0x9f, 0xa0, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
		0xb0, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9,
		0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc3,
		0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb,
		0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd2, 0xd3, 0xd4,
		0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc,
		0xdd, 0xde, 0xdf, 0xe0, 0xe2, 0xe3, 0xe4, 0xe5,
		0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed,
		0xee, 0xef, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
		0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff,
	};

	if (params->jpeg_enc_config.extended_sequential) {
		memcpy(params->jpeg_enc_config.huff_luma_dc_bits, lumaDcBits_ES, sizeof(lumaDcBits_ES));
		memcpy(params->jpeg_enc_config.huff_luma_dc_val, lumaDcValue_ES, sizeof(lumaDcValue_ES));
		memcpy(params->jpeg_enc_config.huff_luma_ac_bits, lumaAcBits_ES, sizeof(lumaAcBits_ES));
		memcpy(params->jpeg_enc_config.huff_luma_ac_val, lumaAcValue_ES, sizeof(lumaAcValue_ES));
		memcpy(params->jpeg_enc_config.huff_chroma_dc_val, chromaDcValue_ES, sizeof(chromaDcValue_ES));
		memcpy(params->jpeg_enc_config.huff_chroma_dc_bits, chromaDcBits_ES, sizeof(chromaDcBits_ES));
		memcpy(params->jpeg_enc_config.huff_chroma_ac_val, chromaAcValue_ES, sizeof(chromaAcValue_ES));
		memcpy(params->jpeg_enc_config.huff_chroma_ac_bits, chromaAcBits_ES, sizeof(chromaAcBits_ES));
	} else {
		memcpy(params->jpeg_enc_config.huff_luma_dc_bits, lumaDcBits, sizeof(lumaDcBits));
		memcpy(params->jpeg_enc_config.huff_luma_dc_val, lumaDcValue, sizeof(lumaDcValue));
		memcpy(params->jpeg_enc_config.huff_luma_ac_bits, lumaAcBits, sizeof(lumaAcBits));
		memcpy(params->jpeg_enc_config.huff_luma_ac_val, lumaAcValue, sizeof(lumaAcValue));
		memcpy(params->jpeg_enc_config.huff_chroma_dc_val, chromaDcValue, sizeof(chromaDcValue));
		memcpy(params->jpeg_enc_config.huff_chroma_dc_bits, chromaDcBits, sizeof(chromaDcBits));
		memcpy(params->jpeg_enc_config.huff_chroma_ac_val, chromaAcValue, sizeof(chromaAcValue));
		memcpy(params->jpeg_enc_config.huff_chroma_ac_bits, chromaAcBits, sizeof(chromaAcBits));
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_get_jpeg_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	mc_jpeg_enc_params_t jpeg_params;
	memset(&jpeg_params, 0x00, sizeof(jpeg_params));

	ret = hb_mm_mc_get_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	jpeg_params.quality_factor = 30;
	if (params->jpeg_enc_config.extended_sequential) {
		jpeg_params.luma_quant_es_table[63] = 70;
		jpeg_params.chroma_quant_es_table[63] = 70;
	} else {
		jpeg_params.luma_quant_table[63] = 70;
		jpeg_params.chroma_quant_table[63] = 70;
	}
	jpeg_params.restart_interval = 70;
	jpeg_params.crop_en = FALSE;
	ret = hb_mm_mc_set_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	jpeg_params.quality_factor = 30;
	jpeg_params.restart_interval = (((params->width+15)>>4) *
		((params->height+15)>>4) * 2) + 1;
	jpeg_params.crop_en = FALSE;
	ret = hb_mm_mc_set_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	jpeg_params.restart_interval = 70;
	ret = hb_mm_mc_set_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	mc_jpeg_enc_params_t tmp_jpeg_params;
	memset(&tmp_jpeg_params, 0x00, sizeof(tmp_jpeg_params));
	ret = hb_mm_mc_get_jpeg_config(context, &tmp_jpeg_params);
	ASSERT_EQ(tmp_jpeg_params.quality_factor, jpeg_params.quality_factor);
	ASSERT_EQ(tmp_jpeg_params.restart_interval, jpeg_params.restart_interval);
	ASSERT_EQ(tmp_jpeg_params.crop_en, jpeg_params.crop_en);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	jpeg_params.quality_factor = 40;
	jpeg_params.restart_interval = 80;
	jpeg_params.crop_en = TRUE;
	jpeg_params.crop_rect.x_pos = 0;
	jpeg_params.crop_rect.y_pos = 0;
	jpeg_params.crop_rect.width = 50;
	jpeg_params.crop_rect.height = 50;
	ret = hb_mm_mc_set_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_jpeg_params, 0x00, sizeof(tmp_jpeg_params));
	ret = hb_mm_mc_get_jpeg_config(context, &tmp_jpeg_params);
	ASSERT_EQ(tmp_jpeg_params.quality_factor, jpeg_params.quality_factor);
	ASSERT_EQ(tmp_jpeg_params.restart_interval, jpeg_params.restart_interval);
	ASSERT_EQ(tmp_jpeg_params.crop_en, jpeg_params.crop_en);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	jpeg_params.quality_factor = 50;
	jpeg_params.restart_interval = 90;
	jpeg_params.crop_en = FALSE;
	ret = hb_mm_mc_set_jpeg_config(context, &jpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_jpeg_params, 0x00, sizeof(tmp_jpeg_params));
	ret = hb_mm_mc_get_jpeg_config(context, &tmp_jpeg_params);
	ASSERT_EQ(tmp_jpeg_params.quality_factor, jpeg_params.quality_factor);
	ASSERT_EQ(tmp_jpeg_params.restart_interval, jpeg_params.restart_interval);
	ASSERT_EQ(tmp_jpeg_params.crop_en, jpeg_params.crop_en);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_jpeg_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_jpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_JPEG;
	mc_jpeg_enc_params_t *jpeg_params = &ctx.jpeg_params;
	memset(jpeg_params, 0x00, sizeof(*jpeg_params));
	ret = hb_mm_mc_get_jpeg_config(context, jpeg_params);
	ASSERT_EQ(ret, (int32_t)0);
	jpeg_params->restart_interval = 50;
	jpeg_params->quality_factor = 60;
	static unsigned char lumaSample[64] = {
		0x06, 0x04, 0x04, 0x04, 0x05, 0x04, 0x06, 0x06,
		0x06, 0x06, 0x09, 0x06, 0x05, 0x06, 0x09, 0x0B,
		0x08, 0x06, 0x06, 0x08, 0x0B, 0x0C, 0x0A, 0x0A,
		0x0B, 0x0A, 0x0A, 0x0C, 0x10, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x10, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
	};
	static unsigned char chromaSample[64] = {
		0x07, 0x07, 0x07, 0x0D, 0x0C, 0x0D, 0x18, 0x11,
		0x10, 0x18, 0x14, 0x0E, 0x0E, 0x0E, 0x14, 0x14,
		0x0E, 0x0E, 0x0E, 0x0E, 0x14, 0x11, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x11, 0x11, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x11, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
	};

	static unsigned short lumaESSample[64] = {
		16, 11, 10, 16, 24, 40, 51, 61,
		12, 12, 14, 19, 26, 58, 60, 55,
		14, 13, 16, 24, 40, 57, 69, 56,
		14, 17, 22, 29, 51, 87, 80, 62,
		18, 22, 37, 56, 68, 109, 103, 77,
		24, 35, 55, 64, 81, 104, 113, 92,
		49, 64, 78, 87, 103, 121, 120, 101,
		72, 92, 95, 98, 112, 100, 103, 99
	};

	static unsigned short chromaESSample[64] = {
		17, 18, 24, 47, 99, 99, 99, 99,
		18, 21, 26, 66, 99, 99, 99, 99,
		24, 26, 56, 99, 99, 99, 99, 99,
		47, 66, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99
	};

	if (params->jpeg_enc_config.extended_sequential) {
		for (int i = 0; i < 64; i ++) {
			jpeg_params->luma_quant_es_table[i] = lumaESSample[i];
			jpeg_params->chroma_quant_es_table[i] = chromaESSample[i];
		}
	} else {
		for (int i = 0; i < 64; i ++) {
			jpeg_params->luma_quant_table[i] = lumaSample[i];
			jpeg_params->chroma_quant_table[i] = chromaSample[i];
		}
	}
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_jpeg_config_crop) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_jpeg_crop";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	//set_jpeg_enc_params
	mc_jpeg_enc_params_t *set_jp_params = &ctx.jpeg_params;
	EXPECT_EQ(hb_mm_mc_get_jpeg_config(context, set_jp_params), (int32_t)0);
	set_jp_params->quality_factor = 50;
	uint8_t quant_table[64] = {7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3,
		7, 8, 10, 6, 5, 7, 11, 3
	};
	static unsigned short quant_es_table[64] = {
		17, 18, 24, 47, 99, 99, 99, 99,
		18, 21, 26, 66, 99, 99, 99, 99,
		24, 26, 56, 99, 99, 99, 99, 99,
		47, 66, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 65500,
		99, 99, 99, 99, 99, 99, 99, 65500
	};
	if (params->jpeg_enc_config.extended_sequential) {
		for (int i = 0; i < 64; i ++) {
			set_jp_params->luma_quant_es_table[i] = quant_es_table[i];
			set_jp_params->chroma_quant_es_table[i] = quant_es_table[i];
		}
	} else {
		for(int i = 0; i<64;i++){
			set_jp_params->luma_quant_table[i] = quant_table[i];
			set_jp_params->chroma_quant_table[i] = quant_table[i];
		}
	}
	set_jp_params->restart_interval = 1;
	set_jp_params->crop_en = 1;
	set_jp_params->crop_rect.x_pos = 8;
	set_jp_params->crop_rect.y_pos = 8;
	set_jp_params->crop_rect.width = mTestWidth/2;
	set_jp_params->crop_rect.height = mTestHeight/2;
	ctx.message = ENC_CONFIG_JPEG;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_jpeg_dynamic_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_jpeg_dynamic";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.testLog = mTestLog;
	ctx.dynamic_test = TRUE;
	ctx.dynamic_crop = TRUE;
	ctx.dynamic_quality = TRUE;
	ctx.dynamic_restart_interval = TRUE;
	ctx.dynamic_quant_table = TRUE;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_mjpeg_dynamic_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_mjpeg_dynamic";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.rst_num = 3;
	ctx.quant_num = 3;
	ctx.dynamic_test = TRUE;
	ctx.dynamic_quant_table = TRUE;
	ctx.dynamic_restart_interval = TRUE;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_get_slice_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	mc_video_slice_params_t slice_params;
	memset(&slice_params, 0x00, sizeof(slice_params));

	ret = hb_mm_mc_get_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)0);

	slice_params.mjpeg_slice.mjpeg_slice_height = params->height/2;
	ret = hb_mm_mc_set_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	slice_params.mjpeg_slice.mjpeg_slice_height = params->height + 1;
	ret = hb_mm_mc_set_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_INVALID_PARAMS);

	slice_params.mjpeg_slice.mjpeg_slice_height = 16;
	ret = hb_mm_mc_set_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)0);

	mc_video_slice_params_t tmp_slice_params;
	memset(&tmp_slice_params, 0x00, sizeof(tmp_slice_params));
	ret = hb_mm_mc_get_slice_config(context, &tmp_slice_params);
	ASSERT_EQ(tmp_slice_params.mjpeg_slice.mjpeg_slice_height,
		slice_params.mjpeg_slice.mjpeg_slice_height);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	slice_params.mjpeg_slice.mjpeg_slice_height = 32;
	ret = hb_mm_mc_set_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_slice_params, 0x00, sizeof(tmp_slice_params));
	ret = hb_mm_mc_get_slice_config(context, &tmp_slice_params);
	ASSERT_EQ(tmp_slice_params.mjpeg_slice.mjpeg_slice_height,
		slice_params.mjpeg_slice.mjpeg_slice_height);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	slice_params.mjpeg_slice.mjpeg_slice_height = 64;
	ret = hb_mm_mc_set_slice_config(context, &slice_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_slice_params, 0x00, sizeof(tmp_slice_params));
	ret = hb_mm_mc_get_slice_config(context, &tmp_slice_params);
	ASSERT_EQ(tmp_slice_params.mjpeg_slice.mjpeg_slice_height,
		slice_params.mjpeg_slice.mjpeg_slice_height);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_slice_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_JPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_slice";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_SLICE;
	mc_video_slice_params_t *slice_params = &ctx.slice_params;
	memset(slice_params, 0x00, sizeof(*slice_params));
	ret = hb_mm_mc_get_slice_config(context, slice_params);
	ASSERT_EQ(ret, (int32_t)0);
	slice_params->mjpeg_slice.mjpeg_slice_height = 16;

	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_slice_enc_dec_case) {
	int ret = 0;
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
    for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
        context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
        ASSERT_NE(context[i], nullptr);
    }
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";

	for (i = 0; i < mTestThreadNum; i++) {
		// encoder case
		if (i % 2) {
			mc_video_codec_enc_params_t *params;
			mTestPixFmt = MC_PIXEL_FORMAT_NV12;
			char inputSuffix[MAX_FILE_PATH] = ".yuv";
			char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
			char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
			snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
				"_slice_encoding_mulitThread", i);
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
				mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);

			memset(context[i], 0x00, sizeof(media_codec_context_t));
			context[i]->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
				MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;;
			context[i]->encoder = TRUE;
			params = &context[i]->video_enc_params;
			params->width = mTestWidth;
			params->height = mTestHeight;
			params->pix_fmt = mTestPixFmt;
			params->frame_buf_count = 5;
			params->bitstream_buf_count = 5;
			params->rot_degree = MC_CCW_0;
			params->mir_direction = MC_DIRECTION_NONE;
			params->frame_cropping_flag = FALSE;
			params->external_frame_buf = FALSE;
			if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
				params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
				ret = hb_mm_mc_get_rate_control_config(context[i], &params->rc_params);
				ASSERT_EQ(ret, (int32_t)0);
				params->mjpeg_enc_config.extended_sequential = mTest12Bit;
			} else {
				params->jpeg_enc_config.extended_sequential = mTest12Bit;
			}

			ctx[i].context = context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].testLog = mTestLog;
			ctx[i].bit12Test = mTest12Bit;
			ctx[i].md5Test = mTestMd5;
			ctx[i].message = ENC_CONFIG_SLICE;
			if (ctx[i].md5Test) {
				char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
				snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
				ctx[i].inputMd5FileName = inputMd5FileName[i];
			}
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
			printf("%s[%d:%ld] Start %s multi encoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
		} else { //decoder case
			mc_video_codec_dec_params_t *params;
			mTestPixFmt = MC_PIXEL_FORMAT_NV12;
			char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
			char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
			char outputSuffix[MAX_FILE_PATH] = ".yuv";
			snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
				"_decoding_mulitThread", i);
			snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
					mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt],
					mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
			snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);

			memset(context[i], 0x00, sizeof(media_codec_context_t));
			context[i]->codec_id = (mTestCodec == TEST_CODEC_ID_JPEG) ?
				MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
			context[i]->encoder = FALSE;
			params = &context[i]->video_dec_params;
			params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
			params->pix_fmt = mTestPixFmt;
			params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
			params->bitstream_buf_count = 5;
			params->frame_buf_count = 5;
			if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
				params->mjpeg_dec_config.rot_degree = MC_CCW_0;
				params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params->mjpeg_dec_config.frame_crop_enable = FALSE;
			} else {
				params->jpeg_dec_config.rot_degree = MC_CCW_0;
				params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params->jpeg_dec_config.frame_crop_enable = FALSE;
			}

			ctx[i].context = context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].testLog = mTestLog;
			ctx[i].bit12Test = mTest12Bit;
			ctx[i].md5Test = mTestMd5;
			if (ctx[i].md5Test) {
				char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
				snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
				ctx[i].inputMd5FileName = inputMd5FileName[i];
			}
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
			printf("%s[%d:%ld] Start %s multi decoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
		}
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
        if (context[i] != NULL) {
            free(context[i]);
        }
    }
}

TEST_F(MediaCodecJpegTest, test_hb_mm_mc_get_mjpeg_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	mc_mjpeg_enc_params_t mjpeg_params;
	memset(&mjpeg_params, 0x00, sizeof(mjpeg_params));

	ret = hb_mm_mc_get_mjpeg_config(context, &mjpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	mjpeg_params.restart_interval = 70;
	ret = hb_mm_mc_set_mjpeg_config(context, &mjpeg_params);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_set_mjpeg_config(context, &mjpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	mc_mjpeg_enc_params_t tmp_mjpeg_params;
	memset(&tmp_mjpeg_params, 0x00, sizeof(tmp_mjpeg_params));
	ret = hb_mm_mc_get_mjpeg_config(context, &tmp_mjpeg_params);
	ASSERT_EQ(tmp_mjpeg_params.restart_interval, mjpeg_params.restart_interval);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	mjpeg_params.restart_interval = 80;
	ret = hb_mm_mc_set_mjpeg_config(context, &mjpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_mjpeg_params, 0x00, sizeof(tmp_mjpeg_params));
	ret = hb_mm_mc_get_mjpeg_config(context, &tmp_mjpeg_params);
	ASSERT_EQ(tmp_mjpeg_params.restart_interval, mjpeg_params.restart_interval);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	mjpeg_params.restart_interval = 90;
	ret = hb_mm_mc_set_mjpeg_config(context, &mjpeg_params);
	ASSERT_EQ(ret, (int32_t)0);

	memset(&tmp_mjpeg_params, 0x00, sizeof(tmp_mjpeg_params));
	ret = hb_mm_mc_get_mjpeg_config(context, &tmp_mjpeg_params);
	ASSERT_EQ(tmp_mjpeg_params.restart_interval, mjpeg_params.restart_interval);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_mjpeg_nv24) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV24;
	char dedicatedSuffix[MAX_FILE_PATH] = "_for_mjpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}


TEST_F(MediaCodecJpegTest, test_hb_mm_mc_set_mjpeg_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_mjpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_MJPEG;
	mc_mjpeg_enc_params_t *mjpeg_params = &ctx.mjpeg_params;
	memset(mjpeg_params, 0x00, sizeof(*mjpeg_params));
	ret = hb_mm_mc_get_mjpeg_config(context, mjpeg_params);
	ASSERT_EQ(ret, (int32_t)0);
	mjpeg_params->restart_interval = 50;
	static unsigned char lumaSample[64] = {
		0x06, 0x04, 0x04, 0x04, 0x05, 0x04, 0x06, 0x06,
		0x06, 0x06, 0x09, 0x06, 0x05, 0x06, 0x09, 0x0B,
		0x08, 0x06, 0x06, 0x08, 0x0B, 0x0C, 0x0A, 0x0A,
		0x0B, 0x0A, 0x0A, 0x0C, 0x10, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x10, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
	};
	static unsigned char chromaSample[64] = {
		0x07, 0x07, 0x07, 0x0D, 0x0C, 0x0D, 0x18, 0x11,
		0x10, 0x18, 0x14, 0x0E, 0x0E, 0x0E, 0x14, 0x14,
		0x0E, 0x0E, 0x0E, 0x0E, 0x14, 0x11, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x11, 0x11, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x11, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
		0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C,
	};
	static unsigned short lumaESSample[64] = {
		16, 11, 10, 16, 24, 40, 51, 61,
		12, 12, 14, 19, 26, 58, 60, 55,
		14, 13, 16, 24, 40, 57, 69, 56,
		14, 17, 22, 29, 51, 87, 80, 62,
		18, 22, 37, 56, 68, 109, 103, 77,
		24, 35, 55, 64, 81, 104, 113, 92,
		49, 64, 78, 87, 103, 121, 120, 101,
		72, 92, 95, 98, 112, 100, 103, 99
	};

	static unsigned short chromaESSample[64] = {
		17, 18, 24, 47, 99, 99, 99, 99,
		18, 21, 26, 66, 99, 99, 99, 99,
		24, 26, 56, 99, 99, 99, 99, 99,
		47, 66, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99,
		99, 99, 99, 99, 99, 99, 99, 99
	};

	if (params->mjpeg_enc_config.extended_sequential) {
		for (int i = 0; i < 64; i ++) {
			mjpeg_params->luma_quant_es_table[i] = lumaESSample[i];
			mjpeg_params->chroma_quant_es_table[i] = chromaESSample[i];
		}
	} else {
		for (int i = 0; i < 64; i ++) {
			mjpeg_params->luma_quant_table[i] = lumaSample[i];
			mjpeg_params->chroma_quant_table[i] = chromaSample[i];
		}
	}

	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_mjpeg_nv12_huff) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_huff_mjpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
		params->mjpeg_enc_config.huff_table_valid = TRUE;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
		params->jpeg_enc_config.huff_table_valid = TRUE;
	}

	static unsigned char lumaDcBits[16] = {
		0x00, 0x01, 0x05, 0x01, 0x01, 0x01, 0x01, 0x01,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaDcValue[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaAcBits[16] = {
		0x00, 0x02, 0x01, 0x03, 0x03, 0x02, 0x04, 0x03,
		0x05, 0x05, 0x04, 0x04, 0x00, 0x00, 0x01, 0x7D,
	};
	static unsigned char lumaAcValue[162] = {
		0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12,
		0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
		0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xA1, 0x08,
		0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0,
		0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16,
		0x17, 0x18, 0x19, 0x1A, 0x25, 0x26, 0x27, 0x28,
		0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
		0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
		0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
		0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
		0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
		0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
		0x8A, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
		0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7,
		0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6,
		0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5,
		0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4,
		0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1, 0xE2,
		0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA,
		0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
		0xF9, 0xFA};
	static unsigned char chromaDcBits[16] = {
		0x00, 0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
		0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaDcValue[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaAcBits[16] = {
		0x00, 0x02, 0x01, 0x02, 0x04, 0x04, 0x03, 0x04,
		0x07, 0x05, 0x04, 0x04, 0x00, 0x01, 0x02, 0x77,
	};
	static unsigned char chromaAcValue[162] = {
		0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21,
		0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71,
		0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91,
		0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0,
		0x15, 0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34,
		0xE1, 0x25, 0xF1, 0x17, 0x18, 0x19, 0x1A, 0x26,
		0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37, 0x38,
		0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
		0x49, 0x4A, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
		0x59, 0x5A, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
		0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
		0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
		0x88, 0x89, 0x8A, 0x92, 0x93, 0x94, 0x95, 0x96,
		0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5,
		0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4,
		0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3,
		0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xD2,
		0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA,
		0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9,
		0xEA, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8,
		0xF9, 0xFA,};

	static unsigned char lumaDcBits_ES[16] = {
		0x00, 0x02, 0x03, 0x01, 0x00, 0x03, 0x01, 0x01,
		0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char lumaDcValue_ES[16] = {
		0x08, 0x09, 0x06, 0x07, 0x0A, 0x05, 0x03, 0x04,
		0x0B, 0x02, 0x00, 0x01, 0x0C,
	};
	static unsigned char lumaAcBits_ES[16] = {
		0x00, 0x01, 0x04, 0x02, 0x02, 0x02, 0x01, 0x04,
		0x01, 0x02, 0x00, 0x01, 0x00, 0x01, 0x00, 0xEB,
	};
	static unsigned char lumaAcValue_ES[256] = {
		0x02, 0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x12, 0x09, 0x11, 0x13, 0x00, 0x14, 0x21, 0x22,
		0x15, 0x0a, 0x23, 0x31, 0x16, 0x32, 0x17, 0x24,
		0x33, 0x41, 0x18, 0x25, 0x42, 0x51, 0x0b, 0x26,
		0x19, 0x43, 0x52, 0x61, 0x35, 0x62, 0x71, 0x0c,
		0x0d, 0x0e, 0x0f, 0x10, 0x1a, 0x1b, 0x1c, 0x1d,
		0x1e, 0x1f, 0x20, 0x27, 0x28, 0x29, 0x2a, 0x2b,
		0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x34, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
		0x40, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
		0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x53, 0x54,
		0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c,
		0x5d, 0x5e, 0x5f, 0x60, 0x63, 0x64, 0x65, 0x66,
		0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e,
		0x6f, 0x70, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
		0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
		0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
		0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f,
		0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
		0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
		0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
		0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7,
		0xb8, 0xb9, 0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf,
		0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7,
		0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf,
		0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7,
		0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
		0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7,
		0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef,
		0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
		0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff,
	};
	static unsigned char chromaDcBits_ES[16] = {
		0x00, 0x02, 0x02, 0x02, 0x03, 0x01, 0x01, 0x01,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	};
	static unsigned char chromaDcValue_ES[16] = {
		0x06, 0x07, 0x05, 0x08, 0x04, 0x09, 0x02, 0x03,
		0x0A, 0x01, 0x0B, 0x00, 0x0C,
	};
	static unsigned char chromaAcBits_ES[16] = {
		0x00, 0x01, 0x03, 0x02, 0x05, 0x01, 0x05, 0x05,
		0x03, 0x07, 0x04, 0x04, 0x03, 0x04, 0x06, 0xCB,
	};
	static unsigned char chromaAcValue_ES[256] = {
		0x01, 0x02, 0x03, 0x11, 0x04, 0x21, 0x00, 0x05,
		0x06, 0x12, 0x31, 0x41, 0x07, 0x13, 0x22, 0x51,
		0x61, 0x08, 0x14, 0x32, 0x71, 0x81, 0x42, 0x91,
		0xa1, 0x09, 0x15, 0x23, 0x52, 0xb1, 0xc1, 0xf0,
		0x16, 0x62, 0xd1, 0xe1, 0x0a, 0x24, 0x72, 0xf1,
		0x17, 0x82, 0x92, 0x33, 0x43, 0x53, 0xb2, 0x0b,
		0x0c, 0x18, 0x35, 0xa2, 0xc2, 0x0d, 0x0e, 0x0f,
		0x10, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
		0x20, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b,
		0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x34, 0x36, 0x37,
		0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
		0x40, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
		0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x54, 0x55,
		0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d,
		0x5e, 0x5f, 0x60, 0x63, 0x64, 0x65, 0x66, 0x67,
		0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
		0x70, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
		0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f, 0x80, 0x83,
		0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b,
		0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x93, 0x94, 0x95,
		0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d,
		0x9e, 0x9f, 0xa0, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
		0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
		0xb0, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9,
		0xba, 0xbb, 0xbc, 0xbd, 0xbe, 0xbf, 0xc0, 0xc3,
		0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb,
		0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd2, 0xd3, 0xd4,
		0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb, 0xdc,
		0xdd, 0xde, 0xdf, 0xe0, 0xe2, 0xe3, 0xe4, 0xe5,
		0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed,
		0xee, 0xef, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
		0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff,
	};

	if (params->mjpeg_enc_config.extended_sequential) {
		memcpy(params->mjpeg_enc_config.huff_luma_dc_bits, lumaDcBits_ES, sizeof(lumaDcBits_ES));
		memcpy(params->mjpeg_enc_config.huff_luma_dc_val, lumaDcValue_ES, sizeof(lumaDcValue_ES));
		memcpy(params->mjpeg_enc_config.huff_luma_ac_bits, lumaAcBits_ES, sizeof(lumaAcBits_ES));
		memcpy(params->mjpeg_enc_config.huff_luma_ac_val, lumaAcValue_ES, sizeof(lumaAcValue_ES));
		memcpy(params->mjpeg_enc_config.huff_chroma_dc_val, chromaDcValue_ES, sizeof(chromaDcValue_ES));
		memcpy(params->mjpeg_enc_config.huff_chroma_dc_bits, chromaDcBits_ES, sizeof(chromaDcBits_ES));
		memcpy(params->mjpeg_enc_config.huff_chroma_ac_val, chromaAcValue_ES, sizeof(chromaAcValue_ES));
		memcpy(params->mjpeg_enc_config.huff_chroma_ac_bits, chromaAcBits_ES, sizeof(chromaAcBits_ES));
	} else {
		memcpy(params->mjpeg_enc_config.huff_luma_dc_bits, lumaDcBits, sizeof(lumaDcBits));
		memcpy(params->mjpeg_enc_config.huff_luma_dc_val, lumaDcValue, sizeof(lumaDcValue));
		memcpy(params->mjpeg_enc_config.huff_luma_ac_bits, lumaAcBits, sizeof(lumaAcBits));
		memcpy(params->mjpeg_enc_config.huff_luma_ac_val, lumaAcValue, sizeof(lumaAcValue));
		memcpy(params->mjpeg_enc_config.huff_chroma_dc_val, chromaDcValue, sizeof(chromaDcValue));
		memcpy(params->mjpeg_enc_config.huff_chroma_dc_bits, chromaDcBits, sizeof(chromaDcBits));
		memcpy(params->mjpeg_enc_config.huff_chroma_ac_val, chromaAcValue, sizeof(chromaAcValue));
		memcpy(params->mjpeg_enc_config.huff_chroma_ac_bits, chromaAcBits, sizeof(chromaAcBits));
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_jpeg_hb_mm_mc_insert_user_data) {
	int ret = 0;
	hb_u32 length = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	ASSERT_EQ(ret, (int32_t)0);
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	hb_u8 data[] = {'H', 'o', 'b', 'o', 't'};
	length = sizeof(data);
	ret = hb_mm_mc_insert_user_data(context, data, length);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_insert_user_data(context, data, length);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data2[] = {'H', 'o', 'b', 'o', 't', '1'};
	length = sizeof(data2);
	ret = hb_mm_mc_insert_user_data(context, data2, length);
	ASSERT_EQ(ret, (int32_t)0);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data3[] = {'H', 'o', 'b', 'o', 't', '2'};
	length = sizeof(data3);
	ret = hb_mm_mc_insert_user_data(context, data3, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data4[] = {'H', 'o', 'b', 'o', 't', '3'};
	length = sizeof(data4);
	ret = hb_mm_mc_insert_user_data(context, data4, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data5[] = {'H', 'o', 'b', 'o', 't', '4'};
	length = sizeof(data5);
	ret = hb_mm_mc_insert_user_data(context, data5, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data6[] = {'H', 'o', 'b', 'o', 't', '5'};
	length = sizeof(data6);
	ret = hb_mm_mc_insert_user_data(context, data6, length);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_PARAMS_SET_FAILURE);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_jpeg_hb_mm_mc_insert_user_data_2) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_userdata_jpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_INSERT_USERDATA;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_mjpeg_hb_mm_mc_insert_user_data) {
	int ret = 0;
	hb_u32 length = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.restart_interval = mTestWidth/16;
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.restart_interval = mTestWidth/16;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	hb_u8 data[] = {'H', 'o', 'b', 'o', 't'};
	length = sizeof(data);
	ret = hb_mm_mc_insert_user_data(context, data, length);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_insert_user_data(context, data, length);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data2[] = {'H', 'o', 'b', 'o', 't', '1'};
	length = sizeof(data2);
	ret = hb_mm_mc_insert_user_data(context, data2, length);
	ASSERT_EQ(ret, (int32_t)0);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data3[] = {'H', 'o', 'b', 'o', 't', '2'};
	length = sizeof(data3);
	ret = hb_mm_mc_insert_user_data(context, data3, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data4[] = {'H', 'o', 'b', 'o', 't', '3'};
	length = sizeof(data4);
	ret = hb_mm_mc_insert_user_data(context, data4, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data5[] = {'H', 'o', 'b', 'o', 't', '4'};
	length = sizeof(data5);
	ret = hb_mm_mc_insert_user_data(context, data5, length);
	ASSERT_EQ(ret, (int32_t)0);

	hb_u8 data6[] = {'H', 'o', 'b', 'o', 't', '5'};
	length = sizeof(data6);
	ret = hb_mm_mc_insert_user_data(context, data6, length);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_PARAMS_SET_FAILURE);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_mjpeg_hb_mm_mc_insert_user_data_2) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_userdata_mjpeg";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_INSERT_USERDATA;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_mjpeg_hb_mm_mc_get_rate_control_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_test";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
	ASSERT_EQ(ret, (int32_t)0);
	params->mjpeg_enc_config.restart_interval = mTestWidth/16;

	// 2. Set the values before initialize
	mc_rate_control_params_t rc_params;
	mc_rate_control_params_t tmp_params;
	rc_params = params->rc_params;
	rc_params.mjpeg_fixqp_params.frame_rate = 20;
	rc_params.mjpeg_fixqp_params.quality_factor = 40;
	ret = hb_mm_mc_set_rate_control_config(context, &rc_params);
	ASSERT_NE(ret, (int32_t)0);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_set_rate_control_config(context, &rc_params);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_get_rate_control_config(context, &tmp_params);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_EQ(tmp_params.mjpeg_fixqp_params.frame_rate,
	rc_params.mjpeg_fixqp_params.frame_rate);
		ASSERT_EQ(tmp_params.mjpeg_fixqp_params.quality_factor,
		rc_params.mjpeg_fixqp_params.quality_factor);

	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	rc_params.mjpeg_fixqp_params.frame_rate = 40;
	rc_params.mjpeg_fixqp_params.quality_factor = 70;
	ret = hb_mm_mc_set_rate_control_config(context, &rc_params);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_get_rate_control_config(context, &tmp_params);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_EQ(tmp_params.mjpeg_fixqp_params.frame_rate,
		rc_params.mjpeg_fixqp_params.frame_rate);
	ASSERT_EQ(tmp_params.mjpeg_fixqp_params.quality_factor,
		rc_params.mjpeg_fixqp_params.quality_factor);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	ASSERT_EQ(ret, (int32_t)0);

	rc_params.mjpeg_fixqp_params.frame_rate = 25;
	rc_params.mjpeg_fixqp_params.quality_factor = 60;
	ret = hb_mm_mc_set_rate_control_config(context, &rc_params);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_get_rate_control_config(context, &tmp_params);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_EQ(tmp_params.mjpeg_fixqp_params.frame_rate,
		rc_params.mjpeg_fixqp_params.frame_rate);
	ASSERT_EQ(tmp_params.mjpeg_fixqp_params.quality_factor,
		rc_params.mjpeg_fixqp_params.quality_factor);

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);
	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_mjpeg_hb_mm_mc_set_rate_control_config) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_set_rc";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 5;
	params->bitstream_buf_count = 5;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.message = ENC_CONFIG_RATE_CONTROL;
	ctx.rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
	ctx.rc_params.mjpeg_fixqp_params.quality_factor = 30;
	ctx.rc_params.mjpeg_fixqp_params.frame_rate =30;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_mjpeg_sequence_change) {
	char outputFileName[NUM_OF_CHANGE_SEQUENCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[NUM_OF_CHANGE_SEQUENCE][MAX_FILE_PATH] = {"_for_first", "_for_second", "_for_third"};
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	int i;

	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix[i], outputSuffix);
	}
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
		ctx.outputChgSeqFile[i] = outputFileName[i];
	}
	ctx.changeSeq = true;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[NUM_OF_CHANGE_SEQUENCE][MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		for (i=0; i<NUM_OF_CHANGE_SEQUENCE; i++) {
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix[i], inputMd5Suffix);
			ctx.inputMd5SeqFileName[i] = inputMd5FileName[i];
		}
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_mjpeg_rstint_normal) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "_rstint_normal";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";

	mTestCodec = TEST_CODEC_ID_MJPEG;
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;

	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv12) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv12";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_yuv420p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv420p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv21) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv21";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV21;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_yuv422p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv422p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv16) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv16";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV16;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv61) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv61";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV61;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_yuyv422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv422";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_yvyu422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yvyu422";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_uyvy422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_uyvy422";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_UYVY422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_vyuy422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_vyuy422";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_VYUY422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_yuv444p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv444p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv24) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv24";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV24;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_nv42) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv42";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV42;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_none) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_none";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv444p_to_yuv444) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv444";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV444;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv444p_to_yuyv422) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV444P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv422";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv422p_to_nv12) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv12";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv422p_to_yuv420p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv420p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv422p_to_yuv422p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV422P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv422p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV422P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuv440p_rot90) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv440p_rot90";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_90;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_90;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuyv_rot180) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_rot180";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_180;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_180;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuv440p_rot270) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv440p_rot270";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_270;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_270;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuyv_rot270) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_rot270";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_270;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_270;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuyv_horizontal) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_horizontal";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_HORIZONTAL;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_HORIZONTAL;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuyv_vertical) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_vertical";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_VERTICAL;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_VERTICAL;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuyv_hor_ver) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_hor_ver";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_HOR_VER;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_HOR_VER;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}


TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuv440p_ver_rot90) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv440p_ver_rot90";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_90;
		params->mjpeg_dec_config.mir_direction = MC_VERTICAL;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_90;
		params->jpeg_dec_config.mir_direction = MC_VERTICAL;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuv440p_ver_rot270) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv440p_ver_rot270";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_270;
		params->mjpeg_dec_config.mir_direction = MC_VERTICAL;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_270;
		params->jpeg_dec_config.mir_direction = MC_VERTICAL;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_nv12_to_none_rot90) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_none_rot90";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_90;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_90;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_none_external_fb) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_none_external_fb";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NONE;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->external_bitstream_buf = TRUE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	ctx.pfTest = mTestPF;
	ctx.duration = mTestTime;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuyv_to_yuv420p) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUYV422;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv420p";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	params->external_bitstream_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv420p_to_yuv420p_rot90) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuv420p_rot90";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->external_bitstream_buf = 0;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_90;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_90;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv420p_to_nv12_rot90) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_nv12_rot90";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->external_bitstream_buf = 0;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_90;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_90;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_yuv420p_to_yuyv_crop) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_to_yuyv_crop";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = TRUE;
		params->mjpeg_dec_config.crop_rect.x_pos = 0;
		params->mjpeg_dec_config.crop_rect.y_pos = 0;
		params->mjpeg_dec_config.crop_rect.height = 480;
		params->mjpeg_dec_config.crop_rect.width = 640;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = TRUE;
		params->jpeg_dec_config.crop_rect.x_pos = 0;
		params->jpeg_dec_config.crop_rect.y_pos = 0;
		params->jpeg_dec_config.crop_rect.height = 480;
		params->jpeg_dec_config.crop_rect.width = 640;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);
	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_multi_thread) {
	int ret = 0;
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_enc_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_sync_encoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
			mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;;
		context[i]->encoder = TRUE;
		params = &context[i]->video_enc_params;
		params->width = mTestWidth;
		params->height = mTestHeight;
		params->pix_fmt = mTestPixFmt;
		params->frame_buf_count = 5;
		params->bitstream_buf_count = 5;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = FALSE;
		params->external_frame_buf = FALSE;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
			ret = hb_mm_mc_get_rate_control_config(context[i], &params->rc_params);
			ASSERT_EQ(ret, (int32_t)0);
			params->mjpeg_enc_config.extended_sequential = mTest12Bit;
		} else {
			params->jpeg_enc_config.extended_sequential = mTest12Bit;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
		printf("%s[%d:%ld] Start %s multi encoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i], (intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
		free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_async_encoding_case_multi_thread) {
	int ret = 0;
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_enc_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_async_encoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
			mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;;
		context[i]->encoder = TRUE;
		params = &context[i]->video_enc_params;
		params->width = mTestWidth;
		params->height = mTestHeight;
		params->pix_fmt = mTestPixFmt;
		params->frame_buf_count = 5;
		params->bitstream_buf_count = 5;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = FALSE;
		params->external_frame_buf = FALSE;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
			ret = hb_mm_mc_get_rate_control_config(context[i], &params->rc_params);
			ASSERT_EQ(ret, (int32_t)0);
			params->mjpeg_enc_config.extended_sequential = mTest12Bit;
		} else {
			params->jpeg_enc_config.extended_sequential = mTest12Bit;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_encoding, &ctx[i]);		
		printf("%s[%d:%ld] Start %s multi async encoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_poll_encoding_case_multi_thread) {
	int ret = 0;
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_enc_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_poll_encoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
			mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;;
		context[i]->encoder = TRUE;
		params = &context[i]->video_enc_params;
		params->width = mTestWidth;
		params->height = mTestHeight;
		params->pix_fmt = mTestPixFmt;
		params->frame_buf_count = 5;
		params->bitstream_buf_count = 5;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = FALSE;
		params->external_frame_buf = mTestBufMode;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
			ret = hb_mm_mc_get_rate_control_config(context[i], &params->rc_params);
			ASSERT_EQ(ret, (int32_t)0);
			params->mjpeg_enc_config.extended_sequential = mTest12Bit;
			params->rc_params.mjpeg_fixqp_params.frame_rate = mTestFrameRate ? mTestFrameRate : 30;
		} else {
			params->jpeg_enc_config.extended_sequential = mTest12Bit;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		ctx[i].frametime = mTestFrameRate ? (1000000/mTestFrameRate) : 0; //us
		ctx[i].readonce = mTestReadOnce;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_encoding, &ctx[i]);
		printf("%s[%d:%ld] Start %s multi poll encoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_decoding_case_multi_thread) {
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_dec_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_sync_decoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt],
				mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = (mTestCodec == TEST_CODEC_ID_JPEG) ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
		context[i]->encoder = FALSE;
		params = &context[i]->video_dec_params;
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->pix_fmt = MC_PIXEL_FORMAT_NONE;
		params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
		params->bitstream_buf_count = 5;
		params->frame_buf_count = 5;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->mjpeg_dec_config.rot_degree = MC_CCW_0;
			params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->mjpeg_dec_config.frame_crop_enable = FALSE;
		} else {
			params->jpeg_dec_config.rot_degree = MC_CCW_0;
			params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->jpeg_dec_config.frame_crop_enable = FALSE;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
		printf("%s[%d:%ld] Start %s multi sync decoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_async_decoding_case_multi_thread) {
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_dec_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_async_decoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt],
				mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = (mTestCodec == TEST_CODEC_ID_JPEG) ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
		context[i]->encoder = FALSE;
		params = &context[i]->video_dec_params;
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->pix_fmt = MC_PIXEL_FORMAT_NONE;
		params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
		params->bitstream_buf_count = 5;
		params->frame_buf_count = 5;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->mjpeg_dec_config.rot_degree = MC_CCW_0;
			params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->mjpeg_dec_config.frame_crop_enable = FALSE;
		} else {
			params->jpeg_dec_config.rot_degree = MC_CCW_0;
			params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->jpeg_dec_config.frame_crop_enable = FALSE;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_async_decoding, &ctx[i]);
		printf("%s[%d:%ld] Start %s multi async decoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_poll_decoding_case_multi_thread) {
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	mc_video_codec_dec_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";

	for (i = 0; i < mTestThreadNum; i++) {
		snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
			"_poll_decoding_mulitThread", i);
		snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt],
				mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
		snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);

		memset(context[i], 0x00, sizeof(media_codec_context_t));
		context[i]->codec_id = (mTestCodec == TEST_CODEC_ID_JPEG) ?
			MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
		context[i]->encoder = FALSE;
		params = &context[i]->video_dec_params;
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->pix_fmt = mTestPixFmt;
		params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
		params->bitstream_buf_count = 5;
		params->frame_buf_count = 5;
		params->external_bitstream_buf = mTestBufMode;
		if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
			params->mjpeg_dec_config.rot_degree = MC_CCW_0;
			params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->mjpeg_dec_config.frame_crop_enable = FALSE;
		} else {
			params->jpeg_dec_config.rot_degree = MC_CCW_0;
			params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params->jpeg_dec_config.frame_crop_enable = FALSE;
		}

		ctx[i].context = context[i];
		ctx[i].inputFileName = inputFileName[i];
		ctx[i].outputFileName = outputFileName[i];
		ctx[i].testLog = mTestLog;
		ctx[i].bit12Test = mTest12Bit;
		ctx[i].md5Test = mTestMd5;
		ctx[i].pfTest = mTestPF;
		ctx[i].duration = mTestTime;
		ctx[i].frametime = mTestFrameRate ? (1000000/mTestFrameRate) : 0; //us
		ctx[i].readonce = mTestReadOnce;
		if (ctx[i].md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx[i].inputMd5FileName = inputMd5FileName[i];
		}
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_poll_decoding, &ctx[i]);
		printf("%s[%d:%ld] Start %s multi poll decoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_encoding_decoding_case_multi_thread) {
	int ret = 0;
	pthread_t thread_id[MAX_JPU_INSTANCE];
	void* retVal[MAX_JPU_INSTANCE];
	media_codec_context_t *context[MAX_JPU_INSTANCE];
	for (int i = 0; i < MAX_JPU_INSTANCE; i++) {
		context[i] = (media_codec_context_t *)malloc(sizeof(media_codec_context_t));
		ASSERT_NE(context[i], nullptr);
	}
	MediaCodecTestContext ctx[MAX_JPU_INSTANCE];
	memset(&ctx[0], 0x00, sizeof(ctx));
	hb_s32 i = 0;
	char outputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputFileName[MAX_JPU_INSTANCE][MAX_FILE_PATH_X4];
	char inputMd5FileName[MAX_FILE_PATH][MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";

	for (i = 0; i < mTestThreadNum; i++) {
		// encoder case
		if (i % 2) {
			mc_video_codec_enc_params_t *params;
			char inputSuffix[MAX_FILE_PATH] = ".yuv";
			char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
			char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
			snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
				"_encoding_mulitThread", i);
			snprintf(inputFileName[i], MAX_FILE_PATH, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
			snprintf(outputFileName[i], MAX_FILE_PATH, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
				mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);

			memset(context[i], 0x00, sizeof(media_codec_context_t));
			context[i]->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
				MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;;
			context[i]->encoder = TRUE;
			params = &context[i]->video_enc_params;
			params->width = mTestWidth;
			params->height = mTestHeight;
			params->pix_fmt = mTestPixFmt;
			params->frame_buf_count = 5;
			params->bitstream_buf_count = 5;
			params->rot_degree = MC_CCW_0;
			params->mir_direction = MC_DIRECTION_NONE;
			params->frame_cropping_flag = FALSE;
			params->external_frame_buf = FALSE;
			if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
				params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
				ret = hb_mm_mc_get_rate_control_config(context[i], &params->rc_params);
				ASSERT_EQ(ret, (int32_t)0);
				params->mjpeg_enc_config.extended_sequential = mTest12Bit;
			} else {
				params->jpeg_enc_config.extended_sequential = mTest12Bit;
			}

			ctx[i].context = context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].testLog = mTestLog;
			ctx[i].bit12Test = mTest12Bit;
			ctx[i].md5Test = mTestMd5;
			if (ctx[i].md5Test) {
				char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
				snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
				ctx[i].inputMd5FileName = inputMd5FileName[i];
			}
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
			printf("%s[%d:%ld] Start %s multi encoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
		} else { //decoder case
			mc_video_codec_dec_params_t *params;
			mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
			char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
			char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
			char outputSuffix[MAX_FILE_PATH] = ".yuv";
			snprintf(dedicatedSuffix, MAX_FILE_PATH, "%s%d",
				"_decoding_mulitThread", i);
			snprintf(inputFileName[i], MAX_FILE_PATH_X4, "%s%s%s",
					mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt],
					mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
			snprintf(outputFileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);

			memset(context[i], 0x00, sizeof(media_codec_context_t));
			context[i]->codec_id = (mTestCodec == TEST_CODEC_ID_JPEG) ?
				MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
			context[i]->encoder = FALSE;
			params = &context[i]->video_dec_params;
			params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
			params->pix_fmt = MC_PIXEL_FORMAT_NONE;
			params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
			params->bitstream_buf_count = 5;
			params->frame_buf_count = 5;
			if (context[i]->codec_id == MEDIA_CODEC_ID_MJPEG) {
				params->mjpeg_dec_config.rot_degree = MC_CCW_0;
				params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params->mjpeg_dec_config.frame_crop_enable = FALSE;
			} else {
				params->jpeg_dec_config.rot_degree = MC_CCW_0;
				params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params->jpeg_dec_config.frame_crop_enable = FALSE;
			}

			ctx[i].context = context[i];
			ctx[i].inputFileName = inputFileName[i];
			ctx[i].outputFileName = outputFileName[i];
			ctx[i].testLog = mTestLog;
			ctx[i].bit12Test = mTest12Bit;
			ctx[i].md5Test = mTestMd5;
			if (ctx[i].md5Test) {
				char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
				snprintf(inputMd5FileName[i], MAX_FILE_PATH_X4, "%s%s%s%s",
					mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
					: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
				ctx[i].inputMd5FileName = inputMd5FileName[i];
			}
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
			printf("%s[%d:%ld] Start %s multi decoding(%ld)!\n", TAG, getpid(), gettid(), mTestCodec
				? "JPEG" : "MJPEG", thread_id[i]);
		}
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s[%d:%ld] Thread (%ld) return = %ld.\n", TAG, getpid(), gettid(), thread_id[i],
			(intptr_t)retVal[i]);
	}

	for (i = 0; i < MAX_JPU_INSTANCE; i++) {
		if (context[i] != NULL) {
			free(context[i]);
		}
	}
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_multi_process_2) {
	pid_t child;
	int status;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	mTestCodec = TEST_CODEC_ID_JPEG;

	child = fork();
	if (child < 0) {
		printf("%s[%d:%ld] Failed to create child process(current %d, parent %d)!\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		printf("%s[%d:%ld] In child process %d(parent %d).\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		char outputFileName[MAX_FILE_PATH_X4];
		char inputFileName[MAX_FILE_PATH_X4];
		char dedicatedSuffix[MAX_FILE_PATH] = "_multiPro0";
		char inputSuffix[MAX_FILE_PATH] = ".yuv";
		char outputSuffix[MAX_FILE_PATH] = ".jpg";
		snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
		snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
		mc_video_codec_enc_params_t *params;
		media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
		ASSERT_NE(context, nullptr);
		memset(context, 0x00, sizeof(media_codec_context_t));
		context->codec_id = MEDIA_CODEC_ID_JPEG;
		context->encoder = TRUE;
		params = &context->video_enc_params;
		params->width = mTestWidth;
		params->height = mTestHeight;
		params->pix_fmt = mTestPixFmt;
		params->frame_buf_count = 5;
		params->bitstream_buf_count = 5;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = FALSE;
		params->external_frame_buf = FALSE;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;

		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = context;
		ctx.inputFileName = inputFileName;
		ctx.outputFileName = outputFileName;
		ctx.testLog = TRUE;
		ctx.abnormal = FALSE;
		ctx.bit12Test = mTest12Bit;
		ctx.md5Test = mTestMd5;
		ctx.pfTest = mTestPF;
		ctx.duration = mTestTime;

		char inputMd5FileName[MAX_FILE_PATH_X4];
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		if (ctx.md5Test) {
			snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx.inputMd5FileName = inputMd5FileName;
		}
		do_sync_encoding(&ctx);
		free(context);
		exit(0);
	} else {
		printf("%s[%d:%ld] In parent process %d(parent %d).\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		char outputFileName2[MAX_FILE_PATH_X4];
		char inputFileName2[MAX_FILE_PATH_X4];
		char dedicatedSuffix2[MAX_FILE_PATH] = "_multiPro1";
		char inputSuffix2[MAX_FILE_PATH] = ".yuv";
		char outputSuffix2[MAX_FILE_PATH] = ".jpg";
		snprintf(inputFileName2, MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix2);
		snprintf(outputFileName2, MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix2, outputSuffix2);
		mc_video_codec_enc_params_t *params2;
		media_codec_context_t *context2 = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
		ASSERT_NE(context2, nullptr);
		memset(context2, 0x00, sizeof(media_codec_context_t));
		context2->codec_id = MEDIA_CODEC_ID_JPEG;
		context2->encoder = TRUE;
		params2 = &context2->video_enc_params;
		params2->width = mTestWidth;
		params2->height = mTestHeight;
		params2->pix_fmt = mTestPixFmt;
		params2->frame_buf_count = 5;
		params2->bitstream_buf_count = 5;
		params2->rot_degree = MC_CCW_0;
		params2->mir_direction = MC_DIRECTION_NONE;
		params2->frame_cropping_flag = FALSE;
		params2->external_frame_buf = FALSE;
		params2->jpeg_enc_config.extended_sequential = mTest12Bit;

		MediaCodecTestContext ctx2;
		memset(&ctx2, 0x00, sizeof(ctx2));
		ctx2.context = context2;
		ctx2.inputFileName = inputFileName2;
		ctx2.outputFileName = outputFileName2;
		ctx2.testLog = TRUE;
		ctx2.abnormal = FALSE;
		ctx2.bit12Test = mTest12Bit;
		ctx2.md5Test = mTestMd5;
		ctx2.pfTest = mTestPF;
		ctx2.duration = mTestTime;
		char inputMd5FileName2[MAX_FILE_PATH_X4];
		if (ctx2.md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName2, MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix2, inputMd5Suffix);
			ctx2.inputMd5FileName = inputMd5FileName2;
		}
		do_sync_encoding(&ctx2);
		free(context2);

		waitpid(child, &status, 0);
		printf("%s[%d:%ld] Child process exited with status %d.\n", TAG, 
			getpid(), gettid(), status);
	}
}

TEST_F(MediaCodecJpegTest, test_abnormal_quitting) {
	pid_t child;
	int status;
	mTestPixFmt = MC_PIXEL_FORMAT_NV12;
	mTestCodec = TEST_CODEC_ID_JPEG;

	child = fork();
	if (child < 0) {
		printf("%s[%d:%ld] Failed to create child process(current %d, parent %d)!\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		printf("%s[%d:%ld] In child process %d(parent %d).\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		char outputFileName[MAX_FILE_PATH_X4];
		char inputFileName[MAX_FILE_PATH_X4];
		char dedicatedSuffix[MAX_FILE_PATH] = "_abnormal_multiPro0";
		char inputSuffix[MAX_FILE_PATH] = ".yuv";
		char outputSuffix[MAX_FILE_PATH] = ".jpg";
		snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
		snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
		mc_video_codec_enc_params_t *params;
		media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
		ASSERT_NE(context, nullptr);
		memset(context, 0x00, sizeof(media_codec_context_t));
		context->codec_id = MEDIA_CODEC_ID_JPEG;
		context->encoder = TRUE;
		params = &context->video_enc_params;
		params->width = mTestWidth;
		params->height = mTestHeight;
		params->pix_fmt = mTestPixFmt;
		params->frame_buf_count = 5;
		params->bitstream_buf_count = 5;
		params->rot_degree = MC_CCW_0;
		params->mir_direction = MC_DIRECTION_NONE;
		params->frame_cropping_flag = FALSE;
		params->external_frame_buf = FALSE;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;

		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = context;
		ctx.inputFileName = inputFileName;
		ctx.outputFileName = outputFileName;
		ctx.testLog = TRUE;
		ctx.abnormal = FALSE;
		ctx.abnormalQuit = TRUE;
		ctx.bit12Test = mTest12Bit;
		ctx.md5Test = mTestMd5;
		char inputMd5FileName[MAX_FILE_PATH_X4];
		if (ctx.md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
			ctx.inputMd5FileName = inputMd5FileName;
		}
		do_sync_encoding(&ctx);
		free(context);

		exit(0);
	} else {
		waitpid(child, &status, 0);
		printf("%s[%d:%ld] Child process exited with status %d.\n", TAG, 
			getpid(), gettid(), status);
		printf("%s[%d:%ld] In parent process %d(parent %d).\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		char outputFileName2[MAX_FILE_PATH_X4];
		char inputFileName2[MAX_FILE_PATH_X4];
		char dedicatedSuffix2[MAX_FILE_PATH] = "_abnormal_multiPro1";
		char inputSuffix2[MAX_FILE_PATH] = ".yuv";
		char outputSuffix2[MAX_FILE_PATH] = ".jpg";
		snprintf(inputFileName2, MAX_FILE_PATH_X4, "%s%s%s",
				mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], inputSuffix2);
		snprintf(outputFileName2, MAX_FILE_PATH_X4, "%s%s%s%s",
				mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix2, outputSuffix2);
		mc_video_codec_enc_params_t *params2;
		media_codec_context_t *context2 = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
		ASSERT_NE(context2, nullptr);
		memset(context2, 0x00, sizeof(media_codec_context_t));
		context2->codec_id = MEDIA_CODEC_ID_JPEG;
		context2->encoder = TRUE;
		params2 = &context2->video_enc_params;
		params2->width = mTestWidth;
		params2->height = mTestHeight;
		params2->pix_fmt = mTestPixFmt;
		params2->frame_buf_count = 5;
		params2->bitstream_buf_count = 5;
		params2->rot_degree = MC_CCW_0;
		params2->mir_direction = MC_DIRECTION_NONE;
		params2->frame_cropping_flag = FALSE;
		params2->external_frame_buf = FALSE;
		params2->jpeg_enc_config.extended_sequential = mTest12Bit;

		MediaCodecTestContext ctx2;
		memset(&ctx2, 0x00, sizeof(ctx2));
		ctx2.context = context2;
		ctx2.inputFileName = inputFileName2;
		ctx2.outputFileName = outputFileName2;
		ctx2.testLog = TRUE;
		ctx2.abnormal = FALSE;
		ctx2.bit12Test = mTest12Bit;
		ctx2.md5Test = mTestMd5;
		char inputMd5FileName2[MAX_FILE_PATH_X4];
		if (ctx2.md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
			snprintf(inputMd5FileName2, MAX_FILE_PATH_X4, "%s%s%s%s",
				mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
				: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix2, inputMd5Suffix);
			ctx2.inputMd5FileName = inputMd5FileName2;
		}
		do_sync_encoding(&ctx2);
		free(context2);
	}
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_multiFork_4_nv24) {
	pid_t child[3];
	int status[3];
	mTest12Bit = 0;
	mTestCodec = TEST_CODEC_ID_JPEG;

	child[0] = fork();
	if (child[0] < 0) {
		printf("%s[%d:%ld] Failed to create child process(current %d, parent %d)!\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		exit(1);
	} else if (child[0] == 0) {
		//Process-1: Jpeg--nv24 decoding
		printf("%s[%d:%ld] In child process %d(parent %d).\n", TAG, 
			getpid(), gettid(), getpid(), getppid());
		char outputFileName[MAX_FILE_PATH_X4];
		char inputFileName[MAX_FILE_PATH_X4];
		char inputSuffix[MAX_FILE_PATH] = "nv12.jpg";
		char outputSuffix[MAX_FILE_PATH] = "multiFork_4_nv24_0.yuv";
		snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s",
			mInputSpecPrefix, inputSuffix);
		snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s",
			mOutputSpecPrefix, outputSuffix);
		mc_video_codec_dec_params_t *params;
		media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
		ASSERT_NE(context, nullptr);
		memset(context, 0x00, sizeof(media_codec_context_t));
		context->codec_id = MEDIA_CODEC_ID_JPEG;
		context->encoder = FALSE;
		params = &context->video_dec_params;
		params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		params->pix_fmt = MC_PIXEL_FORMAT_NV24;
		params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
		params->bitstream_buf_count = 5;
		params->frame_buf_count = 1;
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;

		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = context;
		ctx.inputFileName = inputFileName;
		ctx.outputFileName = outputFileName;
		ctx.testLog = mTestLog;
		ctx.bit12Test = mTest12Bit;
		ctx.md5Test = mTestMd5;
		char inputMd5FileName[MAX_FILE_PATH_X4];
		if (ctx.md5Test) {
			char inputMd5Suffix[MAX_FILE_PATH] = "multiFork_4_nv24_0.md5";
			snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s",
				mMd5SpecPrefix, inputMd5Suffix);
			ctx.inputMd5FileName = inputMd5FileName;
		}
		do_sync_decoding(&ctx);
		free(context);
		exit(0);
	} else {
		child[1] = fork();
		if (child[1] < 0) {
			printf("%s[%d:%ld] Failed to create child 1 process(current %d, parent %d)!\n", TAG, 
				getpid(), gettid(), getpid(), getppid());
			exit(1);
		} else if (child[1] == 0) {
			//Process-2: Jpeg--nv24 decoding
			printf("%s[%d:%ld] In parent process %d(pparent %d).\n", TAG, 
				getpid(), gettid(), getpid(), getppid());
			char outputFileName2[MAX_FILE_PATH_X4];
			char inputFileName2[MAX_FILE_PATH_X4];
			char inputSuffix2[MAX_FILE_PATH] = "nv12.jpg";
			char outputSuffix2[MAX_FILE_PATH] = "multiFork_4_nv24_1.yuv";
			snprintf(inputFileName2, MAX_FILE_PATH_X4, "%s%s",
				mInputSpecPrefix, inputSuffix2);
			snprintf(outputFileName2, MAX_FILE_PATH_X4, "%s%s",
				mOutputSpecPrefix, outputSuffix2);
			mc_video_codec_dec_params_t *params2;
			media_codec_context_t *context2 = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
			ASSERT_NE(context2, nullptr);
			memset(context2, 0x00, sizeof(media_codec_context_t));
			context2->codec_id = MEDIA_CODEC_ID_JPEG;
			context2->encoder = FALSE;
			params2 = &context2->video_dec_params;
			params2->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
			params2->pix_fmt = MC_PIXEL_FORMAT_NV24;
			params2->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
			params2->bitstream_buf_count = 5;
			params2->frame_buf_count = 1;
			params2->jpeg_dec_config.rot_degree = MC_CCW_0;
			params2->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
			params2->jpeg_dec_config.frame_crop_enable = FALSE;

			MediaCodecTestContext ctx2;
			memset(&ctx2, 0x00, sizeof(ctx2));
			ctx2.context = context2;
			ctx2.inputFileName = inputFileName2;
			ctx2.outputFileName = outputFileName2;
			ctx2.testLog = mTestLog;
			ctx2.bit12Test = mTest12Bit;
			ctx2.md5Test = mTestMd5;
			char inputMd5FileName2[MAX_FILE_PATH_X4];
			if (ctx2.md5Test) {
				char inputMd5Suffix2[MAX_FILE_PATH] = "multiFork_4_nv24_1.md5";
				snprintf(inputMd5FileName2, MAX_FILE_PATH_X4, "%s%s",
					mMd5SpecPrefix, inputMd5Suffix2);
				ctx2.inputMd5FileName = inputMd5FileName2;
			}
			do_sync_decoding(&ctx2);
			free(context2);
			exit(0);
		} else {
			child[2] = fork();
			if (child[2] < 0) {
				printf("%s[%d:%ld] Failed to create child 2 process(current %d, parent %d)!\n", TAG, 
					getpid(), gettid(), getpid(), getppid());
				exit(1);
			} else if (child[2] == 0) {
				//Process-3: Jpeg--nv24 decoding
				printf("%s[%d:%ld] In child process %d(pparent %d).\n", TAG, 
					getpid(), gettid(), getpid(), getppid());
				char outputFileName3[MAX_FILE_PATH_X4];
				char inputFileName3[MAX_FILE_PATH_X4];
				char inputSuffix3[MAX_FILE_PATH] = "nv12.jpg";
				char outputSuffix3[MAX_FILE_PATH] = "multiFork_4_nv24_2.yuv";
				snprintf(inputFileName3, MAX_FILE_PATH_X4, "%s%s",
					mInputSpecPrefix, inputSuffix3);
				snprintf(outputFileName3, MAX_FILE_PATH_X4, "%s%s",
					mOutputSpecPrefix, outputSuffix3);
				mc_video_codec_dec_params_t *params3;
				media_codec_context_t *context3 = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
				ASSERT_NE(context3, nullptr);
				memset(context3, 0x00, sizeof(media_codec_context_t));
				context3->codec_id = MEDIA_CODEC_ID_JPEG;
				context3->encoder = FALSE;
				params3 = &context3->video_dec_params;
				params3->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
				params3->pix_fmt = MC_PIXEL_FORMAT_NV24;
				params3->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
				params3->bitstream_buf_count = 5;
				params3->frame_buf_count = 1;
				params3->jpeg_dec_config.rot_degree = MC_CCW_0;
				params3->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params3->jpeg_dec_config.frame_crop_enable = FALSE;

				MediaCodecTestContext ctx3;
				memset(&ctx3, 0x00, sizeof(ctx3));
				ctx3.context = context3;
				ctx3.inputFileName = inputFileName3;
				ctx3.outputFileName = outputFileName3;
				ctx3.testLog = mTestLog;
				ctx3.bit12Test = mTest12Bit;
				ctx3.md5Test = mTestMd5;
				char inputMd5FileName3[MAX_FILE_PATH_X4];
				if (ctx3.md5Test) {
					char inputMd5Suffix3[MAX_FILE_PATH] = "multiFork_4_nv24_2.md5";
					snprintf(inputMd5FileName3, MAX_FILE_PATH_X4, "%s%s",
						mMd5SpecPrefix, inputMd5Suffix3);
					ctx3.inputMd5FileName = inputMd5FileName3;
				}
				do_sync_decoding(&ctx3);
				free(context3);
				exit(0);
			} else {
				//Process-4: Jpeg--nv24 decoding
				printf("%s[%d:%ld] In child process %d(pparent %d).\n", TAG, 
					getpid(), gettid(), getpid(), getppid());
				char outputFileName4[MAX_FILE_PATH_X4];
				char inputFileName4[MAX_FILE_PATH_X4];
				char inputSuffix4[MAX_FILE_PATH] = "nv12.jpg";
				char outputSuffix4[MAX_FILE_PATH] = "multiFork_4_nv24_3.yuv";
				snprintf(inputFileName4, MAX_FILE_PATH_X4, "%s%s",
					mInputSpecPrefix, inputSuffix4);
				snprintf(outputFileName4, MAX_FILE_PATH_X4, "%s%s",
					mOutputSpecPrefix, outputSuffix4);
				mc_video_codec_dec_params_t *params4;
				media_codec_context_t *context4 = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
				ASSERT_NE(context4, nullptr);
				memset(context4, 0x00, sizeof(media_codec_context_t));
				context4->codec_id = MEDIA_CODEC_ID_JPEG;
				context4->encoder = FALSE;
				params4 = &context4->video_dec_params;
				params4->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
				params4->pix_fmt = MC_PIXEL_FORMAT_NV24;
				params4->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
				params4->bitstream_buf_count = 5;
				params4->frame_buf_count = 1;
				params4->jpeg_dec_config.rot_degree = MC_CCW_0;
				params4->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
				params4->jpeg_dec_config.frame_crop_enable = FALSE;

				MediaCodecTestContext ctx4;
				memset(&ctx4, 0x00, sizeof(ctx4));
				ctx4.context = context4;
				ctx4.inputFileName = inputFileName4;
				ctx4.outputFileName = outputFileName4;
				ctx4.testLog = mTestLog;
				ctx4.bit12Test = mTest12Bit;
				ctx4.md5Test = mTestMd5;
				char inputMd5FileName4[MAX_FILE_PATH_X4];
				if (ctx4.md5Test) {
					char inputMd5Suffix4[MAX_FILE_PATH] = "multiFork_4_nv24_3.md5";
					snprintf(inputMd5FileName4, MAX_FILE_PATH_X4, "%s%s",
						mMd5SpecPrefix, inputMd5Suffix4);
					ctx4.inputMd5FileName = inputMd5FileName4;
				}
				do_sync_decoding(&ctx4);
				free(context4);

				waitpid(child[0], &status[0], 0);
				printf("%s[%d:%ld] Child process 0 exited with status %d.\n", TAG, 
					getpid(), gettid(), status[0]);
				waitpid(child[1], &status[1], 0);
				printf("%s[%d:%ld] Child process 1 exited with status %d.\n", TAG, 
					getpid(), gettid(), status[0]);
				waitpid(child[2], &status[2], 0);
				printf("%s[%d:%ld] Child process 2 exited with status %d.\n", TAG, 
					getpid(), gettid(), status[0]);
			}
		}
	}
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_bit_full) {
	int ret = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_NV21;
	char dedicatedSuffix[MAX_FILE_PATH] = "bit_full";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_size = 40960;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_encoding(&ctx);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_encoding_case_jpeg_init_time) {
	int ret = 0;
	Uint64 curTime = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffix[MAX_FILE_PATH] = ".yuv";
	char outputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char outputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], inputSuffix);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? outputSuffixJpeg : outputSuffixMjpg);
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = mTestWidth;
	params->height = mTestHeight;
	params->pix_fmt = mTestPixFmt;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->rc_params.mode = MC_AV_RC_MODE_MJPEGFIXQP;
		ret = hb_mm_mc_get_rate_control_config(context, &params->rc_params);
		ASSERT_EQ(ret, (int32_t)0);
		params->mjpeg_enc_config.extended_sequential = mTest12Bit;
	} else {
		params->jpeg_enc_config.quality_factor = 50;
		params->jpeg_enc_config.extended_sequential = mTest12Bit;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;

	media_codec_buffer_t inputBuffer;
	media_codec_buffer_t outputBuffer;

	ctx.workMode = THREAD_WORK_MODE_SYNC;
	ASSERT_EQ(check_and_init_test(&ctx), 0);

	ctx.startTime = osal_gettime();

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);
	set_message(&ctx);

	ret = hb_mm_mc_configure(context);
	if (ret) {
		hb_mm_mc_release(context);
	}

	ASSERT_EQ(ret, (int32_t)0);
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	/* encode loop */
	for (;;) {
		if (!ctx.lastFrame) {
			/* process input stream */
			memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue input buffer */
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (!ret) {
				if (!curTime) {
					curTime = osal_gettime();
					ctx.initTime = curTime - ctx.startTime;
					printf("%s initTime is %ld, mTestInitTime is %ld\n",
						TAG, ctx.initTime, mTestInitTime);
					EXPECT_LE(ctx.initTime, mTestInitTime);
				}
				ret = read_input_frames(&ctx, &inputBuffer);
				if (ret <= 0) {
					printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
						TAG, getpid(), gettid(), ret);
					inputBuffer.vframe_buf.size = 0;
					inputBuffer.vframe_buf.frame_end = TRUE;
					ctx.lastFrame = 1;
				}

				ctx.input_num++;

				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret != 0) {
					break;
				}
			} else {
				printf("%s[%d:%ld] Dequeue input buffer failed, ret = 0x%x.\n", TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}

		if (!ctx.lastStream) {
			/* process output frame */
			memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue output buffer */
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL,
			1000);
			if (!ret) {
				/* consume output buffer */
				ASSERT_EQ(write_output_streams(&ctx, &outputBuffer), 0);
				/* enqueue(turn back) output buffer */
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret) {
					break;
				}
				if (outputBuffer.vstream_buf.stream_end) {
					printf("%s[%d:%ld] end of stream. no more output buffer.\n", TAG, getpid(), gettid());
					ctx.lastStream = 1;
					break;
				}
			} else {
				printf("%s[%d:%ld] dequeue output buffer failed(0x%x).\n", TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}
	}

	if (!ctx.abnormalQuit) {
		ret = hb_mm_mc_stop(context);
		EXPECT_EQ(ret, (int32_t)0);
		ret = hb_mm_mc_release(context);
		EXPECT_EQ(ret, (int32_t)0);
	}

	ASSERT_EQ(check_and_release_test(&ctx), 0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_init_time) {
	Uint64 curTime = 0;
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	char dedicatedSuffix[MAX_FILE_PATH] = "";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
			mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt],
			mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = mTestPixFmt;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;

	hb_s32 ret = 0;
	media_codec_buffer_t inputBuffer;
	media_codec_buffer_t outputBuffer;

	ctx.workMode = THREAD_WORK_MODE_SYNC;
	ASSERT_EQ(check_and_init_test(&ctx), 0);

	//get current time
	ctx.startTime = osal_gettime();

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_configure(context);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret) {
		hb_mm_mc_release(context);
	}
	ASSERT_EQ(ret, (int32_t)0);

	/* decode loop */
	for (;;) {
		if (!ctx.lastStream) {
			/* process input stream */
			memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
			/* dequeue input buffer */
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (!ret) {
				if (!curTime) {
					curTime = osal_gettime();
					ctx.initTime = curTime - ctx.startTime;
					printf("%s initTime is %ld, mTestInitTime is %ld\n",
						TAG, ctx.initTime, mTestInitTime);
					EXPECT_LE(ctx.initTime, mTestInitTime);
				}
				ret = read_input_streams(&ctx, &inputBuffer);
				if (ret < 0) {
					printf("%s[%d:%ld] There is no more input data(ret=%d)!\n",
						TAG, getpid(), gettid(), ret);
					inputBuffer.vstream_buf.stream_end = TRUE;
					inputBuffer.vstream_buf.size = 0;
					ctx.lastStream = 1;
				}
				/* queue input buffer */
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret != 0) {
					break;
				}
			} else {
				printf("%s[%d:%ld] Dequeue input buffer failed ret = 0x%x.\n",
						TAG, getpid(), gettid(), ret);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}

		if (!ctx.lastFrame) {
			/* process output frame */
			memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));

			/* dequeue output buffer */
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL,
			1000);
			if (!ret) {
				ASSERT_EQ(write_output_frames(&ctx, &outputBuffer), 0);

				/* enqueue(turn back) output buffer */
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (ret) {
					break;
				}
				if (outputBuffer.vframe_buf.frame_end) {
					printf("%s[%d:%ld] There is no more output data!\n", TAG, getpid(), gettid());
					ctx.lastFrame = 1;
					break;
				}
			} else {
				char info[256];
				hb_mm_strerror(ret, info, 256);
				printf("%s[%d:%ld] dequeue output buffer fail.(%s)\n", TAG, getpid(), gettid(), info);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	ASSERT_EQ(check_and_release_test(&ctx), 0);

	free(context);
}

TEST_F(MediaCodecJpegTest, test_decoding_case_jpeg_int_error) {
	char outputFileName[MAX_FILE_PATH_X4];
	char inputFileName[MAX_FILE_PATH_X4];
	mTestPixFmt = MC_PIXEL_FORMAT_YUV420P;
	char dedicatedSuffix[MAX_FILE_PATH] = "_int_err";
	char inputSuffixJpeg[MAX_FILE_PATH] = ".jpg";
	char inputSuffixMjpg[MAX_FILE_PATH] = ".mjpg";
	char outputSuffix[MAX_FILE_PATH] = ".yuv";
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mInputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix,
		mTestCodec == TEST_CODEC_ID_JPEG ? inputSuffixJpeg : inputSuffixMjpg);
	snprintf(outputFileName, MAX_FILE_PATH_X4, "%s%s%s%s",
		mOutputSpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
		: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, outputSuffix);
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	ASSERT_NE(context, nullptr);
	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = mTestCodec == TEST_CODEC_ID_JPEG ?
		MEDIA_CODEC_ID_JPEG : MEDIA_CODEC_ID_MJPEG;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	params->bitstream_buf_size = (mTestHeight*mTestWidth*3/2 + 0x3ff)&~0x3ff;
	params->bitstream_buf_count = 5;
	params->frame_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;
	ctx.bit12Test = mTest12Bit;
	ctx.md5Test = mTestMd5;
	char inputMd5FileName[MAX_FILE_PATH_X4];
	if (ctx.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = ".md5";
		snprintf(inputMd5FileName, MAX_FILE_PATH_X4, "%s%s%s%s",
			mMd5SpecPrefix, mTest12Bit ? mGlobal12BPixFmtName[mTestPixFmt]
			: mGlobalPixFmtName[mTestPixFmt], dedicatedSuffix, inputMd5Suffix);
		ctx.inputMd5FileName = inputMd5FileName;
	}
	do_sync_decoding(&ctx);

	free(context);
}


} // namespace test
} // namespace jpeg
} // namespace mediaCodec
