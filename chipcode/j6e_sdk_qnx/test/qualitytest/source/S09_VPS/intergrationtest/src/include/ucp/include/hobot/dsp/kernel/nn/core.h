// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef __HB_DSP_NN_CORE_H_
#define __HB_DSP_NN_CORE_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef enum {
  // [0x400, 0x800) for neural network operators
  HB_DSP_RPC_CMD_NN_QUANTIZE = 0x401,
  HB_DSP_RPC_CMD_NN_DEQUANTIZE = 0x402,
} hbDSPNNCmd;

#define HB_DSP_REGISTER_NN_QUANTIZE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_NN_QUANTIZE, hb_dsp_quantize, 0);
#define HB_DSP_REGISTER_NN_DEQUANTIZE \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_NN_DEQUANTIZE, hb_dsp_dequantize, 0);

#define HB_DSP_REGISTER_NN_ALL                                        \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_NN_QUANTIZE, hb_dsp_quantize, 0); \
  hb_dsp_register_fn(HB_DSP_RPC_CMD_NN_DEQUANTIZE, hb_dsp_dequantize, 0);

/**
 * Dsp quantize API
 * @param[in] quantize_spec quantize_spec spec, type is (quantize_spec *)
 * @param[in] non Unused parameters
 * @param[in] tm Global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_quantize(void *quantize_spec, void *non, void *tm);

/**
 * Dsp dequantize API
 * @param[in] dequantize_spec dequantize_spec spec, type is (dequantize_spec *)
 * @param[in] non Unused parameters
 * @param[in] tm Global tile manager
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_dequantize(void *dequantize_spec, void *non, void *tm);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // __HB_DSP_NN_CORE_H_
