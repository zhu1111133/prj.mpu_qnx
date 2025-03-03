/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_H265_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <sys/mman.h>
#include "common.h"

#define TAG "[COMMON]"

using namespace ::testing;

mc_video_codec_enc_params_t* params;
mc_video_codec_dec_params_t* dec_params;
media_codec_context_t context;
mc_audio_codec_enc_params_t* audio_params;
mc_audio_codec_dec_params_t* dec_audio_params;
mc_flac_enc_config_t audio_flac_config;
mc_aac_enc_config_t audio_aac_config;
mc_g726_enc_config_t audio_g726_config;
mc_alaw_dec_config_t dec_audio_alaw_config;
mc_aac_dec_config_t dec_audio_aac_config;
mc_mulaw_dec_config_t dec_audio_mulaw_config;
mc_g726_dec_config_t dec_audio_g726_config;
mc_adpcm_dec_config_t dec_audio_adpcm_config;
int handle;

int allocate_ion_mem(int fd, ion_buffer_t *vb)
{
	int ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
							HB_MEM_USAGE_PRIV_HEAP_DMA;
	hb_mem_common_buf_t com_buf = {0, };

	if (fd <= 0 || !vb) {
		printf("%s Invalid ion handle(%d) or buffer handle(%p).\n",
			TAG, fd, vb);
		return -1;
	}

	ret = hb_mem_alloc_com_buf(vb->size, hbmem_flags, &com_buf);
	if (ret != 0) {
		printf("%s Failed to allocate ion memory.(%d)\n",
			TAG, ret);
		return -1;
	}

	vb->fd = com_buf.fd;
	vb->handle = 0;
	vb->phys_addr = com_buf.phys_addr;
	vb->virt_addr = (uint64_t)com_buf.virt_addr;

	return ret;
}

int release_ion_mem(int fd, ion_buffer_t *vb)
{
	int32_t ret;

	if (fd <= 0 || !vb) {
		printf("%s Invalid ion handle(%d) or buffer handle(%p).\n",
			TAG, fd, vb);
		return -1;
	}

	ret = hb_mem_free_buf(vb->fd);

	return ret;
}

uint64_t osal_gettime(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec*1000 + tp.tv_nsec/1000000);
}


void on_encoder_input_buffer_available_api(hb_ptr userdata, media_codec_buffer_t* inputBuffer) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	EXPECT_NE(asyncCtx, nullptr);
	EXPECT_NE(asyncCtx->ctx, nullptr);
	EXPECT_NE(asyncCtx->fb, nullptr);
	EXPECT_NE(inputBuffer, nullptr);

	test_debug(TAG, "input buffer viraddr %p phy addr %lx, size = %d\n",
		inputBuffer->vframe_buf.vir_ptr[0], inputBuffer->vframe_buf.phy_ptr[0],
		inputBuffer->vframe_buf.size);

	test_debug(TAG, "Step %d feed input (pid=%d, tid=%ld)\n",
		step++, getpid(), gettid());
	memset(&asyncCtx->fb, 0x00, sizeof(hb_u32));
	memcpy(asyncCtx->fb, inputBuffer->vframe_buf.phy_ptr, inputBuffer->vframe_buf.size);
}
void on_encoder_output_buffer_available_api(hb_ptr userdata, media_codec_buffer_t* outputBuffer, media_codec_output_buffer_info_t* extraInfo) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	int step = 0;
	EXPECT_NE(asyncCtx, nullptr);
	EXPECT_NE(asyncCtx->ctx, nullptr);
	EXPECT_NE(asyncCtx->fb, nullptr);
	EXPECT_NE(asyncCtx->outFile, nullptr);
	EXPECT_NE(outputBuffer, nullptr);
	EXPECT_NE(extraInfo, nullptr);

	mc_h264_h265_output_stream_info_t info = extraInfo->video_stream_info;  //mc_h264_h265_output_stream_info_t结构体名字会修改吗？

	test_debug(TAG, "output bufferviraddr %p phy addr %lx, size = %d, outFile = %p, info=%p\n",
		outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.phy_ptr,
		outputBuffer->vstream_buf.size, asyncCtx->outFile, &info);
	test_debug(TAG, "Step %d write output file (pid=%d, tid=%ld)\n",
		step++, getpid(), gettid());

	fwrite(outputBuffer->vstream_buf.vir_ptr, outputBuffer->vstream_buf.size, 1, asyncCtx->outFile);

	if (outputBuffer->vstream_buf.stream_end) {
		test_debug(TAG, "%s There is no more output data!\n", TAG);
		asyncCtx->lastStream = 1;
	}
}

