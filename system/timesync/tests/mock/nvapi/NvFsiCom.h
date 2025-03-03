#ifndef _NVFSICOM_H_
#define _NVFSICOM_H_

#include "NvFsiComTypes.h"

extern int mock_get_node_flag;
extern int mock_com_init_flag;
extern int mock_wait_for_flag;
extern int mock_read_flag;

#ifdef __cplusplus
extern "C" {
#endif

int32_t NvFsiComGetNodeInfo(NvFsiComHandle_t *pHandle, uint8_t NumChannel, const char *compat);
int32_t NvFsiComInit(NvFsiComHandle_t *pHandle, uint8_t NumChannel);
int32_t NvFsiComWrite(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes);
int32_t NvFsiComWaitForEvent(NvFsiHandleIndex *Index);
int32_t NvFsiComRead(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes);
int32_t NvFsiComDeinit(NvFsiComHandle_t*pHandle, uint8_t NumChannel);

#ifdef __cplusplus
    }
#endif

#endif // _NVFSICOM_H_