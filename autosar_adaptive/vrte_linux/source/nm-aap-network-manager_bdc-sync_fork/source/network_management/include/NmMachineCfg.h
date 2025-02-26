//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMMACHINECFG_H_INCLUDED
#define NMMACHINECFG_H_INCLUDED

#include <NmChannelConfig.h>
#include <NmConfig.h>
#include <NmNetworkHandleConfig.h>
#include <NmPartialStateMachineConfig.h>
#include <ara/core/vector.h>
#include <config_manager.h>

namespace nm
{
/// @brief: Provides specific ECU configuration.
class CNmMachineCfg
{
public:
    /// Loads NM configuration.
    /// @param[out] f_nmChannelConfigs Configuration of Physical Network channels
    /// @param[out] f_nmPnStateMachineConfigs Configuration of Partial Network StateMachines
    /// @param[out] f_nmNetworkHandleConfigs Configuration of NmNetworkHandles
    static void loadNmConfig(NmChannelConfigs& f_nmChannelConfigs,
                             NmPnStateMachineConfigs& f_nmPnStateMachineConfigs,
                             NmNetworkHandleConfigs& f_nmNetworkHandleConfigs);

private:
    /// Remove elements from the vector that match the specified condition.
    /// @param[in] f_vector Target vector
    /// @param[in] f_removeCondition Remove condition
    template<typename ElementType, typename RemoveCondition>
    static void removeIf(ara::core::Vector<ElementType>& f_vector, RemoveCondition f_removeCondition)
    {
        static_cast<void>(
            f_vector.erase(std::remove_if(f_vector.begin(), f_vector.end(), f_removeCondition), f_vector.end()));
    }

    /// Check if there is an element in the vector that satisfies the condition.
    /// @param[in] f_vector Target vector
    /// @param[in] f_condition Condition
    template<typename ElementType, typename Condition>
    static bool isContained(ara::core::Vector<ElementType>& f_vector, Condition f_condition)
    {
        return std::any_of(f_vector.begin(), f_vector.end(), f_condition);
    }

    /// Checks whether the specified IP Address is used by the NetworkHandle
    /// @param[in] f_nmNetworkHandleConfigs Configuration of NmNetworkHandles
    /// @param[in] f_ipAddress IP adress
    /// @return check result (true: used, false: not used)
    static bool isUsedIPByNetworkHandle(const NmNetworkHandleConfigs& f_networkHandleConfgs,
                                        const ara::core::String& f_ipAddress);

    /// Checks whether the specified ident is used by the PN
    /// @param[in] f_nmNetworkHandleConfigs Configuration of NmNetworkHandles
    /// @param[in] f_ipAddress IP adress
    /// @return check result (true: used, false: not used)
    static bool isUsedIPByPn(const NmPnStateMachineConfigs& f_pnStateMachineConfigs,
                             const ara::core::String& f_ipAddress);

    /// Checks whether the specified ident is used by the NetworkHandle
    /// @param[in] f_nmNetworkHandleConfigs Configuration of NmNetworkHandles
    /// @param[in] f_ident ident in PncMapping configuration
    /// @return check result (true: used, false: not used)
    static bool isUsedPnByNetworkHandle(const NmNetworkHandleConfigs& f_networkHandleConfgs,
                                        const ara::core::String& f_ident);
};
} // namespace nm

#endif
