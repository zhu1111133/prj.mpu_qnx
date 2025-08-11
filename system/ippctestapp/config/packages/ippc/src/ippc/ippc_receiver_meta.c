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
/// @file  ippc_receiver_meta.c
//=============================================================================

#include "ippc/ippc_receiver_meta.h"

void ippc_receiver_meta_init(SIppcReceiverMeta* const f_receiver)
{
    f_receiver->m_buffer_meta    = (uint64_t)0U;
    f_receiver->m_state          = E_IPPC_RECEIVER_STATE_INIT;
	f_receiver->m_read_idx       = 0U;
    f_receiver->m_update_idx     = 0U;
    f_receiver->m_write_idx      = 0U;
    f_receiver->m_maxchunk_count = 0U;
    f_receiver->m_overflow_count = 0U;
    f_receiver->m_overflow_ack   = 0U;
    f_receiver->m_cleanup_count  = 0U;
    f_receiver->m_receive_count  = 0U;
    f_receiver->m_attach_count   = 0U;
    f_receiver->m_detach_count   = 0U;
    f_receiver->m_keep_count     = 0U;
}
