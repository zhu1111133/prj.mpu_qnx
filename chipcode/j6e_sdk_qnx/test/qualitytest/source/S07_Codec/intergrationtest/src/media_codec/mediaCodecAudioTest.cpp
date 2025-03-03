//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#ifdef __cplusplus
}
#endif				/* __cplusplus */
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include "include/common.h"
#include "include/aac.h"

#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[MediaCodecAudioTest]"
#define MAX_INSTANCE 32

using namespace ::testing;

namespace mediaCodec {
namespace audio {
namespace test {

typedef struct MediaCodecTestContext {
	media_codec_context_t *context;
	char *inputFileName;
	char *outputFileName;
	char *inputMd5FileName;
	int stabilityTest;
	int testLog;
	int32_t duration; //s
	int testThreadNum;
	int md5Test;
} MediaCodecTestContext;

typedef struct AsyncMediaCtx {
	media_codec_context_t *ctx; // encoder and decoder
	AVFormatContext *pFormatCtx;
	AVPacket *avpkt;
	FILE *inputFp; // encoder and decoder
	FILE *outputFp; // encoder and decoder
	int lastStream; // encoder and decoder
	int targetFps;
	int testLog;
	Uint64 startTime;
	int32_t duration; // s
} AsyncMediaCtx;

static int handle;

class MediaCodecAudioTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup MediaCodecAudioTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down MediaCodecAudioTest test case"<<std::endl;
}

virtual void SetUp() {
	mOutputPrefix = G_OUTPUT_PREFIX;
	mInputPrefix = G_AUDIO_INPUT_PREFIX;
	mMd5Prefix = G_MD5_INPUT_PREFIX;
	mOutputSpecPrefix = G_AUDIO_OUTPUT_SPEC_PREFIX;
	mInputSpecPrefix = G_AUDIO_INPUT_SPEC_PREFIX;
	mTestLog = mGlobalLog;
	mTestTime = mGlobalTestTime;
	if (mGlobalCodecId >= TEST_CODEC_ID_FLAC && mGlobalCodecId <= TEST_CODEC_ID_PCM_MULAW) {
		mTestCodec = mGlobalCodecId;
	} else {
		printf("%s Invalid codec ID %d. Using default TEST_CODEC_ID_FLAC.\n",
			TAG, mGlobalCodecId);
		mTestCodec = TEST_CODEC_ID_FLAC;
	}
	mMd5Test = mGlobalMd5;
	if (mGlobalThreadNum > 0 && mGlobalThreadNum < MAX_INSTANCE) {
		mTestThreadNum = mGlobalThreadNum;
	} else {
		printf("%s Invalid thread number %d. Using default 1.\n",
			TAG, mGlobalThreadNum);
		mTestThreadNum = 1;
	}
	mTestCompreeLevel = mGlobalCompressionLevel;
}

virtual void TearDown()
{
	int ret;
	if (handle > 0) {
		printf("unregister encoder handle = %d\n", handle);
		ret = hb_mm_mc_unregister_audio_encoder(handle);
		if (ret < 0) {
			printf("unregister audio codec failed\n");
		}
		handle = 0;
	}
}

public:
	uint32_t mCoreIdx;
	const char *mOutputPrefix;
	const char *mInputPrefix;
	const char *mMd5Prefix;
	const char *mOutputSpecPrefix;
	const char *mInputSpecPrefix;
	int32_t mTestLog;
	int32_t mTestTime;
	int32_t mTestThreadNum;
	int32_t mTestCodec;
	int32_t mMd5Test;
	int32_t mTestCompreeLevel;
};

static int check_and_init_test(MediaCodecTestContext *ctx) {
    char *inputFileName, *outputFileName, *inputMd5FileName;
    EXPECT_NE(ctx, nullptr);
    if (ctx == NULL) {
        return -1;
    }
    EXPECT_NE(ctx->context, nullptr);
    if (ctx->context == NULL) {
        return -1;
    }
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

	return 0;
}

static void on_encoder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t * inputBuffer) {
	AsyncMediaCtx *asynCtx= (AsyncMediaCtx *)userdata;
	int step = 0;
	int noMoreInput = 0;
	hb_s32 ret = 0;
	ASSERT_NE(asynCtx, nullptr);
	ASSERT_NE(asynCtx->ctx, nullptr);
	ASSERT_NE(asynCtx->inputFp, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	if (asynCtx->testLog)
		printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
			TAG, inputBuffer->aframe_buf.vir_ptr, inputBuffer->aframe_buf.phy_ptr,
			inputBuffer->aframe_buf.size);

	if (!noMoreInput) {
		if (asynCtx->testLog)
			printf("%s Step %d feed input (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
		ret = fread(inputBuffer->aframe_buf.vir_ptr, 1, inputBuffer->aframe_buf.size, asynCtx->inputFp);
		if (ret < (int)inputBuffer->aframe_buf.size) {
			printf("%s There is no more input data!\n", TAG);
			inputBuffer->aframe_buf.frame_end = TRUE;
			noMoreInput = 1;
		}
	}
}

static void on_encoder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t *outputBuffer, media_codec_output_buffer_info_t *extraInfo) {
	AsyncMediaCtx *asyncCtx = (AsyncMediaCtx *)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outputFp, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	mc_audio_output_stream_info_t info = extraInfo->audio_stream_info;

	if (asyncCtx->testLog)
		printf("%s output bufferviraddr %p phy addr %lx, size = %d, outputFp = %p, info=%p\n",
			TAG, outputBuffer->astream_buf.vir_ptr, outputBuffer->astream_buf.phy_ptr,
			outputBuffer->astream_buf.size, asyncCtx->outputFp, &info);
	if (asyncCtx->testLog)
		printf("%s Step %d write output file (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());
	if (outputBuffer->astream_buf.size > 0)
		fwrite(outputBuffer->astream_buf.vir_ptr, outputBuffer->astream_buf.size, 1, asyncCtx->outputFp);
	if (outputBuffer->astream_buf.stream_end) {
		printf("%s There is no more output data!\n", TAG);
		asyncCtx->lastStream = 1;
	}
}

static void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx *asyncCtx = (AsyncMediaCtx *)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		printf("%s ERROR happened!\n", TAG);
	}
}

static void on_decocder_input_buffer_available(hb_ptr userdata, media_codec_buffer_t *inputBuffer) {
	AsyncMediaCtx *asyncCtx = (AsyncMediaCtx *)userdata;
	int step=0, noMoreInput = 0, error = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->pFormatCtx, nullptr);
	ASSERT_NE(asyncCtx->avpkt, nullptr);
	ASSERT_NE(inputBuffer, nullptr);

	if (asyncCtx->testLog)
		printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
			TAG, inputBuffer->astream_buf.vir_ptr, inputBuffer->astream_buf.phy_ptr,
			inputBuffer->astream_buf.size);

	if (!noMoreInput) {
		if (asyncCtx->testLog)
			printf("%s Step %d feed input (pid=%d, tid=%ld)\n",
				TAG, step++, getpid(), gettid());
		if (!asyncCtx->avpkt->size) {
			error = av_read_frame(asyncCtx->pFormatCtx, asyncCtx->avpkt);
			if (error < 0) {
				if (error == AVERROR_EOF) {
					printf("%s There is no more input data!\n", TAG);
					noMoreInput = 1;
				} else {
					printf("%s Failed to av_read_frame error(0x%08x)\n",
						TAG, error);
					noMoreInput = 1;
				}
				inputBuffer->astream_buf.stream_end = TRUE;
				inputBuffer->astream_buf.size = 0;
			}
			inputBuffer->astream_buf.size = asyncCtx->avpkt->size;
			memcpy(inputBuffer->astream_buf.vir_ptr,
				asyncCtx->avpkt->data, inputBuffer->astream_buf.size);
			av_packet_unref(asyncCtx->avpkt);
		}
		if (noMoreInput) {
			printf("%s There is no more input data!\n", TAG);
			inputBuffer->astream_buf.stream_end = TRUE;
			inputBuffer->astream_buf.size = 0;
		}
	}
}

