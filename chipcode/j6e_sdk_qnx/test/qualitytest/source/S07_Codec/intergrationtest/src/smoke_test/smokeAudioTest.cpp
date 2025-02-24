#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "hb_media_error.h"
#include "hb_media_recorder.h"
#include "include/common.h"
#include "hb_media_codec.h"
extern "C"
{
#include "libswresample/swresample.h"
#include "libavutil/frame.h"
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
};

#include "tinyalsa/asoundlib.h"
#include "tinyalsa/pcm.h"
#include "include/aac.h"

#include <unistd.h>
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[SmokeAudioTest]"
#define PCM_CARD 0
#define PCM_CAPTURE_DEVICE 0
#define PCM_PLAY_DEVICE 1
#define fileTag 0

using namespace ::testing;

namespace smokeAudioTest {
namespace test {
typedef struct MediaAudioPlayBackParams {
	mc_audio_sample_format_t sample_fmt;
	mc_audio_sample_rate_t sample_rate;
	mc_audio_channel_layout_t channel_layout;
	hb_s32 channels;
} MediaAudioPlayBackParams;

typedef struct MediaRecorderTestContext {
	MediaAudioPlayBackParams *audioDecParam;
	media_codec_context_t *encCtx;
	media_codec_context_t *decCtx;
	FILE *inputFp;
	mr_audio_encoder_params_t *encParam;
	void *alsa_pcm;
	void *play_pcm;
	uint8_t *pcm_data;
	const char *audio_output_prefix;
	const char *audio_input_prefix;
	int error;
	int terminate;
	int duration;
	uint32_t fps;
	pthread_t audio_recorder_thread;
	pthread_t audio_encoder_thread;
	pthread_mutex_t pcm_data_lock;
	int encoder_thread_finished;
	int recorder_thread_finished;
	hb_bool audio_source_finished;
	pthread_t audio_decoder_thread;
	pthread_t audio_playback_thread;
	int decoder_thread_finished;
	int playback_thread_finished;
} MediaRecorderTestContext;

static int stopRecorder(MediaRecorderTestContext *mr_ctx)
{
	if (!mr_ctx || !mr_ctx->encCtx) {
			printf("%s Invalid parameters.\n", TAG);
			return -1;
	}
	return 0;
}

static int audio_recorder_init(MediaRecorderTestContext *mr_ctx) {
	int ret = 0;
	if (!mr_ctx) {
		printf("%s Invalid recorder task!\n", TAG);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		return ret;
	}

	struct pcm_config config;
	unsigned int bytes_per_frame;
	int size;

	memset (&config, 0, sizeof(config));
	config.channels = mr_ctx->encParam->channels;
	config.rate = mr_ctx->encParam->sample_rate;
	switch(mr_ctx->encParam->sample_fmt) {
	case MC_AV_SAMPLE_FMT_U8:
		config.format = PCM_FORMAT_S8;
		break;
	case MC_AV_SAMPLE_FMT_S16:
		config.format = PCM_FORMAT_S16_LE;
		break;
	case MC_AV_SAMPLE_FMT_S32:
		config.format = PCM_FORMAT_S32_LE;
		break;
	default:
		printf("%s Unsupported sample format(%d).\n",
			TAG, mr_ctx->encParam->sample_fmt);
		config.format = PCM_FORMAT_MAX;
		break;
	}
	config.period_count = 4;
	bytes_per_frame = config.channels *
						(pcm_format_to_bits(config.format) >> 3);
	config.period_size = mr_ctx->encCtx->audio_enc_params.frame_size/
							(bytes_per_frame * config.period_count);
	printf("[%s] bytes_per_frame = %d, period_size = %d\n",
		__func__, bytes_per_frame,
		config.period_size);
	config.start_threshold = 0;
	config.stop_threshold = 0;
	config.silence_threshold = 0;

	mr_ctx->alsa_pcm = (void *)pcm_open(PCM_CARD, PCM_CAPTURE_DEVICE, PCM_IN, &config);
	if (!mr_ctx->alsa_pcm || !pcm_is_ready((struct pcm *)mr_ctx->alsa_pcm)) {
		printf("%s Unable to open PCM device (%s)\n", TAG,
			pcm_get_error((struct pcm *)mr_ctx->alsa_pcm));
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	}

	size = pcm_frames_to_bytes((struct pcm *)mr_ctx->alsa_pcm,
		pcm_get_buffer_size((struct pcm *)mr_ctx->alsa_pcm));
	mr_ctx->pcm_data = (uint8_t *)malloc(size);
	if (!mr_ctx->pcm_data) {
		printf("%s Failed to allocate pcm data.\n", TAG);
		pcm_close((struct pcm *)mr_ctx->alsa_pcm);
		return -1;
	}
	memset(mr_ctx->pcm_data, 0x00, sizeof(uint8_t));
	pthread_mutex_init(&mr_ctx->pcm_data_lock, NULL);
	return ret;
}

int startRecorder(MediaRecorderTestContext *mr_ctx) {
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "smoke_test.aac";
	int mc_ret = 0;
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mr_ctx->audio_output_prefix, outputSuffix);

