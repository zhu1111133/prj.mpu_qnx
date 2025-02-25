#include "NvFsiCom.h"

int mock_get_node_flag = 0;
int mock_com_init_flag = 0;
int mock_wait_for_flag = 0;
int mock_read_flag = 0;
#include "stdio.h"

#ifdef __cplusplus
extern "C" {
#endif

int32_t NvFsiComGetNodeInfo(NvFsiComHandle_t *pHandle, uint8_t NumChannel, const char *compat)
{
    if (mock_get_node_flag == 1)
    {
        pHandle = new NvFsiComHandle_t();
        return 0;
    }
    return -1;
}

int32_t NvFsiComInit(NvFsiComHandle_t *pHandle, uint8_t NumChannel)
{
    if (mock_com_init_flag == 1)
    {
        pHandle->ChId = NumChannel;
        return 0;
    } else if (mock_com_init_flag == 2)
    {
        pHandle->ChId = NumChannel;
        return -16; // EBUSY
    }
    return -1;
}

int32_t NvFsiComWrite(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes)
{
    return -1;
}

int32_t NvFsiComWaitForEvent(NvFsiHandleIndex *Index)
{
    if (mock_wait_for_flag == 1)
    {
        return 0;
    }
    return -1;
}

int32_t NvFsiComRead(NvFsiComHandle_t *pHandle, void *buff, uint32_t size, uint32_t *bytes)
{
    if (mock_read_flag == 1)
    {
        return 1;
    }
    if (mock_read_flag == 2)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 10;
        buff_t[1] = 1;//buff size=1*16*16+10 = 266
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;

        for(int i = 6;i<300;i++)
        {
            buff_t[i] = 'a';
        }
        buff_t[2+3+31-4] = 10;
        buff_t[2+3+31-4 + 1] = 0;//payload len = 0*16*16+10=10

        return 0;
    }
    if (mock_read_flag == 3)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 3;
        buff_t[1] = 0;
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;

        return 0;
    }
    if (mock_read_flag == 4)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 10;
        buff_t[1] = 1;//buff size=1*16*16+10 = 266
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;
   
        buff_t[2+3+31-4] = 10;
        buff_t[2+3+31-4 + 1] = 1;//payload len = 1*16*16+10=266
        return 0;
    }

    if (mock_read_flag == 5)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 100;
        buff_t[1] = 0;//buff size=100
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;
   
        buff_t[2+3+31-4] = 200;
        buff_t[2+3+31-4 + 1] = 0;//payload len = 0*16*16+20=200
        return 0;
    }

    if (mock_read_flag == 6)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 10;
        buff_t[1] = 1;
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;

        for(int i = 6;i<300;i++)
        {
            buff_t[i] = 'a';
        }
        buff_t[2+3+31-4] = 10;
        buff_t[2+3+31-4 + 1] = 0;//payload len = 0*16*16+10=10

        buff_t[2+8+1] = 0;
        
        //buff_t[2+18+1] = 0;
        
        //buff_t[2+22+1] = 0;
        return 0;
    }
        if (mock_read_flag == 7)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 10;
        buff_t[1] = 1;
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;

        for(int i = 6;i<300;i++)
        {
            buff_t[i] = 'a';
        }
        buff_t[2+3+31-4] = 10;
        buff_t[2+3+31-4 + 1] = 0;//payload len = 0*16*16+10=10

        buff_t[2+18+1] = 0;

        return 0;
    }

    if (mock_read_flag == 8)
    {
        uint8_t *buff_t = (uint8_t*)buff;
        buff_t[0] = 10;
        buff_t[1] = 1;
        buff_t[2] = 'D';
        buff_t[3] = 'L';
        buff_t[4] = 'S';
        buff_t[5] = 0x01;

        for(int i = 6;i<300;i++)
        {
            buff_t[i] = 'a';
        }
        buff_t[2+3+31-4] = 10;
        buff_t[2+3+31-4 + 1] = 0;//payload len = 0*16*16+10=10

        buff_t[2+22+1] = 0;
        return 0;
    }
    return -1;
}

int32_t NvFsiComDeinit(NvFsiComHandle_t*pHandle, uint8_t NumChannel)
{
    return -1;
}

#ifdef __cplusplus
 }
#endif