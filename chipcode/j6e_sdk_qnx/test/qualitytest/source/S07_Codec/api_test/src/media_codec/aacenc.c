/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "aac.h"
#include "hb_media_error.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "libavutil/samplefmt.h"
#include "libavutil/opt.h"
#ifdef __cplusplus
}
#endif

#define TAG "[AACENC]"
#define HEADER_LEN 7
#define ENABLE_RESAMPLE 1

static void addADTSToPacket(ff_audio_aac_encode_t *encoder,
		uint8_t *header, int packet_len) {
	int profile = 0;
	int freqIdx = 0;
	int chanCfg = 0;

	switch (encoder->codecCtx->profile) {
		case MC_AV_PROFILE_AAC_MAIN:
			profile = 1;
			break;
		case MC_AV_PROFILE_AAC_LOW:
			profile = 2;
			break;
		case MC_AV_PROFILE_AAC_SSR:
			profile = 3;
			break;
		case MC_AV_PROFILE_AAC_LTP:
			profile = 4;
			break;
		/*case MC_AV_PROFILE_AAC_LD:
			profile = 23;
			break;
		case MC_AV_PROFILE_AAC_HE:
			profile = 5;
			break;
		case MC_AV_PROFILE_AAC_HE_V2:
			profile = 29;
			break;
		case MC_AV_PROFILE_AAC_ELD:
			profile = 39;
			break;*/
		default:
			printf("%s Invalid profile value\n", TAG);
			break;
	}

	switch (encoder->codecCtx->channels) {  //channel config
		case 1:
			chanCfg = 1;
			break;
		case 2:
			chanCfg = 2;
			break;
		default:
			printf("%s Invalid channel configuration\n", TAG);
			break;
	}

	switch (encoder->codecCtx->sample_rate) {
		case MC_AV_SAMPLE_RATE_7350:
			freqIdx = 12;
			break;
		case MC_AV_SAMPLE_RATE_8000:
			freqIdx = 11;
			break;
		case MC_AV_SAMPLE_RATE_11025:
			freqIdx = 10;
			break;
		case MC_AV_SAMPLE_RATE_12000:
			freqIdx = 9;
			break;
		case MC_AV_SAMPLE_RATE_16000:
			freqIdx = 8;
			break;
		case MC_AV_SAMPLE_RATE_22050:
			freqIdx = 7;
			break;
		case MC_AV_SAMPLE_RATE_24000:
			freqIdx = 6;
			break;
		case MC_AV_SAMPLE_RATE_32000:
			freqIdx = 5;
			break;
		case MC_AV_SAMPLE_RATE_44100:
			freqIdx = 4;
			break;
		case MC_AV_SAMPLE_RATE_48000:
			freqIdx = 3;
			break;
		case MC_AV_SAMPLE_RATE_64000:
			freqIdx = 2;
			break;
		case MC_AV_SAMPLE_RATE_88200:
			freqIdx = 1;
			break;
		case MC_AV_SAMPLE_RATE_96000:
			freqIdx = 0;
			break;
		default:
			printf("%s Invalid sample rate\n", TAG);
			break;
	}
	header[0] = (uint8_t)0xFF;
	header[1] = (uint8_t)0xF1;
	header[2] = (uint8_t)(((profile - 1) << 6) + (freqIdx << 2) + (chanCfg >> 2));
	header[3] = (uint8_t)(((chanCfg & 3) << 6) + ((7 + packet_len) >> 11));
	header[4] = (uint8_t)(((7 + packet_len) & 0x7FF) >> 3);
	header[5] = (uint8_t)((((7 + packet_len) & 7) << 5) + 0x1F);
	header[6] = (uint8_t)0xFC;
}

