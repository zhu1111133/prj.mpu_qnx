//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ResourceGroupMgmt.hpp
/// @brief     Implementation of ResourceGroup management for QNX
/// @copyright Robert Bosch GmbH  2019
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
    ~ResourceGroupMgmt() override { }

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