static void on_decocder_output_buffer_available(hb_ptr userdata, media_codec_buffer_t *outputBuffer, media_codec_output_buffer_info_t *extraInfo) {
	AsyncMediaCtx *asyncCtx = (AsyncMediaCtx *)userdata;
	int step = 0;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	ASSERT_NE(asyncCtx->outputFp, nullptr);
	ASSERT_NE(outputBuffer, nullptr);
	ASSERT_NE(extraInfo, nullptr);

	mc_audio_output_frame_info_t info = extraInfo->audio_frame_info;

	if (asyncCtx->testLog)
		printf("%s output bufferviraddr %p phy addr %lx, size = %d, outputFp = %p, info=%p\n",
			TAG, outputBuffer->aframe_buf.vir_ptr, outputBuffer->aframe_buf.phy_ptr,
			outputBuffer->aframe_buf.size, asyncCtx->outputFp, &info);
	if (asyncCtx->testLog)
		printf("%s Step %d write output file (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());

	if (outputBuffer->aframe_buf.size > 0) {
		fwrite(outputBuffer->aframe_buf.vir_ptr, outputBuffer->aframe_buf.size, 1, asyncCtx->outputFp);
	}
	if (outputBuffer->aframe_buf.frame_end) {
		printf("%s There is no more output data!\n", TAG);
		asyncCtx->lastStream = 1;
	}
}

static void on_decocder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx *asyncCtx = (AsyncMediaCtx *)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		printf("%s ERROR happened!\n", TAG);
	}
}

static void do_sync_encoding(void *arg) {
	hb_s32 ret = 0;
	FILE *inputFp;
	FILE *outputFp;
	FILE *inMd5Fp = NULL;
	int noMoreInput = 0;
	int lastStream = 0;
	int step = 0, count = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	int32_t bsSize = 0;
	uint8_t *md5Buffer = NULL;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	ASSERT_EQ(check_and_init_test(ctx), 0);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	char *inputMd5FileName = ctx->inputMd5FileName;
	int md5Match = 0;

	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb+");
	ASSERT_NE(outputFp, nullptr);

	if (ctx->md5Test) {
		if (inputMd5FileName) {
			inMd5Fp = fopen(inputMd5FileName, "rb");
		}
		ASSERT_NE(inMd5Fp, nullptr);
	}
	//get current time
	lastTime = osal_gettime();

	if (ctx->context->codec_id == MEDIA_CODEC_ID_AAC) {
		mc_audio_encode_param_t encoder;
		encoder.ff_type = MEDIA_CODEC_ID_AAC;
		snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
		encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
		encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
		encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
		ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
		ASSERT_EQ(ret, 0);
	}

	if (ctx->testLog)
		printf("%s Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)\n",
			TAG, step++, getpid(), gettid(), outputFileName, outputFp);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (hb_s32)0);

	if (ctx->testLog)
		printf("%s Step %d configure (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (hb_s32)0);

	if (ctx->testLog)
		printf("%s Step %d start (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (hb_s32)0);

	do {
		if (!noMoreInput) {
			if (ctx->testLog)
				printf("%s Step %d dequeue input (pid=%d, tid=%ld)\n",
					TAG, step++, getpid(), gettid());
			// process input buffers
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (ctx->testLog)
				printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
					TAG, inputBuffer.aframe_buf.vir_ptr,
					inputBuffer.aframe_buf.phy_ptr,
					inputBuffer.aframe_buf.size);

			if (!ret) {
				if (ctx->testLog)
					printf("%s Step %d feed input (pid=%d, tid=%ld)\n",
						TAG, step++, getpid(), gettid());
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						ret = fread(inputBuffer.aframe_buf.vir_ptr, 1,
							inputBuffer.aframe_buf.size, inputFp);
						if (ret <= 0) {
							if (fseek(inputFp, 0, SEEK_SET)) {
								printf("%s Failed to rewind input file (pid=%d, tid=%ld)\n",
									TAG, getpid(), gettid());
							} else {
								ret = fread(inputBuffer.aframe_buf.vir_ptr, 1,
									inputBuffer.aframe_buf.size, inputFp);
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

					if (!ret) {
						printf("%s There is no more input data!\n", TAG);
						inputBuffer.aframe_buf.frame_end = TRUE;
						noMoreInput = 1;
					}
				} else {
					count = fread(inputBuffer.aframe_buf.vir_ptr, 1,
						inputBuffer.aframe_buf.size, inputFp);
					if (count < (int)inputBuffer.aframe_buf.size) {
						printf("%s There is no more input data!\n", TAG);
						inputBuffer.aframe_buf.frame_end = TRUE;
						noMoreInput = 1;
						inputBuffer.aframe_buf.size = 0;
					}
				}

				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (hb_s32)0);
			} else {
				printf("%s dequeue input buffer fail.\n", TAG);
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED)
					break;
			}
		}

		if (!lastStream) {
			if (ctx->testLog)
				printf("%s Step %d dequeue output (pid=%d, tid=%ld)\n",
					TAG, step++, getpid(), gettid());
			// process output buffers
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;
			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer,
				&info, 10);
			if (ctx->testLog)
				printf("%s output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
					TAG, outputBuffer.astream_buf.vir_ptr,
					outputBuffer.astream_buf.phy_ptr,
					outputBuffer.astream_buf.size, outputFp);
			if (!ret && outputFp) {
				if (ctx->testLog)
					printf("%s Step %d write output file (pid=%d, tid=%ld)\n",
						TAG, step++, getpid(), gettid());
				if (outputBuffer.astream_buf.size > 0 && !ctx->stabilityTest)
					fwrite(outputBuffer.astream_buf.vir_ptr, outputBuffer.astream_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (hb_s32)0);
				if (outputBuffer.astream_buf.stream_end) {
					printf("%s There is no more output data!\n", TAG);
					lastStream = 1;
					break;
				}
				if (ret)
					break;
			} else {
				printf("%s dequeue output buffer fail.\n", TAG);
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
					break;
				}
				//break;
			}
		}
	}while(TRUE);

	if (ctx->md5Test && inMd5Fp) {
		fseek(outputFp, 0, SEEK_END);
		bsSize = ftell(outputFp);
		fseek(outputFp, 0, SEEK_SET);
		EXPECT_GT(bsSize, 0);
		if (bsSize <= 0) {
			return;
		}
		md5Buffer = (uint8_t *)malloc(bsSize);
		ASSERT_NE(md5Buffer, nullptr);
		if (md5Buffer == NULL) {
			return;
		}
		ret = fread(md5Buffer, bsSize, 1, outputFp);
		EXPECT_EQ(ret, 1);
		if (ret <= 0) {
			printf("%s no output data read.\n", TAG);
		}
		md5Match = compare_md5_value(MD5_SIZE, inMd5Fp,
			md5Buffer, bsSize);
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (hb_s32)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (hb_s32)0);

	if (inputFp)
		fclose(inputFp);
	if (outputFp)
		fclose(outputFp);
	if (ctx->md5Test && inMd5Fp) {
		fclose(inMd5Fp);
		free(md5Buffer);
		ASSERT_EQ(md5Match, 1);
	}
}

static void do_async_encoding(void *arg) {
	hb_s32 ret = 0;
	FILE *inputFp;
	FILE *outputFp;
	FILE *inMd5Fp = NULL;
	int step = 0;
	int bsSize = 0;
	int md5Match = 0;
	uint8_t *md5Buffer = NULL;
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	ASSERT_EQ(check_and_init_test(ctx), 0);
	media_codec_context_t *context = ctx->context;
	char *inputFileName  = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	char *inputMd5FileName = ctx->inputMd5FileName;

	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb+");
	ASSERT_NE(outputFp, nullptr);

	if (ctx->md5Test) {
		if (inputMd5FileName) {
			inMd5Fp = fopen(inputMd5FileName, "rb");
		}
		ASSERT_NE(inMd5Fp, nullptr);
	}

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.inputFp = inputFp;
	asyncCtx.outputFp = outputFp;
	asyncCtx.lastStream = 0;
	asyncCtx.testLog = ctx->testLog;
	asyncCtx.duration = ctx->duration;

	asyncCtx.startTime = osal_gettime();

	if (asyncCtx.testLog)
		printf("%s Step %d initialize (pid=%d, tid=%ld) (outputFp=%s, FileFd=%p)\n",
			TAG, step++, getpid(), gettid(), outputFileName, outputFp);

	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d register listener (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());

	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_encoder_input_buffer_available;
	callback.on_output_buffer_available = on_encoder_output_buffer_available;
	callback.on_media_codec_message = on_encoder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, &asyncCtx);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d configure (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d start (pid=%d, tid=%ld)\n",
		TAG, step++, getpid(), gettid());
	ret = hb_mm_mc_start(context, NULL);
	ASSERT_EQ(ret, (int32_t)0);

	while (!asyncCtx.lastStream) {
		sleep(1);
	}

	if (ctx->md5Test && inMd5Fp) {
		fseek(outputFp, 0, SEEK_END);
		bsSize = ftell(outputFp);
		fseek(outputFp, 0, SEEK_SET);
		md5Buffer = (uint8_t *)malloc(bsSize);
		ASSERT_NE(md5Buffer, nullptr);
		if (fread(md5Buffer, bsSize, 1, outputFp) <= 0) {
			printf("%s no output data read.\n", TAG);
		}
		md5Match = compare_md5_value(MD5_SIZE, inMd5Fp,
			md5Buffer, bsSize);
	}

	ret = hb_mm_mc_stop(context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (outputFp)
		fclose(outputFp);
	if (ctx->md5Test && inMd5Fp) {
		fclose(inMd5Fp);
		free(md5Buffer);
		ASSERT_EQ(md5Match, 1);
	}
}