void on_encoder_media_codec_message(hb_ptr userdata, hb_s32 error) {
	AsyncMediaCtx* asyncCtx = (AsyncMediaCtx*)userdata;
	ASSERT_NE(asyncCtx, nullptr);
	ASSERT_NE(asyncCtx->ctx, nullptr);
	if (error) {
		asyncCtx->lastStream = 1;
		test_err(TAG, "ERROR happened!\n");
	}
}

void do_sync_encoding_api(void *arg) {
	int ret = 0;
	MediaCodecTestContext* ctx = (MediaCodecTestContext*)arg;
	ASSERT_NE(ctx, nullptr);
	media_codec_context_t *context = ctx->context;
	ASSERT_NE(context, nullptr);
	FILE* inFile;
	// int bsSize;
	char* inputFileName = ctx->inputFileName;
	ASSERT_NE(inputFileName, nullptr);

	inFile = fopen(inputFileName, "rb");
	ASSERT_NE(inFile, nullptr);
	ASSERT_EQ(hb_mm_mc_initialize(context), 0);
	ASSERT_EQ(hb_mm_mc_configure(context), 0);
	mc_av_codec_startup_params_t startup_params;
	startup_params.video_enc_startup_params.receive_frame_number = ctx->receive_frame;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));
	ASSERT_EQ(hb_mm_mc_start(context, &startup_params), 0);

	do{
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		if(!ret){
			ret = fread(inputBuffer.vframe_buf.vir_ptr[0], inputBuffer.vframe_buf.size, 1, inFile);
			if (ret <= 0) {
				if (fseek(inFile, 0, SEEK_SET) != 0) {
					test_debug(TAG, "Failed to rewind input file (pid=%d, tid=%ld)\n",
						getpid(), gettid());
				}
			}
		}else{
			test_debug(TAG, "************hb_mm_mc_dequeue_input_buffer Fail\n");
			break;
		}
		ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
		if(ret){
			EXPECT_EQ(ret, int32_t(HB_MEDIA_ERR_OUTPUT_BUF_FULL));
			break;
		}
		
		media_codec_buffer_t outputBuffer;
		memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));
		ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL, 1000);
		if(!ret){
			test_debug(TAG, "************outputBuffer.vstream_buf.size: %d\n", outputBuffer.vstream_buf.size);
		}else{
			test_debug(TAG, "************hb_mm_mc_dequeue_output_buffer Fail\n");
			if (ret == HB_MEDIA_ERR_OUTPUT_BUF_FULL) {
				break;
			} else {
				EXPECT_EQ(ret, int32_t(HB_MEDIA_ERR_WAIT_TIMEOUT));
			}
		}
		ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 1000);
		if(ret){
			break;
		}
	}while(!ret);

	EXPECT_EQ(hb_mm_mc_release(context), 0);
}


void init_params_H265() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalUserWidth;
	params->height = mGlobalUserHeight;
	params->pix_fmt = static_cast<mc_pixel_format_t>(mGlobalUserPixFmt);
	params->frame_buf_count = 5;
	params->external_frame_buf = FALSE;
	params->bitstream_buf_count = 5;
	params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
	params->rc_params.h265_cbr_params.bit_rate = 5000;
	params->rc_params.h265_cbr_params.frame_rate = 30;
	params->rc_params.h265_cbr_params.intra_period = 6;
	params->gop_params.decoding_refresh_type = 2;
	params->gop_params.gop_preset_idx = 2;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
}
void init_dec_params_H265() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_H265;
	context.encoder = FALSE;
	dec_params = &context.video_dec_params;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
	dec_params->bitstream_buf_size = mGlobalUserWidth * mGlobalUserHeight * 1.5;
	dec_params->bitstream_buf_count = 6;
	dec_params->frame_buf_count = 6;
	dec_params->h265_dec_config.bandwidth_Opt = TRUE;
	dec_params->h265_dec_config.reorder_enable = TRUE;
	dec_params->h265_dec_config.skip_mode = 0;
	dec_params->h265_dec_config.cra_as_bla = FALSE;
	dec_params->h265_dec_config.dec_temporal_id_mode = 0;
	dec_params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
}

