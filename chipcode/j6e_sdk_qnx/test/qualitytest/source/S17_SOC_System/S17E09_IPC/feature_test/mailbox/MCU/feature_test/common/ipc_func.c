

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc.h"
#include <stdio.h>
#include "FreeRTOS.h"
// #include "task.h"
// #include "queue.h"
// #include "timers.h"
// #include "semphr.h"
#include "Uart.h"
#include "ipc_func.h"

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define MS_TO_TICK(ms) ((ms / portTICK_PERIOD_MS))
#define Delay(x)       vTaskDelay(MS_TO_TICK(x))
#define Sec(x)         500 * x
#define IPC_VENDOR_ID_C                (66U)
#define IPC_MODULE_ID_C                (255U)
#define IPC_SW_MAJOR_VERSION_C         (1U)
#define IPC_SW_MINOR_VERSION_C         (0U)
#define IPC_SW_PATCH_VERSION_C         (0U)
#define TIME
/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/
/* Check if current file and IPC header file are of the same vendor */
#if (IPC_VENDOR_ID_C != IPC_VENDOR_ID)
//     #error "IPC.c and IPC.h have different vendor ids"
#endif

/* Check if current file and IPC header file are of the same Software version */
#if ((IPC_SW_MAJOR_VERSION_C != IPC_SW_MAJOR_VERSION) || \
     (IPC_SW_MINOR_VERSION_C != IPC_SW_MINOR_VERSION) || \
     (IPC_SW_PATCH_VERSION_C != IPC_SW_PATCH_VERSION)    \
    )
//    #error "Software Version Numbers of IPC.c and IPC.h are different"
#endif

/*======================================================================================================================
 *                                                    LOCAL MACROS
======================================================================================================================*/
#define IPC_REMOTE_RECV_SIZE (4U)
#define IPC_LOCAL_RECV_SIZE (4U)
#define IPC_MDMA_SEND_TIMEOUT (0xFFFFFFFF)
/*======================================================================================================================
 *                                     LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
extern Ipc_ConfigType Ipc_gConfig;
boolean Ipc_GetIrqFromAcore = FALSE;

/*======================================================================================================================
 *                                                 PRIVATE CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE VARIABLES
======================================================================================================================*/
static boolean Instance0_start_Send = FALSE;
uint8 Ipc_RemoteRecvBuf[IPC_REMOTE_RECV_SIZE] = {0};
uint8 Ipc_LocalRecvBuf[IPC_LOCAL_RECV_SIZE] = {0};
const void *SendDoneCallbackArgument;
const void *ReceiveCallbackArgument;
uint64 CFG_BUF_SIZE = 1024;
uint8 mode = 0;

/*======================================================================================================================
 *                                            VARIABLE DEFINITION
======================================================================================================================*/

