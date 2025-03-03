//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/ecucfg/nmconfig.hpp
/// @brief     Storage of the STM-NM configuration.
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED
#define BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED

#include "bosch/vrte/stm/utilitymacros.hpp"
#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <vector>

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
    /// @brief Mapping for NetworkHandle to FunctionGroupState
    typedef std::vector<std::pair<std::string, std::string>> NetworkHandleToFunctionGroupStateMap;

    /// @brief Mapping from NetworkHandle to InstanceId
    typedef std::map<std::string, uint32_t> NetworkHandleToInstanceIdMap;

    /// @brief Rule of five
    CNMConfig();
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CNMConfig);

    /// @brief Default destructor
    virtual ~CNMConfig();

    /// @brief Inits the mappings containing the STM-NM configuration.
    void init();

    /// @brief stores a new mapping NetworkHandle-FunctionGroupState
    ///
    /// @param f_networkhandle short-name of the NetworkHandle
    /// @param f_functiongroupstate short-name of the FunctionGroupState
    void addNetworkHandleToFunctionGroupStateMapping(const std::string f_networkhandle,
                                                     const std::string f_functiongroupstate);

    /// @brief stores a new mapping NetworkHandle-InstanceId mappings
    ///
    /// @param f_networkhandle short-name of the NetworkHandle
    /// @param f_instanceid InstanceId ara::com::InstanceIdentifier
    void addNetworkHandleToInstanceIdMapping(const std::string f_networkhandle, uint32_t f_instanceid);

    /// @brief returns the stored NetworkHandle to InstanceId mappings
    ///
    /// @return returns all mapped <NetworkHandle name , InstanceId>
    NetworkHandleToInstanceIdMap& getNetworkHandleToInstanceIdMappings();

    /// @brief returns the stored NetworkHandle to FunctionGroupState mappings
    ///
    /// @return returns all mapped <NetworkHandle name , FunctionGroupState name>
    NetworkHandleToFunctionGroupStateMap& getNetworkHandleToFunctionGroupStateMappings();

    /// @brief Returns a specific NetworkHandle name given a FunctionGroup name.
    /// The mapping is based on [TPS_MANI_01343] - Relation between Function Group states and Nm-NetworkHandle
    ///
    /// @param[in] f_functiongroup Name of the f_functiongroup
    /// @return                    Name of NetworkHandle
    std::string getNetworkHandleByFunctionGroup(const std::string& f_functiongroup) const;

    /// @brief Returns a specific NetworkHandle given a InstanceId.
    ///
    /// @param[in] f_instanceId  Name of the InstanceId
    /// @return                  InstanceId
    std::string getNetworkHandleByInstanceId(const std::string& f_instanceId) const;

    /// @brief Returns a specific FunctionGroup name given a NetworkHandle name.
    ///
    /// @param[in] f_networkhandle  Name of the NetworkHandle
    /// @return                     FunctionGroup name
    std::string getFunctionGroupByNetworkHandle(const std::string& f_networkhandle) const;

    /// @brief Returns a specific InstanceId given a NetworkHandle name.
    ///
    /// @param[in] f_networkhandle  Name of the NetworkHandle
    /// @return                     InstanceId
    uint32_t getInstanceIdByNetworkHandle(const std::string& f_networkhandle) const;

    /// @brief Returns a network state name given a FunctionGroup name and state.
    /// The mapping is based on [TPS_MANI_01343] - Relation between Function Group states and Nm-NetworkHandle
    ///
    /// @param[in] f_functiongroup Name of the function group
    /// @param[in] f_networkHandle Name of the network handle
    /// @return                    network state
    std::string getNetworkStatusFromFunctionGroup(const std::string& f_functiongroup,
                                                  const std::string& f_networkHandle) const;

    /// @brief Removes the stored data
    void clearStorage();

protected:
    /// @brief mappings NetworkHandle - FunctionGroupState
    NetworkHandleToFunctionGroupStateMap m_NetworkHandleToFunctionGroupStateMappings;

    /// @brief mappings NetworkHandle - InstanceId
    NetworkHandleToInstanceIdMap m_NetworkHandleToInstanceIdMappings;
};

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_ECUCFG_NMCONFIG_HPP_INCLUDED