static void do_sync_decoding(void *arg) {
	FILE *inputFp;
	FILE *outputFp;
	FILE *inMd5Fp = NULL;
	hb_s32 ret = 0;
	Int32 eos = 0;
	Int32 lastFrame = 0;
	int step = 0, count = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	int md5Match = 0;
	int bsSize = 0;
	uint8_t *md5Buffer = NULL;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	ASSERT_EQ(check_and_init_test(ctx), 0);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	char * inputMd5FileName = ctx->inputMd5FileName;

	inputFp = fopen(inputFileName, "rb");
	ASSERT_NE(inputFp, nullptr);
	outputFp = fopen(outputFileName, "wb+");
	ASSERT_NE(outputFp, nullptr);

	if (ctx->md5Test) {
		if (inputMd5FileName) {
			inMd5Fp = fopen(inputMd5FileName, "rb");
		}
		ASSERT_NE(inMd5Fp, nullptr);
	}
	//get current time
	lastTime = osal_gettime();

	if (ctx->testLog)
		printf("%s Step %d initialize (pid=%d, tid=%ld) (outFile=%s, FileFd=%p)\n",
			TAG, step++, getpid(), gettid(), outputFileName, outputFp);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog)
		printf("%s Step %d configure (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (ctx->testLog)
		printf("%s Step %d start (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);

	do {
		if (!eos) {
			if (ctx->testLog)
				printf("%s Step %d dequeue input (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			//EXPECT_EQ(ret, (int32_t)0);
			if (ctx->testLog)
				printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
					TAG, inputBuffer.astream_buf.vir_ptr,
					inputBuffer.astream_buf.phy_ptr,
					inputBuffer.astream_buf.size);

			if (!ret) {
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						count = fread(inputBuffer.astream_buf.vir_ptr, 1,
							inputBuffer.astream_buf.size, inputFp);
						if (count <= 0) {
							if (fseek(inputFp, 0, SEEK_SET)) {
								printf("%s Failed to rewind input file (pid=%d, tid=%ld)\n",
									TAG, getpid(), gettid());
							} else {
								count = fread(inputBuffer.astream_buf.vir_ptr, 1,
									inputBuffer.astream_buf.size, inputFp);
							}
							if (count <= 0) {
								printf("%s Failed to read input file (pid=%d, tid=%ld)\n",
									TAG, getpid(), gettid());
							}
						}
					} else {
						printf("%s Time up(%d) (pid=%d, tid=%ld)\n",
							TAG, ctx->duration, getpid(), gettid());
						count = 0;
					}
				} else {
					count = fread(inputBuffer.astream_buf.vir_ptr, 1,
						inputBuffer.astream_buf.size, inputFp);
						inputBuffer.astream_buf.size = count;
				}
				if (!count) {
					printf("%s There is no more input data!\n", TAG);
					inputBuffer.astream_buf.stream_end= TRUE;
					eos = 1;
				}
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
			} else {
				printf("%s dequeue input buffer fail.\n", TAG);
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
					break;
				}
			}
		}

		if (!lastFrame) {
			if (ctx->testLog)
				printf("%s Step %d dequeue output (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
			// process output buffers
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;
			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer,
				&info, 10);
			if (ctx->testLog)
				printf("%s output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
					TAG, outputBuffer.aframe_buf.vir_ptr,
					outputBuffer.aframe_buf.phy_ptr,
					outputBuffer.aframe_buf.size, outputFp);
			if (!ret && outputFp) {
				if (ctx->testLog)
					printf("%s Step %d write output file (pid=%d, tid=%ld)\n",
						TAG, step++, getpid(), gettid());
				if (outputBuffer.aframe_buf.size > 0 && !ctx->stabilityTest)
					fwrite(outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
				if (outputBuffer.aframe_buf.frame_end) {
					printf("%s There is no more output data!\n", TAG);
					lastFrame = 1;
					break;
				}
				if (ret)
					break;
			} else {
				printf("%s dequeue output buffer fail.\n", TAG);
				if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
					|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
					break;
				}
				//break;
			}
		}
	}while(TRUE);

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	if (ctx->md5Test && inMd5Fp) {
		fseek(outputFp, 0, SEEK_END);
		bsSize = ftell(outputFp);
		fseek(outputFp, 0, SEEK_SET);
		EXPECT_GT(bsSize, 0);
		if (bsSize <= 0) {
			return;
		}
		md5Buffer = (uint8_t *)malloc(bsSize);
		EXPECT_NE(md5Buffer, nullptr);
		if (md5Buffer == NULL) {
			return;
		}
		ret = fread(md5Buffer, bsSize, 1, outputFp);
		EXPECT_EQ(ret, 1);
		if (ret <= 0) {
			printf("%s no output data read.\n", TAG);
		} else {
			md5Match = compare_md5_value(MD5_SIZE, inMd5Fp,
			md5Buffer, bsSize);
		}
	}

	if (inputFp)
		fclose(inputFp);
	if (outputFp)
		fclose(outputFp);
	if (ctx->md5Test && inMd5Fp) {
		fclose(inMd5Fp);
		free(md5Buffer);
		ASSERT_EQ(md5Match, 1);
	}
}

