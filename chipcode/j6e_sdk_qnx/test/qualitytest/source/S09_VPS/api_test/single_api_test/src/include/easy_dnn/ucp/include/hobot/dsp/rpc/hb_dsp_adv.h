// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_ADV_H_
#define _HB_DSP_ADV_H_

#include "hb_sys.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

/**
 * Enable rpc service (connect to vdsp & provide rpc service)
 *
 * By default, the system will automatically attempt to (may retry many times)
 *  enable the rpc service during initialization. You can also manually enable
 *  it when the service is disabled.
 * @param[in] dspCoreId
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPEnableRPC(int32_t dspCoreId);

/**
 * Disable rpc service (disconnect with vdsp & and stop rpc service)
 *
 * It will try to reconnect with dsp all the time if VDSP is unavailable and
 *  service is enabled, you can manually stop these operations.
 *
 * Note: RPC tasks that try to dispatch to the vdsp will failed with error code
 * `HB_DSP_DSP_UNAVAILABLE`
 *
 * @param[out] enabled
 * @param[in] dspCoreId
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPDisableRPC(int dspCoreId);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // _HB_DSP_ADV_H_
