//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//=============================================================================
//  P R O J E C T   I N F O R M A T I O N
//-----------------------------------------------------------------------------
//     Projectname: IPPC
//  Target systems: cross platform
//       Compilers: ISO C compliant or higher
//=============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//        Name: Balazs Bellon
//  Department: XC-AS/EPS1
//=============================================================================
/// @file  ippc_sender_meta.c
//=============================================================================

#include "ippc/ippc_sender_meta.h"

EIppcStatus ippc_sender_meta_connect_xarch(SIppcSenderMeta* const f_sender,
                                        SIppcReceiverMeta* const f_receiver,
                                            const IPPC_XARCH_PTR f_receiver_xarch)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (E_IPPC_SENDER_STATE_UNINITED == f_sender->m_state)
    {
        //invalid state of sender metadata
        ippc_error_handler(E_IPPC_SENDER_NOT_INITED, (void*)f_sender, (void*)f_receiver);
    }
    else if (NULL == f_receiver)
    {
        //invalid receiver
        ippc_error_handler(E_IPPC_SENDER_RECEIVER_INVALID, (void*)f_sender, (void*)f_receiver);
    }
    else if (IPPC_SENDER_MAX_RECEIVERS <= f_sender->m_receiver_count)
    {
        //receiver array is full
        ippc_error_handler(E_IPPC_SENDER_RECEIVER_LIST_FULL, (void*)f_sender, (void*)f_receiver);
    }
    else
    {
        //update receiver meta data
        f_receiver->m_buffer_meta = f_sender->m_buffer_meta;
        f_receiver->m_write_idx = f_sender->m_write_idx;
        f_receiver->m_update_idx = f_receiver->m_write_idx;
        f_receiver->m_read_idx = f_receiver->m_write_idx;
        //add receiver to receiver array
        f_sender->m_receivers[f_sender->m_receiver_count] = f_receiver_xarch;
        //memory barrier to ensure receiver array is valid before receiver count is incremented
        IPPC_MEMORY_BARRIER();
        f_sender->m_receiver_count++;
        status = E_IPPC_OK;
    }

    return status;
}

EIppcStatus ippc_sender_meta_connect(SIppcSenderMeta* const f_sender, SIppcReceiverMeta* const f_receiver)
{
    // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
    return ippc_sender_meta_connect_xarch(f_sender, f_receiver, CAST_PTR_TO_XAPTR(f_receiver));
}

EIppcStatus ippc_sender_meta_init_xarch(SIppcSenderMeta* const f_sender, const IPPC_XARCH_PTR f_buffer_meta)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (NULL == f_sender)
    {
        //invalid sender
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        ippc_error_handler(E_IPPC_SENDER_INIT_INVALID_PTR, (void*)f_sender, CAST_XAPTR_TO_PTR(void*, f_buffer_meta));
    }
    else if (0U == f_buffer_meta)
    {
        //invalid buffer cross arch ptr
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        ippc_error_handler(E_IPPC_SENDER_INIT_META_INVALID_PTR, (void*)f_sender, CAST_XAPTR_TO_PTR(void*, f_buffer_meta));
    }
    else
    {
        uint32_t i;
        //init values
        f_sender->m_buffer_meta           = f_buffer_meta;
        f_sender->m_state                 = E_IPPC_SENDER_STATE_INIT;
        f_sender->m_write_idx             = 0U;
        f_sender->m_reserve_count         = 0U;
        f_sender->m_deliver_count         = 0U;
        f_sender->m_minfree               = UINT32_MAX;
        f_sender->m_minfree_receiver_idx  = UINT32_MAX;
        f_sender->m_error_count           = 0U;
        f_sender->m_overflow_count        = 0U;
        f_sender->m_overflow_receiver_idx = UINT32_MAX;
        f_sender->m_receiver_count        = 0U;
        f_sender->m_attach_count          = 0U;

        for (i = 0; i < IPPC_SENDER_MAX_RECEIVERS; ++i)
        {
            f_sender->m_receivers[i] = (uint64_t)0U;
        }

        status = E_IPPC_OK;
    }

    return status;
}

EIppcStatus ippc_sender_meta_init(SIppcSenderMeta* const f_sender, const SIppcBufferMeta* const f_buffer_meta)
{
    EIppcStatus status = E_IPPC_FAIL;

    if (E_IPPC_OK != ippc_buffer_is_inited(f_buffer_meta))
    {
        ippc_error_handler(E_IPPC_SENDER_INIT_META_UNINITED, (const void*)f_sender, (const void*)f_buffer_meta);
    }
    else
    {
        // PRQA S 3212 1 # None of the casts are redundant in case the code is used on both 32 and 64 bit targets
        status = ippc_sender_meta_init_xarch(f_sender, CAST_PTR_TO_XAPTR(f_buffer_meta));
    }

    return status;
}
