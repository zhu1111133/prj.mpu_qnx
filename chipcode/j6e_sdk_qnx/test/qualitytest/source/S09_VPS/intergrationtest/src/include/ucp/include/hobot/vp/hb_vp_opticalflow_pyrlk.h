// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef VP_HB_VP_OPTICALFLOW_PYRLK_H_
#define VP_HB_VP_OPTICALFLOW_PYRLK_H_

#include "hb_vp.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define HB_VP_INITIALIZE_OPTICAL_FLOW_PARAM(param) \
  {                                                \
    (param)->levels = 5;                           \
    (param)->winSize = 7;                          \
    (param)->epsilon = 0;                          \
    (param)->maxIteration = 10;                    \
    (param)->confEnable = 1;                       \
    (param)->initMode = 0;                         \
    (param)->srcMode = 0;                          \
    (param)->harris.enable = 1;                    \
    (param)->harris.traceWeight = 10;              \
    (param)->harris.winSize = 3;                   \
    (param)->harris.threshold = 200;               \
  }

/**
 * Define corner harris detection parameters
 * 
 * traceWeight: trace weight
 * threshold: detection threshold
 * winSize: detection window size. 3 or 5
 * enable: enable harris detection. 1 enables, 0 disables
*/
typedef struct hbVPHarris {
  uint32_t traceWeight;
  uint32_t threshold;
  uint32_t winSize;
  uint8_t enable;
} hbVPHarris;

typedef struct hbVPSamplingParam {
  uint32_t srcStepW;
  uint32_t srcStepH;
  uint32_t dstStepW;
  uint32_t dstStepH;
} hbVPSamplingParam;

/**
 * Define the key points
 * 
 * x: x coordinate
 * y: y coordinate
 * status: the tracking state of each key point
 * lkofConf: optical flow confidence
 * harrisConf: corner harris confidence
*/
typedef struct hbVPKeyPoint {
  float x;
  float y;
  int32_t status;
  float lkofConf;
  float harrisConf;
} hbVPKeyPoint;

/**
 * Define OpticalFlowPyrLK parameter
 * 
 * levels: gaussian pyramid levels use.
 * winSize: window size
 * epsilon: termination threshold
 * maxIteration: iteration times
 * harris: corner harris detection parameters
 * confEnable: optical flow confidence output. 1 enables, 0 disables
 * initMode: 1 sample mode, 0 non-sample mode
 * srcMode: 1 prior value, 0 without prior value
 * sampleParam: sample mode parameter
*/
typedef struct hbVPLkofParam {
  uint32_t levels;
  uint32_t winSize;
  uint32_t epsilon;
  uint32_t maxIteration;
  hbVPHarris harris;
  uint8_t confEnable;
  uint8_t initMode;
  uint8_t srcMode;
  hbVPSamplingParam sampleParam;
} hbVPLkofParam;

/**
 * @brief Optical flow calculation
 * 
 * @param[in/out] taskHandle: return a pointer represent the task if success
 * @param[out] currPoints: pointer to the output key points array
 * @param[in] prevPym: pointer to previous gaussian pyramid image array 
 * @param[in] currPym: pointer to current gaussian pyramid image array 
 * @param[in] pymLevelNum: gaussian pyramid image array size
 * @param[in] roi: a roi area for optical flow calculation
 * @param[in] prevPoints: pointer to the previous key points array
 * @param[in] priorPoints: pointer to the prior key points array
 * @param[in] lkofParam: OpticalFlowPyrLK parameter
 * @return 0 if success, return defined error code otherwise
*/
int32_t hbVPOpticalFlowPyrLK(hbUCPTaskHandle_t *taskHandle,
                             hbVPArray *currPoints, hbVPImage const *prevPym,
                             hbVPImage const *currPym, int32_t pymLevelNum,
                             hbVPRoi const *roi, hbVPArray const *prevPoints,
                             hbVPArray const *priorPoints,
                             hbVPLkofParam const *lkofParam);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // VP_HB_VP_OPTICALFLOW_PYRLK_H_
