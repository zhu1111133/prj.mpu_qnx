// Copyright (C) 2025 Robert Bosch GmbH.
// The reproduction, distribution and utilization of this file as well
// as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant of
// a patent, utility model or design.

//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.

//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//  Projectname: FVG4
//  Target systems:R7
//  Compilers: ISO C++11 compliant

#include "receiver.hpp"
#include "ippc_cfg_mpc.hpp"
#include "ippcinterfacetypes.hpp"
#include "valin/interface/vehicle_input_SensorHealth_RFC.hpp"

// #include <ara/core/initialization.h>
// #include <ara/core/instance_specifier.h>
// #include <ara/exec/execution_client.h>
// #include <ara/log/logger.h>
// #include <ara/per/file_storage.h>
// #include <ara/per/key_value_storage.h>


#include <cstdlib>
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

extern "C"
{
    #include <inttypes.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <sys/mman.h>
    #include <unistd.h>
    #include <sched.h>
    #include "ippc/ippc_receiver.h"
    #include "ippc_shm/ippc_shm.h"
    #include "ippc/ippc_error_buffer.h"
    #include "ippc/ippc_status.h"
    #include "ippc_hw/ippc_hw.h"
}

static SIppcErrorBuffer g_ippc_cfg_error_buffer;

//mpu Receiver object
SIppcReceiver ReceiverObject_st{};

SIppcRegistry registry{};
extern SIppcRegistry g_ippc_cfg_registry_mpc;

rbdytestappIppc_RespBuffer_tst* dataPtr = NULL;

void ippc_error_handler(const EIppcError f_errorid,
                              const void* const f_error_ptr_00,
                              const void* const f_error_ptr_01)
{    (void)f_errorid;
    (void)f_error_ptr_00;
    (void)f_error_ptr_01;
    printf("Error ID: %d, Ptr1: %p, Ptr2: %p\n", f_errorid, f_error_ptr_00, f_error_ptr_01);
}

static mpu_ReceiveStatus_ten IsRegistryAttachDone(void)
{
    static mpu_ReceiveStatus_ten mpu_RegistrySts_en;
    static bool IsRegistryAttached = false;
    EIppcStatus status;
    if(false == IsRegistryAttached)
    {
        status = ippc_cfg_mpc_attach_registry(&registry);
        if(E_IPPC_OK == status)
        {
            IsRegistryAttached = true;
            mpu_RegistrySts_en = mpu_registryAttachSuccessful_e;
        }
        else
        {
            mpu_RegistrySts_en = mpu_registryAttachFailed_e;
        }
    }
    return mpu_RegistrySts_en;
}

static mpu_ReceiveStatus_ten IsReceiverAttachDone(void)
{
    static bool IsReceiverAttached = false;
    static mpu_ReceiveStatus_ten mpu_ReceiverSts_en;
    EIppcStatus status;
    if(false == IsReceiverAttached)
    {
        status = ippc_registry_receiver_attach(&registry,
                                            &ReceiverObject_st,
                                            IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU,
                                            IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU_RECEIVER_RBDYMPURECEIVER,
                                            sizeof(ippcInterface_RadarSensorHealthInfoBuffer_tst),
                                            E_IPPC_RECEIVER_DISCARD_PAST);
        if(E_IPPC_OK == status)
        {
            IsReceiverAttached = true;
            mpu_ReceiverSts_en = mpu_IppcReceiverAttachSuccessful_e;
        }
        else
        {
            mpu_ReceiverSts_en = mpu_IppcReceiverAttachFailed_e;
        }
    }
    return mpu_ReceiverSts_en;
}

// //mpu sender object
// SIppcSender mpu_senderObject_st{};
// static mpu_SendStatus_ten IsSenderRegistryAttachDone(void)
// {
//     static mpu_SendStatus_ten mpu_RegistrySts_en;
//     static bool IsRegistryAttached = false;
//     EIppcStatus status;
//     if(false == IsRegistryAttached)
//     {
//         status = ippc_cfg_mpc_attach_registry(&registry);
//         if(E_IPPC_OK == status)
//         {
//             IsRegistryAttached = true;
//             mpu_RegistrySts_en = mpu_registryAttachSenderSuccessful_e;
//         }
//         else
//         {
//             mpu_RegistrySts_en = mpu_registryAttachSenderFailed_e;
//         }
//     }
//     //printf("kyv5kor:sender mpu_RegistrySts_en:0x%x \n",mpu_RegistrySts_en);
//     return mpu_RegistrySts_en;
// }