static void do_async_decoding(void *arg) {
	FILE *outputFp;
	FILE *inMd5Fp = NULL;
	hb_s32 ret = 0;
	int step = 0;
	int md5Match = 0;
	int bsSize = 0;
	uint8_t *md5Buffer = NULL;
	AVFormatContext* pFormatCtx = NULL;
	AVPacket avpkt = {0};
	AsyncMediaCtx asyncCtx;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	ASSERT_NE(ctx, nullptr);
	ASSERT_EQ(check_and_init_test(ctx), 0);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	char *inputMd5FileName = ctx->inputMd5FileName;

	ASSERT_EQ(context->audio_dec_params.feed_mode, MC_FEEDING_MODE_FRAME_SIZE);

	ASSERT_NE(avformat_alloc_context(), nullptr);
	ASSERT_GE(avformat_open_input(&pFormatCtx, inputFileName, NULL, NULL), (int32_t)0);
	ASSERT_GE(avformat_find_stream_info(pFormatCtx, NULL), (int32_t)0);

	av_init_packet(&avpkt);

	outputFp = fopen(outputFileName, "wb+");
	ASSERT_NE(outputFp, nullptr);

	if (ctx->md5Test) {
		if (inputMd5FileName) {
			inMd5Fp = fopen(inputMd5FileName, "rb");
		}
		ASSERT_NE(inMd5Fp, nullptr);
	}

	asyncCtx.testLog = ctx->testLog;

	if (asyncCtx.testLog)
		printf("%s Step %d initialize (pid=%d, tid=%ld) (outputFp=%s, FileFd=%p,"
			"inputFileName=%s)\n",
			TAG, step++, getpid(), gettid(), outputFileName, outputFp, inputFileName);
	ret = hb_mm_mc_initialize(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d create (pid=%d, tid=%ld)\n",TAG, step++, getpid(), gettid());

	memset(&asyncCtx, 0x00, sizeof(AsyncMediaCtx));
	asyncCtx.ctx = context;
	asyncCtx.pFormatCtx = pFormatCtx;
	asyncCtx.avpkt = &avpkt;
	asyncCtx.outputFp = outputFp;
	asyncCtx.lastStream = 0;
	asyncCtx.testLog = ctx->testLog;
	asyncCtx.duration = ctx->duration;
	if (asyncCtx.testLog)
		printf("%s Step %d register listener (pid=%d, tid=%ld)\n",
			TAG, step++, getpid(), gettid());
	media_codec_callback_t callback;
	callback.on_input_buffer_available = on_decocder_input_buffer_available;
	callback.on_output_buffer_available = on_decocder_output_buffer_available;
	callback.on_media_codec_message = on_decocder_media_codec_message;
	ret = hb_mm_mc_set_callback(context, &callback, &asyncCtx);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d configure (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
	ret = hb_mm_mc_configure(context);
	ASSERT_EQ(ret, (int32_t)0);

	if (asyncCtx.testLog)
		printf("%s Step %d start (pid=%d, tid=%ld)\n", TAG, step++, getpid(), gettid());
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ret = hb_mm_mc_start(context, &startup_params);
	EXPECT_EQ(ret, (int32_t)0);

	while(!asyncCtx.lastStream) {
		sleep(1);
	}

	ret = hb_mm_mc_stop(context);
	EXPECT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_release(context);
	EXPECT_EQ(ret, (int32_t)0);

	if (ctx->md5Test && inMd5Fp) {
		fseek(outputFp, 0, SEEK_END);
		bsSize = ftell(outputFp);
		fseek(outputFp, 0, SEEK_SET);
		md5Buffer = (uint8_t *)malloc(bsSize);
		ASSERT_NE(md5Buffer, nullptr);
		if (fread(md5Buffer, bsSize, 1, outputFp) <= 0) {
			printf("%s no output data read.\n", TAG);
		}
		md5Match = compare_md5_value(MD5_SIZE, inMd5Fp,
			md5Buffer, bsSize);
	}

	if (outputFp)
		fclose(outputFp);
	if (ctx->md5Test && inMd5Fp) {
		fclose(inMd5Fp);
		free(md5Buffer);
		ASSERT_EQ(md5Match, 1);
	}
}

static void do_sync_decoding_stream(void *args) {
	FILE *outputFp;
	FILE *inMd5Fp = NULL;
	hb_s32 ret = 0;
	int step = 0, count = 0;
	int lastStream = 0;
	Uint64 lastTime = 0;
	Uint64 curTime = 0;
	int bsSize = 0;
	int md5Match = 0;
	uint8_t *md5Buffer = NULL;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)args;
	ASSERT_NE(ctx, nullptr);
	ASSERT_EQ(check_and_init_test(ctx), 0);
	media_codec_context_t *context = ctx->context;
	char *inputFileName = ctx->inputFileName;
	char *outputFileName = ctx->outputFileName;
	char *inputMd5FileName = ctx->inputMd5FileName;

	outputFp = fopen(outputFileName, "wb+");
	EXPECT_NE(outputFp, nullptr);
	if (outputFp == NULL) {
		return;
	}
 
	if (ctx->md5Test) {
		if (inputMd5FileName) {
			inMd5Fp = fopen(inputMd5FileName, "rb");
		}
		ASSERT_NE(inMd5Fp, nullptr);
	}

	//get current time
	lastTime = osal_gettime();

	ASSERT_EQ(hb_mm_mc_initialize(context), 0);

	ASSERT_EQ(hb_mm_mc_configure(context), (int32_t)0);

	ASSERT_EQ(hb_mm_mc_start(context, NULL), (int32_t)0);

	//open file, get stream information
	AVFormatContext *pFormatCtx;
	pFormatCtx = avformat_alloc_context();
	ASSERT_NE(pFormatCtx, nullptr);
	ASSERT_GE(avformat_open_input(&pFormatCtx, inputFileName, NULL, NULL),
		(int32_t)0);
	ASSERT_GE(avformat_find_stream_info(pFormatCtx, NULL), (int32_t)0);

	AVPacket *avpkt = av_packet_alloc();
	ASSERT_NE(avpkt, nullptr);

	AVPacket *avpkt1 = av_packet_alloc();
	ASSERT_NE(avpkt1, nullptr);
	if (ctx->stabilityTest) {
		ret = av_read_frame(pFormatCtx, avpkt1);
	}
	while(TRUE) {
		if (!ret) {
			// process input buffers
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
			if (ctx->testLog)
				printf("%s input buffer viraddr %p phy addr %lx, size = %d\n",
					TAG, inputBuffer.astream_buf.vir_ptr, inputBuffer.astream_buf.phy_ptr,
					inputBuffer.astream_buf.size);

			if (!ret) {
				if (ctx->stabilityTest) {
					curTime = osal_gettime();
					if ((curTime - lastTime)/1000 < (uint32_t)ctx->duration) {
						inputBuffer.astream_buf.size = avpkt1->size;
						memcpy(inputBuffer.astream_buf.vir_ptr, avpkt1->data, inputBuffer.astream_buf.size);
						count = inputBuffer.astream_buf.size;
					} else {
						printf("%s Time up(%d) (pid=%d, tid=%ld)\n",
							TAG, ctx->duration, getpid(), gettid());
						count = 0;
					}
				} else {
					ret = av_read_frame(pFormatCtx, avpkt);
					if (ret < 0) {
						count = 0;
						inputBuffer.astream_buf.size = 0;
					} else {
						inputBuffer.astream_buf.size = avpkt->size;
						memcpy(inputBuffer.astream_buf.vir_ptr, avpkt->data, inputBuffer.astream_buf.size);
						count = inputBuffer.astream_buf.size;
					}
				}
				if (!count) {
					printf("%s There is no more input data!\n", TAG);
					inputBuffer.astream_buf.stream_end= TRUE;
					ret = 1;
				}
				ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);
			} else {
				printf("%s dequeue input buffer fail.\n", TAG);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}

		if (!lastStream) {
			// process output buffers
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;
			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer,
				&info, 3000);
			if (ctx->testLog)
				printf("%s output bufferviraddr %p phy addr %lx, size = %d, outFile = %p\n",
					TAG, outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.phy_ptr,
					outputBuffer.aframe_buf.size, outputFp);
			if (!ret && outputFp) {
				if (ctx->testLog)
					printf("%s Step %d write output file (pid=%d, tid=%ld)\n",
						TAG, step++, getpid(), gettid());
				if (!ctx->stabilityTest)
					fwrite(outputBuffer.aframe_buf.vir_ptr, outputBuffer.aframe_buf.size, 1, outputFp);
				ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
				EXPECT_EQ(ret, (int32_t)0);

				if (outputBuffer.aframe_buf.frame_end) {
					printf("%s There is no more output data!\n", TAG);
					lastStream = 1;
					break;
				}
				if (ret)
					break;
			} else {
				printf("%s dequeue output buffer fail.\n", TAG);
				if (ret != (int32_t)HB_MEDIA_ERR_WAIT_TIMEOUT) {
					break;
				}
			}
		}
		av_packet_unref(avpkt);
	}

	ASSERT_EQ(hb_mm_mc_stop(context), (int32_t)0);
	ASSERT_EQ(hb_mm_mc_release(context), (int32_t)0);
	avformat_close_input(&(pFormatCtx));
	avformat_free_context(pFormatCtx);
	av_packet_free(&avpkt);
	av_packet_free(&avpkt1);

	if (ctx->md5Test && inMd5Fp) {
		fseek(outputFp, 0, SEEK_END);
		bsSize = ftell(outputFp);
		fseek(outputFp, 0, SEEK_SET);
		EXPECT_GT(bsSize, 0);
		if (bsSize <= 0) {
			return;
		}
		md5Buffer = (uint8_t *)malloc(bsSize);
		EXPECT_NE(md5Buffer, nullptr);
		if (md5Buffer == NULL) {
			return;
		}
		ret = fread(md5Buffer, bsSize, 1, outputFp);
		EXPECT_EQ(ret, 1);
		if (ret <= 0) {
			printf("%s no output data read.\n", TAG);
		}
		md5Match = compare_md5_value(MD5_SIZE, inMd5Fp,
			md5Buffer, bsSize);
	}
	if (outputFp)
		fclose(outputFp);

	if (ctx->md5Test && inMd5Fp) {
		fclose(inMd5Fp);
		free(md5Buffer);
		ASSERT_EQ(md5Match, 1);
	}
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_8k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_8k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_8k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_8k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	 MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_16k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_16k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_22k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_22k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding( &ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding( &ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_24k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding( &ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_24k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_32k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_32k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_441k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_441k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_48k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_48k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_882k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_882k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_96k_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s32_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s32_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s32_1c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_flac_96k_2c_s32) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s32_2c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s32_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S32;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s32_2c_flac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_alaw) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c.alaw";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_alaw_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_alaw.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_mulaw) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c.mulaw";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_mulaw_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_mulaw.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_alaw_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c.alaw";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_alaw_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_alaw.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_mulaw_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c.mulaw";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_mulaw_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_mulaw.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_g726_16br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_16br.g726";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_16K;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_16br_g726.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_g726_24br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_24br.g726";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_24K;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_24br_g726.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_g726_32br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_32br.g726";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_32K;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_32br_g726.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_g726_40br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_40br.g726";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_g726_enc_config_t config;
	config.bit_rate = MC_G726_BPS_40K;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_40br_g726.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_7k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_7k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_8k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_8k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_11k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_11k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_12k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_12k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 256000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 256000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 256000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_64k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_main_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-main.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_MAIN;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_main_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_7k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_7k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_8k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 48000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_8k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_11k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_11k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_12k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_12k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_64k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ssr_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-ssr.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_SSR;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_ssr_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_7k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_7k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_8k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 48000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_8k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_11k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_11k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_12k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_12k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_64k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ltp_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-ltp.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LTP;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_ltp_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_7k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_7k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_7k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_7k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_7350;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_7k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_8k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 48000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_8k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

/*TEST_F(MediaCodecAudioTest, test_encoding_case_aac_ld) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-ld.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LD;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	do_sync_encoding(&ctx);
}*/

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_11k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_11k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_11k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_11k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_11025;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_11k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_12k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_12k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_12k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_12k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_12000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_12k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_64k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_lc_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_lc_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_16k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_22k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_24k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_32k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_441k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_48k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_64k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_882k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_1c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_1c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_he_96k_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-he.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 69000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_he_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_async) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c_async-lc.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 128000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_async_aac_lc.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	ctx.testLog = mTestLog;

	int ret;
	int handle;
	mc_audio_encode_param_t encoder;
	encoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
	encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
	encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
	encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
	ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
	printf("handle = %d\n", handle);
	ASSERT_EQ(ret, 0);

	do_async_encoding(&ctx);

	ret = hb_mm_mc_unregister_audio_encoder(handle);
	ASSERT_EQ(ret, 0);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_16k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_16k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_16k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_16000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_16k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_22k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_22k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_22k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_22050;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_22k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_24k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_24k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_24k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_24000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_24k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_32k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_32k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_32k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_32000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_32k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_441k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_441k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_441k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_44100;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_441k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_48k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_48k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_48k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_48000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_48k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_64k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_64k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_64k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_64k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_882k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_882k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_882k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_88200;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_882k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_aac_heV2_96k) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_96k_s16_2c-hev2.aac";
	char inputSuffix[MAX_FILE_PATH] = "input_96k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 40000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_96000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_HE_V2;
	config.type = MC_AAC_DATA_TYPE_LOAS;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testThreadNum = mTestThreadNum;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_96k_s16_2c_hev2_aac.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_adpcm) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c.adpcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 32000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params->channels = 1;
	mc_adpcm_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_adpcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_adpcm_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c.adpcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 64000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_adpcm_enc_config_t config;
	params->enc_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_adpcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	do_sync_encoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_g726_16br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-16br.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c_16br.g726";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_g726_dec_config_t config;
	config.bit_rate = MC_G726_BPS_16K;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_16br_g726_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_g726_24br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-24br.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c_24br.g726";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1026;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_g726_dec_config_t config;
	config.bit_rate = MC_G726_BPS_24K;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_24br_g726_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_g726_32br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-32br.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c_32br.g726";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_g726_dec_config_t config;
	config.bit_rate = MC_G726_BPS_32K;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_32br_g726_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_g726_40br) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c-40br.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c_40br.g726";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1025;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_g726_dec_config_t config;
	config.bit_rate = MC_G726_BPS_40K;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_40br_g726_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_alaw) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_alaw.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.alaw";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_alaw_dec_config_t config;
	config.channels = 1;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_alaw_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_alaw_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c_alaw.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.alaw";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_alaw_dec_config_t config;
	config.channels = 2;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_alaw_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_mulaw) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_mulaw.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.mulaw";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_mulaw_dec_config_t config;
	config.channels = 1;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_mulaw_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_mulaw_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c_mulaw.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.mulaw";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_mulaw_dec_config_t config;
	config.channels = 2;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_mulaw_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_adpcm) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_1c_adpcm.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.adpcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_adpcm_dec_config_t config;
	config.channels = 1;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_1c_adpcm_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_adpcm_2c) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_8k_s16_2c_adpcm.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_2c.adpcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_adpcm_dec_config_t config;
	config.channels = 2;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_8k_s16_2c_adpcm_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_flac) {
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_flac.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input.flac";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->packet_buf_size = 32768;
	params->packet_count = 5;
	params->frame_cache_size = 128;
	params->frame_buf_count = 5;
	mc_flac_dec_config_t config;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_flac_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding_stream(&ctx);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_aac) {
	int ret;
	int handle;
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_aac.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input.aac";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);

	mc_audio_decode_param_t decoder;
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	ASSERT_EQ(ret, 0);

	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 5;
	params->frame_buf_count = 5;
	mc_aac_dec_config_t config;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	config.channels = 1;
	config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_aac_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_sync_decoding_stream(&ctx);

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, 0);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_aac_async) {
	int ret;
	int handle;
	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "output_aac_async.pcm";
	char inputSuffix[MAX_FILE_PATH] = "input.aac";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);

	mc_audio_decode_param_t decoder;
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	ASSERT_EQ(ret, 0);

	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 5;
	params->frame_buf_count = 5;
	mc_aac_dec_config_t config;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	config.channels = 1;
	config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->dec_config = &config;
	MediaCodecTestContext ctx;
	memset(&ctx, 0x00, sizeof(ctx));
	ctx.context = &context;
	ctx.inputFileName = inputFileName;
	ctx.outputFileName = outputFileName;
	ctx.testLog = mTestLog;

	ctx.md5Test = mMd5Test;
	if (ctx.md5Test) {
		char inputMd5FileName[MAX_FILE_PATH];
		char inputMd5Suffix[MAX_FILE_PATH] = "output_aac_async_to_pcm.md5";
		ctx.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}

	do_async_decoding(&ctx);

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, 0);
}

