/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : ModuleName
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/

/**
 * @file  Ipc_Test.c
 *
 * @NO{S01E29C05}
 * @ASIL{D}
 * @brief ipc test
 */

/*======================================================================================================================
 *                                                    INCLUDE FILES
======================================================================================================================*/
#include "Ipc.h"
#include <stdio.h>
#include "Shell.h"
#include "getopt.h"
#include "string.h"
/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/
extern Ipc_ConfigType Ipc_gConfig;
/*======================================================================================================================
 *                                                 PRIVATE CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 PRIVATE VARIABLES
======================================================================================================================*/
Std_ReturnType  ReturnValue = (Std_ReturnType)E_NOT_OK;
uint32 InstanceId = 0;
uint32 ChanId = 0;
uint32 size = 8;
uint8 MDMA_Send_Buf[8] = {1,2,3,4,5,6,7,8};
uint32 timeout = 1000;
uint32 Config_Total_Size = 1024;
uint8 Ipc_RemoteRecvBuf[IPC_REMOTE_RECV_SIZE] = {0};
/*======================================================================================================================
 *                                           INTERNAL FUNCTION DECLARATIONS
======================================================================================================================*/
/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/
/*no MDMA*/
#if IPCF_VERSION_INFO_API == STD_ON
Std_ReturnType test_getVersion_loop(){
    Std_VersionInfoType * versioninfo = NULL;
    for (uint32 i = 0; i < 1000; i++)
    {
        Ipc_getVersion(versioninfo);
    }
}
#endif

Std_ReturnType test_common_process_loop(){
    for (uint32 i = 0; i < 1000; i++)
    {
        Ipc_init(Ipc_gConfig);
        ReturnValue = Ipc_openInstance(InstanceId);
        ReturnValue = Ipc_CloseInstance(InstanceId);
        Ipc_deinit();
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    }
    return ReturnValue;
}
Std_ReturnType test_CheckRemoteCoreReady_loop(){
    Ipc_init(Ipc_gConfig);
    ReturnValue = Ipc_openInstance(InstanceId);
    for (uint32 i = 0; i < 1000; i++)
    {
        ReturnValue = Ipc_CheckRemoteCoreReady(InstanceId);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);

    }
    ReturnValue = Ipc_CloseInstance(InstanceId);
    Ipc_deinit();
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}
/*注意申请的buf总size<配置中的buf size*/
Std_ReturnType test_Acquirebuf_loop(){
    uint8 *Buf = NULL;
    Ipc_init(Ipc_gConfig);
    ReturnValue = Ipc_openInstance(InstanceId);
    ReturnValue = Ipc_CheckRemoteCoreReady(InstanceId);
    while(size < Config_Total_Size)
    {
        ReturnValue = Ipc_AcquireBuffs(InstanceId,ChanId,size,&Buf);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
        size += size;
    }
    ReturnValue = Ipc_CloseInstance(InstanceId);
    Ipc_deinit();
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

Std_ReturnType test_Send_loop(){
    uint8 *Buf = NULL;
    Ipc_init(Ipc_gConfig);
    ReturnValue = Ipc_openInstance(InstanceId);
    ReturnValue = Ipc_CheckRemoteCoreReady(InstanceId);
    ReturnValue = Ipc_AcquireBuffs(InstanceId,ChanId,size,&Buf);
    for(uint32 i = 0; i< size; i++){
        Buf[i]=i;
    }
    for (uint32 i = 0; i < 1000; i++)
    {
        ReturnValue = Ipc_SendMsg(InstanceId,ChanId,size,&Buf,timeout);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
        size += size;
    }
    ReturnValue = Ipc_CloseInstance(InstanceId);
    Ipc_deinit();
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}
Std_ReturnType test_PollMsg_loop(){

    Ipc_init(Ipc_gConfig);
    ReturnValue = Ipc_openInstance(InstanceId);
    for (uint32 i = 0; i < 1000; i++)
    {
        ReturnValue = Ipc_PollMsg(InstanceId);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);

    }
    ReturnValue = Ipc_CloseInstance(InstanceId);
    Ipc_deinit();
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}
void ChanRxCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf, uint32 size)
{
    uint8 Index = 0u;
    uint32 InstanceRecvTmp = 0;
    (void)arg;
    // LogSync("Instance %d, ChId = %d\r\n",Instance, ChanId);
    for(Index = 0U;Index < size; Index++)
    {
        Ipc_RemoteRecvBuf[Index] = ((uint8 *)buf)[Index];
    }
    ReturnValue = Ipc_ReleaseBuffs(Instance, ChanId, &Buf);
    ReturnValue = Ipc_CloseInstance(Instance);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    Ipc_deinit();
}
void recv_func()
{

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);

    return ;
}
/*release只能在回调中使用才能释放对端的buf,要不不知道要释放哪个buf*/
// Std_ReturnType test_releasebuf_loop(){
//     uint8 *Buf = NULL;
//     Ipc_init(Ipc_gConfig);
//     ReturnValue = Ipc_openInstance(InstanceId);
//     ReturnValue = Ipc_CheckRemoteCoreReady(InstanceId);
//     for (uint32 i = 0; i < 1000; i++)
//     {
//         ReturnValue = Ipc_ReleaseBuffs(InstanceId,ChanId,size,&Buf,timeout);
//         TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
//         size += size;
//     }
//     ReturnValue = Ipc_CloseInstance(InstanceId);
//     Ipc_deinit();
//     TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
//     return ReturnValue;
// }