void init_params_H264() {
        memset(&context, 0x00, sizeof(media_codec_context_t));
        context.codec_id = MEDIA_CODEC_ID_H264;
        context.encoder = TRUE;
        params = &context.video_enc_params;
        params->width = mGlobalUserWidth;
        params->height = mGlobalUserHeight;
        params->pix_fmt = static_cast<mc_pixel_format_t>(mGlobalUserPixFmt);
        params->frame_buf_count = 5;
        params->external_frame_buf = FALSE;
        params->bitstream_buf_count = 5;
        params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
        hb_mm_mc_get_rate_control_config(&context, &params->rc_params);
        params->rc_params.h264_cbr_params.bit_rate = 5000;
        params->rc_params.h264_cbr_params.frame_rate = 30;
        params->rc_params.h264_cbr_params.intra_period = 6;
        params->gop_params.decoding_refresh_type = 2;
        params->gop_params.gop_preset_idx = 2;
        params->rot_degree = MC_CCW_0;
        params->mir_direction = MC_DIRECTION_NONE;
        params->frame_cropping_flag = FALSE;
}
void init_dec_params_H264() {
        memset(&context, 0x00, sizeof(media_codec_context_t));
        context.codec_id = MEDIA_CODEC_ID_H264;
        context.encoder = FALSE;
        dec_params = &context.video_dec_params;
        dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
        dec_params->pix_fmt = MC_PIXEL_FORMAT_YUV420P;
        dec_params->bitstream_buf_size = mGlobalUserWidth * mGlobalUserHeight * 1.5;
        dec_params->bitstream_buf_count = 6;
        dec_params->frame_buf_count = 6;
        dec_params->h264_dec_config.bandwidth_Opt = TRUE;
        dec_params->h264_dec_config.reorder_enable = TRUE;
        dec_params->h264_dec_config.skip_mode = 0;
}

int printf_context(media_codec_context_t* context) {
	test_debug(TAG, "------------------------------------\n");
	test_debug(TAG, "codec_id : %d\n", context->codec_id);
	test_debug(TAG, "encoder ：%d\n", context->encoder);
	test_debug(TAG, "instance_index  : %d\n", context->instance_index);
	test_debug(TAG, "------------------------------------\n");
	return 0;
}

void init_params_flac() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_24000;

}
void init_params_aac() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_8000;

	//注册aac
	mc_audio_encode_param_t encoder;
	encoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "%s", "aacenc");
	// encoder.ff_codec_name = (char *)"aacenc";
	encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
	encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
	encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
	EXPECT_EQ(hb_mm_mc_register_audio_encoder(&handle, &encoder), (int32_t)0);
	test_debug(TAG, "handle: %d\n", handle);
}

void init_params_mulaw() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	mc_mulaw_enc_config_t config;
	audio_params->enc_config = &config;
}

void init_params_alaw() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	mc_alaw_enc_config_t config;
	audio_params->enc_config = &config;
}

void init_params_adpcm() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_S16;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_8000;
	mc_adpcm_enc_config_t config;
	audio_params->enc_config = &config;
}

void init_params_g726() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = TRUE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, TRUE, &context), (int32_t)0);
	audio_params = &context.audio_enc_params;
	audio_params->sample_fmt = MC_AV_SAMPLE_FMT_FLT;
	audio_params->sample_rate = MC_AV_SAMPLE_RATE_8000;
}

void init_dec_params_flac() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_FLAC;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	//        dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	//        dec_audio_params->packet_buf_size = 32768;
	//        dec_audio_params->packet_count = 5;
	//        dec_audio_params->frame_cache_size = 128;
	//        dec_audio_params->frame_buf_count = 5;
	mc_flac_dec_config_t config;
	dec_audio_params->dec_config = &config;
}