TEST_F(MediaCodecAudioTest, test_encoding_case_multi_flac_adpcm) {
	pthread_t thread_id[2];
	void* retVal[2];

	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "multi_8k_s16_1c.flac";
	char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix);
	mc_audio_codec_enc_params_t *params1;
	media_codec_context_t context1;
	memset(&context1, 0x00, sizeof(media_codec_context_t));
	context1.codec_id = MEDIA_CODEC_ID_FLAC;
	context1.encoder = TRUE;
	params1 = &context1.audio_enc_params;
	params1->bit_rate = 16000;
	params1->frame_buf_count = 5;
	params1->packet_count = 5;
	params1->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params1->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params1->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params1->channels = 1;
	mc_flac_enc_config_t config;
	config.profile = MC_FLAC_LPC_TYPE_FIXED;
	config.compression_level = mTestCompreeLevel;
	params1->enc_config = &config;

	MediaCodecTestContext ctx1;
	memset(&ctx1, 0x00, sizeof(ctx1));
	ctx1.context = &context1;
	ctx1.inputFileName = inputFileName;
	ctx1.outputFileName = outputFileName;
	ctx1.md5Test = mMd5Test;
	char inputMd5FileName[MAX_FILE_PATH];
	if (ctx1.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = "multi_8k_s16_1c_flac.md5";
		ctx1.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	pthread_create(&thread_id[0], NULL, (void* (*)(void*))do_sync_encoding, &ctx1);

	char inputFileName2[MAX_FILE_PATH];
	char outputFileName2[MAX_FILE_PATH];
	char outputSuffix2[MAX_FILE_PATH] = "multi_8k_s16_1c.adpcm";
	char inputSuffix2[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
	snprintf(outputFileName2, MAX_FILE_PATH, "%s%s",
		mOutputPrefix, outputSuffix2);
	snprintf(inputFileName2, MAX_FILE_PATH, "%s%s",
		mInputPrefix, inputSuffix2);
	mc_audio_codec_enc_params_t *params2;
	media_codec_context_t context2;
	memset(&context2, 0x00, sizeof(media_codec_context_t));
	context2.codec_id = MEDIA_CODEC_ID_ADPCM;
	context2.encoder = TRUE;
	params2 = &context2.audio_enc_params;
	params2->bit_rate = 16000;
	params2->frame_buf_count = 5;
	params2->packet_count = 5;
	params2->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params2->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params2->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params2->channels = 1;
	mc_adpcm_enc_config_t config2;
	params2->enc_config = &config2;

	MediaCodecTestContext ctx2;
	memset(&ctx2, 0x00, sizeof(ctx2));
	ctx2.context = &context2;
	ctx2.inputFileName = inputFileName2;
	ctx2.outputFileName = outputFileName2;
	ctx2.md5Test = mMd5Test;
	char inputMd5FileName2[MAX_FILE_PATH];
	if (ctx2.md5Test) {
		char inputMd5Suffix2[MAX_FILE_PATH] = "multi_8k_s16_1c_adpcm.md5";
		ctx2.inputMd5FileName = inputMd5FileName2;
		snprintf(inputMd5FileName2, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix2);
	}
	pthread_create(&thread_id[1], NULL, (void* (*)(void*))do_sync_encoding, &ctx2);

	pthread_join(thread_id[0], &retVal[0]);
	printf("thread1 return = %ld\n", (intptr_t)retVal[0]);

	pthread_join(thread_id[1], &retVal[1]);
	printf("thread2 return = %ld\n", (intptr_t)retVal[1]);
}

TEST_F(MediaCodecAudioTest, test_decoding_case_multi_adpcm_g726) {
	pthread_t thread_id[2];
	void* retVal[2];

	char inputFileName[MAX_FILE_PATH];
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "multiadpcm_8k_s16_1c.pcm";
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_1c.adpcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputSpecPrefix, inputSuffix);
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 1;
	params->frame_buf_count = 5;
	mc_adpcm_dec_config_t config;
	config.channels = 1;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	params->dec_config = &config;

	MediaCodecTestContext ctx1;
	memset(&ctx1, 0x00, sizeof(ctx1));
	ctx1.context = &context;
	ctx1.inputFileName = inputFileName;
	ctx1.outputFileName = outputFileName;
	ctx1.md5Test = mMd5Test;
	char inputMd5FileName[MAX_FILE_PATH];
	if (ctx1.md5Test) {
		char inputMd5Suffix[MAX_FILE_PATH] = "output_multiadpcm_8k_s16_1c_to_pcm.md5";
		ctx1.inputMd5FileName = inputMd5FileName;
		snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix);
	}
	pthread_create(&thread_id[0], NULL, (void* (*)(void*))do_sync_decoding, &ctx1);

	char inputFileName2[MAX_FILE_PATH];
	char outputFileName2[MAX_FILE_PATH];
	char outputSuffix2[MAX_FILE_PATH] = "multig726_8k_s16_1c.pcm";
	char inputSuffix2[MAX_FILE_PATH] = "8k_s16_1c.g726";
	snprintf(outputFileName2, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix2);
	snprintf(inputFileName2, MAX_FILE_PATH, "%s%s",
		mInputSpecPrefix, inputSuffix2);
	mc_audio_codec_dec_params_t *params2;
	media_codec_context_t context2;
	memset(&context2, 0x00, sizeof(media_codec_context_t));
	context2.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context2.encoder = FALSE;
	params2 = &context2.audio_dec_params;
	params2->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params2->packet_buf_size = 1025;
	params2->packet_count = 5;
	params2->frame_cache_size = 1;
	params2->frame_buf_count = 5;
	mc_g726_dec_config_t config2;
	config2.bit_rate = MC_G726_BPS_40K;
	params2->dec_config = &config2;

	MediaCodecTestContext ctx2;
	memset(&ctx2, 0x00, sizeof(ctx2));
	ctx2.context = &context2;
	ctx2.inputFileName = inputFileName2;
	ctx2.outputFileName = outputFileName2;
	ctx2.md5Test = mMd5Test;
	char inputMd5FileName2[MAX_FILE_PATH];
	if (ctx2.md5Test) {
		char inputMd5Suffix2[MAX_FILE_PATH] = "output_multig726_8k_s16_1c_to_pcm.md5";
		ctx2.inputMd5FileName = inputMd5FileName2;
		snprintf(inputMd5FileName2, MAX_FILE_PATH, "%s%s",
			mMd5Prefix, inputMd5Suffix2);
	}
	pthread_create(&thread_id[1], NULL, (void* (*)(void*))do_sync_decoding, &ctx2);

	pthread_join(thread_id[0], &retVal[0]);
	printf("thread1 return = %ld\n", (intptr_t)retVal[0]);

	pthread_join(thread_id[1], &retVal[1]);
	printf("thread2 return = %ld\n", (intptr_t)retVal[1]);
}

