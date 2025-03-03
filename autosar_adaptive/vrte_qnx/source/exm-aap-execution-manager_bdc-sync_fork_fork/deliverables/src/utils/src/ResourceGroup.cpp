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
/// @file      ResourceGroup.cpp
/// @brief     Declaration/Definition of ResourceGroup
/// @author    Jyothi Kuntegowda
//====================================================================================

#include "utils/ResourceGroup.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Try.hpp"

namespace exm
{
namespace utils
{

ResourceGroup::ResourceGroup() : resGrpName(), resGrpId(ResourceGroupId::INVALID), min_guarantee(0U), max_budget(100U) {}

ResourceGroup::ResourceGroup(const ResourceGroup& other)
        : resGrpName(other.resGrpName), resGrpId(other.resGrpId), min_guarantee(other.min_guarantee), max_budget(other.max_budget)
{
    (void)resGrpName.TrySetNonEmptyStr(other.getResGrpName());
}

ResourceGroup& ResourceGroup::operator=(const ResourceGroup& other)
{
    if (this != &other)
    {
        (void)resGrpName.TrySetNonEmptyStr(other.getResGrpName());
        resGrpId = other.getResourceGroupId();
        min_guarantee = other.getMinguarantee();
        max_budget = other.getMaxbudget();
    }
    return *this;
}

StdReturnType ResourceGroup::SetResourceGroupName(const char* const GroupName)
{
    TRY(resGrpName.TrySetNonEmptyStr(GroupName));
    return StdReturnType::OK;
}

void ResourceGroup::SetResourceBudget(uint8_t min_guarantee_param, uint8_t max_budget_param)
{
    min_guarantee = min_guarantee_param;
    max_budget = max_budget_param;
}

bool ResourceGroup::HasName(const char* const groupName) const
{
    return resGrpName.Eq(groupName);
}

void ResourceGroup::SetResourceGroupId(ResourceGroupId rgroupid)
{
    resGrpId = rgroupid;
}
} // namespace utils
} // namespace exm
