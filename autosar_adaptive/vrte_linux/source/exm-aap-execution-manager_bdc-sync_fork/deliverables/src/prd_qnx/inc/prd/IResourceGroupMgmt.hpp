//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IResourceGroupMgmt.hpp
/// @brief     Interface Definition: ResourceGroup management
/// @copyright Robert Bosch GmbH  2019
/// @author    Yohan Pistor

#ifndef _IRESOURCEGROUPMGMT_HPP_INCLUDED
#define _IRESOURCEGROUPMGMT_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include "prd/ResourceGroupDyn.hpp"

namespace exm
{
namespace prd
{

/// @class    IResourceGroupMgmt
/// @brief    Abstract class which defines the Interface for ResourceGroup management
class IResourceGroupMgmt
{
public :
    /// @brief Destructor
    virtual ~IResourceGroupMgmt()
    {
    }; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IResourceGroupMgmt() = default;
    IResourceGroupMgmt(const IResourceGroupMgmt&) = delete;
    IResourceGroupMgmt(IResourceGroupMgmt&&) = delete;
    IResourceGroupMgmt& operator=(const IResourceGroupMgmt&) = delete;
    IResourceGroupMgmt& operator=(IResourceGroupMgmt&&) = delete;

    /// @brief Initializes the APS
    /// @param[in] window_size Global window size
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    virtual StdReturnType initApsService(const int16_t window_size) = 0;

    /// @brief Creates a new ResourceGroup
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of error scenarios
    virtual StdReturnType createResourceGroup(ResourceGroupDyn& rgroup) = 0;

    /// @brief Modifies the attributes of an existent ResourceGroup
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of error scenarios
    virtual StdReturnType modifyResourceGroup(const ResourceGroupDyn& rgroup) = 0;

    /// @brief Checks if the ResourceGroup exists
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return bool
    virtual bool ResourceGroupExists(const ResourceGroupDyn& rgroup) = 0;

    /// @brief Assigns process to the specified ResourceGroup
    /// @param[in] pid PID of the process to attach
    /// @param[in] rgroup Reference to ResourceGroup
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    virtual StdReturnType assignProcessToResourceGroup(pid_t pid, const ResourceGroupDyn& rgroup) = 0;
    
};// class IResourceGroupMgmt 
} // namespace prd 
} // namespace exm 

#endif