TEST_F(MediaCodecAudioTest,
				test_encoding_decoding_case_multiProcess_flac_adpcm) {
	pid_t child;
	int status;

	child = fork();
	if (child < 0) {
		printf("%s Failed to create child process(current %d, parent %d)!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		printf( "%s In child process %d(parent %d).\n",
			TAG, getpid(), getppid());
		char inputFileName[MAX_FILE_PATH];
		char outputFileName[MAX_FILE_PATH];
		char outputSuffix[MAX_FILE_PATH] = "multiprocess_output.flac";
		char inputSuffix[MAX_FILE_PATH] = "input_8k_s16_1c.pcm";
		snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
			mOutputPrefix, outputSuffix);
		snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
			mInputPrefix, inputSuffix);
		mc_audio_codec_enc_params_t *params;
		media_codec_context_t context;
		memset(&context, 0x00, sizeof(media_codec_context_t));
		context.codec_id = MEDIA_CODEC_ID_FLAC;
		context.encoder = TRUE;
		params = &context.audio_enc_params;
		params->bit_rate = 16000;
		params->frame_buf_count = 5;
		params->packet_count = 5;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = 1;
		mc_flac_enc_config_t config;
		params->enc_config = &config;
		config.compression_level = mTestCompreeLevel;
		config.profile = MC_FLAC_LPC_TYPE_FIXED;
		MediaCodecTestContext ctx;
		memset(&ctx, 0x00, sizeof(ctx));
		ctx.context = &context;
		ctx.inputFileName = inputFileName;
		ctx.outputFileName = outputFileName;
		ctx.md5Test = mMd5Test;
		if (ctx.md5Test) {
			char inputMd5FileName[MAX_FILE_PATH];
			char inputMd5Suffix[MAX_FILE_PATH] = "multiprocess_output_pcm_to_flac.md5";
			ctx.inputMd5FileName = inputMd5FileName;
			snprintf(inputMd5FileName, MAX_FILE_PATH, "%s%s",
				mMd5Prefix, inputMd5Suffix);
		}
		do_sync_encoding(&ctx);
		exit(0);
	} else {
		printf( "%s In parent process %d(pparent %d).\n",
			TAG, getpid(), getppid());
		char inputFileName2[MAX_FILE_PATH];
		char outputFileName2[MAX_FILE_PATH];
		char outputSuffix2[MAX_FILE_PATH] = "multiprocess_output.pcm";
		char inputSuffix2[MAX_FILE_PATH] = "input_8k_s16_1c.adpcm";
		snprintf(outputFileName2, MAX_FILE_PATH, "%s%s",
			mOutputPrefix, outputSuffix2);
		snprintf(inputFileName2, MAX_FILE_PATH, "%s%s",
			mInputPrefix, inputSuffix2);
		mc_audio_codec_dec_params_t *params2;
		media_codec_context_t context2;
		memset(&context2, 0x00, sizeof(media_codec_context_t));
		context2.codec_id = MEDIA_CODEC_ID_ADPCM;
		context2.encoder = FALSE;
		params2 = &context2.audio_dec_params;
		params2->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
		params2->packet_buf_size = 1024;
		params2->packet_count = 5;
		params2->frame_cache_size = 1;
		params2->frame_buf_count = 5;
		mc_adpcm_dec_config_t config2;
		config2.channels = 1;
		config2.sample_rate = MC_AV_SAMPLE_RATE_8000;
		params2->dec_config = &config2;

		MediaCodecTestContext ctx2;
		memset(&ctx2, 0x00, sizeof(ctx2));
		ctx2.context = &context2;
		ctx2.inputFileName = inputFileName2;
		ctx2.outputFileName = outputFileName2;
		ctx2.md5Test = mMd5Test;
		if (ctx2.md5Test) {
			char inputMd5FileName2[MAX_FILE_PATH];
			char inputMd5Suffix2[MAX_FILE_PATH] = "multiprocess_output_adpcm_to_pcm.md5";
			ctx2.inputMd5FileName = inputMd5FileName2;
			snprintf(inputMd5FileName2, MAX_FILE_PATH, "%s%s",
				mMd5Prefix, inputMd5Suffix2);
		}
		do_sync_decoding(&ctx2);
		waitpid(child, &status, 0);
		printf( "%s Child process exited with status %d.\n", TAG, status);
	}
}