void init_dec_params_aac() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_AAC;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	//        dec_audio_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 120;
	dec_audio_params->frame_buf_count = 5;
	//        dec_audio_aac_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	//        dec_audio_aac_config.channels = 1;
	//        dec_audio_aac_config.sample_fmt = MC_AV_SAMPLE_FMT_S16;
	//        dec_audio_params->dec_config = &dec_audio_aac_config;

	//注册aac
	mc_audio_decode_param_t decoder;
	decoder.ff_type = MEDIA_CODEC_ID_AAC;
	snprintf(decoder.ff_codec_name, sizeof(decoder.ff_codec_name), "aacdec");
	// decoder.ff_codec_name = (char *)"aacdec";
	decoder.ff_audio_open_decoder = ff_audio_aac_open_decoder;
	decoder.ff_audio_decode_frame = ff_audio_aac_decode_frm;
	decoder.ff_audio_close_decoder = ff_audio_aac_close_decoder;
	EXPECT_EQ(hb_mm_mc_register_audio_decoder(&handle, &decoder), int32_t(0));
	test_debug(TAG, "handle: %d\n", handle);
}

void init_dec_params_mulaw() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_MULAW;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	//        dec_audio_params->packet_buf_size = 1024;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 1;
	dec_audio_params->frame_buf_count = 5;
	//        dec_audio_mulaw_config.channels = 1;
	//        dec_audio_mulaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	//        dec_audio_params->dec_config = &dec_audio_mulaw_config;
}

void init_dec_params_alaw() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_PCM_ALAW;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_params->packet_buf_size = 1024;
	//        dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 1;
	dec_audio_params->frame_buf_count = 5;
	//        dec_audio_alaw_config.channels = 1;
	//        dec_audio_alaw_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	//        dec_audio_params->dec_config = &dec_audio_alaw_config;
}

void init_dec_params_g726() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM_G726;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_params->packet_count = 5;
	//        dec_audio_params->frame_cache_size = 1;
	dec_audio_params->frame_buf_count = 5;
	//        dec_audio_g726_config.bit_rate = MC_G726_BPS_32K;
	//        dec_audio_params->dec_config = &dec_audio_g726_config;
}

void init_dec_params_adpcm() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_ADPCM;
	context.encoder = FALSE;
	EXPECT_EQ(hb_mm_mc_get_default_context(context.codec_id, FALSE, &context), (int32_t)0);
	dec_audio_params = &context.audio_dec_params;
	dec_audio_params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE;
	dec_audio_params->packet_buf_size = 1024;
	dec_audio_params->packet_count = 5;
	dec_audio_params->frame_cache_size = 1;
	//        dec_audio_params->frame_buf_count = 5;
	dec_audio_adpcm_config.channels = 1;
    dec_audio_adpcm_config.sample_rate = MC_AV_SAMPLE_RATE_8000;
	dec_audio_params->dec_config = &dec_audio_adpcm_config;
}

void init_enc_params_JPEG() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = TRUE;
	params = &context.video_enc_params;
	params->width = mGlobalUserWidth;
	params->height = mGlobalUserHeight;
	params->pix_fmt = MC_PIXEL_FORMAT_YUYV422;
	params->frame_buf_count = 2;
	params->bitstream_buf_count = 1;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;
	params->external_frame_buf = FALSE;
}
void init_dec_params_JPEG() {
	memset(&context, 0x00, sizeof(media_codec_context_t));
	context.codec_id = MEDIA_CODEC_ID_JPEG;
	context.encoder = FALSE;
	dec_params = &context.video_dec_params;
	dec_params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	dec_params->pix_fmt = MC_PIXEL_FORMAT_YVYU422;
	dec_params->bitstream_buf_size = 2 * mGlobalUserHeight * mGlobalUserWidth;
	dec_params->bitstream_buf_count = 1;
	dec_params->frame_buf_count = 1;
	dec_params->jpeg_dec_config.rot_degree = MC_CCW_0;
	dec_params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
	dec_params->jpeg_dec_config.frame_crop_enable = FALSE;
}


int register_audio_aac_func() {
    int handle;
    //register aac
    mc_audio_encode_param_t encoder;
    encoder.ff_type = MEDIA_CODEC_ID_AAC;
    snprintf(encoder.ff_codec_name, sizeof(encoder.ff_codec_name), "%s", "aacenc");
    // encoder.ff_codec_name = (char *)"aacenc";
    encoder.ff_audio_open_encoder = ff_audio_aac_open_encoder;
    encoder.ff_audio_encode_frame = ff_audio_aac_encode_frm;
    encoder.ff_audio_close_encoder = ff_audio_aac_close_encoder;
    int ret = hb_mm_mc_register_audio_encoder(&handle, &encoder);
    if (ret < 0) {
        test_err(TAG, "hb_mm_mc_register_audio_encoder error!");
        return -1;
    }
    test_debug(TAG, "handle: %d", handle);
    return 0;
}


