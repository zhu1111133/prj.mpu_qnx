#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include "sample.h"

char *g_inputfilename = NULL;
char *g_outputfilename = NULL;
int g_codecid = 0;
int g_width = 3840;
int g_height = 2160;
int g_samplemode = 0;
int g_pixfmt = 1;
int g_threadnum = 1;
char *codecName[] = {"h264", "h265", "mjpg", "jpg"};
char *pixFmt[] = {"yuv420p", "nv12", "nv21", "yuv422p", "nv16", "nv61", "yuyv422", "yvyu422", "uyvy422", "vyuy422",
				  "yuv444", "yuv444p", "nv24", "nv42", "yuv440p", "yuv400",
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
				  "nv12_y10c8", "nv21_y10c8", "nv12_y10c8_lsb", "nv21_y10c8_lsb"
#endif
				};

void print_usage(const char *prog)
{
	printf("Usage: %s \n", prog);
	puts("  -m --samplemode sample mode, default encoder, {0-encoder, 1-decoder}\n"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		"  -c --codecid codec id, default h264, {0-h264, 1-h265}\n"
#else
		"  -c --codecid codec id, default h264, {0-h264, 1-h265, 2-mjpeg, 3-jpeg}\n"
#endif
		"  -w --width width, default 3840\n"
		"  -h --height height, default 2160\n"
		"  -p --pixfmt pix fmt, default nv12, {0-yuv420p, 1-nv12, ..}\n"
		"  -n --threadnum test thread number, default 1\n"
		"  -i --inputfile input file name, default ./input_${w}x${h}_${pixfmt}<_thread_idx>.yuv\n"
		"  -o --outputfile output file name, default ./output_${w}x${h}_${pixfmt}<_thread_idx>.{code_type}\n"
		"  -H --help print usage\n"
		);
	// exit(1);
}

int parse_opts(int argc, char *argv[])
{
	int ret = 0, cmd_ret;
	static const char short_options[] =
			"i:o:c:w:h:m:p:n:H";
	static const struct option long_options[] = {
		{ "inputfile", 1, 0, 'i' },
		{ "outputfile", 1, 0, 'o' },
		{ "codecid", 1, 0, 'c' },
		{ "width", 1, 0, 'w' },
		{ "height", 1, 0, 'h' },
		{ "samplemode", 1, 0, 'm' },
		{ "pixfmt", 1, 0, 'p' },
		{ "threadnum", 1, 0, 'n' },
		{ "help", 0, 0, 'H' },
		{ NULL, 0, 0, 0 },
	};

	while (1) {
		cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
		if (cmd_ret == -1)
			break;

		switch (cmd_ret) {
			case 'i':
				g_inputfilename = optarg;
				printf("g_inputfilename = %s\n", g_inputfilename);
				break;
			case 'o':
				g_outputfilename = optarg;
				printf("g_outputfilename = %s\n", g_outputfilename);
				break;
			case 'c':
				g_codecid = atoi(optarg);
				printf("g_codecid = %d\n", g_codecid);
				break;
			case 'w':
				g_width = atoi(optarg);
				printf("g_width = %d\n", g_width);
				break;
			case 'h':
				g_height = atoi(optarg);
				printf("g_height = %d\n", g_height);
				break;
			case 'm':
				g_samplemode = atoi(optarg);
				printf("g_samplemode = %d\n", g_samplemode);
				break;
			case 'p':
				g_pixfmt = atoi(optarg);
				printf("g_pixfmt = %d\n", g_pixfmt);
				break;
			case 'n':
				g_threadnum = atoi(optarg);
				printf("g_threadnum = %d\n", g_threadnum);
				break;
			case 'H':
			default:
				print_usage(argv[0]);
				ret = -1;
				break;
		}
	}
	return ret;
}

void default_encode_task(void *arg)
{
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;

	if (ctx == NULL) {
		printf("Invalid param.\n");
		return ;
	}

	context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	if (context == NULL) {
		printf("malloc media_codec_context_t failed\n");
		return ;
	}

	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = g_codecid;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = g_width;
	params->height = g_height;
	params->pix_fmt = g_pixfmt;
	params->frame_buf_count = 5;
	params->external_frame_buf = TRUE;
	params->bitstream_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_H264) {
		params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	} else if (context->codec_id == MEDIA_CODEC_ID_H265) {
		params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	}
	get_rc_params(context, &params->rc_params);

	params->gop_params.decoding_refresh_type = 2;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	params->gop_params.gop_preset_idx = 9;
