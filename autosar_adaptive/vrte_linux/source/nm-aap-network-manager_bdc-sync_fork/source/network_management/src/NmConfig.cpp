//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmConfig.h>
#include <NmMachineCfg.h>

namespace nm
{
CNmConfig::CNmConfig() : m_nmChannelConfigs(), m_nmPnStateMachineConfigs(), m_nmNetworkHandleConfigs()
{
    CNmMachineCfg::loadNmConfig(m_nmChannelConfigs, m_nmPnStateMachineConfigs, m_nmNetworkHandleConfigs);

    for (const auto& channelConfig : m_nmChannelConfigs)
    {
        m_messages[channelConfig->m_nmLocalAddress] = std::make_shared<CNmMessage>(*channelConfig);
    }
}
} // namespace nm
