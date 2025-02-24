// Copyright (c) 2020 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_TILE_MANAGER_H_
#define _HB_TILE_MANAGER_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hb_dsp_def.h"
#include "tileManager.h"

/**
 * Get global TileManager
 * @return Global TileManager
 */
xvTileManager *hb_get_global_tm();

/**
 * Init dsp global tile manager
 * @param[in] dram0_pool: dram0 memory point
 * @param[in] dram0_pool_size: dram0 memory size
 * @param[in] dram1_pool: dram1 memory point
 * @param[in] dram1_pool_size: dram1 memory size
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_init_global_tm(void *dram0_pool,
                          int dram0_pool_size,
                          void *dram1_pool,
                          int dram1_pool_size);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif  // _HB_TILE_MANAGER_H_