// // pym ----need to del 
// int PymDumpToFile2plane(char* filename, char* srcBuf, char* srcBuf1, unsigned int size, unsigned int size1, int width,
//     int height, int stride) {
//     FILE* yuvFd = NULL;
//     char* buffer = NULL;
//     int i = 0;

//     yuvFd = fopen(filename, "w+");

//     if (yuvFd == NULL) {
//         printf("open(%s) fail\n", filename);
//         return -1;
//     }

//     buffer = (char*)malloc(size + size1);
//     printf("malloc buffer %s.\n", "PymDumpToFile2plane");
//     if (buffer == NULL) {
//         printf("ERR:malloc file\n");
//         fclose(yuvFd);
//         return -1;
//     }

//     if (stride == width) {
//         memcpy(buffer, srcBuf, size);
//         memcpy(buffer + size, srcBuf1, size1);
//     }
//     else {
//         //jump over stride - width Y
//         for (i = 0; i < height; i++) {
//             memcpy(buffer + i * width, srcBuf + i * stride, width);
//         }

//         //jump over stride - width UV
//         for (i = 0; i < height / 2; i++) {
//             memcpy(buffer + size + i * width, srcBuf1 + i * stride, width);
//         }
//     }

//     fflush(stdout);

//     fwrite(buffer, 1, size + size1, yuvFd);

//     fflush(yuvFd);

//     if (yuvFd)
//         fclose(yuvFd);
//     if (buffer) {
//         free(buffer);
//         printf("free buffer %s.\n", "PymDumpToFile2plane");
//     }

//     printf("filedump(%s, size(%d) is successed\n", filename, size);

//     return 0;
// }

// void dump_pym_v2(int pipeline_id, pym_buffer_v2_t pym_buf, int k, int pid) {
//     printf("dump dump_pym_v2 ...\n");
//     char file_name[256] = { 0 };
//     int size = -1;
//     for (int i = 0; i < 5; i++) {
//         snprintf(file_name, sizeof(file_name),
//             "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_ds%d_%d_%d.yuv", pid, pipeline_id, k,
//             pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i, pym_buf.ds_roi[i].width,
//             pym_buf.ds_roi[i].height);
//         size = pym_buf.ds_roi[i].width * pym_buf.ds_roi[i].height;
//         if (size == 0) {
//             printf("pym_buf.ds_roi[%d].width=%d, height=%d\n", i, pym_buf.ds_roi[i].width,
//                 pym_buf.ds_roi[i].height);
//         }
//         else {
//             PymDumpToFile2plane(file_name, pym_buf.ds_roi[i].addr[0],
//                 pym_buf.ds_roi[i].addr[1], size, size / 2,
//                 pym_buf.ds_roi[i].width, pym_buf.ds_roi[i].height, pym_buf.ds_roi[i].stride_size);
//         }

//         snprintf(file_name, sizeof(file_name),
//             "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_gs%d_%d_%d.yuv", pid, pipeline_id, k,
//             pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i, pym_buf.gs[i].width,
//             pym_buf.gs[i].height);
//         size = pym_buf.gs[i].width * pym_buf.gs[i].height;
//         if (size == 0) {
//             printf("pym_buf.gs[%d].width=%d, height=%d\n", i, pym_buf.gs[i].width, pym_buf.gs[i].height);
//         }
//         else {
//             PymDumpToFile2plane(file_name, pym_buf.gs[i].addr[0],
//                 pym_buf.gs[i].addr[1], size, size / 2,
//                 pym_buf.gs[i].width, pym_buf.gs[i].height, pym_buf.gs[i].stride_size);
//         }

//         snprintf(file_name, sizeof(file_name),
//             "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_bl%d_%d_%d.yuv", pid, pipeline_id, k,
//             pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, i, pym_buf.bl[i].width,
//             pym_buf.bl[i].height);
//         size = pym_buf.bl[i].width * pym_buf.bl[i].height;
//         if (size == 0) {
//             printf("pym_buf.bl[%d].width=%d, height=%d\n", i, pym_buf.bl[i].width, pym_buf.bl[i].height);
//         }
//         else {
//             PymDumpToFile2plane(file_name, pym_buf.bl[i].addr[0],
//                 pym_buf.bl[i].addr[1], size, size / 2,
//                 pym_buf.bl[i].width, pym_buf.bl[i].height, pym_buf.bl[i].stride_size);
//         }
//     }

