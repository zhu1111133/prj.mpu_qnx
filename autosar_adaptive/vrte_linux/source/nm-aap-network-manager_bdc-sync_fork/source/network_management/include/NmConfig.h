//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMCONFIG_H_INCLUDED
#define NMCONFIG_H_INCLUDED

#include <NmChannelConfig.h>
#include <NmMessage.h>
#include <NmNetworkHandleConfig.h>
#include <NmPartialStateMachineConfig.h>
#include <ara/core/map.h>
#include <ara/core/vector.h>
#include <memory>

#define MESSAGE_SIZE 10 // size to be reserved for NmMessage vector

namespace nm
{
using NmChannelConfigs        = ara::core::Vector<std::shared_ptr<CNmChannelConfig>>;
using NmPnStateMachineConfigs = ara::core::Vector<std::shared_ptr<CNmPartialStateMachineConfig>>;
using NmNetworkHandleConfigs  = ara::core::Vector<std::shared_ptr<CNmNetworkHandleConfig>>;

/// @brief: Sets up the NmChannelsConfig and creates UDP client and UDP server threads for each channel.
class CNmConfig
{
public:
    CNmConfig();
    ~CNmConfig() = default;
    // rule of five
    CNmConfig(const CNmConfig&)            = delete;
    CNmConfig(CNmConfig&&)                 = delete;
    CNmConfig& operator=(const CNmConfig&) = delete;
    CNmConfig& operator=(CNmConfig&&)      = delete;

    /* RULECHECKER_comment(1, 4, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    NmChannelConfigs m_nmChannelConfigs;
    NmPnStateMachineConfigs m_nmPnStateMachineConfigs;
    NmNetworkHandleConfigs m_nmNetworkHandleConfigs;
    ara::core::Map<ara::core::String, std::shared_ptr<CNmMessage>> m_messages{};
};
} // namespace nm

#endif
