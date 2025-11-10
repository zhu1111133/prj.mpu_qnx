/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stddef.h>
#include "media_codec_descriptor.h"

static const media_codec_profile_t h264_profiles[] = {
	{MC_AV_PROFILE_H264_BASELINE, "Baseline"},
	{MC_AV_PROFILE_H264_CONSTRAINED_BASELINE, "Constrained Baseline"},
	{MC_AV_PROFILE_H264_MAIN, "Main"},
	{MC_AV_PROFILE_H264_HIGH, "High"},
	{MC_AV_PROFILE_H264_HIGH_10, "High 10"},
	{MC_AV_PROFILE_UNKNOWN},
};
static const media_codec_profile_t h265_profiles[] = {
	{MC_AV_PROFILE_HEVC_MAIN, "Main"},
	{MC_AV_PROFILE_HEVC_MAIN_10, "Main 10"},
	{MC_AV_PROFILE_HEVC_MAIN_STILL_PICTURE, "Main Still Picture"},
	{MC_AV_PROFILE_UNKNOWN},
};
static const media_codec_profile_t mc_aac_profiles[] = {
	{MC_AV_PROFILE_AAC_LOW, "LC"},
	{MC_AV_PROFILE_AAC_HE, "HE-AAC"},
	{MC_AV_PROFILE_AAC_HE_V2, "HE-AACv2"},
	{MC_AV_PROFILE_AAC_LD, "LD"},
	{MC_AV_PROFILE_AAC_ELD, "ELD"},
	{MC_AV_PROFILE_AAC_MAIN, "Main"},
	{MC_AV_PROFILE_AAC_SSR, "SSR"},
	{MC_AV_PROFILE_AAC_LTP, "LTP"},
	{MC_AV_PROFILE_UNKNOWN},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const media_codec_descriptor_t codec_descriptors[] = {
	/* video codecs */
	{
	 .id = MEDIA_CODEC_ID_H264,
	 .mode = MC_HARDWARE,
	 .name = "h264",
	 .long_name = "H.264 / AVC / MPEG-4 AVC / MPEG-4 part 10",
	 .mime_types = "video/avc",
	 .profiles = h264_profiles,
	},
	{
	 .id = MEDIA_CODEC_ID_H265,
	 .mode = MC_HARDWARE,
	 .name = "h265",
	 .long_name = "H.265 / HEVC (High Efficiency Video Coding)",
	 .mime_types = "video/hevc",
	 .profiles = h265_profiles,
	},
	{
	 .id = MEDIA_CODEC_ID_MJPEG,
	 .mode = MC_HARDWARE,
	 .name = "mjpeg",
	 .long_name = "Motion JPEG",
	 .mime_types = "image/jpeg",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_JPEG,
	 .mode = MC_HARDWARE,
	 .name = "jpeg",
	 .long_name = "JPEG",
	 .mime_types = "image/jpeg",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_AAC,
	 .mode = MC_SOFTWARE,
	 .name = "aac",
	 .long_name = "AAC (Advanced Audio Coding)",
	 .mime_types = "audio/aac",
	 .profiles = mc_aac_profiles,
	},
	{
	 .id = MEDIA_CODEC_ID_FLAC,
	 .mode = MC_SOFTWARE,
	 .name = "flac",
	 .long_name = "FLAC (Free Lossless Audio Codec)",
	 .mime_types = "audio/flac",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_PCM_MULAW,
	 .mode = MC_SOFTWARE,
	 .name = "mulaw",
	 .long_name = "PCM mu-law",
	 .mime_types = "audio/pcm",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_PCM_ALAW,
	 .mode = MC_SOFTWARE,
	 .name = "alaw",
	 .long_name = "PCM A-law",
	 .mime_types = "audio/pcm",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_ADPCM_G726,
	 .mode = MC_SOFTWARE,
	 .name = "g726",
	 .long_name = "G.726 ADPCM",
	 .mime_types = "audio/g726",
	 .profiles = NULL,
	},
	{
	 .id = MEDIA_CODEC_ID_ADPCM,
	 .mode = MC_SOFTWARE,
	 .name = "adpcm",
	 .long_name = "ADPCM IMA WAV",
	 .mime_types = "audio/adpcm",
	 .profiles = NULL,
	},
};

const media_codec_descriptor_t *mc_desc_get_desc(media_codec_id_t codec_id)
{
	size_t i = 0;
	size_t total_codec = HB_ARRAY_ELEMS((codec_descriptors));
	for (i = 0; i < total_codec; i++) {
		if (codec_descriptors[i].id == codec_id) {
			return &codec_descriptors[i];
		}
	}
	return NULL;
}