	// setup audio pcm context
	mr_audio_encoder_params_t audio_enc;
	memset(&audio_enc, 0x00, sizeof(mr_audio_encoder_params_t));
	audio_enc.bit_rate = 48000;
	audio_enc.channels = 2;
	audio_enc.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	audio_enc.sample_rate = MC_AV_SAMPLE_RATE_16000;
	audio_enc.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	mr_ctx->encParam = &audio_enc;

	// setup audio encoder context
	media_codec_context_t *acodec_ctx;
	mc_audio_codec_enc_params_t *enc_params;
	if (!mr_ctx || !mr_ctx->encCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}
	acodec_ctx = mr_ctx->encCtx;
	enc_params = &acodec_ctx->audio_enc_params;
	mc_aac_enc_config_t config1;
	mc_flac_enc_config_t config2;
	int audioType = 0;
	if (audioType) {
		acodec_ctx->codec_id = MEDIA_CODEC_ID_FLAC;
		config2.profile = MC_FLAC_LPC_TYPE_FIXED;
		config2.compression_level = 5;
		enc_params->enc_config = &config2;
		acodec_ctx->encoder = 1;
		enc_params->bit_rate = 16000;
		enc_params->frame_buf_count = 5;
		enc_params->packet_count = 5;
		enc_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		enc_params->sample_rate = MC_AV_SAMPLE_RATE_16000;
		enc_params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
		enc_params->channels = 2;
		mr_ctx->terminate = 0;
	} else {
		acodec_ctx->codec_id = MEDIA_CODEC_ID_AAC;
		config1.profile = MC_AAC_PROFILE_LOW;
		config1.type = MC_AAC_DATA_TYPE_ADTS;
		enc_params->enc_config = &config1;
		acodec_ctx->encoder = 1;
		enc_params->bit_rate = 16000;
		enc_params->frame_buf_count = 5;
		enc_params->packet_count = 5;
		enc_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
		enc_params->sample_rate = MC_AV_SAMPLE_RATE_16000;
		enc_params->channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
		enc_params->channels = 2;
		mr_ctx->terminate = 0;
	}

	int handle;
	if (acodec_ctx->codec_id == MEDIA_CODEC_ID_AAC) {
		mc_audio_encode_param_t encoder;
		encoder.ff_type = MEDIA_CODEC_ID_AAC;
		snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "aacenc");
		encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
		encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
		encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
		mc_ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
		if (mc_ret) {
			printf("register encoder(%s) failed\n", encoder.ff_codec_name);
			return -1;
		}
	}