TEST_F(MediaCodecAudioTest, test_multi_encoding_case_stability) {
	pthread_t thread_id[MAX_INSTANCE];
	void* retVal[MAX_INSTANCE];
	media_codec_context_t context[32];
	MediaCodecTestContext ctx[MAX_INSTANCE];
	mc_audio_codec_enc_params_t *params;
	hb_s32 i = 0;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_1c.pcm";
	char outputSuffix[MAX_FILE_PATH] = "output.stream";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix);
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
		mInputSpecPrefix, inputSuffix);

	for (i = 0; i < mTestThreadNum; i++) {
		memset(&context[i], 0x00, sizeof(media_codec_context_t));
		context[i].encoder = TRUE;
		params = &context[i].audio_enc_params;
		params->bit_rate = 16000;
		params->frame_buf_count = 5;
		params->packet_count = 5;
		params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		params->sample_rate = MC_AV_SAMPLE_RATE_8000;
		params->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
		params->channels = 1;
		mc_flac_enc_config_t config1;
		mc_aac_enc_config_t config2;
		mc_adpcm_enc_config_t config3;
		mc_g726_enc_config_t config4;
		mc_alaw_enc_config_t config5;
		mc_mulaw_enc_config_t config6;
		switch (mTestCodec) {
			case 2:
				context[i].codec_id = MEDIA_CODEC_ID_FLAC;
				config1.compression_level = 5;
				config1.profile = MC_FLAC_LPC_TYPE_FIXED;
				params->enc_config = &config1;
				break;
			case 3:
				context[i].codec_id = MEDIA_CODEC_ID_AAC;
				config2.profile = MC_AAC_PROFILE_SSR;
				config2.type = MC_AAC_DATA_TYPE_ADTS;
				params->enc_config = &config2;
				break;
			case 4:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM;
				params->enc_config = &config3;
				break;
			case 5:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
				config4.bit_rate = MC_G726_BPS_16K;
				params->enc_config = &config4;
				break;
			case 6:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
				params->enc_config = &config5;
				break;
			case 7:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
				params->enc_config = &config6;
				break;
			default:
				printf("invalid codec id (%d)\n", mTestCodec);
				break;
		}

		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		ctx[i].context = &context[i];
		ctx[i].inputFileName = inputFileName;
		ctx[i].outputFileName = outputFileName;
		ctx[i].stabilityTest = 1;
		ctx[i].testLog = mTestLog;
		ctx[i].duration = mTestTime;
		ctx[i].testThreadNum = mTestThreadNum;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_encoding, &ctx[i]);
		printf("%s Start multi encoding(%ld)!\n", TAG, thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s Thread (%ld) return = %ld\n", TAG, thread_id[i],
			(intptr_t)retVal[i]);
	}
}

TEST_F(MediaCodecAudioTest, test_multi_decoding_case_stability) {
	int handle;
	int ret;
	pthread_t thread_id[MAX_INSTANCE];
	void* retVal[MAX_INSTANCE];
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context[MAX_INSTANCE];
	MediaCodecTestContext ctx[MAX_INSTANCE];
	hb_s32 i = 0;
	char outputFileName[MAX_FILE_PATH];
	char inputFileName[MAX_FILE_PATH_X4];
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_1c.";
	char outputSuffix[MAX_FILE_PATH] = "output.pcm";
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix);
	char extendName[MAX_FILE_PATH] = "";
	switch (mTestCodec) {
		case 2:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"flac");
			break;
		case 3:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"aac");
			break;
		case 4:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"adpcm");
			break;
		case 5:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"g726");
			break;
		case 6:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"alaw");
			break;
		case 7:
			snprintf(extendName, MAX_FILE_PATH, "%s",
				"mulaw");
			break;
	}
	snprintf(inputFileName, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, inputSuffix, extendName);

	if (mTestCodec == 3) {
		mc_audio_decode_param_t decoder;
		decoder.ff_type = MEDIA_CODEC_ID_AAC;
		snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
		decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
		decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
		decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
		ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
		ASSERT_EQ(ret, 0);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		context[i].encoder = FALSE;
		params = &context[i].audio_dec_params;
		params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
		params->packet_buf_size = 2048;
		params->packet_count = 5;
		params->frame_cache_size = 128;
		params->frame_buf_count = 5;
		mc_flac_dec_config_t config1;
		mc_aac_dec_config_t config2;
		mc_adpcm_dec_config_t config3;
		mc_g726_dec_config_t config4;
		mc_alaw_dec_config_t config5;
		mc_mulaw_dec_config_t config6;
		switch (mTestCodec) {
			case 2:
				context[i].codec_id = MEDIA_CODEC_ID_FLAC;
				params->dec_config = &config1;
				break;
			case 3:
				context[i].codec_id = MEDIA_CODEC_ID_AAC;
				config2.sample_rate = MC_AV_SAMPLE_RATE_8000;
				config2.channels = 1;
				config2.sample_fmt = MC_AV_SAMPLE_FMT_S16;
				params->dec_config = &config2;
				break;
			case 4:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM;
				config3.channels = 1;
				config3.sample_rate = MC_AV_SAMPLE_RATE_8000;
				params->dec_config = &config3;
				break;
			case 5:
				context[i].codec_id = MEDIA_CODEC_ID_ADPCM_G726;
				config4.bit_rate = MC_G726_BPS_16K;
				params->dec_config = &config4;
				break;
			case 6:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_ALAW;
				config5.channels = 1;
				config5.sample_rate = MC_AV_SAMPLE_RATE_8000;
				params->dec_config = &config5;
				break;
			case 7:
				context[i].codec_id = MEDIA_CODEC_ID_PCM_MULAW;
				config6.channels = 1;
				config6.sample_rate = MC_AV_SAMPLE_RATE_8000;
				params->dec_config = &config6;
				break;
			default:
				printf("invalid codec id (%d)\n", mTestCodec);
				break;
		}

		memset(&ctx[i], 0x00, sizeof(ctx[i]));
		ctx[i].inputFileName = inputFileName;
		ctx[i].outputFileName = outputFileName;
		ctx[i].stabilityTest = 1;
		ctx[i].testLog = mTestLog;
		ctx[i].duration = mTestTime;
		ctx[i].context = &context[i];
		if (mTestCodec == 2 || mTestCodec == 3) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding_stream, &ctx[i]);
		} else {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_sync_decoding, &ctx[i]);
		}
		printf("%s Start multi decoding(%ld)!\n", TAG,
			thread_id[i]);
	}

	for (i = 0; i < mTestThreadNum; i++) {
		pthread_join(thread_id[i], &retVal[i]);
		printf("%s Thread (%ld) return = %ld\n", TAG, thread_id[i],
			(intptr_t)retVal[i]);
	}

	if (mTestCodec == 3) {
		ret = hb_mm_mc_unregister_audio_decoder(handle);
		ASSERT_EQ(ret, 0);
	}
}

