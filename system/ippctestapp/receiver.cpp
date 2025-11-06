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
    #include "ippc_cfg_mpc.h"
    #include "rbdytestapptypes.h"
    #include "ippc_shm/ippc_shm.h"
    #include "ippc/ippc_error_buffer.h"
    #include "ippc/ippc_status.h"
    #include "ippc_hw/ippc_hw.h"
    #include "ippc_cfg.h"
}

// #ifdef __cplusplus
// extern "C"
// {
//     //void ippc_receiver_update(const SIppcReceiver* const f_receiver);
//     // uint32_t ippc_receiver_has_data(const SIppcReceiver* const f_receiver);
//     // void ippc_receiver_cleanup(const SIppcReceiver* const f_receiver);
//     // extern void ippc_DCacheCleanInvByAddrPoC(const void* const f_ptr, const size_t f_size);
//     // extern void ippc_DCacheCleanByAddrPoC(const void* const f_ptr, const size_t f_size);
// }
// #ifdef __cplusplus
//}
// #endif

static SIppcErrorBuffer g_ippc_cfg_error_buffer;
// void ippc_error_handler(const EIppcError f_errorid,
//                        const void* const f_error_ptr_00,
//                        const void* const f_error_ptr_01)
// {
//     //ippc_error_buffer_push(&g_ippc_cfg_error_buffer, f_errorid, f_error_ptr_00, f_error_ptr_01);
// }

//mpu Receiver object
SIppcReceiver ReceiverObject_st{};

// SIppcRegistry registry{};
extern SIppcRegistry g_ippc_cfg_registry_mpc;

rbdytestapp_buffer_tst* dataPtr = NULL;

// SIppcRegistry g_ippc_cfg_registry_mpc;
// static mpu_Status_ten IsRegistryAttachDone(void)
// {
//     static mpu_Status_ten mpu_RegistrySts_en;
//     static bool IsRegistryAttached = false;
//     EIppcStatus status;
//     if(false == IsRegistryAttached)
//     {
//         status = ippc_cfg_mpc_attach_registry(&registry);
//         if(E_IPPC_OK == status)
//         {
//             IsRegistryAttached = true;
//             mpu_RegistrySts_en = mpu_registryAttachSuccessful_e;
//         }
//         else
//         {
//             mpu_RegistrySts_en = mpu_registryAttachFailed_e;
//         }
//     }
//     return mpu_RegistrySts_en;
//}

static mpu_Status_ten IsReceiverAttachDone(void)
{
    static bool IsReceiverAttached = false;
    static mpu_Status_ten mpu_ReceiverSts_en;
    EIppcStatus status;
    if(false == IsReceiverAttached)
    {
        status = ippc_registry_receiver_attach(&g_ippc_cfg_registry_mpc,
                                            &ReceiverObject_st,
                                            IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU,
                                            IPPC_CFG_RMPC_PORTID_MPC_TESTAPP_MCU_TO_MPU_RECEIVER_RBDYMPURECEIVER,
                                            sizeof(rbdytestapp_buffer_tst),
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

// static mpu_Status_ten IsRegistryCloseDone(void)
// {
//     mpu_Status_ten mpu_RegistryCloseSts_en;
//     static bool IsRegistryClosed = false;
//     EIppcStatus status;
//     if(false == IsRegistryClosed)
//     {
//         status = ippc_shm_close_registry(&registry);
//         if(E_IPPC_OK == status)
//         {
//             IsRegistryClosed = true;
//             mpu_RegistryCloseSts_en = mpu_registryClosedSuccessful_e;
//         }
//         else
//         {
//             mpu_RegistryCloseSts_en = mpu_registryClosedFailed_e;
//         }
//     }
//     return mpu_RegistryCloseSts_en;
// }

//*********received data from MCU**********************//
static mpu_Status_ten mpu_ReceiveRequest(void)
{
    static mpu_Status_ten mpu_ReceiverSts_en;
    // EIppcStatus status;
    uint32_t chunkCount_u32;
    uint32_t receive_idx;
    const rbdytestapp_buffer_tst* msgBuff;
    const SIppcBufferElemMeta* msgbuff_meta;

    //Registry Attach to be done once
    // if(mpu_registryAttachSuccessful_e == IsRegistryAttachDone())
    // {
        if(mpu_IppcReceiverAttachSuccessful_e == IsReceiverAttachDone())
        {
            ippc_receiver_update(&ReceiverObject_st);

            //Returns the number of new chunks received via the port.
            chunkCount_u32 = ippc_receiver_has_data(&ReceiverObject_st);
            printf("chunkCount_u32 :0x%x \n",chunkCount_u32);
            if(0U != chunkCount_u32)
            {
                printf("chunk count not zero\n");
                // iterate through all the data received
                for (receive_idx = 0; receive_idx < chunkCount_u32; receive_idx++)
                {
                    msgBuff = (const rbdytestapp_buffer_tst*)ippc_receiver_get(&ReceiverObject_st, receive_idx);
                    if(NULL!= msgBuff)
                    {
                        mpu_ReceiverSts_en = mpu_receive_Ok_e;
                        msgbuff_meta = ippc_receiver_get_meta(&ReceiverObject_st, receive_idx);

                        ippc_testData_st *receivedData = (ippc_testData_st *)msgBuff;
                        printf("Received data: num1:0x%x,num2:0x%x,num3:0x%x \n",receivedData->num1,receivedData->num2,receivedData->num3);
                        printf("Received data: num4:0x%x,num5:0x%x \n",receivedData->num4,receivedData->num5);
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
                mpu_ReceiverSts_en = mpu_chunkzero_e;
            }

            ippc_receiver_cleanup(&ReceiverObject_st);
        }
        else
        {
            mpu_ReceiverSts_en = mpu_IppcReceiverAttachFailed_e;
            printf("Receiver attach failed...\n");
        }

        //IsRegistryCloseDone();
    // }
    // else
    // {
    //     mpu_ReceiverSts_en = mpu_registryAttachFailed_e;
    //     printf("Registry attach failed...\n");
    // }

    return mpu_ReceiverSts_en;
}



// int main(int argc, char *argv[])
// {
//     std::cout << "MPC4 ippc_TEST App is running"<< std::endl;
//     //int result = EXIT_FAILURE;
//     mpu_Status_ten mpuReceiveSts_e;
//     printf("Process PID: %d\n", getpid());
//     static uint32_t i = 0U;
//     while (i<5)
//     {
//         printf("IPPC test app is running...\n");
//         mpuReceiveSts_e = mpu_ReceiveRequest();
//         i++;
//         printf("Process is running...mpuReceiveSts_e:0x%x \n",mpuReceiveSts_e);
//         usleep(5000); // 5 ms sleep
//     }

//     printf("Press Enter to exit ippctestapp...\n");
//     getchar();

//     return( 0 );
// }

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
    mpu_Status_ten mpuReceiveSts_e;
    mpuReceiveSts_e = mpu_ReceiveRequest();
    printf("mpuReceiveSts_e:0x%x \n",mpuReceiveSts_e);
}

int main(void) {
    timer_t timer_id;
    struct sigevent sev;
    struct itimerspec its;

    printf("Process PID: %d\n", getpid());
    printf("Starting 10ms periodic task...\n");
    ippc_cfg_init();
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