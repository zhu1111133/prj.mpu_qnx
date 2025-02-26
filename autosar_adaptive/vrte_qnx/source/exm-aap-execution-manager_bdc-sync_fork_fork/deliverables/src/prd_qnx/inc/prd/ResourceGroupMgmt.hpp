//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      ResourceGroupMgmt.hpp
/// @brief     Implementation of ResourceGroup management for QNX
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yohan Pistor

#ifndef _RESOURCEGROUPMGMT_HPP_INCLUDED
#define _RESOURCEGROUPMGMT_HPP_INCLUDED

#include "prd/IResourceGroupMgmt.hpp"

namespace exm
{
namespace prd
{

/// @class    ResourceGroupMgmt
/// @brief    Implementation of ResourceGroup management for QNX
class ResourceGroupMgmt : public IResourceGroupMgmt

{
public:
    /// @brief Constructor
    ResourceGroupMgmt();

    /// @brief Destructor
    ~ResourceGroupMgmt() override = default;

    /// @brief No copy constructor needed.
    ResourceGroupMgmt(const ResourceGroupMgmt&) = delete;

    /// @brief No copy assignment operator needed.
    ResourceGroupMgmt& operator=(const ResourceGroupMgmt&) = delete;

    // rule of five
    ResourceGroupMgmt(ResourceGroupMgmt&&) = delete;
    ResourceGroupMgmt& operator=(ResourceGroupMgmt&&) = delete;

    /// @brief Initializes the APS
    /// @param[in] window_size Global window size
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType initApsService(const int16_t window_size) override;

    /// @brief Creates a new ResourceGroup or modifies the attributes of an already existent ResourceGroup
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of error scenarios
    StdReturnType createResourceGroup(ResourceGroupDyn& rgroup) override;

    /// @brief Modifies the attributes of an existent ResourceGroup
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of error scenarios
    StdReturnType modifyResourceGroup(const ResourceGroupDyn& rgroup) override;

    /// @brief Checks if the ResourceGroup exists
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return bool
    bool ResourceGroupExists(const ResourceGroupDyn& rgroup) override;

    /// @brief Assigns process to the specified ResourceGroup
    /// @param[in] pid PID of the process to attach
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType assignProcessToResourceGroup(pid_t pid, const ResourceGroupDyn& rgroup) override;

private:
    bool aps_operational; // Flag that marks whether APS is operational

}; // class ResourceGroupMgmt
} // namespace prd
} // namespace exm

#endif