TEST_F(MediaCodecAudioTest, test_multi_encoding_decoding_aac_case) {
	int handle;
	int ret;
	mTestCodec = 3;

	pthread_t thread_id0;
	void* retVal0;
	mc_audio_codec_dec_params_t *params0;
	media_codec_context_t context0;
	MediaCodecTestContext ctx0;
	char outputFileName0[MAX_FILE_PATH_X4];
	char inputFileName0[MAX_FILE_PATH_X4];
	char inputSuffix0[MAX_FILE_PATH] = "8k_s16_1c.";
	char outputSuffix0[MAX_FILE_PATH] = "output.pcm";
	snprintf(outputFileName0, MAX_FILE_PATH_X4, "%s%s",
		mOutputSpecPrefix, outputSuffix0);
	char extendName[MAX_FILE_PATH];
	snprintf(extendName, MAX_FILE_PATH, "%s",
		"aac");
	snprintf(inputFileName0, MAX_FILE_PATH_X4, "%s%s%s",
		mInputSpecPrefix, inputSuffix0, extendName);

	mc_audio_decode_param_t decoder;
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	ASSERT_EQ(ret, 0);

	context0.encoder = FALSE;
	params0 = &context0.audio_dec_params;
	params0->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	params0->packet_buf_size = 2048;
	params0->packet_count = 5;
	params0->frame_cache_size = 128;
	params0->frame_buf_count = 5;
	mc_aac_dec_config_t config2;
	context0.codec_id = MEDIA_CODEC_ID_AAC;
	config2.sample_rate = MC_AV_SAMPLE_RATE_8000;
	config2.channels = 1;
	config2.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params0->dec_config = &config2;

	memset(&ctx0, 0x00, sizeof(ctx0));
	ctx0.inputFileName = inputFileName0;
	ctx0.outputFileName = outputFileName0;
	ctx0.stabilityTest = 1;
	ctx0.testLog = mTestLog;
	ctx0.duration = mTestTime;
	ctx0.context = &context0;
	pthread_create(&thread_id0, NULL, (void* (*)(void*))do_sync_decoding_stream, &ctx0);

	printf("%s Start aac decoding(%ld)!\n", TAG,
		thread_id0);

	pthread_t thread_id1;
	void* retVal1;
	media_codec_context_t context1;
	MediaCodecTestContext ctx1;
	mc_audio_codec_enc_params_t *params1;
	char outputFileName1[MAX_FILE_PATH];
	char inputFileName1[MAX_FILE_PATH];
	char inputSuffix1[MAX_FILE_PATH] = "8k_s16_1c.pcm";
	char outputSuffix1[MAX_FILE_PATH] = "output.stream";
	snprintf(outputFileName1, MAX_FILE_PATH, "%s%s",
		mOutputSpecPrefix, outputSuffix1);
	snprintf(inputFileName1, MAX_FILE_PATH, "%s%s",
		mInputSpecPrefix, inputSuffix1);

	memset(&context1, 0x00, sizeof(media_codec_context_t));
	context1.encoder = TRUE;
	params1 = &context1.audio_enc_params;
	params1->bit_rate = 16000;
	params1->frame_buf_count = 5;
	params1->packet_count = 5;
	params1->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params1->sample_rate = MC_AV_SAMPLE_RATE_8000;
	params1->channel_layout = MC_AV_CHANNEL_LAYOUT_MONO;
	params1->channels = 1;
	mc_aac_enc_config_t config21;
	context1.codec_id = MEDIA_CODEC_ID_AAC;
	config21.profile = MC_AAC_PROFILE_SSR;
	config21.type = MC_AAC_DATA_TYPE_ADTS;
	params1->enc_config = &config21;

	memset(&ctx1, 0x00, sizeof(ctx1));
	ctx1.context = &context1;
	ctx1.inputFileName = inputFileName1;
	ctx1.outputFileName = outputFileName1;
	ctx1.stabilityTest = 1;
	ctx1.testLog = mTestLog;
	ctx1.duration = mTestTime;
	ctx1.testThreadNum = mTestThreadNum;
	pthread_create(&thread_id1, NULL, (void* (*)(void*))do_sync_encoding, &ctx1);
	printf("%s Start aac encoding(%ld)!\n", TAG, thread_id1);

	pthread_join(thread_id1, &retVal1);
	printf("%s Thread (%ld) return = %ld\n", TAG, thread_id1,
		(intptr_t)retVal1);

	pthread_join(thread_id0, &retVal0);
	printf("%s Thread (%ld) return = %ld\n", TAG, thread_id0,
		(intptr_t)retVal0);

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, 0);
}

TEST_F(MediaCodecAudioTest, test_invalid_params_decoder) {
	int ret;
	int handle = 0;
	mc_audio_decode_param_t decoder;
	int handle_error;
	mc_audio_decode_param_t decoder_error;
	int handle_error2;
	mc_audio_decode_param_t decoder_error2;
	mc_audio_codec_dec_params_t *params;
	media_codec_context_t context;

	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = FALSE;
	params = &context.audio_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->packet_buf_size = 1024;
	params->packet_count = 5;
	params->frame_cache_size = 5;
	params->frame_buf_count = 5;
	mc_aac_dec_config_t config;
	config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	config.channels = 1;
	config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->dec_config = &config;

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	ret = hb_mm_mc_initialize(&context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_configure(&context);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);
	ret = hb_mm_mc_configure(&context);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	ret = hb_mm_mc_release(&context);
	ASSERT_EQ(ret, 0);

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);
	
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;

	decoder_error2.ff_type = MEDIA_CODEC_ID_OPUS;
	snprintf(decoder_error2.ff_codec_name, sizeof(decoder_error2.ff_codec_name), "opusdec");

	ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);
	ret = hb_mm_mc_register_audio_decoder(&handle_error2, &decoder_error2);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_unregister_audio_decoder(handle_error2);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_unregister_audio_decoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	decoder_error.ff_type = MEDIA_CODEC_ID_FLAC;
	snprintf(decoder_error.ff_codec_name, sizeof(decoder.ff_codec_name), "flacdec");
	ret = hb_mm_mc_register_audio_decoder(&handle_error, &decoder_error);
	ASSERT_EQ(ret, (int32_t)0);
}

TEST_F(MediaCodecAudioTest, test_invalid_params_encoder) {
	int ret;
	int handle = 0;
	mc_audio_encode_param_t encoder;
	int handle_error1;
	mc_audio_encode_param_t encoder_error1;
	int handle_error2;
	mc_audio_encode_param_t encoder_error2;
	mc_audio_codec_enc_params_t *params;
	media_codec_context_t context;

	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	params = &context.audio_enc_params;
	params->bit_rate = 16000;
	params->frame_buf_count = 5;
	params->packet_count = 5;
	params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	params->sample_rate = MC_AV_SAMPLE_RATE_64000;
	params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	params->channels = 2;
	mc_aac_enc_config_t config;
	config.profile = MC_AAC_PROFILE_LOW;
	config.type = MC_AAC_DATA_TYPE_ADTS;
	params->enc_config = &config;

	ret = hb_mm_mc_unregister_audio_encoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	ret = hb_mm_mc_initialize(&context);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_configure(&context);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);
	ret = hb_mm_mc_configure(&context);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	ret = hb_mm_mc_release(&context);
	ASSERT_EQ(ret, 0);

	ret = hb_mm_mc_unregister_audio_encoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	encoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
	encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
	encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
	encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;

	encoder_error2.ff_type = MEDIA_CODEC_ID_OPUS;
	snprintf(encoder_error2.ff_codec_name, sizeof(encoder_error2.ff_codec_name), "opusenc");

	ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED);

	ret = hb_mm_mc_register_audio_encoder(&handle_error2, &encoder_error2);
	ASSERT_EQ(ret, (int32_t)0);

	ret = hb_mm_mc_unregister_audio_encoder(handle);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_unregister_audio_encoder(handle_error2);
	ASSERT_EQ(ret, 0);
	ret = hb_mm_mc_unregister_audio_encoder(handle);
	ASSERT_EQ(ret, (int32_t)HB_MEDIA_ERR_CODEC_NOT_FOUND);

	encoder_error1.ff_type = MEDIA_CODEC_ID_FLAC;
	snprintf(encoder_error1.ff_codec_name, sizeof(encoder_error1.ff_codec_name), "flacenc");
	ret = hb_mm_mc_register_audio_encoder(&handle_error1, &encoder_error1);
	ASSERT_EQ(ret, (int32_t)0);
}

}// namespace test
}// namespace audio
}  // namespace mediaCodec