int ff_audio_aac_open_encoder(void *ff_encoder_param, void **ff_encoder) {
	int ret;
	mc_audio_codec_enc_params_t *aac =
		(mc_audio_codec_enc_params_t *)ff_encoder_param;
	ff_audio_aac_encode_t *encoder = NULL;

	encoder = (ff_audio_aac_encode_t *)malloc(sizeof(ff_audio_aac_encode_t));
	if (encoder == NULL) {
		printf("%s allocate memory failed\n", TAG);
		free(encoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}
	memset(encoder, 0, sizeof(ff_audio_aac_encode_t));

	mc_aac_enc_config_t *aac_config = (mc_aac_enc_config_t *)aac->enc_config;
	if (!aac_config) {
		printf("%s %s: Invalid specific config\n", TAG, __func__);
		free(encoder);
		ret = HB_MEDIA_ERR_PARAMS_GET_FAILURE;
		return ret;
	}

	if (aac_config->profile < MC_AV_PROFILE_AAC_HE) {
		encoder->pCodec = avcodec_find_encoder(AV_CODEC_ID_AAC);
	} else {
		encoder->pCodec = avcodec_find_encoder_by_name("libfdk_aac");
	}
	if (!encoder->pCodec) {
		printf("%s Find audio codec failed\n", TAG);
		free(encoder);
		ret = HB_MEDIA_ERR_CODEC_NOT_FOUND;
		return ret;
	}

	encoder->codecCtx = avcodec_alloc_context3(encoder->pCodec);
	if (!encoder->codecCtx) {
		printf("%s, allocate context3 failed\n", TAG);
		avcodec_free_context(&(encoder->codecCtx));
		free(encoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}

	//encoder->codecCtx->codec_id = AV_CODEC_ID_AAC;
	encoder->codecCtx->sample_fmt = encoder->pCodec->sample_fmts[0];
	encoder->codecCtx->sample_rate = aac->sample_rate;
	encoder->codecCtx->channels = aac->channels;
	encoder->codecCtx->channel_layout = aac->channel_layout;
	encoder->codecCtx->bit_rate = aac->bit_rate;
	//encoder->codecCtx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
	encoder->sample_fmt = aac->sample_fmt;
	encoder->tag = 0;
	encoder->pts = 0;

	mc_aac_data_type_t type = aac_config->type;
	if (type < MC_AAC_DATA_TYPE_ADTS ||
		type > MC_AAC_DATA_TYPE_LATM) {
		printf("%s support [%d, %d] transfer mode\n",
			TAG, MC_AAC_DATA_TYPE_ADTS,
			MC_AAC_DATA_TYPE_LATM);
		free(encoder);
		ret = HB_MEDIA_ERR_PARAMS_GET_FAILURE;
		return ret;
	}
	mc_aac_profile_t profile = aac_config->profile;
	encoder->codecCtx->profile = profile;
	if (encoder->codecCtx->profile == MC_AV_PROFILE_AAC_ELD ||
		encoder->codecCtx->profile == MC_AV_PROFILE_AAC_LD) {
		encoder->codecCtx->flags = 1 << 22;
		printf("%s %s: ncoder->codecCtx->flags = 0x%x\n", TAG,
			__func__, encoder->codecCtx->flags);
	}
	if (encoder->codecCtx->profile == MC_AV_PROFILE_AAC_LTP) {
		encoder->codecCtx->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;
	}

	ret = avcodec_open2(encoder->codecCtx, encoder->pCodec, NULL);
	if (ret < 0) {
		printf("%s Open codec failed\n", TAG);
		free(encoder);
		ret = HB_MEDIA_ERR_CODEC_OPEN_FAIL;
		return ret;
	}

	encoder->frame = av_frame_alloc();
	if (!encoder->frame) {
		printf("%s failed to allcoate memory for encoder->frame\n", TAG);
		av_frame_free(&(encoder->frame));
		avcodec_free_context(&(encoder->codecCtx));
		free(encoder);
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}
	encoder->frame->nb_samples = encoder->codecCtx->frame_size;
	encoder->frame->format = encoder->sample_fmt;
	encoder->frame->channel_layout = encoder->codecCtx->channel_layout;

	encoder->swr_ctx = swr_alloc();
	if (!encoder->swr_ctx) {
		printf("%s failed to allocate memory for encoder->swr_ctx\n", TAG);
		av_frame_free(&(encoder->frame));
		avcodec_free_context(&(encoder->codecCtx));
		swr_free(&(encoder->swr_ctx));
		ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		return ret;
	}
	av_opt_set_int(encoder->swr_ctx, "in_channel_layout",
		encoder->codecCtx->channel_layout, 0);
	av_opt_set_int(encoder->swr_ctx, "in_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	av_opt_set_sample_fmt(encoder->swr_ctx, "in_sample_fmt",
		(enum AVSampleFormat)encoder->sample_fmt, 0);

	av_opt_set_int(encoder->swr_ctx, "out_channel_layout",
		encoder->codecCtx->channel_layout, 0);
	av_opt_set_int(encoder->swr_ctx, "out_sample_rate",
		encoder->codecCtx->sample_rate, 0);
	av_opt_set_sample_fmt(encoder->swr_ctx, "out_sample_fmt",
		encoder->codecCtx->sample_fmt, 0);
	ret = swr_init(encoder->swr_ctx);
	if (ret < 0) {
		printf("%s Failed to initialize the resampling context\n", TAG);
		av_frame_free(&(encoder->frame));
		avcodec_free_context(&(encoder->codecCtx));
		swr_free(&(encoder->swr_ctx));
		return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
	}

	encoder->size = av_samples_get_buffer_size(NULL,
			encoder->codecCtx->channels,
			encoder->codecCtx->frame_size,
			(enum AVSampleFormat)aac->sample_fmt, 0);
	aac->frame_size = encoder->size;
	*ff_encoder = (void *)encoder;

	return 0;
}

int ff_audio_aac_encode_frm(void *ff_encoder,
		mc_audio_frame_buffer_info_t *audio_frame,
		uint8_t *outbuf, int *outlen) {
	ff_audio_aac_encode_t *encoder = (ff_audio_aac_encode_t *)ff_encoder;
	uint8_t **convert_data = NULL;
	int dst_nb_samples;
	int ret, chn;
	mc_audio_sample_format_t tmp_sample_fmt;
	if (encoder->codecCtx->profile < MC_AV_PROFILE_AAC_HE) {
		tmp_sample_fmt = MC_AV_SAMPLE_FMT_FLTP;
	} else {
		tmp_sample_fmt = MC_AV_SAMPLE_FMT_S16;
	}
	if (audio_frame->size > 0) {
		ret = avcodec_fill_audio_frame(encoder->frame,
			encoder->codecCtx->channels,
			(enum AVSampleFormat)encoder->sample_fmt,
			(const uint8_t*)audio_frame->vir_ptr,
			audio_frame->size, 0);
		if (ret < 0) {
			printf("%s size(%d)<encoder->size(%d).",
				TAG, audio_frame->size, encoder->size);
			printf("Fill AVFrame failed, need a frame of data.\n");
			av_frame_free(&(encoder->frame));
			avcodec_free_context(&(encoder->codecCtx));
			swr_free(&(encoder->swr_ctx));
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	if (encoder->sample_fmt != tmp_sample_fmt) {
		if (ENABLE_RESAMPLE == 1) {
			if (audio_frame->size > 0) {
				convert_data = (uint8_t **)calloc(encoder->codecCtx->channels,
					sizeof(*convert_data));
				if (convert_data == NULL) {
					printf("convert_data calloc failed");
					return -1;
				}
				ret = av_samples_alloc(convert_data, NULL,
					encoder->codecCtx->channels, encoder->codecCtx->frame_size,
					encoder->codecCtx->sample_fmt, 0);
				if (ret < 0) {
					printf("%s failed to allocate memory for convert_data\n", TAG);
					av_frame_free(&(encoder->frame));
					avcodec_free_context(&(encoder->codecCtx));
					swr_free(&(encoder->swr_ctx));
					return HB_MEDIA_ERR_INSUFFICIENT_RES;
				}
				dst_nb_samples = av_rescale_rnd(swr_get_delay(encoder->swr_ctx,
					encoder->codecCtx->sample_rate) +
					encoder->codecCtx->frame_size,
					encoder->codecCtx->sample_rate,
					encoder->codecCtx->sample_rate, AV_ROUND_UP);
				ret = swr_convert(encoder->swr_ctx, convert_data,
					dst_nb_samples,
					(const uint8_t **)encoder->frame->data,
					encoder->codecCtx->frame_size);
				if (ret < 0) {
					printf("%s converting failed\n", TAG);
					av_frame_free(&(encoder->frame));
					avcodec_free_context(&(encoder->codecCtx));
					swr_free(&(encoder->swr_ctx));
					return HB_MEDIA_ERR_PARAMS_SET_FAILURE;
				}
				encoder->frame->data[0] = convert_data[0];
				int length = encoder->codecCtx->frame_size *
					av_get_bytes_per_sample(encoder->codecCtx->sample_fmt);
				for (chn = 1; chn < encoder->codecCtx->channels; chn++) {
					encoder->frame->data[chn] = convert_data[chn - 1] + length;
				}
			}
		} else {
			printf("%s Not support sample_fmt(%d)",
				TAG, (enum AVSampleFormat)encoder->sample_fmt);
			av_packet_unref(encoder->avpkt);
			avcodec_free_context(&(encoder->codecCtx));
			av_frame_free(&(encoder->frame));
			swr_free(&(encoder->swr_ctx));
			av_freep(&convert_data[0]);
			convert_data[0] = NULL;
			free(convert_data);
			convert_data = NULL;
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	encoder->avpkt = av_packet_alloc();
	if (!encoder->avpkt) {
		printf("%s failed to allocate memory for encoder->avpkt\n", TAG);
		av_packet_unref(encoder->avpkt);
		avcodec_free_context(&(encoder->codecCtx));
		av_frame_free(&(encoder->frame));
		swr_free(&(encoder->swr_ctx));
		if (encoder->sample_fmt != tmp_sample_fmt) {
			if (ENABLE_RESAMPLE == 1) {
				if (convert_data != NULL) {
					av_freep(&convert_data[0]);
				} else {
					return -1;
				}
				convert_data[0] = NULL;
				free(convert_data);
				convert_data = NULL;
			}
		}
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}

	if (encoder->frame) {
		encoder->frame->pts = encoder->pts;
		encoder->pts += encoder->frame->nb_samples;
	}

	/*
	* if audio_frame NULL, flush packet.
	*/
	AVFrame	*pFrame;
	pFrame = encoder->frame;
	if (audio_frame->size <= 0) {
		pFrame = NULL;
	}

	if (encoder->tag == 0) {
		ret = avcodec_send_frame(encoder->codecCtx, pFrame);
		if (pFrame == NULL) {
			encoder->tag = 1;
		}
		if (ret < 0) {
			printf("%s Error sending the frame to the encoder\n", TAG);
			av_packet_unref(encoder->avpkt);
			avcodec_free_context(&(encoder->codecCtx));
			av_frame_free(&(encoder->frame));
			swr_free(&(encoder->swr_ctx));
			if (encoder->sample_fmt != tmp_sample_fmt) {
				if (ENABLE_RESAMPLE == 1) {
					if (convert_data != NULL) {
						av_freep(&convert_data[0]);
					} else {
						return -1;
					}
					convert_data[0] = NULL;
					free(convert_data);
					convert_data = NULL;
				}
			}
			return HB_MEDIA_ERR_CODING_FAILED;
		}
	}
	ret = avcodec_receive_packet(encoder->codecCtx, encoder->avpkt);
	if (ret == AVERROR(EAGAIN)) {
		*outlen = 0;
		av_packet_unref(encoder->avpkt);
		av_packet_free(&encoder->avpkt);
		if (encoder->sample_fmt != tmp_sample_fmt) {
			if (ENABLE_RESAMPLE == 1) {
				if (convert_data != NULL) {
					av_freep(&convert_data[0]);
				} else {
					return -1;
				}
				convert_data[0] = NULL;
				free(convert_data);
				convert_data = NULL;
		}
		}
		return 0;
	} else if (ret == AVERROR_EOF) {
		/*
		* check in whether data exist in AVPacket
		*/
		audio_frame->frame_end = 1;
		*outlen = 0;
		av_packet_unref(encoder->avpkt);
		av_packet_free(&encoder->avpkt);
		if (encoder->sample_fmt != tmp_sample_fmt) {
			if (ENABLE_RESAMPLE == 1) {
				if (audio_frame->size > 0) {
					if (convert_data != NULL) {
						av_freep(&convert_data[0]);
					} else {
						return -1;
					}
					convert_data[0] = NULL;
					free(convert_data);
					convert_data = NULL;
				}
			}
		}
		return 0;
	} else if (ret < 0) {
		printf("%s Error encoding audio frame\n", TAG);
		av_packet_unref(encoder->avpkt);
		avcodec_free_context(&(encoder->codecCtx));
		swr_free(&(encoder->swr_ctx));
		if (encoder->sample_fmt != tmp_sample_fmt) {
			if (ENABLE_RESAMPLE == 1) {
				if (convert_data != NULL) {
					av_freep(&convert_data[0]);
				} else {
					return -1;
				}
				convert_data[0] = NULL;
				free(convert_data);
				convert_data = NULL;
			}
		}
		return HB_MEDIA_ERR_CODING_FAILED;
	}

	audio_frame->pts = encoder->avpkt->pts;

	if (encoder->codecCtx->profile < MC_AV_PROFILE_AAC_HE) {
		uint8_t *header = (uint8_t *)malloc(sizeof(uint8_t) * HEADER_LEN);
		if (!header) {
			printf("%s %s: failed to allocate memory for header\n", TAG, __func__);
			av_packet_unref(encoder->avpkt);
			avcodec_free_context(&(encoder->codecCtx));
			av_frame_free(&(encoder->frame));
			swr_free(&(encoder->swr_ctx));
			free(header);
			if (encoder->sample_fmt != tmp_sample_fmt) {
				if (ENABLE_RESAMPLE == 1) {
					if (convert_data != NULL) {
						av_freep(&convert_data[0]);
					} else {
						return -1;
					}
					convert_data[0] = NULL;
					free(convert_data);
					convert_data = NULL;
				}
			}
			ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
			return ret;
		}

		addADTSToPacket(encoder, header, encoder->avpkt->size);

		if (*outlen > encoder->avpkt->size + HEADER_LEN) {
			*outlen = encoder->avpkt->size + HEADER_LEN;
		}
		memcpy(outbuf, header, HEADER_LEN);
		memcpy(outbuf + HEADER_LEN, encoder->avpkt->data, (uint64_t)(*outlen));

		free(header);
	} else {
		memcpy(outbuf, encoder->avpkt->data, encoder->avpkt->size);
		*outlen = encoder->avpkt->size;
	}

	av_packet_unref(encoder->avpkt);
	av_packet_free(&encoder->avpkt);

	if (encoder->sample_fmt != tmp_sample_fmt) {
		if (ENABLE_RESAMPLE == 1) {
			if (audio_frame->size > 0) {
				if (convert_data != NULL) {
					av_freep(&convert_data[0]);
				} else {
					return -1;
				}
				convert_data[0] = NULL;
				free(convert_data);
				convert_data = NULL;
			}
		}
	}

	return 0;
}

int ff_audio_aac_close_encoder(void *ff_encoder) {
	ff_audio_aac_encode_t *encoder = (ff_audio_aac_encode_t *)ff_encoder;
	avcodec_free_context(&(encoder->codecCtx));
	avcodec_close(encoder->codecCtx);
	//av_freep(&(encoder->frame->data[0]));
	av_frame_free(&(encoder->frame));
	swr_free(&(encoder->swr_ctx));
	free(encoder);
	return 0;
}