	mc_ret = hb_mm_mc_initialize(acodec_ctx);
	if (mc_ret) {
		printf("%s failed to initialize.\n", TAG);
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	mc_ret = hb_mm_mc_configure(acodec_ctx);
	if (mc_ret) {
		printf("%s failed to configure.\n", TAG);
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}
	mc_ret = audio_recorder_init(mr_ctx);
	if (mc_ret < 0) {
		printf("%s open pcm Device failed.\n", TAG);
		return -1;
	}

	printf("%s Success to start audio recorder.\n", TAG);
	return 0;
}

static int stopEncoder(MediaRecorderTestContext *mr_ctx) {
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx && !mr_ctx->encCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}
	if (mr_ctx->audio_encoder_thread) {
		if ((ret = pthread_join(mr_ctx->audio_encoder_thread, &status)) == 0) {
			mr_ctx->audio_encoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	ret = hb_mm_mc_stop(mr_ctx->encCtx);
	ret = hb_mm_mc_release(mr_ctx->encCtx);
	if (mr_ctx->pcm_data)
		free(mr_ctx->pcm_data);
	printf("%s Success to stop audio encoder.\n", TAG);

	return ret;
}

static hb_s32 read_audio_frame(MediaRecorderTestContext *ctx) {
	hb_s32 ret = 0;
	media_codec_context_t *acodec_ctx;
	if (!ctx || !ctx->encCtx) {
		printf("%s Failed to read audio frame.\n", TAG);
		return -1;
	}

	acodec_ctx = ctx->encCtx;
	media_codec_buffer_t inputBuffer;
	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(acodec_ctx, &inputBuffer, -1);
	printf("%s [%s] inputBuffer bufferviraddr %p phy addr %x, size = %d\n",
			TAG, __func__, inputBuffer.aframe_buf.vir_ptr,
			inputBuffer.aframe_buf.phy_ptr,
			inputBuffer.aframe_buf.size);
	//usleep(1000);
	if (!ret) {
		pthread_mutex_lock(&ctx->pcm_data_lock);
		int frames_read =
			pcm_readi((struct pcm *)ctx->alsa_pcm, ctx->pcm_data,
				pcm_get_buffer_size((struct pcm *)ctx->alsa_pcm));
		memcpy(inputBuffer.aframe_buf.vir_ptr, ctx->pcm_data,
			frames_read * pcm_frames_to_bytes((struct pcm *)ctx->alsa_pcm, 1));
		/*
		* read frame from file
		int frames_read = fread(inputBuffer.aframe_buf.vir_ptr, 1,
			inputBuffer.aframe_buf.size, ctx->inputFp);
		*/
		if ((frames_read * pcm_frames_to_bytes((struct pcm *)ctx->alsa_pcm, 1)) < (unsigned int)inputBuffer.aframe_buf.size) {
			printf("%s There is no more input data!\n", TAG);
			inputBuffer.aframe_buf.size = 0;
			inputBuffer.aframe_buf.frame_end = TRUE;
			ctx->audio_source_finished = TRUE;
		}
		pthread_mutex_unlock(&ctx->pcm_data_lock);
		ret = hb_mm_mc_queue_input_buffer(acodec_ctx, &inputBuffer, -1);
		if (ret) {
			printf("%s Failed to queue audio input frame buffer: 0x%x.\n",
				TAG, ret);
			return -1;
		}
	} else {
		printf("%s Failed to dequeue audio input frame buffer: 0x%x.\n",
				TAG, ret);
		return -1;
	}

	return ret;
}

static void *audio_encoder_thread(void *arg) {
	hb_s32 ret = 0;
	int m = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}
	
	char inputFileName[MAX_FILE_PATH];
	char inputSuffix[MAX_FILE_PATH] = "8k_s16_2c.pcm";
	snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
			ctx->audio_input_prefix, inputSuffix);
	ctx->inputFp = fopen(inputFileName, "rb");
	if (!ctx->inputFp) {
		printf("open inputFp failed\n");
	}

	while (!ret && !ctx->encoder_thread_finished) {
		ret = read_audio_frame(ctx);
		if (ret) {
			ctx->error = 1;
			break;
		}
		usleep(1000);
		m++;
		if (m > 500) {
			break;
		}
	}

	if (ctx->inputFp)
		fclose(ctx->inputFp);
	printf("%s Exit %s(ret=%d, stopping=%d, audio finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate,
		ctx->encoder_thread_finished);
	return NULL;
}

