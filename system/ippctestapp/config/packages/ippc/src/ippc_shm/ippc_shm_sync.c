// //=============================================================================
// //  C O P Y R I G H T
// //-----------------------------------------------------------------------------
// /// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
// //
// //  The reproduction, distribution and utilization of this file as
// //  well as the communication of its contents to others without express
// //  authorization is prohibited. Offenders will be held liable for the
// //  payment of damages. All rights reserved in the event of the grant
// //  of a patent, utility model or design.
// //=============================================================================
// //  P R O J E C T   I N F O R M A T I O N
// //-----------------------------------------------------------------------------
// //     Projectname: IPPC
// //  Target systems: cross platform
// //       Compilers: ISO C compliant or higher
// //=============================================================================
// //  I N I T I A L   A U T H O R   I D E N T I T Y
// //-----------------------------------------------------------------------------
// //        Name: Balazs Bellon
// //  Department: XC-AS/EPS1
// //=============================================================================
// /// @file  ippc_shm_sync.c
// //=============================================================================

// #include <errno.h>

// #include "ippc_shm/ippc_shm_sync.h"

// #define SEM_PSHARED_VALUE (1)   //any non zero value makes the samephore shared
// #define SEM_VALUE         (0U)  //initial value of semaphore

// EIppcStatus ippc_shm_sync_init(SIppcSync* const f_sync)
// {
//     EIppcStatus status = E_IPPC_FAIL;

//     if (0 == sem_init(&f_sync->m_sem, SEM_PSHARED_VALUE, SEM_VALUE))
//     {
//         status = E_IPPC_OK;
//     }

//     return status;
// }

// EIppcStatus ippc_shm_sync_trigger(SIppcSync* const f_sync)
// {
//     EIppcStatus status = E_IPPC_FAIL;
//     int sem_value;

//     if (0 == sem_getvalue(&f_sync->m_sem, &sem_value))
//     {
//         if (0 == sem_value)
//         {
//             int sem_done = 0;

//             while (0 == sem_done)
//             {
//                 if (0 == sem_post(&f_sync->m_sem))
//                 {
//                     sem_done++;
//                     status = E_IPPC_OK;
//                 }
//                 else
//                 {
//                     //retry in case semaphore call was interrupted
//                     if (EINTR != errno)
//                     {
//                         //semaphore returned an error other than interrupted, do not retry but return with error
//                         sem_done++;
//                     }
//                 }
//             }

//         }
//     }

//     return status;
// }

// EIppcStatus ippc_shm_sync_wait(SIppcSync* const f_sync)
// {
//     EIppcStatus status = E_IPPC_FAIL;
//     int sem_done = 0;

//     while (0 == sem_done)
//     {
//         if (0 == sem_wait(&f_sync->m_sem))
//         {
//             sem_done++;
//             status = E_IPPC_OK;
//         }
//         else
//         {
//             //retry in case semaphore call was interrupted
//             if (EINTR != errno)
//             {
//                 //semaphore returned an error other than interrupted, do not retry but return with error
//                 sem_done++;
//             }
//         }
//     }

//     return status;
// }
