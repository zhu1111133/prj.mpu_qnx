// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_SRC_CV_FLIP_IVP_H_
#define _HB_DSP_SRC_CV_FLIP_IVP_H_

#include "core.h"

// TODO(@horizon.ai): manager data definition for arm/vdsp

// a copy here temporary for dev

typedef struct {
  // 0 means flipping around the x-axis and positive value (for example, 1)
  // means flipping around y-axis
  uint8_t flipMode;
} hbDSPFlipParam;

struct FlipSpec {
  hbDSPImage src_img;
  hbDSPImage dst_img;
  hbDSPFlipParam flip_param;
};

#endif  // _HB_DSP_SRC_CV_FLIP_IVP_H_
