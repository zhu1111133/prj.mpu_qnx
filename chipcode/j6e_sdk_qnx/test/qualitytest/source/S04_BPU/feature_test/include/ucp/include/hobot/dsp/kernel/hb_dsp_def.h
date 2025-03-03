// Copyright (c) 2020 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_DEF_H_
#define _HB_DSP_DEF_H_

#include <stdint.h>
#include <xtensa/tie/xt_ivpn.h>
#include <xtensa/tie/xt_timer.h>

#define HB_ALIGN(x) __attribute__((aligned(x)))
#define HB_ALIGN16 HB_ALIGN(16)
#define HB_ALIGN32 HB_ALIGN(32)
#define HB_ALIGN64 HB_ALIGN(64)

#define _HB_LOCAL_DRAM0_ __attribute__((section(".dram0.data")))
#define _HB_LOCAL_DRAM1_ __attribute__((section(".dram1.data")))
#define _HB_LOCAL_IRAM_ __attribute__((section(".iram0.text")))

#define IVP_SIMD_WIDTH XCHAL_IVPN_SIMD_WIDTH
#define IVP_SIMD_WIDTH_LOG2 5

#define KB(n) (n << 10)
#define HB_DSP_DRAM0_POOL_SIZE (KB(64))
#define HB_DSP_DRAM1_POOL_SIZE (KB(64))
#define HB_DSP_DMA_DESCR_CNT (32)
#define HB_DSP_MAX_PIF (32)
#define HB_DSP_INT_ON_COMPLETION (1)
#define HB_DSP_HAVE_HISTOGRAM 1

#define HB_DSP_TIME_STAMP(cyc_cnt) (cyc_cnt) = XT_RSR_CCOUNT()

typedef int32_t HB_ERR_TYPE;

// error codes the same to cadence
#define HB_ERR_OK 0          // no error
#define HB_ERR_IALIGNMENT 1  // input alignment requirements are not satisfied
#define HB_ERR_OALIGNMENT 2  // output alignment requirements are not satisfied
#define HB_ERR_MALIGNMENT \
  3                        // same modulo alignment requirement is not satisfied
#define HB_ERR_BADARG 4    // arguments are somehow invalid
#define HB_ERR_MEMLOCAL 5  // tile is not placed in local memory
#define HB_ERR_INPLACE 6   // inplace operation is not supported
#define HB_ERR_EDGE 7      // edge extension size is too small
#define HB_ERR_DATASIZE \
  8  // input/output tile size is too small or too big or otherwise inconsistent
#define HB_ERR_TMPSIZE \
  9  // temporary tile size is too small or otherwise inconsistent
#define HB_ERR_KSIZE 10  // filer kernel size is not supported
#define HB_ERR_NORM 11   // invalid normalization divisor or shift value
#define HB_ERR_COORD 12  // invalid coordinates
#define HB_ERR_BADTRANSFORM \
  13                       // the transform is singular or otherwise invalid
#define HB_ERR_NULLARG 14  // one of required arguments is null
#define HB_ERR_THRESH_INVALID 15  // threshold value is somehow invalid
#define HB_ERR_SCALE 16           // provided scale factor is not supported
#define HB_ERR_OVERFLOW 17        // tile size can lead to sum overflow
#define HB_ERR_NOTIMPLEMENTED \
  18  // the requested functionality is absent in current version
#define HB_ERR_CHANNEL_INVALID 19  // invalid channel number
#define HB_ERR_DATATYPE 20         // argument has invalid data type
#define HB_ERR_NO_VARIANT 21       // No suitable variant found for the function
#define HB_ERR_MATRIX_ESTIMATE_FAIL 22  // matrix estimate failed

#define HB_ERR_LAST 200

// error code define by hobot
#define HB_ERR_INVALID_ARGUMENT -7000001  // invalid argument
#define HB_ERR_MEM_ALLOC_FAIL -7000002    // malloc failed
#define HB_ERR_TASK_TIME_OUT -7000003     // task timeout
#define HB_ERR_CMD_UNAVAILABLE -7000004   // rpc cmd invalid
#define HB_ERR_DSP_UNAVAILABLE -7000005   // dsp unavailable
#define HB_ERR_TASK_RUN_FAIL -7000006     // run task failed
#define HB_ERR_OP_NOT_REGISTER -7000007   // op not register
#define HB_ERR_MMAP_FAILED -7000008       // mmap failed
#define HB_ERR_XV_ALLOC_FAILED -7000009   // xv alloc failed
#define HB_ERR_XV_FREE_FAILED -7000010    // xv free failed
#define HB_ERR_IDMA_COPY_FAILED -7000011  // idma copy failed
#define HB_ERR_IDMA_BAD_INIT -7000012     // idma bad init

#define HB_DSP_OFFSET_PTR_NX8(ptr, row, stride, col) \
  ((xb_vecNx8*)((int8_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_NX8U(ptr, row, stride, col) \
  ((xb_vecNx8U*)((uint8_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_2NX8(ptr, row, stride, col) \
  ((xb_vec2Nx8*)((int8_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_2NX8U(ptr, row, stride, col) \
  ((xb_vec2Nx8U*)((uint8_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_N_2X16(ptr, row, stride, col) \
  ((xb_vecN_2x16*)((int16_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_NX16(ptr, row, stride, col) \
  ((xb_vecNx16*)((int16_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_NX16U(ptr, row, stride, col) \
  ((xb_vecNx16U*)((uint16_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_N_2X32(ptr, row, stride, col) \
  ((xb_vecN_2x32v*)((int32_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_N_2X32U(ptr, row, stride, col) \
  ((xb_vecN_2x32Uv*)((uint32_t*)(ptr) + (col) + (row) * (stride)))
#define HB_DSP_OFFSET_PTR_N_2X32F(ptr, row, stride, col) \
  ((xb_vecN_2xf32*)((float*)(ptr) + (col) + (row) * (stride)))

#endif  // _HB_DSP_DEF_H_
