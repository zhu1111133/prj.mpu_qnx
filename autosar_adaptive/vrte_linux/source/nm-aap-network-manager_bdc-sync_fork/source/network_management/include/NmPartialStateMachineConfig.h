//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMPARTIALSTATEMACHINECONFIG_H_INCLUDED
#define NMPARTIALSTATEMACHINECONFIG_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNmPartialStateMachineConfig
{
    /* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
    struct ReferenceChannelInfo
    {
        /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
        ara::core::String m_physicalChannelIP;
        bool m_hasNmNodeId;
        int32_t m_nmNodeId;
    };
    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    double m_pncPrepareSleepTimer;
    double m_pnResetTimer;
    ara::core::String m_ident;
    uint32_t m_pncIdentifier;
    ara::core::Vector<ReferenceChannelInfo> m_referenceChannelInfoList;
};

} // namespace nm

#endif