/*MDMA*/
Std_ReturnType test_MDMA_common_process_loop(){

    for (uint32 i = 0; i < 1000; i++)
    {
        Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
        ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
        ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
        ReturnValue = Ipc_MDMA_DeInit(InstanceId);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    }
    return ReturnValue;
}

Std_ReturnType test_MDMA_CheckRemoteCoreReady_loop(){
    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    for (uint32 i = 0; i < 1000; i++)
    {
        ReturnValue = Ipc_MDMA_CheckRemoteCoreReady(InstanceId);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    }
    ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
    ReturnValue = Ipc_MDMA_DeInit(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

Std_ReturnType test_MDMA_SendMsg_loop(){

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    ReturnValue = Ipc_MDMA_CheckRemoteCoreReady(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    for (uint32 i = 0; i < 1000; i++)
    {
        Ipc_MDMA_SendMsg(InstanceId,ChanId,size,&MDMA_Send_Buf,timeout);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    }
    ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
    ReturnValue = Ipc_MDMA_DeInit(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

Std_ReturnType test_MDMA_PollMsg_loop(){

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    for (uint32 i = 0; i < 1000; i++)
    {
        Ipc_MDMA_PollMsg(InstanceId);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    }
    ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
    ReturnValue = Ipc_MDMA_DeInit(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

Std_ReturnType test_TryGetHwResource_twice_loop(){

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    for (uint32 i = 0; i < 2; i++)
    {
        Ipc_MDMA_TryGetHwResource(InstanceId,ChanId,size);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
        Ipc_MDMA_SendMsg(InstanceId,ChanId,size,&MDMA_Send_Buf,timeout);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    }
    ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
    ReturnValue = Ipc_MDMA_DeInit(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

Std_ReturnType test_TryGetHwResource_three_loop(){

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    for (uint32 i = 0; i < 2; i++)
    {
        Ipc_MDMA_TryGetHwResource(InstanceId,ChanId,size);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
        Ipc_MDMA_SendMsg(InstanceId,ChanId,size,&MDMA_Send_Buf,timeout);
        TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    }
    Ipc_MDMA_TryGetHwResource(InstanceId,ChanId,size);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_NOT_OK, ReturnValue);
    ReturnValue = Ipc_MDMA_CloseInstance(InstanceId);
    ReturnValue = Ipc_MDMA_DeInit(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
    return ReturnValue;
}

void MDMA_ChanRxCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf, uint32 size)
{
    uint8 Index = 0u;
    uint32 InstanceRecvTmp = 0;
    (void)arg;
    // LogSync("Instance %d, ChId = %d\r\n",Instance, ChanId);
    for(Index = 0U;Index < size; Index++)
    {
        Ipc_RemoteRecvBuf[Index] = ((uint8 *)buf)[Index];
    }
    ReturnValue = Ipc_MDMA_CloseInstance(Instance);
    ReturnValue = Ipc_MDMA_DeInit(Instance);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);
}
void MDMA_recv_func()
{

    Ipc_MDMA_Init(Ipc_gConfig, InstanceId);
    ReturnValue = Ipc_MDMA_OpenInstance(InstanceId);
    TEST_ASSERT_EQUAL((Std_ReturnType)E_OK, ReturnValue);

    return ;
}
