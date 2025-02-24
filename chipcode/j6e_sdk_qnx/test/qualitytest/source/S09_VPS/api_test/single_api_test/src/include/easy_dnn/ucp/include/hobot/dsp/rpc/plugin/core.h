// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef __HOBOT_NN_CORE_H_
#define __HOBOT_NN_CORE_H_

#include "hb_dsp.h"

#define HB_DSP_TENSOR_MAX_DIMENSIONS 8

typedef float float32_t;
typedef double float64_t;

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef enum {
  HB_DSP_TENSOR_TYPE_S8 = 0x01,
  HB_DSP_TENSOR_TYPE_S16 = 0x02,
  HB_DSP_TENSOR_TYPE_S32 = 0x03,
  HB_DSP_TENSOR_TYPE_F32 = 0x04,
} hbDSPDataType;

typedef struct {
  int32_t dimensionSize[HB_DSP_TENSOR_MAX_DIMENSIONS];
  int32_t numDimensions;
} hbDSPTensorShape;

/**
 * Tensor
 */
typedef struct {
  hbDSPTensorShape dataShape;
  // Tensor data type  int8_t | int16_t | int32_t | float_t : 1 | 2 | 3 | 4
  uint8_t dataType;
  // Physical address for tensor data
  uint64_t dataPhyAddr;
} hbDSPTensor;

typedef enum {
  // [0x400, 0x800) for neural network operators
  HB_DSP_RPC_CMD_NN_QUANTIZE = 0x401,
  HB_DSP_RPC_CMD_NN_DEQUANTIZE = 0x402,
} hbDSPNNCmd;

typedef struct {
  // Number channels of scale
  int32_t scaleChannel;
  // Number of zero point
  int32_t zeroPointChannel;
  // Physical address for scale data, data type must be float32_t
  uint64_t scalePhyAddr;
  // Physical address for zero point data, data type must be float32_t
  uint64_t zeroPointPhyAddr;
  // Minimum value for quantized value
  int32_t min;
  // Maximum value for quantized value
  int32_t max;
  // quantize axis, value[0,HB_DSP_TENSOR_MAX_DIMENSIONS - 1]
  uint8_t axis;
} hbDSPQuantizeParam;

typedef struct {
  // Number channels of scale
  int32_t scaleChannel;
  // Number of zero point
  int32_t zeroPointChannel;
  // Physical address for scale data, data type must be float32_t
  uint64_t scalePhyAddr;
  // Physical address for zero point data, data type must be same with input data type
  uint64_t zeroPointPhyAddr;
  // dequantize axis, value[0,HB_DSP_TENSOR_MAX_DIMENSIONS - 1]
  uint8_t axis;
} hbDSPDequantizeParam;

/**
 * quantize
 * @param[out] task
 * @param[inout] dstTs
 * @param[in] srcTs
 * @param[in] quantizeParam
 * @param[in] ctrlParam
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPQuantize(hbDSPTask_t *task, hbDSPTensor *dstTs, hbDSPTensor *srcTs,
                      hbDSPQuantizeParam *quantizeParam,
                      hbDSPRpcCtrlParam *ctrlParam);

/**
 * dequantize
 * @param[out] task
 * @param[inout] dstTs
 * @param[in] srcTs
 * @param[in] dequantizeParam
 * @param[in] ctrlParam
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPDequantize(hbDSPTask_t *task, hbDSPTensor *dstTs,
                        hbDSPTensor *srcTs,
                        hbDSPDequantizeParam *dequantizeParam,
                        hbDSPRpcCtrlParam *ctrlParam);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // __HOBOT_NN_CORE_H_
