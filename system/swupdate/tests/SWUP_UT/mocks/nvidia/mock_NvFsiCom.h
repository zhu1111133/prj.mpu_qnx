#ifndef _MOCK_NVFSICOM_H_
#define _MOCK_NVFSICOM_H_

#include "gmock/gmock.h"

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/*
* data type to store FsiCom channel Id
*/
typedef uint8_t NvFsiComChId_t;

typedef uint8_t NvFsiHandleIndex;

typedef struct {
    uint8_t queue;
    uint8_t  recv_base;  // 64byte header + nFrames * frameSize
    uint8_t  send_base;  // 64byte header + nFrames * frameSize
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

class mock_NvFsiCom
{
public:
    MOCK_METHOD(int32_t, NvFsiComGetNodeInfo, (NvFsiComHandle_t *pHandle, uint8_t NumChannel, const char *compat));
    MOCK_METHOD(int32_t, NvFsiComInit, (NvFsiComHandle_t *pHandle, uint8_t NumChannel));
    MOCK_METHOD(int32_t, NvFsiComWrite, (NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes));
    MOCK_METHOD(int32_t, NvFsiComWaitForEvent, (NvFsiHandleIndex *Index));
    MOCK_METHOD(int32_t, NvFsiComRead, (NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes));
    MOCK_METHOD(int32_t, NvFsiComDeinit, (NvFsiComHandle_t*pHandle, uint8_t NumChannel));
};

#endif // _MOCK_NVFSICOM_H_