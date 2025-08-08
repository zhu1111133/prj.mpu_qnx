// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_SRC_CV_CORE_H_
#define _HB_DSP_SRC_CV_CORE_H_

// #include <sstream>
// #include <string>

#include "tileManager.h"
// extern "C" {
#include "tileManager_FIK_api.h"
// }
// #include "cv/core.h"
// #include "hb_dsp_common.h"
// #include "hb_dsp_tm.h"
#include "xi_tile_manager.h"

extern xvTileManager xvTMobj;

#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)

#define MAX_KELEMENTS 9 * 9

typedef float float32_t;
typedef double float64_t;

// TODO(@horizon.ai): manager data definition for arm/vdsp

// a copy here temporary for dev

/**
 * Image format
 */
typedef enum {
  HB_DSP_IMAGE_FORMAT_Y = 0,
  HB_DSP_IMAGE_FORMAT_NV12,     /*YYYYYYYY... UVUV...*/
  HB_DSP_IMAGE_FORMAT_RGB_P,    /*RRRR...GGGG...BBBB...*/
  HB_DSP_IMAGE_FORMAT_RGB,      /*RGBRGBRGB...(C3) or RGB_RGB_RGB_...(C4)*/
  HB_DSP_IMAGE_FORMAT_BGR_P,    /*BBBB...GGGG...RRRR*/
  HB_DSP_IMAGE_FORMAT_BGR,      /*BGRBGRBGR...(C3) or BGR_BGR_BGR_...(C4)*/
  HB_DSP_IMAGE_FORMAT_YUV444,   /*YUVYUVYUV... or YUV_YUV_YUV_...*/
  HB_DSP_IMAGE_FORMAT_YUV444_P, /*YYYY...UUUU...VVVV...*/
  HB_DSP_IMAGE_FORMAT_YUV420    /*YYYY...U...V...*/
} hbDSPImageFormat;

typedef enum {
  HB_DSP_IMAGE_TYPE_U8C1 = 0,
  HB_DSP_IMAGE_TYPE_U8C3,
  HB_DSP_IMAGE_TYPE_U8C4,
  HB_DSP_IMAGE_TYPE_S16C1,
  HB_DSP_IMAGE_TYPE_S16C2,
  HB_DSP_IMAGE_TYPE_S32C1,
  HB_DSP_IMAGE_TYPE_F32C1
} hbDSPImageType;
/**
 * Image
 */
typedef struct {
  // image format
  uint8_t imageFormat;
  // image depth and channel .eg: For HB_DSP_IMAGE_FORMAT_RGB, channel = 3
  // which imageType shoud be HB_DSP_IMAGE_TYPE_U8C3, channel may > 3 which
  // means there exist extra space for alignment requirements, imageType
  // should be HB_DSP_IMAGE_TYPE_U8C4 (RRR_ GGG_ BBB_).
  uint8_t imageType;
  // image width
  int32_t width;
  // image height
  int32_t height;
  // image stride, measured in bytes
  int32_t stride;
  // virtual address for image data
  uint64_t dataVirAddr;  // 8 bytes for void* on arm64 but 4 bytes on vdsp
  // physical address for image data
  uint64_t dataPhyAddr;
  // for uv data when image types is `HB_IMAGE_TYPE_NV12`
  uint64_t uvVirAddr;  // 8 bytes for void* on arm64 but 4 bytes on vdsp
  // for uv data when image type is `HB_IMAGE_TYPE_NV12`
  uint64_t uvPhyAddr;
  // for uv data when image type is `HB_IMAGE_TYPE_NV12`
  int32_t uvStride;
} hbDSPImage;

typedef struct {
  xi_frame input_frame;
  xi_frame output_frame;
} hbCommonArg;

typedef struct {
  xi_tile src_tile;
  xi_tile dst_tile;
} hbTileArgs;

// inline std::string Image2Str(hbDSPImage *image) {
//   std::stringstream ss;
//   ss << "format:" << (int)image->imageFormat
//      << ", type:" << (int)image->imageType << ", width:" << image->width
//      << ", height:" << image->height << ", stride:" << image->stride
//      << ", data vir addr: 0x" << std::hex << (uint64_t)image->dataVirAddr
//      << ", data phy addr: 0x" << std::hex << image->dataPhyAddr;
//   if (image->imageFormat == HB_DSP_IMAGE_FORMAT_NV12) {
//     ss << ", uv width:" << std::dec << ((image->width + 1) >> 1)
//        << ", uv height:" << std::dec << ((image->height + 1) >> 1)
//        << ", uv stride:" << std::dec << image->uvStride << ", uv vir addr: 0x"
//        << std::hex << (uint64_t)image->uvVirAddr << ", uv phy addr: 0x"
//        << std::hex << image->uvPhyAddr;
//   }
//   return ss.str();
// }

inline int64_t ImageSize(hbDSPImage *image) {
  if (image->imageFormat == HB_DSP_IMAGE_FORMAT_YUV420) {
    return image->height * image->stride * 3 / 2;
  } else {
    return image->height * image->stride;
  }
  return 0;
}

inline int32_t NV12ImageUVSize(hbDSPImage *image) {
  // width & height can be odd numbers
  // actually the width of uv is (w+1)/2, and height is (h+1)/2
  return image->uvStride * ((image->height + 1) >> 1);
}
#endif  // _HB_DSP_SRC_CV_CORE_H_
