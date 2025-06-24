//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/ecucfg/nmconfig.hpp
/// @brief     Storage of the STM-NM configuration.
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <algorithm>
#include <map>
#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

/// @brief Class storing the STM-NM configuration
class CNMConfig
{
public:
    /// @brief Mapping for NetworkHandle to StateMachines
    using NetworkHandleToStateMachinesMap = Map<String, Vector<String>>;

    /// @brief Mapping from NetworkHandle to InstanceId
    using NetworkHandleToInstanceIdMap = Map<String, uint32_t>;

    /// @brief Rule of five
    CNMConfig();
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CNMConfig);

    /// @brief Default destructor
    virtual ~CNMConfig();

    /// @brief Inits the mappings containing the STM-NM configuration.
    void init();

    /// @brief stores a new mapping NetworkHandle-StateMachine name
    ///
    /// @param f_networkhandle short-name of the NetworkHandle
    /// @param f_stateMachineName StateMachine name
    void addNetworkHandleToStateMachineMapping(const String& f_networkhandle, const String& f_stateMachineName);

    /// @brief stores a new mapping NetworkHandle-InstanceId mappings
    ///
    /// @param f_networkhandle short-name of the NetworkHandle
    /// @param f_instanceid InstanceId ara::com::InstanceIdentifier
    void addNetworkHandleToInstanceIdMapping(const String& f_networkhandle, uint32_t f_instanceid);

    /// @brief returns the stored NetworkHandle to InstanceId mappings
    ///
    /// @return returns all mapped <NetworkHandle name , InstanceId>
    NetworkHandleToInstanceIdMap& getNetworkHandleToInstanceIdMappings();

    /// @brief Returns a specific NetworkHandle given a InstanceId.
    ///
    /// @param[in] f_instanceId  Name of the InstanceId
    /// @return                  InstanceId
    String getNetworkHandleByInstanceId(const String& f_instanceId) const;

    /// @brief Returns a specific StateMachine name given a NetworkHandle name.
    ///
    /// @param[in] f_networkhandle  Name of the NetworkHandle
    /// @return                     a vector containing the state machine names that are mapped to f_networkhandle
    Vector<String> getStateMachinesByNetworkHandle(const String& f_networkhandle) const;

    /// @brief Returns a specific InstanceId given a NetworkHandle name.
    ///
    /// @param[in] f_networkhandle  Name of the NetworkHandle
    /// @return                     InstanceId
    uint32_t getInstanceIdByNetworkHandle(const String& f_networkhandle) const;

    /// @brief Removes the stored data
    void clearStorage();

protected:
    /// @brief mappings NetworkHandle - StateMachine
    NetworkHandleToStateMachinesMap m_NetworkHandleToStateMachinesMappings{};

    /// @brief mappings NetworkHandle - InstanceId
    NetworkHandleToInstanceIdMap m_NetworkHandleToInstanceIdMappings{};
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED
