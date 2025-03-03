//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMCHANNELCONFIG_H_INCLUDED
#define NMCHANNELCONFIG_H_INCLUDED

#include <ara/com/types.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{

/// @brief: Physical Network channel setting information
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNmChannelConfig
{
    /* RULECHECKER_comment(1, 22, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ara::core::String m_nmLocalAddress;
    ara::core::String m_nmRemoteAddress;
    uint16_t m_nmRemotePort;
    double m_nmMsgCycleTime;
    double m_nmMsgCycleOffset;
    double m_nmImmediateNmCycleTime;
    uint32_t m_nmImmediateNmTransmissions;
    double m_nmNetworkTimeout;
    double m_nmRepeatMessageTime;
    double m_nmWaitBusSleepTime;
    int32_t m_nmUserDataLength;
    uint32_t m_nmUserDataOffset;
    int32_t m_nmNidPosition;
    int32_t m_nmCbvPosition;
    int32_t m_nmNodeId;
    bool m_allNmMessagesKeepAwake;
    bool m_nmPnHandleMultipleNetworkRequests;
    bool m_nmPncParticipation;
    uint32_t m_pncVectorLength;
    uint32_t m_pncVectorOffset;
    ara::core::Vector<uint32_t> m_pncIdentifiers;
    bool m_hasNmNodeId;
};

} // namespace nm

#endif
