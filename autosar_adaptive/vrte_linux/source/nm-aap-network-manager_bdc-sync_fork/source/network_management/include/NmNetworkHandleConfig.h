//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMNETWORKHANDLECONFIG_H_INCLUDED
#define NMNETWORKHANDLECONFIG_H_INCLUDED

#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
/* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'sturct' is not applicable.", false) */
struct CNmNetworkHandleConfig
{
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    uint32_t m_serviceInstanceId;
    ara::core::Vector<CPartialNetworkConfig> m_pnIdentList;
    ara::core::Vector<CVlanConfig> m_vlanIpAdressList;
};

} // namespace nm

#endif