// static mpu_SendStatus_ten IsSenderAttachDone(void)
// {
//     static bool IsReceiverAttached = false;
//     static mpu_SendStatus_ten mpu_SenderSts_en;
//     EIppcStatus status;
//     if(false == IsReceiverAttached)
//     {
//         status = ippc_registry_sender_attach(&registry,
//                                             &mpu_senderObject_st,
//                                             IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MPU_TO_MCU,
//                                             sizeof(rbdytestappIppc_RespBuffer_tst));
//         if(E_IPPC_OK == status)
//         {
//             IsReceiverAttached = true;
//             mpu_SenderSts_en = mpu_IppcSenderAttachSuccessful_e;
//         }
//         else
//         {
//             mpu_SenderSts_en = mpu_IppcSenderAttachFailed_e;
//         }
//     }
//     //printf("kyv5kor:sender mpu_SenderSts_en:0x%x \n",mpu_SenderSts_en);
//     return mpu_SenderSts_en;
// }
//*********received data from MCU**********************//
static mpu_ReceiveStatus_ten mpu_ReceiveRequest(void)
{
    static mpu_ReceiveStatus_ten mpu_ReceiverSts_en;
    // EIppcStatus status;
    uint32_t chunkCount_u32;
    uint32_t receive_idx;
    const ippcInterface_RadarSensorHealthInfoBuffer_tst* msgBuff;
    const SIppcBufferElemMeta* msgbuff_meta;

    //Registry Attach to be done once
    if(mpu_registryAttachSuccessful_e == IsRegistryAttachDone())
    {
        if(mpu_IppcReceiverAttachSuccessful_e == IsReceiverAttachDone())
        {
            ippc_receiver_update(&ReceiverObject_st);

            //Returns the number of new chunks received via the port.
            chunkCount_u32 = ippc_receiver_has_data(&ReceiverObject_st);
            if(0U != chunkCount_u32)
            {
                // iterate through all the data received
                for (receive_idx = 0; receive_idx < chunkCount_u32; receive_idx++)
                {
                    msgBuff = (const ippcInterface_RadarSensorHealthInfoBuffer_tst*)ippc_receiver_get(&ReceiverObject_st, receive_idx);
                    if(NULL!= msgBuff)
                    {
                        mpu_ReceiverSts_en = mpu_receive_Ok_e;
                        msgbuff_meta = ippc_receiver_get_meta(&ReceiverObject_st, receive_idx);

                        //ippcInterface_RadarSensorHealthInfoBuffer_tst *receivedData = (ippcInterface_RadarSensorHealthInfoBuffer_tst *)msgBuff;
                        RFC_RadarSensorHealthInformation *receivedData = (RFC_RadarSensorHealthInformation *)msgBuff;
                        printf("Received data: receivedData->absoluteVelCorrectionFactor:%d, receivedData->thermalDegr:%d \r\n",receivedData->absoluteVelCorrectionFactor,receivedData->thermalDegr);
                    }
                    else
                    {
                        mpu_ReceiverSts_en = mpu_receive_NOK_e;
                    }
                }
            }
            else
            {
                printf("chunk count zero...\n");
                mpu_ReceiverSts_en = mpu_receive_chunkzero_e;
            }

            ippc_receiver_cleanup(&ReceiverObject_st);
        }
        else
        {
            mpu_ReceiverSts_en = mpu_IppcReceiverAttachFailed_e;
            printf("Receiver attach failed...\n");
        }
    }
    else
    {
        mpu_ReceiverSts_en = mpu_registryAttachFailed_e;
        printf("Registry attach failed...\n");
    }

    return mpu_ReceiverSts_en;
}

