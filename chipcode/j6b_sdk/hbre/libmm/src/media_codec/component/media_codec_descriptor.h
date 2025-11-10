/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEDIA_CODEC_DESCRIPTOR_H
#define HB_MEDIA_CODEC_DESCRIPTOR_H

#include "hb_media_codec.h"

#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */

	const media_codec_descriptor_t *mc_desc_get_desc(media_codec_id_t codec_id);

#ifdef __cplusplus
}
#endif				/* __cplusplus */
#endif				/* HB_MEDIA_CODEC_DESCRIPTOR_H */