#else
	params->gop_params.gop_preset_idx = 2;
#endif
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	ctx->context = context;

	// do_sync_encoding(&ctx);		/* sync: normal mode */
	do_poll_encoding(ctx);			/* poll: high performance mode */
	free(context);
}

void non_align_input_encode_task(void *arg)
{
	mc_video_codec_enc_params_t *params;
	media_codec_context_t *context;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	if (ctx == NULL) {
		printf("%s: Invalid param.\n", __FUNCTION__);
		return ;
	}

	ctx->crop_align_test = 1;
	/* previous module give the non-align input data */
	ctx->orign_w = g_width;
	ctx->orign_h = g_height;
	/* codec internal will crop read this size data */
	ctx->crop_x = 200;	ctx->crop_y = 300;
	ctx->crop_w = 1280;	ctx->crop_h = 720;
	printf("For non-align input, pix_fmt = %d, simulate %dx%d crop to %dx%d\n",
		g_pixfmt, ctx->orign_w, ctx->orign_w, ctx->crop_w, ctx->crop_h);

	context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	if (context == NULL) {
		printf("%s: malloc media_codec_context_t failed\n", __FUNCTION__);
		return ;
	}

	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = g_codecid;
	context->encoder = TRUE;
	params = &context->video_enc_params;
	params->width = ctx->crop_w;	// target width
	params->height = ctx->crop_h;	// target height
	params->pix_fmt = g_pixfmt;	// Notes: support yuv420 and nv12.
	params->frame_buf_count = 5;
	params->external_frame_buf = TRUE;
	params->bitstream_buf_count = 5;
	if (context->codec_id == MEDIA_CODEC_ID_H264) {
		params->rc_params.mode = MC_AV_RC_MODE_H264CBR;
	} else if (context->codec_id == MEDIA_CODEC_ID_H265) {
		params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
	}
	get_rc_params(context, &params->rc_params);

	params->gop_params.decoding_refresh_type = 2;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	params->gop_params.gop_preset_idx = 9;
#else
	params->gop_params.gop_preset_idx = 2;
#endif
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = FALSE;

	ctx->context = context;

	do_poll_encoding(ctx);
	free(context);
}

int sample_multi_enc()
{
	int32_t i, vpu_read_crop = 0;
	char inputFileName[MAX_VPU_INSTANCE][MAX_FILE_PATH];
	char outputFileName[MAX_VPU_INSTANCE][MAX_FILE_PATH];
	pthread_t thread_id[MAX_VPU_INSTANCE];
	MediaCodecTestContext ctx[MAX_VPU_INSTANCE];
	printf("%s Test thread number = %d\n", __FUNCTION__, g_threadnum);

	for (i = 0; i < g_threadnum; i++) {
		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));

		vpu_read_crop = ((g_codecid < 2) && (g_width % 8 != 0 || g_height % 8 != 0));
		ctx[i].inputFileName = g_inputfilename;
		ctx[i].outputFileName = g_outputfilename;
		if (ctx[i].inputFileName == NULL) {
			snprintf(inputFileName[i], MAX_FILE_PATH, "./input_%dx%d_%s.%s",
				g_width, g_height, pixFmt[g_pixfmt],
				(g_samplemode == 0)? "yuv":codecName[g_codecid]);
			ctx[i].inputFileName = inputFileName[i];
		}
		if (ctx[i].outputFileName == NULL) {
			snprintf(outputFileName[i], MAX_FILE_PATH, "./output_%dx%d%s_%s_%d.%s",
				g_width, g_height, (vpu_read_crop == 0)? "":"_crop", pixFmt[g_pixfmt], i,
				(g_samplemode == 0)? codecName[g_codecid]:"yuv");
			ctx[i].outputFileName = outputFileName[i];
		}

		if (vpu_read_crop == 1) {
			/* example: crop 1920x1300 to 1280x720(config it as you like). */
			(void)pthread_create(&thread_id[i], NULL, (void* (*)(void*))non_align_input_encode_task, &ctx[i]);
		} else {
			(void)pthread_create(&thread_id[i], NULL, (void* (*)(void*))default_encode_task, &ctx[i]);
		}
	}

    for (i = 0; i < g_threadnum; i++) {
        pthread_join(thread_id[i], NULL);
    }
	printf("%s Test exit.\n", __FUNCTION__);

	return 0;
}

