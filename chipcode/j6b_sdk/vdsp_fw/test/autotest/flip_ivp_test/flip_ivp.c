// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#include "flip_ivp.h"

#include <stdint.h>
#include <string.h>

#include "hb_vdsp_log.h"
// #include "xcv_api.h"
#include "xvf_api_ref.h"
// xvfFlipVertical_API_T & xvfFlipHorizontal_API_T definitions are exactly the
//  same using macro to handle assignment

#define SETUP_PARAM_FLIP_Y(param, src, dst)                  \
  {                                                          \
    uint8_t *src_data = (uint8_t *)(src)->dataVirAddr;       \
    uint8_t *dst_data = (uint8_t *)(dst)->dataVirAddr;       \
    (param)->src = (void *)src_data;                         \
    (param)->dst = (void *)dst_data;                         \
    (param)->srcHeight = (src)->height;                      \
    (param)->dstHeight = (dst)->height;                      \
    (param)->srcWidth = (src)->width;                        \
    (param)->dstWidth = (dst)->width;                        \
    (param)->srcPitch = (src)->stride;                       \
    (param)->dstPitch = (dst)->stride;                       \
    (param)->bytesPerPel = 1;                                \
    (param)->borderType = FRAME_ZERO_PADDING;                \
    (param)->tileWidth = 192;                                \
    (param)->tileHeight = 192;                               \
  }

#define SETUP_PARAM_FLIP_UV(param, src, dst)                            \
  {                                                                     \
    uint8_t *src_data = src->uvVirAddr;				                    \
    uint8_t *dst_data = dst->uvVirAddr;				                    \
    (param)->src = (void *)src_data;                                    \
    (param)->dst = (void *)dst_data;                                    \
    (param)->srcHeight = (src->height + 1) >> 1 /*can be odd numbers*/; \
    (param)->dstHeight = (dst->height + 1) >> 1 /*can be odd numbers*/; \
    (param)->srcWidth = (src->width + 1) >> 1 /*can be odd numbers*/;   \
    (param)->dstWidth = (dst->width + 1) >> 1 /*can be odd numbers*/;   \
    (param)->srcPitch = (src->uvStride) >> 1 /*must be even number*/;   \
    (param)->dstPitch = (dst->uvStride) >> 1 /*must be even number*/;   \
    (param)->bytesPerPel = 2;                                           \
    (param)->borderType = FRAME_ZERO_PADDING;                           \
    (param)->tileWidth = 192;                                           \
    (param)->tileHeight = 64;                                           \
  }

int hb_dsp_flip(void *flip_spec, void *non, void *tm) {
  // ignore parameters validation, handle in arm side already
  struct FlipSpec spec;
  memcpy(&spec, flip_spec, sizeof(struct FlipSpec));

  hbDSPImage *src = &spec.src_img;
  hbDSPImage *dst = &spec.dst_img;
  hbDSPFlipParam *param = &spec.flip_param;

//   DSP_INFO("src: { %s }", Image2Str(src).c_str());
//   DSP_INFO("dst: { %s }", Image2Str(dst).c_str());
  DSP_DBG("mode: { %d }\n", param->flipMode);

  // only support Y and NV12 format
  int32_t code = 0;
  if (param->flipMode == 0) {
	xvfFlipVertical_API_T flip_param;
	SETUP_PARAM_FLIP_Y(&flip_param, src, dst);
	DSP_DBG("xvfFlipVertical_ref 0x%x 0x%x, 0x%x 0x%x\n", flip_param.src, flip_param.dst, flip_param.srcHeight, flip_param.srcWidth);
	code = xvfFlipVertical_ref(&flip_param);
	// code = xvfFlipVertical(&xvTMobj, &flip_param);
	DSP_DBG("xvfFlipVertical_ref y result run { %d }\n", code);
#if 0
	if ((code == 0) && (src->imageFormat == HB_DSP_IMAGE_FORMAT_NV12)) {
		SETUP_PARAM_FLIP_UV(&flip_param, src, dst);
		code = xvfFlipVertical_ref(&flip_param);
		// code = xvfFlipVertical(&xvTMobj, &flip_param);
		DSP_INFO("xvfFlipVertical_ref uv result run { %d }\n", code);
	}
#endif
  } else {
	xvfFlipHorizontal_API_T flip_param;
	SETUP_PARAM_FLIP_Y(&flip_param, src, dst);
	DSP_DBG("xvfFlipHorizontal_ref 0x%x 0x%x, 0x%x 0x%x\n", flip_param.src, flip_param.dst, flip_param.srcHeight, flip_param.srcWidth);
	code = xvfFlipHorizontal_ref(&flip_param);
	// code = xvfFlipHorizontal(&xvTMobj, &flip_param);
	DSP_DBG("xvfFlipHorizontal_ref y result is { %d }\n", code);
#if 0
	if ((code == 0) && (src->imageFormat == HB_DSP_IMAGE_FORMAT_NV12)) {
		SETUP_PARAM_FLIP_UV(&flip_param, src, dst);
		code = xvfFlipHorizontal_ref(&flip_param);
		// code = xvfFlipHorizontal(&xvTMobj, &flip_param);
		DSP_INFO("xvfFlipHorizontal_ref uv result is { %d }\n", code);
	}
#endif
  }
  return code;
}
