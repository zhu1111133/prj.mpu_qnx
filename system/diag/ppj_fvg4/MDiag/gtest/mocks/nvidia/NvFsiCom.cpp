#include "NvFsiCom.h"

#ifdef __cplusplus
extern "C" {
#endif

mock_NvFsiCom *gFsiCom = nullptr;

int32_t NvFsiComGetNodeInfo(NvFsiComHandle_t *pHandle, uint8_t NumChannel, const char *compat)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComGetNodeInfo(pHandle, NumChannel, compat);
    else
        return -1;
}

int32_t NvFsiComInit(NvFsiComHandle_t *pHandle, uint8_t NumChannel)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComInit(pHandle, NumChannel);
    else
        return -1;
}

int32_t NvFsiComWrite(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComWrite(pHandle, buff, size, bytes);
    else
        return -1;

}

int32_t NvFsiComWaitForEvent(NvFsiHandleIndex *Index)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComWaitForEvent(Index);
    else
        return -1;
}

int32_t NvFsiComRead(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComRead(pHandle, buff, size, bytes);
    else
        return -1;
}

int32_t NvFsiComDeinit(NvFsiComHandle_t*pHandle, uint8_t NumChannel)
{
    if(gFsiCom)
        return gFsiCom->NvFsiComDeinit(pHandle, NumChannel);
    else
        return -1;
}

#ifdef __cplusplus
 }
#endif