void default_decode_task(void *arg)
{
	mc_video_codec_dec_params_t *params;
	media_codec_context_t *context;
	MediaCodecTestContext *ctx = (MediaCodecTestContext *)arg;
	if (ctx == NULL) {
		printf("%s: Invalid param.\n", __FUNCTION__);
		return ;
	}

	context = (media_codec_context_t *)malloc(sizeof(media_codec_context_t ));
	if (context == NULL) {
		printf("%s: malloc media_codec_context_t failed\n", __FUNCTION__);
		return ;
	}

	memset(context, 0x00, sizeof(media_codec_context_t));
	context->codec_id = g_codecid;
	context->encoder = FALSE;
	params = &context->video_dec_params;
	params->feed_mode = MC_FEEDING_MODE_FRAME_SIZE;
	params->pix_fmt = g_pixfmt;
	params->bitstream_buf_size = (g_width * g_height *3/2 + 0x3ff)&~0x3ff;;
	params->bitstream_buf_count = 6;
	params->frame_buf_count = 6;
	if (context->codec_id == MEDIA_CODEC_ID_H264) {
		params->h264_dec_config.bandwidth_Opt = TRUE;
		params->h264_dec_config.reorder_enable = TRUE;
		params->h264_dec_config.skip_mode = 0;
	} else if (context->codec_id == MEDIA_CODEC_ID_H265) {
		params->h265_dec_config.bandwidth_Opt = TRUE;
		params->h265_dec_config.reorder_enable = TRUE;
		params->h265_dec_config.skip_mode = 0;
		params->h265_dec_config.cra_as_bla = FALSE;
		params->h265_dec_config.dec_temporal_id_mode = 0;
		params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
	} else if (context->codec_id == MEDIA_CODEC_ID_MJPEG) {
		params->mjpeg_dec_config.rot_degree = MC_CCW_0;
		params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->mjpeg_dec_config.frame_crop_enable = FALSE;
	} else {
		params->jpeg_dec_config.rot_degree = MC_CCW_0;
		params->jpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
		params->jpeg_dec_config.frame_crop_enable = FALSE;
	}

	ctx->context = context;
	// do_sync_decoding(ctx);
	do_poll_decoding(ctx);
	free(context);
}

int sample_multi_dec()
{
	int32_t i;
	char inputFileName[MAX_VPU_INSTANCE][MAX_FILE_PATH];
	char outputFileName[MAX_VPU_INSTANCE][MAX_FILE_PATH];
	pthread_t thread_id[MAX_VPU_INSTANCE];
	MediaCodecTestContext ctx[MAX_VPU_INSTANCE];
	printf("%s Test thread number = %d\n", __FUNCTION__, g_threadnum);

	for (i = 0; i < g_threadnum; i++) {
		memset(&ctx[i], 0x00, sizeof(MediaCodecTestContext));

		ctx[i].inputFileName = g_inputfilename;
		ctx[i].outputFileName = g_outputfilename;
		if (ctx[i].inputFileName == NULL) {
			snprintf(inputFileName[i], MAX_FILE_PATH, "./input_%dx%d_%s.%s",
				g_width, g_height, pixFmt[g_pixfmt],
				(g_samplemode == 0)? "yuv":codecName[g_codecid]);
			ctx[i].inputFileName = inputFileName[i];
		}
		if (ctx[i].outputFileName == NULL) {
			snprintf(outputFileName[i], MAX_FILE_PATH, "./output_%dx%d_%s_%d.%s",
				g_width, g_height, pixFmt[g_pixfmt], i,
				(g_samplemode == 0)? codecName[g_codecid]:"yuv");
			ctx[i].outputFileName = outputFileName[i];
		}

		(void)pthread_create(&thread_id[i], NULL, (void* (*)(void*))default_decode_task, &ctx[i]);
	}

	for (i = 0; i < g_threadnum; i++) {
		pthread_join(thread_id[i], NULL);
	}
	printf("%s Test exit.\n", __FUNCTION__);

	return 0;
}

int main(int argc, char *argv[])
{

	if (argc < 2) {
		print_usage(argv[0]);
		return -1;
	}

	if (parse_opts(argc, argv) < 0)
		return 0;

	if (g_samplemode == 0) {
		sample_multi_enc();
	} else if (g_samplemode == 1) {
		sample_multi_dec();
	}

	return 0;
}