/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
static const uint32 crcTable[256] = {
    0x00000000, 0x04C11DB7, 0x09823B6E, 0x0D4326D9, 0x130476DC, 0x17C56B6B, 0x1A864DB2, 0x1E475005,
    0x2608EDB8, 0x22C9F00F, 0x2F8AD6D6, 0x2B4BCB61, 0x350C9B64, 0x31CD86D3, 0x3C8EA00A, 0x384FBDBD,
    0x4C11DB70, 0x48D0C6C7, 0x4593E01E, 0x4152FDA9, 0x5F15ADAC, 0x5BD4B01B, 0x569796C2, 0x52568B75,
    0x6A1936C8, 0x6ED82B7F, 0x639B0DA6, 0x675A1011, 0x791D4014, 0x7DDC5DA3, 0x709F7B7A, 0x745E66CD,
    0x9823B6E0, 0x9CE2AB57, 0x91A18D8E, 0x95609039, 0x8B27C03C, 0x8FE6DD8B, 0x82A5FB52, 0x8664E6E5,
    0xBE2B5B58, 0xBAEA46EF, 0xB7A96036, 0xB3687D81, 0xAD2F2D84, 0xA9EE3033, 0xA4AD16EA, 0xA06C0B5D,
    0xD4326D90, 0xD0F37027, 0xDDB056FE, 0xD9714B49, 0xC7361B4C, 0xC3F706FB, 0xCEB42022, 0xCA753D95,
    0xF23A8028, 0xF6FB9D9F, 0xFBB8BB46, 0xFF79A6F1, 0xE13EF6F4, 0xE5FFEB43, 0xE8BCCD9A, 0xEC7DD02D,
    0x34867077, 0x30476DC0, 0x3D044B19, 0x39C556AE, 0x278206AB, 0x23431B1C, 0x2E003DC5, 0x2AC12072,
    0x128E9DCF, 0x164F8078, 0x1B0CA6A1, 0x1FCDBB16, 0x018AEB13, 0x054BF6A4, 0x0808D07D, 0x0CC9CDCA,
    0x7897AB07, 0x7C56B6B0, 0x71159069, 0x75D48DDE, 0x6B93DDDB, 0x6F52C06C, 0x6211E6B5, 0x66D0FB02,
    0x5E9F46BF, 0x5A5E5B08, 0x571D7DD1, 0x53DC6066, 0x4D9B3063, 0x495A2DD4, 0x44190B0D, 0x40D816BA,
    0xACA5C697, 0xA864DB20, 0xA527FDF9, 0xA1E6E04E, 0xBFA1B04B, 0xBB60ADFC, 0xB6238B25, 0xB2E29692,
    0x8AAD2B2F, 0x8E6C3698, 0x832F1041, 0x87EE0DF6, 0x99A95DF3, 0x9D684044, 0x902B669D, 0x94EA7B2A,
    0xE0B41DE7, 0xE4750050, 0xE9362689, 0xEDF73B3E, 0xF3B06B3B, 0xF771768C, 0xFA325055, 0xFEF34DE2,
    0xC6BCF05F, 0xC27DEDE8, 0xCF3ECB31, 0xCBFFD686, 0xD5B88683, 0xD1799B34, 0xDC3ABDED, 0xD8FBA05A,
    0x690CE0EE, 0x6DCDFD59, 0x608EDB80, 0x644FC637, 0x7A089632, 0x7EC98B85, 0x738AAD5C, 0x774BB0EB,
    0x4F040D56, 0x4BC510E1, 0x46863638, 0x42472B8F, 0x5C007B8A, 0x58C1663D, 0x558240E4, 0x51435D53,
    0x251D3B9E, 0x21DC2629, 0x2C9F00F0, 0x285E1D47, 0x36194D42, 0x32D850F5, 0x3F9B762C, 0x3B5A6B9B,
    0x0315D626, 0x07D4CB91, 0x0A97ED48, 0x0E56F0FF, 0x1011A0FA, 0x14D0BD4D, 0x19939B94, 0x1D528623,
    0xF12F560E, 0xF5EE4BB9, 0xF8AD6D60, 0xFC6C70D7, 0xE22B20D2, 0xE6EA3D65, 0xEBA91BBC, 0xEF68060B,
    0xD727DDD6, 0xD3E6A601, 0xDEA580D8, 0xDA649D6F, 0xC423CD6A, 0xC0E2D0DD, 0xCDA1F604, 0xC960EBB3,
    0xBD3E8D7E, 0xB9FF90C9, 0xB4BCB610, 0xB07DABA7, 0xAE3AFBA2, 0xAAFBE615, 0xA7B8C0CC, 0xA379DD7B,
    0x9B3660C6, 0x9FF77D71, 0x92B45BA8, 0x9675461F, 0x8832161A, 0x8CF30BAD, 0x81B02D74, 0x857130C3,
    0x5D8A9099, 0x594B8D2E, 0x5408ABF7, 0x50C9B640, 0x4E8EE645, 0x4A4FFBF2, 0x470CDD2B, 0x43CDC09C,
    0x7B827D21, 0x7F436096, 0x7200464F, 0x76C15BF8, 0x68860BFD, 0x6C47164A, 0x61043093, 0x65C52D24,
    0x119B4BE9, 0x155A565E, 0x18197087, 0x1CD86D30, 0x029F3D35, 0x065E2082, 0x0B1D065B, 0x0FDC1BEC,
    0x3793A651, 0x3352BBE6, 0x3E119D3F, 0x3AD08088, 0x2497D08D, 0x2056CD3A, 0x2D15EBE3, 0x29D4F654,
    0xC5A92679, 0xC1683BCE, 0xCC2B1D17, 0xC8EA00A0, 0xD6AD50A5, 0xD26C4D12, 0xDF2F6BCB, 0xDBEE767C,
    0xE3A1CBC1, 0xE760D676, 0xEA23F0AF, 0xEEE2ED18, 0xF0A5BD1D, 0xF464A0AA, 0xF9278673, 0xFDE69BC4,
    0x89B8FD09, 0x8D79E0BE, 0x803AC667, 0x84FBDBD0, 0x9ABC8BD5, 0x9E7D9662, 0x933EB0BB, 0x97FFAD0C,
    0xAFB010B1, 0xAB710D06, 0xA6322BDF, 0xA2F33668, 0xBCB4666D, 0xB8757BDA, 0xB5365D03, 0xB1F740B4
};
uint32 crc32(const void *data, size_t length) {
    uint32 crc = 0xFFFFFFFF;

    const uint8 *bytes = (const uint8 *)data;

    for (size_t i = 0; i < length; i++) {
        crc = (crc << 8) ^ crcTable[((crc >> 24) ^ bytes[i]) & 0xFF];
    }

    return crc;
}
int32 check_recv_crc(uint8 *buf, uint32 size)
{
	uint32 crc_result = crc32(buf, size-4);
	uint32 *ptr = nullptr;
	ptr = (uint32 *)(&buf[size-4]);
	if(crc_result != *ptr){
		printf(" crc check error\n");
		return -1;
	}else{
		return 0;
	}

}
void set_send_crc(uint8 *buf, size size)
{
	uint32 crc_result = crc32(buf, size-4);
	uint32 *ptr = nullptr;
	ptr = (uint32 *)(&buf[size-4]);
	*ptr = crc_result;
}

void ChanTxErrCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf)
{
    uint8 Index = 0u;
    (void)arg;
    LogSync("Instance %d, ChanId %d, bufaddress 0x%x DMA send failed\r\n", Instance, ChanId, buf);
}
void ChanRxCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf, uint32 size)
{
    StbM_TimeStampType percormance_time = 0;
    StbM_TimeStampType* timeStamp;
    StbM_UserDataType* userData;
    StbM_SynchronizedTimeBaseType timeBaseId = 0;
    uint8 *send_buf = NULL;
    int32 ret = -1;
    Std_ReturnType RetVal = E_OK;
    if(size == 0U)
    {
        printf("no data\r\n");
    }
    else
    {
        StbM_GetCurrentTime(timeBaseId, &timeStamp, &userData);
        ret = check_recv_crc((uint8 *)buf, size);
        if(ret == 0){
            Ipc_RemoteRecvBuf[0] = ((uint8 *)buf)[0];
            if (mode == 0)
            {
                Ipc_FreeRemoteBuffs(Instance, ChanId, buf);
            }

        }

    }
    percormance_time = timeStamp - (StbM_TimeStampType)Ipc_RemoteRecvBuf;

}
void recv_sucess_ack(instanceId,chanId){
    uint8 *send_buf = NULL;
    Std_ReturnType RetVal = E_OK;
    if (Ipc_RemoteRecvBuf[0] != 0)
    {
        if (mode == 0)
        {
            RetVal = Ipc_GetFreeBuffs(instanceId, chanId, 32, &send_buf);
            TEST_ASSERT_EQUAL(E_OK, RetVal);
            for (int i = 0; i < 32; i++)
            {
                send_buf[i] = 1;
            }
            RetVal = Ipc_SendMsg(instanceId, chanId, 32, send_buf, 0);
            TEST_ASSERT_EQUAL(E_OK, RetVal);

        }else if (mode == 1)
        {
            const char *str = "mcu recv sucess";
            RetVal = Ipc_MDMA_SendMsg(instanceId, chanId, strlen(str), (void *)str, IPC_MDMA_SEND_TIMEOUT);
            TEST_ASSERT_EQUAL(E_OK, RetVal);
        }
    }

}
void Ipc_CpuIpc0Chan0Handler_Irq(void)
{
    Instance0_start_Send = TRUE;
    if(mode == 0){
        Ipc_Irq(CPU_IPC0, IpcConf_IpcInstance_0_SourceIrq_0);
    }else if (mode == 1)
    {
        Ipc_MDMA_Irq(CPU_IPC0, IpcConf_IpcInstance_0_SourceIrq_0);
    }


}

