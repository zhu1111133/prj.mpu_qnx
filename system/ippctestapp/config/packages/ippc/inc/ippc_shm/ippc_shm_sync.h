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
// /// @file  ippc_shm_sync.h
// //=============================================================================

// #ifndef IPPC_SHM_SYNC_H
// #define IPPC_SHM_SYNC_H

// #include <semaphore.h>

// #include "ippc/ippc_status.h"

// //! IPPC synchronization struct. Used for event triggering.

// //! Only available on POSIX systems and shared memory registries!
// //! Only usable for 1 to 1 triggering
// typedef struct
// {
//     //! Semaphore struct
//     sem_t m_sem;
// } SIppcSync;

// //! Function used to init a sync struct.
// //! @param f_sync Pointer to the sync struct.
// //! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the init was unsuccessful.
// EIppcStatus ippc_shm_sync_init(SIppcSync* const f_sync);

// //! Function used to trigger the waiting side.
// //! @param f_sync Pointer to the sync struct.
// //! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the trigger was unsuccessful.
// EIppcStatus ippc_shm_sync_trigger(SIppcSync* const f_sync);

// //! Function used to wait for a sync trigger.
// //! @param f_sync Pointer to the sync struct.
// //! @return Returns E_IPPC_OK on success or E_IPPC_FAIL if the wait was unsuccessful.
// EIppcStatus ippc_shm_sync_wait(SIppcSync* const f_sync);

// #endif //IPPC_SHM_SYNC_H
