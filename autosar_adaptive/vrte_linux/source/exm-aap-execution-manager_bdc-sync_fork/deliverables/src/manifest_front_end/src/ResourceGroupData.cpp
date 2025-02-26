//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ResourceGroupData.cpp
/// @brief     Declaration/Definition of ResourceGroupData
/// @author    Jyothi Kuntegowda
//=============================================================================
#include "mfe/ResourceGroupData.hpp"
#include "utils/PrimaryConfig.hpp"

#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace mfe
{

//Global window size initialized to 100ms by default
ResourceGroupData::ResourceGroupData() : IResourceGroupData(), resGrp(), usedResourceGroups(0U), window_size(100U) {}

ResourceGroupId ResourceGroupData::GetResGrpGroupIdFromIndex(uint32_t index_value)
{
    if (index_value >= utils::MAX_RESOURCE_GROUP)
    {
        return ResourceGroupId::INVALID;
    }
    return resource_group_id::FromIndex(static_cast<int16_t>(index_value));
}

uint32_t ResourceGroupData::GetResGrpIndexFromGroupId(ResourceGroupId rgid)
{
    if (rgid < ResourceGroupId::MACHINE_RESOURCEGROUP_ID)
    {
        return utils::MAX_RESOURCE_GROUP;
    }
    return static_cast<uint32_t>(rgid) - static_cast<uint32_t>(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
}

ResourceGroupId ResourceGroupData::GetResourceGroupId(const char* const groupName) const
{
    // Check if name exists.
    for (uint32_t i = 0U; i < usedResourceGroups; i++)
    {
        if (resGrp[i].HasName(groupName))
        {
            return GetResGrpGroupIdFromIndex(i);
        }
    }
    return ResourceGroupId::INVALID;
}
ResourceGroupId ResourceGroupData::ResourceGroup_GetOrCreate(const char* ResGrp_name)
{
    // Call performs nullptr check.
    if (nullptr == ResGrp_name)
    {
        return ResourceGroupId::INVALID;
    }

    ResourceGroupId foundId = GetResourceGroupId(ResGrp_name);
    if (ResourceGroupId::INVALID != foundId)
    {
        // Name found, group exists.
        return foundId;
    }
    // Check if space for new group is available
    if (usedResourceGroups >= utils::MAX_RESOURCE_GROUP)
    {
        return ResourceGroupId::INVALID;
    }
    // The resource group doesn't exist, new one should be created
    foundId = GetResGrpGroupIdFromIndex(usedResourceGroups);
    resGrp[usedResourceGroups].SetResourceGroupId(foundId);

    if (resGrp[usedResourceGroups].SetResourceGroupName(ResGrp_name) != StdReturnType::OK) //Not covered: We  preemptively checked for invalid ResGrp_name 
    {
        return ResourceGroupId::INVALID;
    }

    usedResourceGroups++;

    return foundId;
}

StdReturnType ResourceGroupData::ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_)
{
    uint32_t index_value = 0U;
    bool foundId = false;

    if (ResourceGroupId::INVALID == rgid)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    //check the rgid is valid or not

    for( index_value = 0U; index_value < usedResourceGroups; index_value++)
    {
        if( rgid == GetResGrpGroupIdFromIndex(index_value))
        {
            foundId = true;
            break;
        }
    }
    if (false == foundId)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if((min_guarantee_ == 0U) || (min_guarantee_ > 100U))
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if( (max_budget_ == 0U) || (max_budget_> 100U))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    index_value =  GetResGrpIndexFromGroupId(rgid);
    resGrp[index_value].SetResourceBudget(min_guarantee_, max_budget_);

    return StdReturnType::OK;
}

StdReturnType ResourceGroupData::ResourceGroup_SetWindowSize(uint16_t _windowSize)
{
    if ((0U >= _windowSize))
    {
        log::Log(Severity::ERROR, "ResGrp window size should be greater than Zero");
        return StdReturnType::GENERAL_ERROR;
    }

    window_size = _windowSize;
    return StdReturnType::OK;
}
uint16_t ResourceGroupData::GetWindowSize()
{
    return window_size;
}
uint32_t ResourceGroupData::GetNumberOfResourceGroups()
{
    return usedResourceGroups;
}
StdReturnType ResourceGroupData::GetResourceGroup(uint32_t index_value, utils::ResourceGroup& rgroup)
{
    if (index_value >= usedResourceGroups)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    rgroup = resGrp[index_value];
    return StdReturnType::OK;
}

} // namespace mfe
} // namespace exm