//     snprintf(file_name, sizeof(file_name),
//         "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_ds%d_%d_%d.yuv", pid, pipeline_id, k,
//         pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, 5, pym_buf.ds_roi[5].width,
//         pym_buf.ds_roi[5].height);
//     size = pym_buf.ds_roi[5].width * pym_buf.ds_roi[5].height;
//     if (size != 0) {
//         PymDumpToFile2plane(file_name, pym_buf.ds_roi[5].addr[0],
//             pym_buf.ds_roi[5].addr[1], size, size / 2,
//             pym_buf.ds_roi[5].width, pym_buf.ds_roi[5].height, pym_buf.ds_roi[5].stride_size);
//     }

//     snprintf(file_name, sizeof(file_name),
//         "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_src_%d_%d.yuv", pid, pipeline_id, k,
//         pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, pym_buf.src_out.width,
//         pym_buf.src_out.height);
//     size = pym_buf.src_out.width * pym_buf.src_out.height;
//     if (size != 0) {
//         PymDumpToFile2plane(file_name, pym_buf.src_out.addr[0],
//             pym_buf.src_out.addr[1], size, size / 2,
//             pym_buf.src_out.width, pym_buf.src_out.height, pym_buf.src_out.stride_size);
//     }

//     snprintf(file_name, sizeof(file_name),
//         "./pid%05d_pym_v2_pipe%02d_loop%06d_frameid%012d_timestamp%015lu_us_%d_%d.yuv", pid, pipeline_id, k,
//         pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.time_stamp, pym_buf.us_roi.width,
//         pym_buf.us_roi.height);
//     size = pym_buf.us_roi.width * pym_buf.us_roi.height;
//     if (size != 0) {
//         PymDumpToFile2plane(file_name, pym_buf.us_roi.addr[0],
//             pym_buf.us_roi.addr[1], size, size / 2,
//             pym_buf.us_roi.width, pym_buf.us_roi.height, pym_buf.us_roi.stride_size);
//     }
// }


// int fillback_pym(int pipeline_id, char* srcBuf, char* srcBuf1, pym_buffer_v2_t* output_buf){
//     int ret;
//     int y_size, uv_size;
//     hb_vio_buffer_t src_buf;

//     ret = hb_vio_get_data(pipeline_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
//     if (ret != 0) {
//         printf("get fb src type: %d, pipe_id:%d fail... ret=%d\n", HB_VIO_PYM_FEEDBACK_SRC_DATA, pipeline_id, ret);
//         return -1;
//     }

//     src_buf.img_addr.stride_size = src_buf.img_addr.width;
//     y_size = src_buf.img_addr.stride_size * src_buf.img_addr.height;
//     uv_size = y_size / 2;
// 	test_debug(TAG, "y_size = %d", y_size);
//     memcpy(src_buf.img_addr.addr[0], srcBuf, y_size);
//     memcpy(src_buf.img_addr.addr[1], srcBuf1, uv_size);

//     ret = hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], y_size + uv_size);
//     src_buf.img_info.size[0] = y_size;

//     ret = hb_vio_run_pym(pipeline_id, &src_buf);
//     if (ret != 0) {
//         printf("hb_vio_run_pym(%d) fail %d\n", pipeline_id, ret);
//         return -1;
//     }

//     ret = hb_vio_get_data(pipeline_id, HB_VIO_PYM_DATA_V2, output_buf);
//     if (ret != 0) {
//         printf("hb_vio_get_data HB_VIO_PYM_DATA_V2, pipe_id:%d fail %d\n", pipeline_id, ret);
//         return -1;
//     }else {
//         printf("hb_vio_get_data HB_VIO_PYM_DATA_V2, frame_id:%d success %d\n", output_buf->pym_img_info.frame_id, ret);
//     }

//     ret = hb_vio_free_pymbuf(pipeline_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
//     if (ret != 0) {
//         printf("hb_vio_free_pymbuf HB_VIO_PYM_FEEDBACK_SRC_DATA, pipe_id:%d fail %d\n", pipeline_id, ret);
//         return -1;
//     }

//     return 0;
// }
