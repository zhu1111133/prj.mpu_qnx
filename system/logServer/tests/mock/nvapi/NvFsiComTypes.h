/*
 * Copyright (c) 2021-2022, NVIDIA CORPORATION.  All rights reserved.
 *
 * NVIDIA CORPORATION and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA CORPORATION is strictly prohibited.
 */

/**
 * @file NvFsiComTypes.h
 * @brief NvFsiCom data types
 */

#ifndef NVFSICOMTYPES_H
#define NVFSICOMTYPES_H

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
// #include <sivc-instance.h>

/* FsiCom Header size for Data length */
#define NVFSICOM_HEADER_LEN 4U

/*
* data type to store FsiCom channel Id
*/
typedef uint8_t NvFsiComChId_t;

typedef uint8_t NvFsiHandleIndex;

struct sivc_queue {

};

typedef struct {
  struct sivc_queue queue;
  uintptr_t  recv_base;  // 64byte header + nFrames * frameSize
  uintptr_t  send_base;  // 64byte header + nFrames * frameSize
  uint32_t nFrames;       // Total no. of frames
  uint32_t FrameSize;     // No. of bytes in a Frame
} IvcChConfig_t;

#pragma pack(push,1)

/*
* data type to store FsiCom channel handle
*/
typedef struct NvFsiComHandle
{
  NvFsiComChId_t ChId;
  IvcChConfig_t IvcQueue;
} NvFsiComHandle_t;

#pragma pack(pop)
#endif