// //*********Send data to MCU**********************//
// static mpu_SendStatus_ten mpu_SendRequest(ippc_testData_st *reqBuf,uint32_t reqLen)
// {
//     mpu_SendStatus_ten mpu_senderSts_en;
//     EIppcStatus status;
//     static bool IsSenderAttached = false;

//     if(mpu_registryAttachSenderSuccessful_e == IsSenderRegistryAttachDone())
//     {
//         if(mpu_IppcSenderAttachSuccessful_e == IsSenderAttachDone())
//         {
//             status = ippc_sender_receivers_ready(&mpu_senderObject_st);
//             if(E_IPPC_OK == status)
//             {
//                 //reserve
//                 dataPtr = (rbdytestappIppc_RespBuffer_tst*)ippc_sender_reserve(&mpu_senderObject_st);

//                 if(dataPtr == NULL)
//                 {
//                     mpu_senderSts_en = mpu_sender_reserve_failed;
//                 }
//                 //filling the container with data
//                 (void)ippctestapp_memcpy(&dataPtr->testappBuffer_ast[0],reqBuf,reqLen);
//                 //deliver
//                 ippc_sender_deliver(&mpu_senderObject_st);
//                 mpu_senderSts_en = mpu_send_Ok_e;
//             }
//             else
//             {
//                 mpu_senderSts_en = mpu_IppcSenderReceiverReadyFailed_e;
//             }
//         }
//         else 
//         {
//             mpu_senderSts_en = mpu_IppcSenderAttachFailed_e;
//         }
//     }
//     else
//     {
//         mpu_senderSts_en = mpu_registryAttachSenderFailed_e;
//     }

//     return mpu_senderSts_en;
// }

void *ippctestapp_memcpy(void *dest, const void *src, size_t n)
{
    // Cast the void pointers to uint8 pointers for byte-wise copying
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    // Copy byte by byte
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }

    // Return the destination pointer
    return dest;
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

#define PERIOD_NS 10000000L  // 10ms = 10,000,000 ns

// This function is called every 10ms
void ippcReceiver_task(union sigval sv) {
    static int count = 0;
    printf("10ms task executed %d\n", ++count);
    mpu_ReceiveStatus_ten mpuReceiveSts_e;
    mpuReceiveSts_e = mpu_ReceiveRequest();
    printf("mpuReceiveSts_e:0x%x \n",mpuReceiveSts_e);
    //mpu_SendStatus_ten mpuSendSts_e;
    // ippc_testData_st ippcTstData_st;
    // ippcTstData_st.num1 = 0xEE;
    // ippcTstData_st.num2 = 0xBCDE;
    // ippcTstData_st.num3 = 0x5555DDDD;
    // ippcTstData_st.num4 = 0xBB;
    // ippcTstData_st.num5 = 0xEDCB;
    //mpuSendSts_e = mpu_SendRequest(&ippcTstData_st,sizeof(ippcTstData_st));
    //printf("mpuSendSts_e:0x%x \n",mpuSendSts_e);
}

int main(void) {
    timer_t timer_id;
    struct sigevent sev;
    struct itimerspec its;

    printf("Process PID: %d\n", getpid());
    printf("Starting 10ms periodic task...\n");
    //ippc_cfg_init();
    // Set up the event to trigger a function
    sev.sigev_notify = SIGEV_THREAD;     // run handler in its own thread
    sev.sigev_notify_function = ippcReceiver_task;
    sev.sigev_notify_attributes = NULL;
    sev.sigev_value.sival_ptr = &timer_id;

    if (timer_create(CLOCK_REALTIME, &sev, &timer_id) == -1) {
        perror("timer_create");
        exit(EXIT_FAILURE);
    }

    // Configure the timer interval: first trigger and period
    its.it_value.tv_sec = 0;
    its.it_value.tv_nsec = PERIOD_NS;     // first expiration in 10ms
    its.it_interval.tv_sec = 0;
    its.it_interval.tv_nsec = PERIOD_NS;  // repeat every 10ms

    if (timer_settime(timer_id, 0, &its, NULL) == -1) {
        perror("timer_settime");
        exit(EXIT_FAILURE);
    }

    // Keep the main thread alive
    while (1) {
        pause();  // wait indefinitely
    }

    return 0;
}