static int write_to_file(MediaRecorderTestContext *mr_ctx) {
	hb_s32 ret = 0;
	media_codec_context_t *acodec;
	if (!mr_ctx || !mr_ctx->encCtx) {
		printf("%s Invalid argument!\n", TAG);
		return -1;
	}
	acodec = mr_ctx->encCtx;
	FILE *outputFp;
 	char outputFileNmae[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "smoke_test.aac";
	snprintf(outputFileNmae, MAX_FILE_PATH, "%s%s",
			mr_ctx->audio_input_prefix, outputSuffix);
	outputFp = fopen(outputFileNmae, "wb");
	int m = 0;
	while (!ret && !mr_ctx->encoder_thread_finished) {
		media_codec_buffer_t outputBuffer;
		memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_output_buffer(acodec, &outputBuffer,
			NULL, -1);
		printf("%s output bufferviraddr %p phy addr %x, size = %d, outFile = %p\n",
			TAG, outputBuffer.astream_buf.vir_ptr,
			outputBuffer.astream_buf.phy_ptr,
			outputBuffer.astream_buf.size, outputFp);
		if (!ret && outputFp) {
			if (outputBuffer.astream_buf.size > 0)
				fwrite(outputBuffer.astream_buf.vir_ptr, outputBuffer.astream_buf.size, 1, outputFp);
			ret = hb_mm_mc_queue_output_buffer(acodec, &outputBuffer, -1);
			if (ret) {
				printf("%s queue output buffer fail: 0x%x.\n", TAG, ret);
				return -1;
			}
		} else {
			printf("%s dequeue output buffer fail: 0x%x.\n", TAG, ret);
			if (ret == (hb_s32)HB_MEDIA_ERR_UNKNOWN
				|| ret == (int32_t)HB_MEDIA_ERR_OPERATION_NOT_ALLOWED) {
				return -1;
			}
		}
		m++;
		if (m >= 500) {
			printf("%s exit\n", __func__);
			break;
		}
	}

	return 0;
}

static int startEncoder(MediaRecorderTestContext *mr_ctx) {
	int mc_ret;
	int thread_ret = 0;
	media_codec_context_t *acodec_ctx;
	if (!mr_ctx || !mr_ctx->encCtx) {
		printf("Invalid parameter\n");
		return -1;
	}
	acodec_ctx = mr_ctx->encCtx;

	mc_ret = hb_mm_mc_start(acodec_ctx, NULL);
	if (mc_ret) {
		printf("%s failed to start.\n", TAG);
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	if ((thread_ret =
		pthread_create(&mr_ctx->audio_encoder_thread, NULL,
			audio_encoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(acodec_ctx);
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	if (fileTag) {
		write_to_file(mr_ctx);
	}
	printf("%s Success to start audio encoder.\n", TAG);
	return 0;
}

static int stopDecoder(MediaRecorderTestContext *mr_ctx) {
	hb_s32 ret = 0;
	void *status;
	if (!mr_ctx && !mr_ctx->decCtx) {
		printf("%s Invalid recorder task!\n", TAG);
		return -1;
	}

	if (mr_ctx->audio_decoder_thread) {
		if ((ret = pthread_join(mr_ctx->audio_decoder_thread, &status)) == 0) {
			mr_ctx->audio_decoder_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	hb_mm_mc_stop(mr_ctx->decCtx);
	ret = hb_mm_mc_release(mr_ctx->decCtx);
	return ret;
}

static int read_audio_stream(MediaRecorderTestContext *ctx) {
	int ret = 0;
	media_codec_context_t *decCtx;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return -1;
	}

	decCtx = ctx->decCtx;

	media_codec_buffer_t streamBuffer;
	memset(&streamBuffer, 0x00, sizeof(media_codec_buffer_t));
	media_codec_output_buffer_info_t info;
	memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
	ret = hb_mm_mc_dequeue_output_buffer(ctx->encCtx, &streamBuffer,
		&info, -1);
	printf("%s streamBuffer bufferviraddr %p phy addr %x, size = %d\n",
			TAG, streamBuffer.astream_buf.vir_ptr,
			streamBuffer.astream_buf.phy_ptr,
			streamBuffer.astream_buf.size);
	//usleep(1000);
	if (!ret) {
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, -1);
		printf("%s inputBuffer bufferviraddr %p phy addr %x, size = %d\n",
			TAG, inputBuffer.astream_buf.vir_ptr,
			inputBuffer.astream_buf.phy_ptr,
			inputBuffer.astream_buf.size);
		if (ret) {
			printf("%s Failed to dequeue audio input stream: 0x%x.\n",
				TAG, ret);
		}

		inputBuffer.astream_buf.size = streamBuffer.astream_buf.size;
		memcpy(inputBuffer.astream_buf.vir_ptr,
			streamBuffer.astream_buf.vir_ptr, inputBuffer.astream_buf.size);
		
		ret = hb_mm_mc_queue_output_buffer(ctx->encCtx, &streamBuffer, -1);
		if (ret) {
			printf("%s Failed to queue audio output stream: %d.\n",
				TAG, ret);
		}

		if (streamBuffer.astream_buf.stream_end) {
			printf("%s There is no more input data!\n", TAG);
			inputBuffer.aframe_buf.frame_end = 1;
			ctx->decoder_thread_finished = 1;
		}

		ret = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, -1);
		if (ret) {
			printf("%s Failed to queue audio input stream buffer: 0x%x.\n",
				TAG, ret);
		}
	} else {
		printf("%s dequeue output stream buffer fail: 0x%x.\n", TAG, ret);
	}

	return ret;
}

static void *audio_decoder_thread(void *arg) {
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	int m = 0;
	if (!fileTag) {
		while (!ret && !ctx->decoder_thread_finished) {
			ret = read_audio_stream(ctx);
			if (ret) {
				ctx->error = 1;
				break;
			}
			m++;
			if (m >= 500)
				break;
			usleep(1000);
		}
 	} else {
		media_codec_context_t *decCtx;
		decCtx = ctx->decCtx;

		char inputFileName[MAX_FILE_PATH];
		char inputSuffix[MAX_FILE_PATH] = "smoke_test.aac";
		snprintf(inputFileName, MAX_FILE_PATH, "%s%s",
				ctx->audio_input_prefix, inputSuffix);
		
		//open file, get stream information
		AVFormatContext *pFormatCtx = avformat_alloc_context();
		if (!pFormatCtx) {
			avformat_free_context(pFormatCtx);
			return NULL;
		}
		if (avformat_open_input(&pFormatCtx, inputFileName, NULL, NULL) != 0) {
			printf("Could not open input stream\n");
			avformat_close_input(&(pFormatCtx));
		}

		if (avformat_find_stream_info(pFormatCtx, NULL) < 0) {
			printf("Could not find stream info\n");
		}

		AVPacket *avpkt = av_packet_alloc();
		if (NULL == avpkt) {
			av_packet_unref(avpkt);
			avformat_close_input(&(pFormatCtx));
			return NULL;
		}

		while (!ret && !ctx->decoder_thread_finished && av_read_frame(pFormatCtx, avpkt) >= 0) {
			// process input buffers
			media_codec_buffer_t inputBuffer;
			memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
			ret = hb_mm_mc_dequeue_input_buffer(decCtx, &inputBuffer, 3000);
			printf("%s input buffer viraddr %p phy addr %x, size = %d\n",
				TAG, inputBuffer.astream_buf.vir_ptr, inputBuffer.astream_buf.phy_ptr,
				inputBuffer.astream_buf.size);

			if (!ret) {
				inputBuffer.astream_buf.size = avpkt->size;
				memcpy(inputBuffer.astream_buf.vir_ptr, avpkt->data, inputBuffer.astream_buf.size);
				int count = inputBuffer.astream_buf.size;
				if (!count) {
					printf("%s There is no more input data!\n", TAG);
					inputBuffer.astream_buf.stream_end= TRUE;
				}
				ret = hb_mm_mc_queue_input_buffer(decCtx, &inputBuffer, 100);
			} else {
				printf("%s dequeue input buffer fail.\n", TAG);
			}

			if (ret) {
				ctx->error = 1;
				break;
			}
			usleep(1000);
		}
	}

	printf("%s Exit %s(ret=%d, stopping=%d, audio finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate,
		ctx->decoder_thread_finished);
	return NULL;
}

static int startDecoder(MediaRecorderTestContext *mr_ctx) {
	hb_s32 mc_ret = 0, thread_ret = 0;
	media_codec_context_t *acodec_ctx;
	mc_audio_codec_dec_params_t *dec_params;

	if (!mr_ctx || !mr_ctx->decCtx) {
		printf("%s Invalid parameters.\n", TAG);
		return -1;
	}
	acodec_ctx = mr_ctx->decCtx;
	dec_params = &acodec_ctx->audio_dec_params;
	mc_aac_dec_config_t config1;
	mc_flac_dec_config_t config2;
	int audioType = 0;
	if (audioType) {
	   	acodec_ctx->codec_id = MEDIA_CODEC_ID_FLAC;
		acodec_ctx->encoder = 0;
		dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		dec_params->packet_buf_size = 1024;
		dec_params->packet_count = 5;
		dec_params->frame_cache_size = 32;
		dec_params->frame_buf_count = 5;
		config2.channels = 2;
		config2.sample_rate = MC_AV_SAMPLE_RATE_48000;
		config2.sample_fmt = MC_AV_SAMPLE_FMT_S16;
		dec_params->dec_config = &config2;
	} else {
		acodec_ctx->codec_id = MEDIA_CODEC_ID_AAC;
		acodec_ctx->encoder = 0;
		dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
		dec_params->packet_buf_size = 1024;
		dec_params->packet_count = 5;
		dec_params->frame_cache_size = 32;
		dec_params->frame_buf_count = 5;
		config1.channels = 2;
		config1.sample_rate = MC_AV_SAMPLE_RATE_48000;
		config1.sample_fmt = MC_AV_SAMPLE_FMT_S16;
		dec_params->dec_config = &config1;
	}

	int handle;
	mc_audio_decode_param_t decoder;
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	mc_ret = hb_mm_mc_register_audio_decoder(&handle, &decoder);
	if (mc_ret) {
		printf("register decoder(%s) failed\n", decoder.ff_codec_name);
		return -1;
	}

	// initialize media codec
	mc_ret = hb_mm_mc_initialize(acodec_ctx);
	if (mc_ret) {
		return -1;
	}

	mc_ret = hb_mm_mc_configure(acodec_ctx);
	if (mc_ret) {
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	mc_ret = hb_mm_mc_start(acodec_ctx, NULL);
	if (mc_ret) {
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	if ((thread_ret =
		pthread_create(&mr_ctx->audio_decoder_thread, NULL,
			audio_decoder_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(acodec_ctx);
		hb_mm_mc_release(acodec_ctx);
		return -1;
	}

	return 0;
}

static int stopPlayBack(MediaRecorderTestContext *mr_ctx)
{
	int ret;
	void *status;
	if (!mr_ctx) {
			printf("%s Invalid parameters.\n", TAG);
			return -1;
	}
	
	if (mr_ctx->audio_playback_thread) {
		if ((ret = pthread_join(mr_ctx->audio_playback_thread, &status)) == 0) {
			mr_ctx->audio_playback_thread = 0;
		} else {
			printf("%s Failed to pthread_join ret(%d)\n", TAG, ret);
		}
	}

	return ret;
}

static int audio_decoder_init(MediaRecorderTestContext *mr_ctx) {
	int ret = 0;
	if (!mr_ctx) {
		printf("%s Invalid recorder task!\n", TAG);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		return ret;
	}

	struct pcm_config config;
	unsigned int bytes_per_frame;
	memset (&config, 0, sizeof(config));
	config.channels = mr_ctx->audioDecParam->channels;
	config.rate = mr_ctx->audioDecParam->sample_rate;
	switch(mr_ctx->audioDecParam->sample_fmt) {
	case MC_AV_SAMPLE_FMT_U8:
		config.format = PCM_FORMAT_S8;
		break;
	case MC_AV_SAMPLE_FMT_S16:
		config.format = PCM_FORMAT_S16_LE;
		break;
	case MC_AV_SAMPLE_FMT_S32:
		config.format = PCM_FORMAT_S32_LE;
		break;
	default:
		printf("%s Unsupported sample format(%d).\n",
			TAG, mr_ctx->encParam->sample_fmt);
		config.format = PCM_FORMAT_MAX;
		break;
	}
	config.period_count = 2;
	bytes_per_frame = config.channels *
		(pcm_format_to_bits(config.format) >> 3);
	config.period_size = 1024;
	//mr_ctx->decCtx->audio_dec_params.internal_frame_size/(config.period_count);
	printf("period_size = %d, bytes_per_frame = %d\n", config.period_size,
		bytes_per_frame);
	config.start_threshold = 0;
	config.stop_threshold = 0;
	config.silence_threshold = 0;

	mr_ctx->play_pcm = (void *)pcm_open(PCM_CARD, PCM_PLAY_DEVICE, PCM_OUT, &config);
	if (!mr_ctx->play_pcm || !pcm_is_ready((struct pcm *)mr_ctx->play_pcm)) {
		printf("%s Unable to open PCM device (%s)\n", TAG,
			pcm_get_error((struct pcm *)mr_ctx->play_pcm));
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
	}

	return ret;
}

static int read_pcm_data(MediaRecorderTestContext *ctx) {
	int ret = 0;
	int num_read;
	if (!ctx || !ctx->play_pcm || !ctx->decCtx) {
		printf("%s Invalid playback task!\n", TAG);
		ret = HB_MEDIA_ERR_INVALID_PARAMS;
		return ret;
	}
	if (!ret) {
		media_codec_buffer_t outputBuffer;
		media_codec_output_buffer_info_t info;
		memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
		memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
		ret = hb_mm_mc_dequeue_output_buffer(ctx->decCtx, &outputBuffer,
			&info, -1);
		printf("%s outputBuffer bufferviraddr %p phy addr %x, size = %d\n",
			TAG, outputBuffer.aframe_buf.vir_ptr,
			outputBuffer.aframe_buf.phy_ptr,
			outputBuffer.aframe_buf.size);
		//usleep(1000);
		if (!ret) {
			num_read = pcm_writei((struct pcm *)ctx->play_pcm, outputBuffer.aframe_buf.vir_ptr,
				pcm_bytes_to_frames((struct pcm *)ctx->play_pcm, outputBuffer.aframe_buf.size));
			outputBuffer.aframe_buf.size = num_read;
			if (num_read < 0) {
				printf("%s error playing pcm data.\n", TAG);
				return -1;
			}

			ret = hb_mm_mc_queue_output_buffer(ctx->decCtx, &outputBuffer, -1);
			if (ret) {
				printf("%s Failed to queue audio output buffer: 0x%x.\n",
					TAG, ret);
				return ret;
			}
		} else {
			printf("%s  dequeue output buffer fail: 0x%x.\n",
				TAG, ret);
			return -1;
		}
	}

	return ret;
}

static void *audio_playback_thread(void *arg) {
	hb_s32 ret = 0;
	MediaRecorderTestContext *ctx = (MediaRecorderTestContext *)arg;
	if (!ctx) {
		printf("%s Invalid argument!\n", TAG);
		return NULL;
	}

	int m = 0;
	while (!ret && !ctx->playback_thread_finished) {
		ret = read_pcm_data(ctx);
		if (ret) {
			ctx->error = 1;
			break;
		}
		m++;
		if (m >= 500)
			break;
		usleep(1000);
	}

	printf("%s Exit %s(ret=%d, stopping=%d, audio finished=%d)!\n",
		TAG, __FUNCTION__, ret, ctx->terminate,
		ctx->playback_thread_finished);
	return NULL;

}

static int startPlayBack(MediaRecorderTestContext *mr_ctx) {
	char outputFileName[MAX_FILE_PATH];
	char outputSuffix[MAX_FILE_PATH] = "smoke_test.aac";
	int ret = 0;
	int thread_ret = 0;
	snprintf(outputFileName, MAX_FILE_PATH, "%s%s",
		mr_ctx->audio_output_prefix, outputSuffix);

	// setup audio pcm context
	MediaAudioPlayBackParams audio_dec;
	memset(&audio_dec, 0x00, sizeof(MediaAudioPlayBackParams));
	audio_dec.channels = 2;
	audio_dec.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_dec.sample_rate = MC_AV_SAMPLE_RATE_48000;
	audio_dec.channel_layout = MC_AV_CHANNEL_LAYOUT_STEREO;
	mr_ctx->audioDecParam = &audio_dec;

	ret = audio_decoder_init(mr_ctx);
	if (ret < 0) {
		printf("%s open pcm Device failed.\n", TAG);
		return -1;
	}

	if ((thread_ret =
		pthread_create(&mr_ctx->audio_playback_thread, NULL,
			audio_playback_thread, mr_ctx)) != 0) {
		printf("%s Failed to pthread_create ret(%d)\n", TAG, thread_ret);
		hb_mm_mc_stop(mr_ctx->decCtx);
		hb_mm_mc_release(mr_ctx->decCtx);
		return -1;
	}
	printf("%s Success to start audio playback.\n", TAG);
	return 0;
}

class SmokeAudioTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup SmokeTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down SmokeTest test case"<<std::endl;
}

virtual void SetUp() {
	mOutputPrefix = G_OUTPUT_PREFIX;
	mAudioOutputSpecPrefix = G_AUDIO_OUTPUT_SPEC_PREFIX;
	mAudioInputSpecPrefix = G_AUDIO_INPUT_SPEC_PREFIX;
	memset(&mMRTestCtx, 0x00, sizeof(MediaRecorderTestContext));
	mTestTime = mGlobalTestTime;
}

virtual void TearDown()
{
}

public:
	uint32_t mCoreIdx;
	const char *mOutputPrefix;
	const char *mInputPrefix;
	const char *mAudioOutputSpecPrefix;
	const char *mAudioInputSpecPrefix;

	media_codec_context_t mEncCtx;
	media_codec_context_t mDecCtx;
	MediaRecorderTestContext mMRTestCtx;

	int32_t mTestTime;
};

TEST_F(SmokeAudioTest, test_AIO_AENC) {

	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.audio_input_prefix = mAudioInputSpecPrefix;
	mMRTestCtx.audio_output_prefix = mAudioOutputSpecPrefix;
	mMRTestCtx.duration = mTestTime*1000;
	mMRTestCtx.encCtx = &mEncCtx;

	if (startRecorder(&mMRTestCtx) < 0) {
		printf("%s Failed to start recorder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mTestTime);
		mMRTestCtx.terminate = 1;
	}
	if (mMRTestCtx.encCtx && stopEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop encoder.\n", TAG);
		mMRTestCtx.error = 1;
	} 
	if (stopRecorder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop recorder.\n", TAG);
		mMRTestCtx.error = 1;
	}
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeAudioTest, test_ADEC_AOUT) {

	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.audio_input_prefix = mAudioInputSpecPrefix;
	mMRTestCtx.audio_output_prefix = mAudioOutputSpecPrefix;
	mMRTestCtx.duration = mTestTime*1000;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.decCtx = &mDecCtx;

	if (startDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startPlayBack(&mMRTestCtx) < 0) {
		printf("%s Failed to start playback.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mTestTime);
		mMRTestCtx.terminate = 1;
	}

	if (stopPlayBack(&mMRTestCtx) < 0) {
		printf("%s Failed to stop playback.\n", TAG);
		mMRTestCtx.error = 1;
	}
	if (stopDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop decoder.\n", TAG);
		mMRTestCtx.error = 1;
	}
	ASSERT_EQ(mMRTestCtx.error, 0);
}

TEST_F(SmokeAudioTest, test_AIO_AENC_ADEC_AOUT) {

	mMRTestCtx.terminate = 0;
	mMRTestCtx.error = 0;
	mMRTestCtx.audio_input_prefix = mAudioInputSpecPrefix;
	mMRTestCtx.audio_output_prefix = mAudioOutputSpecPrefix;
	mMRTestCtx.duration = mTestTime*1000;
	mMRTestCtx.encCtx = &mEncCtx;
	mMRTestCtx.decCtx = &mDecCtx;

	if (startRecorder(&mMRTestCtx) < 0) {
		printf("%s Failed to start recorder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startEncoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start encoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startDecoder(&mMRTestCtx) < 0) {
		printf("%s Failed to start decoder.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	} else if (startPlayBack(&mMRTestCtx) < 0) {
		printf("%s Failed to start playback.\n", TAG);
		mMRTestCtx.error = 1;
		mMRTestCtx.terminate = 1;
	}

	while (mMRTestCtx.terminate != 1) {
		sleep(mTestTime);
		mMRTestCtx.terminate = 1;
	}

   	if (stopPlayBack(&mMRTestCtx) < 0) {
   		printf("%s Failed to stop playback.\n", TAG);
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
	if (stopRecorder(&mMRTestCtx) < 0) {
		printf("%s Failed to stop recorder.\n", TAG);
		mMRTestCtx.error = 1;
	}
	
	ASSERT_EQ(mMRTestCtx.error, 0);
}

}  // namespace test
}  // namespace SmokeTest