/*ipc no mdma common func*/
static void Ipc_Send_Func(uint8 instanceId, uint8 chanId, uint32 size, uint32 send_num)
{
    uint8 *send_buf = NULL;
    uint32 *ptr = NULL;
    Std_ReturnType RetVal = E_OK;
    uint64 used_total_size = 0;
	uint32 flag = 1, i = 0, send_size = 0;
    RetVal = Ipc_OpenInstance(instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(i < TIME)
    {
        RetVal = Ipc_CheckRemoteCoreReady(instanceId);
        if(RetVal == E_OK)
        {
            printf("Instance 0 Remote Core ready\r\n");
            break;
        }
        i++;
    }
    if (Instance0_start_Send == TRUE)
    {
        for (uint32 i = 0; i < send_num; i++)
        {
            send_size = (size == 0)?rand()%512:size;
            if (send_size < CFG_BUF_SIZE)
            {
                RetVal = Ipc_GetFreeBuffs(instanceId, chanId, send_size, &send_buf);
                TEST_ASSERT_EQUAL(E_OK, RetVal);
                for (uint32 i = 0; i < send_size; i++)
                {
                    send_buf[i] = rand();
                }
                set_send_crc(send_buf,send_size);
                RetVal = Ipc_SendMsg(instanceId, chanId, send_size, send_buf, 0);
                TEST_ASSERT_EQUAL(E_OK, RetVal);
            }
        }
        EXPECT_EQ(Ipc_CloseInstance(instanceId), 0);
    }else{
        printf("Irq is not ready!");
    }


}
static void Ipc_Recv_Func(uint8 instanceId)
{
    uint32 TaskATimes = 0u, i = 0, j = 0;
    uint8 *Buf = NULL;
    Std_ReturnType RetVal = E_OK;
    while(i < TIME)
    {
        RetVal = Ipc_OpenInstance(instanceId);
        if(RetVal == E_OK)
        {
            printf("Instance 0 open Success\r\n");
            while(j < TIME)
            {
                RetVal = Ipc_CheckRemoteCoreReady(instanceId);
                if(RetVal == E_OK)
                {
                    printf("Instance 0 Remote Core ready\r\n");
                    break;
                }
                j++
            }
            break;
        }
        else
        {
            printf("Instance 0 open Failed\r\n");
        }
        i++;
    }
}
static void Ipc_Poll_Recv_Func(uint8 instanceId)
{
    uint32 TaskDTimes = 0u;
    Std_ReturnType RetVal = E_OK;
    while(i < TIME)
    {
        RetVal = Ipc_OpenInstance(instanceId) ;
        if(RetVal == E_OK)
        {
            printf("Instance 1 open\r\n");
            while(j < TIME)
            {
                RetVal = Ipc_CheckRemoteCoreReady(instanceId);
                if(RetVal == E_OK)
                {
                    printf("Instance 1 Remote Core ready\r\n");
                    break;
                }
                j++;
            }
            break;
        }
        else
        {
            printf("Instance 1 open Failed\r\n");
        }
        i++
    }
    while (i < TIME)
    {
        Delay(Sec(10));
        RetVal = Ipc_PollMsg(instanceId);
        if(RetVal != IPC_E_NO_DATA_TO_RECEIVE_ERROR)
        {
            printf("TaskRemoteRecv Failed %d\r\n",RetVal);
        }
        i++;
    }
}
static void Ipc_Send_By_chan(uint8 instanceId, uint8 chanId, uint32 size)
{
    //在horizonTask中调用
    uint8 *Buf = NULL;
    uint8 *send_buf = NULL;
    uint32 *ptr = NULL;
    Std_ReturnType RetVal = E_OK;
    RetVal = Ipc_GetFreeBuffs(instanceId, chanId, size, &Buf);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    for (uint32 i = 0; i < size; i++)
    {
        send_buf[i] = rand();
    }
    set_send_crc(send_buf,send_size);
    RetVal = Ipc_SendMsg(instanceId, chanId, size, Buf, 0);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
}

/*ipc mdma common func*/
static void Ipc_Mdma_Send_Func(uint32 instanceId, uint32 chanId, uint32 size, uint32 send_num)
{
    uint8 send_buf[4096] = {0};
    Std_ReturnType RetVal = E_OK;
    uint32 flag = 1, send_size = 0;
    RetVal = Ipc_MDMA_OpenInstance(instanceId);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
    while(1)
    {
        RetVal = Ipc_MDMA_CheckRemoteCoreReady(instanceId);
        if(RetVal == E_OK)
        {
            printf("Instance 0 Remote Core ready\r\n");
            break;
        }
    }
    RetVal = Ipc_MDMA_TryGetHwResorce(instanceId, chanId, size);
    if (RetVal == E_OK)
    {
        for (uint32 i = 0; i < send_num; i++)
        {
            send_size = (size == 0)?rand()%512:size;
            if (send_size < CFG_BUF_SIZE)
            {
                for (uint32 i = 0; i < send_size; i++)
                {
                    send_buf[i] = rand();
                }
                set_send_crc(send_buf,send_size);
                RetVal = Ipc_MDMA_SendMsg(instanceId, chanId, size, send_buf, IPC_MDMA_SEND_TIMEOUT);
                TEST_ASSERT_EQUAL(E_OK, RetVal);

            }
        }
        RetVal = Ipc_CloseInstance(instanceId);
        TEST_ASSERT_EQUAL(E_OK, RetVal);
    }
}
static void Ipc_Mdma_Send_By_chan(uint8 instanceId, uint8 chanId, uint32 size)
{
    uint32 send_buf[size] ={0};
    Std_ReturnType RetVal = E_OK;
    for (uint32 i = 0; i < size; i++)
    {
        send_buf[i] = rand();
    }
    set_send_crc(send_buf,send_size);
    RetVal = Ipc_MDMA_SendMsg(instanceId, chanId, size, send_buf, IPC_MDMA_SEND_TIMEOUT);
    TEST_ASSERT_EQUAL(E_OK, RetVal);
}
static void Ipc_Mdma_Recv_Func(uint8 instanceId, uint8 chanId, uint32 size)
{
    uint32 TaskATimes = 0u;
    uint8 *Buf = NULL;
    Std_ReturnType RetVal = E_OK;

    RetVal = Ipc_MDMA_OpenInstance(instanceId);
    if(RetVal == E_OK)
    {
        printf("Instance 0 open Success\r\n");
        while(1)
        {
            RetVal = Ipc_MDMA_CheckRemoteCoreReady(instanceId);
            if(RetVal == E_OK)
            {
                printf("Instance 0 Remote Core ready\r\n");
                break;
            }
        }
        RetVal = Ipc_MDMA_TryGetHwResorce(instanceId, chanId, size);
        TEST_ASSERT_EQUAL(E_OK, RetVal);
    }
    else
    {
        printf("Instance 0 open Failed\r\n");
    }

}
static void Ipc_Mdma_Poll_Recv_Func(uint8 instanceId, uint8 chanId, uint32 size)
{
    uint32 TaskDTimes = 0u;
    Std_ReturnType RetVal = E_OK;

    RetVal = Ipc_MDMA_OpenInstance(instanceId);
    if(RetVal == E_OK)
    {
        printf("Instance 1 open\r\n");
        while(1)
        {
            RetVal = Ipc_MDMA_CheckRemoteCoreReady(instanceId);
            if(RetVal == E_OK)
            {
                printf("Instance 1 Remote Core ready\r\n");
                break;
            }
        }
        RetVal = Ipc_MDMA_TryGetHwResorce(instanceId, chanId, size);
        TEST_ASSERT_EQUAL(E_OK, RetVal);
    }
    else
    {
        printf("Instance 1 open Failed\r\n");
    }
    while (1)
    {
        vTaskDelay(MS_TO_TICK(10));
        RetVal = Ipc_PollMsg(instanceId);
        if(RetVal != IPC_E_NO_DATA_TO_RECEIVE_ERROR)
        {
            printf("TaskRemoteRecv Failed %d\r\n",RetVal);
        }
    }
}

static void Ipc_MemSet(const uint32 Start, uint8 DefaultVal, uint32 Size)
{
    uint32 Idx = 0;
    for(Idx = 0; Idx < Size; Idx++)
    {
        *((uint8 *)Start + Idx) = (uint8)DefaultVal;
    }
}
static void Ipc_ClearShm(Ipc_InstanceConfigType *pConfigPtr)
{
    uint32 ShmSize = 0;
    uint32 LocalShmAddr = 0;
    uint32 RemoteShmAddr = 0;
    ShmSize = pConfigPtr->CtlShmSize;
    LocalShmAddr = pConfigPtr->LocalCtlAddr;
    RemoteShmAddr = pConfigPtr->RemoteCtlAddr;
    Ipc_MemSet(LocalShmAddr, 0, ShmSize);
    Ipc_MemSet(RemoteShmAddr, 0, ShmSize);
}
void Ipc_TestInit(uint8 mode_arg)
{
    mode = mode_arg;
    Ipc_ClearShm(&Ipc_gConfig);
    if(mode == 0){
        Ipc_Init(&Ipc_gConfig);
    }else if(mode == 1){
        Ipc_MDMA_Init(&Ipc_gConfig, IpcConf_IpcInstance_IpcInstance_0);
    }
}
